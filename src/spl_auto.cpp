#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "model.h"
#include "player.h"
#include "sce.h"
#include "snd.h"
#include "spl.h"

void Aida_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_Move_type0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_em10_at00_pl(ENEMY_WORK *pEm, u32 Type);
void Aida_em10_at00_spl(ENEMY_WORK *pEm, u32 Type);
void Aida_em25_at00_pl(ENEMY_WORK *pEm, u32 Type);
void Aida_em25_at00_spl(ENEMY_WORK *pEm, u32 Type);
void Aida_em26_at00_pl(ENEMY_WORK *pEm, u32 Type);
void Aida_em26_at00_spl(ENEMY_WORK *pEm, u32 Type);
void Aida_mv00_br(ENEMY_WORK *pEm);
void Aida_mv00_br_1(ENEMY_WORK *pEm);
void Aida_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_em10_at01(ENEMY_WORK *pEm, u32 Type);
void Aida_em25_at01(ENEMY_WORK *pEm, u32 Type);
void Aida_em26_at01(ENEMY_WORK *pEm, u32 Type);
void Aida_mv01_br(ENEMY_WORK *pEm);
void Aida_mv01_br_1(ENEMY_WORK *pEm);
void Aida_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv02_br(ENEMY_WORK *pEm);
void Aida_mv02_br_1(ENEMY_WORK *pEm);
void Aida_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv03_br(ENEMY_WORK *pEm);
void Aida_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv04_br(ENEMY_WORK *pEm);
void Aida_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv05_br(ENEMY_WORK *pEm);
void Aida_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv05_w1_t0_br(ENEMY_WORK *pEm);
void Aida_mv05_w1_t0(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_em10_at05(ENEMY_WORK *pEm, u32 Type);
void Aida_mv05_w1_t1_br(ENEMY_WORK *pEm);
void Aida_mv05_w1_t1(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv05_w1_t2_br(ENEMY_WORK *pEm);
void Aida_mv05_w1_t2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv05_w1_t3_br(ENEMY_WORK *pEm);
void Aida_mv05_w1_t3(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv05_w1_t4_br(ENEMY_WORK *pEm);
void Aida_mv05_w1_t4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv05_w1_t5_br(ENEMY_WORK *pEm);
void Aida_mv05_w1_t5(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv06_br(ENEMY_WORK *pEm);
void Aida_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv07_br(ENEMY_WORK *pEm);
void Aida_mv08_br(ENEMY_WORK *pEm);
void Aida_mv09_br(ENEMY_WORK *pEm);
void Aida_mv0a_br(ENEMY_WORK *pEm);
void Aida_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Aida_mv0b_br(ENEMY_WORK *pEm);
void Aida_mv0b_br_1(ENEMY_WORK *pEm);
void Aida_mv0c_br_1(ENEMY_WORK *pEm);
void Aida_mv0d_br(ENEMY_WORK *pEm);
void Sherry_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_Move_type0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Sherry_mv00_br(ENEMY_WORK *pEm);
void Sherry_mv01_br(ENEMY_WORK *pEm);
void Sherry_mv02_br(ENEMY_WORK *pEm);
void Sherry_mv06_br(ENEMY_WORK *pEm);
void Sherry_mv0b_br(ENEMY_WORK *pEm);
void Sherry_mv0c_br(ENEMY_WORK *pEm);

#include "subpl_tbl.h"

/* Spl_soba_pos_set's three arguments (a distance and two angles), far and near, by which side it stands on. */
s16 Spl_r_pos[2][6] = {
    { 1000, 1300, -1300, 800, 1920, 1920 },
    { 700, 1100, -1100, 600, 2176, 1920 },
};

ObjMoveFunc Aida_Move_type[] = {
    Aida_Move_type00,
    Aida_Move_type01,
    Aida_Move_type02,
    Aida_Move_type03,
    Aida_Move_type04,
    Aida_Move_type05,
    Aida_Move_type06,
    Aida_Move_type07,
    Aida_Move_type08,
    Aida_Move_type09,
    Aida_Move_type0a,
};

u8 Aida_St_pos[] = {
    0, 0, 0, 2, 2, 0, 0, 2, 2, 2, 2,
};

u8 Spl_pos_ck_timer = 0xF;

ObjFunc Aida_mv_br_type00[] = {
    Aida_mv00_br,
    Aida_mv01_br_1,
    Aida_mv02_br_1,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br,
    Aida_mv0c_br_1,
    Aida_mv0d_br,
};

ObjMoveFunc Aida_mv_type00[] = {
    Aida_mv00,
    Aida_mv01,
    Aida_mv02,
    Aida_mv03,
    Aida_mv04,
    Aida_mv05,
    Aida_mv06,
    Aida_mv07,
    Aida_mv08,
    Aida_mv09,
    Aida_mv0a,
    Aida_mv04,
    Aida_mv03,
    Aida_mv04,
};

ObjFunc Aida_mv_br_type01[] = {
    Aida_mv00_br_1,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type02[] = {
    Aida_mv00_br,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type03[] = {
    Aida_mv00_br_1,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br_1,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type04[] = {
    Aida_mv00_br,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br_1,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type05[] = {
    Aida_mv00_br_1,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type06[] = {
    Aida_mv00_br,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type07[] = {
    Aida_mv00_br_1,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br_1,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type08[] = {
    Aida_mv00_br,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br_1,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type09[] = {
    Aida_mv00_br_1,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br_1,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Aida_mv_br_type0a[] = {
    Aida_mv00_br,
    Aida_mv01_br,
    Aida_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Aida_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Aida_mv0b_br_1,
    Aida_mv0c_br,
    Aida_mv0d_br,
};

u8 E_A_at_tbl[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void (*Aida_em_at00_pl[])(ENEMY_WORK *pEm, u32 type) = {
    Aida_em10_at00_pl,
    Aida_em25_at00_pl,
    Aida_em26_at00_pl,
};

void (*Aida_em_at00_spl[])(ENEMY_WORK *pEm, u32 type) = {
    Aida_em10_at00_spl,
    Aida_em25_at00_spl,
    Aida_em26_at00_spl,
};

void (*Aida_em_at01[])(ENEMY_WORK *pEm, u32 type) = {
    Aida_em10_at01,
    Aida_em25_at01,
    Aida_em26_at01,
};

ObjFunc Aida_mv05_w1_br_tbl[] = {
    Aida_mv05_w1_t0_br,
    Aida_mv05_w1_t1_br,
    Aida_mv05_w1_t2_br,
    Aida_mv05_w1_t3_br,
    Aida_mv05_w1_t4_br,
    Aida_mv05_w1_t5_br,
};

ObjMoveFunc Aida_mv05_w1_tbl[] = {
    Aida_mv05_w1_t0,
    Aida_mv05_w1_t1,
    Aida_mv05_w1_t2,
    Aida_mv05_w1_t3,
    Aida_mv05_w1_t4,
    Aida_mv05_w1_t5,
};

void (*Aida_em_at05[])(ENEMY_WORK *pEm, u32 type) = {
    Aida_em10_at05,
    Aida_em10_at05,
};

ObjMoveFunc Sherry_Move_type[] = {
    Sherry_Move_type00,
    Sherry_Move_type01,
    Sherry_Move_type02,
    Sherry_Move_type03,
    Sherry_Move_type04,
    Sherry_Move_type05,
    Sherry_Move_type06,
    Sherry_Move_type07,
    Sherry_Move_type08,
    Sherry_Move_type09,
    Sherry_Move_type0a,
};

u8 Sherry_St_pos[] = {
    0, 2, 2, 0, 0, 2, 2, 0, 0, 2, 2, 0,
};

ObjFunc Sherry_mv_br_type00[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type01[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type02[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type03[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type04[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type05[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type06[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type07[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type08[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type09[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ObjFunc Sherry_mv_br_type0a[] = {
    Sherry_mv00_br,
    Sherry_mv01_br,
    Sherry_mv02_br,
    Aida_mv03_br,
    Aida_mv04_br,
    Aida_mv05_br,
    Sherry_mv06_br,
    Aida_mv07_br,
    Aida_mv08_br,
    Aida_mv09_br,
    Aida_mv0a_br,
    Sherry_mv0b_br,
    Sherry_mv0c_br,
    Aida_mv0d_br,
};

ENEMY_WORK *gSplNearestEnemies[3];
s16 Em_dir[3];
u16 gSplNearestDists[3];

/* Where a character goes: the partner to a point beside the player, by SPL_MOVE_POINT_MASK of Move_flg (_FAR, _NEAR
   or _LAST), or to the player when that is in no area; any other to the script's point. Root_ck finds the way, and
   Dest_ll is the distance. */
void Spl_Root_ck_sys(ENEMY_WORK *pEm) {
    Vec3i Tv0;
    SVECTOR Sv0;
    s32 k = 0;
    s32 dx;
    s32 dz;

    if (pEm->Id == 0x45 || pEm->Id == 0x4F) {
        k = 1;
    }
    if (!(G.Status_flg & STATUS_PARTNER) || pEm != G.pEnemy[1]) {
        Tv0.x = pEm->Sce_free2;
        Tv0.z = pEm->Sce_free3;
        Tv0.y = 0;
        Root_ck(pEm, &Tv0, 0, 0);
        return;
    }
    switch (pEm->Free.spl.Move_flg & SPL_MOVE_POINT_MASK) {
        case SPL_MOVE_POINT_FAR:
            Spl_soba_pos_set(Spl_r_pos[k][0], Spl_r_pos[k][1], Spl_r_pos[k][2], &Sv0);
            pEm->Free.spl.Dest_x = Tv0.x = Sv0.x;
            Tv0.y = Sv0.y;
            pEm->Free.spl.Dest_z = Tv0.z = Sv0.z;
            break;
        case SPL_MOVE_POINT_LAST:
            Tv0.x = pEm->Free.spl.Dest_x;
            Tv0.y = 0;
            Tv0.z = pEm->Free.spl.Dest_z;
            break;
        case SPL_MOVE_POINT_NEAR:
            Spl_soba_pos_set(Spl_r_pos[k][3], Spl_r_pos[k][4], Spl_r_pos[k][5], &Sv0);
            pEm->Free.spl.Dest_x = Tv0.x = Sv0.x;
            Tv0.y = Sv0.y;
            pEm->Free.spl.Dest_z = Tv0.z = Sv0.z;
            break;
    }
    if ((u8) Guide_check(Tv0.x, Tv0.z) == 0xFF) {
        pEm->Free.spl.Dest_x = G.Player.M.t.x;
        pEm->Free.spl.Dest_z = G.Player.M.t.z;
        Tv0.x = G.Player.M.t.x;
        Tv0.z = G.Player.M.t.z;
    }
    Root_ck(pEm, &Tv0, 0, 0);
    dx = pEm->M.t.x - pEm->Free.spl.Dest_x;
    dz = pEm->M.t.z - pEm->Free.spl.Dest_z;
    pEm->pEnemy_neck = (ENEMY_WORK *)&G.Player;
    pEm->Free.spl.Dest_ll = SquareRoot0(dx * dx + dz * dz);
}

/* The partner by itself (Routine_0 1): counts the frames it is touched (pl_touch_count, SPL_TOUCH_LONG after 60) and
   the wait before the next shot, then Sherry_move for Ids 0x45 and 0x4F, Aida_move for the rest. */
void Spl_Auto(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->At_em_flg & AT_EM_PLAYER) {
        pEm->Free.spl.pl_touch_count = (pEm->Free.spl.pl_touch_count + 1) & SPL_TOUCH_COUNT_MASK;
        if (pEm->Free.spl.pl_touch_count > 60) {
            pEm->Free.spl.pl_touch_count |= SPL_TOUCH_LONG;
        }
    } else {
        pEm->Free.spl.pl_touch_count = 0;
    }
    if (pEm->Free.spl.attack_wait != 0) {
        pEm->Free.spl.attack_wait--;
    }
    if (pEm->Id == 0x45 || pEm->Id == 0x4F) {
        Sherry_move(pEm, Kan, Seq);
    } else {
        Aida_move(pEm, Kan, Seq);
    }
}

/* Empty; nothing calls it. */
void Aida(void) {
}

/* Each frame the nearest enemies (Spl_enemy_ck), every sixteenth the situation they make (Spl_em_pos_ck), kept in
   Type's low bits. A new one picks the point to follow (Aida_St_pos) and sets SPL_MOVE_NEW_SITUATION. Then the routine
   for the situation. */
void Aida_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Type;

    Spl_enemy_ck(pEm);
    if (Spl_pos_ck_timer == 0) {
        Type = pEm->Type & SPL_TYPE_SITUATION_MASK;
        pEm->Type &= EM_TYPE_FLAGS_MASK | SPL_TYPE_CHANGE | SPL_TYPE_CHANGE_2 | SPL_TYPE_PARTNER | SPL_TYPE_SWAP_PART11;
        pEm->Type |= Spl_em_pos_ck(pEm, 3000);
        pEm->Free.spl.Move_flg &= ~SPL_MOVE_NEW_SITUATION;
        if (Type != (pEm->Type & SPL_TYPE_SITUATION_MASK)) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_POINT_MASK;
            pEm->Free.spl.Move_flg = (pEm->Free.spl.Move_flg | Aida_St_pos[pEm->Type & SPL_TYPE_SITUATION_MASK]) |
                SPL_MOVE_NEW_SITUATION;
        }
        Spl_pos_ck_timer = 15;
    } else {
        Spl_pos_ck_timer--;
    }
    Aida_Move_type[pEm->Type & SPL_TYPE_SITUATION_MASK](pEm, Kan, Seq);
}

/* Situation 0, no enemy: the decision for Routine_1, then its move (Aida_mv_type00, the same in all of them). */
void Aida_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type00[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 1, one enemy near and ahead: the decision for Routine_1, then its move. */
void Aida_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type01[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 2, one enemy, not near, ahead of the player: the decision for Routine_1, then its move. */
void Aida_Move_type02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type02[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 3, one enemy near and behind: the decision for Routine_1, then its move. */
void Aida_Move_type03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type03[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 4, one enemy, not near, behind the player: the decision for Routine_1, then its move. */
void Aida_Move_type04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type04[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 5, several enemies near, all ahead: the decision for Routine_1, then its move. */
void Aida_Move_type05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type05[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 6, several enemies, none near, all ahead of the player: the decision for Routine_1, then its move. */
void Aida_Move_type06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type06[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 7, several enemies near, all behind: the decision for Routine_1, then its move. */
void Aida_Move_type07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type07[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 8, several enemies, none near, all behind the player: the decision for Routine_1, then its move. */
void Aida_Move_type08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type08[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 9, several enemies near, ahead and behind: the decision for Routine_1, then its move. */
void Aida_Move_type09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type09[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Situation 10, several enemies, none near, ahead of the player and behind: the decision for Routine_1, then its
   move. */
void Aida_Move_type0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv_br_type0a[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Aida_em10_at00_spl's test, on the target Spl_em_cdir_ck picks when (Type & SPL_TYPE_SITUATION_MASK) == 10
   (or Spl_pllock_get's, when that one is down or has EM_TYPE_AIM_LAST) */
void Aida_em10_at00_pl(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];

    if (pEm->Free.spl.attack_wait != 0) {
        return;
    }
    if ((Type & SPL_TYPE_SITUATION_MASK) == 10) {
        pTa = Spl_em_cdir_ck(pEm);
        if (pTa == NULL) {
            return;
        }
        if (pTa->Life < 0 || (pTa->Type & EM_TYPE_AIM_LAST)) {
            pTa = Spl_pllock_get(pEm, pTa);
        }
    }
    if (pTa != NULL && pTa->Life >= 0) {
        if (!(pTa->Type & EM_TYPE_AIM_LAST)) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            pEm->pEnemy_ptr = pTa;
            pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
            return;
        }
        if ((pTa->Type & 1) && (pTa->Be_flg & EM_BE_HITTABLE_LOW)) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            pEm->pEnemy_ptr = pTa;
            pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
        }
    }
}

/* Shoots (Routine_1 5) at the nearest enemy, aiming level, or down at one with EM_TYPE_AIM_LAST that can be hit low
   (EM_BE_HITTABLE_LOW). A second one within 3000 without EM_TYPE_AIM_LAST comes before the latter. Not while
   attack_wait runs. */
void Aida_em10_at00_spl(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L;

    if (pEm->Free.spl.attack_wait != 0) {
        return;
    }
    if (pTa != NULL && pTa->Life >= 0) {
        if (!(pTa->Type & EM_TYPE_AIM_LAST)) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            pEm->pEnemy_ptr = pTa;
            pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
            return;
        }
        if ((pTa->Type & 1) && (pTa->Be_flg & EM_BE_HITTABLE_LOW)) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            pEm->pEnemy_ptr = pTa;
            pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
        }
    }
    pTa = gSplNearestEnemies[1];
    L = gSplNearestDists[1];
    if (pTa != NULL && pTa->Life >= 0 && !(pTa->Type & EM_TYPE_AIM_LAST) && L < 3000) {
        *(s32 *)&pEm->Routine_0 = 0x1050000;
        pEm->pEnemy_ptr = pTa;
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
    }
}

/* Shoots (Routine_1 5) at Id 0x25 when the nearest enemy is within 1500, from 4999 above to under 2000 below; in
   situation 10 at the one Spl_em_cdir_ck picks. Aims up when it is over 2000 above, down when under 500 above. */
void Aida_em25_at00_pl(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];
    s16 dy;
    s32 Low;

    if ((Type & SPL_TYPE_SITUATION_MASK) == 10) {
        pTa = Spl_em_cdir_ck(pEm);
        if (pTa == NULL) {
            return;
        }
        if (pTa->Life < 0) {
            pTa = Spl_pllock_get(pEm, pTa);
        }
    }
    if (pTa == NULL) {
        return;
    }
    dy = pTa->M.t.y - pEm->M.t.y;
    if (pTa->Life < 0 || L >= 1500) {
        return;
    }
    Low = dy < -4999;
    if (Low) {
        return;
    }
    if (dy >= 2000) {
        return;
    }
    *(s32 *)&pEm->Routine_0 = 0x1050000;
    pEm->pEnemy_ptr = pTa;
    pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
    if (dy < -2000 && !Low) {
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_UP;
    }
    if (dy > -500 && dy < 2000) {
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
    }
}

/* Aida_em25_at00_pl's test on the nearest enemy, however far, then on the second one within 2000; neither with
   EM_TYPE_AIM_LAST. */
void Aida_em25_at00_spl(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L;
    s16 dy;
    s32 Low;

    if (pTa != NULL) {
        dy = pTa->M.t.y - pEm->M.t.y;
        if (pTa->Life >= 0 && !(pTa->Type & EM_TYPE_AIM_LAST)) {
            if (dy >= -4999) {
                if (dy < 2000) {
                    *(s32 *)&pEm->Routine_0 = 0x1050000;
                    pEm->pEnemy_ptr = pTa;
                    pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
                    dy = pTa->M.t.y - pEm->M.t.y;
                    if (dy < -2000) {
                        if (dy >= -4999) {
                            pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_UP;
                        }
                    }
                    if (dy > -500 && dy < 2000) {
                        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
                    }
                    return;
                }
            }
        }
    }
    pTa = gSplNearestEnemies[1];
    L = gSplNearestDists[1];
    if (pTa == NULL) {
        return;
    }
    dy = pTa->M.t.y - pEm->M.t.y;
    if (pTa->Life < 0 || (pTa->Type & EM_TYPE_AIM_LAST) || L >= 2000) {
        return;
    }
    Low = dy < -4999;
    if (Low) {
        return;
    }
    if (dy >= 2000) {
        return;
    }
    *(s32 *)&pEm->Routine_0 = 0x1050000;
    pEm->pEnemy_ptr = pTa;
    pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
    if (dy < -2000 && !Low) {
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_UP;
    }
    if (dy > -500 && dy < 2000) {
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
    }
}

/* Id 0x26 is never shot at. */
void Aida_em26_at00_pl(ENEMY_WORK *pEm, u32 Type) {
}

/* Id 0x26 is never shot at. */
void Aida_em26_at00_spl(ENEMY_WORK *pEm, u32 Type) {
}

/* ada think idle: her condition by her health, the attack test on the nearest enemy, then the next move by
   how far the point she follows is (over 6000 is never reached: over 3000 is tested first). The three
   tests for the same step stand apart (as one: 28 instructions differ). */
void Aida_mv00_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa;
    s32 hp;
    u32 Flg;

    if (pEm->Routine_2 == 0) {
        pEm->D_life_u = 0;
        hp = (pEm->Life << 12) / pEm->Max_life;
        if (G.partner_flags & PARTNER_POISONED) {
            pEm->D_life_u = 1;
        }
        if (hp < 2000) {
            pEm->D_life_u = 1;
        }
        if (hp < 800) {
            pEm->D_life_u = 2;
        }
    }
    pTa = gSplNearestEnemies[0];
    if (pTa != NULL && (G.Room_player_flg & ROOM_PL_SHOT)) {
        Aida_em_at00_pl[E_A_at_tbl[pTa->Id - 0x10]](pEm, pEm->Type);
    }
    Flg = Goto00_ck(pEm, pEm->Free.spl.Dest_x, pEm->Free.spl.Dest_z, 0x400);
    if (pEm->Free.spl.Move_flg & SPL_MOVE_NEW_SITUATION) {
        *(s32 *)&pEm->Routine_0 = !Flg ? 0x1010000 : 0x10C0000;
        return;
    }
    if ((pEm->Type & SPL_TYPE_SITUATION_MASK) == 10 && pEm->Free.spl.Dest_ll > 500) {
        *(s32 *)&pEm->Routine_0 = !Flg ? 0x1010000 : 0x10C0000;
        return;
    }
    if (pEm->Free.spl.Dest_ll > 3000) {
        *(s32 *)&pEm->Routine_0 = !Flg ? 0x1010000 : 0x10C0000;
        return;
    }
    if (pEm->Free.spl.Dest_ll > 6000) {
        *(s32 *)&pEm->Routine_0 = !Flg ? 0x1020000 : 0x10D0000;
        return;
    }
    if (pEm->L_pl < 4000 && G.Player.Routine_1 == 2 && !Cdir_ck2(pEm, (ENEMY_WORK *)&G.Player)
        && !Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200)) {
        *(s32 *)&pEm->Routine_0 = 0x1030000;
        return;
    }
    if (pEm->L_pl < 1000 && G.Player.Routine_1 == 1 && !Cdir_ck2(pEm, (ENEMY_WORK *)&G.Player)
        && !Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200)) {
        *(s32 *)&pEm->Routine_0 = 0x1030000;
    }
}

/* Aida_mv00_br with the other attack test (Aida_em_at00_spl) and only the distance after it. */
void Aida_mv00_br_1(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    s32 hp;
    u32 Flg;

    if (pEm->Routine_2 == 0) {
        pEm->D_life_u = 0;
        hp = (pEm->Life << 12) / pEm->Max_life;
        if (G.partner_flags & PARTNER_POISONED) {
            pEm->D_life_u = 1;
        }
        if (hp < 2000) {
            pEm->D_life_u = 1;
        }
        if (hp < 800) {
            pEm->D_life_u = 2;
        }
    }
    if (pTa != NULL) {
        Aida_em_at00_spl[E_A_at_tbl[pTa->Id - 0x10]](pEm, pEm->Type);
    }
    Flg = Goto00_ck(pEm, pEm->Free.spl.Dest_x, pEm->Free.spl.Dest_z, 0x400);
    if (pEm->Free.spl.Dest_ll > 3000) {
        *(s32 *)&pEm->Routine_0 = !Flg ? 0x1010000 : 0x10C0000;
    } else if (pEm->Free.spl.Dest_ll > 6000) {
        *(s32 *)&pEm->Routine_0 = !Flg ? 0x1020000 : 0x10D0000;
    }
}

/* Stands: the idle animation for its condition (D_life_u). */
void Aida_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u16 Pl_taiki_mot[3] = { 2, 5, 8 };

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Pl_taiki_mot[pEm->D_life_u] << 24) + 0x700;
            pEm->Routine_2 = 1;
        case 1:
            Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
            break;
    }
}

/* Shoots while walking: at the nearest enemy within 2500, aiming level, or down at one with EM_TYPE_AIM_LAST that
   can be hit low, at any distance. Not while attack_wait runs. */
void Aida_em10_at01(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if (pEm->Free.spl.attack_wait != 0) {
        return;
    }
    if (pTa == NULL || pTa->Life < 0) {
        return;
    }
    if (!(pTa->Type & EM_TYPE_AIM_LAST) && L < 2500) {
        *(s32 *)&pEm->Routine_0 = 0x1050000;
        pEm->pEnemy_ptr = pTa;
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
        return;
    }
    if (pTa->Life >= 0 && (pTa->Type & 1) && (pTa->Be_flg & EM_BE_HITTABLE_LOW)) {
        *(s32 *)&pEm->Routine_0 = 0x1050000;
        pEm->pEnemy_ptr = pTa;
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
    }
}

/* Shoots while walking at Id 0x25, the nearest enemy, within 2500; heights and aim as in Aida_em25_at00_pl. */
void Aida_em25_at01(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];
    s16 dy;
    s32 Low;

    if (pTa == NULL) {
        return;
    }
    dy = pTa->M.t.y - pEm->M.t.y;
    if (pTa->Life < 0 || (pTa->Type & EM_TYPE_AIM_LAST) || L >= 2500) {
        return;
    }
    Low = dy < -4999;
    if (Low) {
        return;
    }
    if (dy >= 2000) {
        return;
    }
    *(s32 *)&pEm->Routine_0 = 0x1050000;
    pEm->pEnemy_ptr = pTa;
    pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_LEVEL;
    if (dy < -2000 && !Low) {
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_UP;
    }
    if (dy > -500 && dy < 2000) {
        pEm->Status_flg = (pEm->Status_flg & ~EM_ST_AIM_MASK) | EM_ST_AIM_DOWN;
    }
}

/* Id 0x26 is never shot at. */
void Aida_em26_at01(ENEMY_WORK *pEm, u32 Type) {
}

/* Decides while walking: after 60 frames against a wall turns aside for 30; hurt, or with an enemy within 2000 and
   nearer than the player, may shoot. Then routine 0xB at the point it follows, 2 over 5000 from it, 3 to give way
   to a running player, else on toward the point, round an enemy ahead. */
void Aida_mv01_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if (pEm->Sca_info.w & SCA_HIT_WALL) {
        if (!(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && ++pEm->Free.spl.Sake_timer > 60) {
            pEm->Free.spl.Move_flg |= SPL_MOVE_AVOID_WALL;
            pEm->Free.spl.Sake_dir = pEm->Cdir.y + 0x880 - (((Rnd() >> (Rnd() & 3)) & 1) << 8);
            pEm->Free.spl.Sake_timer = 30;
            return;
        }
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)) {
        pEm->Free.spl.Sake_timer = 0;
    }
    if ((pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && pEm->Free.spl.Sake_timer != 0) {
        Goto01(pEm, pEm->Free.spl.Sake_dir, 0x28);
        if (--pEm->Free.spl.Sake_timer == 0) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
        }
        return;
    }
    if (pTa != NULL) {
        if (pEm->D_life_u != 0) {
            Aida_em_at01[E_A_at_tbl[pTa->Id - 0x10]](pEm, pEm->Type);
        }
        if (L < 2000 && L < pEm->L_pl) {
            Aida_em_at01[E_A_at_tbl[pTa->Id - 0x10]](pEm, pEm->Type);
        }
    }
    if (pEm->Free.spl.Dest_ll < 300) {
        *(s32 *)&pEm->Routine_0 = 0x10B0000;
        return;
    }
    if (pEm->Free.spl.Dest_ll > 5000) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
        return;
    }
    if (pEm->Free.spl.Dest_ll < 2000 && G.Player.Routine_1 == 2
        && Cdir_ck2(pEm, (ENEMY_WORK *)&G.Player) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1030000;
        return;
    }
    if (L < 1500 && Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 1200) == 0 && !(pEm->Sca_info.w & SCA_HIT_WALL)) {
        Goto00(pEm, pTa->M.t.x, pTa->M.t.z, -0x28);
    } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x28);
    }
    Oma_Spl_updown_ck(pEm);
}

/* Aida_mv01_br without the enemies, for situation 0. */
void Aida_mv01_br_1(ENEMY_WORK *pEm) {
    if (pEm->Sca_info.w & SCA_HIT_WALL) {
        if (!(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && ++pEm->Free.spl.Sake_timer > 60) {
            pEm->Free.spl.Move_flg |= SPL_MOVE_AVOID_WALL;
            pEm->Free.spl.Sake_dir = pEm->Cdir.y + 0x880 - (((Rnd() >> (Rnd() & 3)) & 1) << 8);
            pEm->Free.spl.Sake_timer = 30;
            return;
        }
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)) {
        pEm->Free.spl.Sake_timer = 0;
    }
    if ((pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && pEm->Free.spl.Sake_timer != 0) {
        Goto01(pEm, pEm->Free.spl.Sake_dir, 0x28);
        if (--pEm->Free.spl.Sake_timer == 0) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
        }
        return;
    }
    if (pEm->Free.spl.Dest_ll < 300) {
        *(s32 *)&pEm->Routine_0 = 0x10B0000;
        return;
    }
    if (pEm->Free.spl.Dest_ll > 5000) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
        return;
    }
    if (pEm->Free.spl.Dest_ll < 2000 && G.Player.Routine_1 == 2
        && Cdir_ck2(pEm, (ENEMY_WORK *)&G.Player) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1030000;
        return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x28);
    Oma_Spl_updown_ck(pEm);
}

/* Walks: the animation for its condition, with step sounds, a third slower in water over 500 deep. After 60 frames
   within 1500 of the player, or against a wall within 1500 of its goal, it turns to the player (routine 4). */
void Aida_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_walk_mot[3] = { 0, 3, 6 };
    s32 anim;

    switch (pEm->Routine_2) {
        case 0:
            anim = Pl_walk_mot[pEm->D_life_u];
            pEm->Routine_2 = 1;
            pEm->Timer0 = 60;
            pEm->Timer1 = 60;
            pEm->anim.w = (anim << 24) + 0x700;
        case 1:
            Spd_get(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0);
            Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
            if (*pEm->pNow_seq & SEQ_STEP) {
                Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            }
            if (pEm->Free.spl.Dest_ll < 1500 && (pEm->Sca_info.w & SCA_HIT_WALL)) {
                if (--pEm->Timer0 == 0) {
                    *(s32 *)&pEm->Routine_0 = 0x1040000;
                }
            } else {
                pEm->Timer0 = 60;
            }
            if (pEm->L_pl < 1500) {
                if (--pEm->Timer1 == 0) {
                    *(s32 *)&pEm->Routine_0 = 0x1040000;
                }
            } else {
                pEm->Timer1 = 60;
            }
            break;
    }
    if ((s16)pEm->Water < pEm->Ground - 500) {
        pEm->Spd.v.x -= pEm->Spd.v.x / 3;
    }
    Add_speedXZ(pEm, 0);
}

/* Decides while running: turns aside from a wall as in Aida_mv01_br, for 15 frames; walks within 3000 of the point
   it follows, else goes on toward it, round an enemy ahead within 2000. */
void Aida_mv02_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if (pEm->Sca_info.w & SCA_HIT_WALL) {
        if (!(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && ++pEm->Free.spl.Sake_timer > 60) {
            pEm->Free.spl.Move_flg |= SPL_MOVE_AVOID_WALL;
            pEm->Free.spl.Sake_dir = pEm->Cdir.y + 0x880 - (((Rnd() >> (Rnd() & 3)) & 1) << 8);
            pEm->Free.spl.Sake_timer = 15;
            return;
        }
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)) {
        pEm->Free.spl.Sake_timer = 0;
    }
    if ((pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && pEm->Free.spl.Sake_timer != 0) {
        Goto01(pEm, pEm->Free.spl.Sake_dir, 0x50);
        if (--pEm->Free.spl.Sake_timer == 0) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
        }
        return;
    }
    if (pEm->Free.spl.Dest_ll < 3000) {
        *(s32 *)&pEm->Routine_0 = 0x1010000;
        return;
    }
    if (L < 2000 && Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 0x400) == 0 && !(pEm->Sca_info.w & SCA_HIT_WALL)) {
        Goto00(pEm, pTa->M.t.x, pTa->M.t.z, -0x38);
    } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x38);
    }
    Oma_Spl_updown_ck(pEm);
}

/* Aida_mv02_br without the enemies, for situation 0. */
void Aida_mv02_br_1(ENEMY_WORK *pEm) {
    if (pEm->Sca_info.w & SCA_HIT_WALL) {
        if (!(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && ++pEm->Free.spl.Sake_timer > 60) {
            pEm->Free.spl.Move_flg |= SPL_MOVE_AVOID_WALL;
            pEm->Free.spl.Sake_dir = pEm->Cdir.y + 0x880 - (((Rnd() >> (Rnd() & 3)) & 1) << 8);
            pEm->Free.spl.Sake_timer = 15;
            return;
        }
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)) {
        pEm->Free.spl.Sake_timer = 0;
    }
    if ((pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && pEm->Free.spl.Sake_timer != 0) {
        Goto01(pEm, pEm->Free.spl.Sake_dir, 0x50);
        if (--pEm->Free.spl.Sake_timer == 0) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
        }
        return;
    }
    if (pEm->Free.spl.Dest_ll < 3000) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x38);
    Oma_Spl_updown_ck(pEm);
}

/* Runs: the animation for its condition, with step sounds; at half speed while that blends in, a third slower in
   water over 500 deep. */
void Aida_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Pl_run_mot[3] = { 1, 4, 7 };
    s32 anim;

    switch (pEm->Routine_2) {
        case 0:
            anim = Pl_run_mot[pEm->D_life_u];
            pEm->Routine_2 = 1;
            pEm->anim.w = (anim << 24) + 0x700;
        case 1:
            Spd_get(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0);
            Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
            if (*pEm->pNow_seq & SEQ_STEP) {
                Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            }
            break;
    }
    if (pEm->anim.b[2] != 0) {
        pEm->Spd.v.x >>= 1;
    }
    if ((s16)pEm->Water < pEm->Ground - 500) {
        pEm->Spd.v.x -= pEm->Spd.v.x / 3;
    }
    Add_speedXZ(pEm, 0);
}

/* Decides while giving way to the player: turns, one way or the other by the side of the player it is on, and
   stands again once it faces as the player does (after 6 frames at least) or after 120 frames. */
void Aida_mv03_br(ENEMY_WORK *pEm) {
    if (pEm->Routine_2 == 0) {
        pEm->Timer1 = Goto00_ck((ENEMY_WORK *)&G.Player, pEm->M.t.x, pEm->M.t.z, 1) * 96;
        if (pEm->Timer1 == 0) {
            pEm->Timer1 = 0x60;
        }
        pEm->Timer2 = 0;
    }
    if (Goto01_ck(pEm, G.Player.Cdir.y, 0x200) == 0 && pEm->Timer2 >= 6) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    }
    if (pEm->Timer2 >= 0x79) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    }
    pEm->Cdir.y += pEm->Timer1;
}

/* Walks backward: the animation for its condition, with step sounds, at half speed while that blends in. Routine
   0xC uses it too. */
void Aida_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Pl_backwalk_mot[3] = { 0, 9, 9 };
    s32 anim;

    switch (pEm->Routine_2) {
        case 0:
            anim = Pl_backwalk_mot[pEm->D_life_u];
            pEm->Routine_2 = 1;
            pEm->Timer2 = 0;
            pEm->anim.w = (anim << 24) + 0x700;
            pEm->Timer1 = Goto00_ck((ENEMY_WORK *)&G.Player, pEm->M.t.x, pEm->M.t.z, 1) << 7;
            if (pEm->Timer1 == 0) {
                pEm->Timer1 = 0x80;
            }
            pEm->Timer0 = 60;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x200);
            if (*pEm->pNow_seq & SEQ_STEP) {
                Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            }
            pEm->Timer2++;
            break;
    }
    if (pEm->anim.b[2] != 0) {
        pEm->Spd.v.x >>= 1;
    }
    Add_speedXZ(pEm, 0);
}

/* Turns to the player, then stands. */
void Aida_mv04_br(ENEMY_WORK *pEm) {
    if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x50) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    } else {
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x50);
    }
}

