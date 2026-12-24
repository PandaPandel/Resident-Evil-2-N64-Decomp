#ifndef EM38_H
#define EM38_H

#include "common.h"
#include "game.h"

/* The objects, parts and G are game.h's (G.pPldamage_Em is indexed
   by an object's Id - 0x10). ENEMY_WORK.pKage_work is passed by address to Kage_work_set. */


extern ObjMoveFunc Em38_routine_0[];
extern ObjMoveFunc Em38_Move_type[];
extern ObjFunc Em38_mv_br_type00[];
extern ObjMoveFunc Em38_mv_type00[];
/* Tables with no entries: both stand at Em38_dm's address. */
extern ObjFunc Em38_mv_br_type01[];
extern ObjMoveFunc Em38_mv_type01[];
extern ObjMoveFunc Em38_dm[17 * 9]; /* by Routine_1 - 1 and Damage_no */
extern ObjMoveFunc Em38_die[];
extern ObjMoveFunc Pldamage_Em38_tbl[];
extern ObjMoveFunc Pldie_Em38_tbl[];
void Pldie_Em138(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldamege_Em138(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
