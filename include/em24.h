#ifndef EM24_H
#define EM24_H

#include "common.h"
#include "game.h"
#include "dm_esp.h"

/* The objects, parts, poses, walls, lights and G are game.h's; this overlay's
   words from 0x2B4 are ENEMY_WORK.Free.em22. */

extern u16 Tongue_hit_l_em24[];
extern s16 Axis_add_tbl_em24[][4][3];
extern BLOOD_DATA Blood_point_tbl_em24[];
extern DM_ESP2 Spark_tbl_em24[];
extern WEP_BLOOD Wep_blood_tbl_em24[];
extern ObjMoveFunc Em22_mv_em24[];
extern ObjMoveFunc Em22_dm_em24[];
extern ObjMoveFunc Em22_die_em24[];
extern u8 Normal_type_set_em24[];
extern ObjMoveFunc Em22_pldm_tbl_em24[];

ENEMY_WORK *Em22_search_lv0_em24(ENEMY_WORK *pEm);
ENEMY_WORK *Em22_search_lv1_em24(ENEMY_WORK *pEm);
s32 Blood_move_em24(ENEMY_WORK *pEm, WEP_BLOOD *pWb, u32 Front_flg); /* s32 with no return: v0 stays live at its exit */
void Dm_eff_spark_em24(ENEMY_WORK *pEm);
void Color_chg_em24(ENEMY_WORK *pEm, u32 Num, s32 r, s32 g, s32 b);
s32 Em22_Wall_escape_em24(ENEMY_WORK *pEm, s16 Spd, u32 Flg);
void em22_set_parts_flag_on_death_em24(ENEMY_WORK *pEm);
void Em22_Damage_em24(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_damage_ck_em24(ENEMY_WORK *pEm);
void Em22_damage_after_ck_em24(ENEMY_WORK *pEm);
void Em22_Atd_set_1_em24(ENEMY_WORK *pEm);
void Em22_Atd_set_2_em24(ENEMY_WORK *pEm);
s32 Get_dir_pl_em24(ENEMY_WORK *pEm);
void em22_leap_hit_effects_em24(ENEMY_WORK *pEm);
void Shadow_move_em24(ENEMY_WORK *pEm);
void Em122_Pldm_em24(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em22_damage_fall_mid_leap_em24(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em22_die_ck_em24(ENEMY_WORK *pEm);
void Set_esp_s_em24(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec);

#endif
