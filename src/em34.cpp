#include "common.h"
#include "game.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "em34.h"

static u16 Chg_t;

void Em34_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv00_br(ENEMY_WORK *pEm);
void Em34_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv01_br(ENEMY_WORK *pEm);
void Em34_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv02_br(ENEMY_WORK *pEm);
void Em34_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv03_br(ENEMY_WORK *pEm);
void Em34_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv04_br(ENEMY_WORK *pEm);
void Em34_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv05_br(ENEMY_WORK *pEm);
void Em34_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv06_br(ENEMY_WORK *pEm);
void Em34_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv07_br(ENEMY_WORK *pEm);
void Em34_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv08_br(ENEMY_WORK *pEm);
void Em34_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv09_br(ENEMY_WORK *pEm);
void Em34_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv0a_br(ENEMY_WORK *pEm);
void Em34_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv0b_br(ENEMY_WORK *pEm);
void Em34_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv0c_br(ENEMY_WORK *pEm);
void Em34_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv0d_br(ENEMY_WORK *pEm);
void Em34_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv0e_br(ENEMY_WORK *pEm);
void Em34_mv0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv0f_br(ENEMY_WORK *pEm);
void Em34_mv0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_mv10_br(ENEMY_WORK *pEm);
void Em34_mv10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Damage_33(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Damage_34(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_pldie01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em34_kuchi_mv0(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv1(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv2(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv3(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv4(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv5(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em34_kuchi_mv6(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

SVECTOR Em34_T_PL_POS = { 0, 0, 0, 0 };

s32 Em34_pl_dir = 0;

s16 Em34_hosei_pos[][2] = {
    { 0, 0 },
    { 700, 700 },
    { 700, -700 },
    { -700, 700 },
    { -700, 700 },
    { 1400, 1400 },
    { 1400, -1400 },
    { -1400, 1400 },
    { -1400, -1400 },
};

s16 Em34_mv10_pos[][2] = {
    { -18000, -11000 },
    { -18000, -14500 },
    { -18000, -18000 },
    { -18000, -21300 },
    { -9000, -11000 },
    { -9000, -14500 },
    { -9000, -18000 },
    { -9000, -21300 },
};

u8 Em34_uppos = 0;

u8 Em34_uppos_no[] = {
    0, 0, 0, 0,
};

s16 Em34_mv10_downpos[][2] = {
    { -21800, -7400 },
    { -21800, -16200 },
    { -21800, -25100 },
    { -18000, -25200 },
    { -13200, -25200 },
    { -13200, -16100 },
    { -13200, -7300 },
    { -17900, -7300 },
    { -13800, -7300 },
    { -13900, -16200 },
    { -13900, -25400 },
    { -9200, -25400 },
    { -5100, -25400 },
    { -5100, -16700 },
    { -5100, -7200 },
    { -9100, -7200 },
};

u8 Em34_pl_downpos_no = 0;

s16 Em34_back_pos_x = 0;

s16 Em34_back_pos_z = 0;

s16 Em34_sake_cnt = 0;

#include "em_life.h"

ObjMoveFunc Em34_routine_0[] = {
    Em34_Init,
    Em34_Move,
    Em34_Damage,
    Em34_Die,
    Em34_Scenario,
    NULL,
    NULL,
    Em34_Dead,
};

u8 Em34_Me3_0[] = {
    3, 0x2E, 0x36, 0x3A,
};

u8 Em34_Me4_0[] = {
    0xE, 0x1A, 0x1D, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x34, 0,
};

u8 Em34_Me3_1[] = {
    8, 0, 0x18, 0x1C, 0x21, 0x28, 0x29, 0x2A, 0x2B, 0, 0, 0,
};

u8 Em34_Me4_1[] = {
    0, 0, 0, 0,
};

u8 Em34_Me3_2[] = {
    0xC, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x39, 0xBA, 0xBD, 0xBE, 0, 0, 0,
};

u8 Em34_Me4_2[] = {
    5, 0x17, 0x18, 0x19, 0x1A, 0x44, 0, 0,
};

MEDAMA Em34_Me[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, Em34_Me3_0, Em34_Me4_0, 0x10, 7, -7, 7, -7, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, 0, 0, Em34_Me3_1, Em34_Me4_1, 5, 4, -4, 4, -4, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, 0, 0, Em34_Me3_2, Em34_Me4_2, 0xA, 7, -7, 7, -7, { 0, 0, 0 } },
};

ObjMoveFunc Em34_Move_type[] = {
    Em34_Move_type00,
    Em34_Move_type01,
};

ObjFunc Em34_mv_br_type00[] = {
    Em34_mv00_br,
    Em34_mv01_br,
    Em34_mv02_br,
    Em34_mv03_br,
    Em34_mv04_br,
    Em34_mv05_br,
    Em34_mv06_br,
    Em34_mv07_br,
    Em34_mv08_br,
    Em34_mv09_br,
    Em34_mv0a_br,
    Em34_mv0b_br,
    Em34_mv0c_br,
    Em34_mv0d_br,
    Em34_mv0e_br,
    Em34_mv0f_br,
    Em34_mv10_br,
    Em34_mv10_br,
};

ObjMoveFunc Em34_mv_type00[] = {
    Em34_mv00,
    Em34_mv01,
    Em34_mv02,
    Em34_mv03,
    Em34_mv04,
    Em34_mv05,
    Em34_mv06,
    Em34_mv07,
    Em34_mv08,
    Em34_mv09,
    Em34_mv0a,
    Em34_mv0b,
    Em34_mv0c,
    Em34_mv0d,
    Em34_mv0e,
    Em34_mv0f,
    Em34_mv10,
    Em34_mv10,
};

s8 Em34_iki[] = {
    12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96,
    97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85, 83, 80, 78,
    75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7,
    0, -6, -15, -11, -26, -30, -32, -34, -35, -35, -34, -31, -25, -20, -10, 0,
};

u8 Em34_mv02_tbl[][2] = {
    { 0x1E, 7 },
    { 0x13, 0x14 },
};

s16 Em34_mv05_dir[] = {
    3072, 0, 1024, 2048,
};

u8 Em34_Dm_cnt[] = {
    1, 3, 3, 3, 0xA, 0xF, 5, 8, 0xA, 8, 8, 3, 2, 0x14, 2, 2,
    0x14, 4, 0, 0,
};

ObjMoveFunc Em34_Damage_type[] = {
    Em34_Damage_33,
    Em34_Damage_34,
};

u32 gEm34KageColor = 0;

ObjMoveFunc Pldamage_Em34_tbl[] = {
    Em34_pldm00,
    Em34_pldm00,
};

ObjMoveFunc Pldie_Em34_tbl[] = {
    Em34_pldie00,
    Em34_pldie00,
    Em34_pldie01,
};

void (*Em34_kuchi_move_tbl[])(ENEMY_WORK *, PARTS_W *) = {
    Em34_kuchi_mv0,
    Em34_kuchi_mv1,
    Em34_kuchi_mv2,
    Em34_kuchi_mv3,
    Em34_kuchi_mv4,
    Em34_kuchi_mv5,
    Em34_kuchi_mv6,
};

s16 Em34_kuchi_mv1_tbl[3] = {
    256, -128, -128,
};

s16 Em34_kuchi_mv2_tbl[] = {
    812, 1900, 63, 900, 1500, 963, 100, 697, 1320, 1597, 32, 530,
    1435, 349, 130, 59, 456, 1912, 756, 692, 1287, 1592, 896, 1400,
    30, 478, 597, 960, 687, 1364, 974, 43,
};

s32 Em34_m03_sabun[] = {
    -128, -358, -412, -512,
};

JH_TBL Em34_jh0_tbl[] = {
    { 0x37, 0x1000 },
    { 0x33, 0x1000 },
    { 0x32, 0x1000 },
    { 0x29, 0x1000 },
    { 0x27, 0x1000 },
    { 0x26, 0x1000 },
    { 0x19, 0x1000 },
    { 2, 0x1000 },
    { 1, 0x1000 },
    { 0x14, 0x1000 },
    { 0x13, 0x1000 },
    { 0x22, 0x1000 },
    { 0x23, 0x1000 },
    { 0x36, 0x1000 },
    { 0, 0x60C },
    { 0x28, 0x60C },
    { 0x31, 0x60C },
    { 0x2F, 0x60C },
    { 0x39, 0x60C },
    { 0x3B, 0x60C },
    { 0x35, 0x60C },
    { 0x24, 0x60C },
    { 0x34, 0x60C },
    { 0x30, 0x200 },
    { 0x3C, 0x200 },
    { 0x38, 0x200 },
    { 0x1E, 0x200 },
    { 0x1F, 0x200 },
    { 0xE, 0x200 },
    { 0xF, 0x200 },
    { 0x21, 0x200 },
    { 0x20, 0x200 },
    { 0x25, 0x200 },
    { 3, 0 },
    { 4, 0 },
    { 5, 0 },
    { 6, 0 },
    { 7, 0 },
    { 8, 0 },
    { 9, 0 },
    { 0xA, 0 },
    { 0xB, 0 },
    { 0xC, 0 },
    { 0xD, 0 },
    { 0x10, 0 },
    { 0x11, 0 },
    { 0x12, 0 },
    { 0x15, 0 },
    { 0x16, 0 },
    { 0x17, 0 },
    { 0x18, 0 },
    { 0x1A, 0 },
    { 0x1B, 0 },
    { 0x1C, 0 },
    { 0x1D, 0 },
    { 0x2A, 0 },
    { 0x2B, 0 },
    { 0x2C, 0 },
    { 0x2D, 0 },
    { 0x2E, 0 },
    { 0x3A, 0 },
};

JH_HEAD Em34_jh0_head[] = {
    { 0xA, 0x1A, 0x3D, NULL, NULL, NULL, NULL, { 1160, 127, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
     Em34_jh0_tbl },
};

/* The object's main routine: the timers, the step, the parts and the collisions. */
void Em134(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    ENEMY_WORK **ppEm;
    PARTS_W *pP_ptr;

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if ((u8) Guide_check(pEm->M.t.x, pEm->M.t.z) == 0xFF) {
        pEm->Dest_x = G.Player.M.t.x;
        pEm->Dest_z = G.Player.M.t.z;
    }
    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    if (pEm->Free.em34.Etc_flg & EM34_ETC_DM_DECAY) {
        if (--pEm->Free.em34.Dm_timer0 == 0xFF) {
            if (pEm->Free.em34.Dm_cnt != 0) {
                pEm->Free.em34.Dm_cnt--;
            }
            pEm->Free.em34.Dm_timer0 = 15;
            if (pEm->Free.em34.Dm_cnt == 0) {
                pEm->Free.em34.Etc_flg &= ~EM34_ETC_DM_DECAY;
            }
        }
    }
    if (pEm->Free.em34.At_timer != 0) {
        pEm->Free.em34.At_timer--;
    }
    if (pEm->Free.em34.J_timer0 != 0) {
        pEm->Free.em34.J_timer0--;
    }
    if (pEm->Free.em34.J_timer1 != 0) {
        pEm->Free.em34.J_timer1--;
    }
    if (pEm->Free.em34.seize_wait != 0) {
        pEm->Free.em34.seize_wait--;
    }
    if (pEm->Type & EM34_TYPE_SHAPE_2) {
        KAGE_WORK *pK9 = pEm->pKage_work;

        pK9->Half_x = pEm->M.t.y * 23 / 100 + 0x8FC;
        pK9->Half_z = pEm->M.t.y * 13 / 100 + 0x514;
    }
    Em34_pos_set(pEm);
    Em34_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Em34_mgdm(pEm);
    Em34_kuchi_move(pEm, &pEm->pSin_parts_ptr[10]);
    Em34_kubi(pEm);
    if (!(pEm->anim.b[1] & 0x1F) && !(pEm->Free.em34.Etc_flg & EM34_ETC_NO_RANDOM_LOOK)) {
        Em34_core_set_dest(0, 7 - Rnd() % 14, 7 - Rnd() % 14);
        Em34_core_set_dest(1, 4 - (Rnd() & 7), 4 - (Rnd() & 7));
        Em34_core_set_dest(2, 7 - Rnd() % 14, 7 - Rnd() % 14);
    }
    Em34_core_me_mv(pEm, 0);
    Em34_core_me_mv(pEm, 1);
    Em34_core_me_mv(pEm, 2);
    Em_seq_sound(pEm);
    Oba_set_ofs(pEm, &pEm->M.t);
    pP_ptr = &pEm->pSin_parts_ptr[26];
    pEm->Atd[1].X = pP_ptr->Workm.t.x;
    pEm->Atd[1].Z = pP_ptr->Workm.t.z;
    pEm->At_em_no = 0xFF;
    ppEm = G.pEnemy;
    Oba_ck_hit(*ppEm, pEm);
    if (pEm->Free.em34.Etc_flg & EM34_ETC_MORE_WALLS) {
        Sca_ck_em(pEm, SCA_ID_CRAWLABLE | SCA_ID_STOPS_ENEMIES);
    } else {
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
    pEm->Free.em34.Etc_flg &= ~EM34_ETC_MORE_WALLS;
    if (!(pEm->Free.em34.Etc_flg & EM34_ETC_BOX_NO_GROW) && pEm->Atd[0].At_w < 1400) {
        pEm->Atd[0].At_w += 10;
        pEm->Atd[0].At_d += 10;
        pEm->Atd[0].W += 10;
        pEm->Atd[0].D += 10;
    }
    pEm->Be_flg &= ~EM_BE_NO_SHADOW;
    if (pEm->Ground != 0) {
        pEm->Be_flg |= EM_BE_NO_SHADOW;
    }
}

/* Drawn after the parts (pTafter_func): with EM34_TYPE_SHAPE_2, the skin over the head's joint. */
void Em34_after(ENEMY_WORK *pEm) {
    if (pEm->Type & EM34_TYPE_SHAPE_2) {
        Em34_Jh_move(pEm);
    }
}

s32 Em34_Jh_init(ENEMY_WORK *pEm, u32 Mem_top);

/* The object's setup: health (900 in an easy game, SYS_EASY), its fields, the three Em34_Me
   entries, its pPldamage_Em/pPldie_Em routines. */
void Em34_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    PARTS_W *pP_ptr;
    u32 i;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Life = 1000;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = 900;
    }
    pEm->D_life_d = pEm->D_life_c = pEm->D_life_u = -0x7E;
    pEm->Neck_no = 26;
    pEm->Neck_flg = 0;
    pP_ptr = &pEm->pSin_parts_ptr[26];
    pP_ptr->Free.neck.Add_dir_y = 16;
    pP_ptr->Free.neck.Add_dir_z = 32;
    pP_ptr->Free.neck.L_rot_y = 228;
    pP_ptr->Free.neck.L_rot_z = 212;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pEm->nOba = 2;
    pEm->Atd[0].Ofs_x = 400;
    pEm->Free.em34.Dm_timer0 = 0;
    pEm->Free.em34.Dm_cnt = 0;
    pEm->Free.em34.At_timer = 0;
    pEm->Free.em34.Etc_flg = 0;
    pEm->Free.em34.Kuchi_r0 = 0;
    pEm->Free.em34.Kuchi_r1 = 0;
    pEm->Free.em34.Kubi_dir_z = 0;
    pEm->Free.em34.Tj_r = 0;
    pEm->Free.em34.Iki = 0;
    pEm->Free.em34.J_timer0 = 0;
    pEm->Free.em34.J_timer1 = 0;
    pEm->Free.em34.Etc_timer = 0;
    pEm->Free.em34.Cu_cnt = 0;
    pEm->Free.em34.Kin_cnt = 0;
    pEm->Free.em34.seize_wait = 0;
    pEm->Atd[0].Ofs_y = -2000;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 1100;
    pEm->Atd[0].At_h = 2000;
    pEm->Atd[0].At_d = 1100;
    pEm->Atd[0].W = 1100;
    pEm->Atd[0].D = 1100;
    pEm->Atd[1].Ofs_x = 0;
    pEm->Atd[1].Ofs_y = -2000;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 1000;
    pEm->Atd[1].At_h = 2000;
    pEm->Atd[1].At_d = 1000;
    pEm->Atd[1].W = 1000;
    pEm->Atd[1].D = 1000;
    Em34_Me[0].Tate = 0;
    Em34_Me[0].Yoko = 0;
    Em34_Me[0].Tate_d = 0;
    Em34_Me[0].Yoko_d = 0;
    Em34_Me[0].Tate_mv = 0;
    Em34_Me[0].Yoko_mv = 0;
    Em34_Me[0].Tate_a = 0;
    Em34_Me[0].Yoko_a = 0;
    Em34_Me[1].Tate = 0;
    Em34_Me[1].Yoko = 0;
    Em34_Me[1].Tate_d = 0;
    Em34_Me[1].Yoko_d = 0;
    Em34_Me[1].Tate_mv = 0;
    Em34_Me[1].Yoko_mv = 0;
    Em34_Me[1].Tate_a = 0;
    Em34_Me[1].Yoko_a = 0;
    Em34_Me[2].Tate = 0;
    Em34_Me[2].Yoko = 0;
    Em34_Me[2].Tate_d = 0;
    Em34_Me[2].Yoko_d = 0;
    Em34_Me[2].Tate_mv = 0;
    Em34_Me[2].Yoko_mv = 0;
    Em34_Me[2].Tate_a = 0;
    Em34_Me[2].Yoko_a = 0;
    pEm->Eff_at_r = 800;
    pEm->anim.w = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_ALL;
    Joint_move(pEm, Kan, Seq, 0x100);
    Kage_work_set(&pEm->pKage_work, 0, 0x070805DC, 0, &pEm->pSin_parts_ptr[0].Workm.t);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em234;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em234;
    pEm->Be_flg = (pEm->Be_flg | EM_BE_NOT_PUSHED) & ~EM_BE_SE_SECOND_HALF;
    G.pFree_work = Em34_Jh_init(pEm, G.pFree_work);
    pEm->pTafter_func = Em34_after;
    G.Player.pEnemy_ptr = pEm;
    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pP_ptr = pEm->pSin_parts_ptr;
    i = 27;
    do {
        pP_ptr->pSa_dat_head[3].weight = 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr++;
    } while (--i != 0);
    Sa_parts_offset_allmv(pEm, pEm->pSin_parts_ptr);
    pEm->Routine_1 = 1;
    pEm->pSin_parts_ptr[26].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
    pEm->Type = 0;
    pP_ptr = &pEm->pSin_parts_ptr[10];
    pP_ptr->pSa_dat_head[4].weight = 0;
    pP_ptr->pSa_dat_head[5].weight = 0;
    Chg_t = 100;
    pP_ptr->pSa_dat_head[6].weight = 0;
    pP_ptr->pSa_dat_head[7].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pEm->Routine_1 = 13;
    pEm->Free.em34.Etc_flg |= EM34_ETC_BOX_NO_GROW;
    pEnemy_damage_tbl[pEm->Id - 0x10] = Em34_damage_tbl0;
    pEm->pKage_work->Be_flg = 0;
    pEm->Type |= EM_TYPE_NO_TARGET;
}

void Em34_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em34_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
    if ((pEm->Free.em34.Etc_flg & (EM34_ETC_IN_AIR | EM34_ETC_DIE_ON_LANDING)) == EM34_ETC_DIE_ON_LANDING) {
        *(s32 *)&pEm->Routine_0 = 0x3000000;
    }
}

void Em34_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em34_mv_br_type00[pEm->Routine_1](pEm);
    Em34_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

void Em34_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em34_mv_br_type00[pEm->Routine_1](pEm);
    Em34_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Decides nothing: makes two checks of the direction to the player and throws both answers away. */
void Em34_mv00_br(ENEMY_WORK *pEm) {
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x320);
}

/* The change to the second shape (EM34_TYPE_SHAPE_2), with Life back at 700 (500 on easy): it trembles and bleeds,
   every part loses its old shape, and it chases (3) once EM34_SCE_FIGHT is set in Sce_free0. */
void Em34_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0; // never used
    PARTS_W *pP_ptr;
    KAGE_WORK *pK9;
    s32 jitter;
    u32 i;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x0B000F00;
            pEm->Routine_2 = 1;
            pEm->Life = 700;
            pEm->Neck_flg |= NECK_AHEAD_Y;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            if (G.System_flg & SYS_EASY) {
                pEm->Life = 500;
            }
            pEm->Sce_free0 |= EM34_SCE_CHANGE;
            break;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            pEm->Timer0 = 150;
            pEm->Routine_2 = 3;
            pEm->Timer1 = 0x1000;
        case 3:
            pP_ptr = &pEm->pSin_parts_ptr[10];
            pP_ptr->pSa_dat_head[3].weight = pEm->Timer1 + Em34_iki[pEm->Free.em34.Iki] * 3;
            if (pEm->Timer0 < 80) {
                pP_ptr->pSa_dat_head[3].weight += (Rnd() & 0x3F) * (1 - (pEm->Timer0 & 1) * 2);
                if (!(pEm->Timer0 & 1)) {
                    pP_ptr = &pEm->pSin_parts_ptr[11];
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x830), Rnd() * 16, &pP_ptr->Workm, NULL);
                    pP_ptr = &pEm->pSin_parts_ptr[15];
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x830), Rnd() * 16, &pP_ptr->Workm, NULL);
                }
            }
            if (pEm->Timer0 < 30) {
                if (!(pEm->Timer0 & 1)) {
                    pP_ptr = &pEm->pSin_parts_ptr[11];
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1000), Rnd() * 16, &pP_ptr->Workm, NULL);
                    pP_ptr = &pEm->pSin_parts_ptr[15];
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1000), Rnd() * 16, &pP_ptr->Workm, NULL);
                }
            }
            if (pEm->Timer0 < 30) {
                    pP_ptr->pSa_dat_head[3].weight += (Rnd() & 0x3F) * (1 - (pEm->Timer0 & 1) * 2);
                    pP_ptr = &pEm->pSin_parts_ptr[26];
                    pEm->Free.em34.Iki = (pEm->Free.em34.Iki + 1) & 63;
                    pP_ptr->pSa_dat_head[3].weight = pEm->Timer1 + Em34_iki[pEm->Free.em34.Iki] * 3;
                    Sa_parts_allmv(pEm, pP_ptr);
                    pEm->Timer1 -= 0x30;
            }
            if (pEm->Timer0-- == 0) {
                pEm->Routine_2 = 4;
            }
            pEm->Free.em34.Iki = (pEm->Free.em34.Iki + 1) & 63;
            Sa_parts_allmv(pEm, &pEm->pSin_parts_ptr[10]);
            break;
        case 4:
            pEm->anim.w = 0x0C000F00;
            pEm->Routine_2 = 5;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
            pEm->Atd[1].Ofs_y = -1500;
            pEm->Atd[1].At_h = 1500;
            pEm->Timer1 = 0;
        case 5:
            pK9 = pEm->pKage_work;
            if ((pK9->Half_x += 100) > 0x8FC) {
                pK9->Half_x = 0x8FC;
            }
            if ((pK9->Half_z -= 10) < 0x514) {
                pK9->Half_z = 0x514;
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            pP_ptr = pEm->pSin_parts_ptr;
            for (i = 0; i < 27; i++) {
                if (i == 10 || i == 26) {
                    pP_ptr++;
                    continue;
                }
                pP_ptr->pSa_dat_head[3].weight -= 0x40;
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr++;
            }
            if (pEm->anim.b[1] != 0 && !(pEm->Type & EM34_TYPE_SHAPE_2)) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                pP_ptr->pSa_dat_head[3].weight -= pEm->Timer1;
                pP_ptr->pSa_dat_head[3].weight += Rnd() * (1 - (pEm->Timer0 & 1) * 2);
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                    pEm->Free.em34.Kuchi_r0 = 4;
                    pEm->Free.em34.Kuchi_r1 = 0;
                    pEm->Type |= EM34_TYPE_SHAPE_2;
                }
                pP_ptr = &pEm->pSin_parts_ptr[26];
                pP_ptr->pSa_dat_head[3].weight -= pEm->Timer1;
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
            }
            pP_ptr = &pEm->pSin_parts_ptr[10];
            pEm->Timer1 += 2;
            jitter = (Rnd() & 0x3F) * (1 - (pEm->Timer0 & 1) * 2);
            pP_ptr->pSa_dat_head[3].weight += jitter;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[26];
            pP_ptr->pSa_dat_head[3].weight += jitter;
            Sa_parts_allmv(pEm, pP_ptr);
            pEm->Timer0++;
            if (pEm->anim.b[1] == 120) {
                pEm->Free.em34.Kuchi_r0 = 3;
                pEm->Free.em34.Kuchi_r1 = 0;
            }
            if (pEm->anim.b[1] == 140) {
                pEm->Free.em34.Kuchi_r0 = 4;
                pEm->Free.em34.Kuchi_r1 = 0;
                pEm->Be_flg |= EM_BE_SE_SECOND_HALF;
            }
            if ((pEm->anim.b[1] & 1) && pEm->anim.b[1] < 45) {
                pP_ptr = &pEm->pSin_parts_ptr[11];
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1000), Rnd() * 16, &pP_ptr->Workm, NULL);
                pP_ptr = &pEm->pSin_parts_ptr[15];
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0xC18), Rnd() * 16, &pP_ptr->Workm, NULL);
                pP_ptr = &pEm->pSin_parts_ptr[16];
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1000), Rnd() * 16, &pP_ptr->Workm, NULL);
            }
            break;
        case 6:
            pEm->anim.w = 0x0A000700;
            pEm->Routine_2 = 7;
            pEm->Type = EM34_TYPE_SHAPE_2;
            pEnemy_damage_tbl[pEm->Id - 0x10] = Em34_damage_tbl1;
            pEm->Be_flg &= ~EM_BE_HITTABLE_HIGH;
            pEm->pSin_parts_ptr[26].pSa_dat_head[3].weight = 0;
            pEm->pSin_parts_ptr[10].pSa_dat_head[3].weight = 0;
        case 7:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 8;
                pEm->Sce_free0 |= EM34_SCE_CHANGED;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 8:
            pEm->anim.w = 0x05000F00;
            pEm->Routine_2 = 9;
            pEm->Timer0 = 0;
            pEm->Timer2 = (Rnd() & 0xF) + 1;
            Em34_sake_cnt = 0;
            Snd_se_enem(0, pEm);
        case 9:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                Snd_se_enem(11, pEm);
            }
            if (pEm->Sce_free0 & EM34_SCE_FIGHT) {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
                pEm->Free.em34.Kuchi_r0 = 5;
                pEm->Free.em34.At_timer = 90;
                pEm->Free.em34.seize_wait = 90;
                pEm->Free.em34.Kuchi_r1 = 0;
                pEm->Free.em34.J_timer0 = 0;
                pEm->Spd.v.x = 0;
                pEm->Spd.v.y = 0;
                pEm->Spd.v.z = 0;
                pEm->Neck_flg &= ~NECK_AHEAD_Y;
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Free.em34.Etc_flg &= ~EM34_ETC_BOX_NO_GROW;
                pEm->Atd[0].At_w -= 50;
                pEm->Atd[0].At_d -= 50;
                pEm->Atd[0].W -= 50;
                pEm->Atd[0].D -= 50;
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Before Em34_mv01: swings (2) at a player ahead within 4000 when At_timer is out, steps back (8) from one within
   2000. Under 700 Life it changes shape (0) instead. */
void Em34_mv01_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;
    s16 Dir1;
    s16 Dir2;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200);
    Dir2 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    if (Dir1 == 0 && LL < 4000 && pEm->Free.em34.At_timer == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
    }
    if (Dir2 == 0 && LL < 2000) {
        *(s32 *)&pEm->Routine_0 = 0x1080000;
    }
    if (pEm->Life < 700) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
    }
}

