#ifndef LIBGPU_H
#define LIBGPU_H

/* The PlayStation library's packets as the N64 has them, and the image header they point at. */

#include "common.h"

/* An image's box, corner and size, all signed (lh), as the PlayStation's RECT: what
   image_load_rect copies pixels into. BOX's sizes are read unsigned, so the two are
   different types in the game. */
typedef struct RECT {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 w;
    /* 0x6 */ s16 h;
} RECT;

/* An image's header (a TIM or E64 file's start): a sprite points at one (prim_draw_sprt's loads). */
typedef struct {
    /* 0x00 */ union {
        s32 w;   /* 1: 8-bit colour-indexed texels; 0 (or low byte 0xFF): 4-bit */
        u8 b[4]; /* prim_draw_tex_rect: a palette index and an alpha */
    } format;
    /* 0x04 */ u32 width;  /* the image's width in texels */
    /* 0x08 */ s32 height;
    /* 0x0C */ s32 num_colors; /* in each palette */
    /* 0x10 */ s32 num_palettes;
    /* 0x14 */ u8 *texels; /* the texels */
    /* 0x18 */ u8 *palettes; /* the palettes */
} TexImageHeader; /* size = 0x1C */

/* A polygon's or sprite's colour and code, read by the byte or whole. Code 2: semi-transparent. */
typedef union PrimColor {
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 code;
    } c;
    s32 w;
} PrimColor;

/* A textured sprite: Sony's SPRT without its tag word, the texture's header in the middle. The code picks the blend:
   0 and 3 tinted, 1 dark, 2 (and others) faded. */
typedef struct SPRT {
    /* 0x00 */ PrimColor col;
    /* 0x04 */ u16 x;
    /* 0x06 */ u16 y;
    /* 0x08 */ u8 u;
    /* 0x09 */ u8 v;
    /* 0x0A */ u16 clut; /* the palette's byte offset in the image's palettes */
    /* 0x0C */ TexImageHeader *tex;
    /* 0x10 */ u16 w;
    /* 0x12 */ u16 h;
} SPRT; /* size = 0x14 */

/* An 8x8 sprite: Sony's SPRT_8, changed the same way. */
typedef struct SPRT_8 {
    /* 0x00 */ PrimColor col;
    /* 0x04 */ u16 x;
    /* 0x06 */ u16 y;
    /* 0x08 */ u8 u;
    /* 0x09 */ u8 v;
    /* 0x0A */ u16 clut;
    /* 0x0C */ TexImageHeader *tex;
} SPRT_8; /* size = 0x10 */

/* A line in one colour (the PlayStation's LINE_F2, the tag gone). */
typedef struct LINE_F2 {
    /* 0x0 */ PrimColor col;
    /* 0x4 */ s16 x0;
    /* 0x6 */ s16 y0;
    /* 0x8 */ s16 x1;
    /* 0xA */ s16 y1;
    /* 0xC */ s32 unusedC;
} LINE_F2; /* size = 0x10 */

/* A flat textured quad: Sony's POLY_FT4 without its tag word, the texture's header after it. The two halfwords
   Sony leaves unused carry the depth and a flag. */
typedef struct POLY_FT4 {
    /* 0x00 */ PrimColor col;
    /* 0x04 */ s16 x0;
    /* 0x06 */ s16 y0;
    /* 0x08 */ u8 u0;
    /* 0x09 */ u8 v0;
    /* 0x0A */ u16 clut;
    /* 0x0C */ s16 x1;
    /* 0x0E */ s16 y1;
    /* 0x10 */ u8 u1;
    /* 0x11 */ u8 v1;
    /* 0x12 */ u16 tpage;
    /* 0x14 */ s16 x2;
    /* 0x16 */ s16 y2;
    /* 0x18 */ u8 u2;
    /* 0x19 */ u8 v2;
    /* 0x1A */ u16 depth;
    /* 0x1C */ s16 x3;
    /* 0x1E */ s16 y3;
    /* 0x20 */ u8 u3;
    /* 0x21 */ u8 v3;
    /* 0x22 */ u16 in_use; /* prim_draw_rects_by_texture skips a quad at 0, prim_draw_tex_rect clears it */
    /* 0x24 */ TexImageHeader *tex;
} POLY_FT4; /* size = 0x28 */

/* A textured quad with a colour per corner: Sony's POLY_GT4, changed the same way. */
typedef struct POLY_GT4 {
    /* 0x00 */ PrimColor col;
    /* 0x04 */ s16 x0;
    /* 0x06 */ s16 y0;
    /* 0x08 */ u8 u0;
    /* 0x09 */ u8 v0;
    /* 0x0A */ u16 clut;
    /* 0x0C */ PrimColor col1;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ PrimColor col2;
    /* 0x1C */ s16 x2;
    /* 0x1E */ s16 y2;
    /* 0x20 */ u8 u2;
    /* 0x21 */ u8 v2;
    /* 0x22 */ u16 pad2;
    /* 0x24 */ PrimColor col3;
    /* 0x28 */ s16 x3;
    /* 0x2A */ s16 y3;
    /* 0x2C */ u8 u3;
    /* 0x2D */ u8 v3;
    /* 0x2E */ u16 pad3;
    /* 0x30 */ TexImageHeader *tex;
} POLY_GT4; /* size = 0x34 */

/* A filled rectangle prim_draw_fill_rect draws: its colour and its 320x240 screen box. */
typedef struct TILE {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ union {
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } c;
        s32 w; /* fade_set_color_rect_first sets the colour as one word */
    } rgba;
    /* 0x08 */ union {
        struct {
            s16 x;
            u16 y;
            u16 w;
            u16 h;
        } s;
        s32 w[2]; /* the default {0, 0, 320, 240} is stored as two words */
    } box;
} TILE;

#endif
