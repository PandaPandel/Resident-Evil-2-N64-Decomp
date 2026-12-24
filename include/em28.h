#ifndef EM28_H
#define EM28_H

#include "common.h"
#include "game.h"

/* The objects, parts, matrices, lights and G are game.h's; this overlay's words
   from 0x2B4 are ENEMY_WORK.Free.em28. */

extern ObjMoveFunc Em28_routine_0[];
extern s8 Em28_iki[];
extern s8 Em28_me_tate_d;
extern s8 Em28_me_yoko_d;
extern ObjMoveFunc Em28_Move_type[];
extern ObjFunc Em28_mv_br_type00[];
extern ObjMoveFunc Em28_mv_type00[];
extern ObjFunc Em28_mv_br_type01[]; /* no entries */
extern ObjMoveFunc Em28_dm[];
extern u8 Em28_Dm_cnt[][2];
extern ObjMoveFunc Pldamage_Em28_tbl[];
extern ObjMoveFunc Pldie_Em28_tbl[];

void Em28_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_firedm(ENEMY_WORK *pEm);
void Em28_ryudm(ENEMY_WORK *pEm);
void Em28_bomdm(ENEMY_WORK *pEm);
void em28_hit_effects_kind11(ENEMY_WORK *pEm);
void Em28_spdm(ENEMY_WORK *pEm, u8 Flg);
void Em28_mgdm(ENEMY_WORK *pEm);
void Em28_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_ude(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em28_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldamege_Em228(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

#endif