/* Walks to Dest_x, Dest_z. After 90 frames against a wall it turns away from that wall's middle for 8 frames. */
void Em34_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02001F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        Em34_sake_cnt = 0;
        Snd_se_enem(0, pEm);
        /* fallthrough */
    case 1:
        if (Em34_sake_cnt != 0) {
            Em34_sake_cnt--;
            Goto00(pEm, Em34_back_pos_x, Em34_back_pos_z, -0x10);
        } else {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338) != 0) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            }
        }
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Spd.uh[0] += 10;
        if (pEm->Sca_info.w & SCA_HIT_WALL) {
            if (++pEm->Timer0 > 90) {
                Vec3i Tv;

                Tv.x = pEm->Atd[0].X;
                Tv.y = pEm->Atd[0].Y;
                Tv.z = pEm->Atd[0].Z;
                Sca_ck_hit(&Tv, 0x6A4, 1, SCA_ID_NO_PUSH | SCA_ID_STOPS_ENEMIES);
                if (G.pSca_hit_data[0] != NULL) {
                    Em34_sake_cnt = 8;
                    Em34_back_pos_x = G.pSca_hit_data[0]->X + (G.pSca_hit_data[0]->W >> 1);
                    Em34_back_pos_z = G.pSca_hit_data[0]->Z + (G.pSca_hit_data[0]->D >> 1);
                }
            }
        } else {
            pEm->Timer0 = 0;
        }
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        break;
    }
}

void Em34_mv02_br(ENEMY_WORK *pEm) {

}

/* Move: swipe with one hand, and once more with the other when the player is still ahead within 4000. A hit takes
   15. */
void Em34_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Ck;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Timer2 = (Rnd() >> (Rnd() & 7)) & 1;
            if (pEm->L_pl < 2500) {
                pEm->Timer2 = 1;
            }
            pEm->Timer3 = 0;
            pEm->Routine_2 = 1;
            pEm->anim.w = ((pEm->Timer2 + 3) << 24) + 0xF00;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            pEm->Timer1 = 0;
            pEm->Timer0 = 0;
            pEm->Free.em34.J_timer0 = 0;
            pEm->Free.em34.Etc_flg &= ~EM34_ETC_HIT_PLAYER;
            Snd_se_enem(0, pEm);
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                if ((pEm->Free.em34.Etc_flg & EM34_ETC_HIT_PLAYER) || G.Player.Life < 0) {
                    pEm->Routine_2 = 2;
                    break;
                }
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em34.At_timer = 10;
            }
            if (pEm->Timer1 == 0 && pEm->L_pl < 4000
                && Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200) == 0
                && pEm->anim.b[1] == Em34_mv02_tbl[pEm->Timer2][0] && G.Player.Life >= 0) {
                pEm->Timer1 = 1;
                pEm->Timer2 = ~pEm->Timer2 & 1;
                pEm->anim.w = ((pEm->Timer2 + 3) << 24) + (Em34_mv02_tbl[pEm->Timer2 ^ 1][1] << 16) + 0xF00;
                Spd_get(pEm, Kan, Seq, 0);
                Spd_get(pEm, Kan, Seq, 0);
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
                if (G.Player.Life >= 0) {
                    G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
                }
            }
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);
                Sv0.x = 0;
                Sv0.y = 0;
                Sv0.z = 0;
                Sv1.x = 0;
                Sv1.y = 600;
                Sv1.z = 0;
                if (pEm->Timer2 == 0) {
                    Em34_hand_right(pEm, &M);
                } else {
                    Em34_hand_left(pEm, &M);
                }
                if ((L_pos_ckXZM(&M, &G.Player.M.t, 1700, &Sv0) != 0
                     || L_pos_ckXZM(&M, &G.Player.M.t, 1500, &Sv1) != 0)
                    && G.Player.Damage_cnt == 0) {
                    Ck = ((G.Player.Cdir.y
                           - (s16) (Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z) - 0x400)
                           + 0x400) & 0xFFF) < 0x800;
                    if (pEm->Timer2 != 0) {
                        Ck ^= 1;
                    }
                    if (Pl_life_down(15, 0) != PL_LIFE_DEAD) {
                        *(s32 *)&G.Player.Routine_0 = ((Ck | 2) << 16) + 0x02000000;
                    } else {
                        *(s32 *)&G.Player.Routine_0 = (pEm->Timer2 << 16) + 0x06000000;
                        pEm->Damage_cnt |= DAMAGE_NO_HIT;
                        G.System_flg |= SYS_CRITICAL_DEATH;
                    }
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Timer3 = 6;
                    pEm->Timer0 = pEm->Timer2;
                    Snd_se_enem(3, pEm);
                    Em34_Tume_color(pEm, pEm->Timer2);
                    pEm->Free.em34.Etc_flg |= EM34_ETC_HIT_PLAYER;
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(8, 250, 4);
                }
                Sv0.x = 0;
                Sv0.y = -500;
                Sv0.z = 0;
                ApplyMatrixSV(&M, &Sv0, &Sv0);
                M.t.x += Sv0.x;
                M.t.y += Sv0.y;
                M.t.z += Sv0.z;
                Sca_get_ground(&M.t, 600, SCA_ID_STOPS_PLAYER, 1);
                if (Ground_in_flg != 0) {
                    pP_ptr = &pEm->pSin_parts_ptr[19 - pEm->Timer2 * 5];
                    Sv0.x = 0;
                    Sv0.y = -500;
                    Sv0.z = 0;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.x -= (Rnd() & 0x7F) - 0x40;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.y -= Rnd() - 0x80;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.z -= (Rnd() & 0x7F) - 0x40;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    if (pEm->Free.em34.J_timer0 == 0) {
                        Snd_se_enem(4, pEm);
                        pEm->Free.em34.J_timer0 = 7;
                    }
                }
            }
            if (pEm->Free.em34.J_timer0 != 0) {
                pEm->Free.em34.J_timer0--;
            }
            if (pEm->Timer3 != 0) {
                pEm->Timer3--;
                if (pEm->Timer0 == 0) {
                    Em34_hand_right(pEm, &M);
                } else {
                    Em34_hand_left(pEm, &M);
                }
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0x4E8 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = &pEm->pSin_parts_ptr[19 - pEm->Timer0 * 5];
                pP_ptr->Workm = M;
                Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                pP_ptr = &G.Player.pSin_parts_ptr[0];
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = -200;
                Sv0.z = 0x100 - Rnd() * 2;
                Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
                pP_ptr = &G.Player.pSin_parts_ptr[8];
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0;
                Sv0.z = 0x100 - Rnd() * 2;
                Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
            }
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            pEm->anim.w = 0x09000F00;
            pEm->Routine_2 = 3;
        case 3:
            if (pEm->anim.b[2] != 0) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            }
            if (pEm->anim.b[1] >= 26
                && (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338) != 0
                    || pEm->L_pl > 5000)) {
                if (G.Player.Life < 0) {
                    pEm->Routine_2 = 4;
                    break;
                }
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em34.At_timer = 5;
            }
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                if (G.Player.Life < 0) {
                    pEm->Routine_2 = 4;
                    break;
                }
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em34.At_timer = 10;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 4:
            break;
    }
}

