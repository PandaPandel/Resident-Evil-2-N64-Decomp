#ifndef EM37_H
#define EM37_H

#include "common.h"
#include "game.h"
#include "enemy.h"

/* The objects, parts and G are game.h's; this overlay's words from 0x2B4 are
   ENEMY_WORK.Free.em37. Its objects keep a chain of four positions in ENEMY_WORK.Atd;
   the third and fourth lie between the first two. A part's M and Workm go by address
   to CompM, its Cdir with M to RotMatrix. */


extern ObjMoveFunc Em37_routine_0[];
extern ObjMoveFunc Em37_Move_type[];
extern ObjFunc Em37_mv_br_type00[];
extern ObjMoveFunc Em37_mv_type00[];
/* Tables with no entries: each stands at the address of the object after it. */
extern ObjFunc Em37_mv_br_type01[];
extern ObjMoveFunc Em37_mv_type01[];
extern ObjMoveFunc Em37_dm[];
extern ObjMoveFunc Pldie_Em37_tbl[];

extern u8 Em37_mv03_tbl[2][4];
extern u8 Em37_Dm_cnt[18][2]; /* as Em36_Dm_cnt; nothing here reads it */
extern ObjMoveFunc Pldamage_Em37_tbl[];
extern JH_TBL G5s_jh0_tbl[];
extern SVECTOR Em37_pos_xyz[]; /* the four children's places */
extern JH_HEAD G5s_jh0_head[];
extern JH_HEAD G5s_jh1_head[];
extern JH_HEAD G5s_jh2_head[];
extern s16 Em37_mv03_dir_tbl[];
void G5s_Jh_move(ENEMY_WORK *pEm);
void Em37_ob_at(ENEMY_WORK *pEm);
void Em37_ob_at1(ENEMY_WORK *pEm);
void Em37_hari_quake(ENEMY_WORK *pEm);
void Goto00_x(ENEMY_WORK *pEm, s32 Vec_y, s32 Vec_z, s16 Add_dir);
void Pldamege_Em237(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
