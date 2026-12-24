#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "cont_thread.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "movie.h"
#include "pad_history.h"
#include "sched.h"
#include "devmenu.h"
#include "tm_rt.h"
#include "PR/gs2dex.h" /* S2DEX: the background copy, guS2DInitBg */
#include "PR/os_convert.h"
#include "PR/ucode.h"

u8 *gRdpOutputBuffer = NULL;

s32 gRdpOutputBufferSize = 15000;

u8 gGfxUnusedFlags[4] = {
    1, 1, 0, 0,
};

s32 gIsDebugInfoShown = 0;

s32 gGfxUnusedOne = 1;

/* How many lines 512 pixels wide hold the screen's pixels: gScreenWidth * gScreenHeight / 512, rounded up. */
s32 gBgCopyHeight = 0;

/* The two backgrounds: the picture, and gDepthBg, the one that carries its depth. */
uObjBg gPictureBg = { { 0, 0, 0, 0, 0, 0, 0, 0, NULL, G_BGLT_LOADBLOCK, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0 } };

uObjBg gUnusedBg = { { 0, 0, 0, 0, 0, 0, 0, 0, NULL, G_BGLT_LOADBLOCK, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0 } };

uObjBg gDepthBg = { { 0, 0, 0, 0, 0, 0, 0, 0, NULL, G_BGLT_LOADBLOCK, G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0 } };

/* The two backgrounds' palettes. */
uObjTxtr gPictureBgPalette = { { 0x30, NULL, 0x100, 0xFE, 0, 0, 0xFFFFFFFF, 0 } };

uObjTxtr gDepthBgPalette = { { 0x30, NULL, 0x100, 0xFE, 0, 0, 0xFFFFFFFF, 0 } };

s32 gBgRedrawRequested = 0;

s32 gIsFrameTimeShown = 0;

s32 gGfxUnusedWord = 0;

s32 gBgUnusedRedrawFlag = 0;

s32 gIsViAntialiased = 0;

s32 gIsViDeflickered = 0;

s32 gRoomHeap;
u8 *gWorkHeap;
u64 gRspDramStack[128];
s32 gReapplyScreenMode;
u8 *gRdpOutputBufferEnd;
s32 gBgPictureAddr;
OSTask_t *gGfxTask1;
OSTask_t *gGfxTask2;
u8 gIsDrawingToFrameBuffer0;
u64 gGfxTask1Dl[300];
u64 gGfxTask2Dl[100];
u64 gGfxTask3Dl[200];
u64 gGfxTask4Dl[400];
s32 gSndHeap;
OSTask_t *gGfxTask4;
s32 gScreenMode;
s32 gGfxUnusedBss;
OSTask_t *gGfxTask3;
s32 gScreenModeWidth;
s32 gScreenModeHeight;
s32 gScreenModeBorderLeft;
s32 gScreenModeBorderRight;
s32 gScreenModeBorderTop;
s32 gScreenModeBorderBottom;
s32 gScreenModeHStart;
s32 gScreenModeHEnd;
s32 gScreenModeVStart;
s32 gScreenModeVEnd;
s32 gGfxPerfSampleMax;
ContRequest gFixedPadContRequest;
PakInitRequest gFixedPadInitRequest;
RumblePulseRequest gFixedPadRumbleRequest;

/* Clears both frame buffers (gFrameBuffer0, gSecondFramebuffer) to 0 in fill mode. */
Gfx *dl_clear_both_framebuffers(Gfx *gdl) {
    gDPPipeSync(gdl++);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gFrameBufWidth, gFrameBuffer0);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gFrameBufWidth, gFrameBufHeight);
    gDPSetCycleType(gdl++, G_CYC_FILL);
    gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetFillColor(gdl++, 0);
    gDPFillRectangle(gdl++, 0, 0, gFrameBufWidth - 1, gFrameBufHeight - 1);
    gDPPipeSync(gdl++);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gFrameBufWidth, gSecondFramebuffer);
    gDPFillRectangle(gdl++, 0, 0, gFrameBufWidth - 1, gFrameBufHeight - 1);
    gDPPipeSync(gdl++);
    return gdl;
}