/* Picks the next step from the turns the player's position would need and the distance to it. */
void Em34_mv03_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;
    s16 Dir0;
    s16 Dir1;
    s16 Dir2;
    s16 Dir3;

    Dir0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x2C8);
    Dir2 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    Dir3 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100);
    if (!(pEm->Free.em34.Etc_flg & EM34_ETC_ON_HIGH_FLOOR)) {
        if (G.Player.Damage_cnt == 0) {
            if (Dir2 == 0 && LL < 3300 && pEm->Free.em34.At_timer == 0) {
                *(s32 *)&pEm->Routine_0 = 0x10E0000;
                if (pEm->Free.em34.Cu_cnt != 0) {
                    pEm->Free.em34.Cu_cnt--;
                }
            }
            if (pEm->Free.em34.seize_wait == 0 && Dir3 == 0 && LL < 3800 &&
                (pEm->Free.em34.Cu_cnt == 0 || G.Player.Life < 30)) {
                *(s32 *)&pEm->Routine_0 = 0x10F0000;
                pEm->Free.em34.Cu_cnt = (Rnd() & 3) + 3;
                return;
            }
        }
        if (Dir2 != 0) {
            pEm->Free.em34.Etc_timer++;
        }
        if (Em34_uppos >= 3 && Dir2 != 0 && pEm->Free.em34.J_timer0 == 0) {
            *(s32 *)&pEm->Routine_0 = 0x1100000;
            pEm->Free.em34.Jump_num = (Rnd() & 1) + 1;
        }
        if (Em34_uppos != 0 && Dir0 != 0 && pEm->Free.em34.J_timer0 < 45 &&
            pEm->Free.em34.Etc_timer > 100) {
            *(s32 *)&pEm->Routine_0 = 0x1100000;
            pEm->Free.em34.Jump_num = (Rnd() & 1) + 1;
        }
        if (Dir1 == 0 && LL > 3000 && pEm->Free.em34.J_timer0 == 0 && (pEm->Status_flg & EM_ST_SEES_PLAYER)) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            pEm->Free.em34.Up_cnt++;
            if (G.Player.Routine_1 == 5) {
                *(s32 *)&pEm->Routine_0 = 0x10C0000;
            }
        }
        if (pEm->Free.em34.Up_cnt >= 5 && Em34_uppos != 0) {
            *(s32 *)&pEm->Routine_0 = 0x1100000;
            pEm->Free.em34.Jump_num = (Rnd() & 3) + 1;
        }
        if (pEm->Free.em34.Etc_timer > 200) {
            if (!(pEm->Status_flg & EM_ST_SEES_PLAYER)) {
                *(s32 *)&pEm->Routine_0 = 0x1040000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x1050000;
            }
            if ((Rnd() & 3) && Em34_uppos != 0) {
                *(s32 *)&pEm->Routine_0 = 0x1100000;
                pEm->Free.em34.Jump_num = (Rnd() & 1) + 1;
            }
        }
        if (LL > 8000 && pEm->Free.em34.J_timer0 == 0 && !(pEm->Status_flg & EM_ST_SEES_PLAYER)) {
            *(s32 *)&pEm->Routine_0 = 0x1040000;
        }
        if (Dir2 == 0 && LL < 2500 && G.Player.Life < 0) {
            *(s32 *)&pEm->Routine_0 = 0x10A0000;
        }
    } else {
        pEm->Free.em34.Etc_timer++;
        if (Em34_uppos >= 3) {
            *(s32 *)&pEm->Routine_0 = 0x1110000;
            pEm->Free.em34.Etc_timer = 0;
            if (pEm->Free.em34.Jump_num != 0) {
                pEm->Free.em34.Jump_num--;
            }
        }
        if (pEm->Free.em34.Jump_num == 0 && Dir1 == 0) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            pEm->Free.em34.Etc_timer = 0;
            if (LL > 8000 || !(Rnd() & 3)) {
                *(s32 *)&pEm->Routine_0 = 0x10B0000;
                pEm->Free.em34.Tj_r = 5;
            }
        }
        if (pEm->Free.em34.Etc_timer > 150) {
            *(s32 *)&pEm->Routine_0 = 0x1050000;
            if (LL > 8000) {
                *(s32 *)&pEm->Routine_0 = 0x10B0000;
                pEm->Free.em34.Tj_r = 5;
            }
            if (Em34_uppos != 0) {
                *(s32 *)&pEm->Routine_0 = 0x1110000;
                pEm->Free.em34.Etc_timer = 0;
                if (pEm->Free.em34.Jump_num != 0) {
                    pEm->Free.em34.Jump_num--;
                }
            }
        }
    }
}

/* The second shape runs to Dest_x, Dest_z, turning only while it moves, faster on the high floor. A player close
   for 150 frames makes it jump back (0xB). */
void Em34_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    VECTOR Tv; // never used

    pEm->Free.em34.Etc_flg |= EM34_ETC_MORE_WALLS;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05000F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->Timer2 = (Rnd() & 0xF) + 1;
        Em34_sake_cnt = 0;
        Snd_se_enem(0, pEm);
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (pEm->Spd.v.x > 20) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 4);
        }
        if (pEm->Spd.v.x > 30) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        }
        if (pEm->Free.em34.Etc_flg & EM34_ETC_ON_HIGH_FLOOR) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
            if (pEm->Timer2 != 0) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, pEm->Timer2);
            }
        }
        if (pEm->L_pl < 3500 && !(pEm->Free.em34.Etc_flg & EM34_ETC_ON_HIGH_FLOOR)) {
            if (++pEm->Free.em34.Kin_cnt > 150 && pEm->Free.em34.Cu_cnt > 1) {
                *(s32 *)&pEm->Routine_0 = 0x010B0000;
                pEm->Free.em34.Tj_r = 4;
                pEm->Free.em34.Kin_cnt = 0;
            }
        }
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            Snd_se_enem(0xB, pEm);
        }
        Add_speedXZ(pEm, 0);
        return;
    }
}

void Em34_mv04_br(ENEMY_WORK *pEm) {

}

/* Move: charge. Runs at (Dest_x, Dest_z); above speed 200 with the player in reach it hits the player, sends
   them into a damage routine and starts Timer1 frames of effects. */
void Em34_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s8 Em34_mv04_z[8] = { 50, -50, 40, -40, 0, 0, 80, -80 };
    SVECTOR Sv0;
    Vec3i Tv;
    s16 Do_x;
    s16 Do_z;
    PARTS_W *pP_ptr;
    s16 Ck;

    pEm->Free.em34.Etc_flg |= EM34_ETC_MORE_WALLS;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x700;
            pEm->Routine_2 = 1;
            pEm->Timer2 = 0;
            pEm->Timer0 = 0;
            pEm->Timer1 = 0;
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x40);
            pEm->Timer3 = Em34_mv04_z[(Rnd() >> (Rnd() & 3)) & 7];
            pEm->Free.em34.Etc_flg &= ~EM34_ETC_HIT_PLAYER;
            Em34_sake_cnt = 0;
            if (Rnd() & 1) {
                Snd_se_enem(10, pEm);
            }
        case 1:
            if (!(pEm->Free.em34.Etc_flg & EM34_ETC_HIT_PLAYER)) {
                if (Em34_sake_cnt != 0) {
                    Em34_sake_cnt--;
                    Goto00(pEm, Em34_back_pos_x, Em34_back_pos_z, -0x20);
                } else {
                    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x40);
                }
            }
            Spd_get(pEm, Kan, Seq, 0);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x200) != 0 || (pEm->Timer2 & EM34_TIMER2_HIT)) {
                Do_x = (pEm->Spd.v.x << 4) / 3 >> 4;
                Do_z = (pEm->Spd.v.z << 4) / 3 >> 4;
                pEm->Spd.v.x -= Do_x;
                pEm->Spd.v.z -= Do_z;
            }
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x400) != 0 || (pEm->Timer2 & EM34_TIMER2_HIT)) {
                pEm->Spd.v.x -= Do_x;
                pEm->Spd.v.z -= Do_z;
            }
            if (pEm->Free.em34.Etc_flg & EM34_ETC_HIT_NOW) {
                pEm->Timer2 = -0x40;
                Snd_se_enem(11, pEm);
            }
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                pEm->Timer3 = Em34_mv04_z[(Rnd() >> (Rnd() & 3)) & 7];
                if (pEm->Timer2 & EM34_TIMER2_ENDS) {
                    if (!(pEm->Timer2 & EM34_TIMER2_COUNT_MASK)) {
                        *(s32 *)&pEm->Routine_0 = 0x1030000;
                        if (Rnd() & 1) {
                            *(s32 *)&pEm->Routine_0 = 0x10B0000;
                            pEm->Free.em34.Tj_r = 4;
                        }
                        pEm->Free.em34.J_timer0 = 90;
                        if (pEm->Timer2 & EM34_TIMER2_HIT) {
                            pEm->Free.em34.At_timer = 30;
                            if (G.Player.Life < 30) {
                                pEm->Free.em34.At_timer = 0;
                            }
                        }
                    }
                    pEm->Timer2--;
                }
            }
            pEm->Spd.v.x += 10;
            if (pEm->Sca_info.w & SCA_HIT_WALL) {
                if (++pEm->Timer0 > 90) {
                    Tv.x = pEm->Atd[0].X;
                    Tv.y = pEm->Atd[0].Y;
                    Tv.z = pEm->Atd[0].Z;
                    Sca_ck_hit(&Tv, 0x6A4, 1, SCA_ID_NO_PUSH | SCA_ID_STOPS_ENEMIES);
                    if (G.pSca_hit_data[0] != NULL) {
                        Em34_sake_cnt = 4;
                        Em34_back_pos_x = G.pSca_hit_data[0]->X + (G.pSca_hit_data[0]->W >> 1);
                        Em34_back_pos_z = G.pSca_hit_data[0]->Z + (G.pSca_hit_data[0]->D >> 1);
                    }
                }
            } else {
                pEm->Timer0 = 0;
            }
            if (pEm->Spd.v.x > 200 && !(pEm->Timer2 & EM34_TIMER2_HIT)) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 1400;
                Sv0.y = 0;
                Sv0.z = 0;
                if (L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 1500, &Sv0) != 0 &&
                    G.Player.Damage_cnt == 0) {
                    Ck = ((G.Player.Cdir.y - Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z)
                           + 0x400) & 0xFFF) < 0x800;
                    Pl_life_down(20, 1);
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Timer1 = 6;
                    pEm->Free.em34.Etc_flg |= EM34_ETC_HIT_PLAYER;
                    *(s32 *)&G.Player.Routine_0 = ((Ck | 2) << 16) + 0x2000000;
                    Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, -0x80);
                    Snd_se_enem(7, pEm);
                    rumble_add_motor0(3, 0);
                    rumble_add_motor1(15, 250, 0);
                }
            }
            if (pEm->L_pl < 4500 && !(pEm->Timer2 & EM34_TIMER2_ENDS)) {
                pEm->Timer2 = -0x7F;
            }
            Add_speedXZ(pEm, 0);
            break;
    }
    if (pEm->Timer1 != 0) {
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, -0x10);
        pEm->Timer1--;
        Sv0.x = 0x76C;
        Sv0.y = 0x100 - Rnd() * 2;
        Sv0.z = 0x100 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        Esp_call(Rnd() * 4 + 0xC18, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        Sv0.x = 0x7D0;
        Esp_call((Rnd() * 4 + 0xC18) | 0x10000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        pP_ptr = &G.Player.pSin_parts_ptr[0];
        Sv0.x = 0x100 - Rnd() * 2;
        Sv0.y = -200;
        Sv0.z = 0x100 - Rnd() * 2;
        Esp_call(Rnd() * 4 + 0xC18, 0, &pP_ptr->Workm, &Sv0);
    }
}

void Em34_mv05_br(ENEMY_WORK *pEm) {

}

/* Move: leap at the player. High up at a wall with the player not straight ahead it goes on to the wall jump
   (Em34_mv07). */
