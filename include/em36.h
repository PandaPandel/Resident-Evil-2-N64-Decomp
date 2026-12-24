#ifndef EM36_H
#define EM36_H

#include "common.h"
#include "game.h"
#include "enemy.h"

/* The objects, parts, joints and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em36. ENEMY_WORK.Timer3's high nibble is a step of gEm36DieEffectPath, its low
   nibble sixteenths of it. */


extern MEDAMA Em36_Me[];
extern u8 Em36_Me3_0[];
extern u8 Em36_Me4_0[];
extern u8 Em36_Me3_1[];
extern u8 Em36_Me4_1[];
extern ObjMoveFunc Em36_routine_0[];
extern ObjMoveFunc Em36_Move_type[];
extern ObjFunc Em36_mv_br_type00[];
extern ObjMoveFunc Em36_mv_type00[];
extern s32 gEm36TentacleMoves[][2]; /* by ENEMY_WORK.Timer3 (Em36_mv03) */
extern u8 Em36_Dm_cnt[]; /* by Routine_1 - 1, the weapon (Em36_Damage) */
extern ObjMoveFunc Pldamage_Em36_tbl[];
extern ObjMoveFunc Pldie_Em36_tbl[];
extern void (*Em37_K_tbl[])(ENEMY_WORK *, PARTS_W *);
extern s16 Em37_K_mv03_tbl[]; /* 110 steps of a swing (Em37_K_mv03) */
extern s16 Em36_pos_y; /* the first part's height (Em36_mv02) */
void Em37_K_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv03(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
extern JH_HEAD G5a_jh0_head[];
extern JH_HEAD G5a_jh1_head[];
extern s16 gEm36DieEffectPath[][4]; /* the path Em36_die00's sparks follow */
void Em36_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_bomdm(ENEMY_WORK *pEm);
void Em36_firedm(ENEMY_WORK *pEm);
void Em36_ryudm(ENEMY_WORK *pEm);
void Em36_spdm(ENEMY_WORK *pEm);
void Em36_set_em37_all(u32 R);
void Em36_set_em37_1set(u32 No, u32 R);
void Em36_core_set_dest(u8 No, s16 D_x, s16 D_y);
void Em36_core_me_mv(ENEMY_WORK *pEm, u8 No);
void G5a_Jh_move(ENEMY_WORK *pEm);
void Em36_after(ENEMY_WORK *pEm);
void Pldamege_Em136(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em136(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 G5a_Jh_init(ENEMY_WORK *pEm, u32 Mem_top);

void Em36_die_wait(ENEMY_WORK *pEm);
void Em36_mv_quake(ENEMY_WORK *pEm);
void Em37_K(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

#endif