/* Turns on the spot: the walking animation, with step sounds, without moving. Routines 0xB and 0xD use it too. */
void Aida_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Pl_rot_mot[3] = { 0, 3, 6 };
    s32 anim;

    switch (pEm->Routine_2) {
        case 0:
            anim = Pl_rot_mot[pEm->D_life_u];
            pEm->Routine_2 = 1;
            pEm->Spd.w = 0;
            pEm->Spd.v.z = 0;
            pEm->anim.w = (anim << 24) + 0x700;
        case 1:
            Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
            if (*pEm->pNow_seq & SEQ_STEP) {
                Snd_se_walk(0, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
            }
            break;
    }
}

/* Decides while shooting: the entry for Routine_2. */
void Aida_mv05_br(ENEMY_WORK *pEm) {
    Aida_mv05_w1_br_tbl[pEm->Routine_2](pEm);
}

/* Shoots: the step for Routine_2, its foot kept in place once the first animation has blended in. */
void Aida_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv05_w1(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);
    if (pEm->Routine_2 != 0 || pEm->anim.b[2] == 0) {
        Foot_set_pl(pEm, 0, 1);
    }
}

/* Shooting, by Routine_2: 0 raises the gun, 1 aims, 2 fires, 3 lowers it, 4 loads it, 5 turns to the target. */
void Aida_mv05_w1(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Aida_mv05_w1_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Aida_mv05_w1_t0_br(ENEMY_WORK *pEm) {
}

/* Raises the gun, turning to the target with the head straight ahead, then aims. */
void Aida_mv05_w1_t0(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x9000700;
            pEm->Timer3 = 6;
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
            pEm->Free.spl.Move_flg |= SPL_MOVE_SHOT_HIT;
            if ((s16)pEm->Water != 0 && (s16)pEm->Water < pEm->Ground) {
                Pl_water(pEm);
            }
        case 1:
            if (pEm->pEnemy_ptr != pEm) {
                Goto00(pEm, pEm->pEnemy_ptr->M.t.x, pEm->pEnemy_ptr->M.t.z, 0xD8);
            }
            pEm->Routine_3 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2:
            *(s16 *)&pEm->Routine_2 = 0x100;
            pEm->anim.b[2] = 7;
            break;
    }
}

