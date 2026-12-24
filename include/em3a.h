#ifndef EM3A_H
#define EM3A_H

#include "common.h"
#include "game.h"

/* The objects, parts, lights and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em3a (EM3A_FREE; Em3a_Wing passes its address to the
   wing_move_tbl handlers, which work through it: Em3a_Wing_right and its callers). */


extern ObjMoveFunc move_fly_tbl[];
extern ObjMoveFunc move_atck_tbl_em3a[];
extern ObjMoveFunc move_wall_tbl_em3a[];
extern ObjMoveFunc move_wallset_tbl_em3a[];
extern ObjMoveFunc move_newfly_tbl[];
extern s8 wall_time_tbl[];
extern s16 body_rot_tbl[];
extern ObjMoveFunc Em3a_move_tbl[];
extern u8 dieblood_type_tbl_em3a[];
extern void (*wing_move_tbl[])(ENEMY_WORK *, EM3A_FREE *);
extern s16 fly_spd_tbl[];

/* blood_id_tbl_em3a: 6-byte entries, as blood_id_tbl_em33. */
typedef struct EM3A_BLOOD_TBL {
    /* 0x0 */ u8 Id;
    /* 0x1 */ u8 Type;
    /* 0x2 */ u16 Pal;
    /* 0x4 */ u16 Zoom;
} EM3A_BLOOD_TBL; /* size = 0x6 */

extern EM3A_BLOOD_TBL blood_id_tbl_em3a[];
/* fire_ofs_tbl: rows of a part's index in pSin_parts_ptr and three halves, read by Set_fire
   through a walking pointer. */
extern s16 fire_ofs_tbl[][4];
extern u32 wing_rgb_tbl[];
extern u8 atck_rnd00[];
extern u8 atck_rnd01[];
extern u8 dieblood_ofs_tbl[];
extern ObjMoveFunc Em3a_routine_0[];
void Em3a_Wing(ENEMY_WORK *pEm);
s32 Touch_ck_main(ENEMY_WORK *pEm, u32 Pl, s32 Range, s16 Dir);
void Em3a_Pl_to_dmg(u32 pl, u8 dir);
void Em3a_Pl_to_die(u32 pl);
extern ObjMoveFunc em3a_dmg_tbl[];
extern ObjMoveFunc dmg_ftl_tbl_em3a[];
extern ObjMoveFunc dmg_fire_tbl[];
extern ObjMoveFunc dmg_fire2_tbl[];
extern ObjMoveFunc em3a_die_tbl[];
extern ObjMoveFunc die_nml_tbl_em3a[];
extern ObjMoveFunc die_fire_tbl[];
void Ck_esc_set(ENEMY_WORK *pEm);
void Em3a_Mv_fly10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Set_under_smoke(ENEMY_WORK *pEm);
ENEMY_WORK *Get_target_pl_em3a(ENEMY_WORK *pEm);
void Em3a_Mv_wall20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_ftl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Dmg_ftl00_0(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_kage_move(ENEMY_WORK *pEm);
void Pldamage_Em23a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Wing_set(ENEMY_WORK *pEm, u32 No, s16 Rx, s16 Ry);
void Em3a_Wing_right(ENEMY_WORK *pEm, EM3A_FREE *pFp);
void em3a_walk_step(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Esc_dmg_ck(ENEMY_WORK *pEm);
void Set_smoke(ENEMY_WORK *pEm, u32 Type, SVECTOR *pBs, SVECTOR *pOf);
void Set_blood_em3a(ENEMY_WORK *pEm, u8 parts, u8 type);
void Set_fire(ENEMY_WORK *pEm, u32 Type, u32 Tbl);
void Set_schit(ENEMY_WORK *pEm, u32 Type);

s32 Bodyatck_ck(ENEMY_WORK *pEm);

#endif