void Em34_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Vec3i Tv;
    SVECTOR Sv;
    SVECTOR Sv0;
    u32 L;
    s16 height;
    PARTS_W *pP_ptr;
    s16 Ck;

    pEm->Timer0++;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 1;
            pEm->Free.em34.Jyu = 0;
            pEm->Timer3 = 0;
            pEm->Timer2 = 0;
            pEm->Free.em34.Etc_timer = 0;
            pEm->Free.em34.Etc_flg &= ~EM34_ETC_HIT_PLAYER;
            if (Rnd() & 1) {
                pEm->Free.em34.Etc_flg |= EM34_ETC_NO_JUMP_ON_HIT;
            }
            rumble_add_motor1(8, 100, 15);
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[1] == 19) {
                pEm->Routine_2 = 2;
                L = Em34_pl_pos(pEm, &Em34_T_PL_POS, 1500, pEm->Free.em34.Etc_flg & EM34_ETC_ON_HIGH_FLOOR);
                Sv.x = L >> 4;
                if (Sv.x < 400 && (Rnd() & 1)) {
                    Sv.x = 400;
                }
                if (Sv.x > 600) {
                    Sv.x = 600;
                }
                if (((pEm->M.t.x < -20900 || pEm->M.t.x > -6200) || pEm->M.t.z >= -0x1E13
                     || pEm->M.t.z < -0x5FB4)
                    && !(Rnd() & 3)) {
                    Sv.x += 300;
                    Goto00(pEm, Em34_T_PL_POS.x, Em34_T_PL_POS.z, -0x40);
                }
                if (pEm->Free.em34.Etc_flg & EM34_ETC_ON_HIGH_FLOOR) {
                    Sv.x = L / 21;
                }
                Sv.z = 0;
                Sv.y = -900;
                Em34_dir_spd(pEm, Direction_ck(pEm->M.t.x, pEm->M.t.z, Em34_T_PL_POS.x, Em34_T_PL_POS.z), &Sv);
                pEm->Free.em34.Etc_flg |= EM34_ETC_NO_JUMP_ON_HIT | EM34_ETC_IN_AIR;
                Goto00(pEm, Em34_T_PL_POS.x, Em34_T_PL_POS.z, 0x20);
                pEm->Timer0 = 0;
                Snd_se_enem(2, pEm);
            }
            if (pEm->anim.b[1] >= 16 && pEm->M.t.y > -1500) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 1400;
                Sv0.y = 0;
                Sv0.z = 0;
                if (L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 1500, &Sv0) != 0
                    && G.Player.Damage_cnt == 0) {
                    Ck = ((G.Player.Cdir.y - Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z)
                           + 0x400) & 0xFFF) < 0x800;
                    Pl_life_down(15, 1);
                    *(s32 *)&G.Player.Routine_0 = (Ck << 16) + 0x02000000;
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Timer2 = 6;
                    Snd_se_enem(7, pEm);
                    rumble_add_motor0(10, 0);
                    rumble_add_motor1(5, 200, 4);
                }
            }
            break;
        case 2:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y -= pEm->Free.em34.Jyu - 120;
            pEm->Free.em34.Jyu += 2;
            break;
        case 3:
            pEm->anim.w = 0x0D000F00;
            pEm->Routine_2 = 4;
        case 4:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            if (pEm->Free.em34.Etc_flg & EM34_ETC_FALLING) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);
            }
            Joint_move(pEm, Kan, Seq, 0x100);
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y -= pEm->Free.em34.Jyu - 120;
            pEm->Free.em34.Jyu += 2;
            if (pEm->Spd.v.y > 0 && !(pEm->Free.em34.Etc_flg & EM34_ETC_FALLING)) {
                pEm->Free.em34.Etc_flg |= EM34_ETC_FALLING;
                pEm->anim.w = 0x0E000F00;
            }
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
            pEm->M.t.x -= pEm->Spd.v.x;
            pEm->M.t.z -= pEm->Spd.v.z;
            if (pEm->Ground < pEm->M.t.y) {
                pEm->M.t.y = pEm->Ground;
                pEm->Spd.v.y = 0;
                *(s32 *)&pEm->Routine_0 = 0x01060000;
            }
            Tv.x = pEm->Atd[0].X;
            Tv.y = pEm->Atd[0].Y;
            Tv.z = pEm->Atd[0].Z;
            Sca_ck_hit(&Tv, 0x6A4, 1 << pEm->nFloor, SCA_ID_NO_PUSH | SCA_ID_STOPS_PARTNER);
            if (G.pSca_hit_data[0] != NULL && !(pEm->Free.em34.Etc_flg & EM34_ETC_WALL_JUMPED)
                && pEm->M.t.y < -3200
                && Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x40) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
                pEm->Free.em34.Etc_flg |= EM34_ETC_WALL_JUMPED;
                pEm->Free.em34.Kabe_no = Sca_get_dir(&pEm->M.t, G.pSca_hit_data[0]);
                pEm->Free.em34.Kabe_dir = Em34_kabe_dir(pEm, pEm->Free.em34.Kabe_no & 1);
            }
            if ((pEm->Free.em34.Etc_flg & EM34_ETC_FALLING) && pEm->M.t.y > -2000) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 1000;
                Sv0.y = 0;
                Sv0.z = 0;
                if (L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 2000, &Sv0) != 0
                    && G.Player.Damage_cnt == 0) {
                    Ck = ((G.Player.Cdir.y - Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z)
                           + 0x400) & 0xFFF) < 0x800;
                    if (Pl_life_down(30, 0) != PL_LIFE_DEAD) {
                        *(s32 *)&G.Player.Routine_0 = ((Ck | 2) << 16) + 0x02000000;
                    } else {
                        *(s32 *)&G.Player.Routine_0 = 0x03000000;
                        pEm->Damage_cnt |= DAMAGE_NO_HIT;
                    }
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Timer2 = 6;
                    pEm->Free.em34.Etc_flg |= EM34_ETC_HIT_PLAYER;
                    Snd_se_enem(7, pEm);
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(13, 250, 2);
                }
            }
            height = Sca_get_ground(&Tv, 1400, SCA_ID_STOPS_ENEMIES, 0);
            if (Ground_in_flg != 0) {
                height = Ground_in_pos;
            }
            if (height == 0) {
                pEm->nFloor = 0;
            }
            if (pEm->M.t.y > -3600) {
                pEm->nFloor = 0;
            }
            break;
    }
    if (pEm->Timer2 != 0) {
        pEm->Timer2--;
        Sv0.x = 0x76C;
        Sv0.y = 0x100 - Rnd() * 2;
        Sv0.z = 0x100 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        Sv0.x = 0x7D0;
        Esp_call((Rnd() * 4) | 0x11000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        pP_ptr = &G.Player.pSin_parts_ptr[0];
        Sv0.x = 0x100 - Rnd() * 2;
        Sv0.y = -200;
        Sv0.z = 0x100 - Rnd() * 2;
        Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
    }
    pEm->M.t.x += pEm->Spd.v.x;
    pEm->M.t.z += pEm->Spd.v.z;
}

void Em34_mv06_br(ENEMY_WORK *pEm) {

}

/* Lands from a leap. On the high floor (-3600) it takes a narrower hit box. Then the chase (3), or after a hit, one
   time in four, Em34_mv0a. */
void Em34_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0xF020300;
            pEm->Routine_2 = 1;
            pEm->Free.em34.Etc_flg &= ~(EM34_ETC_NO_JUMP_ON_HIT | EM34_ETC_WALL_JUMPED | EM34_ETC_FALLING |
                EM34_ETC_ON_HIGH_FLOOR | EM34_ETC_IN_AIR);
            if (pEm->Ground == -3600) {
                pEm->Free.em34.Etc_flg |= EM34_ETC_ON_HIGH_FLOOR;
                pEm->Atd[0].At_w = 500;
                pEm->Atd[0].At_d = 500;
                pEm->Atd[0].W = 500;
                pEm->Atd[0].D = 500;
                Snd_se_enem(4, pEm);
            } else {
                Snd_se_enem(3, pEm);
            }
            rumble_add_motor1(8, 100, 0);
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1030000;
            pEm->Free.em34.J_timer0 = 90;
            if ((pEm->Free.em34.Etc_flg & EM34_ETC_HIT_PLAYER) && !(Rnd() & 3)) {
                *(s32 *)&pEm->Routine_0 = 0x10A0000;
            }
            break;
    }
}

void Em34_mv07_br(ENEMY_WORK *pEm) {

}

/* Move: wall jump. Up along the wall, off it, and down on the player, turning to them as it falls (Em34_mv06 follows
   the landing). A hit on the way down takes 30. */
void Em34_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv0;
    s16 Ck;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x07000F00;
            pEm->Timer3 = 0;
            pEm->Routine_2 = 1;
            if (pEm->Free.em34.Kabe_dir == Em34_mv05_dir[pEm->Free.em34.Kabe_no]) {
                pEm->anim.w = 0x10000F00;
                pEm->Timer3 = 1;
            }
            pEm->Spd.v.x = 400;
            pEm->Spd.v.z = 0;
            pEm->nFloor = 0;
            pEm->Timer2 = 0;
        case 1:
            if (pEm->anim.b[1] < 15) {
                Goto01(pEm, pEm->Free.em34.Kabe_dir, 0x80);
                Add_speedXZ(pEm, 0);
                if ((pEm->Spd.v.x -= 40) < 0) {
                    pEm->Spd.v.x = 0;
                }
            }
            if (pEm->anim.b[1] >= 14 && pEm->anim.b[1] < 22) {
                pEm->M.t.y += (Rnd() & 0x7F) + 20;
            }
            if (pEm->anim.b[1] >= 22) {
                Ck = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);
                if (pEm->Timer3 != 0 && Ck > 0) {
                    pEm->Cdir.y += Ck;
                }
                if (pEm->Timer3 == 0 && Ck < 0) {
                    pEm->Cdir.y += Ck;
                }
                pEm->Spd.v.x += 100;
            }
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                pEm->Routine_2 = 2;
                pEm->Spd.v.y = 100;
                pEm->anim.w = 0x0E000300;
                pEm->Free.em34.Etc_flg &= ~EM34_ETC_FALLING;
            }
            break;
        case 2:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            Joint_move(pEm, Kan, Seq, 0x400);
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y -= pEm->Free.em34.Jyu - 120;
            pEm->Free.em34.Jyu += 2;
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
            pEm->M.t.x -= pEm->Spd.v.x;
            pEm->M.t.z -= pEm->Spd.v.z;
            if (pEm->Ground < pEm->M.t.y) {
                pEm->M.t.y = pEm->Ground;
                pEm->Spd.v.y = 0;
                *(s32 *)&pEm->Routine_0 = 0x01060000;
            }
            if (pEm->M.t.y > -1500) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 1000;
                Sv0.y = 0;
                Sv0.z = 0;
                if (L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 2000, &Sv0) != 0
                    && G.Player.Damage_cnt == 0) {
                    Ck = ((G.Player.Cdir.y - Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z)
                           + 0x400) & 0xFFF) < 0x800;
                    if (Pl_life_down(30, 0) != PL_LIFE_DEAD) {
                        *(s32 *)&G.Player.Routine_0 = ((Ck | 2) << 16) + 0x02000000;
                    } else {
                        *(s32 *)&G.Player.Routine_0 = 0x03000000;
                        pEm->Damage_cnt |= DAMAGE_NO_HIT;
                    }
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Timer2 = 6;
                    Snd_se_enem(6, pEm);
                    pEm->Free.em34.Etc_flg |= EM34_ETC_HIT_PLAYER;
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(13, 250, 2);
                }
            }
            break;
    }
    if (pEm->Timer2 != 0) {
        pEm->Timer2--;
        Sv0.x = 0x76C;
        Sv0.y = 0x100 - Rnd() * 2;
        Sv0.z = 0x100 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        Sv0.x = 0x7D0;
        Esp_call((Rnd() * 4) | 0x11000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        pP_ptr = &G.Player.pSin_parts_ptr[0];
        Sv0.x = 0x100 - Rnd() * 2;
        Sv0.y = -200;
        Sv0.z = 0x100 - Rnd() * 2;
        Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
    }
}

/* Before Em34_mv08: swings (2) at a player ahead between 2500 and 4000, or changes shape (0) under 700 Life. */
void Em34_mv08_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;
    s16 Dir1;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    if (Dir1 == 0 && LL > 2500 && LL < 4000 && pEm->Free.em34.At_timer == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
    }
    if (pEm->Life < 700) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
    }
}

/* Walks backwards for 40 frames, facing Dest_x, Dest_z, then goes on walking (1). */
void Em34_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x2001F00;
            pEm->Routine_2 = 1;
            pEm->Timer0 = 40;
        case 1:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338) != 0) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            }
            Spd_get(pEm, Kan, Seq, 1);
            if ((u8)(pEm->anim.w >> 8) > 20) {
                pEm->Spd.v.x >>= 1;
            }
            Joint_move(pEm, Kan, Seq, 0x80 | LATE_BACKWARD);
            Add_speedXZ(pEm, 0);
            if (--pEm->Timer0 == -1) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
            }
            break;
    }
}

void Em34_mv09_br(ENEMY_WORK *pEm) {

}

void Em34_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0xA000F00;
            pEm->Routine_2 = 1;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

void Em34_mv0a_br(ENEMY_WORK *pEm) {

}

/* Plays animation 0x12 out, then chases (3). Over a dead player it plays it again and again. */
void Em34_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x12000F00;
            pEm->Routine_2 = 1;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
                if (G.Player.Life < 0) {
                    *(s32 *)&pEm->Routine_0 = 0x10A0000;
                }
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

void Em34_mv0b_br(ENEMY_WORK *pEm) {

}

/* A jump, its way by Tj_r: at the player, aslant to them, away, or to a point of Em34_mv10_downpos (5). After
   landing the chase (3), or for Tj_r 5 the charge (4). */
void Em34_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    Vec3i Tv;
    s16 Dir;
    s16 Ck;
    u32 X;
    u32 Z;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x13000F00;
            pEm->Routine_2 = 1;
            pEm->Free.em34.Jyu = 0;
            pEm->Timer3 = 0;
            pEm->Free.em34.Etc_flg |= EM34_ETC_NO_JUMP_ON_HIT;
            rumble_add_motor1(8, 80, 15);
        case 1:
            Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->anim.b[1] == 18) {
                Snd_se_enem(2, pEm);
                pEm->Routine_2 = 2;
                Sv.x = 550;
                Sv.y = -400;
                Sv.z = 0;
                Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
                switch (pEm->Free.em34.Tj_r) {
                    case 0:
                        break;
                    case 1:
                        Dir += 0x200 - ((Rnd() >> (Rnd() & 3)) & 1) * 0x400;
                        break;
                    case 2:
                        Dir += 0x400 - ((Rnd() >> (Rnd() & 3)) & 1) * 0x800;
                        break;
                    case 3:
                        Dir += 0xA00 - ((Rnd() >> (Rnd() & 3)) & 1) * 0x400;
                        break;
                    case 4:
                        Dir += 0x800;
                        break;
                    case 5:
                        pEm->Timer3 = (Em34_pl_downpos_no + (Rnd() % 3 + 3)) & 7;
                        if (Em34_pl_downpos_no >= 8) {
                            pEm->Timer3 += 8;
                        }
                        X = pEm->M.t.x - Em34_mv10_downpos[pEm->Timer3][0];
                        Z = pEm->M.t.z - Em34_mv10_downpos[pEm->Timer3][1];
                        Sv.x = (u32) SquareRoot0(X * X + Z * Z) / 5;
                        Sv.y = -600;
                        Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, Em34_mv10_downpos[pEm->Timer3][0],
                                           Em34_mv10_downpos[pEm->Timer3][1]);
                        break;
                }
                Em34_dir_spd(pEm, Dir, &Sv);
                pEm->Timer0 = pEm->Spd.v.x / 5;
                pEm->Timer0 *= -1;
                pEm->Timer1 = pEm->Spd.v.z / 5;
                pEm->Timer1 *= -1;
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x80);
                pEm->Free.em34.Etc_flg |= EM34_ETC_IN_AIR;
            }
            break;
        case 2:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        case 3:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100);
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y -= pEm->Free.em34.Jyu - 140;
            pEm->Free.em34.Jyu += 2;
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
            pEm->M.t.x -= pEm->Spd.v.x;
            pEm->M.t.z -= pEm->Spd.v.z;
            if (pEm->Ground < pEm->M.t.y) {
                pEm->M.t.y = pEm->Ground;
                pEm->Spd.v.y = 0;
                pEm->Routine_2 = 4;
                pEm->anim.w = 0x14060800;
                pEm->Free.em34.Etc_flg &= ~(EM34_ETC_NO_JUMP_ON_HIT | EM34_ETC_IN_AIR);
                if (pEm->M.t.y == 0) {
                    Snd_se_enem(3, pEm);
                } else {
                    Snd_se_enem(4, pEm);
                }
                rumble_add_motor1(8, 100, 0);
            }
            Tv.x = pEm->Atd[0].X;
            Tv.y = pEm->Atd[0].Y;
            Tv.z = pEm->Atd[0].Z;
            Ck = Sca_get_ground(&Tv, 1400, SCA_ID_STOPS_ENEMIES, 0);
            if (Ground_in_flg != 0) {
                Ck = Ground_in_pos;
            }
            if (Ck == 0) {
                pEm->nFloor = 0;
                pEm->Free.em34.Etc_flg &= ~EM34_ETC_ON_HIGH_FLOOR;
            }
            if (pEm->M.t.y > -3600) {
                pEm->nFloor = 0;
                pEm->Free.em34.Etc_flg &= ~EM34_ETC_ON_HIGH_FLOOR;
            }
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            break;
        case 4:
            pEm->Spd.v.x += pEm->Timer0;
            if ((pEm->Spd.v.x & 0x8000) == (pEm->Timer0 & 0x8000)) {
                pEm->Spd.v.x = 0;
            }
            pEm->Spd.v.z += pEm->Timer1;
            if ((pEm->Spd.v.z & 0x8000) == (pEm->Timer1 & 0x8000)) {
                pEm->Spd.v.z = 0;
            }
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
                pEm->Free.em34.J_timer1 = 60;
                pEm->Free.em34.At_timer = 0;
                if (pEm->Free.em34.Tj_r == 5) {
                    *(s32 *)&pEm->Routine_0 = 0x01040000;
                }
            }
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            break;
    }
}

void Em34_mv0c_br(ENEMY_WORK *pEm) {

}

/* Crouches for 30 frames, then leaps at the player (Em34_mv05), or jumps back (0xB) when they are no longer ahead. */
void Em34_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x15000F00;
            pEm->Routine_2 = 1;
            pEm->Free.em34.Etc_flg &= ~EM34_ETC_HIT_PLAYER;
            /* fallthrough */
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                pEm->Routine_2 = 2;
                pEm->anim.w = 0x16000F00;
                pEm->Timer0 = 30;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 3;
                if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) != 0) {
                    *(s32 *)&pEm->Routine_0 = 0x010B0000;
                    pEm->Free.em34.Tj_r = 4;
                }
            }
            break;
        case 3:
            pEm->anim.w = 0x06080700;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Free.em34.Jyu = 0;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            Joint_move(pEm, Kan, Seq, 0x200);
            *(s32 *)&pEm->Routine_0 = 0x01050100;
            pEm->Timer2 = 0;
            pEm->Free.em34.Etc_flg |= EM34_ETC_IN_AIR;
            Snd_se_enem(2, pEm);
            rumble_add_motor1(8, 0x50, 0);
            break;
    }
}