/* Whether to fire, while aiming: the gun goes down when the target is hurt already or dead; else it fires, at one
   with EM_TYPE_AIM_LAST only while aiming down with an enemy near (SPL_TYPE_ENEMY_NEAR in its own Type). Timer3 is
   counted but changes nothing. */
void Aida_em10_at05(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTa = pEm->pEnemy_ptr;

    if (pTa->Damage_cnt != 0 || pTa->Life < 0) {
        *(s16 *)&pEm->Routine_2 = 0x300;
        return;
    }
    if (!(pTa->Type & EM_TYPE_AIM_LAST)) {
        if (--pEm->Timer3 >= 0) {
            *(s16 *)&pEm->Routine_2 = 0x200;
            return;
        }
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->Timer3 = 13;
        return;
    }
    if ((pEm->Type & SPL_TYPE_ENEMY_NEAR) && (pEm->Status_flg & EM_ST_AIM_DOWN)) {
        if (--pEm->Timer3 >= 0) {
            *(s16 *)&pEm->Routine_2 = 0x200;
            return;
        }
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->Timer3 = 13;
        return;
    }
    if (pTa->Life < 0 || (pTa->Type & EM_TYPE_AIM_LAST)) {
        *(s16 *)&pEm->Routine_2 = 0x300;
    }
}