/* Clears gDepthBg's image (gScreenWidth x gScreenHeight) to the fill colour. */
Gfx *dl_clear_framebuffer(Gfx *gdl) {
    gDPPipeSync(gdl++);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth, gDepthBg.s.imagePtr);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
    gDPSetCycleType(gdl++, G_CYC_FILL);
    gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetFillColor(gdl++, GPACK_RGBA5551(255, 255, 240, 1) << 16 | GPACK_RGBA5551(255, 255, 240, 1));
    gDPFillRectangle(gdl++, 0, 0, gScreenWidth - 1, gScreenHeight - 1);
    return gdl;
}

/* The frame's first pass by Main.Bg_mode: 0 copies the background gDepthBg (S2DEX,
   copy mode); 3 and 4 clear the depth buffer (gDepthBuffer) to the far value. */
Gfx *dl_draw_depth_pass(Gfx *gdl) {
    switch (Main.Bg_mode) {
        case 0:
            gDPSetTextureLUT(gdl++, G_TT_NONE);
            gDPSetRenderMode(gdl++, G_RM_NOOP, G_RM_NOOP2);
            gDPSetCycleType(gdl++, G_CYC_COPY);
            gSPBgRectCopy(gdl++, &gDepthBg);
            break;
        case 1:
        case 2:
            break;
        case 3:
        case 4:
            gDPPipeSync(gdl++);
            gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth, gDepthBuffer);
            gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
            gDPSetCycleType(gdl++, G_CYC_FILL);
            gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
            gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
            gDPSetFillColor(gdl++, GPACK_ZDZ(0x3FFF, 0) << 16 | GPACK_ZDZ(0x3FFF, 0));
            gDPFillRectangle(gdl++, 0, 0, gScreenWidth - 1, gScreenHeight - 1);
            break;
        case 5:
            break;
    }
    return gdl;
}

/* The frame buffer's pass by Main.Bg_mode: 2 and 4 clear the frame to Main.clear_color;
   0 and 3 copy the first background; 5 clears a 320x240 frame to black and draws both
   backgrounds faded by Main's first and fourth fades (Kido: 0x8000 and 0x7FFF
   skip one, -0x100 is opaque), each with its palette when it is 8-bit (imageFmt 2). The first
   background scrolls by Scrl_y lines. */
Gfx *dl_draw_background_pass(Gfx *gdl, s32 frame);
Gfx *dl_draw_background_pass(Gfx *gdl, s32 frame) {
    gPictureBg.s.imagePtr = (u64 *) (gBgPictureAddr - G.Scrl_y * (gScreenWidth << 1));
    switch (Main.Bg_mode) {
        case 2:
        case 4:
            gDPPipeSync(gdl++);
            gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth, frame);
            gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
            gDPSetCycleType(gdl++, G_CYC_FILL);
            gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
            gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
            gDPSetFillColor(gdl++, Main.clear_color << 16 | Main.clear_color);
            gDPFillRectangle(gdl++, 0, 0, gScreenWidth - 1, gScreenHeight - 1);
            break;
        case 0:
        case 3:
            gDPSetRenderMode(gdl++, G_RM_NOOP, G_RM_NOOP2);
            gDPSetCycleType(gdl++, G_CYC_COPY);
            gSPBgRectCopy(gdl++, &gPictureBg);
            break;
        case 1:
            break;
        case 5:
            gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
            gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, frame);
            gDPSetCycleType(gdl++, G_CYC_FILL);
            gDPSetCombineMode(gdl++, G_CC_SHADE, G_CC_SHADE);
            gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
            gDPSetFillColor(gdl++, 0);
            gDPFillRectangle(gdl++, 0, 0, gScreenWidth - 1, gScreenHeight - 1);
            gDPPipeSync(gdl++);
            gDPPipeSync(gdl++);
            gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
            gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0,
                              PRIMITIVE, 0);
            gDPSetCycleType(gdl++, G_CYC_1CYCLE);
            if (Main.fades[0].Kido != -0x8000 && Main.fades[0].Kido != 0x7FFF) {
                if (Main.fades[0].Kido == -0x100) {
                    gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, 0xFE);
                } else {
                    gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, 0xFE - (Main.fades[0].Kido >> 7));
                }
                if (gPictureBg.s.imageFmt == 2) {
                    gDPSetTextureLUT(gdl++, G_TT_RGBA16);
                    gSPObjLoadTxtr(gdl++, &gPictureBgPalette);
                    gDPPipeSync(gdl++);
                }
                gSPBgRect1Cyc(gdl++, &gPictureBg);
            }
            gDPPipeSync(gdl++);
            if (Main.fades[3].Kido != -0x8000 && Main.fades[3].Kido != 0x7FFF) {
                if (Main.fades[3].Kido == -0x100) {
                    gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, 0xFE);
                } else {
                    gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, 0xFE - (Main.fades[3].Kido >> 7));
                }
                if (gDepthBg.s.imageFmt == 2) {
                    gDPSetTextureLUT(gdl++, G_TT_RGBA16);
                    gSPObjLoadTxtr(gdl++, &gDepthBgPalette);
                    gDPPipeSync(gdl++);
                }
                gSPBgRect1Cyc(gdl++, &gDepthBg);
            }
            gDPPipeSync(gdl++);
            break;
    }
    return gdl;
}