void Em34_mv0d_br(ENEMY_WORK *pEm) {

}

/* Its entrance: waits until EM34_SCE_START is set in Sce_free0, falls to the ground, gets up and starts to walk
   (1). */
void Em34_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x17000000;
            Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->Sce_free0 & EM34_SCE_START) {
                pEm->Routine_2 = 1;
                pEm->pKage_work->Be_flg = KAGE_BE_USED | KAGE_BE_DRAW | 0x2;
                pEm->Type &= ~EM_TYPE_NO_TARGET;
            }
            pEm->Spd.v.x = 0;
            pEm->Spd.v.y = 0;
            pEm->Spd.v.z = 0;
            pEm->Timer0 = 0;
            pEm->nFloor = 0;
            break;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            /* fallthrough */
        case 2:
            pEm->Spd.v.y += 30 - pEm->Timer0;
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Timer0--;
            if (pEm->M.t.y > pEm->Ground) {
                pEm->M.t.y = pEm->Ground;
                pEm->Routine_2 = 3;
                pEm->anim.w = 0x19050300;
                Spd_get(pEm, Kan, Seq, 0);
            }
            break;
        case 3:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0);
            break;
        case 4:
            pEm->anim.w = 0x09000700;
            pEm->Routine_2 = 5;
            /* fallthrough */
        case 5:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            Add_speedXZ(pEm, 0);
            break;
        case 6:
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em34.At_timer = 30;
            break;
    }
}

void Em34_mv0e_br(ENEMY_WORK *pEm) {

}

/* Move: swipe near. A hit's damage is 20. With EM34_ETC_HIT_PLAYER set it goes on to Em34_mv0b half the time, if the
   player is within 3600 and Cu_cnt is 2 or more. */
void Em34_mv0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    s16 Ck;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x1A000F00;
            pEm->Routine_2 = 1;
            pEm->Timer3 = 0;
            pEm->Timer2 = 0;
            pEm->Timer0 = 0;
            /* fallthrough */
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
                pEm->Free.em34.At_timer = 15;
                if (pEm->Free.em34.Etc_flg & EM34_ETC_HIT_PLAYER) {
                    pEm->Free.em34.At_timer = (Rnd() & 0xF) + 15;
                    pEm->Free.em34.J_timer0 = 90;
                    if ((Rnd() & 1) && pEm->L_pl < 3600 && pEm->Free.em34.Cu_cnt >= 2) {
                        *(s32 *)&pEm->Routine_0 = 0x010B0000;
                        pEm->Free.em34.Tj_r = (Rnd() & 1) + 3;
                    }
                }
            }
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 0x578;
                Sv0.y = 0;
                Sv0.z = 0;
                if (L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 0x5DC, &Sv0) != 0
                    && G.Player.Damage_cnt == 0) {
                    Ck = ((G.Player.Cdir.y
                           - (s16) (Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z) - 0x400)
                           + 0x400) & 0xFFF) < 0x800;
                    if (pEm->Timer2 != 0) {
                        Ck ^= 1;
                    }
                    if (Pl_life_down(0x14, 0) != PL_LIFE_DEAD) {
                        *(s32 *)&G.Player.Routine_0 = ((Ck | 2) << 16) + 0x02000000;
                    } else {
                        *(s32 *)&G.Player.Routine_0 = 0x03000000;
                        pEm->Damage_cnt |= DAMAGE_NO_HIT;
                    }
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Timer3 = 6;
                    pEm->Timer0 = pEm->Timer2;
                    Snd_se_enem(6, pEm);
                    rumble_add_motor0(8, 0);
                    rumble_add_motor1(5, 150, 4);
                }
            }
            if (pEm->Timer3 != 0) {
                pEm->Timer3--;
                Sv0.x = 0x76C;
                Sv0.y = 0x100 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Esp_call((Rnd() * 4) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x = 0x7D0;
                Esp_call((Rnd() * 4) | 0x11000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                pP_ptr = &G.Player.pSin_parts_ptr[0];
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = -200;
                Sv0.z = 0x100 - Rnd() * 2;
                Esp_call((Rnd() * 4) | 0x1000, 0, &pP_ptr->Workm, &Sv0);
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

void Em34_mv0f_br(ENEMY_WORK *pEm) {

}

/* Move: seize. Puts the player in the hold (Routine word 0x5000000), or in the killed hold (0x6020000, with
   Timer3 set) when Pl_life_down returns PL_LIFE_DEAD; the effects and the rumble run on set frames of the
   animation. */
void Em34_mv0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv0;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x1B000700;
            pEm->Routine_2 = 1;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x800);
            G.Player.pEnemy_ptr = pEm;
            Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
            *(s32 *)&G.Player.Routine_0 = 0x5000000;
            pEm->Timer3 = 0;
            if (Pl_life_down(G.Player.Life > 170 ? G.Player.Life - 100 : 70, 0) == PL_LIFE_DEAD) {
                *(s32 *)&G.Player.Routine_0 = 0x6020000;
                pEm->Damage_cnt |= DAMAGE_NO_HIT;
                G.System_flg |= SYS_CRITICAL_DEATH;
                pEm->Timer3 = 1;
            }
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Be_flg |= EM_BE_PASS_EACH_OTHER;
            G.Player.Be_flg |= EM_BE_PASS_EACH_OTHER;
            G.Player.Timer1 = pEm->Cdir.y + 0x800;
            rumble_add_motor1(20, 120, 0);
        case 1:
            G.Player.Base_pos_x = pEm->Base_pos_x;
            G.Player.Base_pos_z = pEm->Base_pos_z;
            Null_pos_set(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
                pEm->Free.em34.At_timer = 150;
                pEm->Free.em34.J_timer0 = 150;
                pEm->Free.em34.seize_wait = 150;
                if (pEm->Timer3 & 1) {
                    pEm->Free.em34.At_timer = 250;
                    pEm->Free.em34.J_timer0 = 250;
                }
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Be_flg &= ~EM_BE_PASS_EACH_OTHER;
            }
            if (pEm->anim.b[1] == 8) {
                Sv0.x = 0x76C;
                Sv0.y = 0x100;
                Sv0.z = 0;
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Esp_call(0x1BB8, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x = 0x7D0;
                Sv0.y = 0;
                Esp_call(0x11FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                rumble_add_motor0(6, 0);
                rumble_add_motor1(8, 250, 3);
                rumble_add_motor0(3, 15);
                rumble_add_motor0(2, 20);
                rumble_add_motor1(70, 100, 11);
                rumble_add_motor0(3, 25);
                rumble_add_motor1(13, 250, 25);
                rumble_add_motor0(3, 40);
                rumble_add_motor0(3, 45);
                rumble_add_motor0(3, 50);
                rumble_add_motor1(13, 250, 50);
                rumble_add_motor0(3, 65);
                rumble_add_motor0(10, 70);
                rumble_add_motor1(8, 250, 70);
            }
            if ((pEm->Timer3 & 1) && pEm->anim.b[1] == 30) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                Sv0.x = 0x86C - Rnd() * 2;
                Sv0.y = 0x100 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Esp_call(Rnd() * 2 + 0x1FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->anim.b[1] >= 9) {
                Sv0.x = 0x86C - Rnd() * 2;
                Sv0.y = 0x100 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Esp_call(Rnd() * 2 + 0x830, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Sv0.x = 0x8D0 - Rnd() * 2;
                Esp_call((Rnd() * 2 + 0x830) | 0x10000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            }
            break;
    }
}

void Em34_mv10_br(ENEMY_WORK *pEm) {

}

/* Move: jump to a high spot (Em34_mv10_pos). */
void Em34_mv10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    VECTOR Tv; // never used
    SVECTOR Sv;
    SVECTOR Sv0; // never used
    s16 D_x;
    s16 D_z;
    u32 X;
    u32 Z;

    if (pEm->Routine_2 == 0) {
        pEm->Timer2 = Em34_uppos_no[Rnd() % Em34_uppos];
    }
    D_x = Em34_mv10_pos[pEm->Timer2][0];
    D_z = Em34_mv10_pos[pEm->Timer2][1];
    pEm->Timer0++;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 1;
            pEm->Free.em34.Jyu = 0;
            pEm->Timer3 = 0;
            pEm->Free.em34.Up_cnt = 0;
            pEm->Free.em34.Etc_timer = 0;
            pEm->Free.em34.Etc_flg &= ~EM34_ETC_HIT_PLAYER;
            rumble_add_motor1(8, 80, 15);
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            Goto00(pEm, D_x, D_z, 0x10);
            Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[1] == 19) {
                pEm->Routine_2 = 2;
                pEm->Spd.v.y = -1100;
                pEm->Timer3 = 18;
                if (pEm->Routine_1 == 17) {
                    pEm->Spd.v.y = -800;
                    pEm->Timer3 = 16;
                }
                pEm->Spd.v.z = 0;
                pEm->Timer0 = 0;
                pEm->Free.em34.Etc_flg |= EM34_ETC_NO_JUMP_ON_HIT;
                Goto00(pEm, D_x, D_z, 0x20);
                pEm->Free.em34.Etc_flg |= EM34_ETC_IN_AIR;
                Snd_se_enem(2, pEm);
            }
            break;
        case 2:
            Goto00(pEm, D_x, D_z, 0x40);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y -= pEm->Free.em34.Jyu - 120;
            pEm->Free.em34.Jyu += 2;
            break;
        case 3:
            pEm->anim.w = 0x0D000F00;
            pEm->Routine_2 = 4;
        case 4:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            if (pEm->Free.em34.Etc_flg & EM34_ETC_FALLING) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            }
            Joint_move(pEm, Kan, Seq, 0x100);
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y -= pEm->Free.em34.Jyu - 120;
            pEm->Free.em34.Jyu += 2;
            if (pEm->Spd.v.y > 0 && !(pEm->Free.em34.Etc_flg & EM34_ETC_FALLING)) {
                pEm->Free.em34.Etc_flg |= EM34_ETC_FALLING;
                pEm->anim.w = 0x0E000F00;
            }
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
            pEm->M.t.x -= pEm->Spd.v.x;
            pEm->M.t.z -= pEm->Spd.v.z;
            if (pEm->Ground < pEm->M.t.y) {
                pEm->M.t.y = pEm->Ground;
                pEm->Spd.v.y = 0;
                *(s32 *)&pEm->Routine_0 = 0x01060000;
                if (pEm->Ground == -3600) {
                    pEm->Free.em34.Etc_flg |= EM34_ETC_ON_HIGH_FLOOR;
                }
                rumble_add_motor1(8, 100, 0);
            }
            if (pEm->M.t.y < -3800) {
                pEm->nFloor = 2;
            }
            if (pEm->M.t.y > -3600) {
                pEm->nFloor = 0;
            }
            break;
    }
    if (pEm->Timer3 != 0) {
        X = D_x - pEm->M.t.x;
        Z = D_z - pEm->M.t.z;
        Sv.x = SquareRoot0(X * X + Z * Z) / (u32) pEm->Timer3;
        Sv.y = pEm->Spd.v.y;
        Sv.z = 0;
        Em34_dir_spd(pEm, Direction_ck(pEm->M.t.x, pEm->M.t.z, D_x, D_z), &Sv);
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        pEm->Timer3--;
    }
}

/* Colours the claw that hit the player: part 19 for Flg 0 (the right), part 14 for 1 (the left). */
void Em34_Tume_color(ENEMY_WORK *pEm, u32 Flg) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[19 - Flg * 5];

    pP_ptr->Free.color.Color1 = 0x40;
    pP_ptr->Free.color.Color2 = 0x30;
    pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
}

/* Fire damage: effect 5 on parts 10, 0, 5, 1, 15 and 12. */
void Em34_firedm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1000) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1000) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Esp_call((Rnd() * 4 + 0x1000) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Acid damage: effect 4 on parts 10, 0, 5, 26, 16 and 1. */
void Em34_ryudm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[26];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Blast damage: effect 5 on parts 10, 0, 15 and 5, effect 4 on parts 2, 0, 15 and 4. */
void Em34_bomdm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1BB8) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1000) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x830) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x448) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x448) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

