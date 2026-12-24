#ifndef EM3E_H
#define EM3E_H

#include "common.h"
#include "game.h"

/* The object, its light and G are game.h's; this overlay's words from 0x2B4 are
   ENEMY_WORK.Free.em3e. */

extern ObjMoveFunc Em3e_routine_0[];
void Em3e_init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3e_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3e_wait(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3e_sce(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