/* Decides while aiming: the gun goes down when the last shot hit nothing (SPL_MOVE_SHOT_HIT off). Waits while an aim
   up or down blends in, then the test for the target's Id (Aida_em_at05). */
void Aida_mv05_w1_t1_br(ENEMY_WORK *pEm) {
    if (!(pEm->Free.spl.Move_flg & SPL_MOVE_SHOT_HIT)) {
        *(s16 *)&pEm->Routine_2 = 0x300;
        return;
    }
    if ((pEm->Status_flg & (EM_ST_AIM_DOWN | EM_ST_AIM_UP)) && pEm->anim.b[2] != 0) {
        return;
    }
    Aida_em_at05[E_A_at_tbl[pEm->pEnemy_ptr->Id - 0x10]](pEm, pEm->Type);
}

/* spl attack aiming: the animation by the aim's height (the top bits of Status_flg), and after 30 frames
   the weapon goes down */
void Aida_mv05_w1_t1(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Gun_taiki_mot[5] = { 0, 15, 11, 0, 13 };
    u16 Jtg_no = pEm->Status_flg;
    u8 step = pEm->Routine_3;

    Jtg_no >>= 13;
    if (step == 0) {
        s32 anim;

        pEm->Routine_3 = 1;
        anim = Gun_taiki_mot[Jtg_no];
        pEm->Timer0 = 30;
        pEm->anim.w = (anim << 24) + 0x700;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    if (--pEm->Timer0 == 0) {
        *(s16 *)&pEm->Routine_2 = 0x300;
    }
}

void Aida_mv05_w1_t2_br(ENEMY_WORK *pEm) {
}

void Aida_mv05_w1_t2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Gun_at_mot[5] = { 0, 14, 10, 0, 12 };
    SVECTOR Sv;
    s32 anim;
    u8 Tmp_id;
    u32 Ck;

    if (pEm->Routine_3 == 0) {
        PARTS_W *pP_ptr;

        Tmp_id = pEm->Id;
        pEm->Routine_3 = 1;
        anim = Gun_at_mot[pEm->Status_flg >> 13];
        pEm->Id = 1;
        pEm->anim.w = (anim << 24) + 0x700;
        Hand_ck(pEm, pEm->pSin_parts_ptr[14].Workm.t.y, 3);
        pEm->Id = Tmp_id;
        init_Weapon_at(pEm, &Pl_weapon_tbl[2][Gun_jtg_bit[(u32)pEm->Be_flg >> 29]]);
        pEm->Free.spl.Move_flg &= ~SPL_MOVE_SHOT_HIT;
        if ((s16)pEm->Water != 0 && (s16)pEm->Water < pEm->Ground) {
            Pl_water(pEm);
        }
        pP_ptr = pEm->pSin_parts_ptr;
        Sv.x = 138;
        Sv.y = 615;
        Sv.z = 8;
        Esp_call(0x030A0E00, 0, &pP_ptr[11].Workm, &Sv);
        gEffectSlots[(u8)Esp_call(0x01000E00, 0, &pP_ptr[11].Workm, &Sv)].Padd0 = 1;
    }
    Ck = Weapon_at_ck(pEm, ((u32)pEm->Be_flg >> 29) | 0x20000,
                             &Pl_weapon_tbl[2][Gun_jtg_bit[(u32)pEm->Be_flg >> 29]]);
    if (Ck != 0 && Ck != 0xFF) {
        pEm->Free.spl.Move_flg |= SPL_MOVE_SHOT_HIT;
    }
    if (Joint_move(pEm, Kan, Seq, 0x200)) {
        *(s16 *)&pEm->Routine_2 = 0x100;
    }
}