/* Writes the first task's (gGfxTask1's) display list: the depth buffer's pass, the frame
   buffer's pass (dl_draw_depth_pass, dl_draw_background_pass), then it loads the second microcode
   and branches to the main list, G.task1_dl, which gets the full sync and the end. */
void gfx_build_task1_dl(void) {
    Gfx *gdl;

    gGfxTask1->ucode = (u64 *) gspS2DEX2_fifoTextStart;
    gGfxTask1->ucode_data = (u64 *) gspS2DEX2_fifoDataStart;
    gdl = (Gfx *)gGfxTask1->data_ptr;
    gSPSegment(gdl++, 0, 0);
    gSPDisplayList(gdl++, gFrameSetupDl);
    gSPDisplayList(gdl++, gBgSetupDl);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 512, gDepthBuffer);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, 512, gBgCopyHeight);
    if (gBgRedrawRequested != 0) {
        gdl = dl_draw_depth_pass(gdl);
        gDPPipeSync(gdl++);
    }
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 512,
                     gIsDrawingToFrameBuffer0 == 0 ? gSecondFramebuffer : gFrameBuffer0);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, 512, gBgCopyHeight);
    if (gBgRedrawRequested != 0 || Main.Bg_mode == 2 || Main.Bg_mode == 3) {
        gdl = dl_draw_background_pass(gdl, gIsDrawingToFrameBuffer0 == 0 ? gSecondFramebuffer : gFrameBuffer0);
        gDPPipeSync(gdl++);
        gBgRedrawRequested = 0;
        gBgUnusedRedrawFlag = 0;
    }
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth,
                     gIsDrawingToFrameBuffer0 == 0 ? gSecondFramebuffer : gFrameBuffer0);
    gSPLoadUcodeL(gdl++, gspF3DEX2_Rej_fifo);
    gSPSegment(gdl++, 0, 0);
    gSPDisplayList(gdl++, gFrameSetupDl);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
    gDPSetDepthImage(gdl++, gDepthBuffer);
    gSPBranchList(gdl++, G.task1_dl);
    gDPFullSync(G.task1_gdl++);
    gSPEndDisplayList(G.task1_gdl++);
    gGfxTask1->flags = OS_TASK_DP_WAIT | OS_TASK_LOADABLE;
    gGfxTask1->data_size = 0;
}

/* Starts the second task (gGfxTask2): its microcode, then a list that sets the scissor
   and the depth image and branches to G.task2_dl, which gets the same scissor and
   branches to G.ot2_dl, which ends with the full sync. */
