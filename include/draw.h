#ifndef DRAW_H
#define DRAW_H

/* Drawing by the RDP: the PlayStation's packets as the N64 has them, sprites, and the queue of models. */

#include "common.h"
#include "game.h"
#include "gmath.h"
#include "libgpu.h"

/* four u/v pairs in a row at 0x48 (prim_set_uv4_packed) */
typedef struct PrimPackedUV {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ s8 u0;
    /* 0x49 */ s8 v0;
    /* 0x4A */ s8 u1;
    /* 0x4B */ s8 v1;
    /* 0x4C */ s8 u2;
    /* 0x4D */ s8 v2;
    /* 0x4E */ s8 u3;
    /* 0x4F */ s8 v3;
} PrimPackedUV;

typedef struct TexEntry {
    /* 0x0 */ s32 handle; /* handle; its low 7 bits are the index */
    /* 0x4 */ s32 first_tex; /* the texture file; in a free entry the next free index */
    /* 0x8 */ struct DrawNode *nodes; /* the nodes hung on this entry */
    /* 0xC */ s32 second_tex;
} TexEntry; /* size = 0x10 */

/* gTexTable: a header, then 128 0x10-byte entries from +0x24 (draw_queue_reset). */
typedef struct TexTable {
    /* 0x00 */ s32 serial;
    /* 0x04 */ s32 free_head; /* first free index */
    /* 0x08 */ s32 node_count;
    /* 0x0C */ u8 padC[0x10 - 0xC];
    /* 0x10 */ s32 used_count; /* entries in use */
    /* 0x14 */ u32 used_bits[4]; /* one bit per entry in use */
    /* 0x24 */ TexEntry entries[128];
} TexTable;

/* prim_draw.cpp */
extern Gfx gFrameSetupDl[];
extern Gfx gBgSetupDl[];
extern Gfx gFrameSetupPerspDl[];
void prim_reset_state_cache(void);
Gfx *prim_draw_sprt(Gfx *gdl, SPRT *p, u16 draw_w, u16 draw_h);
void prim_set_semitrans_sprt(SPRT *p, s32 on);
s32 tim_load(s32 buf, TexImageHeader *dst, s32 file_id, s32 unused);
void gte_set_rot_matrix(u16 (*)[3]); /* copies a rotation to gGteMatrix */
void gte_set_trans_matrix(MATRIX *mtx); /* copies a translation to gGteMatrix */
Gfx *prim_draw_poly_ft4(Gfx *gdl, POLY_FT4 *p, u8 flag);
void gte_rot_trans_pers_tri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2); /* RotTransPers3's transform */
void gte_get_dist_to_view_point(s32 *out);
void gte_store_sxy(s32 *sxy);
s16 gte_get_depth_cue(void);
void gte_store_sxy3(s32 *sxy0, s32 *sxy1, s32 *sxy2);
Gfx *prim_draw_poly_gt4(Gfx *gdl, POLY_GT4 *p);
Gfx *prim_draw_line_f2(Gfx *gdl, LINE_F2 *p);
void prim_set_uv4_gt4(POLY_GT4 *p, u16 u0, u16 v0, u16 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3);
void gte_rot_trans_pers(SVECTOR *vec); /* transforms one point (gte_rot_trans_pers3) */
extern u16 gIsPrimPipeSynced;
extern s32 gPrimLastColor;
extern s32 gPrimLastTexFormat;
extern s32 gPrimLoadedTexKey;
extern s32 gPrimLoadedPalette;
Gfx *prim_draw_sprt8(Gfx *gdl, SPRT_8 *sprite);
Gfx *prim_draw_sprt_list(Gfx *gdl, SPRT *p, SPRT *end);
Gfx *prim_draw_fill_rect(Gfx *gdl, TILE *r);
/* the sprite records from the second to the third */
Gfx *prim_draw_rects_by_texture(Gfx *gdl, POLY_FT4 *p, POLY_FT4 *end);
void image_load_rect(void *image, RECT *r, s32 pixels);
void image_move_rect(void *image, RECT *r, u16 x, u16 y);
void prim_set_rgb_sprt(SPRT *p, s32 r, s32 g, s32 b);
void prim_set_wh_sprt(SPRT *p, u16 w, u16 h); /* St_disp_itp passes s16s by lhu */
void prim_set_uv_sprt(SPRT *p, u16 u, u16 v); /* St_disp_filesel masks its arguments with 0xFFFF */
void prim_set_xy0(SPRT *p, u16 x, u16 y);
void prim_set_xy2_line(LINE_F2 *p, s32 x0, s32 y0, s32 x1, s32 y1);
void prim_set_xy4_ft4(POLY_FT4 *p, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3);
void prim_set_uv4_ft4(POLY_FT4 *p, u16 u0, u16 v0, u16 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3);
void prim_set_uv_wh_sprt(SPRT *p, s8 u, s8 v, s16 w, s32 h);
void prim_set_uvwh_ft4(POLY_FT4 *p, u16 u, u16 v, u16 w, u16 h); /* its fifth argument is read with lhu */
void prim_set_rgb_ft4(POLY_FT4 *p, s32 r, s32 g, s32 b);
void prim_set_rgb_line(LINE_F2 *p, s32 r, s32 g, s32 b);
void prim_set_rgb_rect(TILE *p, s32 r, s32 g, s32 b);
void prim_set_semitrans_rect(TILE *p, s32 on);
void prim_set_semitrans_ft4(POLY_FT4 *p, s32 on);
void prim_set_semitrans_line(LINE_F2 *p, s32 on);

/* draw_queue.cpp */
s32 load_texture_grid_two_rows(s32 addr, s32 **files_out, s32 **handles_out, s32 anim, DrawBlock *block);
extern s32 gDrawQueueFlags; /* bit 0: set while Mirror_trans draws */
void tex_entries_free_range(u8 *lo, u8 *hi, char *unused); /* the third: a name ("Door", Door_exit) or NULL */
void part_select_tex_row(ENEMY_WORK *pEm, PARTS_W *part, s32 row);
void draw_queue_part(PARTS_W *part, DrawBlock *block, s32 owner);
void draw_queue_block(DrawBlock *block);
void draw_queue_reset(void);
s32 load_texture_grid(s32 addr, s32 **files_out, s32 **handles_out, s32 anim, DrawBlock *block);
s32 model_drop_tex_refs_past_grid(DrawBlock *block, s32 anim);
void tex_table_init(void);
void draw_queued_nodes(void);
extern s32 gTexBlendLevel;
extern s32 gDrawQueueUnused1;
extern s32 gDrawQueueUnused2;
extern TexTable gTexTable;
void part_select_block_tex_row(DrawBlock *block, PARTS_W *part, s32 row);

static inline void draw_queue_set_unused2(s32 mode) {
    gDrawQueueUnused2 = mode;
}

#endif
