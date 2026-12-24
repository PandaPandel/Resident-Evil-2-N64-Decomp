#ifndef EM27_H
#define EM27_H

#include "common.h"
#include "game.h"

/* The objects, parts, lights and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em27. */

extern ObjMoveFunc Em27_routine_0[];
extern ObjFunc Em27_mv_br_type00[];
extern ObjMoveFunc Em27_mv_type00[];
extern ObjMoveFunc Em27_die[];
extern ObjMoveFunc Pldamage_Em27_tbl[];
extern ObjMoveFunc Pldie_Em27_tbl[];

void Em27_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Em27_gacha_ch(void);
void Em27_pl_on(ENEMY_WORK *pEm, u32 L, s16 Dir);
void Pldie_Em127(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldamege_Em227(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
