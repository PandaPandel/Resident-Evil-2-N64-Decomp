#ifndef EM2F_H
#define EM2F_H

#include "common.h"
#include "game.h"
#include "enemy.h"

/* The objects, parts and G are game.h's; this overlay's words from 0x2B4 are
   ENEMY_WORK.Free.em2f (EM2F_FREE). */

/* an ObjMoveFunc's Kan and Seq are ENEMY_WORK.pKan_t_ptr and pSeq_t_ptr, handed on to Joint_move */

extern ObjMoveFunc Mv_move_tbl[];
extern ObjMoveFunc Em2f_dmg_tbl[];
extern JH_HEAD Iv_jh0_head[];
extern JH_HEAD Iv_jh1_head[];

extern ObjMoveFunc em2f_die_tbl[];

/* 6-byte element of blood_id_tbl_em2f: the three parts of Esp_call's first argument. */
typedef struct EM2F_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u8 Dir[2];
    /* 0x4 */ u16 Zoom;
} EM2F_BLOOD_TBL;

extern EM2F_BLOOD_TBL blood_id_tbl_em2f[];

extern ObjMoveFunc move_atck_tbl_em2f[];
extern ObjMoveFunc Em2f_routine_0[];
extern ObjMoveFunc dmg_omake_tbl[];
extern u32 gEm2fDieCount;

void move_atck20_0(ENEMY_WORK *pEm);
void Em2f_move_color(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Atck_hit_ck_em2f(ENEMY_WORK *pEm, s16 dmg);
void Pcolor_dec_em2f(ENEMY_WORK *pEm);

s32 hit_ck_main_em2f(ENEMY_WORK *pEm, s32 pl, s16 dmg);
void Set_blood_em2f(ENEMY_WORK *pEm, u8 parts, u8 type);

void Em2f_Mv_dummy(void);
void Em2f_Mv_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_hole(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_hole00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_hole10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_req(ENEMY_WORK *pEm, u8 req);
void Iv_Jh_move(ENEMY_WORK *pEm);
s32 Iv_Jh_init(ENEMY_WORK *pEm, u32 Mem_top);
PARTS_W *Get_parts_pos(ENEMY_WORK *pTg, SVECTOR *pSv, u32 no);
void On_Ivyparts(ENEMY_WORK *pEm, u32 mode);

#endif