void em34_hit_effect_scorch_w17(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x46B0) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x3AF8) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x2388) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x2770) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x2770) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[11];
    Esp_call((Rnd() * 4 + 0x2770) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[26];
    Esp_call((Rnd() * 4 + 0x3AF8) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[23];
    Esp_call((Rnd() * 4 + 0x2770) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[20];
    Esp_call((Rnd() * 4 + 0x2770) | 0x5040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[26];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Nine effects at the parts with random offsets, then three plain ones. */
void Em34_spdm(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[26];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0xFE28 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[26];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x1000) | 0x40F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* The line of effects after a hit (Mg_rout0 1 starts it from the player's direction, 2 runs it): eight sprays
   along the line, further out as Mg_timer0 goes up, the odd ones with a random offset. */
void Em34_mgdm(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    SVECTOR Sv2;
    MATRIX M;
    s16 Dir;
    PARTS_W *pP_ptr;

    switch (pEm->Free.em34.Mg_rout0) {
        case 0:
            break;
        case 1:
            pEm->Free.em34.Mg_rout0 = 2;
            pEm->Free.em34.Mg_timer0 = 0;
            pEm->Free.em34.Mg_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        case 2:
            Sv0.x = 0;
            Dir = pEm->Free.em34.Mg_dir;
            Sv0.y = Dir;
            Sv0.z = 0;
            RotMatrix(&Sv0, &M);
            Sv0.x = -(pEm->Free.em34.Mg_timer0 * 100);
            Sv0.y = 200;
            ApplyMatrixSV(&M, &Sv0, &Sv1);
            Sv0.x = -100;
            Sv0.y = -500;
            Sv0.z = 0;
            if (pEm->Damage_no % 3 == 0) {
                Sv0.y = 500;
            }
            ApplyMatrixSV(&M, &Sv0, &Sv2);
            pP_ptr = &pEm->pSin_parts_ptr[9];
            Sv0.x = pEm->M.t.x + Sv1.x;
            Sv0.y = pP_ptr->Workm.t.y + Sv1.y;
            Sv0.z = pEm->M.t.z + Sv1.z;
            Esp_call((0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            if (pEm->Free.em34.Mg_timer0 == 1) {
                Esp_call(0x217D0, Dir + 0x800, &gIdentityMatrix, &Sv0);
                Esp_call(0x20C18, Dir + 0x800, &gIdentityMatrix, &Sv0);
            }
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 1);
            Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 1);
            Esp_call((0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 3 - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 3 - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 2);
            Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 2);
            Esp_call((0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 5 - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 5 - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 6;
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 6;
            Esp_call((0x65C - pEm->Free.em34.Mg_timer0 * 36 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em34.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 7 - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 7 - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em34.Mg_timer0 * 30 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            if (pEm->Free.em34.Mg_timer0++ >= 17) {
                pEm->Free.em34.Mg_rout0 = 0;
            }
            break;
    }
}

void Em34_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em34_Damage_type[pEm->Type & EM34_TYPE_SHAPE_2](pEm, Kan, Seq);
}

/* The effects of Em34_die00's start, in three forms by Damage_no % 3; Dm_cnt then adds up
   Em34_Dm_cnt's value for the weapon (Routine_1), and at 12 it clears and Em34_dm00 runs. */
void Em34_Damage_33(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    SVECTOR Sv0;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Ck;

    if (pEm->Routine_2 == 0) {
        pP_ptr = &pEm->pSin_parts_ptr[9];
        Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        Sv.x = 0;
        Sv.y = Ck;
        Sv.z = 0;
        RotMatrix(&Sv, &M);
        Sv.x = 200;
        Sv.y = -200;
        Sv0.x = (pEm->Spd.v.x << 2) + 300;
        Sv0.y = 0;
        Sv0.z = 0;
        if (pEm->Damage_no % 3 == 0) {
            Sv.x = 150;
            Sv.y = 800;
            Sv0.x = (pEm->Spd.v.x << 1) + 150;
            Sv0.y = 700;
        }
        if (pEm->Damage_no % 3 == 2) {
            Sv.x = 200;
            Sv.y = -700;
            Sv0.x = (pEm->Spd.v.x << 1) + 200;
            Sv0.y = -700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.x += pP_ptr->Workm.t.x;
        Sv.y += pP_ptr->Workm.t.y;
        Sv.z += pP_ptr->Workm.t.z;
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        Sv0.x += pP_ptr->Workm.t.x;
        Sv0.y += pP_ptr->Workm.t.y;
        Sv0.z += pP_ptr->Workm.t.z;
        if (pEm->Routine_1 != 0x10 && pEm->Routine_1 != 0xC) {
            Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Ck, &gIdentityMatrix, &Sv);
            Sv.y -= (Rnd() & 0x3F) - 0x40;
            Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv);
            Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
            Sv.y -= (Rnd() & 0x3F) - 0x40;
            Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
            if (pEm->Routine_1 != 1) {
                Snd_se_enem(2, pEm);
            }
        }
        if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
            pEm->Free.em34.Mg_rout0 = 1;
        }
        if (pEm->Damage_no < 3) {
            if (pEm->Routine_1 == 9) {
                Em34_bomdm(pEm);
            }
            if (pEm->Routine_1 == 17) {
                em34_hit_effect_scorch_w17(pEm);
            }
            if (pEm->Routine_1 == 10) {
                Em34_firedm(pEm);
            }
            if (pEm->Routine_1 == 11) {
                Em34_ryudm(pEm);
            }
        }
        if (pEm->Routine_1 == 14) {
            Em34_spdm(pEm);
        }
        if (pEm->Free.em34.Etc_flg & EM34_ETC_FLINCHING) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            Em34_dm00(pEm, Kan, Seq);
            return;
        }
        pEm->Free.em34.Dm_cnt += Em34_Dm_cnt[pEm->Routine_1 - 1];
        if (!(pEm->Free.em34.Etc_flg & EM34_ETC_DM_DECAY)) {
            pEm->Free.em34.Etc_flg |= EM34_ETC_DM_DECAY;
            pEm->Free.em34.Dm_timer0 = 15;
        }
        if (pEm->Free.em34.Dm_cnt < 12) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            Em34_Move(pEm, Kan, Seq);
            return;
        }
        pEm->Free.em34.Dm_cnt = 0;
        pEm->Free.em34.Dm_timer0 = 0;
        pEm->Free.em34.Etc_flg &= ~EM34_ETC_DM_DECAY;
    }
    Em34_dm00(pEm, Kan, Seq);
}

/* Flinches: plays animation 8 out, then walks on (Routine_1 1). EM34_ETC_FLINCHING marks it, and a hit meanwhile
   lets it go on. */
void Em34_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x8050700;
            pEm->Routine_2 = 1;
            pEm->Free.em34.Etc_flg |= EM34_ETC_FLINCHING;
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Free.em34.Etc_flg &= ~EM34_ETC_FLINCHING;
            }
            break;
    }
}

/* The effects of Em34_die00's start, then the next step (Tmp_routine or a random reaction). */
void Em34_Damage_34(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    SVECTOR Sv0;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Ck;

    switch (pEm->Routine_2) {
        case 0:
            pP_ptr = &pEm->pSin_parts_ptr[10];
            Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
            Sv.x = 0;
            Sv.y = Ck;
            Sv.z = 0;
            RotMatrix(&Sv, &M);
            Sv.x = 200;
            Sv.y = -200;
            Sv0.x = (pEm->Spd.v.x << 2) + 300;
            Sv0.y = 0;
            Sv0.z = 0;
            if (pEm->Damage_no % 3 == 0) {
                Sv.x = 150;
                Sv.y = 800;
                Sv0.x = (pEm->Spd.v.x << 1) + 150;
                Sv0.y = 700;
            }
            ApplyMatrixSV(&M, &Sv, &Sv);
            Sv.x += pP_ptr->Workm.t.x;
            Sv.y += pP_ptr->Workm.t.y;
            Sv.z += pP_ptr->Workm.t.z;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            Sv0.x += pP_ptr->Workm.t.x;
            Sv0.y += pP_ptr->Workm.t.y;
            Sv0.z += pP_ptr->Workm.t.z;
            if (pEm->Routine_1 != 0x10 && pEm->Routine_1 != 0xC) {
                Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Ck, &gIdentityMatrix, &Sv);
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv);
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
                if (pEm->Routine_1 != 1) {
                    Snd_se_enem(13, pEm);
                }
            }
            if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
                pEm->Free.em34.Mg_rout0 = 1;
            }
            if (pEm->Damage_no < 3) {
                if (pEm->Routine_1 == 9) {
                    Em34_bomdm(pEm);
                }
                if (pEm->Routine_1 == 17) {
                    em34_hit_effect_scorch_w17(pEm);
                }
                if (pEm->Routine_1 == 10) {
                    Em34_firedm(pEm);
                }
                if (pEm->Routine_1 == 11) {
                    Em34_ryudm(pEm);
                }
            }
            if (pEm->Routine_1 == 14) {
                Em34_spdm(pEm);
            }
            pEm->Free.em34.Dm_cnt += Em34_Dm_cnt[pEm->Routine_1 - 1];
            if (!(pEm->Free.em34.Etc_flg & EM34_ETC_DM_DECAY)) {
                pEm->Free.em34.Etc_flg |= EM34_ETC_DM_DECAY;
                pEm->Free.em34.Dm_timer0 = 15;
            }
            pEm->Free.em34.Etc_timer += 20;
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            if (pEm->Free.em34.J_timer1 == 0 && pEm->M.t.y == 0 && !(Rnd() & 3) &&
                !(pEm->Free.em34.Etc_flg & EM34_ETC_NO_JUMP_ON_HIT)) {
                *(s32 *)&pEm->Routine_0 = 0x10B0000;
                pEm->Free.em34.Tj_r = 1;
                if (!(Rnd() & 3)) {
                    pEm->Free.em34.Tj_r = 4;
                }
                if (!(Rnd() & 3)) {
                    *(s32 *)&pEm->Routine_0 = 0x1050000;
                }
            }
            pEm->Free.em34.Etc_flg |= EM34_ETC_HIT_NOW;
            Em34_Move(pEm, Kan, Seq);
            pEm->Free.em34.Etc_flg &= ~EM34_ETC_HIT_NOW;
            break;
    }
}

void Em34_dm01(void) {

}

void Em34_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em34_die00(pEm, Kan, Seq);
}

void Em34_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Em34_die00_hen[8] = { 31, 40, 22, -20, -30, 10, 22, 0 };
    SVECTOR Sv;
    SVECTOR Sv0;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Ck;

    pEm->Free.em34.Etc_flg |= EM34_ETC_MORE_WALLS;
    switch (pEm->Routine_2) {
        case 0:
            pP_ptr = &pEm->pSin_parts_ptr[10];
            Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
            Sv.x = 0;
            Sv.y = Ck;
            Sv.z = 0;
            RotMatrix(&Sv, &M);
            Sv.x = 200;
            Sv.y = -200;
            Sv0.x = (pEm->Spd.v.x << 2) + 300;
            Sv0.y = 0;
            Sv0.z = 0;
            if (pEm->Damage_no % 3 == 0) {
                Sv.x = 150;
                Sv.y = 800;
                Sv0.x = (pEm->Spd.v.x << 1) + 150;
                Sv0.y = 700;
            }
            ApplyMatrixSV(&M, &Sv, &Sv);
            Sv.x += pP_ptr->Workm.t.x;
            Sv.y += pP_ptr->Workm.t.y;
            Sv.z += pP_ptr->Workm.t.z;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            Sv0.x += pP_ptr->Workm.t.x;
            Sv0.y += pP_ptr->Workm.t.y;
            Sv0.z += pP_ptr->Workm.t.z;
            if (pEm->Routine_1 != 0x10 && pEm->Routine_1 != 0xC) {
                Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Ck, &gIdentityMatrix, &Sv);
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv);
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call(Rnd() * 8 + 0x17D0, Ck, &gIdentityMatrix, &Sv0);
                if (pEm->Routine_1 != 1) {
                    Snd_se_enem(13, pEm);
                }
            }
            if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
                pEm->Free.em34.Mg_rout0 = 1;
            }
            if (pEm->Damage_no < 3) {
                if (pEm->Routine_1 == 9) {
                    Em34_bomdm(pEm);
                }
                if (pEm->Routine_1 == 17) {
                    em34_hit_effect_scorch_w17(pEm);
                }
                if (pEm->Routine_1 == 10) {
                    Em34_firedm(pEm);
                }
                if (pEm->Routine_1 == 11) {
                    Em34_ryudm(pEm);
                }
            }
            if (pEm->Routine_1 == 14) {
                Em34_spdm(pEm);
            }
            if (pEm->Free.em34.Etc_flg & EM34_ETC_IN_AIR) {
                *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
                Em34_Move(pEm, Kan, Seq);
                pEm->Free.em34.Etc_flg |= EM34_ETC_DIE_ON_LANDING;
                break;
            }
            pEm->anim.w = 0x11000700;
            pEm->Routine_2 = 1;
            pEm->Sce_free0 |= EM34_SCE_DYING;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            gEm34KageColor = 0x80808000;
            pEm->Free.em34.Etc_flg |= EM34_ETC_BOX_NO_GROW;
            pEm->Neck_flg |= NECK_AHEAD_Y;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[9];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[5];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[7];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr = &pEm->pSin_parts_ptr[3];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
        case 1:
            if (pEm->anim.b[1] > 10 && pEm->anim.b[1] < 90) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 0x39D - Rnd() * 2;
                Sv0.y = 0x7D - Rnd() * 2;
                Sv0.z = 0x7D - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x13E8), Rnd() * 16, &pP_ptr->Workm, &Sv0);
                Sv0.x = 0x39D - Rnd() * 2;
                Sv0.y = 0x7D - Rnd() * 2;
                Sv0.z = 0x7D - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0xC18), Rnd() * 16, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->anim.b[1] > 90 && (pEm->anim.b[1] & 3) == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 0x39D - Rnd() * 2;
                Sv0.y = 0x7D - Rnd() * 2;
                Sv0.z = 0x7D - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1000), Rnd() * 16, &pP_ptr->Workm, &Sv0);
                Sv0.x = 0x39D - Rnd() * 2;
                Sv0.y = 0x7D - Rnd() * 2;
                Sv0.z = 0x7D - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x830), Rnd() * 16, &pP_ptr->Workm, &Sv0);
            }
            if ((pEm->anim.b[1] >= 6 && pEm->anim.b[1] < 35) ||
                (pEm->anim.b[1] > 60 && pEm->anim.b[1] < 90)) {
                pP_ptr = &pEm->pSin_parts_ptr[26];
                Sv0.x = 300;
                Sv0.y = 0x19E - Rnd();
                Sv0.z = 0x40 - Rnd();
                Esp_call((((Rnd() & 1) + 16) << 16) | (Rnd() * 4 + 0x17D0), Rnd() * 16, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->anim.b[1] >= 6 && (pEm->anim.b[1] & 3) == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[26];
                Sv0.x = 200;
                Sv0.y = 0x19E - Rnd();
                Sv0.z = 0x40 - Rnd();
                Esp_call((((Rnd() & 1) + 16) << 16) | (Rnd() * 4 + 0x1000), Rnd() * 16, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->anim.b[1] == 50) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
            }
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                pEm->Routine_2 = 2;
                pEm->Parts0_pos_y = 0x1000;
                pEm->Timer2 = 0;
                pEm->Timer3 = (Rnd() & 0x1F) + 10;
                pEm->anim.w = 0x1C000700;
                pEm->Timer1 = 0;
            }
            if (pEm->anim.b[1] > 60) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                pP_ptr->pSa_dat_head[7].weight += 4;
                pEm->Parts0_pos_y -= 4;
                if (pEm->Parts0_pos_y < 0x800) {
                    pEm->Parts0_pos_y = 0x800;
                }
                if (pP_ptr->pSa_dat_head[7].weight > 0x800) {
                    pP_ptr->pSa_dat_head[7].weight = 0x800;
                }
                Sa_parts_allmv(pEm, pP_ptr);
                Sa_parts_offset_allmv(pEm, pP_ptr);
            }
            break;
        case 2:
            gEm34KageColor += 0x10100;
            gEm34KageColor -= 0x1000000;
            if ((gEm34KageColor & 0xFF0000) > 0xBF0000) {
                gEm34KageColor = (gEm34KageColor & 0xFF0000FF) | 0xBFBF00;
            }
            if ((gEm34KageColor & 0xFF000000) < 0x10000000) {
                gEm34KageColor = (gEm34KageColor & 0xFFFFFF) | 0x10000000;
            }
            Kage_work_color_set(pEm->pKage_work, gEm34KageColor);
            pP_ptr = pEm->pSin_parts_ptr;
            if (pP_ptr->Size.x > 0x80) {
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[9];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[5];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[6];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[7];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[1];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[2];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
                pP_ptr = &pEm->pSin_parts_ptr[3];
                pP_ptr->Size.x -= 8;
                pP_ptr->Size.y -= 8;
                pP_ptr->Size.z -= 8;
            }
            if ((pEm->Timer1 & 7) == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[10];
                Sv0.x = 0x39D - Rnd() * 2;
                Sv0.y = 0x7D - Rnd() * 2;
                Sv0.z = 0x7D - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1000), Rnd() * 16, &pP_ptr->Workm, &Sv0);
                Sv0.x = 0x145 - Rnd() * 2;
                Sv0.y = 0x7D - Rnd() * 2;
                Sv0.z = 0x7D - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1000), Rnd() * 16, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->Timer1 < 30 && (pEm->Timer1 & 3) == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[26];
                Sv0.x = 200;
                Sv0.y = 0x16C - Rnd();
                Sv0.z = 0x40 - Rnd();
                Esp_call((((Rnd() & 1) + 16) << 16) | (Rnd() * 4 + 0x1000), Rnd() * 16, &pP_ptr->Workm, &Sv0);
            }
            pEm->Timer1++;
            Joint_move(pEm, Kan, Seq, 0x200);
            pP_ptr = &pEm->pSin_parts_ptr[10];
            pP_ptr->pSa_dat_head[7].weight += 2;
            if (pEm->Parts0_pos_y < 0x1000) {
                pEm->Parts0_pos_y += 16;
            }
            if (pEm->Timer3 != 0) {
                pEm->Timer3--;
            } else {
                pP_ptr->pSa_dat_head[7].weight += Em34_die00_hen[pEm->Timer2] * 2;
                if (++pEm->Timer2 >= 8) {
                    pEm->Timer2 = 0;
                    pEm->Timer3 = (Rnd() & 0x1F) + 10;
                }
            }
            if (pP_ptr->pSa_dat_head[7].weight >= 5097) {
                pEm->Routine_2 = 3;
                pEm->Free.em34.Etc_flg |= EM34_ETC_NO_RANDOM_LOOK;
                Em34_core_set_dest(0, 5, 0);
                Em34_core_set_dest(1, 0, 4);
                Em34_core_set_dest(2, 7, -7);
            }
            Sa_parts_allmv(pEm, pP_ptr);
            Sa_parts_offset_allmv(pEm, pP_ptr);
            break;
        case 3:
            pEm->anim.b[1] = 1;
            break;
    }
}

/* Routine_0 4: runs Pldamage_Em34_tbl by Routine_1, the same as Pldamege_Em234. */
void Em34_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em34_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em34_sce00(void) {

}

void Em34_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Routine_0 5 of a player this enemy holds: runs Pldamage_Em34_tbl by Routine_1. */
void Pldamege_Em234(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em34_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player seized and thrown: pulled to Base_pos_x and z and turned to Timer1, moved with the enemy's animation,
   thrown with blood, then they get up and walk again. */
void Em34_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x01000700;
            pEm->Routine_2 = 1;
            G.Status_flg |= STATUS_NO_MENU;
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            pEm->M.t.x += (pEm->Base_pos_x - pEm->M.t.x) >> 1;
            pEm->M.t.z += (pEm->Base_pos_z - pEm->M.t.z) >> 1;
            Goto01(pEm, pEm->Timer1, 0x100);
            Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[1] == 8) {
                pEm->Routine_2 = 2;
                pEm->Cdir.y = pEm->Timer1;
                Snd_se_stad(0x04010001, &pEm->M.t);
            }
            break;
        case 2:
            G.Player.Cdir.y += 0x800;
            Null_pos_set(pEm, Kan, Seq, 0);
            G.Player.Cdir.y -= 0x800;
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 3;
            }
            break;
        case 3:
            pEm->anim.w = 0x02000000;
            pEm->Routine_2 = 4;
            pEm->Cdir.y += 300;
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        case 4:
            if (pEm->anim.b[1] < 10) {
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0x100 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 2 + 0x830), pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            }
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Spd.v.x += pEm->Spd.v.x >> 1;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0x800);
            if (pEm->anim.b[1] == 3) {
                Snd_se_stad(0x04020001, &pEm->M.t);
            }
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                Snd_se_walk(2, 0, pEm);
                rumble_add_motor0(3, 0);
                rumble_add_motor1(6, 250, 0);
            }
            break;
        case 5:
            pEm->Routine_2 = 6;
            pEm->anim.w = 0x06000700;
        case 6:
            if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x200 | LATE_BACKWARD) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01000000;
                pEm->Neck_flg = 0;
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                G.Status_flg &= ~STATUS_NO_MENU;
            }
            break;
    }
}