void Aida_mv05_w1_t3_br(ENEMY_WORK *pEm) {
}

/* Lowers the gun, the raising animation backward, and stands; no new shot for 30 frames. */
void Aida_mv05_w1_t3(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x09010F00;
    }
    if (Joint_move(pEm, Kan, Seq, 0x100 | LATE_BACKWARD)) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
        pEm->Free.spl.attack_wait = 0x1E;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
    }
}

void Aida_mv05_w1_t4_br(ENEMY_WORK *pEm) {
}

/* Loads the gun, then aims again. No code sets this step. */
void Aida_mv05_w1_t4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x10000700;
    }
    if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
    }
}

void Aida_mv05_w1_t5_br(ENEMY_WORK *pEm) {
}

/* Turns to the target, then aims. No code sets this step. */
void Aida_mv05_w1_t5(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTa;

    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x09030F00;
            /* fallthrough */
        case 1:
            pTa = pEm->pEnemy_ptr;
            Goto00(pEm, pTa->M.t.x, pTa->M.t.z, 0xD8);
            if (Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 0x10) == 0) {
                *(s16 *)&pEm->Routine_2 = 0x100;
            }
            return;
    }
}

void Aida_mv06_br(ENEMY_WORK *pEm) {
}

/* Routine_2: 0 and 4 set the animation and fall into 1 and 5, which run Joint_move and
   step on by what it returns; 6 ends the routine (back to Aida_mv00) */
void Aida_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 1;
            pEm->Spd.w = 0;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2:
            pEm->Routine_2 = 4;
            break;
        case 4:
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 5;
        case 5:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD);
            break;
        case 6:
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            break;
    }
}

void Aida_mv07_br(ENEMY_WORK *pEm) {
}

/* Takes the stairs, safe from hits: turns to the heading Timer0, then the room's animations up, or down with Timer2
   set, the middle one repeated by the floors in Timer1. At the end sets the room flag Set_flg_no and stands. */
void Aida_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 pl_mv07_mot[2] = { 0, 3 };
    u8 step;
    u8 total;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        /* fallthrough */
    case 1:
        Goto01(pEm, pEm->Timer0, 0x50);
        if (Goto01_ck(pEm, pEm->Timer0, 0x28) == 0) {
            pEm->Routine_2 = 2;
            Goto01(pEm, pEm->Timer0, 0x50);
        }
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        total = pEm->nFloor + pEm->Timer1;
        step = pl_mv07_mot[pEm->Timer2];
        pEm->Routine_2 = 3;
        pEm->nFloor = total;
        pEm->anim.w = (step << 24) + 0x300;
        if (pEm->Timer2 != 0) {
            pEm->nFloor = total - (pEm->Timer1 << 1);
        }
        /* fallthrough */
    case 3:
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400) != 0) {
            pEm->Routine_2 = 4;
            pEm->anim.w = (pl_mv07_mot[pEm->Timer2] + 1) << 24;
            if (--pEm->Timer1 == 0) {
                pEm->Routine_2 = 5;
                pEm->anim.w = (pl_mv07_mot[pEm->Timer2] + 2) << 24;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    case 4:
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200) != 0) {
            if (--pEm->Timer1 == 0) {
                pEm->Routine_2 = 5;
                pEm->anim.w = (pl_mv07_mot[pEm->Timer2] + 2) << 24;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    case 5:
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200) != 0) {
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            Flg_on(G.Room_flg, pEm->Set_flg_no);
            pEm->Routine_1 = 6;
            pEm->Routine_2 = 0;
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    }
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
    }
}

void Aida_mv08_br(ENEMY_WORK *pEm) {
}

/* Climbs up a floor: turns square to the edge, then the room's animation, moved on and 1800 up at a fixed frame,
   for a part of it safe from hits. With CLIMB_DOWN it goes on to Aida_mv09 instead. Then the partner decides
   again; a scripted character walks or runs on. */
void Aida_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 y; /* the heading, and in case 4 Routine_1 */

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.b[0] = 6;
        if (pEm->Routine_2 & CLIMB_DOWN) {
            pEm->anim.b[0] = 7;
        }
        pEm->anim.b[2] = 7;
        pEm->anim.b[1] = 0;
        pEm->anim.w = 0x700;
        pEm->Spd.v.x = 50;
        pEm->Cdir.y = pEm->climb_dir;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        y = (u16)pEm->Cdir.y;
        if (y & 0x200) {
            pEm->Cdir.y = y + ((y >> 2) & 0xFF);
        } else {
            pEm->Cdir.y = y - ((y >> 2) & 0xFF);
        }
        y = (u16)pEm->Cdir.y;
        if (!(y & 0x3E0)) {
            pEm->Cdir.y = y & 0xFF00;
            pEm->Routine_3 = 2;
            if (pEm->Routine_2 & CLIMB_DOWN) {
                pEm->Routine_3 = 0;
                pEm->Routine_1++;
            }
        }
        return;
    case 2:
        pEm->Routine_3 = 3;
        pEm->anim.b[0] = 6;
        pEm->anim.b[2] = 3;
        /* fallthrough */
    case 3:
        if (pEm->anim.b[1] == 0x11) {
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        }
        if (pEm->Id == 0x45 || pEm->Id == 0x4F) {
            if (pEm->anim.b[1] == 0x63) {
                pEm->anim.b[2] = 0;
                if (pEm->Id < 0x10) {
                    pEm->Spd.v.x = Up_add_Spl_tbl[pEm->Id + 0x10];
                } else {
                    pEm->Spd.v.x = Up_add_Spl_tbl[pEm->Id - 0x40];
                }
                Add_speedXZ(pEm, 0);
                pEm->M.t.y -= 1800;
                pEm->Ground -= 1800;
                pEm->nFloor++;
                pEm->Old_x = pEm->Sca_old_x = pEm->M.t.x;
                pEm->Old_z = pEm->Sca_old_z = pEm->M.t.z;
                pEm->Old_y = pEm->M.t.y;
            }
            if (pEm->anim.b[1] == 0x77) {
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
            }
        } else {
            if (pEm->anim.b[1] == 0x1D) {
                if (pEm->Id < 0x10) {
                    pEm->Spd.v.x = Up_add_Spl_tbl[pEm->Id + 0x10];
                } else {
                    pEm->Spd.v.x = Up_add_Spl_tbl[pEm->Id - 0x40];
                }
                Add_speedXZ(pEm, 0);
                pEm->M.t.y -= 1800;
                pEm->Ground -= 1800;
                pEm->nFloor++;
                pEm->Old_x = pEm->Sca_old_x = pEm->M.t.x;
                pEm->Old_z = pEm->Sca_old_z = pEm->M.t.z;
                pEm->Old_y = pEm->M.t.y;
            }
            if (pEm->anim.b[1] == 0x31) {
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
            }
        }
        pEm->Routine_3 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        break;
    case 4:
        if (!(G.Status_flg & STATUS_PARTNER) || pEm != G.pEnemy[1]) {
            s32 next = 0x16;

            y = pEm->Routine_1;
            if (y == next) {
                next = 4;
            } else {
                next = 5;
            }
            pEm->Routine_1 = next;
        } else {
            pEm->Routine_1 = 0;
        }
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        return;
    }
    if (*pEm->pNow_seq & SEQ_STEP) {
        Snd_se_walk(1, ((*pEm->pNow_seq & SEQ_STEP_FOOT_1) >> 13) * 3 + 4, pEm);
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
    }
}

void Aida_mv09_br(ENEMY_WORK *pEm) {
}

/* Jumps down a floor, safe from hits: the room's animation 7, 8 while it falls, 30 faster a frame, and 9 (or 7) to
   land. Then as at the end of Aida_mv08. */
void Aida_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 value;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.b[0] = 7;
        pEm->anim.b[2] = 7;
        pEm->anim.b[1] = 0;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
        /* fallthrough */
    case 1:
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        value = pEm->Id;
        if (value == 0x45 || value == 0x4F) {
            if (pEm->anim.b[1] == 0x1D) {
                pEm->Routine_3 = 2;
            }
        } else if (pEm->anim.b[1] == 0xE) {
            pEm->Routine_3 = 2;
        }
        break;
    case 2:
        pEm->Routine_3 = 3;
        pEm->anim.b[0] = 8;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = 0;
        pEm->Timer0 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        if (pEm->Id < 0x10) {
            pEm->Spd.v.x = Down_add_Spl_tbl[pEm->Id + 0x10];
        } else {
            pEm->Spd.v.x = Down_add_Spl_tbl[pEm->Id - 0x40];
        }
        pEm->Spd.v.z = 0;
        Add_speedXZ(pEm, 0);
        pEm->Timer0 = 5;
        pEm->M.t.y += 0x226;
        pEm->nFloor--;
        pEm->Old_x = pEm->Sca_old_x = pEm->M.t.x;
        pEm->Old_z = pEm->Sca_old_z = pEm->M.t.z;
        pEm->Old_y = pEm->M.t.y;
        /* fallthrough */
    case 3:
        pEm->M.t.y += pEm->Timer0++ * 0x1E;
        pEm->Ground = Sca_get_ground(&pEm->M.t, 400, SCA_ID_STOPS_PLAYER, 1);
        pEm->Old_x = pEm->Sca_old_x = pEm->M.t.x;
        pEm->Old_z = pEm->Sca_old_z = pEm->M.t.z;
        pEm->Old_y = pEm->M.t.y;
        pEm->nFloor = pEm->M.t.y / -1800;
        Sca_ck_hit(&pEm->M.t, 400, 1 << (pEm->M.t.y / -1800), SCA_ID_STOPS_PLAYER);
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        if (pEm->Ground - 0x12C < pEm->M.t.y) {
            pEm->Routine_3 = 4;
        }
        break;
    case 4:
        pEm->Routine_3 = 5;
        pEm->anim.b[0] = 9;
        if ((pEm->Routine_2 & 0xC) >= 5) {
            pEm->anim.b[0] = 7;
        }
        pEm->anim.b[1] = 4;
        pEm->anim.b[2] = 7;
        pEm->M.t.y = pEm->Ground;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        Snd_se_walk(1, 4, pEm);
        G.Room_player_flg |= ROOM_PL_LOUD_STEP;
        /* fallthrough */
    case 5:
        pEm->nFloor = pEm->M.t.y / -1800;
        pEm->Routine_3 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        break;
    case 6:
        if (!(G.Status_flg & STATUS_PARTNER) || pEm != G.pEnemy[1]) {
            s32 next = 0x17;

            value = pEm->Routine_1;
            if (value == next) {
                next = 4;
            } else {
                next = 5;
            }
            pEm->Routine_1 = next;
        } else {
            pEm->Routine_1 = 0;
        }
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        break;
    }
}

