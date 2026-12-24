#ifndef EM26_H
#define EM26_H

#include "common.h"
#include "game.h"

/* The objects, parts, lights and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em26 (EM26_FREE), cleared as ENEMY_WORK.Free.w. */

/* blood_id_tbl_em26: 6-byte entries Set_blood_em26 picks with its third argument. */
typedef struct EM26_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u16 Dir;
    /* 0x4 */ u16 Zoom;
} EM26_BLOOD_TBL;

extern ObjMoveFunc Em26_routine_0[];
extern u8 routine_tbl[];
extern ObjMoveFunc em26_move_tbl[];
extern ObjFunc mv_walk_tbl[];
extern u8 dieblood_type_tbl[];
extern EM26_BLOOD_TBL blood_id_tbl_em26[];

void Em26_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Mv_dummy(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Mv_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Mv_walk00(ENEMY_WORK *pEm);
void Em26_Mv_walk10(ENEMY_WORK *pEm);
void Em26_Mv_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Mv_jump(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Mv_swim(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_dm00(ENEMY_WORK *pEm);
void Em26_dm01(void);
void Em26_dm02(void);
void Em26_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Die10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em26_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldamage_Em126(void);
s32 Em26_atck_ck(ENEMY_WORK *pEm, u32 pl);
void Set_blood_em26(ENEMY_WORK *pEm, u8 parts, u8 type);
void Em26_Pl_to_dmg(ENEMY_WORK *pPl, u8 dir);
s32 Get_sc_hit(ENEMY_WORK *pEm);

#endif
