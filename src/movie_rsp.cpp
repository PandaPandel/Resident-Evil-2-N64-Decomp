#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "main.h"
#include "movie.h"
#include "room.h"
#include "sched.h"
#include "PR/ucode.h"
#include "rsp.h"

u8 gImageScaleWorkBuffer[4104];
s32 gMovieConvertParams[32];
s32 gMovieCopyParams[32];
s32 gImageScaleParams[34];
s32 gMovieFrameOffset;
OSTask gMovieConvertTask;
OSTask gMovieCopyTask;

/* The movie's five RSP tasks: a frame's conversion to 16-bit or 32-bit pixels (movie_setup_frame_convert's fmt), its
   copy in each (movie_setup_frame_copy's fmt), and the scaling of a picture (bg_scale_image_rsp). */

OSTask gMovieConvertTask16 = { { 1, 4, (u64 *) rspbootTextStart, 0xD0, movieConvert16TextStart, 0x1000,
                                (u64 *) gMovieConvertParams, 0x80 } };

OSTask gMovieConvertTask32 = { { 1, 4, (u64 *) rspbootTextStart, 0xD0, movieConvert32TextStart, 0x1000,
                                (u64 *) gMovieConvertParams, 0x80 } };

OSTask gMovieCopyTask16 = { { 1, 4, (u64 *) rspbootTextStart, 0xD0, movieCopy16TextStart, 0x1000,
                             (u64 *) gMovieCopyParams, 0x80 } };

OSTask gMovieCopyTask32 = { { 1, 4, (u64 *) rspbootTextStart, 0xD0, movieCopy32TextStart, 0x1000,
                             (u64 *) gMovieCopyParams, 0x80 } };

OSTask gImageScaleTask = { { 1, 4, (u64 *) rspbootTextStart, 0xD0, imageScaleTextStart, 0x1000,
                            (u64 *) gImageScaleParams, 0x80 } };

/* fmt 0: 2-byte pixels, 1: 4-byte; the picture sits centred in the screen, stride wide and screen_h high.
   The microcode sends lines lines at a time: [8] is that DMA's length word, [9] the step to the next. */
void movie_setup_frame_convert(u32 width, u32 height, u32 stride, u32 screen_h, s32 fmt) {
    u32 lines;

    switch (fmt) {
    case 0:
        lines = 4;
        gMovieConvertParams[4] = width;
        gMovieConvertParams[5] = height;
        gMovieConvertParams[6] = lines;
        gMovieConvertParams[7] = height / lines;
        gMovieConvertParams[8] = ((stride - width) * 2 << 20) | ((lines - 1) << 12) | (width * 2 - 1);
        gMovieConvertParams[9] = stride * 2 * lines;
        gMovieConvertParams[16] = 0xB3755B69;
        gMovieConvertParams[17] = 0x2C0DE2D1;
        gMovieConvertParams[18] = 0x950B1000;
        gMovieConvertParams[19] = 0x02000080;
        gMovieConvertParams[20] = 0x40007C00;
        gMovieConvertParams[21] = 0x17F80;
        gMovieFrameOffset = (((screen_h - height) >> 1) * stride + ((stride - width) >> 1)) * 2;
        gMovieConvertTask = gMovieConvertTask16;
        break;
    case 1:
        lines = 2;
        gMovieConvertParams[4] = width;
        gMovieConvertParams[5] = height;
        gMovieConvertParams[6] = lines;
        gMovieConvertParams[7] = height / lines;
        gMovieConvertParams[8] = ((stride - width) * 4 << 20) | ((lines - 1) << 12) | (width * 4 - 1);
        gMovieConvertParams[9] = stride * 4 * lines;
        gMovieConvertParams[16] = 0xB3755B69;
        gMovieConvertParams[17] = 0x2C0DE2D1;
        gMovieConvertParams[18] = 0x950B1000;
        gMovieConvertParams[19] = 0x02000080;
        gMovieConvertParams[20] = 0x40007C00;
        gMovieConvertParams[21] = 0x17F80;
        gMovieFrameOffset = (((screen_h - height) >> 1) * stride + ((stride - width) >> 1)) * 4;
        gMovieConvertTask = gMovieConvertTask32;
        break;
    }
}

/* Queues the conversion of a decoded frame (its three planes) to the frame buffer at offset. */

void movie_queue_frame_convert(u8 **frame, s32 offset) {
    gMovieConvertParams[0] = (s32)frame[0] & 0x0FFFFFFF;
    gMovieRspTaskKind = 1;
    gMovieConvertParams[1] = (s32)frame[1] & 0x0FFFFFFF;
    gMovieConvertParams[2] = (s32)frame[2] & 0x0FFFFFFF;
    gMovieConvertParams[3] = (offset + gMovieFrameOffset) & 0x0FFFFFFF;
    osWritebackDCacheAll();
    sched_queue_movie_task(&gMovieConvertTask, 0);
}