void Em34_pldm01(void) {

}

/* Routine_0 6 of a player this enemy kills: runs Pldie_Em34_tbl by Routine_1. */
void Pldie_Em234(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em34_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Player hold killed: Routine_1 0 hangs part 8 from part 18 of G.pEnemy[2], otherwise effects at parts 1, 8, 9, 12;
   then the rumble, and effects on odd frames below 60. */
void Em34_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;
    PARTS_W *pO;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x700;
            pEm->Routine_2 = 1;
            G.Status_flg |= STATUS_NO_MENU;
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            if (pEm->Routine_1 == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv0.x = pP_ptr->M.t.x;
                Sv0.y = pP_ptr->M.t.y;
                Sv0.z = pP_ptr->M.t.z;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(0x1F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Esp_call(0x21F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Esp_call(0x21F40, pEm->Cdir.y + 0x800, &pP_ptr->Workm, &Sv0);
                pP_ptr->Free.color.Color1 = 0x40;
                pP_ptr->Free.color.Color2 = 0x30;
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr = &pEm->pSin_parts_ptr[8];
                pO = &G.pEnemy[2]->pSin_parts_ptr[18 - pEm->Routine_1 * 5];
                pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
                pP_ptr->pSuper = &pO->Workm;
                pP_ptr->pOya_parts = pO;
                pP_ptr->M.t.x = 0;
                pP_ptr->M.t.y = 600;
                pP_ptr->M.t.z = 300 - pEm->Routine_1 * 600;
            } else {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv0.x = 0;
                Sv0.y = -300;
                Sv0.z = 0;
                Esp_call(0x1F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                Esp_call(0x21F40, pEm->Cdir.y, &pP_ptr->Workm, NULL);
                Esp_call(0x21F40, pEm->Cdir.y + 0x800, &pP_ptr->Workm, NULL);
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x40;
                pP_ptr->Free.color.Color2 = 0x30;
                Esp_call(0x1F40, pEm->Cdir.y, &pEm->pSin_parts_ptr[8].Workm, NULL);
                Esp_call(0x1F40, pEm->Cdir.y, &pEm->pSin_parts_ptr[9].Workm, NULL);
                Esp_call(0x1F40, pEm->Cdir.y, &pEm->pSin_parts_ptr[12].Workm, NULL);
            }
            rumble_add_motor0(2, 0);
            rumble_add_motor0(6, 10);
            rumble_add_motor0(10, 23);
            rumble_add_motor0(6, 40);
            rumble_add_motor1(30, 250, 0);
            rumble_add_motor1_ramp(120, 250, 0, 30);
            rumble_add_motor0(3, 72);
            rumble_add_motor1(8, 250, 72);
        case 1:
            if (pEm->Routine_1 == 0) {
                if (pEm->anim.b[1] < 60 && (pEm->anim.b[1] & 1)) {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x7D0), 0, &pP_ptr->Workm, NULL);
                    Sv0.x = 0;
                    Sv0.y = -600;
                    Sv0.z = 0;
                    pP_ptr = pEm->pSin_parts_ptr;
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x7D0), pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                }
            } else {
                if (pEm->anim.b[1] < 60 && (pEm->anim.b[1] & 1)) {
                    pP_ptr = &pEm->pSin_parts_ptr[1];
                    Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0xFA0), pEm->Cdir.y, &pP_ptr->Workm, NULL);
                }
            }
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 2;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            break;
    }
}

/* Em34_pldm00 for a player who dies of it: at frame 30 seven parts of their body are tinted, then they are thrown
   and stay down. */
void Em34_pldie01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x01000700;
            pEm->Routine_2 = 1;
            G.Status_flg |= STATUS_NO_MENU;
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Snd_se_stad(0x04010001, &pEm->M.t);
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
            rumble_add_motor1(30, 120, 5);
        case 1:
            pEm->M.t.x += (pEm->Base_pos_x - pEm->M.t.x) >> 1;
            pEm->M.t.z += (pEm->Base_pos_z - pEm->M.t.z) >> 1;
            Goto01(pEm, pEm->Timer1, 0x100);
            Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[1] == 8) {
                pEm->Routine_2 = 2;
                pEm->Cdir.y = pEm->Timer1;
                Snd_se_stad(0x04010001, &pEm->M.t);
            }
            break;
        case 2:
            G.Player.Cdir.y += 0x800;
            Null_pos_set(pEm, Kan, Seq, 0);
            G.Player.Cdir.y -= 0x800;
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 3;
            }
            if (pEm->anim.b[1] == 30) {
                Snd_se_stad(0x04000001, &pEm->M.t);
                pP_ptr = pEm->pSin_parts_ptr;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr = &pEm->pSin_parts_ptr[1];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                pP_ptr = &pEm->pSin_parts_ptr[2];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                pP_ptr = &pEm->pSin_parts_ptr[5];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                pP_ptr = &pEm->pSin_parts_ptr[8];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                pP_ptr = &pEm->pSin_parts_ptr[9];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
                pP_ptr = &pEm->pSin_parts_ptr[12];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x30;
                pP_ptr->Free.color.Color2 = 0x202020;
            }
            break;
        case 3:
            pEm->anim.w = 0x02000000;
            pEm->Routine_2 = 4;
            pEm->Cdir.y += 100;
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        case 4:
            if (pEm->anim.b[1] < 10) {
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0x100 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 2 + 0x830), pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            }
            if (pEm->anim.b[1] == 3) {
                Snd_se_stad(0x04020001, &pEm->M.t);
            }
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                Snd_se_walk(2, 0, pEm);
                rumble_add_motor0(3, 0);
                rumble_add_motor1(6, 250, 0);
            }
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0x800);
            if (pEm->anim.b[1] == 35) {
                pEm->Routine_2 = 5;
                pEm->anim.w = 0x02550F00;
                rumble_add_motor0(5, 0);
                rumble_add_motor1(5, 120, 0);
                rumble_add_motor1_ramp(60, 250, 0, 5);
            }
            break;
        case 5:
            pEm->Routine_2 += Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            break;
        case 6:
            break;
    }
}

/* The way to turn along a wall: Ck is the wall's direction bit, the result that wall's heading or the
   opposite one, whichever is the nearer to pEm's facing. (Written plainly, Ck = r = (~(s16) Ck & 1) << 10
   and one test: 3 instructions differ.) */
s32 Em34_kabe_dir(ENEMY_WORK *pEm, s32 Ck) {
    s32 r;
    s32 hi;

    Ck = (s16) Ck;
    Ck = ~Ck;
    Ck &= 1;
    Ck <<= 10;
    r = Ck;
    Ck -= (u16) pEm->Cdir.y;
    Ck += 0x400;
    Ck &= 0xFFF;
    Ck = (u32) Ck < 0x800;
    hi = r | 0x800;
    if (Ck == 0) {
        Ck = hi;
        return Ck;
    }
    return r;
}

/* The matrix of the right hand (part 18) in pM, built down from the body as it stands now. */
void Em34_hand_right(ENEMY_WORK *pEm, MATRIX *pM) {
    PARTS_W *pP_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    pP_ptr = pEm->pSin_parts_ptr;
    CompM(&pEm->M, &pP_ptr[0].M, pM);
    CompM(pM, &pP_ptr[9].M, pM);
    CompM(pM, &pP_ptr[10].M, pM);
    CompM(pM, &pP_ptr[15].M, pM);
    CompM(pM, &pP_ptr[16].M, pM);
    CompM(pM, &pP_ptr[17].M, pM);
    CompM(pM, &pP_ptr[18].M, pM);
}

/* The matrix of the left hand (part 13) in pM, built down from the body as it stands now. */
void Em34_hand_left(ENEMY_WORK *pEm, MATRIX *pM) {
    PARTS_W *pP_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    pP_ptr = pEm->pSin_parts_ptr;
    CompM(&pEm->M, &pP_ptr[0].M, pM);
    CompM(pM, &pP_ptr[9].M, pM);
    CompM(pM, &pP_ptr[10].M, pM);
    CompM(pM, &pP_ptr[11].M, pM);
    CompM(pM, &pP_ptr[12].M, pM);
    CompM(pM, &pP_ptr[13].M, pM);
}

/* Moves the body so that the end of an arm (Foot_no 0 right, else left) stays where it was, or with Mode set gives
   Spd.v.x the distance it slid. */
void Foot_set_Em34(ENEMY_WORK *pEm, u32 Mode, u32 Foot_no) {
    MATRIX M;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    s32 x;
    s32 z;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, &M);
    CompM(&M, &pP_ptr[9].M, &M);
    CompM(&M, &pP_ptr[10].M, &M);
    if (Foot_no == 0) {
        pP_ptr = &pP_ptr[19];
        CompM(&M, &pP_ptr[-4].M, &M);
    } else {
        pP_ptr = &pP_ptr[14];
    }
    CompM(&M, &pP_ptr[-3].M, &M);
    CompM(&M, &pP_ptr[-2].M, &M);
    CompM(&M, &pP_ptr[-1].M, &M);
    CompM(&M, &pP_ptr->M, &M);
    if (Mode == 0) {
        pEm->M.t.x -= M.t.x - pP_ptr->Workm.t.x;
        pEm->M.t.z -= M.t.z - pP_ptr->Workm.t.z;
    } else {
        x = M.t.x - pP_ptr->Workm.t.x;
        z = M.t.z - pP_ptr->Workm.t.z;
        pEm->Spd.v.x = SquareRoot0(x * x + z * z);
    }
}

/* Runs the mouth's motion (Kuchi_r0) of the second shape and rebuilds the part from its key weights. */
void Em34_kuchi_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    if (pEm->Type & EM34_TYPE_SHAPE_2) {
        Em34_kuchi_move_tbl[pEm->Free.em34.Kuchi_r0](pEm, pP_ptr);
        Sa_parts_allmv(pEm, pP_ptr);
    }
}

/* The mouth at rest: keys 6, 4 and 5 swell and sink one after the other in Em34_iki's breath. */
void Em34_kuchi_mv0(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em34.Kuchi_r1) {
        case 0:
            pEm->Free.em34.Iki = 0;
            pEm->Free.em34.Kuchi_r1 = 1;
            pEm->Free.em34.Kuchi_t0 = 120;
        case 1:
            if (pEm->Free.em34.Iki == 63) {
                pEm->Free.em34.Kuchi_r1 = 2;
            }
            pP_ptr->pSa_dat_head[4].weight >>= 1;
            pP_ptr->pSa_dat_head[5].weight >>= 1;
            pP_ptr->pSa_dat_head[6].weight = Em34_iki[pEm->Free.em34.Iki] * 16;
            break;
        case 2:
            if (pEm->Free.em34.Iki == 63) {
                pEm->Free.em34.Kuchi_r1 = 3;
            }
            pP_ptr->pSa_dat_head[4].weight = Em34_iki[pEm->Free.em34.Iki] * 16;
            break;
        case 3:
            if (pEm->Free.em34.Iki == 63) {
                pEm->Free.em34.Kuchi_r1 = 1;
            }
            pP_ptr->pSa_dat_head[5].weight = Em34_iki[pEm->Free.em34.Iki] * 16;
            break;
    }
    pEm->Free.em34.Iki = (pEm->Free.em34.Iki + 1) & 63;
}

/* Opens the mouth through key 4 to key 5, sways it ten times between keys 5 and 6, then lets it close. */
void Em34_kuchi_mv1(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv; // never used

    switch (pEm->Free.em34.Kuchi_r1) {
        case 0:
            pEm->Free.em34.Kuchi_r1 = 1;
            pEm->Free.em34.Kuchi_t0 = 0;
        case 1:
            pP_ptr->pSa_dat_head[4].weight += pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[5].weight += pEm->Free.em34.Kuchi_t0 / 4;
            pEm->Free.em34.Kuchi_t0 += 4;
            pP_ptr->pSa_dat_head[6].weight >>= 1;
            if (pP_ptr->pSa_dat_head[5].weight > 0x400) {
                pP_ptr->pSa_dat_head[5].weight = 0x400;
            }
            if (pP_ptr->pSa_dat_head[4].weight > 0xC00) {
                pP_ptr->pSa_dat_head[4].weight = 0xC00;
                pEm->Free.em34.Kuchi_r1 = 2;
            }
            break;
        case 2:
            pP_ptr->pSa_dat_head[4].weight -= pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[5].weight += pEm->Free.em34.Kuchi_t0;
            pEm->Free.em34.Kuchi_t0 += 8;
            if (pP_ptr->pSa_dat_head[5].weight > 0x1000) {
                pP_ptr->pSa_dat_head[5].weight = 0x1000;
                pEm->Free.em34.Kuchi_r1 = 3;
                pEm->Free.em34.Kuchi_t0 = 0;
                pEm->Free.em34.Kuchi_t2 = 10;
                pEm->Free.em34.Kuchi_t1 = Rnd() * 2 + 0x400 + Rnd()
                                             + Rnd();
            }
            break;
        case 3:
            pP_ptr->pSa_dat_head[4].weight >>= 1;
            pP_ptr->pSa_dat_head[5].weight -= pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[6].weight += pEm->Free.em34.Kuchi_t0;
            if ((pEm->Free.em34.Kuchi_t0 += 0x20) > 0x100) {
                pEm->Free.em34.Kuchi_t0 = 0x100;
            }
            if (pP_ptr->pSa_dat_head[6].weight > pEm->Free.em34.Kuchi_t1) {
                pP_ptr->pSa_dat_head[6].weight = pEm->Free.em34.Kuchi_t1;
                pP_ptr->pSa_dat_head[5].weight = 0x1000 - pEm->Free.em34.Kuchi_t1;
                pEm->Free.em34.Kuchi_r1 = 4;
                pEm->Free.em34.Kuchi_t0 = 0;
                pEm->Free.em34.Kuchi_t1 -= Rnd() + 0x264;
                if ((s8) --pEm->Free.em34.Kuchi_t2 == -1) {
                    pEm->Free.em34.Kuchi_r1 = 5;
                }
            }
            break;
        case 4:
            pP_ptr->pSa_dat_head[5].weight += pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[6].weight -= pEm->Free.em34.Kuchi_t0;
            if ((pEm->Free.em34.Kuchi_t0 += 8) > 0x40) {
                pEm->Free.em34.Kuchi_t0 = 0x40;
            }
            if (pP_ptr->pSa_dat_head[6].weight < pEm->Free.em34.Kuchi_t1) {
                pP_ptr->pSa_dat_head[5].weight = 0x1000 - pEm->Free.em34.Kuchi_t1;
                pP_ptr->pSa_dat_head[6].weight = pEm->Free.em34.Kuchi_t1;
                pEm->Free.em34.Kuchi_r1 = 3;
                pEm->Free.em34.Kuchi_t0 = 0;
                pEm->Free.em34.Kuchi_t1 += Rnd() + 0x2C8;
            }
            break;
        case 5:
            pP_ptr->pSa_dat_head[5].weight -= 0x20;
            pP_ptr->pSa_dat_head[6].weight -= 0x20;
            if (pP_ptr->pSa_dat_head[6].weight < 0) {
                pP_ptr->pSa_dat_head[6].weight = 0;
            }
            if (pP_ptr->pSa_dat_head[5].weight < 0) {
                pP_ptr->pSa_dat_head[5].weight = 0;
            }
            if (pP_ptr->pSa_dat_head[5].weight == 0 && pP_ptr->pSa_dat_head[6].weight == 0) {
                pEm->Free.em34.Kuchi_r0 = 0;
                pEm->Free.em34.Kuchi_r1 = 0;
            }
            break;
    }
}

/* Opens the mouth slowly on key 5 or 6 (Kuchi_no) up to a random weight, then Em34_kuchi_mv6 sways it. */
void Em34_kuchi_mv2(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv; // never used

    switch (pEm->Free.em34.Kuchi_r1) {
    case 0:
        pEm->Free.em34.Kuchi_r1 = 1;
        pEm->Free.em34.Kuchi_t0 = 0;
        pEm->Free.em34.Kuchi_no = ((Rnd() >> (Rnd() & 3)) & 1) + 5;
        pEm->Free.em34.Kuchi_no1 = 11 - pEm->Free.em34.Kuchi_no;
        pEm->Free.em34.Kuchi_t1 = Em34_kuchi_mv2_tbl[Rnd() & 0x1F] + 0x800;
    case 1:
        pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight += pEm->Free.em34.Kuchi_t0;
        pEm->Free.em34.Kuchi_t0++;
        pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight += pEm->Free.em34.Kuchi_t0 / 3;
        if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight > 0x1000 - pEm->Free.em34.Kuchi_t1) {
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight = 0x1000 - pEm->Free.em34.Kuchi_t1;
        }
        pP_ptr->pSa_dat_head[4].weight >>= 1;
        if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight > pEm->Free.em34.Kuchi_t1) {
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight = pEm->Free.em34.Kuchi_t1;
            pEm->Free.em34.Kuchi_r0 = 6;
            pEm->Free.em34.Kuchi_r1 = 0;
        }
        break;
    }
}