void gfx_build_task2_dl(void) {
    Gfx *gdl;

    gGfxTask2->ucode = (u64 *) gspF3DEX2_Rej_fifoTextStart;
    gGfxTask2->ucode_data = (u64 *) gspF3DEX2_Rej_fifoDataStart;
    gdl = (Gfx *)gGfxTask2->data_ptr;
    gSPSegment(gdl++, 0, 0);
    gSPDisplayList(gdl++, gFrameSetupPerspDl);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
    gDPSetDepthImage(gdl++, gDepthBuffer);
    gSPBranchList(gdl++, G.task2_dl);
    gSPDisplayList(G.task2_gdl++, gFrameSetupDl);
    gDPSetScissor(G.task2_gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
    gSPBranchList(G.task2_gdl++, G.ot2_dl);
    gDPFullSync(G.pOt2++);
    gSPEndDisplayList(G.pOt2++);
    gGfxTask2->flags = OS_TASK_DP_WAIT | OS_TASK_LOADABLE;
    gGfxTask2->data_size = 0;
}

/* Writes the third task's (gGfxTask3's) display list: segment 0, two setup lists, the
   colour image (512 wide, at gDepthBuffer), the scissor, dl_draw_depth_pass's pass
   unless gMoviePhase is set, then the syncs and the end. */
void gfx_build_task3_dl(void) {
    Gfx *gdl = (Gfx *)gGfxTask3->data_ptr;

    //! @bug gdl is not advanced: the next command overwrites the segment command
    gSPSegment(gdl, 0, 0);
    gSPDisplayList(gdl++, gFrameSetupDl);
    gSPDisplayList(gdl++, gBgSetupDl);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 512, gDepthBuffer);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, 512, gBgCopyHeight);
    if (gMoviePhase == 0) {
        gdl = dl_draw_depth_pass(gdl);
    }
    gDPPipeSync(gdl++);
    gDPFullSync(gdl++);
    gSPEndDisplayList(gdl++);
    gGfxTask3->flags = OS_TASK_DP_WAIT | OS_TASK_LOADABLE;
    gGfxTask3->data_size = 0;
}

/* fills an OSTask_t: rspboot, the graphics microcode's sizes, the DRAM stack, the display list
   and the RDP output buffer */
void gfx_init_task1(OSTask_t *task) {
    u64 *end;

    gGfxTask1 = task;
    task->type = M_GFXTASK;
    task->ucode_boot = (u64 *) rspbootTextStart;
    task->output_buff = (u64 *)gRdpOutputBuffer;
    task->ucode_boot_size = (u8 *)rspbootTextEnd - (u8 *)rspbootTextStart;
    task->ucode_size = SP_UCODE_SIZE;
    task->ucode_data_size = SP_UCODE_DATA_SIZE;
    task->dram_stack = gRspDramStack;
    end = (u64 *)gRdpOutputBufferEnd;
    task->dram_stack_size = SP_DRAM_STACK_SIZE8;
    task->data_ptr = gGfxTask1Dl;
    task->yield_data_ptr = NULL;
    task->yield_data_size = 0;
    task->output_buff_size = end;
}

/* gfx_init_task1 for the second task (gGfxTask2) and its display list */
void gfx_init_task2(OSTask_t *task) {
    u64 *end;

    gGfxTask2 = task;
    task->type = M_GFXTASK;
    task->ucode_boot = (u64 *) rspbootTextStart;
    task->output_buff = (u64 *)gRdpOutputBuffer;
    task->ucode_boot_size = (u8 *)rspbootTextEnd - (u8 *)rspbootTextStart;
    task->ucode_size = SP_UCODE_SIZE;
    task->ucode_data_size = SP_UCODE_DATA_SIZE;
    task->dram_stack = gRspDramStack;
    end = (u64 *)gRdpOutputBufferEnd;
    task->dram_stack_size = SP_DRAM_STACK_SIZE8;
    task->data_ptr = gGfxTask2Dl;
    task->yield_data_ptr = NULL;
    task->yield_data_size = 0;
    task->output_buff_size = end;
}

