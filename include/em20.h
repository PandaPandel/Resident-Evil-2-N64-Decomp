#ifndef EM20_H
#define EM20_H

#include "common.h"
#include "game.h"

/* The objects, parts and G are game.h's; this overlay's words from 0x2B4 are
   ENEMY_WORK.Free.em20. */


extern ObjMoveFunc em20_move_tbl[];
extern ObjMoveFunc move_atck_tbl[];
extern ObjMoveFunc move_sleep_tbl[];
extern ObjMoveFunc move_rush_tbl[];
extern ObjMoveFunc move_bodyatck_tbl[];
extern ObjMoveFunc move_jumpin_tbl[];
extern ObjMoveFunc em20_dmg_tbl[];
extern ObjMoveFunc dmg_nml_tbl[];
extern ObjMoveFunc gEm20DamageLaunchTbl[];
extern ObjMoveFunc em20_die_tbl[];
extern ObjMoveFunc die_nml_init[];
extern ObjMoveFunc die_nml_tbl[];
extern u8 mot_tbl[];

extern ObjMoveFunc move_run_tbl[];
extern ObjMoveFunc dmg_combo_tbl[];
extern ObjMoveFunc die_bang_tbl[];
extern ObjMoveFunc die_gnml_tbl[];
extern ObjMoveFunc die_spark_tbl[];

void Em20_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Em20_rndwalk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_run(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Em20_Mv_jump20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_back(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_rush00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_bang00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_run20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_sleep00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_escape(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_bodyatck30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
extern u8 em20_time_tbl02[];
extern u8 house_mot_rnd[];

/* blood_id_tbl: 6-byte effect entries Set_blood_em20 picks with its third argument. */
typedef struct EM20_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u16 Dir;
    /* 0x4 */ u16 Zoom;
} EM20_BLOOD_TBL;

extern EM20_BLOOD_TBL blood_id_tbl[];

void Em20_Die_bang10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Atck_range_ck(ENEMY_WORK *pEm);
ENEMY_WORK *Get_target_pl_em20(ENEMY_WORK *pEm);
void Em20_Move_floorout(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_walk2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_jumpin20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_bang(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 hit_ck_main_em20(ENEMY_WORK *pEm, s32 pl);
s32 Atck_hit_ck_em20(ENEMY_WORK *pEm);
void Em20_Move_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Jump_set(ENEMY_WORK *pEm, s32 spd_x, s32 spd_y);
s32 Em20_Mv_jump10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_jumpin00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_nml40(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_combo10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_combo30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_head_bomb(ENEMY_WORK *pEm);
void Em20_Die_gnml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_spark00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Blood_move(ENEMY_WORK *pEm);
void Em20_Mv_sleep30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_ikaku(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_run00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_combo20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

extern ObjMoveFunc Em20_routine_0[];
extern u16 dash_turn_rnd[];
void Em20_Mv_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_critical(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_critical00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_critical10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_eat(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_mv_eat00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_house(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_mv_house00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_mv_house10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_rush20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_bodyatck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_bodyatck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_combo00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_died(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_run10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_run30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_yori(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
extern u8 em20_routine_tbl[];

extern s32 yori_ofs[];
void Em20_Mv_atck30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
extern u8 em20_time_tbl00[];
extern s16 dir_hosei[];
void Em20_Dmg_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em20_damage_launch_start(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Pldie_Em120(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

extern u8 em20_time_tbl01[];
extern u8 bang_parts_no[];

void Em20_Move_sleep(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_sleep10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_sleep20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_rush(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Mv_rush10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_bodyatck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Move_jumpin(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_nml30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em20_damage_launch(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_dmghit(ENEMY_WORK *pEm, u32 Type);
void Em20_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em20_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Dog_rot_neck(ENEMY_WORK *pEm);
void Rate_speed_up(ENEMY_WORK *pEm, s32 g, s32 limit);
void Rate_speed_down(ENEMY_WORK *pEm, s32 g, s32 limit);
void Set_run_motion(ENEMY_WORK *pEm, s16 d_tmp);
void Set_blood_em20(ENEMY_WORK *pEm, u8 parts, u8 type);
void Em20_Pl_to_dmg(u32 pl, u8 dir);
void Em20_Pl_to_die(u32 pl);
void Ck_Floor(ENEMY_WORK *pEm);
void Ck_Died(ENEMY_WORK *pEm);

#endif
