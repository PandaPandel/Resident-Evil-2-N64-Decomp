#ifndef EM21_H
#define EM21_H

#include "common.h"
#include "game.h"

/* The objects, the parts, the matrices and G are game.h's; this overlay's own
   words from 0x2B4 are ENEMY_WORK.Free.em21. */

extern ObjMoveFunc Em21_routine_0[];
extern ObjFunc Em21_indoor_br[];
extern ObjMoveFunc Em21_indoor_mv[];
extern ObjFunc Em21_outdoor_br[];
extern ObjMoveFunc Em21_outdoor_mv[];
extern ObjMoveFunc Em21_dm[];
extern ObjMoveFunc Em21_sce_mv[];
extern ObjMoveFunc Em21_dead_mv[];
extern ObjMoveFunc Pldamage_Em21_tbl[];

void Em21_kage_set(ENEMY_WORK *pEm);
void Em21_lock_off_ck(ENEMY_WORK *pEm);

void Em21_mv_wait_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_r0_set(ENEMY_WORK *pEm, u32 Rno0, u32 Rno1);
void Em21_r1_set(ENEMY_WORK *pEm, u32 Rno1);
void Em21_sca_avoid_ck(ENEMY_WORK *pEm);
void Em21_attack_ck(ENEMY_WORK *pEm);
void Em21_pl_dead_ck(ENEMY_WORK *pEm);
void Em21_run_away_ck(ENEMY_WORK *pEm);
void Em21_set_flg_all(u32 Mask);
void Em_21_feather_call(ENEMY_WORK *pEm, s32 Num);
void Em21_atd_set(ENEMY_WORK *pEm, s32 Size);
void Pldamege_Em121(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_mv_quick_turn_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

void Em21_foot_set(ENEMY_WORK *pEm);
void Em_21_blood_call(ENEMY_WORK *pEm);

#endif
