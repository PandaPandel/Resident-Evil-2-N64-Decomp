#include "common.h"
#include "game.h"
#include "draw.h"
#include "gmath.h"
#include "main.h"
#include "player.h"
#include "room.h"
#include "sched.h"
#include "devmenu.h"

typedef struct Pr2Record {
    /* 0x00 */ u16 flag_no;
    /* 0x02 */ u16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 depth;
    /* 0x08 */ u16 width;
    /* 0x0A */ u16 height;
} Pr2Record;

static Pr2Record *gPr2Records[128];
static u16 gPr2SourceWidth;
static u16 gPr2SourceHeight;
static f32 gPr2ScaleX;
static f32 gPr2ScaleY;
static s32 gPr2RecordCount;
static TexImageHeader gPr2Image;
static u8 gPr2Unused[0x10]; /* not read anywhere */

POLY_FT4 gPr2ImageQuad = {
    { { 0xFF, 0xFF, 0xFF, 0 } },
    0x4F, 0x2A, 0, 0, 0,
    0xEE, 0x2A, 0x9F, 0, 0,
    0x4F, 0x85, 0, 0x5B, 0xFFFF,
    0xEE, 0x85, 0x9F, 0x5B, 0,
    &gPr2Image
};

s32 gPr2UnusedWord = 0;

f32 gPr2DepthScale = 32.0f;

s32 gPr2UnusedWord2 = 0;

u16 gPr2UnusedColors[16] = {
    0xF801, 0x7801, 0x3801, 0xFFC1, 0x7BC1, 0x39C1, 0x3F, 0x1F, 0xF, 0xF83F, 0xF81F, 0xF80F,
    0x7C1, 0x3C1, 0x1C1, 0x780F,
};

/* Draws the current cut's image records whose event flag is on through gPr2ImageQuad. */
void room_draw_pr2_images(void) {
    u32 *flags;
    s32 i;
    s32 data;
    s32 x;
    f32 scale;

    prim_reset_state_cache();
    scale = 1.0714285f;
    if (gPr2Image.palettes != 0 && (G.System_flg & SYS_IN_GAME) &&
        (data = G.pRoom->pRcut[G.Cut_no].pSp) != -1) {
        flags = G.Pri_be_flg[G.Cut_no];
        for (i = 0; i < gPr2RecordCount; i++) {
            Pr2Record *rec = gPr2Records[i];

            if (rec == NULL) {
                continue;
            }
            data = (s32)((u8 *)rec + 0x13) & ~7;
            if (Flg_ck(flags, rec->flag_no & PR2_FLAG_NO_MASK) != 0) {
                gPr2Image.texels = (u8 *)data;
                gPr2ImageQuad.u1 = gPr2ImageQuad.u3 = gPr2Image.width = rec->width;
                x = rec->x + gPr2ImageQuad.u3;
                gPr2ImageQuad.x1 = gPr2ImageQuad.x3 = x;
                gPr2ImageQuad.v2 = gPr2ImageQuad.v3 = gPr2Image.height = rec->height;
                gPr2ImageQuad.y2 = gPr2ImageQuad.y3 = (u16)((rec->y + (gPr2Image.height & 0xFF)) * scale);
                gPr2ImageQuad.x0 = gPr2ImageQuad.x2 = rec->x;
                gPr2ImageQuad.depth = rec->depth;
                gPr2ImageQuad.y0 = gPr2ImageQuad.y1 = (u16)(rec->y * scale);
                G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, &gPr2ImageQuad, 1);
            }
        }
    }
}

/* Packs an 18-bit depth z into 16 bits: a 3-bit exponent (the leading ones) over an 11-bit mantissa. */
s32 zbuf_pack_depth(s32 z) {
    s32 mant;
    s32 exp;

    exp = 0;
    if (z <= 0x1FFFFU) {
        mant = ((u32)z >> 6) & 0x7FF;
    } else {
        exp = 1;
        if (z <= 0x2FFFFU) {
            mant = ((u32)z >> 5) & 0x7FF;
        } else {
            exp = 2;
            if (z <= 0x37FFFU) {
                mant = ((u32)z >> 4) & 0x7FF;
            } else {
                exp = 3;
                if (z <= 0x3BFFFU) {
                    mant = ((u32)z >> 3) & 0x7FF;
                } else {
                    exp = 4;
                    if (z <= 0x3DFFFU) {
                        mant = ((u32)z >> 2) & 0x7FF;
                    } else {
                        exp = 5;
                        if (z <= 0x3EFFFU) {
                            mant = ((u32)z >> 1) & 0x7FF;
                        } else {
                            exp = 6;
                            if (z > 0x3F7FFU) {
                                exp = 7;
                            }
                            mant = z & 0x7FF;
                        }
                    }
                }
            }
        }
    }
    exp <<= 13;
    mant <<= 2;
    mant |= exp;
    return mant & 0xFFFF;
}