/* the third task (gGfxTask3): its own microcode, no DRAM stack */
void gfx_init_task3(OSTask_t *task) {
    u64 *end;

    gGfxTask3 = task;
    task->type = M_GFXTASK;
    task->ucode_boot = (u64 *) rspbootTextStart;
    task->output_buff = (u64 *)gRdpOutputBuffer;
    task->ucode_boot_size = (u8 *)rspbootTextEnd - (u8 *)rspbootTextStart;
    task->ucode_size = SP_UCODE_SIZE;
    task->ucode_data_size = SP_UCODE_DATA_SIZE;
    task->ucode = (u64 *) gspS2DEX2_fifoTextStart;
    task->ucode_data = (u64 *) gspS2DEX2_fifoDataStart;
    task->dram_stack = NULL;
    end = (u64 *)gRdpOutputBufferEnd;
    task->dram_stack_size = 0;
    task->data_ptr = gGfxTask3Dl;
    task->yield_data_ptr = NULL;
    task->yield_data_size = 0;
    task->output_buff_size = end;
}

/* Writes the fourth task's (gGfxTask4's) display list: like gfx_build_task3_dl's, on the frame
   buffer gfx_build_task1_dl does not draw to, with dl_draw_background_pass's pass, then the scissor
   and colour image at the frame's own size. */
void gfx_build_task4_dl(void) {
    Gfx *gdl = (Gfx *)gGfxTask4->data_ptr;

    gSPSegment(gdl++, 0, 0);
    gSPDisplayList(gdl++, gFrameSetupDl);
    gSPDisplayList(gdl++, gBgSetupDl);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 512,
                     gIsDrawingToFrameBuffer0 == 0 ? gFrameBuffer0 : gSecondFramebuffer);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, 512, gBgCopyHeight);
    if (gMoviePhase == 0) {
        gdl = dl_draw_background_pass(gdl, gIsDrawingToFrameBuffer0 == 0 ? gFrameBuffer0 : gSecondFramebuffer);
    }
    gDPPipeSync(gdl++);
    gDPSetScissor(gdl++, G_SC_NON_INTERLACE, 0, 0, gScreenWidth, gScreenHeight);
    gDPSetColorImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, gScreenWidth,
                     gIsDrawingToFrameBuffer0 == 0 ? gFrameBuffer0 : gSecondFramebuffer);
    gDPPipeSync(gdl++);
    gDPFullSync(gdl++);
    gSPEndDisplayList(gdl++);
    gGfxTask4->flags = OS_TASK_DP_WAIT | OS_TASK_LOADABLE;
    gGfxTask4->data_size = 0;
}

/* gfx_init_task3 for the fourth task (gGfxTask4) and its display list */
void gfx_init_task4(OSTask_t *task) {
    u64 *end;

    gGfxTask4 = task;
    task->type = M_GFXTASK;
    task->ucode_boot = (u64 *) rspbootTextStart;
    task->output_buff = (u64 *)gRdpOutputBuffer;
    task->ucode_boot_size = (u8 *)rspbootTextEnd - (u8 *)rspbootTextStart;
    task->ucode_size = SP_UCODE_SIZE;
    task->ucode_data_size = SP_UCODE_DATA_SIZE;
    task->ucode = (u64 *) gspS2DEX2_fifoTextStart;
    task->ucode_data = (u64 *) gspS2DEX2_fifoDataStart;
    task->dram_stack = NULL;
    end = (u64 *)gRdpOutputBufferEnd;
    task->dram_stack_size = 0;
    task->data_ptr = gGfxTask4Dl;
    task->yield_data_ptr = NULL;
    task->yield_data_size = 0;
    task->output_buff_size = end;
}

/* Startup: clears two frame buffers' worth from the lower one up, takes the RDP output buffer, sets up
   the four tasks and the work blocks. */