/* Mouth snap back: undoes Em34_kuchi_mv2 and mv4 in a step that starts at 8 and doubles, to -0x338 and 0,
   then lets the first weight up to 0 */
void Em34_kuchi_mv3(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv; // never used

    switch (pEm->Free.em34.Kuchi_r1) {
        case 0:
            pEm->Free.em34.Kuchi_r1 = 1;
            pEm->Free.em34.Kuchi_t0 = 8;
        case 1:
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight -= pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight -= pEm->Free.em34.Kuchi_t0;
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight < 0) {
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight = 0;
            }
            pEm->Free.em34.Kuchi_t0 *= 2;
            pP_ptr->pSa_dat_head[4].weight >>= 1;
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight < -0x338) {
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight = -0x338;
            }
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight == -0x338 &&
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight == 0) {
                pEm->Free.em34.Kuchi_r1 = 2;
                pEm->Free.em34.Kuchi_t0 = 0;
            }
            break;
        case 2:
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight += pEm->Free.em34.Kuchi_t0;
            pEm->Free.em34.Kuchi_t0++;
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight > 0) {
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight = 0;
                pEm->Free.em34.Kuchi_r1 = 3;
            }
            break;
        case 3:
            pEm->Free.em34.Kuchi_r0 = 0;
            pEm->Free.em34.Kuchi_r1 = 0;
            break;
    }
}

/* Em34_kuchi_mv2 eight times as fast. */
void Em34_kuchi_mv4(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv; // never used

    switch (pEm->Free.em34.Kuchi_r1) {
    case 0:
        pEm->Free.em34.Kuchi_r1 = 1;
        pEm->Free.em34.Kuchi_t0 = 0;
        pEm->Free.em34.Kuchi_no = ((Rnd() >> (Rnd() & 3)) & 1) + 5;
        pEm->Free.em34.Kuchi_no1 = 11 - pEm->Free.em34.Kuchi_no;
        pEm->Free.em34.Kuchi_t1 = Em34_kuchi_mv2_tbl[Rnd() & 0x1F] + 0x800;
    case 1:
        pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight += pEm->Free.em34.Kuchi_t0;
        pEm->Free.em34.Kuchi_t0 += 8;
        pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight += pEm->Free.em34.Kuchi_t0 / 3;
        if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight > 0x1000 - pEm->Free.em34.Kuchi_t1) {
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight = 0x1000 - pEm->Free.em34.Kuchi_t1;
        }
        pP_ptr->pSa_dat_head[4].weight >>= 1;
        if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight > pEm->Free.em34.Kuchi_t1) {
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight = pEm->Free.em34.Kuchi_t1;
            pEm->Free.em34.Kuchi_r0 = 6;
            pEm->Free.em34.Kuchi_r1 = 0;
        }
        break;
    }
}

/* Closes the mouth faster and faster until both of its keys are at 0, then rests (0). */
void Em34_kuchi_mv5(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv; // never used

    switch (pEm->Free.em34.Kuchi_r1) {
        case 0:
            pEm->Free.em34.Kuchi_r1 = 1;
            pEm->Free.em34.Kuchi_t0 = 0;
        case 1:
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight -= pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight -= pEm->Free.em34.Kuchi_t0;
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight < 0) {
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight = 0;
            }
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight < 0) {
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight = 0;
            }
            pEm->Free.em34.Kuchi_t0 += 2;
            pP_ptr->pSa_dat_head[4].weight >>= 1;
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight == 0 &&
                pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight == 0) {
                pEm->Free.em34.Kuchi_r0 = 0;
                pEm->Free.em34.Kuchi_r1 = 0;
            }
            break;
    }
}

/* Sways two of the mouth's poses against each other: state 1 pushes one way until they pass Kuchi_t1, then the
   speed Kuchi_t0 runs down and state 2 pushes back; each turn picks a new Kuchi_t1 at random. */
void Em34_kuchi_mv6(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {

    switch (pEm->Free.em34.Kuchi_r1) {
        case 0:
            pEm->Free.em34.Iki = 0;
            pEm->Free.em34.Kuchi_r1 = 1;
            pEm->Free.em34.Kuchi_t0 = 0;
            pEm->Free.em34.Kuchi_t2 = 120;
            pEm->Free.em34.Kuchi_t1 = (Rnd() >> 1) + 0x80;
            pEm->Free.em34.Kuchi_t3 = 0;
        case 1:
            pP_ptr->pSa_dat_head[4].weight >>= 1;
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight -= pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight += pEm->Free.em34.Kuchi_t0;
            if (pEm->Free.em34.Kuchi_t3 != 0) {
                pEm->Free.em34.Kuchi_t0 -= 8;
                if (pEm->Free.em34.Kuchi_t0 < 0) {
                    pEm->Free.em34.Kuchi_r1 = 2;
                    pEm->Free.em34.Kuchi_t0 = 0;
                    pEm->Free.em34.Kuchi_t1 =
                        pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight - 0x138 - (Rnd() >> 1);
                    pEm->Free.em34.Kuchi_t3 = 0;
                    break;
                }
            } else {
                pEm->Free.em34.Kuchi_t0 += 4;
                if (pEm->Free.em34.Kuchi_t0 > 0x100) {
                    pEm->Free.em34.Kuchi_t0 = 0x100;
                }
            }
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight > pEm->Free.em34.Kuchi_t1) {
                if (pEm->Free.em34.Kuchi_t3 == 0) {
                    pEm->Free.em34.Kuchi_t3 = 1;
                }
            }
            break;
        case 2:
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no].weight += pEm->Free.em34.Kuchi_t0;
            pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight -= pEm->Free.em34.Kuchi_t0;
            if (pEm->Free.em34.Kuchi_t3 != 0) {
                pEm->Free.em34.Kuchi_t0 -= 4;
                if (pEm->Free.em34.Kuchi_t0 < 0) {
                    pEm->Free.em34.Kuchi_r1 = 1;
                    pEm->Free.em34.Kuchi_t0 = 0;
                    pEm->Free.em34.Kuchi_t1 =
                        pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight + 0x178 + (Rnd() >> 1);
                    pEm->Free.em34.Kuchi_t3 = 0;
                    break;
                }
            } else {
                pEm->Free.em34.Kuchi_t0 += 2;
                if (pEm->Free.em34.Kuchi_t0 > 0x100) {
                    pEm->Free.em34.Kuchi_t0 = 0x100;
                }
            }
            if (pP_ptr->pSa_dat_head[pEm->Free.em34.Kuchi_no1].weight < pEm->Free.em34.Kuchi_t1) {
                if (pEm->Free.em34.Kuchi_t3 == 0) {
                    pEm->Free.em34.Kuchi_t3 = 1;
                }
            }
            break;
    }
    pEm->Free.em34.Iki = (pEm->Free.em34.Iki + 1) & 0x3F;
}

/* Turns the head (part 26): the yaw towards the player from Rot_neck_em_n, folded to +-0x800, and with the mouth out
   (EM34_TYPE_SHAPE_2) a z turn from the mouth's pose weights and Em34_m03_sabun, kept in -0x2C8 to 0. */
void Em34_kubi(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    s16 Dir;
    s32 i;
    s32 Tmp;
    PARTS_W *pP_ptr;
    s32 Ck;

    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    Rot_neck_em_n(pEm, pEm->Cdir.y, &Dir);
    Dir &= 0xFFF;
    if (Dir > 0x800) {
        Dir -= 0xFFF;
    }
    i = 0;
    Tmp = 0;
    if (pEm->Type & EM34_TYPE_SHAPE_2) {
        pP_ptr = &pEm->pSin_parts_ptr[10];
        do {
            Ck = pP_ptr->pSa_dat_head[i + 3].weight;
            Tmp += ((Em34_m03_sabun[i] << 4) * Ck) >> 16;
        } while (++i < 4);
        if (Tmp < -0x2C8) {
            Tmp = -0x2C8;
        }
        if (Tmp > 0) {
            Tmp = 0;
        }
    }
    pP_ptr = &pEm->pSin_parts_ptr[26];
    Sv.x = pP_ptr->Cdir.x;
    Sv.y = pP_ptr->Cdir.y + Dir;
    Sv.z = pP_ptr->Cdir.z + Tmp;
    RotMatrix(&Sv, &pP_ptr->M);
}

/* Sets the object's Spd to pSpd turned by Dir. */
void Em34_dir_spd(ENEMY_WORK *pEm, s16 Dir, SVECTOR *pSpd) {
    SVECTOR S_dir;
    MATRIX M;

    S_dir.y = Dir;
    S_dir.x = 0;
    S_dir.z = 0;
    RotMatrix(&S_dir, &M);
    ApplyMatrixSV(&M, pSpd, &pEm->Spd.v);
}

/* Sets up the joint of part 26 from Mem_top on; returns where it ends. */
s32 Em34_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    return Jh_set(pEm, &pEm->pSin_parts_ptr[26], Em34_jh0_head, Mem_top);
}

/* Moves the skin over part 26's joint, then draws it. */
void Em34_Jh_move(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[26];

    MulJh(pEm, pP_ptr, Em34_jh0_head);
    Jh_sort(pEm, pP_ptr);
}

/* Sets where eye No is to look: D_x goes to Tate_d, down the texture, and D_y to Yoko_d, across it. */
void Em34_core_set_dest(u8 No, s16 D_x, s16 D_y) {
    MEDAMA *pMe = &Em34_Me[No];

    pMe->Tate_d = D_x;
    pMe->Yoko_d = D_y;
}

/* Em36_core_me_mv with a stop at the limits: a position on its target at or past a limit
   loses its speed and direction. */
void Em34_core_me_mv(ENEMY_WORK *pEm, u8 No) {
    MEDAMA *pMe = &Em34_Me[No];
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[pMe->Parts_no];
    s16 Tmp_t = pMe->Tate_a;
    s16 Tmp_y = pMe->Yoko_a;

    if (pMe->Tate > pMe->Tate_d) {
        pMe->Tate_a = -1;
    }
    if (pMe->Tate < pMe->Tate_d) {
        pMe->Tate_a = 1;
    }
    if (pMe->Yoko > pMe->Yoko_d) {
        pMe->Yoko_a = -1;
    }
    if (pMe->Yoko < pMe->Yoko_d) {
        pMe->Yoko_a = 1;
    }
    if (-pMe->Tate_a == Tmp_t) {
        pMe->Tate_mv = pMe->Tate_mv * 2 / 3;
    }
    if (-pMe->Yoko_a == Tmp_y) {
        pMe->Yoko_mv = pMe->Yoko_mv * 2 / 3;
    }
    if (pMe->Tate == pMe->Tate_d && abs_s32(pMe->Tate_mv) < 3) {
        pMe->Tate = pMe->Tate_d;
        pMe->Tate_a = 0;
        pMe->Tate_mv = 0;
    }
    if (pMe->Yoko == pMe->Yoko_d && abs_s32(pMe->Yoko_mv) < 3) {
        pMe->Yoko = pMe->Yoko_d;
        pMe->Yoko_a = 0;
        pMe->Yoko_mv = 0;
    }
    if (pMe->Tate == pMe->Tate_d && (pMe->Tate >= pMe->T_max || pMe->Tate <= pMe->T_min)) {
        pMe->Tate_mv = 0;
        pMe->Tate_a = 0;
    }
    if (pMe->Yoko == pMe->Yoko_d && (pMe->Yoko >= pMe->Y_max || pMe->Yoko <= pMe->Y_min)) {
        pMe->Yoko_mv = 0;
        pMe->Yoko_a = 0;
    }
    pMe->Tate_mv += pMe->Tate_a;
    pMe->Yoko_mv += pMe->Yoko_a;
    Tmp_t = pMe->Tate;
    Tmp_y = pMe->Yoko;
    pMe->Tate += pMe->Tate_mv;
    pMe->Yoko += pMe->Yoko_mv;
    if (pMe->Tate > pMe->T_max) {
        pMe->Tate = pMe->T_max;
    }
    if (pMe->Tate < pMe->T_min) {
        pMe->Tate = pMe->T_min;
    }
    if (pMe->Yoko > pMe->Y_max) {
        pMe->Yoko = pMe->Y_max;
    }
    if (pMe->Yoko < pMe->Y_min) {
        pMe->Yoko = pMe->Y_min;
    }
    Tmp_t = pMe->Tate - Tmp_t;
    Tmp_y = pMe->Yoko - Tmp_y;
    part_scroll_texcoords(pP_ptr, Tmp_y, Tmp_t, gEyeTexColumn);
}

/* A spot L away from the player, facing pEm: tested against the walls when Flg asks, then the
   nine offsets of Em34_hosei_pos until one is free. Its x, z go to pSv, its distance back. */
s32 Em34_pl_pos(ENEMY_WORK *pEm, SVECTOR *pSv, u32 L, u16 Flg) {
    SVECTOR Sv0;
    MATRIX M;
    Vec3i Tv;
    s16 i;
    u32 X;
    u32 Z;

    Sv0.y = Direction_ck(G.Player.M.t.x, G.Player.M.t.z, pEm->M.t.x, pEm->M.t.z);
    Sv0.x = 0;
    Sv0.z = 0;
    RotMatrix(&Sv0, &M);
    Sv0.x = L;
    Sv0.y = 0;
    ApplyMatrix(&M, &Sv0, &Tv);
    Tv.x += G.Player.M.t.x;
    Tv.z += G.Player.M.t.z;
    if (Flg != 0 && Sca_ck_hit(&Tv, 0x578, 1, SCA_ID_NO_PUSH | SCA_ID_STOPS_ENEMIES) != 0) {
        for (i = 0; i < 9; i++) {
            Tv.x = G.Player.M.t.x + Em34_hosei_pos[i][0];
            Tv.z = G.Player.M.t.z + Em34_hosei_pos[i][1];
            if (Sca_ck_hit(&Tv, 0x578, 1, SCA_ID_NO_PUSH | SCA_ID_STOPS_ENEMIES) == 0) {
                break;
            }
        }
    }
    X = Tv.x - pEm->M.t.x;
    Z = Tv.z - pEm->M.t.z;
    pSv->x = Tv.x;
    pSv->z = Tv.z;
    return SquareRoot0(X * X + Z * Z);
}

/* Every frame: lists in Em34_uppos_no the places of Em34_mv10_pos, four on each side of the room, that it now
   faces, and keeps the place of Em34_mv10_downpos nearest the player. */
void Em34_pos_set(ENEMY_WORK *pEm) {
    u32 LL = 0x7FFFFFFF;
    u8 Area_no;
    u8 i;
    u8 j;
    u8 k;
    u32 L;
    u32 X;
    u32 Z;

    Area_no = (Rnd() >> (Rnd() & 3)) & 1;
    if (pEm->M.t.x < -15000) {
        Area_no = 0;
    }
    if (pEm->M.t.x > -11800) {
        Area_no = 1;
    }
    i = 0;
    k = Area_no * 4;
    j = 0;
    Em34_uppos = 0;
    if (pEm->Free.em34.Etc_flg & EM34_ETC_ON_HIGH_FLOOR) {
        k = (~Area_no & 1) * 4;
    }
    do {
        if (Goto00_ck(pEm, Em34_mv10_pos[k + i][0], Em34_mv10_pos[k + i][1], 0x270) == 0) {
            Em34_uppos++;
            Em34_uppos_no[j] = k + i;
            j++;
        }
    } while (++i < 4);
    i = 0;
    k = Area_no * 8;
    Em34_pl_downpos_no = 0;
    do {
        X = G.Player.M.t.x - Em34_mv10_downpos[k + i][0];
        Z = G.Player.M.t.z - Em34_mv10_downpos[k + i][1];
        L = SquareRoot0(X * X + Z * Z);
        if (L < LL) {
            Em34_pl_downpos_no = k + i;
            LL = L;
        }
    } while (++i < 8);
}
