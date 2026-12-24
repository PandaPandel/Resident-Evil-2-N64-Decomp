#ifndef EM10_H
#define EM10_H

#include "common.h"
#include "game.h"

/* The objects, parts, matrices and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em10. */

/* The first table of a pair called back to back takes the object alone (Em10_Move_type00,
   as em2d's Em2d_Move_type00 calls Em2d_mv_br_type00). */

void obj_link_parts(ENEMY_WORK *pEm, s32 file);

extern u16 Em10_walk_rnd[];

extern ObjMoveFunc Em10_routine_0[];
extern ObjMoveFunc Em10_Move_type[];
extern ObjFunc Em10_mv_br_type00[];
extern ObjMoveFunc Em10_mv_type00[];
extern ObjFunc Em10_mv_br_type01[];
extern ObjMoveFunc Em10_mv_type01[];
extern ObjMoveFunc Em10_sce[];
extern ObjMoveFunc Pldamage_Em10_tbl[];
extern ObjMoveFunc Pldie_Em10_tbl[];
extern ObjMoveFunc Em10_die[][9];
extern ObjMoveFunc Em10_haidie[];
extern ObjMoveFunc Em10_haidm[];
extern ObjMoveFunc Em10_dm[][9];

void Em10_ude_down(ENEMY_WORK *pEm);
void Em10_Kahannsin_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Kubigoro(ENEMY_WORK *pEm);
void Em10_Firedm(ENEMY_WORK *pEm);
void Em10_Ryudm(ENEMY_WORK *pEm);
void Em10_Tudm(ENEMY_WORK *pEm);
void Em10_Spdm(ENEMY_WORK *pEm);
void Em10_die05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_die04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_die03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

void Em10_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em10_play_footstep_se(ENEMY_WORK *pEm);
void Em10_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_sce00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_sce01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldamege_Em110(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em110(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_water(ENEMY_WORK *pEm);

#endif
