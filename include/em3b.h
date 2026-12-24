#ifndef EM3B_H
#define EM3B_H

#include "common.h"
#include "game.h"

/* The objects, parts, lights and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em3b (the code takes their address once and works through them). */

/* blood_id_tbl_em3b: 6-byte entries, as blood_id_tbl_em33. */
typedef struct EM3B_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u16 Pal;
    /* 0x4 */ u16 Zoom;
} EM3B_BLOOD_TBL; /* size = 0x6 */


extern ObjMoveFunc Em3b_routine_0[];
extern ObjMoveFunc em3b_move_tbl[];
extern ObjMoveFunc move_oya_tbl[];
extern ObjMoveFunc move_oya2_tbl[];
extern EM3B_BLOOD_TBL blood_id_tbl_em3b[];
void Em3b_Init_wall(ENEMY_WORK *pEm, s16 rx, s16 ry, s16 rz);
void Em3b_mv_move00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3b_mv_move10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Ck_total(ENEMY_WORK *pEm);
void Set_blood_em3b(ENEMY_WORK *pEm, u8 parts, u8 type);
ENEMY_WORK *Set_child(ENEMY_WORK *pEm, u32 Type, s32 Px, s32 Pz);
extern u8 set_int_tbl[];
extern u8 dieblood_type_tbl_em3b[];
extern u8 die_time_tbl[];

#endif
