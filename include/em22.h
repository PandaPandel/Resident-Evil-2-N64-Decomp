#ifndef EM22_H
#define EM22_H

#include "common.h"
#include "game.h"
#include "dm_esp.h"

/* The objects, parts, poses, walls, lights and G are game.h's; this overlay's
   words from 0x2B4 are ENEMY_WORK.Free.em22. */

extern DM_ESP2 Spark_tbl[];
extern s16 Axis_add_tbl[][4][3];

extern WEP_BLOOD Wep_blood_tbl[];
extern BLOOD_DATA Blood_point_tbl[];
extern ObjMoveFunc Em22_mv[];
extern ObjMoveFunc Em22_dm[];
extern ObjMoveFunc Em22_die[];
extern ObjMoveFunc Em22_pldm_tbl[];

/* the main program's */
void Goto00_super(ENEMY_WORK *pEm, Vec3i *pVec, s16 Add_dir);
void Em22_damage_after_ck_em22(ENEMY_WORK *pEm);

s32 Wall_turn_ck_em22(ENEMY_WORK *pEm, SVECTOR *pSv);
s32 Em22_wall_hosei_em22(ENEMY_WORK *pEm, SVECTOR *pFront_pos);
s32 Em22_tongue_move_em22(ENEMY_WORK *pEm);
void Shadow_move_em22(ENEMY_WORK *pEm);
ENEMY_WORK *Em22_search_lv0_em22(ENEMY_WORK *pEm);
void Em22_mv00_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv05_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_mv0c_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_dm_s_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_dm_lb_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_dm_flame_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Get_dir_pl_em22(ENEMY_WORK *pEm);
void Em22_Atd_set_1_em22(ENEMY_WORK *pEm);
s32 Em22_Wall_escape_em22(ENEMY_WORK *pEm, s16 Spd, u32 Flg);
void Set_esp_s_em22(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec);

void Dm_eff_spark_em22(ENEMY_WORK *pEm);
void Color_chg_em22(ENEMY_WORK *pEm, u32 Num, s32 r, s32 g, s32 b);

ENEMY_WORK *Em22_search_lv1_em22(ENEMY_WORK *pEm);
s32 Blood_move_em22(ENEMY_WORK *pEm, WEP_BLOOD *pWb, u32 Front_flg);
void Em22_damage_ck_em22(ENEMY_WORK *pEm);
void Em22_dm_fall_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_dm_fall_v(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em22_damage_fall_mid_leap_em22(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

void em22_set_parts_flag_on_death_em22(ENEMY_WORK *pEm);
void Em22_die_ck_em22(ENEMY_WORK *pEm);

#endif
