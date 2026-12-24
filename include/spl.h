#ifndef SPL_H
#define SPL_H

/* The partners and other characters the scripts move (SPL). */

#include "common.h"
#include "game.h"
#include "player.h"

/* spl.c */
void Spl_set(void);
extern ObjFunc Spl_in[];
extern ObjMoveFunc Spl_dm[];
extern ObjMoveFunc Spl_die[];
extern ObjMoveFunc Spl_dead[];
void Spl_chenge09(ENEMY_WORK *pEm);
void Spl_chenge10(ENEMY_WORK *pEm);
void Spl_chenge05(ENEMY_WORK *pEm);
void Spl_chenge08(ENEMY_WORK *pEm);
void Spl_chenge02(ENEMY_WORK *pEm);
void Spl_chenge06(ENEMY_WORK *pEm);
/* Spl's routine tables: by Routine_0, and by Id - 0x40 */
extern ObjMoveFunc Spl_routine_0[];
extern ObjFunc Spl_mv[];
void Spl_chenge00(ENEMY_WORK *pEm);
void Spl_chenge04(ENEMY_WORK *pEm);
void Spl_chenge07(ENEMY_WORK *pEm);
void Spl(ENEMY_WORK *pEm);

/* spl_sp.c */
extern ObjMoveFunc Spl_sp[][8];
void Spl_Sp_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* spl_auto.cpp */
void Spl_Root_ck_sys(ENEMY_WORK *pEm);
/* of two points around the player, the one nearer the object being updated */
u32 Spl_soba_pos_set(s16 ll, s16 dir, s16 dir2, SVECTOR *pPos);
void Spl_enemy_ck(ENEMY_WORK *pEm);
s32 Spl_em_pos_ck(ENEMY_WORK *pEm, u32 Lim);
s32 Spl_life_down(ENEMY_WORK *pEm, s32 Down_life, u32 Mode);
extern ObjFunc Aida_mv05_w1_br_tbl[];
extern ObjMoveFunc Aida_mv05_w1_tbl[];
void Aida_mv05_w1(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
extern ObjFunc Aida_mv_br_type00[];
extern ObjFunc Aida_mv_br_type01[];
extern ObjFunc Aida_mv_br_type02[];
extern ObjFunc Aida_mv_br_type03[];
extern ObjFunc Aida_mv_br_type04[];
extern ObjFunc Aida_mv_br_type05[];
extern ObjFunc Aida_mv_br_type06[];
extern ObjFunc Aida_mv_br_type07[];
extern ObjFunc Aida_mv_br_type08[];
extern ObjFunc Aida_mv_br_type09[];
extern ObjFunc Aida_mv_br_type0a[];
extern ObjFunc Sherry_mv_br_type00[];
extern ObjFunc Sherry_mv_br_type01[];
extern ObjFunc Sherry_mv_br_type02[];
extern ObjFunc Sherry_mv_br_type03[];
extern ObjFunc Sherry_mv_br_type04[];
extern ObjFunc Sherry_mv_br_type05[];
extern ObjFunc Sherry_mv_br_type06[];
extern ObjFunc Sherry_mv_br_type07[];
extern ObjFunc Sherry_mv_br_type08[];
extern ObjFunc Sherry_mv_br_type09[];
extern ObjFunc Sherry_mv_br_type0a[];
extern ObjMoveFunc Aida_mv_type00[];
void Sherry_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
extern u8 E_A_at_tbl[];
extern void (*Aida_em_at00_pl[])(ENEMY_WORK *pEm, u32 type);
extern void (*Aida_em_at01[])(ENEMY_WORK *pEm, u32 type);
extern void (*Aida_em_at05[])(ENEMY_WORK *pEm, u32 type);
extern void (*Aida_em_at00_spl[])(ENEMY_WORK *pEm, u32 type);
void Aida_before(ENEMY_WORK *pEm);
void Aida_mv0c_br(ENEMY_WORK *pEm);
extern ENEMY_WORK *gSplNearestEnemies[3];
extern s16 Em_dir[3];
extern u16 gSplNearestDists[3];
ENEMY_WORK *Spl_em_cdir_ck(ENEMY_WORK *pEm);
ENEMY_WORK *Spl_pllock_get(ENEMY_WORK *pEm, ENEMY_WORK *pYo);
void Sherry_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
extern u8 Spl_pos_ck_timer; /* frames until Aida_move looks again */
extern u8 Aida_St_pos[];
extern ObjMoveFunc Aida_Move_type[]; /* by Type & SPL_TYPE_SITUATION_MASK */
extern s16 Spl_r_pos[2][6];
extern u8 Sherry_St_pos[]; /* Sherry_move's Aida_St_pos */
extern ObjMoveFunc Sherry_Move_type[]; /* Sherry_move's Aida_Move_type */
void Aida_after(ENEMY_WORK *pEm);
void Spl_Auto(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* spl_sce.c */
void Spl_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
u8 Spl_sce_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
u8 Spl_sce_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_sce_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
u8 Spl_sce_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
