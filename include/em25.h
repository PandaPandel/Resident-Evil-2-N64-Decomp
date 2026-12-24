#ifndef EM25_H
#define EM25_H

#include "common.h"
#include "game.h"

/* The objects, parts, walls, lights and G are game.h's; this overlay's words
   from 0x2B4 are ENEMY_WORK.Free.em25 (EM25_FREE). */


/* A turn step: the state byte and the arc passed to Em25_goto00. */
typedef struct Em25TurnStep {
    /* 0x0 */ s32 state;
    /* 0x4 */ s32 mask;
} Em25TurnStep;

/* A walk step: the state byte, the arc passed to Em25_goto00, the speed. */
typedef struct Em25WalkStep {
    /* 0x0 */ s32 state;
    /* 0x4 */ s32 mask;
    /* 0x8 */ s32 speed;
} Em25WalkStep;

/* An effect: Id says which and from what matrix it starts (BLOOD_ESP_NO_MASK, BLOOD_ON_PART). */
typedef struct EM25_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u8 Dir_hi;
    /* 0x3 */ u8 Dir_lo;
    /* 0x4 */ u16 Zoom;
} EM25_BLOOD_TBL; /* size = 0x6 */
extern AT_DATA Em25_hit_tbl[];
extern ObjMoveFunc Em25_routine_0[];
extern ObjMoveFunc Em25_dm[];
extern u8 float_fy[];
extern Em25WalkStep Em25_mv01_tbl[];
extern s16 ceil_turn_tbl[];
extern EM25_BLOOD_TBL blood_id_tbl_em25[];
extern ObjMoveFunc Em25_move_tbl[];
extern ObjMoveFunc Em25_floor_tbl[];
extern ObjMoveFunc Em25_ceiling_tbl[];
extern ObjMoveFunc move_wall_tbl[];
extern ObjMoveFunc move_wallset_tbl[];
extern ObjMoveFunc dmg_nml_tbl_em25[];
extern ObjMoveFunc dmg_ftl_tbl[];
extern ObjMoveFunc dm_ftl11_tbl[];
extern u8 next_rtn_tbl[];
extern u8 hitmark_tbl00[];
extern ObjMoveFunc dm_ftl21_tbl[];
extern ObjMoveFunc em25_die_tbl[];
extern SVECTOR shibuki_tbl[];
extern ObjMoveFunc die_nml_tbl_em25[];
extern ObjMoveFunc die_nml10_tbl[];
extern ObjMoveFunc die_nml20_tbl[];
extern ObjMoveFunc die_ftl_tbl[];
extern ObjMoveFunc die_ftl20_tbl[];
extern u8 foot_se_tbl[];
extern u8 biripos_tbl[];

void Em25_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_wall_init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Em25_goto00(ENEMY_WORK *pEm, s16 rr);
s32 Ck_wall_edge(ENEMY_WORK *pEm, s16 Scdir);
s32 Get_wallshot(ENEMY_WORK *pEm);
s32 Ck_lock_wall(ENEMY_WORK *pEm);
void Em25_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 Em25_atck_ck(ENEMY_WORK *pEm, s32 R, s32 H);
s16 Ck_wall_to_pl(ENEMY_WORK *pEm, s16 rot);
void Em25_wall_rot(ENEMY_WORK *pEm, s16 rot);
void Em25_dm_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl110(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_ftl30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Die_break_set(ENEMY_WORK *pEm);
void Em25_float_move(ENEMY_WORK *pEm);
void Em25_kage_move(ENEMY_WORK *pEm);
void Em25_spark_move(ENEMY_WORK *pEm);
s32 Ck_near_wall(ENEMY_WORK *pEm, SCA_DATA *pSc, s16 dir);
void Set_blood_em25(ENEMY_WORK *pEm, u8 parts, u8 type);
s32 Foot_break_set(ENEMY_WORK *pEm);
void Em25_dm_ftl12(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
ENEMY_WORK *Get_target_pl_em25(ENEMY_WORK *pEm);
void Set_foot_se(ENEMY_WORK *pEm);
void Set_gunrange(ENEMY_WORK *pEm);
void Em25_add_speed(ENEMY_WORK *pEm, s32 rx, s32 ry, s32 rz);
void Em25_Set_child(ENEMY_WORK *pEm, u16 type, u8 cnt);
void Chg_modelcol(ENEMY_WORK *pEm, u32 Rgb);
void Em25_Pl_to_dmg(u32 pl, u8 dir);
s32 atck_ck_main(ENEMY_WORK *pEm, u32 pl, s32 R);
void Em25_Die_nml1010(ENEMY_WORK *pEm);
void Em25_foot_set(ENEMY_WORK *pEm, u8 Flg);
s32 Em25_mv08sp(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_poison(ENEMY_WORK *pEm, u32 Type, s16 Dir);
s32 Ck_land(ENEMY_WORK *pEm, s32 Fe, s32 Fg, s32 Fw);
void Em25_Pl_to_die(u32 pl);

void Em25_Mv_wall000(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

#endif
