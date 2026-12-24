#ifndef EM29_H
#define EM29_H

#include "common.h"
#include "game.h"

/* The objects, parts and G are game.h's; this overlay's words from 0x2B4 are
   ENEMY_WORK.Free.em29. */

/* 0xE-byte element of Hold_tbl: a part index, a position and an angle. */
typedef struct HOLD_TBL {
    /* 0x0 */ u16 Parts_no;
    /* 0x2 */ s16 Pos_x;
    /* 0x4 */ s16 Pos_y;
    /* 0x6 */ s16 Pos_z;
    /* 0x8 */ u16 Dir_x;
    /* 0xA */ u16 Dir_y;
    /* 0xC */ u16 Dir_z;
} HOLD_TBL;

extern HOLD_TBL Hold_tbl[];

extern ObjMoveFunc Em29_pldm_tbl[];
/* Em29_Move calls one of each: the first table's handlers take only the work */
extern ObjFunc Em29_mv_br[];
extern ObjMoveFunc Em29_mv[];
extern ObjMoveFunc Em29_die[];

void Em29_die_ck(ENEMY_WORK *pEm);
void Dm_eff_em29(ENEMY_WORK *pEm, u32 Wep_no);
void Dm_eff_disp_em29(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Z);

#endif