u16 zbuf_depth_from_distance(f32 x) {
    x *= gPr2DepthScale;
    if (x < 512.0) {
        x = 512.0f;
    }
    x = -x;
    return (u16)zbuf_pack_depth((s16)((x * gProjDepthScale + gProjDepthOffset) / -x * 16352.0f + 16352.0f) << 3);
}

/* The current cut's PR2 file: the source size, a record count, then the records, last one first. With write_depth,
   each record whose event flag is on has its runs drawn into the depth buffer, scaled from the source's size to the
   screen (a run byte's top bit: skip that many pixels). Without it, gPr2Records gets the records that hold pixels
   (PR2_PLAIN_PIXELS), NULL for the others, and gPr2Image the place of the palettes behind them. */
void room_draw_pr2_depth(u8 write_depth) {
    u32 *flags;
    u8 *p;
    Pr2Record *rec;
    s32 n;
    u16 x0;
    u16 x;
    u16 y;
    u16 xend;
    u16 yend;
    u16 top;
    u16 depth;
    u32 run;
    u16 *px;

    if ((G.System_flg & (SYS_ENDING | SYS_IN_GAME)) == SYS_IN_GAME) {
        p = (u8 *)G.pRoom->pRcut[G.Cut_no].pSp;
        if ((s32)p != -1) {
            gPr2SourceWidth = *(u16 *)p;
            p += 2;
            gPr2SourceHeight = *(u16 *)p;
            p += 2;
            n = *(u16 *)p;
            p += 2;
            gPr2RecordCount = n;
            flags = G.Pri_be_flg[G.Cut_no];
            gPr2ScaleX = (f32)gScreenWidth / (f32)gPr2SourceWidth;
            gPr2ScaleY = (f32)gScreenHeight / (f32)gPr2SourceHeight;
            if (write_depth) {
                while (n--) {
                    s32 on;

                    rec = (Pr2Record *)p;
                    on = Flg_ck(flags, rec->flag_no & PR2_FLAG_NO_MASK);
                    p += 12;
                    if ((s16)rec->flag_no & PR2_PLAIN_PIXELS) {
                        p = (u8 *)((s32)(p + 7) & ~7);
                        p += rec->width * rec->height;
                    } else {
                        gPr2Records[n] = NULL;
                        x0 = rec->x;
                        if ((s16)rec->x < 0) {
                            x0 = 0;
                        }
                        x = x0;
                        top = rec->y;
                        if (rec->y < 0) {
                            top = 0;
                        }
                        y = top;
                        depth = zbuf_depth_from_distance(rec->depth) | 1;
                        xend = rec->width + x0;
                        yend = rec->height + y;
                        for (; y < yend; y++) {
                            while (x != xend) {
                                u16 sx;
                                u16 cx;
                                u16 ex;
                                u16 ey;
                                u16 cy;

                                run = *p++;
                                if (run & PR2_RUN_SKIPPED) {
                                    run &= PR2_RUN_LENGTH_MASK;
                                    x += run;
                                    continue;
                                }
                                if (on == 0) {
                                    x += run;
                                    continue;
                                }
                                cy = y;
                                ex = x + run;
                                cx = sx = (f32)x * gPr2ScaleX;
                                ex = (f32)ex * gPr2ScaleX;
                                ey = (f32)(cy + 1) * gPr2ScaleY;
                                cy = (f32)cy * gPr2ScaleY;
                                while (cy++ < ey) {
                                    px = (u16 *)(gBgDepthImage + cx * 2 + cy * gScreenWidth * 2);
                                    do {
                                        if (depth < *px) {
                                            *px = depth;
                                        }
                                        px++;
                                    } while (cx++ < ex);
                                    cx = sx;
                                }
                                x += run;
                            }
                            x = x0;
                        }
                    }
                    if ((s32)p & 1) {
                        p++;
                    }
                }
            } else {
                gPr2Image.num_colors = 0x100;
                gPr2Image.palettes = 0;
                gPr2Image.num_palettes = 1;
                gPr2Image.format.w = 1;
                while (n--) {
                    rec = (Pr2Record *)p;
                    gPr2Records[n] = rec;
                    p += 12;
                    if ((s16)rec->flag_no & PR2_PLAIN_PIXELS) {
                        gPr2Image.palettes = 1;
                        p = (u8 *)((s32)(p + 7) & ~7);
                        p += rec->width * rec->height;
                    } else {
                        gPr2Records[n] = NULL;
                        x0 = rec->x;
                        if ((s16)rec->x < 0) {
                            x0 = 0;
                        }
                        x = x0;
                        top = rec->y;
                        if (rec->y < 0) {
                            top = 0;
                        }
                        y = top;
                        xend = rec->width + x0;
                        yend = rec->height + y;
                        for (; y < yend; y++) {
                            while (x != xend) {
                                run = *p++;
                                if (run & PR2_RUN_SKIPPED) {
                                    run &= PR2_RUN_LENGTH_MASK;
                                }
                                x += run;
                            }
                            x = x0;
                        }
                    }
                    if ((s32)p & 1) {
                        p++;
                    }
                }
                p = (u8 *)((s32)(p + 7) & ~7);
                if (gPr2Image.palettes != 0) {
                    gPr2Image.palettes = p;
                }
            }
        }
    }
}

