#ifndef EM2E_H
#define EM2E_H

#include "common.h"
#include "game.h"

/* The objects, parts, lights and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em2e (EM2E_FREE), the children Em2e_Init spawns (kind 0x2F) use
   ENEMY_WORK.Free.em2f. Get_workm makes each part's Workm from its own M and its parent's Workm;
   Em2e_kage_move grows the shadow's sizes by 8 a frame. */

/* The handlers the dispatchers call through the rodata tables (Mv_struck00_tbl ...). */
/* The table Em2e_Move_flower calls by Flower_r0, with the object and its EM2E_FREE. */
typedef void (*Em2eSubFunc)(ENEMY_WORK *pEm, EM2E_FREE *pFp);

extern ObjMoveFunc Mv_struck00_tbl[];
extern ObjMoveFunc mv_poison_tbl[];
extern ObjMoveFunc mv_neck_tbl[];
extern ObjMoveFunc mv_fall_tbl[];
extern ObjMoveFunc move_catch_tbl[];
extern ObjMoveFunc gEm2eWaitEventTbl[];
extern ObjMoveFunc pldmg_tbl[];
extern ObjMoveFunc pldie_tbl[];
extern Em2eSubFunc move_flower_tbl[];
extern ObjMoveFunc em2e_dmg_tbl[];
extern ObjMoveFunc Em2e_routine_0[];
extern ObjMoveFunc em2e_move_tbl[];
ENEMY_WORK *Get_target_pl_em2e(ENEMY_WORK *pEm);
void Em2e_Pl_to_dmg(ENEMY_WORK *pPl, u8 dir);
void Em2e_Pl_to_die(ENEMY_WORK *pPl);

/* What Em2e_Init gives each child: its kind - 1 and four settings (8 bytes). */
typedef struct EM2E_HAND {
    /* 0x0 */ u8 No;
    /* 0x1 */ u8 Att;
    /* 0x2 */ u16 Fx;
    /* 0x4 */ u16 Fy;
    /* 0x6 */ u16 Fz;
} EM2E_HAND;

extern EM2E_HAND Hand_tbl[];
extern u8 Hand_set_tbl[];
extern u8 Type_rno_tbl[];
void Pldamage_Em22e(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em22e(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s16 Parts_to_pl(ENEMY_WORK *pEm, u32 No, s16 Rot, s32 *Dist);
void Get_workm(ENEMY_WORK *pEm);
void Oba_ck_em2e(ENEMY_WORK *pEm);
extern ObjMoveFunc em2e_die_tbl[];
s32 Hand_atck_ck(ENEMY_WORK *pEm);
void Em2e_Move_flower(ENEMY_WORK *pEm);
void Set_flower(ENEMY_WORK *pEm);
extern u8 poison_time_tbl[];
extern u8 fire_rnd_tbl[];
extern u8 no_atck_rnd[];
extern u8 combo_mark_rnd[];

/* Set_blood_em2e's table, indexed by its third argument (6 bytes an entry). */
typedef struct EM2E_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u16 Pal;
    /* 0x4 */ u16 Zoom;
} EM2E_BLOOD_TBL;

extern EM2E_BLOOD_TBL blood_id_tbl_em2e[];

/* one of the arm's hit spots: a part and the distance it reaches (Arm_hit_ck) */
typedef struct EM2E_HITSIZE {
    /* 0x0 */ u16 No;
    /* 0x2 */ s16 R;
} EM2E_HITSIZE;

extern EM2E_HITSIZE Arm_hit_size[4];

s32 Ck_schit_parts(ENEMY_WORK *pEm, u32 no, s32 r);

void Fire_die_ck(ENEMY_WORK *pEm);
void Em2e_Mv_rev00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_rev10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_kage_move(ENEMY_WORK *pEm);
void Mv_struck001_0(ENEMY_WORK *pEm);
void Em2e_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pcolor_dec_em2e(ENEMY_WORK *pEm);
void Em2e_Die_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s8 Arm_hit_ck(ENEMY_WORK *pEm);
s32 Arm_ck_main(ENEMY_WORK *pEm, ENEMY_WORK *pTg, u32 No, s32 R);
void Mv_rev00_0(ENEMY_WORK *pEm);
void Em2e_Mv_poison30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_atck_ck(ENEMY_WORK *pEm);
void Mv_walk00(ENEMY_WORK *pEm);
s16 Em2e_goto00_ck(ENEMY_WORK *pEm, s32 dx, s32 dz, s16 rot);
void Set_blood_em2e(ENEMY_WORK *pEm, u8 parts, u8 type);
void Em2e_dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_dmg_fire(ENEMY_WORK *pEm, u32 type, s32 max);
void Break_parts(ENEMY_WORK *pEm, u32 st, u32 ed);
void Em2e_Die_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Head_open_ck(ENEMY_WORK *pEm);
void Catch_pos_set(ENEMY_WORK *pEm, ENEMY_WORK *pTg, s32 Ofs);

#endif
