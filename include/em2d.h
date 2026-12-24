#ifndef EM2D_H
#define EM2D_H

#include "common.h"
#include "game.h"

/* The objects, parts and G are game.h's; this overlay's words from 0x2B4 are
   ENEMY_WORK.Free.em2d. */

/* Em2d_routine_0's Kan and Seq are ENEMY_WORK.pKan_t_ptr and pSeq_t_ptr, handed on to Joint_move; the player's own
   routine (Pldamege_Em22d) gets pSub1_kan_t_ptr and pSub1_seq_t_ptr */

extern ObjMoveFunc Em2d_routine_0[];
extern u8 Se_call;

/* Two rows of seven part indices (row = ENEMY_WORK.Type & 1). */
extern u8 P_hand[][7];
extern ObjMoveFunc Em2d_Move_type[];
/* Em2d_Move_type00 / Em2d_Move_type01 call one of each pair; the first's handlers take only the work */
extern ObjFunc Em2d_mv_br_type00[];
extern ObjMoveFunc Em2d_mv_type00[];
extern ObjFunc Em2d_mv_br_type01[];
extern ObjMoveFunc Em2d_mv_type01[];
extern ObjMoveFunc Em2d_dm[];
extern ObjMoveFunc Em2d_die[];
extern ObjMoveFunc Pldamage_Em2d_tbl[];

void Hand_display(ENEMY_WORK *pEm, u8 L_r, u8 On_off);
void Pldamege_Em22d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