/* A packed record, as it stands in the file: bits 14-15 of depth are bits 8-9 of x and bit 13 is bit 8 of y. The
   record's pixels follow it: one byte each when flag_no has PR2_PLAIN_PIXELS, else run lengths. */
typedef struct Pr2PackedRecord {
    /* 0x0 */ u16 flag_no;
    /* 0x2 */ u8 x;
    /* 0x3 */ u8 y;
    /* 0x4 */ u16 depth;
    /* 0x6 */ u8 width;
    /* 0x7 */ u8 height;
} Pr2PackedRecord;

/* Unpacks the PR2 file at data (size bytes), in place, and returns its new size: the picture's width, height and record
   count, then each record as a Pr2Record with its pixels, then a palette of 0x100 colors when a record has plain
   pixels. A plain-pixel record's depth is turned from a distance into the z buffer's. The result is written behind the
   file first, then copied down over it. */
s32 room_unpack_pr2(u8 *data, s32 size) {
    u16 palette = 0;
    u8 *src = data;
    u8 *dst = (u8 *)((s32)(src + size + 7) & ~7);
    u8 *start = dst;
    s32 n;
    s32 x0;
    s32 y0;
    u32 width;
    u32 height;
    u16 row_x;
    u16 rec_depth;
    u16 x;
    u16 y;
    u16 xend;
    u16 yend;
    s32 i;
    s32 len;
    u32 run;

    *(u16 *)dst = *(u16 *)src;
    src += 2;
    dst += 2;
    *(u16 *)dst = *(u16 *)src;
    src += 2;
    dst += 2;
    n = *(u16 *)src;
    src += 2;
    *(u16 *)dst = n;
    dst += 2;
    while (n--) {
        Pr2PackedRecord *packed = (Pr2PackedRecord *)src;
        Pr2Record *rec;
        u32 depth;

        src += 8;
        rec = (Pr2Record *)dst;
        dst += 12;
        depth = packed->depth;
        x0 = packed->x;
        y0 = packed->y;
        width = packed->width;
        height = packed->height;
        x0 |= (depth & 0xC000) >> 6;
        x = x0;
        y0 |= (depth & 0x2000) >> 5;
        y = y0;
        xend = width + x0;
        rec->flag_no = packed->flag_no;
        depth &= 0x1FFF;
        rec->x = x0;
        rec->y = y0;
        rec->depth = depth;
        rec->width = width;
        rec->height = height;
        yend = height + y0;
        row_x = x0;
        rec_depth = depth;
        if ((s16)packed->flag_no & PR2_PLAIN_PIXELS) {
            s32 z = rec_depth << 5;

            palette = 1;
            if (z < 512.0) {
                z = 0x200;
            }
            z = -z;
            dst = (u8 *)((s32)(dst + 7) & ~7);
            rec->depth = (s16)((z * gProjDepthScale + gProjDepthOffset) / -z * 16352.0f + 16352.0f);
            for (; y < yend; y++) {
                for (; x != xend; x++) {
                    *dst++ = *src++;
                }
                x = row_x;
            }
        } else {
            for (; y < yend; y++) {
                while (x != xend) {
                    run = *src;
                    run &= PR2_RUN_LENGTH_MASK;
                    *dst++ = *src++;
                    x += run;
                }
                x = row_x;
            }
        }
        if ((s32)src & 1) {
            src++;
            dst++;
        }
    }
    if (palette) {
        palette = 0x100;
        dst = (u8 *)((s32)(dst + 7) & ~7);
        for (; palette; palette--) {
            *(u16 *)dst = *(u16 *)src;
            src += 2;
            dst += 2;
        }
    }
    len = dst - start;
    dst = start;
    src = data;
    i = len;
    while (i--) {
        *src++ = *dst++;
    }
    return len;
}
