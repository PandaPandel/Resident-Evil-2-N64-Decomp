#ifndef EM34_H
#define EM34_H

#include "common.h"
#include "game.h"
#include "enemy.h"

/* The objects, parts, poses, lights and G are game.h's; this overlay's words from
   0x2B4 are ENEMY_WORK.Free.em34. ENEMY_WORK.anim.b[1] counts frames in Em34_die00's state 1. */

extern s8 Em34_iki[];

extern u8 Em34_Me3_0[];
extern u8 Em34_Me4_0[];
extern u8 Em34_Me3_1[];
extern u8 Em34_Me4_1[];
extern u8 Em34_Me3_2[];
extern u8 Em34_Me4_2[];
extern MEDAMA Em34_Me[];
extern ObjMoveFunc Em34_Move_type[];
extern ObjFunc Em34_mv_br_type00[];
extern ObjMoveFunc Em34_mv_type00[];
extern ObjMoveFunc Em34_Damage_type[];
extern ObjMoveFunc Pldamage_Em34_tbl[];
extern ObjMoveFunc Pldie_Em34_tbl[];
extern void (*Em34_kuchi_move_tbl[])(ENEMY_WORK *, PARTS_W *);
extern JH_HEAD Em34_jh0_head[];
extern s32 Em34_m03_sabun[];
extern s16 Em34_kuchi_mv2_tbl[];
extern u32 gEm34KageColor;

extern s16 Em34_sake_cnt;

void Em34_mgdm(ENEMY_WORK *pEm);
void Em34_kubi(ENEMY_WORK *pEm);
void Em34_kuchi_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_pos_set(ENEMY_WORK *pEm);
void Em34_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_spdm(ENEMY_WORK *pEm);
void Em34_Tume_color(ENEMY_WORK *pEm, u32 Flg);
s32 Em34_kabe_dir(ENEMY_WORK *pEm, s32 Ck);
void Em34_hand_right(ENEMY_WORK *pEm, MATRIX *pM);
void Em34_hand_left(ENEMY_WORK *pEm, MATRIX *pM);
void Em34_dir_spd(ENEMY_WORK *pEm, s16 Dir, SVECTOR *pSpd);
s32 Em34_pl_pos(ENEMY_WORK *pEm, SVECTOR *pSv, u32 L, u16 Flg);
void Em34_core_set_dest(u8 No, s16 D_x, s16 D_y);
void Em34_core_me_mv(ENEMY_WORK *pEm, u8 No);
void Em34_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Jh_move(ENEMY_WORK *pEm);
void Pldamege_Em234(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em234(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