/* fmt 0: 2-byte pixels, 1: 4-byte; n rows go in each 0x800 bytes. */
void movie_setup_frame_copy(u32 width, u32 height, u32 stride, s32 dst_height, s32 fmt) {
    u32 n;
    u32 q;

    switch (fmt) {
    case 0:
        n = 0x800 / (width * 2);
        gMovieCopyParams[6] = ((stride - width) << 21) | (width * 2 - 1);
        gMovieCopyParams[8] = 0xF80007C0;
        gMovieCopyParams[9] = 0x3E0001;
        gMovieCopyParams[10] = 0x80000800;
        gMovieCopyParams[11] = 0x400002;
        gMovieCopyParams[3] = n;
        {
            u32 s = n * 2;
            gMovieCopyParams[2] = width * s;
            gMovieCopyParams[7] = stride * s;
        }
        q = height / n;
        gMovieCopyParams[4] = q;
        gMovieCopyParams[5] = height - q * n;
        gMovieCopyTask = gMovieCopyTask16;
        break;
    case 1:
        n = 0x800 / (width * 4);
        gMovieCopyParams[6] = ((stride - width) << 22) | (width * 4 - 1);
        gMovieCopyParams[8] = 0xF80007C0;
        gMovieCopyParams[9] = 0x3E0001;
        gMovieCopyParams[10] = 0x80000800;
        gMovieCopyParams[11] = 0x400002;
        gMovieCopyParams[3] = n;
        {
            u32 s = n * 4;
            gMovieCopyParams[2] = width * s;
            gMovieCopyParams[7] = stride * s;
        }
        q = height / n;
        gMovieCopyParams[4] = q;
        gMovieCopyParams[5] = height - q * n;
        gMovieCopyTask = gMovieCopyTask32;
        break;
    }
}

void movie_queue_frame_copy(s32 src, s32 dst) {
    gMovieCopyParams[0] = (src + gMovieFrameOffset) & 0x0FFFFFFF;
    gMovieCopyParams[1] = (dst + gMovieFrameOffset) & 0x0FFFFFFF;
    osWritebackDCache(gMovieCopyParams, 0x80);
    gMovieRspTaskKind = 4;
    sched_queue_movie_task(&gMovieCopyTask, 0);
}

/* Scales a srcw x srch image at src to dstw x dsth at dst (pitch pixels a row), in 6 bands. */
void bg_scale_image_rsp(u8 *src, void *dst, u32 srcw, u32 srch, u32 dstw, u32 dsth, s32 pitch) {
    u32 xstep;
    u32 ystep;
    u32 step;
    u32 frac;
    u32 base;
    u32 acc;
    u32 whole;
    u32 i;

    xstep = (f32) srcw * 65536.0 / (f32) dstw + 1.0;
    ystep = (f32) (srch - 1) * 65536.0 / (f32) dsth + 1.0;
    gImageScaleParams[0] = (s32) src & 0x0FFFFFFF;
    gImageScaleParams[1] = (s32) dst & 0x0FFFFFFF;
    gImageScaleParams[2] = dstw;
    gImageScaleParams[4] = xstep;
    gImageScaleParams[5] = ystep;
    gImageScaleParams[6] = pitch * 2;
    gImageScaleParams[8] = 0;
    gImageScaleParams[9] = 0;
    gImageScaleParams[16] = 0xFFFF7FFF;
    gImageScaleParams[17] = 0x30004;
    gImageScaleParams[18] = 0x100F8;
    gImageScaleParams[19] = 0x40000008;
    gImageScaleParams[20] = 0x800007;
    gImageScaleParams[21] = 0x800000FF;
    gImageScaleParams[7] = (s32) gImageScaleWorkBuffer & 0x0FFFFFFF;
    gImageScaleParams[22] = xstep * 8;
    gImageScaleParams[23] = ystep;
    gImageScaleParams[24] = lookup_cut_kind(((G.Stage_no + 1) << 12) +
                                                 (G.Room_no << 4) +
                                                 G.Cut_no) | 0x03C00000;
    osWritebackDCacheAll();
    step = (f32) dsth * 65536.0 / 6.0 + 1.0;
    frac = step & 0xFFFF;
    base = step >> 16;
    acc = 0;
    for (i = 0; i < 6; i++) {
        acc += frac;
        whole = base;
        if (acc & 0xFFFF0000) {
            acc &= 0xFFFF;
            whole++;
        }
        gImageScaleParams[3] = whole;
        osWritebackDCache(gImageScaleParams, 0x80);
        gMovieRspTaskKind = 2;
        sched_queue_movie_task(&gImageScaleTask, 1);
        while (gMovieRspTaskKind != 0) {
        }
        gImageScaleParams[1] += pitch * (whole << 1);
        gImageScaleParams[9] += whole * ystep;
    }
}