void Aida_mv0a_br(ENEMY_WORK *pEm) {
}

void Aida_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

/* Turns to face as the player does, then stands. */
void Aida_mv0b_br(ENEMY_WORK *pEm) {
    if (Goto01_ck(pEm, G.Player.Cdir.y, 0x50) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    } else {
        Goto01(pEm, G.Player.Cdir.y, 0xA0);
    }
}

/* Turns to face the opposite way from the player, then stands. */
void Aida_mv0b_br_1(ENEMY_WORK *pEm) {
    if (Goto01_ck(pEm, G.Player.Cdir.y + 0x800, 0x50) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    } else {
        Goto01(pEm, G.Player.Cdir.y + 0x800, 0xA0);
    }
}

/* Empty; nothing calls it. */
void Aida_mv0b(void) {
}

/* Decides while walking backward to the point it follows: routine 0xB within 200 of it; turns round to it (0xD)
   after 60 frames, or sooner when it is over 1000 off or the player moves away. Keeps its back to the point, unless
   an enemy is within 1500. */
void Aida_mv0c_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if (pEm->Routine_2 == 0) {
        pEm->Timer0 = 60;
    }
    if (pEm->Timer0 != 0) {
        pEm->Timer0--;
    }
    if (pEm->Free.spl.Dest_ll < 200) {
        *(s32 *)&pEm->Routine_0 = 0x010B0000;
        return;
    }
    if (pEm->Timer0 < 30 && pEm->Free.spl.Dest_ll > 1000) {
        *(s32 *)&pEm->Routine_0 = 0x010D0000;
        return;
    }
    if (pEm->Free.spl.Dest_ll > 700 && G.Player.Spd.v.x > 100) {
        *(s32 *)&pEm->Routine_0 = 0x010D0000;
    }
    if (pEm->Timer0 == 0) {
        *(s32 *)&pEm->Routine_0 = 0x010D0000;
    }
    if (L < 1500 && !(pEm->Sca_info.w & SCA_HIT_WALL)) {
        /* sic: the enemy's x with the partner's own z */
        Goto00(pEm, pTa->M.t.x, pEm->M.t.z, 0x30);
    } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
    }
}

/* Aida_mv0c_br without the enemies, for situation 0. */
void Aida_mv0c_br_1(ENEMY_WORK *pEm) {
    if (pEm->Routine_2 == 0) {
        pEm->Timer0 = 0x3C;
    }
    if (pEm->Timer0 != 0) {
        pEm->Timer0--;
    }
    if (pEm->Free.spl.Dest_ll < 200) {
        *(s32 *)&pEm->Routine_0 = 0x10B0000;
        return;
    }
    if (pEm->Timer0 < 30 && pEm->Free.spl.Dest_ll > 1000) {
        *(s32 *)&pEm->Routine_0 = 0x10D0000;
        return;
    }
    if (pEm->Free.spl.Dest_ll > 700 && G.Player.Spd.v.x > 100) {
        *(s32 *)&pEm->Routine_0 = 0x10D0000;
    }
    if (pEm->Timer0 == 0) {
        *(s32 *)&pEm->Routine_0 = 0x10D0000;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
}

/* Turns to the point it follows, then walks. */
void Aida_mv0d_br(ENEMY_WORK *pEm) {
    if (Goto00_ck(pEm, pEm->Free.spl.Dest_x, pEm->Free.spl.Dest_z, 0x50) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    } else {
        Goto00(pEm, pEm->Free.spl.Dest_x, pEm->Free.spl.Dest_z, 0xA0);
    }
}

/* Aida_move for Ids 0x45 and 0x4F, with their own points to follow (Sherry_St_pos) and routines. */
void Sherry_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Type;

    Spl_enemy_ck(pEm);
    if (Spl_pos_ck_timer == 0) {
        Type = pEm->Type & SPL_TYPE_SITUATION_MASK;
        pEm->Type &= EM_TYPE_FLAGS_MASK | SPL_TYPE_CHANGE | SPL_TYPE_CHANGE_2 | SPL_TYPE_PARTNER | SPL_TYPE_SWAP_PART11;
        pEm->Type |= Spl_em_pos_ck(pEm, 3000);
        pEm->Free.spl.Move_flg &= ~SPL_MOVE_NEW_SITUATION;
        if (Type != (pEm->Type & SPL_TYPE_SITUATION_MASK)) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_POINT_MASK;
            pEm->Free.spl.Move_flg = (pEm->Free.spl.Move_flg | Sherry_St_pos[pEm->Type & SPL_TYPE_SITUATION_MASK]) |
                SPL_MOVE_NEW_SITUATION;
        }
        Spl_pos_ck_timer = 15;
    } else {
        Spl_pos_ck_timer--;
    }
    Sherry_Move_type[pEm->Type & SPL_TYPE_SITUATION_MASK](pEm, Kan, Seq);
}

/* Situation 0, no enemy: the decision for Routine_1, then its move, Aida_mv_type00's but for standing
   (Sherry_mv00). */
void Sherry_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type00[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 1, one enemy near and ahead: the decision for Routine_1, then its move. */
void Sherry_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type01[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 2, one enemy, not near, ahead of the player: the decision for Routine_1, then its move. */
void Sherry_Move_type02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type02[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 3, one enemy near and behind: the decision for Routine_1, then its move. */
void Sherry_Move_type03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type03[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 4, one enemy, not near, behind the player: the decision for Routine_1, then its move. */
void Sherry_Move_type04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type04[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 5, several enemies near, all ahead: the decision for Routine_1, then its move. */
void Sherry_Move_type05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type05[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 6, several enemies, none near, all ahead of the player: the decision for Routine_1, then its move. */
void Sherry_Move_type06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type06[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 7, several enemies near, all behind: the decision for Routine_1, then its move. */
void Sherry_Move_type07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type07[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 8, several enemies, none near, all behind the player: the decision for Routine_1, then its move. */
void Sherry_Move_type08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type08[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 9, several enemies near, ahead and behind: the decision for Routine_1, then its move. */
void Sherry_Move_type09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type09[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Situation 10, several enemies, none near, ahead of the player and behind: the decision for Routine_1, then its
   move. */
void Sherry_Move_type0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Sherry_mv_br_type0a[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == 0) {
        Sherry_mv00(pEm, Kan, Seq);
    } else {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* sherry think idle: her condition by her health, then the next move by how far the point she follows is. Over 8000
   away she stays put (SPL_MOVE_LEFT_BEHIND). */
void Sherry_mv00_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];
    u32 Flg = Goto00_ck(pEm, pEm->Free.spl.Dest_x, pEm->Free.spl.Dest_z, 0x400);
    s32 hp;

    if (pEm->Routine_2 == 0) {
        pEm->D_life_u = 0;
        hp = (pEm->Life << 12) / pEm->Max_life;
        if (G.partner_flags & PARTNER_POISONED) {
            pEm->D_life_u = 1;
        }
        if (hp < 2000) {
            pEm->D_life_u = 1;
        }
        if (hp < 800) {
            pEm->D_life_u = 2;
        }
    }
    if (pEm->Free.spl.Move_flg & SPL_MOVE_LEFT_BEHIND) {
        if (pTa != NULL && L < 6000) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
        }
        if (pEm->Free.spl.Dest_ll < 3000) {
            if (pEm->Routine_2 == 5) {
                pEm->Routine_2 = 6;
            }
            if (pEm->Routine_2 == 1) {
                pEm->Routine_2 = 0;
                pEm->Free.spl.Move_flg &= ~SPL_MOVE_LEFT_BEHIND;
            }
        }
        return;
    }
    if (pEm->Free.spl.Dest_ll < 8000) {
        if (pEm->Free.spl.Dest_ll > 1500) {
            *(s32 *)&pEm->Routine_0 = !Flg ? 0x1010000 : 0x10C0000;
            return;
        }
        /* sic: never reached, over 1500 has returned already, so the run is never chosen here */
        if (pEm->Free.spl.Dest_ll > 2000) {
            *(s32 *)&pEm->Routine_0 = !Flg ? 0x1020000 : 0x10D0000;
            return;
        }
    } else {
        pEm->Free.spl.Move_flg |= SPL_MOVE_LEFT_BEHIND;
        pEm->Timer0 = 0;
        pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
    }
    if (pEm->Free.spl.Dest_ll < 200 && pEm->Routine_2 < 2) {
        *(s32 *)&pEm->Routine_0 = 0x1000200;
    }
    if (pEm->Free.spl.Dest_ll > 400 && pEm->Routine_2 >= 2) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    }
}

/* Stands: the idle animation for its condition, or from step 2 on, at the point it follows, animations 9 and 10, or
   11 and 12, by the side the player is on. With SPL_MOVE_LEFT_BEHIND it stays behind in animation 6, except in water
   over 500 deep, and plays it backward to go on. */
void Sherry_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u16 Pl_taiki_mot[3] = { 2, 5, 8 };
    s16 dir;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (Pl_taiki_mot[pEm->D_life_u] << 24) + 0x700;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        if (pEm->Free.spl.Move_flg & SPL_MOVE_LEFT_BEHIND) {
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 4;
            pEm->Spd.w = 0;
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
            if ((s16)pEm->Water != 0 && (s16)pEm->Water < pEm->Ground - 500) {
                pEm->anim.w = (Pl_taiki_mot[pEm->D_life_u] << 24) + 0x700;
                pEm->Routine_2 = 1;
            }
            break;
        }
        /* fallthrough */
    case 1:
        Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        dir = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 1);
        pEm->anim.w = 0x09000700;
        if (dir < 0) {
            pEm->anim.w = 0x0B000700;
        }
        pEm->Routine_2 = 3;
        pEm->Timer3 = 0;
        /* fallthrough */
    case 3:
        if (Joint_move(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr, 0x200) != 0 && pEm->Timer3 == 0) {
            pEm->Timer3 = 1;
            pEm->anim.b[0]++;
        }
        break;
    case 4:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 5:
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        if (pEm->Free.spl.Dest_ll > 6000) {
            pEm->Neck_flg = (pEm->Neck_flg & ~(NECK_AHEAD_Y | NECK_AHEAD_Z)) | (NECK_AHEAD_Y | NECK_AHEAD_Z);
        }
        pEm->anim.w = 0x06000700;
        break;
    case 6:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD);
        break;
    case 7:
        pEm->Routine_2 = 0;
        pEm->Free.spl.Move_flg &= ~SPL_MOVE_LEFT_BEHIND;
        break;
    }
}

/* Decides while walking: after 60 frames against a wall turns aside, running. Left behind (SPL_MOVE_LEFT_BEHIND) it
   only keeps away from the nearest enemy, until the point it follows is within 4000. Else stays behind over 8000 from
   it, runs over 2000, routine 0xB within 150, 3 to give way. */
void Sherry_mv01_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if ((pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)
        && ++pEm->Free.spl.Sake_timer >= 0x3D) {
        pEm->Free.spl.Move_flg |= SPL_MOVE_AVOID_WALL;
        pEm->Free.spl.Sake_dir = pEm->Cdir.y + 0x880 - (((Rnd() >> (Rnd() & 3)) & 1) << 8);
        pEm->Free.spl.Sake_timer = 0xF;
        if (pTa != NULL && L < 3000) {
            pEm->Free.spl.Sake_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTa->M.t.x, pTa->M.t.z);
            pEm->Free.spl.Sake_timer = 0x1E;
        }
        *(s32 *)&pEm->Routine_0 = 0x01020000;
        return;
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)) {
        pEm->Free.spl.Sake_timer = 0;
    }
    if (pEm->Free.spl.Move_flg & SPL_MOVE_LEFT_BEHIND) {
        if (pTa != NULL) {
            if (L < 5000) {
                *(s32 *)&pEm->Routine_0 = 0x01020000;
                return;
            }
            if (L > 7000) {
                *(s32 *)&pEm->Routine_0 = 0x01000000;
                return;
            }
            Goto00(pEm, pTa->M.t.x, pTa->M.t.z, -0x28);
        }
        if (pEm->Free.spl.Dest_ll < 4000) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_LEFT_BEHIND;
        }
    } else {
        if (pEm->Free.spl.Dest_ll > 8000) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Free.spl.Move_flg |= SPL_MOVE_LEFT_BEHIND;
            pEm->Timer0 = 0;
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
            return;
        }
        if (pEm->Free.spl.Dest_ll < 150) {
            *(s32 *)&pEm->Routine_0 = 0x010B0000;
            return;
        }
        if (pEm->Free.spl.Dest_ll > 2000) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
            return;
        }
        if (pEm->Free.spl.Dest_ll < 2000 && G.Player.Routine_1 == 2
            && !Cdir_ck2(pEm, (ENEMY_WORK *)&G.Player)) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
            return;
        }
        if (pTa != NULL && L < 1500
            && Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 0x4B0) == 0 && !(pEm->Sca_info.w & SCA_HIT_WALL)) {
            Goto00(pEm, pTa->M.t.x, pTa->M.t.z, -0x28);
        } else {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x28);
        }
        Oma_Spl_updown_ck(pEm);
    }
}