void gfx_init(OSTask_t *task0, OSTask_t *task1, OSTask_t *task2, OSTask_t *task3) {
    s32 none;
    s32 n;
    u16 *p;
    u8 *buf;

    asset_load_directory();
    select_video_mode(0xC);
    gRequestedVideoMode = none = -1;
    gBgPictureAddr = (s32) gBgImageBuffer0;
    screen_select_mode(0xC);
    vi_apply_special_features();
    osViBlack(1);
    n = gFrameBufWidth * gFrameBufHeight * 2;
    p = (u32) gFrameBuffer0 > gSecondFramebuffer ? (u16 *) gSecondFramebuffer : (u16 *) gFrameBuffer0;
    n--;
    if (n != none) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != -1);
    }
    topmem_set_align_mode(3);
    buf = new u8[0x3A98];
    gRdpOutputBuffer = buf;
    gRdpOutputBufferEnd = buf + 0x3A98;
    topmem_set_align_mode(1);
    gfx_init_task1(task0);
    gfx_init_task2(task1);
    gfx_init_task3(task2);
    gfx_init_task4(task3);
    tex_table_init();
    gPadHistoryHandle = new Pads;
    topmem_set_align_mode(3);
    gRoomHeap = topmem_alloc(0xAF800);
    gWorkHeap = (u8 *) topmem_alloc(0x5C000);
    topmem_set_align_mode(1);
}

/* sets up the two backgrounds' sizes and images (S2DEX uObjBg) and initialises them; the second
   shows gBgDepthImage, the first the picture at gBgPictureAddr scrolled by Scrl_y lines */
void bg_init_screens(void) {
    uObjBg *b0 = &gPictureBg;
    uObjBg *b1 = &gDepthBg;

    b0->s.imageW = 0x800;
    b0->s.frameW = 0x800;
    b1->s.imageW = 0x800;
    b1->s.frameW = 0x800;
    b1->s.imagePtr = (u64 *) gBgDepthImage;
    b0->s.imagePtr = (u64 *) (gBgPictureAddr - G.Scrl_y * (gScreenWidth << 1));
    b0->s.imageH = gBgCopyHeight << 2;
    b0->s.frameH = gBgCopyHeight << 2;
    b1->s.imageH = gBgCopyHeight << 2;
    b1->s.frameH = gBgCopyHeight << 2;
    guS2DInitBg(b0);
    guS2DInitBg(b1);
}

s32 screen_get_mode(void) {
    return gScreenMode;
}

char *gRdpBusNames[2] = {
    "XBUS",
    "FIFO",
};

ScreenMode gScreenModes[] = {
    { 344, 240, 12, 12, 0, 0, 104, 752, 35, 509 },
    { 352, 240, 16, 8, 17, 8, 89, 742, 27, 505 },
    { 384, 240, 16, 12, 17, 8, 93, 745, 27, 505 },
    { 420, 240, 16, 12, 17, 8, 93, 744, 27, 505 },
    { 380, 300, 16, 16, 17, 12, 93, 744, 33, 509 },
    { 412, 300, 16, 20, 19, 12, 96, 747, 33, 508 },
    { 448, 300, 16, 20, 19, 12, 99, 749, 32, 506 },
    { 480, 300, 16, 20, 19, 11, 99, 748, 30, 506 },
    { 420, 360, 16, 12, 19, 11, 96, 747, 34, 509 },
    { 452, 360, 12, 20, 19, 11, 104, 753, 34, 507 },
    { 480, 360, 12, 20, 20, 12, 104, 753, 35, 509 },
    { 440, 420, 12, 20, 10, 28, 104, 754, 50, 524 },
    { 472, 420, 24, 12, 10, 27, 94, 743, 50, 527 },
    { 512, 420, 24, 12, 10, 27, 92, 741, 50, 527 },
    { 512, 440, 24, 12, 10, 28, 92, 742, 49, 521 },
    { 512, 460, 24, 12, 9, 33, 93, 742, 50, 524 },
    { 512, 480, 24, 12, 9, 33, 93, 742, 48, 524 },
    { 548, 480, 24, 16, 9, 33, 99, 747, 48, 523 },
    { 576, 480, 28, 16, 9, 34, 97, 744, 48, 527 },
    { 608, 480, 28, 16, 9, 34, 97, 744, 48, 526 },
    { 640, 480, 28, 16, 9, 34, 97, 744, 48, 527 },
};

