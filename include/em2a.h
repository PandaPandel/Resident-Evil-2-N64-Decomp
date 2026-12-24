#ifndef EM2A_H
#define EM2A_H

#include "common.h"
#include "game.h"
#include "dm_esp.h"
#include "enemy.h"

/* The objects, parts, walls and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em2a. The wall at an object's pSca_hit_data is a box in x/z here
   (Sca_escape turns toward its centre). */

extern ObjMoveFunc Em2a_routine_0[];

extern JH_HEAD Ty_jh0_head[];
extern JH_HEAD Ty_jh1_head[];
extern JH_HEAD Ty_jh2_head[];
extern JH_HEAD Ty_jh3_head[];
extern JH_HEAD Ty_jh4_head[];
extern ObjFunc Em2a_mv_br[];
extern ObjMoveFunc Em2a_damage[];

void Dm_eff_em2a(ENEMY_WORK *pEm);
void Em2a_damage_ck(ENEMY_WORK *pEm);

extern DM_ESP2 Spark_tbl_em2a[];

void Dm_eff_blood_em2a(ENEMY_WORK *pEm, u32 No, s32 Id, s32 Type, s32 Zoom, s32 Flg);
void Dm_eff_0f_em2a(ENEMY_WORK *pEm);
void Dm_eff_spark_em2a(ENEMY_WORK *pEm);

extern DM_ESP Flame_tbl[];

void Em2a_brain(ENEMY_WORK *pEm);
s32 Get_dir_pl_em2a(ENEMY_WORK *pEm);
s32 Sca_escape(ENEMY_WORK *pEm);

extern ObjMoveFunc Em2a_mv[];
extern ObjMoveFunc Em2a_pldm_tbl[];

void Ty_Jh_move(ENEMY_WORK *pEm);
u32 S_rnd_em2a(u8 N, u32 *pBuf, u32 *pBuf2);
void Em2a_die_ck(ENEMY_WORK *pEm);

extern DM_ESP Blood_tbl_em2a[];
s32 Em2a_Att_ck(ENEMY_WORK *pEm, u32 Parts_no, u16 Start, u16 End, u32 At_dis);
s32 Att_ck2(ENEMY_WORK *pEm, u32 Parts_no, u16 Start, u16 End, u32 At_dis, u32 At_w);
void Em2a_add_dm(u32 Att);
void Pl_dm_set_em2a(ENEMY_WORK *pEm, SVECTOR *pSv, s32 Parts_no);
void Dm_eff_flame(ENEMY_WORK *pEm);
void Em2a_604c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