/* Decides while running: turns aside from a wall. Left behind (SPL_MOVE_LEFT_BEHIND) it keeps away from the nearest
   enemy, until the point it follows is within 3000. Else stays behind over 8000 from the point, walks within 1000 of
   it, or goes on toward it, round an enemy ahead. */
void Sherry_mv02_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if ((pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)
        && ++pEm->Free.spl.Sake_timer >= 0x3D) {
        pEm->Free.spl.Move_flg |= SPL_MOVE_AVOID_WALL;
        pEm->Free.spl.Sake_dir = pEm->Cdir.y + 0x880 - (((Rnd() >> (Rnd() & 3)) & 1) << 8);
        pEm->Free.spl.Sake_timer = 0xF;
        if (pTa != NULL && L < 3000) {
            pEm->Free.spl.Sake_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTa->M.t.x, pTa->M.t.z);
            pEm->Free.spl.Sake_timer = 0x1E;
        }
        *(s32 *)&pEm->Routine_0 = 0x01020000;
        return;
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL) && !(pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL)) {
        pEm->Free.spl.Sake_timer = 0;
    }
    if ((pEm->Free.spl.Move_flg & SPL_MOVE_AVOID_WALL) && pEm->Free.spl.Sake_timer != 0) {
        Goto01(pEm, pEm->Free.spl.Sake_dir, 0x50);
        if (--pEm->Free.spl.Sake_timer == 0) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
        }
    } else if (pEm->Free.spl.Move_flg & SPL_MOVE_LEFT_BEHIND) {
        if (pTa != NULL) {
            if (L > 7000) {
                *(s32 *)&pEm->Routine_0 = 0x01000000;
                return;
            }
            Goto00(pEm, pTa->M.t.x, pTa->M.t.z, -0x38);
        }
        if (pEm->Free.spl.Dest_ll < 3000) {
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_LEFT_BEHIND;
        }
    } else {
        if (pEm->Free.spl.Dest_ll > 8000) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Free.spl.Move_flg |= SPL_MOVE_LEFT_BEHIND;
            pEm->Timer0 = 0;
            pEm->Free.spl.Move_flg &= ~SPL_MOVE_AVOID_WALL;
            return;
        }
        if (pEm->Free.spl.Dest_ll < 1000) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            return;
        }
        if (pTa != NULL && L < 2000
            && Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 0x400) == 0 && !(pEm->Sca_info.w & SCA_HIT_WALL)) {
            Goto00(pEm, pTa->M.t.x, pTa->M.t.z, -0x48);
        } else {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x48);
        }
        Oma_Spl_updown_ck(pEm);
    }
}

void Sherry_mv06_br(ENEMY_WORK *pEm) {
}

/* Routine 6: animation 6 on the spot and back in reverse, then routine 0. */
void Sherry_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 1;
            pEm->Spd.w = 0;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2:
            pEm->Routine_2 = 4;
            break;
        case 4:
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 5;
        case 5:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD);
            break;
        case 6:
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            break;
    }
}

/* Turns to face as the player does, then stands (the same as Aida_mv0b_br). */
void Sherry_mv0b_br(ENEMY_WORK *pEm) {
    if (Goto01_ck(pEm, G.Player.Cdir.y, 0x50) == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    } else {
        Goto01(pEm, G.Player.Cdir.y, 0xA0);
    }
}

/* sherry think back off: Aida_mv0c_br with shorter distances and no test of the player's speed */
void Sherry_mv0c_br(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTa = gSplNearestEnemies[0];
    u32 L = gSplNearestDists[0];

    if (pEm->Routine_2 == 0) {
        pEm->Timer0 = 50;
    }
    if (pEm->Timer0 != 0) {
        pEm->Timer0--;
    }
    if (pEm->Free.spl.Dest_ll < 100) {
        *(s32 *)&pEm->Routine_0 = 0x10B0000;
        return;
    }
    if (pEm->Timer0 < 30 && pEm->Free.spl.Dest_ll > 1000) {
        *(s32 *)&pEm->Routine_0 = 0x10D0000;
        return;
    }
    if (pEm->Timer0 == 0) {
        *(s32 *)&pEm->Routine_0 = 0x10D0000;
    }
    if (L < 1500 && !(pEm->Sca_info.w & SCA_HIT_WALL)) {
        if (pTa != NULL) {
            /* sic: as in Aida_mv0c_br, the partner's own z */
            Goto00(pEm, pTa->M.t.x, pEm->M.t.z, 0x30);
        }
    } else {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
    }
}

/* Hurt where it stands: animation 5, safe from hits until it is over, then by itself again. */
void Spl_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x5000300;
            pEm->Routine_2 = 1;
            pEm->Spd.w = 0;
            pEm->Spd.v.z = 0;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
            Snd_se_enem(0, pEm);
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
            break;
    }
}

/* Hurt and pushed: back with animation 3 or, for an odd Routine_1, forward with 4; safe from hits until it is over,
   then by itself again. */
void Spl_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Spd.v.y = 0;
            pEm->Spd.v.z = 0;
            pEm->anim.w = (((pEm->Routine_1 & 1) + 3) << 24) + 0x300;
            pEm->Spd.v.x = (pEm->Routine_1 & 1) * 400 - 200;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
            Snd_se_enem(pEm->Routine_2 - 1, pEm);
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        case 1:
            if (pEm->anim.b[2] != 0) {
                Add_speedXZ(pEm, 0);
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
            break;
    }
}

/* Dies: animation 2 and SYS_PL_DEAD, as when the player dies, then Routine_0 7. */
void Spl_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x2000700;
            pEm->Routine_2 = 1;
            pEm->Spd.w = 0;
            pEm->Spd.v.z = 0;
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Snd_se_enem(3, pEm);
            G.System_flg |= SYS_PL_DEAD;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
    }
    if (pEm->anim.b[2] == 0) {
        Foot_set_pl(pEm, 0, 1);
    }
}

/* pTbefore_func of Ids 0x41 and 0x43, run before the parts are drawn: their matrices and the joint skin. */
void Aida_before(ENEMY_WORK *pEm) {
    Aida_Jh_move(pEm);
}

void Aida_after(ENEMY_WORK *pEm) {
}

/* Puts in pPos the nearer, for the object being updated (G.pEm), of two points ll away from the player, at dir and
   at dir2 from the way the player faces; returns the distance to it. */
