#ifndef EM30_H
#define EM30_H

#include "common.h"
#include "game.h"

/* The objects, parts, poses and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em30. A part's Workm is what Esp_call and CompM
   take; M is each part's own matrix. */

/* The handlers em30's dispatchers call through the rodata tables. */

/* Em30_san's table, by Dm_timer0: the object and its part 18. */
extern void (*Em30_san_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
extern ObjMoveFunc Pldamage_Em30_tbl[];
extern ObjMoveFunc Pldie_Em30_tbl[];
/* Em30_core_me_sa's table, by Me_r_0: the object and one of its parts. */
extern void (*Em30_core_me_sa_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
extern ObjMoveFunc Em30_routine_0[];
/* x and z (s16 each) by Nige & 0xF; Em130 takes the second table when
   G.Room_no is 3. */
extern s16 Em30_dest[][2];
extern s16 Em30_dest303[][2];
/* Boxes (four s16 each) Em30_mv08 tests the object's position against: the two of Em30_hani, or the five of
   Em30_hani303 when G.Room_no is 3; Em30_dir and Em30_dir303 have the angle for each. */
extern s16 Em30_hani[][4];
extern s16 Em30_hani303[][4];
extern ObjFunc Em30_mv_br_type01[]; /* no entries */
extern ObjMoveFunc Em30_mv_type01[]; /* no entries */
extern s16 Em30_dir[];
extern s16 Em30_dir303[];
extern ObjMoveFunc Em30_Move_type[];
extern ObjFunc Em30_mv_br_type00[];
extern ObjMoveFunc Em30_mv_type00[];

void Em30_mgdm(ENEMY_WORK *pEm);
void Em30_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_firedm(ENEMY_WORK *pEm);
void Em30_ryudm(ENEMY_WORK *pEm);
void Em30_bomdm(ENEMY_WORK *pEm);
void em30_spawn_rocket_hit(ENEMY_WORK *pEm);
void Em30_spdm(ENEMY_WORK *pEm);
void Em30_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldamege_Em130(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em130(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
/* What a hit adds to Dm_cnt, by Routine_1 - 1 (Em30_Damage). */
extern u8 Em30_Dm_cnt[];
void Em30_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_kuchi_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u8 (*pSeq)[2]);
void Em30_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
extern s8 Em30_iki[];
extern s8 Em30_me_tate;
extern s8 Em30_me_yoko;
extern s16 Em30_me_tate_mv;
extern s16 Em30_me_yoko_mv;
extern s16 Em30_me_tate_a;
extern s16 Em30_me_yoko_a;
extern s8 Em30_me_tate_d;
extern s8 Em30_me_yoko_d;

void Em30_hand(ENEMY_WORK *pEm, MATRIX *pM);

void Em30_syoku(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

void Em30_san(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

#endif
