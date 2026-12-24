#ifndef EM2B_H
#define EM2B_H

#include "common.h"
#include "boot_api.h"
#include "game.h"
#include "dm_esp.h"

/* The objects, parts, matrices, rooms and G are game.h's; this overlay's words
   from 0x2B4 are ENEMY_WORK.Free.em2b. ENEMY_WORK.Sce_free1 is the cutscene step another object moves on. */

extern DM_ESP2 Spark_tbl_em2b[];
void Dm_eff_spark_em2b(ENEMY_WORK *pEm);
void Dm_eff_blood_em2b(ENEMY_WORK *pEm, u32 No, s32 Id, s32 Type, s32 Zoom, s32 Flg);
void Dm_eff_0f_em2b(ENEMY_WORK *pEm);

extern ObjMoveFunc Em2b_routine_0[];
extern ObjMoveFunc Em2b_mv[];
extern ObjMoveFunc Em2b_damage[];
extern ObjMoveFunc Em2b_pldm_tbl[];

void Em2b_damage_ck(ENEMY_WORK *pEm);
s32 Em2b_att_ck2(ENEMY_WORK *pEm, u32 Parts_no, u16 Start, u16 End, u32 At_dis, u32 At_w);
void Em22b_Pldm(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_esp_w_em2b(ENEMY_WORK *pEm, s32 Id, s32 Type, s32 Zoom, s32 Cdir_y, s32 Parts_no, SVECTOR *pSvec);
void Set_esp_s(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec);

extern ObjFunc Em2b_mv_br[];

/* 0x14-byte element of Parts_fly: a part that comes off, and how it flies. */
typedef struct PARTS_FLY {
    /* 0x00 */ u16 Parts_no;
    /* 0x02 */ s16 Dir_y;
    /* 0x04 */ s16 Spd;
    /* 0x06 */ s16 Add;
    /* 0x08 */ s16 Spd_y;
    /* 0x0A */ s16 Timer;
    /* 0x0C */ s16 Cdirspd;
    /* 0x0E */ s16 Cdiradd;
    /* 0x10 */ s16 Cflg;
    /* 0x12 */ s16 Smoke_flg;
} PARTS_FLY;

extern PARTS_FLY Parts_fly[];
extern DM_ESP Flame_tbl_em2b[];
extern DM_ESP Blood_tbl_em2b[]; /* Dm_eff_blood_em2b's offsets */
extern ObjMoveFunc Em2b_die;

void Em2b_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_parts_fly_init(ENEMY_WORK *pEm);
void Em2b_parts_fly_move(ENEMY_WORK *pEm);
void Em2b_parts_smoke(ENEMY_WORK *pEm);
void Em2b_parts_fly_end(ENEMY_WORK *pEm, s16 x, s16 z);
void Em_explosion_set_em2b(ENEMY_WORK *pEm, s32 part_no);
void Pl_launcher_set(ENEMY_WORK *pEm, u32 Dis);

void Color_chg_em2b(ENEMY_WORK *pEm, s32 Num, s32 r, s32 g, s32 b);

#endif
