#ifndef EM31_H
#define EM31_H

#include "common.h"
#include "game.h"

/* The objects, parts, matrices, poses and G are game.h's; this overlay's words
   from 0x2B4 are ENEMY_WORK.Free.em31. A part's Workm is what Esp_call and
   CompM take; M is each part's own matrix. */

/* The handlers em31's dispatchers call through the rodata tables. */

extern ObjMoveFunc Em31_Move_type[];
extern ObjMoveFunc Pldamage_Em31_tbl[];
extern ObjMoveFunc Pldie_Em31_tbl[];

/* Em31_core_me_sa's table, by Me_r_0: the object and one of its parts. */
extern void (*Em31_core_me_sa_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
extern ObjFunc Em31_mv_br_type00[];
extern ObjFunc Em31_mv_br_type01[];
extern ObjFunc Em31_mv_br_type02[];
extern ObjMoveFunc Em31_mv_type00[];
extern ObjMoveFunc Em31_mv_type01[];
extern ObjMoveFunc Em31_mv_type02[];
/* x and z (s16 each) of the spots Em31_mv08_br puts the object on, by Sce_free0 & 0xF. */
extern s16 Em31_mv08_pod[][2];

void Em31_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em31_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em31_mgdm(ENEMY_WORK *pEm);
extern ObjMoveFunc Em31_routine_0[];
extern s8 Em31_iki[];
extern s8 Em31_me_tate_d;
extern s8 Em31_me_yoko_d;
s32 Em31_Tume_color(ENEMY_WORK *pEm);
void Em31_firedm(ENEMY_WORK *pEm);
void Em31_ryudm(ENEMY_WORK *pEm);
void Em31_bomdm(ENEMY_WORK *pEm);
void em31_spawn_rocket_hit(ENEMY_WORK *pEm);
void Em31_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em31_hand(ENEMY_WORK *pEm, MATRIX *pM);
void Em31_hand_left(ENEMY_WORK *pEm, MATRIX *pM);
void Em31_spdm(ENEMY_WORK *pEm);
void Em31_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
