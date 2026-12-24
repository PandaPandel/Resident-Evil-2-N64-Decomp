#ifndef COLLISION_H
#define COLLISION_H

/* What stops what: the room's walls (sca.cpp), its objects (oba.c) and objects against each other (oma.cpp). */

#include "common.h"
#include "game.h"

/* sca.cpp */
u16 Sca_get_dir_super_tmp(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd);
s32 Sca_get_low(SCA_DATA *pSca_dat);
u16 Sca_get_pos_super_tmp(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd, s32 *pX, s32 *pZ);
s32 Sca_get_slope_high(s32 Pos_x, s32 Pos_z, s32 R, SCA_DATA *pT_xz);
s32 Sca_ck_hit(Vec3i *pPos, s32 R, u32 Floor, u32 Flg);
s32 Sca_ck_hit_om(ENEMY_WORK *pOm, u32 Att, u32 Flg);
s32 Sca_get_ground(Vec3i *pPos, s32 R, u32 Att, u32 Flg);
u16 Sca_get_dir(Vec3i *pPos, SCA_DATA *pT_xz);
s32 Sca_get_dir_super(Vec3i *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, u32 Flg);
s32 Get_axis(MATRIX *pM);
s32 Get_axis2(MATRIX *pM);
s32 Sca_get_pos(s32 Dir, SCA_DATA *pSca_dat);
void Sca_get_pos_super(Vec3i *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, Vec3i *pVec);
s32 Sca_ck_line(Vec3i *pV1, Vec3i *pV2, u32 Att, u32 Flg);
extern s32 Ceiling;
extern s32 Ground_in_flg;
extern s32 Ground_in_pos;
extern s32 Ceiling_in_pos;
extern SCA_DATA *pStairs;
s32 Sca_hit_stairs(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
void Sca_search(u32 Area, s32 Att, u32 Floor);

/* oba.c */
s32 Oba_ck_hit(ENEMY_WORK *pEm1, ENEMY_WORK *pEm2);
void Oba_set_ofs(ENEMY_WORK *pEm, Vec3i *pPos);
void Oba_ck_em(ENEMY_WORK *pEm);
void Sca_ck_em(ENEMY_WORK *pEm, u32 Sc_id);
s32 is_cylinder_touching_obj(SVECTOR *pos, s32 r, s32 h); /* callers pass s16s; it never extends them */
s32 Oba_ck_only(Vec3i *pV, ENEMY_WORK *pEm1, ENEMY_WORK *pEm2);
void Oba_ck_em2(ENEMY_WORK *pEm);

/* oma.cpp */
void Om_Jump_ck(ENEMY_WORK *pEm);
s32 Oma_ck_front(ENEMY_WORK *pEm, ENEMY_WORK *pOm);
s32 Oma_ck_oba(ENEMY_WORK *pEm, ENEMY_WORK *pOm, u32 Flg);
s32 Oma_ck_om(ENEMY_WORK *pOm, ENEMY_WORK *pOm2);
void Oma_pull(ENEMY_WORK *pEm, ENEMY_WORK *pOm);
s32 Oma_Spl_updown_ck(ENEMY_WORK *pEm);
void Oma_ob_pull2(ENEMY_WORK *pEm, ENEMY_WORK *pOm, u32 Id, u32 Spd); /* the third is unused */
s32 Oma_pl_updown_ck(u32 Id);
s32 Omd_in_check(Vec3i *pVec, ENEMY_WORK *pOm, s32 R, u32 Flg);
s32 Oma_front_ck(ENEMY_WORK *pEm, ENEMY_WORK *pOm);
ENEMY_WORK *Oma_get_on_om(ENEMY_WORK *pEm, AT_DATA *pEat); /* the object whose box holds pos, else pOn_om */
extern u16 Up_add_Spl_tbl[];
extern u16 Down_add_Spl_tbl[];

#endif