s32 gFixedPadChannel = 0;

s32 gGfxUnusedWord2 = 0;

s32 gSramEnabled = 1;

s32 gSaveCopyUnformatted = 1;

void screen_apply_vi_mode(s32 mode) {
    vi_build_mode(gScreenModes[mode].width, gScreenModes[mode].height,
                         gScreenModes[mode].border_left, gScreenModes[mode].border_right,
                         gScreenModes[mode].border_top, gScreenModes[mode].border_bottom,
                         gScreenModes[mode].h_start, gScreenModes[mode].h_end,
                         gScreenModes[mode].v_start, gScreenModes[mode].v_end,
                         gIsViAntialiased, gIsViDeflickered);
}

/* Steps down from record mode of gScreenModes to the first whose area (its size less its borders)
   fits in the gFrameBufWidth x gFrameBufHeight buffers, selects it and copies it out. */
void screen_select_mode(s32 mode) {
    u32 area = gFrameBufWidth * gFrameBufHeight;

    while (area < ((gScreenModes[mode].width - gScreenModes[mode].border_right - gScreenModes[mode].border_left) *
                         (gScreenModes[mode].height - gScreenModes[mode].border_bottom - gScreenModes[mode].border_top))) {
        mode--;
    }
    gScreenMode = mode;
    screen_apply_vi_mode(mode);
    cam_init_viewport();
    gBgRedrawRequested = 1;
    gBgCopyHeight = (gScreenWidth * gScreenHeight + 0x1FF) >> 9;
    bg_init_screens();
    gReapplyScreenMode = gScreenMode;
    gScreenModeWidth = gScreenModes[gScreenMode].width;
    gScreenModeHeight = gScreenModes[gScreenMode].height;
    gScreenModeBorderLeft = gScreenModes[gScreenMode].border_left;
    gScreenModeBorderRight = gScreenModes[gScreenMode].border_right;
    gScreenModeBorderTop = gScreenModes[gScreenMode].border_top;
    gScreenModeBorderBottom = gScreenModes[gScreenMode].border_bottom;
    gScreenModeHStart = gScreenModes[gScreenMode].h_start;
    gScreenModeHEnd = gScreenModes[gScreenMode].h_end;
    gScreenModeVStart = gScreenModes[gScreenMode].v_start;
    gScreenModeVEnd = gScreenModes[gScreenMode].v_end;
}

void gfx_skip_bg_pass(void) {
    if (gMoviesEnabled != 0) {
        gMoviePhase = 1;
    }
}

void screen_reapply_mode(void) {
    select_video_mode(gReapplyScreenMode);
    request_background_picture(gBgPictureFile);
    request_room_depth_redraw();
}

/* saves the current record into slot gScreenMode and applies the mode again */
void screen_store_mode(void) {
    gScreenModes[gScreenMode].width = gScreenModeWidth;
    gScreenModes[gScreenMode].height = gScreenModeHeight;
    gScreenModes[gScreenMode].border_left = gScreenModeBorderLeft;
    gScreenModes[gScreenMode].border_right = gScreenModeBorderRight;
    gScreenModes[gScreenMode].border_top = gScreenModeBorderTop;
    gScreenModes[gScreenMode].border_bottom = gScreenModeBorderBottom;
    gScreenModes[gScreenMode].h_start = gScreenModeHStart;
    gScreenModes[gScreenMode].h_end = gScreenModeHEnd;
    gScreenModes[gScreenMode].v_start = gScreenModeVStart;
    gScreenModes[gScreenMode].v_end = gScreenModeVEnd;
    screen_reapply_mode();
}

void gfx_apply_perf_sample_max(void) {
    sched_set_perf_sample_max(gGfxPerfSampleMax);
}

