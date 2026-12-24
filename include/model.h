#ifndef MODEL_H
#define MODEL_H

/* The models: a skeleton's poses (joint.cpp), the parts drawn from them, and the vertices blended between two
   (sabun.cpp). */

#include "common.h"
#include "game.h"
#include "draw.h"

/* A model drawn on its own (the file menu's St.Fmodel). */
typedef struct MODEL_WORK {
    /* 0x000 */ s32 Attribute;
    /* 0x004 */ MATRIX M;
    /* 0x024 */ s16 Old_x;
    /* 0x026 */ s16 Old_y;
    /* 0x028 */ s16 Old_z;
    /* 0x02A */ s16 Old_x2;
    /* 0x02C */ s16 Old_y2;
    /* 0x02E */ s16 Old_z2;
    /* 0x030 */ u16 dummy00;
    /* 0x034 */ MATRIX Workm;
    /* 0x054 */ SVECTOR Cdir;
    /* 0x05C */ s32 Poly_rgb;
    /* 0x060 */ MATRIX *pSuper;
    /* 0x064 */ u8 pad64[0x68 - 0x64];
    /* 0x068 */ DrawBlock block;
} MODEL_WORK; /* size = 0x110 */

/* A sprite's 4-byte record (Esp_trans_main, Esp_trans_3d): texture u, v, then an x, y offset. */
typedef struct {
    /* 0x0 */ u8 U;
    /* 0x1 */ u8 V;
    /* 0x2 */ s8 Ofsx;
    /* 0x3 */ s8 Ofsy;
} SPRITEGp;

/* An 8-byte record at ESP_WORK.pAnmseq, picked by Anm_cnt (Eff_sprt_trans). */
typedef struct {
    /* 0x0 */ u8 pGp; /* the first SPRITEGp */
    /* 0x1 */ u8 nSpr; /* how many */
    /* 0x2 */ u8 Time;
    /* 0x3 */ u8 Twh;
    /* 0x4 */ s16 Hotx;
    /* 0x6 */ s16 Hoty;
} SSEQUENCE;

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 count;
    /* 0x08 */ TMD_MEM recs[1];
} TmdHeader;

/* The sprites' primitives, two halves of one frame each (only the first is filled). */
typedef struct TRANS {
    /* 0x0000 */ POLY_FT4 Prim_poly_ft4[2][0x180];
    /* 0x7800 */ POLY_FT4 *pPoly_ft4_keep; /* the end of what was filled */
} TRANS;

/* joint.cpp */
void Joint_trans2(ENEMY_WORK *pEm, PARTS_W *part, s32 flags, Vec3i *pos); /* draws the parts */
s32 Joint_move(ENEMY_WORK *pEm, u32 Kan_t_ptr, u32 Seq_t_ptr, u32 Late_flg);
s32 Joint_move2(ENEMY_WORK *pEm, u32 Kan_t_ptr, u32 Seq_t_ptr, u32 Late_flg);
PARTS_W *PartsWork_set(ENEMY_WORK *pEm, PARTS_W *work_top);
s32 PartsWork_link(ENEMY_WORK *pEm, PARTS_W *Packet_top, s32 pKan_t_ptr, u32 Flg);
void HMatrix(MATRIX *pM0, MATRIX *pM1, MATRIX *pM2, u32 Late);
void Init_Parts_work(ENEMY_WORK *pEm);
s32 Joint_move_p(JOINT_P *pJp, u32 Kan_t_ptr, u32 Seq_t_ptr, u32 Late_flg);
s32 obj_step_anim_frame(ENEMY_WORK *pEm, u32 Seq_t_ptr);
void Parts_bomb(PARTS_W *pP_ptr);
void Parts_ryu(PARTS_W *pP_ptr);

/* trans.cpp */
void Trans_work_init(void);
void Trans_pointer_set(void);
extern TRANS Trans;
extern TexImageHeader gEspTextures[64]; /* the effects' images (the room's E64 files) */
void Eff_sprt_trans(void);
void Prim_trans(void);

/* md_sub.cpp */
void Mirror_trans(ENEMY_WORK *pEm);
void mirror_flag_hidden_parts(ENEMY_WORK *pEm);
void MulLMatrix(MATRIX *lwm, MATRIX *klwm, MATRIX *nlm);
u8 Mirror_in_view(RCUT *pV0, u8 flg, Vec3i *pos); /* is the point inside? */
extern s16 Bomb_tbl[2][30];
void part_push_vertices_along_normals(DrawBlock *block, PARTS_W *part);
void Parts_work_cp(ENEMY_WORK *pEm);
void Late_set(MODEL_WORK *pMw, u16 Late); /* empty */
void Mirror_view(RCUT *pV0, RCUT *pV1, u8 flg, s16 mxz);
void mirror_weapon_change_stub(ENEMY_WORK *pPl);
void Mirror_matrix_set(void);

/* sabun.cpp */
void Sa_parts_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Sa_parts_offset_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Sa_dat_set(ENEMY_WORK *pEm, u8 *pSa);
void sabun_apply_vert_pose(ENEMY_WORK *pEm, PARTS_W *part, ModelHeader *model, PoseHeader *pose);

#endif