u32 Spl_soba_pos_set(s16 ll, s16 dir, s16 dir2, SVECTOR *pPos) {
    MATRIX Tm;
    SVECTOR Tsv0;
    SVECTOR Tsv1;
    SVECTOR Tsv2;
    SVECTOR Tsv3;
    u32 L_max;
    u32 Tmp;
    s16 dx;
    s16 dz;

    Tsv0.z = 0;
    Tsv0.x = 0;
    Tsv0.y = G.Player.Cdir.y + dir;
    RotMatrix(&Tsv0, &Tm);
    Tsv1.x = ll;
    Tsv1.z = 0;
    Tsv1.y = 0;
    ApplyMatrixSV(&Tm, &Tsv1, &Tsv2);
    dx = G.pEm->M.t.x - (G.Player.M.t.x + Tsv2.x);
    dz = G.pEm->M.t.z - (G.Player.M.t.z + Tsv2.z);
    L_max = SquareRoot0(dx * dx + dz * dz);
    Tsv0.y = G.Player.Cdir.y + dir2;
    RotMatrix(&Tsv0, &Tm);
    ApplyMatrixSV(&Tm, &Tsv1, &Tsv3);
    dx = G.pEm->M.t.x - (G.Player.M.t.x + Tsv3.x);
    dz = G.pEm->M.t.z - (G.Player.M.t.z + Tsv3.z);
    Tmp = SquareRoot0(dx * dx + dz * dz);
    pPos->x = G.Player.M.t.x + Tsv2.x;
    pPos->z = G.Player.M.t.z + Tsv2.z;
    if (Tmp < L_max) {
        pPos->x = G.Player.M.t.x + Tsv3.x;
        pPos->z = G.Player.M.t.z + Tsv3.z;
        L_max = Tmp;
    }
    return L_max;
}

/* Finds the three nearest live objects in sight of pEm, nearest first: their distances and objects
   to gSplNearestDists and gSplNearestEnemies, and marks each with its rank and its heading. */
void Spl_enemy_ck(ENEMY_WORK *pEm) {
    Global *pG = &G;
    u32 L0max = 0x7FFFFFFF;
    u32 L1max = 0x7FFFFFFF;
    u32 L2max = 0x7FFFFFFF;
    ENEMY_WORK *pNear_em[3] = { NULL };
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pAem;
    u32 L;
    s32 x;
    s32 z;

    gSplNearestEnemies[0] = NULL;
    gSplNearestEnemies[1] = NULL;
    gSplNearestEnemies[2] = NULL;
    if (pG->Enemy_num == 0) {
        return;
    }
    ppEm = &G.pEnemy[2];
    do {
        pAem = *ppEm;
        if (!(pAem->Be_flg & EM_BE_ACTIVE) || (pAem->Type & (EM_TYPE_NO_TARGET | EM_TYPE_STOPPED))) {
            ppEm++;
            continue;
        }
        x = pAem->M.t.x - pEm->M.t.x;
        z = pAem->M.t.z - pEm->M.t.z;
        L = SquareRoot0(x * x + z * z);
        pAem->L_spl = L;
        if (Sca_ck_line(&pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, &pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t,
                        SCA_ID_STOPS_SHOTS | SCA_ID_STOPS_EFFECTS, 1) != 0) {
            ppEm++;
            continue;
        }
        if (pAem->Life >= 0) {
            if (L < L0max) {
                L2max = L1max;
                L1max = L0max;
                ppEm++;
                L0max = L;
                pNear_em[2] = pNear_em[1];
                pNear_em[1] = pNear_em[0];
                pNear_em[0] = pAem;
            } else if (L < L1max) {
                L2max = L1max;
                ppEm++;
                L1max = L;
                pNear_em[2] = pNear_em[1];
                pNear_em[1] = pAem;
            } else {
                ppEm++;
                if (L < L2max) {
                    pNear_em[2] = pAem;
                    L2max = L;
                }
            }
            continue;
        }
        ppEm++;
    } while (ppEm != pG->ppEnemy_end);
    gSplNearestDists[0] = L0max;
    gSplNearestDists[1] = L1max;
    gSplNearestDists[2] = L2max;
    gSplNearestEnemies[0] = pNear_em[0];
    gSplNearestEnemies[1] = pNear_em[1];
    gSplNearestEnemies[2] = pNear_em[2];
    if (pNear_em[0] != NULL) {
        Em_dir[0] = Direction_ck(pEm->M.t.x, pEm->M.t.z, pNear_em[0]->M.t.x, pNear_em[0]->M.t.z);
        pNear_em[0]->L_spl |= L_SPL_NEAREST;
        pNear_em[0]->Dir_spl = (Em_dir[0] + 0x800) & 0xFFF;
    }
    if (pNear_em[1] != NULL) {
        Em_dir[1] = Direction_ck(pEm->M.t.x, pEm->M.t.z, pNear_em[1]->M.t.x, pNear_em[1]->M.t.z);
        pNear_em[1]->L_spl |= L_SPL_SECOND;
        pNear_em[1]->Dir_spl = (Em_dir[1] + 0x800) & 0xFFF;
    }
    if (pNear_em[2] != NULL) {
        Em_dir[2] = Direction_ck(pEm->M.t.x, pEm->M.t.z, pNear_em[2]->M.t.x, pNear_em[2]->M.t.z);
        pNear_em[2]->L_spl |= L_SPL_THIRD;
        pNear_em[2]->Dir_spl = (Em_dir[2] + 0x800) & 0xFFF;
    }
}

/* Spl_em_pos_ck's Pos_flg: where the enemies are */
#define POS_PL_AHEAD    0x00001 /* one is ahead of the player */
#define POS_PL_BEHIND   0x00002 /* one is behind the player */
#define POS_NEAR_AHEAD  0x10000 /* one within Lim is ahead of pEm */
#define POS_NEAR_BEHIND 0x20000 /* one within Lim is behind pEm */
#define POS_NEAR_MASK   0xFFFF0000

/* The situation (0-10) the enemies found by Spl_enemy_ck put pEm in. 0: no enemy.
   Odd: some within Lim, by where they are from pEm: one ahead 1, behind 3; more ahead 5, behind 7, both 9.
   Even: none that near, by where they are from the player: one ahead 2, behind 4; more 6, 8, 10. */
s32 Spl_em_pos_ck(ENEMY_WORK *pEm, u32 Lim) {
    ENEMY_WORK *player = (ENEMY_WORK *)&G.Player;
    u32 Pos_flg = 0;
    u32 Em_num = 0;
    u32 Sem_num;
    u32 i;
    s32 j;
    ENEMY_WORK *pTa;

    for (i = 3; i != 0; i--) {
        if (gSplNearestEnemies[i - 1] != NULL) {
            Em_num++;
        }
    }
    Sem_num = 0;
    j = 0;
    i = Em_num;
    while (i--) {
        pTa = gSplNearestEnemies[j];
        if (gSplNearestDists[j] < Lim) {
            if (Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 0x400) == 0) {
                Pos_flg |= POS_NEAR_AHEAD;
            } else {
                Pos_flg |= POS_NEAR_BEHIND;
            }
            Sem_num++;
        }
        if (Goto00_ck(player, pTa->M.t.x, pTa->M.t.z, 0x400) == 0) {
            Pos_flg |= POS_PL_AHEAD;
        } else {
            Pos_flg |= POS_PL_BEHIND;
        }
        j++;
    }
    if (Em_num == 0) {
        return 0;
    }
    if (Pos_flg & POS_NEAR_MASK) {
        if (Sem_num >= 2) {
            return (Pos_flg >> 15) + 3;
        }
        return (Pos_flg >> 15) - 1;
    }
    if (Em_num >= 2) {
        return Pos_flg * 2 + 4;
    }
    return Pos_flg * 2;
}

/* The enemy of gSplNearestEnemies (it ends at NULL) that is ahead of pEm, else one that is not. The limits are
   never lowered, so the last one wins, not the nearest. */
ENEMY_WORK *Spl_em_cdir_ck(ENEMY_WORK *pEm) {
    u32 L_a = 0x7FFFFFFF;
    u32 L_b = 0x7FFFFFFF;
    ENEMY_WORK *pLm = NULL;
    ENEMY_WORK *pLm_b = NULL;
    ENEMY_WORK *pTa;
    u32 i = 0;
    s32 n;

    n = 3;
    while (n--) {
        pTa = gSplNearestEnemies[i];
        if (pTa == NULL) {
            break;
        }
        if (Goto00_ck(pEm, pTa->M.t.x, pTa->M.t.z, 0x400) == 0) {
            if (gSplNearestDists[i] < L_a) {
                pLm = pTa;
            }
        } else if (gSplNearestDists[i] < L_b) {
            pLm_b = pTa;
        }
        i++;
    }
    if (pLm != NULL) {
        return pLm;
    }
    return pLm_b;
}

/* The last of the nearest enemies that is neither pYo nor the player's target; else the player's target
   when it is one of them; else NULL. */
ENEMY_WORK *Spl_pllock_get(ENEMY_WORK *pEm, ENEMY_WORK *pYo) {
    u32 Flg = 0;
    ENEMY_WORK *pLm = NULL;
    u32 i = 0;
    s32 n;

    n = 3;
    while (n--) {
        if (gSplNearestEnemies[i] == NULL) {
            i++;
            continue;
        }
        if (G.Player.pEnemy_ptr == gSplNearestEnemies[i]) {
            i++;
            Flg = 1;
            continue;
        }
        if (pYo != gSplNearestEnemies[i]) {
            pLm = gSplNearestEnemies[i];
        }
        i++;
    }
    if (pLm != NULL) {
        return pLm;
    }
    if (Flg) {
        return G.Player.pEnemy_ptr;
    }
    return NULL;
}

/* Hurts the partner, G.pEnemy[1] (not while its Damage_cnt runs): Down_life off its Life and partner_life, and its
   damage routine started, Routine_1 by which way it faces (from 2 when Mode & 2). Mode & 1: its life
   stops at 0. Mode 0: below 0 it dies and 2 is returned. Any other Mode returns no value. */
s32 Spl_life_down(ENEMY_WORK *pEm, s32 Down_life, u32 Mode) {
    ENEMY_WORK *pSpl = G.pEnemy[1];

    if (pSpl->Damage_cnt != 0) {
        return 0;
    }
    pSpl->Life -= Down_life;
    G.partner_life -= Down_life;
    *(s32 *)&pSpl->Routine_0 = 0x2000000;
    if (Mode & 2) {
        pSpl->Routine_1 = 2;
    }
    pSpl->Routine_1 += Cdir_ck(pEm, pSpl);
    if (Mode & 1) {
        if (pSpl->Life < 0) {
            pSpl->Life = 0;
            G.partner_life = 0;
        }
        return 0;
    }
    if (Mode == 0) {
        if (pSpl->Life < 0) {
            *(s32 *)&pSpl->Routine_0 = 0x3000000;
            return 2;
        }
        return 0;
    }
}