void gfx_set_rdp_output_buffers(void) {
    gRdpOutputBufferEnd = gRdpOutputBuffer + gRdpOutputBufferSize;
    gGfxTask1->output_buff = (u64 *) gRdpOutputBuffer;
    gGfxTask1->output_buff_size = (u64 *) gRdpOutputBufferEnd;
    gGfxTask2->output_buff = (u64 *) gRdpOutputBuffer;
    gGfxTask2->output_buff_size = (u64 *) gRdpOutputBufferEnd;
    gGfxTask3->output_buff = (u64 *) gRdpOutputBuffer;
    gGfxTask3->output_buff_size = (u64 *) gRdpOutputBufferEnd;
    gGfxTask4->output_buff = (u64 *) gRdpOutputBuffer;
    gGfxTask4->output_buff_size = (u64 *) gRdpOutputBufferEnd;
}

void rumble_request_init_fixed_pad(void) {
    gFixedPadInitRequest.done_queue = NULL;
    gFixedPadContRequest.kind = 2;
    gFixedPadContRequest.args = &gFixedPadInitRequest;
    gFixedPadInitRequest.channel = gFixedPadChannel;
    cont_send_request(&gFixedPadContRequest);
}

void rumble_request_pulses_fixed_pad(void) {
    gFixedPadRumbleRequest.done_queue = NULL;
    gFixedPadContRequest.kind = 3;
    gFixedPadContRequest.args = &gFixedPadRumbleRequest;
    gFixedPadRumbleRequest.channel = gFixedPadChannel;
    cont_send_request(&gFixedPadContRequest);
}

void bg_set_image(u16 use_second, u16 image_fmt, TexImageHeader *tim) {
    uObjBg *screen;

    if (use_second != 0) {
        screen = &gDepthBg;
        gDepthBgPalette.tlut.image = (u64 *) tim->palettes;
    } else {
        screen = &gPictureBg;
        gPictureBgPalette.tlut.image = (u64 *) tim->palettes;
        gBgPictureAddr = tim->texels;
    }
    screen->s.imagePtr = (u64 *) tim->texels;
    screen->s.imageFmt = image_fmt;
    if (image_fmt == 0) {
        screen->s.imageSiz = 2;
    } else if (image_fmt == 2) {
        screen->s.imageSiz = 1;
    }
    gDepthBg.s.scaleH = 0x400;
    gPictureBg.s.scaleH = 0x400;
    gDepthBg.s.scaleW = 0x400;
    gPictureBg.s.scaleW = 0x400;
    gDepthBg.s.imageYorig = 0;
    gPictureBg.s.imageYorig = 0;
    gDepthBg.s.imageW = 0x500;
    gPictureBg.s.imageW = 0x500;
    gDepthBg.s.frameH = 0x3C0;
    gPictureBg.s.frameH = 0x3C0;
    gDepthBg.s.imageH = 0x3C0;
    gPictureBg.s.imageH = 0x3C0;
    gDepthBg.s.frameW = 0x500;
    gPictureBg.s.frameW = 0x500;
}

/* Makes both screens 16-bit RGBA (imageSiz 2, imageFmt 0) and calls bg_init_screens. */
void bg_reset_screens(void) {
    uObjBg *b = &gDepthBg;
    uObjBg *a = &gPictureBg;
    s32 n = 2;

    b->s.imageSiz = n;
    a->s.imageSiz = n;
    b->s.imageFmt = 0;
    a->s.imageFmt = 0;
    bg_init_screens();
}

/* Shows the picture at pos as the first background, scrolled by Scrl_y lines, and gBgDepthImage as the second. */
void bg_set_frame_image(void *pos) {
    Global *g = &G;

    s32 scroll;

    gBgPictureAddr = (s32)pos;
    scroll = g->Scrl_y * (gScreenWidth << 1);
    gDepthBg.s.imagePtr = (u64 *) gBgDepthImage;
    gPictureBg.s.imagePtr = (u64 *) ((s32)pos - scroll);
}
