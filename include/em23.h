#ifndef EM23_H
#define EM23_H

#include "common.h"
#include "game.h"
#include "dm_esp.h"

/* The objects, parts, matrices and G are game.h's; this overlay's words from 0x2B4
   are ENEMY_WORK.Free.em23. */

extern ObjMoveFunc Em23_routine_0[];
extern ObjFunc Em23_mv_br[];
extern ObjMoveFunc Em23_mv[];
extern ObjMoveFunc Em23_damage[];
extern ObjMoveFunc Em23_pldm_tbl[];
extern DM_ESP Blood_tbl[];
extern DM_ESP2 Spark_tbl_em23[];

void Om_explosion_set(ENEMY_WORK *pOm);

void Em23_Bite(ENEMY_WORK *pEm);
void Em23_damage_ck(ENEMY_WORK *pEm);
void Em23_die_ck(ENEMY_WORK *pEm);
void Pl_stumble_blood(u32 Rtn);
void Dm_eff_em23(ENEMY_WORK *pEm);
void Em23_add_dm(u32 Att);
void Dm_eff_3handgun(ENEMY_WORK *pEm);
void Dm_eff_Frame(ENEMY_WORK *pEm, u32 Id, u32 Type);
void Dm_eff_shotgun(ENEMY_WORK *pEm, u32 Num);
void Dm_eff_spark_em23(ENEMY_WORK *pEm);
void Color_chg_em23(ENEMY_WORK *pEm, u32 Num, u32 r, u32 g, u32 b);
void Bite_blood(ENEMY_WORK *pEm);
void Dm_eff_blood_em23(ENEMY_WORK *pEm, u32 No, u32 Id, u32 Type, u32 Zoom, u32 Flg);
void Set_esp_w_em23(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec);
s32 Em23_get_spd(s32 Rtime, s32 Ntime, s32 Dir);
s32 Em23_get_spd_r(s32 Rtime, s32 Ntime, s32 Dir);
s32 Pl_bite_dm(ENEMY_WORK *pEm);
s32 Gas_get(ENEMY_WORK *pEm);
void Em23_mouse_move(ENEMY_WORK *pEm);
void Player_stumble_ck(ENEMY_WORK *pEm);
void Earthquake_move(ENEMY_WORK *pEm);
void Em223_Pldm(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Gas_explosion(ENEMY_WORK *pEm, u32 Rtn);
void Em_explosion_set_em23(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Explosion_blood(ENEMY_WORK *pEm);

#endif
