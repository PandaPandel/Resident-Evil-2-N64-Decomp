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
#include "em36.h"
#include "em_life.h"

void Em36_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_mv00_br(ENEMY_WORK *pEm);
void Em36_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_mv01_br(ENEMY_WORK *pEm);
void Em36_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_mv02_br(ENEMY_WORK *pEm);
void Em36_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_mv03_br(ENEMY_WORK *pEm);
void Em36_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_mv04_br(ENEMY_WORK *pEm);
void Em36_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em36_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_K_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_K_mv04(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void em36_pose_death_thrash(ENEMY_WORK *pEm, PARTS_W *part);

ObjMoveFunc Em36_routine_0[] = {
    Em36_Init,
    Em36_Move,
    Em36_Damage,
    Em36_Die,
    Em36_Scenario,
    NULL,
    NULL,
    Em36_Dead,
};

u8 Em36_Me3_0[] = {
    9, 3, 4, 0x7A, 0x7B, 0x85, 0x96, 0xC2, 0xC9, 0xCD, 0, 0,
};

u8 Em36_Me4_0[] = {
    2, 0xDA, 0xDB, 0,
};

u8 Em36_Me3_1[] = {
    8, 0, 1, 2, 0x3B, 0x3C, 0x61, 0xBD, 0xBE, 0, 0, 0,
};

u8 Em36_Me4_1[] = {
    4, 0x27, 0x35, 0x5B, 0x5C, 0, 0, 0,
};

MEDAMA Em36_Me[] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_0, Em36_Me4_0, 2, 8, -8, 8, -8, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_1, Em36_Me4_1, 2, 8, -8, 8, -8, { 0, 0, 0 } },
};

ObjMoveFunc Em36_Move_type[] = {
    Em36_Move_type00,
};

ObjFunc Em36_mv_br_type00[] = {
    Em36_mv00_br,
    Em36_mv01_br,
    Em36_mv02_br,
    Em36_mv03_br,
    Em36_mv04_br,
};

ObjMoveFunc Em36_mv_type00[] = {
    Em36_mv00,
    Em36_mv01,
    Em36_mv02,
    Em36_mv03,
    Em36_mv04,
};

s32 gEm36TentacleMoves[][2] = {
    { 769, 769 },
    { 3329, 3329 },
    { 769, 769 },
    { 3329, 769 },
    { 3329, 769 },
    { 3329, 3329 },
    { 3329, 3329 },
    { 769, 3329 },
};

u8 Em36_Dm_cnt[] = {
    5, 5, 5, 5, 0xE, 0x14, 0xE, 0x14, 0xE, 0xE, 0xE, 5, 5, 0x14, 1, 1,
    0x14, 1, 0, 0,
};

s16 gEm36DieEffectPath[][4] = {
    { 1903, -1046, -2310, 0 },
    { 1703, -2646, -750, 0 },
    { 2393, -546, 1410, 0 },
    { 1443, -2266, 1410, 0 },
};

ObjMoveFunc Pldamage_Em36_tbl[] = {
    Em36_pldm00,
};

ObjMoveFunc Pldie_Em36_tbl[] = {
    Em36_pldie00,
};

JH_TBL G5a_jh0_tbl[] = {
    { 0x2B, 0x1000 },
    { 0x2C, 0x1000 },
    { 0xA1, 0x1000 },
    { 0xB7, 0x1000 },
    { 0x9D, 0x1000 },
    { 0x9E, 0x1000 },
    { 0x9F, 0x1000 },
    { 0xB4, 0x1000 },
    { 0xB2, 0x1000 },
    { 0xB3, 0x1000 },
    { 0xB1, 0x1000 },
    { 0xB0, 0x1000 },
    { 0xAF, 0x1000 },
    { 0x7A, 0x1000 },
    { 0x7B, 0x1000 },
    { 0x7C, 0x1000 },
    { 0xB5, 0x1000 },
    { 0x7D, 0x1000 },
    { 0xB6, 0x1000 },
    { 0x8E, 0x1000 },
    { 0x8D, 0x1000 },
    { 0x8C, 0x1000 },
    { 0xBF, 0x1000 },
    { 0xBB, 0x1000 },
    { 0xBA, 0x1000 },
    { 0xBD, 0x1000 },
    { 0xBE, 0x1000 },
    { 0xBC, 0x1000 },
    { 0xB8, 0x1000 },
    { 0xB9, 0x1000 },
    { 0x79, 0xD56 },
    { 0x9C, 0xD56 },
    { 0x2A, 0xD56 },
    { 0xAE, 0xD56 },
    { 0x8B, 0xD56 },
    { 0x78, 0xAAA },
    { 0x9B, 0xAAA },
    { 0x29, 0xAAA },
    { 0xAD, 0xAAA },
    { 0x8A, 0xAAA },
    { 0x55, 0x800 },
    { 0x77, 0x800 },
    { 0x9A, 0x800 },
    { 0x28, 0x800 },
    { 0xAC, 0x800 },
    { 0x89, 0x800 },
    { 0x67, 0x800 },
    { 0x54, 0x556 },
    { 0x76, 0x556 },
    { 0x99, 0x556 },
    { 0x27, 0x556 },
    { 0xAB, 0x556 },
    { 0x88, 0x556 },
    { 0x66, 0x556 },
    { 0xC4, 0x402 },
    { 0xC3, 0x402 },
    { 0xC2, 0x402 },
    { 0x53, 0x2AA },
    { 0x75, 0x2AA },
    { 0x98, 0x2AA },
    { 0x26, 0x2AA },
    { 0xAA, 0x2AA },
    { 0x87, 0x2AA },
    { 0x65, 0x2AA },
    { 0, 0 },
    { 1, 0 },
    { 2, 0 },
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
    { 0xE, 0 },
    { 0xF, 0 },
    { 0x10, 0 },
    { 0x11, 0 },
    { 0x12, 0 },
    { 0x13, 0 },
    { 0x14, 0 },
    { 0x15, 0 },
    { 0x16, 0 },
    { 0x17, 0 },
    { 0x18, 0 },
    { 0x19, 0 },
    { 0x1A, 0 },
    { 0x1B, 0 },
    { 0x1C, 0 },
    { 0x1D, 0 },
    { 0x1E, 0 },
    { 0x1F, 0 },
    { 0x20, 0 },
    { 0x21, 0 },
    { 0x22, 0 },
    { 0x23, 0 },
    { 0x24, 0 },
    { 0x25, 0 },
    { 0x2D, 0 },
    { 0x2E, 0 },
    { 0x2F, 0 },
    { 0x30, 0 },
    { 0x31, 0 },
    { 0x32, 0 },
    { 0x33, 0 },
    { 0x34, 0 },
    { 0x35, 0 },
    { 0x36, 0 },
    { 0x37, 0 },
    { 0x38, 0 },
    { 0x39, 0 },
    { 0x3A, 0 },
    { 0x3B, 0 },
    { 0x3C, 0 },
    { 0x3D, 0 },
    { 0x3E, 0 },
    { 0x3F, 0 },
    { 0x40, 0 },
    { 0x41, 0 },
    { 0x42, 0 },
    { 0x43, 0 },
    { 0x44, 0 },
    { 0x45, 0 },
    { 0x46, 0 },
    { 0x47, 0 },
    { 0x48, 0 },
    { 0x49, 0 },
    { 0x4A, 0 },
    { 0x4B, 0 },
    { 0x4C, 0 },
    { 0x4D, 0 },
    { 0x4E, 0 },
    { 0x4F, 0 },
    { 0x50, 0 },
    { 0x51, 0 },
    { 0x52, 0 },
    { 0x5C, 0 },
    { 0x5D, 0 },
    { 0x5E, 0 },
    { 0x5F, 0 },
    { 0x60, 0 },
    { 0x61, 0 },
    { 0x62, 0 },
    { 0x63, 0 },
    { 0x64, 0 },
    { 0x6D, 0 },
    { 0x6E, 0 },
    { 0x6F, 0 },
    { 0x70, 0 },
    { 0x71, 0 },
    { 0x72, 0 },
    { 0x73, 0 },
    { 0x74, 0 },
    { 0x7E, 0 },
    { 0x7F, 0 },
    { 0x80, 0 },
    { 0x81, 0 },
    { 0x82, 0 },
    { 0x83, 0 },
    { 0x84, 0 },
    { 0x85, 0 },
    { 0x86, 0 },
    { 0x8F, 0 },
    { 0x90, 0 },
    { 0x91, 0 },
    { 0x92, 0 },
    { 0x93, 0 },
    { 0x94, 0 },
    { 0x95, 0 },
    { 0x96, 0 },
    { 0x97, 0 },
    { 0xA0, 0 },
    { 0xA2, 0 },
    { 0xA3, 0 },
    { 0xA4, 0 },
    { 0xA5, 0 },
    { 0xA6, 0 },
    { 0xA7, 0 },
    { 0xA8, 0 },
    { 0xA9, 0 },
    { 0xC5, 0 },
    { 0xC6, 0 },
};

JH_HEAD G5a_jh0_head[] = {
    { 1, 0, 0xBA, NULL, NULL, NULL, NULL, { -2146, -807, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
     G5a_jh0_tbl },
};

JH_TBL G5a_jh1_tbl[] = {
    { 0x56, 0 },
    { 0x57, 0 },
    { 0x58, 0 },
    { 0x59, 0 },
    { 0x5A, 0 },
    { 0x5B, 0 },
    { 0x68, 0 },
    { 0x69, 0 },
    { 0x6A, 0 },
    { 0x6B, 0 },
    { 0x6C, 0 },
    { 0xC1, 0 },
    { 0xC0, 0 },
};

JH_HEAD G5a_jh1_head[] = {
    { 1, 3, 0xD, NULL, NULL, NULL, NULL, { -2146, -807, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { -800, -500, 0, 0 },
     G5a_jh1_tbl },
};

s8 Em36_iki[0x40] = {
    12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96,
    97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85, 83, 80, 78,
    75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7,
    0, -6, -15, -11, -26, -30, -32, -34, -35, -35, -34, -31, -25, -20, -10, 0,
};

void (*Em37_K_tbl[])(ENEMY_WORK *, PARTS_W *) = {
    Em37_K_mv00,
    Em37_K_mv01,
    Em37_K_mv02,
    Em37_K_mv03,
    Em37_K_mv04,
    em36_pose_death_thrash,
};

s16 Em37_K_mv03_tbl[] = {
    -15, -30, -50, -70, -60, -30, 0, 31, 64, 99, 136, 175,
    215, 257, 301, 341, 384, 414, 440, 460, 467, 473, 478, 482,
    478, 490, 483, 497, 488, 503, 492, 506, 493, 508, 493, 509,
    494, 511, 496, 512, 497, 511, 497, 511, 496, 510, 495, 510,
    495, 509, 494, 508, 493, 507, 492, 506, 491, 505, 490, 504,
    489, 503, 488, 502, 487, 500, 485, 473, 461, 449, 437, 425,
    410, 400, 390, 380, 370, 358, 344, 330, 315, 300, 285, 270,
    256, 240, 222, 202, 183, 168, 150, 135, 110, 95, 80, 65,
    50, 38, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

s16 Em36_pos_y;

/* The object's frame: its timers, its routine, a new random target for each eye every 16 frames, the quake, the
   blood while it is dying, its sounds, the mouth, the turn of part 1 to the player, and the player's collision. */
void Em136(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    s16 Dir;
    PARTS_W *pP_ptr;

    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em36.Etc_flg & EM36_ETC_DM_DECAY) {
            if (--pEm->Free.em36.Dm_timer0 == 0xFF) {
                if (pEm->Free.em36.Dm_cnt != 0) {
                    pEm->Free.em36.Dm_cnt--;
                }
                pEm->Free.em36.Dm_timer0 = 0xF;
                if (pEm->Free.em36.Dm_cnt == 0) {
                    pEm->Free.em36.Etc_flg &= ~EM36_ETC_DM_DECAY;
                }
            }
        }
        Em36_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        if (pEm->Free.em36.Kuchi_at_timer != 0) {
            pEm->Free.em36.Kuchi_at_timer--;
        }
        if (!(pEm->Free.em36.Etc_flg & EM36_ETC_NO_RANDOM_LOOK)) {
            if (!(pEm->anim.b[1] & 0xF)) {
                Em36_core_set_dest(0, 7 - (Rnd() % 15),
                                     7 - (Rnd() % 15));
            }
            if ((pEm->anim.b[1] & 0xF) == 7) {
                Em36_core_set_dest(1, 7 - (Rnd() % 15),
                                     7 - (Rnd() % 15));
            }
        }
        Em36_core_me_mv(pEm, 0);
        Em36_core_me_mv(pEm, 1);
        Em36_mv_quake(pEm);
        Em36_die_wait(pEm);
        Em_seq_sound(pEm);
        Em37_K(pEm, &pEm->pSin_parts_ptr[2]);
        Dir = 0;
        pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir.y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800) {
            Dir -= 0xFFF;
        }
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->Cdir.y += Dir;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= Dir;
        Oba_set_ofs(pEm, &pEm->M.t);
        pEm->At_em_no = 0xFF;
        Oba_ck_hit(*G.pEnemy, pEm);
    }
}

/* Drawn after the parts (pTafter_func): the skin over its joints. */
void Em36_after(ENEMY_WORK *pEm) {
    G5a_Jh_move(pEm);
}

/* Sets its life (600, or 400 in an easy game, SYS_EASY), its two hit boxes, its shadow and joint tables, and
   places parts 2 to 6 by hand. */
void Em36_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    MATRIX M;
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = 600;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = 400;
    }
    pEm->D_life_u = -0x7E;
    pEm->D_life_c = -0x7E;
    pEm->D_life_d = -0x7E;
    pEm->Neck_flg = NECK_OFF;
    pEm->Neck_no = 1;
    pEm->Cdir.y = 0;
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->Free.neck.Add_dir_y = 8;
    pP_ptr->Free.neck.Add_dir_z = 8;
    pP_ptr->Free.neck.L_rot_y = 0xD4;
    pP_ptr->Free.neck.L_rot_z = 0xD4;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pEm->L_pl = 30000;
    pEm->Free.em36.R0 = 0;
    pEm->Free.em36.R1 = 0;
    pEm->Free.em36.R2 = 0;
    pEm->Free.em36.T0 = 0;
    pEm->Free.em36.T1 = 0;
    pEm->Free.em36.Q0_t = 0;
    pEm->Free.em36.Q1_t = 0;
    pEm->Free.em36.Q_timer = 0;
    pEm->Free.em36.Syoku_flg = 0;
    pEm->Free.em36.Kuchi_at_timer = 0;
    Em36_Me[0].Tate = 0;
    Em36_Me[0].Yoko = 0;
    Em36_Me[0].Tate_d = 0;
    Em36_Me[0].Yoko_d = 0;
    Em36_Me[0].Tate_mv = 0;
    Em36_Me[0].Yoko_mv = 0;
    Em36_Me[0].Tate_a = 0;
    Em36_Me[0].Yoko_a = 0;
    Em36_Me[1].Tate = 0;
    Em36_Me[1].Yoko = 0;
    Em36_Me[1].Tate_d = 0;
    Em36_Me[1].Yoko_d = 0;
    Em36_Me[1].Tate_mv = 0;
    Em36_Me[1].Yoko_mv = 0;
    Em36_Me[1].Tate_a = 0;
    Em36_Me[1].Yoko_a = 0;
    pEm->nOba = 2;
    pEm->Atd[0].Ofs_x = -2000;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 6000;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 6000;
    pEm->Atd[0].W = 6000;
    pEm->Atd[0].D = 6000;
    pEm->Atd[1].Ofs_x = 0x898;
    pEm->Atd[1].Ofs_y = -1500;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 1300;
    pEm->Atd[1].At_h = 1500;
    pEm->Atd[1].At_d = 1300;
    pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    pEm->Atd[1].W = 1300;
    pEm->Atd[1].D = 1300;
    pEm->Eff_at_r = 0x1644;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    pEm->anim.w = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    Joint_move(pEm, Kan, Seq, 0x100);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em136;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em136;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
    Kage_work_set(&pEm->pKage_work, 0, 0x0FA00FA0, 0, &pEm->pSin_parts_ptr->Workm.t);
    pEm->pSin_parts_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    if (G.pEnemy[3]->M.t.y == 0) {
        G.pFree_work = G5a_Jh_init(pEm, G.pFree_work);
    }
    pEm->pTafter_func = Em36_after;
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->block.prim_color = 0x808080FF;
    pEm->pSin_parts_ptr[1].block.prim_color = 0x808080FF;
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->block.prim_color = 0x808080FF;
    pO_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = PARTS_BE_ACTIVE;
    pP_ptr->M.t.x = 0x708;
    pP_ptr->M.t.y = 0x1194;
    pP_ptr->M.t.z = 0;
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->block.prim_color = 0x808080FF;
    pO_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = PARTS_BE_ACTIVE;
    pP_ptr->M.t.x = 800;
    pP_ptr->M.t.y = 500;
    pP_ptr->M.t.z = 0;
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->block.prim_color = 0x808080FF;
    pO_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->Be_flg = PARTS_BE_ACTIVE;
    pP_ptr->M.t.x = 0x6A2;
    pP_ptr->M.t.y = -0x576;
    pP_ptr->M.t.z = 0;
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr = &pEm->pSin_parts_ptr[5];
    pP_ptr->block.prim_color = 0x808080FF;
    pP_ptr->Be_flg = PARTS_BE_ACTIVE;
    pP_ptr->M.t.x = 0x598;
    pP_ptr->M.t.y = -0xA83;
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr->M.t.z = 0x3FF;
    pP_ptr = &pEm->pSin_parts_ptr[6];
    pP_ptr->block.prim_color = 0x808080FF;
    pP_ptr->Be_flg = PARTS_BE_ACTIVE;
    pP_ptr->M.t.x = 0x596;
    pP_ptr->M.t.y = -0x8EC;
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr->M.t.z = -0x81E;
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0;
    pP_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pEm->Routine_1 = 2;
}

void Em36_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em36_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em36_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if ((pEm->Free.em36.Etc_flg & (EM36_ETC_NO_INTERRUPT | EM36_ETC_DIE_AFTER_MOVE)) == EM36_ETC_DIE_AFTER_MOVE) {
        *(s32 *)&pEm->Routine_0 = 0x3000000;
        return;
    }
    Em36_mv_br_type00[pEm->Routine_1](pEm);
    Em36_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Before Em36_mv00: takes a player with no life left who is near and ahead (Em36_mv04), once it has come past x
   9000. */
void Em36_mv00_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;
    s16 r = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);

    if (pEm->M.t.x > 9000 && LL < 6000 && r == 0 && G.Player.Damage_cnt == 0 &&
        G.Player.Life <= 0 && !(pEm->Free.em36.Etc_flg & EM36_ETC_DIE_AFTER_MOVE)) {
        *(s32 *)&pEm->Routine_0 = 0x1040000;
        Pl_life_down(500, 0);
        G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Free.em36.R0 = 4;
        pEm->Free.em36.R1 = 0;
        G.System_flg |= SYS_CRITICAL_DEATH;
    }
}

/* Sways in place for 120 to 151 frames and sends a free arm to bite every 16. When its arms are back it moves up
   (1) or back (3), by its place and the player's distance. */
void Em36_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Ok_no[4];
    u32 i;
    u32 j;
    u8 Ok_num;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() & 0x1F) + 120;
        pEm->Timer3 = 0;
        if (pEm->M.t.x < 8000 || pEm->L_pl > 11000) {
            for (j = 4, i = 0, Ok_num = 0; j != 0; j--, i++) {
                if (!((pEm->Free.em36.Syoku_flg >> i) & 1) && !((pEm->Free.em36.Syoku_flg >> (i + 4)) & 1)) {
                    Ok_no[Ok_num] = i;
                    Ok_num++;
                }
            }
            if (Ok_num == 4) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                return;
            }
            pEm->Timer3 = 1;
            pEm->Timer0 = 10;
        }
        pEm->Timer2 = (Rnd() >> (Rnd() & 3)) & 7;
        if (pEm->L_pl < 7000) {
            pEm->Timer2 = 0;
        }
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            if (Rnd() & 3) {
                Snd_se_enem(9, pEm);
            }
        }
        if (!(pEm->Timer0 & 0xF) && !(pEm->Timer3 & 1)) {
            for (j = 4, i = 0, Ok_num = 0; j != 0; j--, i++) {
                if (!((pEm->Free.em36.Syoku_flg >> i) & 1) && !((pEm->Free.em36.Syoku_flg >> (i + 4)) & 1)) {
                    Ok_no[Ok_num] = i;
                    Ok_num++;
                }
            }
            if (Ok_num != 0) {
                if (pEm->L_pl < 7000) {
                    pEm->Timer2 = 0;
                }
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], gEm36TentacleMoves[pEm->Timer2]
                                               [(Rnd() >> (Rnd() & 3)) & 1]);
            }
        }
        if (pEm->Timer0 == 0 || --pEm->Timer0 == 0) {
            pEm->Timer3 |= 1;
            for (j = 4, i = 0, Ok_num = 0; j != 0; j--, i++) {
                if (!((pEm->Free.em36.Syoku_flg >> i) & 1) && ((pEm->Free.em36.Syoku_flg >> (i + 4)) & 1)) {
                    Ok_num++;
                }
            }
            if (Ok_num == 0) {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
                if ((Rnd() & 3) && pEm->M.t.x < 10000) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                }
                if (pEm->L_pl > 10000) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                }
                if (pEm->M.t.x > 9000 && !(Rnd() & 1)) {
                    *(s32 *)&pEm->Routine_0 = 0x01030000;
                }
                if (pEm->M.t.x < 7000 && !(Rnd() & 1)) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                }
            }
        }
        break;
    }
}

void Em36_mv01_br(ENEMY_WORK *pEm) {

}

void Em36_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    /* four orders of the four spots, by ENEMY_WORK.Timer3 */
    u8 order[4][4] = { { 0, 2, 1, 3 }, { 1, 2, 3, 0 }, { 3, 0, 2, 1 }, { 3, 1, 2, 0 } };

    pEm->Free.em36.Etc_flg |= EM36_ETC_NO_INTERRUPT;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05001F00;
        pEm->Routine_2 = 1;
        Em36_set_em37_all(0xB01);
        Snd_se_enem(10, pEm);
        pEm->Timer3 = (Rnd() >> (Rnd() & 3)) & 3;
    case 1:
        if (pEm->anim.b[1] == 0) {
            Em36_set_em37_1set(order[pEm->Timer3][0], 0xB01);
        }
        if (pEm->anim.b[1] == 7) {
            Em36_set_em37_1set(order[pEm->Timer3][1], 0xB01);
        }
        if (pEm->anim.b[1] == 10) {
            Em36_set_em37_1set(order[pEm->Timer3][2], 0xB01);
        }
        if (pEm->anim.b[1] == 15) {
            Em36_set_em37_1set(order[pEm->Timer3][3], 0xB01);
        }
        if (pEm->anim.b[1] == 55) {
            Em36_set_em37_1set(order[pEm->Timer3][0], 0x70B01);
            Em36_set_em37_1set(order[pEm->Timer3][2], 0x70B01);
            Snd_se_enem(9, pEm);
        }
        if (pEm->anim.b[1] == 61) {
            Em36_set_em37_1set(order[pEm->Timer3][1], 0x70B01);
            Em36_set_em37_1set(order[pEm->Timer3][3], 0x70B01);
        }
        if (pEm->anim.b[1] == 90) {
            Snd_se_enem(11, pEm);
        }
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Spd.v.x += pEm->Spd.v.x >> 1;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        if (pEm->M.t.x < 12000) {
            Add_speedXZ(pEm, 0);
        }
        break;
    case 2:
        pEm->anim.w = 0x02001F00;
        pEm->Routine_2 = 3;
        Snd_se_enem(10, pEm);
    case 3:
        Joint_move(pEm, Kan, Seq, 0x80);
        if (pEm->anim.b[1] == 85) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Free.em36.Etc_flg &= ~EM36_ETC_NO_INTERRUPT;
        }
        if (pEm->anim.b[1] == 25) {
            Em36_set_em37_1set(order[pEm->Timer3][0], 0x90B01);
            Em36_set_em37_1set(order[pEm->Timer3][2], 0x90B01);
            Snd_se_enem(9, pEm);
        }
        if (pEm->anim.b[1] == 15) {
            Em36_set_em37_1set(order[pEm->Timer3][1], 0x90B01);
            Em36_set_em37_1set(order[pEm->Timer3][3], 0x90B01);
        }
        break;
    }
}

void Em36_mv02_br(ENEMY_WORK *pEm) {

}

/* Its entrance, from EM36_SCE_START on: it moves its four arms (objects 3 to 6) by writing their routines at set
   frames, comes in with them, then moves up (1). */
void Em36_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Global *pG = &G;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pKem;
    s32 Ck;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pP_ptr->pSa_dat_head[3].weight = 0;
        pP_ptr->pSa_dat_head[4].weight = 0;
        pP_ptr->pSa_dat_head[5].weight = 0;
        pP_ptr->pSa_dat_head[6].weight = 0;
        if (pEm->Sce_free0 & EM36_SCE_START) {
            pP_ptr = pEm->pSin_parts_ptr;
            pEm->Routine_2 = 1;
            pEm->M.t.x = -9000;
            pEm->M.t.z = -23400;
            pEm->Timer0 = 0;
            pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
            Em36_pos_y = pP_ptr->M.t.y;
            pEm->Free.em36.R0 = 3;
            pEm->Free.em36.R1 = 0;
            Snd_se_enem(10, pEm);
        }
        break;
    case 1:
        if (++pEm->Timer0 == 10) {
            pKem = pG->pEnemy[3];
            pP_ptr = pKem->pSin_parts_ptr;
            pKem->Routine_2 = 1;
            pP_ptr->Size.x = 0;
        }
        if (pEm->Timer0 == 30) {
            pKem = pG->pEnemy[5];
            pP_ptr = pKem->pSin_parts_ptr;
            pKem->Routine_2 = 1;
            pP_ptr->Size.x = 0;
        }
        if (pEm->Timer0 == 40) {
            pKem = pG->pEnemy[6];
            pP_ptr = pKem->pSin_parts_ptr;
            pKem->Routine_2 = 1;
            pP_ptr->Size.x = 0;
            Snd_se_enem(9, pEm);
        }
        if (pEm->Timer0 == 90) {
            pEm->Routine_2 = 2;
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 6;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = 6;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 6;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 6;
            Snd_se_enem(11, pEm);
            Snd_se_enem(10, pEm);
        }
        break;
    case 2:
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        pP_ptr = pEm->pSin_parts_ptr;
        Ck = pP_ptr->M.t.y - Em36_pos_y;
        Ck = (u32) (Ck * 0x113F) >> 11;
        pP_ptr[2].pSa_dat_head[4].weight = Ck;
        break;
    case 3:
        pEm->Timer0 = 0;
        pEm->Routine_2 = 4;
        pEm->anim.w = 0x03001F00;
        Snd_se_enem(9, pEm);
    case 4:
        Joint_move(pEm, Kan, Seq, 0x80);
        if (pEm->Timer0 == 30) {
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 8;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = 8;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 8;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 8;
            Snd_se_enem(0, pEm);
        }
        if (++pEm->Timer0 == 90) {
            pEm->Routine_2 = 5;
            pEm->Timer0 = 0;
            Snd_se_enem(10, pEm);
        }
        break;
    case 5:
        Joint_move(pEm, Kan, Seq, 0x80);
        if (pEm->Timer0 == 20) {
            pKem = pG->pEnemy[3];
            *(s32 *)&pKem->Routine_0 = 0x01090000;
            Snd_se_enem(0, pEm);
        }
        if (pEm->Timer0 == 40) {
            pKem = pG->pEnemy[4];
            *(s32 *)&pKem->Routine_0 = 0x01090000;
            Snd_se_enem(0, pEm);
        }
        if (pEm->Timer0 == 45) {
            pKem = pG->pEnemy[5];
            *(s32 *)&pKem->Routine_0 = 0x01090000;
            Snd_se_enem(0, pEm);
        }
        if (pEm->Timer0 == 56) {
            pKem = pG->pEnemy[6];
            *(s32 *)&pKem->Routine_0 = 0x01090000;
            Snd_se_enem(0, pEm);
        }
        if (++pEm->Timer0 == 110) {
            pEm->Routine_2 = 6;
            pEm->Timer0 = 0;
            pEm->anim.w = 0x04001F00;
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = 7;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = 7;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = 7;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = 7;
            Snd_se_enem(11, pEm);
        }
        break;
    case 6:
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        pP_ptr = pEm->pSin_parts_ptr;
        Ck = pP_ptr->M.t.y - Em36_pos_y;
        if (Ck != 0) {
            Ck = (Ck * 0x227E) >> 12;
        }
        pP_ptr[2].pSa_dat_head[4].weight = Ck;
        break;
    case 7:
        pEm->pSin_parts_ptr[2].pSa_dat_head[4].weight = 0;
        pEm->anim.w = 0x02001F00;
        pEm->Routine_2 = 8;
        pKem = pG->pEnemy[3];
        pKem->Routine_2 = 9;
        pKem = pG->pEnemy[4];
        pKem->Routine_2 = 9;
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = 9;
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = 9;
        Snd_se_enem(10, pEm);
    case 8:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        break;
    case 9:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 10;
        pEm->Timer0 = 0;
        Snd_se_enem(9, pEm);
    case 10:
        Joint_move(pEm, Kan, Seq, 0x80);
        if (pEm->Timer0 == 20) {
            pKem = pG->pEnemy[3];
            *(s32 *)&pKem->Routine_0 = 0x010A0000;
            Snd_se_enem(0, pEm);
        }
        if (pEm->Timer0 == 35) {
            pKem = pG->pEnemy[5];
            *(s32 *)&pKem->Routine_0 = 0x010A0000;
            Snd_se_enem(0, pEm);
        }
        if (pEm->Timer0 == 40) {
            pKem = pG->pEnemy[4];
            *(s32 *)&pKem->Routine_0 = 0x010A0000;
            Snd_se_enem(0, pEm);
        }
        if (pEm->Timer0 == 50) {
            pKem = pG->pEnemy[6];
            *(s32 *)&pKem->Routine_0 = 0x010A0000;
            Snd_se_enem(0, pEm);
        }
        if (++pEm->Timer0 == 110) {
            pEm->Routine_2 = 11;
        }
        break;
    case 11:
        pEm->anim.w = 0x02001F00;
        pEm->Routine_2 = 12;
        pKem = pG->pEnemy[3];
        *(s32 *)&pKem->Routine_0 = 0x010A0400;
        pKem = pG->pEnemy[5];
        *(s32 *)&pKem->Routine_0 = 0x010A0400;
        Snd_se_enem(10, pEm);
    case 12:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        break;
    case 13:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 14;
        pEm->Free.em36.R0 = 0;
        pEm->Free.em36.R1 = 0;
        pEm->Timer0 = 60;
        Snd_se_enem(9, pEm);
        Em36_set_em37_all(0x601);
    case 14:
        Joint_move(pEm, Kan, Seq, 0x80);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Neck_flg = 0;
            Snd_se_enem(10, pEm);
            Snd_se_enem(9, pEm);
        }
        break;
    }
}

void Em36_mv03_br(ENEMY_WORK *pEm) {

}

/* Backs off along x, no further than 4000, faster and then slower again, while a free arm bites every 32 frames.
   Then Em36_mv00. */
void Em36_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Ok_no[4];
    u32 i;
    u32 j;
    u8 Ok_num;

    pEm->Free.em36.Etc_flg |= EM36_ETC_NO_INTERRUPT;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02001F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        Snd_se_enem(11, pEm);
        pEm->Timer1 = 0;
        pEm->Timer3 = (Rnd() >> (Rnd() & 3)) & 7;
    case 1:
        if (pEm->Timer2 == 0) {
            if (++pEm->Timer0 == 50) {
                pEm->Timer2 |= 1;
                Snd_se_enem(11, pEm);
            }
        }
        if (pEm->Timer2 == 1) {
            if (--pEm->Timer0 == 0) {
                pEm->Timer2 = 2;
                Snd_se_enem(10, pEm);
            }
        }
        pEm->Spd.v.x = pEm->Timer0;
        if (pEm->M.t.x > 4000) {
            pEm->M.t.x -= pEm->Timer0;
        }
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Free.em36.Etc_flg &= ~EM36_ETC_NO_INTERRUPT;
        }
        if (!(pEm->Timer1 & 0x1F)) {
            for (j = 4, i = 0, Ok_num = 0; j != 0; j--, i++) {
                if (!((pEm->Free.em36.Syoku_flg >> i) & 1) && !((pEm->Free.em36.Syoku_flg >> (i + 4)) & 1)) {
                    Ok_no[Ok_num] = i;
                    Ok_num++;
                }
            }
            if (Ok_num != 0) {
                if (pEm->L_pl < 7000) {
                    pEm->Timer3 = 0;
                }
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], gEm36TentacleMoves[pEm->Timer3]
                                               [(Rnd() >> (Rnd() & 3)) & 1]);
            }
        }
        pEm->Timer1++;
        break;
    }
}

void Em36_mv04_br(ENEMY_WORK *pEm) {

}

/* The kill: takes the player, whose life is already gone (Em36_mv00_br), into routine 6 and animation 9, with blood
   from part 4 at frames 16 to 29; 150 frames after it, the mouth goes back to entry 0. */
void Em36_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv0;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x09000700;
            pEm->Routine_2 = 1;
            G.Player.pEnemy_ptr = pEm;
            Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
            *(s32 *)&G.Player.Routine_0 = 0x06000000;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Be_flg |= EM_BE_PASS_EACH_OTHER;
            G.Player.Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_PASS_EACH_OTHER;
            G.Player.Timer1 = pEm->Cdir.y + 0x800;
            Snd_se_enem(6, pEm);
        case 1:
            if (pEm->anim.b[1] == 0xA) {
                Snd_se_enem(7, pEm);
            }
            if (pEm->anim.b[1] >= 16 && pEm->anim.b[1] < 30) {
                pP_ptr = &pEm->pSin_parts_ptr[4];
                Sv0.x = 0x100 - Rnd() * 2;
                Sv0.y = 0x100 - Rnd() * 2;
                Sv0.z = 0x100 - Rnd() * 2;
                Esp_call(((Rnd() & 1) << 16) | ((Rnd() * 8) + 0x17D0), pEm->Cdir.y,
                         &pP_ptr->Workm, &Sv0);
            }
            Null_pos_set(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pEm->anim.w = 0x02000700;
            pEm->Routine_2 = 3;
            Snd_se_enem(0xA, pEm);
            pEm->Timer1 = 0x96;
        case 3:
            Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->Timer1 != 0) {
                pEm->Timer1--;
            }
            pP_ptr = &pEm->pSin_parts_ptr[2];
            if (pEm->Timer1 == 0 && pP_ptr->pSa_dat_head[3].weight < 0x1770) {
                pEm->Free.em36.R0 = 0;
                pEm->Free.em36.R1 = 0;
            }
            break;
    }
}

void Em36_mv05_br(void) {

}

void Em36_mv05(void) {

}

void Em36_mv06_br(void) {

}

void Em36_mv06(void) {

}

void Em36_mv07_br(void) {

}

void Em36_mv07(void) {

}

void Em36_mv08_br(void) {

}

void Em36_mv08(void) {

}

void Em36_mv09_br(void) {

}

void Em36_mv09(void) {

}

/* Fire damage: effect 5 at the place hit (Wep_hit_pos) and at points spread around it, and effect 4 there once. */
void Em36_firedm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[2];
    SVECTOR Sv0;

    Sv0.x = G.Wep_hit_pos.x - pP_ptr->Workm.t.x;
    Sv0.y = G.Wep_hit_pos.y - pP_ptr->Workm.t.y;
    Sv0.z = G.Wep_hit_pos.z - pP_ptr->Workm.t.z;
    Esp_call(0x05042710, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Esp_call((Rnd() * 4) | 0x040F1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.x += 800;
    Esp_call(0x05042710, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.x -= 800;
    Esp_call(((Rnd() * 4) + 0x1F40) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z -= 812;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0x1F40) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z -= 412;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0xFA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z += 2036;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0x1F40) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z += 412;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0xFA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
}

/* Acid damage: effect 4 at the place hit (Wep_hit_pos) and at five points around it. */
void Em36_ryudm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[2];
    SVECTOR Sv0;

    Sv0.x = G.Wep_hit_pos.x - pP_ptr->Workm.t.x;
    Sv0.y = G.Wep_hit_pos.y - pP_ptr->Workm.t.y;
    Sv0.z = G.Wep_hit_pos.z - pP_ptr->Workm.t.z;
    Esp_call(((Rnd() * 4) + 0x2770) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.x += 800;
    Esp_call(((Rnd() * 4) + 0x2710) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.x -= 800;
    Sv0.z -= 612;
    Esp_call(((Rnd() * 4) + 0x1F40) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z += 1224;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0x1F40) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z += Rnd() * 2 - 868;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0x1770) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Sv0.z += 0x100 - Rnd() * 2;
    Sv0.y += 0x100 - Rnd() * 2;
    Esp_call(((Rnd() * 4) + 0x1770) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
}

/* Blast damage: effects 5 and 4 at the place hit (Wep_hit_pos). */
void Em36_bomdm(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[2];

    Sv0.x = G.Wep_hit_pos.x - pP_ptr->Workm.t.x;
    Sv0.y = G.Wep_hit_pos.y - pP_ptr->Workm.t.y;
    Sv0.z = G.Wep_hit_pos.z - pP_ptr->Workm.t.z;
    Esp_call(0x5042710, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    Esp_call((Rnd() * 4) | 0x40F1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
}

void Em36_spdm(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    Sv.x = 0x1091 - Rnd() * 2;
    Sv.y = 0x934 - Rnd() * 2;
    Sv.z = 0x100 - Rnd() * 2;
    Esp_call((Rnd() * 4 + 0x2838) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    Esp_call((Rnd() * 4 + 0x1770) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    Sv.x = 0x1091 - Rnd() * 2;
    Sv.y = 0xEAC - Rnd() * 2;
    Sv.z = 0x510 - Rnd() * 2;
    Esp_call((Rnd() * 4 + 0x2838) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    Sv.x = 0xD71 - Rnd() * 2;
    Sv.y = 0xB28 - Rnd() * 2;
    Sv.z = -0x450 - Rnd() * 2;
    Esp_call((Rnd() * 4 + 0x2838) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    Esp_call((Rnd() * 4 + 0x1770) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    Sv.x = 0x6CD - Rnd() * 2;
    Sv.y = 0x2F4 - Rnd() * 2;
    Sv.z = 0xC4 - Rnd() * 2;
    Esp_call((Rnd() * 4 + 0x2838) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sv.x = 0x6B8 - Rnd() * 2;
    Sv.y = 0x2F4 - Rnd() * 2;
    Sv.z = 0xC4 - Rnd() * 2;
    Esp_call((Rnd() * 4 + 0x1A28) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    Esp_call((Rnd() * 4 + 0xFA0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
}

void Em36_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    SVECTOR Sv0;
    MATRIX M;
    s16 in_range;
    s16 Ck;

    if (pEm->Routine_2 == 0) {
        Sv.x = 0;
        Sv.z = 0;
        Sv.y = G.Player.Cdir.y;
        RotMatrix(&Sv, &M);
        Sv.x = 0x1000;
        Sv.y = 0;
        ApplyMatrixSV(&M, &Sv, &Sv);
        in_range = 0;
        if (Sv.x < -0x40 && pEm->Routine_1 != 0x10 && (pEm->Routine_1 < 9 || pEm->Routine_1 > 12)) {
            Sv0.z = Sv.z * (pEm->M.t.x + 0xC6F - G.Player.M.t.x) / Sv.x;
            Sv0.x = pEm->M.t.x + 0xC6F;
            Sv0.y = -0x578;
            if (pEm->Damage_no % 3 == 0) {
                Sv.y = -0x2BC;
            }
            if (pEm->Damage_no % 3 == 2) {
                Sv.y = -0x7D0;
            }
            Sv0.z += G.Player.M.t.z;
            if (Sv0.z > -0x5014) {
                Sv0.z = -0x5014;
            }
            if (Sv0.z < -0x6590) {
                Sv0.z = -0x6590;
            }
            if (pEm->Routine_1 == 1) {
                Sv0.z = G.Player.pSin_parts_ptr[11].Workm.t.z;
            }
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0), 0,
                     &gIdentityMatrix, &Sv0);
            Sv0.x += 500;
            Sv0.z += 0x80 - Rnd();
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0), 0,
                     &gIdentityMatrix, &Sv0);
            if (Sv0.z < -0x57E4) {
                if (Sv0.z >= -0x5DBF) {
                    in_range = 1;
                }
            }
        }
        Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        if (in_range == 1) {
            Sv0.x = pEm->Atd[1].X + 500;
            Sv0.y = pEm->Atd[1].Y;
            Sv0.z = pEm->Atd[1].Z;
            Esp_call(Rnd() * 8 + 0x1FA0, Ck, &gIdentityMatrix, &Sv0);
            Sv.x += 500;
            Esp_call((Rnd() * 8 + 0x1FA0) | 0x10000, Ck, &gIdentityMatrix, &Sv0);
            if (pEm->Routine_1 != 1) {
                Snd_se_enem(8, pEm);
            }
        }
        if (pEm->Routine_1 == 9 || pEm->Routine_1 == 0x11) {
            Em36_bomdm(pEm);
        }
        if (pEm->Routine_1 == 0xA) {
            Em36_firedm(pEm);
        }
        if (pEm->Routine_1 == 0xB) {
            Em36_ryudm(pEm);
        }
        if (pEm->Routine_1 == 0xE) {
            Em36_spdm(pEm);
        }
        if (Em36_Dm_cnt[pEm->Routine_1 - 1] >= 0xB) {
            pEm->Free.em36.Q_timer = 7;
        }
        if (pEm->Free.em36.Etc_flg & EM36_ETC_NO_INTERRUPT) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            if (pEm->Routine_0 == 1) {
                Em36_Move(pEm, Kan, Seq);
                return;
            }
        } else {
            pEm->Free.em36.Dm_cnt += Em36_Dm_cnt[pEm->Routine_1 - 1];
            if (!(pEm->Free.em36.Etc_flg & EM36_ETC_DM_DECAY)) {
                pEm->Free.em36.Etc_flg |= EM36_ETC_DM_DECAY;
                pEm->Free.em36.Dm_timer0 = 0xF;
            }
            if (pEm->Free.em36.Dm_cnt < 0xF) {
                *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
                Em36_Move(pEm, Kan, Seq);
                return;
            }
            pEm->Free.em36.Dm_cnt = 0;
            pEm->Free.em36.Dm_timer0 = 0;
            pEm->Free.em36.Etc_flg &= ~EM36_ETC_DM_DECAY;
        }
    }
    Em36_dm00(pEm, Kan, Seq);
}

/* Flinches: plays animation 8 out, then goes back to Em36_mv00. */
void Em36_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em36.Etc_flg |= EM36_ETC_NO_INTERRUPT;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x8001F00;
            pEm->Routine_2 = 1;
            Snd_se_enem(12, pEm);
        case 1:
            if (((pEm->anim.w >> 16) & 0xFF) == 15) {
                Snd_se_enem(9, pEm);
            }
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x80)) {
                *(s32 *)&pEm->Routine_0 = 0x1000000;
                pEm->Free.em36.Etc_flg &= ~EM36_ETC_NO_INTERRUPT;
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

void Em36_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em36_die00(pEm, Kan, Seq);
}

void Em36_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv;
    MATRIX M;
    u8 Ok_no[4];
    s32 in_range;
    s16 Ck;
    s32 dx;
    PARTS_W *pP_ptr;
    u32 i;
    u32 j;
    u8 Ok_num;
    s32 k;
    s32 k1;
    s16 (*tbl)[4];

    switch (pEm->Routine_2) {
    case 0:
        Sv.x = 0;
        Sv.z = 0;
        Sv.y = G.Player.Cdir.y;
        RotMatrix(&Sv, &M);
        Sv.x = 0x1000;
        Sv.y = 0;
        ApplyMatrixSV(&M, &Sv, &Sv);
        in_range = 0;
        if (Sv.x < -0x40 && pEm->Routine_1 != 0x10 && (pEm->Routine_1 < 9 || pEm->Routine_1 > 12)) {
            dx = G.Player.M.t.x - 0xC6F;
            Sv0.z = Sv.z * (pEm->M.t.x - dx) / Sv.x;
            Sv0.x = pEm->M.t.x + 0xC6F;
            Sv0.y = -0x578;
            if (pEm->Damage_no % 3 == 0) {
                Sv.y = -0x2BC;
            }
            if (pEm->Damage_no % 3 == 2) {
                Sv.y = -0x7D0;
            }
            Sv0.z += G.Player.M.t.z;
            if (Sv0.z > -0x5014) {
                Sv0.z = -0x5014;
            }
            if (Sv0.z < -0x6590) {
                Sv0.z = -0x6590;
            }
            if (pEm->Routine_1 == 1) {
                Sv0.z = G.Player.pSin_parts_ptr[11].Workm.t.z;
            }
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0), 0,
                     &gIdentityMatrix, &Sv0);
            Sv0.x += 500;
            Sv0.z -= Rnd() - 0x80;
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0), 0,
                     &gIdentityMatrix, &Sv0);
            if (Sv0.z < -22500 && Sv0.z > -24000) {
                in_range = 1;
            }
        }
        Ck = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        if (in_range == 1) {
            Sv0.x = pEm->Atd[1].X + 500;
            Sv0.y = pEm->Atd[1].Y;
            Sv0.z = pEm->Atd[1].Z;
            Esp_call(Rnd() * 8 + 0x1FA0, Ck, &gIdentityMatrix, &Sv0);
            Sv.x += 500;
            Esp_call((Rnd() * 8 + 0x1FA0) | 0x10000, Ck, &gIdentityMatrix, &Sv0);
            if (pEm->Routine_1 != 1) {
                Snd_se_enem(8, pEm);
            }
        }
        if (pEm->Routine_1 == 9 || pEm->Routine_1 == 0x11) {
            Em36_bomdm(pEm);
        }
        if (pEm->Routine_1 == 0xA) {
            Em36_firedm(pEm);
        }
        if (pEm->Routine_1 == 0xB) {
            Em36_ryudm(pEm);
        }
        if (pEm->Routine_1 == 0xE) {
            Em36_spdm(pEm);
        }
        pEm->Free.em36.Q_timer = 0xF0;
        if (pEm->Free.em36.Etc_flg & EM36_ETC_NO_INTERRUPT) {
            pEm->Life = 0;
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            pEm->Free.em36.Etc_flg |= EM36_ETC_DIE_AFTER_MOVE;
            if (pEm->Routine_0 == 1) {
                Em36_Move(pEm, Kan, Seq);
            } else {
                Em36_dm00(pEm, Kan, Seq);
            }
            return;
        }
        pEm->Life = -1;
        pEm->anim.w = 0x06001F00;
        pEm->Routine_2 = 1;
        pEm->Sce_free0 |= EM36_SCE_DYING;
        Snd_se_enem(10, pEm);
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        for (j = 7; j != 0; j--) {
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0), pEm->Cdir.y, &pP_ptr->Workm, NULL);
            pP_ptr++;
        }
        pEm->Free.em36.R0 = 5;
        pEm->Free.em36.R1 = 0;
        pEm->Timer3 = 0;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        Snd_se_enem(13, pEm);
        rumble_add_motor1(250, 180, 0);
        rumble_add_motor1_ramp(150, 180, 0, 250);
        rumble_add_motor1_ramp(10, 180, 220, 20);
        rumble_add_motor1_ramp(10, 220, 180, 30);
        rumble_add_motor1_ramp(10, 180, 220, 40);
        rumble_add_motor1_ramp(10, 220, 180, 50);
        rumble_add_motor1_ramp(10, 180, 220, 65);
        rumble_add_motor1_ramp(10, 220, 180, 75);
        rumble_add_motor1_ramp(10, 180, 220, 230);
        rumble_add_motor1_ramp(10, 220, 180, 240);
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x07001F00;
            pEm->Timer0 = 250;
        }
        k = pEm->Timer3 >> 4;
        if (k < 3) {
            tbl = gEm36DieEffectPath;
            Sv0.x = tbl[k][0];
            Sv0.y = tbl[k][1];
            Sv0.z = tbl[k][2];
            k1 = k + 1;
            Sv.x = tbl[k1][0] - tbl[k][0];
            Sv.y = tbl[k1][1] - tbl[k][1];
            Sv.z = tbl[k1][2] - tbl[k][2];
            Sv.x = (Sv.x / 16) * (pEm->Timer3 & 0xF);
            Sv.y = (Sv.y / 16) * (pEm->Timer3 & 0xF);
            Sv.z = (Sv.z / 16) * (pEm->Timer3 & 0xF);
            Sv0.x += Sv.x;
            Sv0.y += Sv.y;
            Sv0.z += Sv.z;
            pP_ptr = &pEm->pSin_parts_ptr[2];
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
            pEm->Timer3++;
        }
        if (pEm->anim.b[1] == 60) {
            pEm->Timer3 = 0;
        }
        if (!(pEm->anim.b[1] & 3)) {
            for (j = 4, i = 0, Ok_num = 0; j != 0; j--, i++) {
                if (!((pEm->Free.em36.Syoku_flg >> i) & 1) && !((pEm->Free.em36.Syoku_flg >> (i + 4)) & 1)) {
                    Ok_no[Ok_num] = i;
                    Ok_num++;
                }
            }
            if (Ok_num != 0) {
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], 0xE01);
                rumble_add_motor0(3, 0);
                rumble_add_motor1(15, 250, 0);
            }
        }
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            pEm->anim.w = 0x06001F00;
            if (!(Rnd() & 3)) {
                pEm->anim.w = 0x08001F00;
            }
        }
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 3;
            pEm->Free.em36.Etc_flg |= EM36_ETC_NO_RANDOM_LOOK;
            Em36_core_set_dest(0, 0, 0);
            Em36_core_set_dest(1, 0, 0);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pEm->anim.w = 0x0A001F00;
            rumble_add_motor1(5, 200, 0);
            rumble_add_motor1_ramp(200, 200, 0, 5);
            rumble_add_motor0(3, 0);
            rumble_add_motor0(3, 5);
            rumble_add_motor0(2, 15);
            rumble_add_motor0(3, 60);
            rumble_add_motor0(3, 65);
            rumble_add_motor0(2, 75);
            rumble_add_motor0(3, 90);
            rumble_add_motor0(3, 95);
            rumble_add_motor0(2, 105);
            rumble_add_motor0(2, 110);
            rumble_add_motor0(2, 115);
            rumble_add_motor0(1, 120);
        }
        if (!(pEm->anim.b[1] & 3)) {
            for (j = 4, i = 0, Ok_num = 0; j != 0; j--, i++) {
                if (!((pEm->Free.em36.Syoku_flg >> i) & 1) && !((pEm->Free.em36.Syoku_flg >> (i + 4)) & 1)) {
                    Ok_no[Ok_num] = i;
                    Ok_num++;
                }
            }
            if (Ok_num != 0) {
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], 0xE01);
                rumble_add_motor0(3, 0);
                rumble_add_motor1(15, 250, 0);
            }
        }
        break;
    case 3:
        if (!(pEm->Timer0 & 1)) {
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        }
    case 4:
        if (++pEm->Timer0 & 1) {
            pP_ptr = pEm->pSin_parts_ptr;
            if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x30) {
                pP_ptr->Poly_rgb.w--;
            }
            if ((pP_ptr->Poly_rgb.w & 0xFF00) != 0x3000) {
                pP_ptr->Poly_rgb.w -= 0x100;
            }
            if ((pP_ptr->Poly_rgb.w & 0xFF0000) != 0x400000) {
                pP_ptr->Poly_rgb.w -= 0x10000;
            }
            pP_ptr->block.prim_color = byteswap32(pP_ptr->Poly_rgb.w) | 0xFF;
            pP_ptr = &pEm->pSin_parts_ptr[2];
            if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x30) {
                pP_ptr->Poly_rgb.w--;
            }
            if ((pP_ptr->Poly_rgb.w & 0xFF00) != 0x3000) {
                pP_ptr->Poly_rgb.w -= 0x100;
            }
            if ((pP_ptr->Poly_rgb.w & 0xFF0000) != 0x400000) {
                pP_ptr->Poly_rgb.w -= 0x10000;
            }
            pP_ptr->block.prim_color = byteswap32(pP_ptr->Poly_rgb.w) | 0xFF;
        }
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Ck = 16;
        if (pP_ptr->pSa_dat_head[5].weight > 0xC00) {
            Ck = 4;
        } else if (pP_ptr->pSa_dat_head[5].weight > 0x800) {
            Ck = 8;
        } else if (pP_ptr->pSa_dat_head[5].weight > 0x400) {
            Ck = 12;
        }
        pP_ptr->pSa_dat_head[5].weight += Ck;
        if (pP_ptr->pSa_dat_head[5].weight > 0x1000) {
            pEm->Routine_2 = 5;
        }
        pP_ptr->M.t.y = 4500 - pP_ptr->pSa_dat_head[5].weight * 2950 / 4096;
        pEm->M.t.y = 4500 - pP_ptr->M.t.y;
        break;
    case 5:
        break;
    }
}

/* Routine_0 4: runs Pldamage_Em36_tbl by Routine_1, the same as Pldamege_Em136. */
void Em36_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em36_sce00(void) {

}

void Em36_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The player's routine when held by it; Pldamage_Em36_tbl has only the empty Em36_pldm00. */
void Pldamege_Em136(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em36_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em36_pldm01(void) {

}

/* The player's death by it: the one routine of Pldie_Em36_tbl. */
void Pldie_Em136(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player's death by it: pulled to Base_pos and turned to Timer1 for eight frames, then moved by the animation
   to its end. */
void Em36_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0; // never used

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        pEm->Routine_2 = 1;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad(0x04010001, &pEm->M.t);
        /* fallthrough */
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
    }
}

/* Sets up its two joints (G5a_jh0_head, G5a_jh1_head) from Mem_top on; returns where they end. */
s32 G5a_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    return Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh1_head,
                  Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh0_head, Mem_top));
}

/* Works out parts 0 to 3 in the world, moves the skin over the two joints with them, then draws it. */
void G5a_Jh_move(ENEMY_WORK *pEm) {
    u8 unused[0x20]; /* unused, but the game's frame has room for it */
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, &pP_ptr[0].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[3].M, &pP_ptr[3].Workm);
    MulJh(pEm, pP_ptr, G5a_jh0_head);
    MulJh(pEm, pP_ptr, G5a_jh1_head);
    Jh_sort(pEm, pP_ptr);
}

/* The mouth: runs its routine, R0 in Em37_K_tbl, then moves its vertices to the pose. */
void Em37_K(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    Em37_K_tbl[pEm->Free.em36.R0](pEm, pP_ptr);
    sabun_apply_vert_pose(pEm, pP_ptr, pP_ptr->block.model, (PoseHeader *) pP_ptr->pSa_dat_head);
}

/* Entry 0 of Em37_K_tbl: the mouth opens and shuts slowly. A player within 6000 and straight ahead sets off the
   bite (entry 1), or the kill (Em36_mv04) when the player's life is gone. */
void Em37_K_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em36.R1) {
    case 0:
        pEm->Free.em36.R1 = 1;
        pEm->Free.em36.T0 = (Rnd() & 0x1F) + 180;
        pEm->Free.em36.T2 = 6;
        pEm->Free.em36.T1 = 0;
    case 1:
        if (pP_ptr->pSa_dat_head[6].weight != 0) {
            pP_ptr->pSa_dat_head[6].weight >>= 1;
        }
        pP_ptr->pSa_dat_head[3].weight += pEm->Free.em36.T2;
        if (pEm->Free.em36.T2 < 162 && pEm->Free.em36.T1 == 0) {
            pEm->Free.em36.T2 += 6;
            if (pEm->Free.em36.T2 >= 162) {
                pEm->Free.em36.T1 = 1;
                pEm->Free.em36.T2 = 162;
            }
        }
        if (pP_ptr->pSa_dat_head[3].weight > 8000) {
            pEm->Free.em36.T2 -= 6;
            if (pEm->Free.em36.T2 < 0) {
                pEm->Free.em36.R1 = 2;
                pEm->Free.em36.T2 = 8;
                pEm->Free.em36.T1 = 0;
            }
        }
        break;
    case 2:
        pP_ptr->pSa_dat_head[3].weight -= pEm->Free.em36.T2;
        if (pEm->Free.em36.T2 < 192 && pEm->Free.em36.T1 == 0) {
            pEm->Free.em36.T2 += 8;
            if (pEm->Free.em36.T2 >= 192) {
                pEm->Free.em36.T1 = 1;
                pEm->Free.em36.T2 = 192;
            }
        }
        if (pP_ptr->pSa_dat_head[3].weight < -548) {
            pEm->Free.em36.T2 -= 8;
            if (pEm->Free.em36.T2 < 0) {
                pEm->Free.em36.R1 = 1;
                pEm->Free.em36.T2 = 6;
                pEm->Free.em36.T1 = 0;
            }
        }
        break;
    default:
        return;
    }
    if (pEm->L_pl < 6000 && pEm->Free.em36.Kuchi_at_timer == 0 &&
        Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80) == 0 &&
        G.Player.Damage_cnt == 0 && !(pEm->Free.em36.Etc_flg & EM36_ETC_DIE_AFTER_MOVE)) {
        pEm->Free.em36.R0 = 1;
        pEm->Free.em36.R1 = 0;
        if (G.Player.Life <= 0 && pEm->Life >= 0) {
            *(s32 *)&pEm->Routine_0 = 0x1040000;
            Pl_life_down(500, 0);
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Free.em36.R0 = 4;
            pEm->Free.em36.R1 = 0;
            G.System_flg |= SYS_CRITICAL_DEATH;
        }
    }
}

/* Entry 1 of Em37_K_tbl, the bite: draws back, then shoots out with box 1; a player within 1500 of it is hurt
   (Pl_life_down 40) and goes to routine 2. It shakes for 15 frames and draws in again. */
void Em37_K_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv0;

    switch (pEm->Free.em36.R1) {
    case 0:
        pEm->Free.em36.R1 = 1;
        pEm->Free.em36.T0 = 0;
        pEm->Free.em36.T2 = 0;
        pEm->Free.em36.T1 = 0;
    case 1:
        if (pP_ptr->pSa_dat_head[6].weight != 0) {
            pP_ptr->pSa_dat_head[6].weight >>= 1;
        }
        pP_ptr->pSa_dat_head[3].weight -= pEm->Free.em36.T0;
        if (pP_ptr->pSa_dat_head[3].weight < -0xFD0) {
            pEm->Free.em36.R1 = 2;
        }
        pP_ptr->pSa_dat_head[6].weight += pEm->Free.em36.T0 >> 1;
        pEm->Free.em36.T0 += 0x20;
        break;
    case 2:
        pP_ptr->pSa_dat_head[3].weight += pEm->Free.em36.T0;
        if (pP_ptr->pSa_dat_head[3].weight > 0) {
            pP_ptr->pSa_dat_head[3].weight = 0;
        }
        pP_ptr->pSa_dat_head[6].weight += pEm->Free.em36.T0;
        if (pP_ptr->pSa_dat_head[6].weight > 0x15C4) {
            pEm->Free.em36.R1 = 3;
            pEm->Free.em36.T2 = 15;
            Snd_se_enem(6, pEm);
        }
        pEm->M.t.x += pEm->Free.em36.T0 >> 3;
        if (pEm->M.t.x > 12000) {
            pEm->M.t.x -= pEm->Free.em36.T0 >> 3;
        }
        if ((pEm->Free.em36.T0 >> 3) > 10) {
            pEm->Free.em36.Q_timer = 4;
        }
        pEm->Atd[1].Ofs_x += 500;
        if (pEm->Atd[1].Ofs_x > 0xE74) {
            pEm->Atd[1].Ofs_x = 0xE74;
        }
        pEm->Atd[1].X += 900;
        if (L_pos_ckXZ((Vec3i *) &pEm->Atd[1].X, &G.Player.M.t, 1500) != 0 &&
            (G.Player.Damage_cnt == 0 ||
             (pEm->Free.em36.T1 == 0 && G.Player.Life >= 0 &&
              G.Player.Routine_0 == 5 && G.Player.Routine_1 < 2))) {
            Pl_life_down(40, 1);
            *(s32 *)&G.Player.Routine_0 = 0x02020000;
            G.Player.pEnemy_ptr = pEm;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Free.em36.T1 = 10;
            Snd_se_enem(14, pEm);
            rumble_add_motor0(8, 0);
            rumble_add_motor1(10, 250, 4);
        }
        pEm->Atd[1].X -= 900;
        pEm->Free.em36.T0 += 0x100;
        break;
    case 3:
        if (--pEm->Free.em36.T2 == -1) {
            pEm->Free.em36.R1 = 4;
        }
        pP_ptr->pSa_dat_head[6].weight += 0x40 - ((pEm->Free.em36.T2 & 1) << 8);
        break;
    case 4:
        pP_ptr->pSa_dat_head[6].weight -= 0x40;
        pEm->Atd[1].X += 900;
        if (L_pos_ckXZ((Vec3i *) &pEm->Atd[1].X, &G.Player.M.t, 3000) != 0) {
            pP_ptr->pSa_dat_head[6].weight -= 0x20;
        }
        pEm->Atd[1].X -= 900;
        if (pP_ptr->pSa_dat_head[6].weight < 0) {
            pP_ptr->pSa_dat_head[6].weight = 0;
            pEm->Free.em36.R0 = 0;
            pEm->Free.em36.R1 = 0;
            pEm->Free.em36.Kuchi_at_timer = 5;
        }
        pEm->Atd[1].Ofs_x -= 15;
        if (pEm->Atd[1].Ofs_x < 0x898) {
            pEm->Atd[1].Ofs_x = 0x898;
        }
        break;
    }
    if (pEm->Free.em36.T1 != 0) {
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Free.em36.T1--;
        Sv0.x = 1200;
        Sv0.y = Rnd() * 2 + 0x38;
        Sv0.z = Rnd() + 0x80;
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x2770), pEm->Cdir.y,
                 &pP_ptr[4].Workm, &Sv0);
        Sv0.x = 1400;
        Sv0.y = Rnd() * 2 + 0x38;
        Sv0.z = Rnd() + 0x80;
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x2770), pEm->Cdir.y,
                 &pP_ptr[4].Workm, &Sv0);
        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.x = 0x100 - Rnd() * 2;
        Sv0.y = 0;
        Sv0.z = 0x100 - Rnd() * 2;
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x17D0), 0, &pP_ptr->Workm, &Sv0);
    }
}

/* Entry 2 of Em37_K_tbl: the mouth sways to and fro in ever shorter swings, then goes back to entry 0. */
void Em37_K_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em36.R1) {
    case 0:
        pEm->Free.em36.R1 = 1;
        pEm->Free.em36.T0 = 36;
        pEm->Free.em36.T3 = pEm->Free.em36.T1 = 10;
        pEm->Free.em36.T2 = 1;
    case 1:
        pP_ptr->pSa_dat_head[4].weight += pEm->Free.em36.T0;
        pEm->Free.em36.T0 -= pEm->Free.em36.T2 * 4;
        if (--pEm->Free.em36.T1 == -1) {
            pEm->Free.em36.T1 = pEm->Free.em36.T3;
            pEm->Free.em36.T3--;
            pEm->Free.em36.T2 *= -1;
            if (pEm->Free.em36.T1 == 0) {
                pEm->Free.em36.R0 = 0;
                pEm->Free.em36.R1 = 0;
            }
        }
        break;
    }
}

/* Entry 3 of Em37_K_tbl, for the entrance: opens, shuts, then follows the 110 steps of Em37_K_mv03_tbl over and
   over. */
void Em37_K_mv03(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {

    switch (pEm->Free.em36.R1) {
    case 0:
        pEm->Free.em36.R1 = 1;
        pEm->Free.em36.T0 = (Rnd() & 0x1F) + 30;
        pEm->Free.em36.T2 = 6;
        pEm->Free.em36.T1 = 0;
    case 1:
        if (pP_ptr->pSa_dat_head[6].weight != 0) {
            pP_ptr->pSa_dat_head[6].weight >>= 1;
        }
        pP_ptr->pSa_dat_head[3].weight += pEm->Free.em36.T2;
        if (pEm->Free.em36.T2 < 162 && pEm->Free.em36.T1 == 0) {
            pEm->Free.em36.T2 += 6;
            if (pEm->Free.em36.T2 >= 162) {
                pEm->Free.em36.T1 = 1;
                pEm->Free.em36.T2 = 162;
            }
        }
        if (pP_ptr->pSa_dat_head[3].weight > 8500) {
            pEm->Free.em36.T2 -= 6;
            if (pEm->Free.em36.T2 < 0) {
                pEm->Free.em36.R1 = 2;
                pEm->Free.em36.T2 = 8;
                pEm->Free.em36.T1 = 0;
            }
        }
        break;
    case 2:
        pP_ptr->pSa_dat_head[3].weight -= pEm->Free.em36.T2;
        if (pEm->Free.em36.T2 < 192 && pEm->Free.em36.T1 == 0) {
            pEm->Free.em36.T2 += 8;
            if (pEm->Free.em36.T2 >= 192) {
                pEm->Free.em36.T1 = 1;
                pEm->Free.em36.T2 = 192;
            }
        }
        if (pP_ptr->pSa_dat_head[3].weight < -1048) {
            pEm->Free.em36.T2 -= 8;
            if (pEm->Free.em36.T2 < 0) {
                pEm->Free.em36.R1 = 1;
                pEm->Free.em36.T2 = 6;
                pEm->Free.em36.T1 = 0;
            }
        }
        if (pP_ptr->pSa_dat_head[3].weight > 0 && pP_ptr->pSa_dat_head[3].weight < 0x800) {
            pEm->Free.em36.R1 = 6;
        }
        if (pEm->Free.em36.T0 != 0) {
            pEm->Free.em36.T0--;
        }
        break;
    case 3:
        pEm->Free.em36.T1 = (Rnd() & 3) + 7;
        pEm->Free.em36.R1 = 4;
        pEm->Free.em36.T2 = 0;
    case 4:
        pP_ptr->pSa_dat_head[3].weight -= 0x858;
        if (--pEm->Free.em36.T2 == -1) {
            pEm->Free.em36.T2 = 2;
            pEm->Free.em36.R1 = 5;
        }
        break;
    case 5:
        pP_ptr->pSa_dat_head[3].weight += 0x2C8;
        if (--((EM36_FREE *)&pEm->Free)->T2 == -1) {
            pEm->Free.em36.R1 = 4;
            pEm->Free.em36.T2 = 0;
            if (--((EM36_FREE *)&pEm->Free)->T1 == -1) {
                pEm->Free.em36.R1 = 0;
            }
        }
        break;
    case 6:
        pEm->Free.em36.T3 = 0;
        pEm->Free.em36.R1 = 7;
    case 7:
        pP_ptr->pSa_dat_head[3].weight = 8000 - Em37_K_mv03_tbl[pEm->Free.em36.T3] * 24;
        if (++pEm->Free.em36.T3 == 110) {
            pEm->Free.em36.R1 = 6;
        }
        break;
    }
}

/* Entry 4 of Em37_K_tbl, for the kill: chews, each time shut by a random amount and at a random speed, with blood
   from part 4 and the rumble. */
void Em37_K_mv04(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv0;
    PARTS_W *pO_ptr;

    switch (pEm->Free.em36.R1) {
    case 0:
        pEm->Free.em36.R1 = 1;
        pEm->Free.em36.T0 = 0;
        pEm->Free.em36.T2 = 0;
        pEm->Free.em36.T1 = 0;
        rumble_add_motor0(30, 0);
        rumble_add_motor1(35, 250, 15);
    case 1:
        if (pP_ptr->pSa_dat_head[6].weight != 0) {
            pP_ptr->pSa_dat_head[6].weight >>= 1;
            pEm->Free.em36.T0 = 0x400;
        }
        pP_ptr->pSa_dat_head[3].weight -= pEm->Free.em36.T0;
        if (pP_ptr->pSa_dat_head[3].weight < -0xFD0) {
            pEm->Free.em36.R1 = 2;
        }
        pEm->Free.em36.T0 += 0x20;
        break;
    case 2:
        pP_ptr->pSa_dat_head[3].weight += pEm->Free.em36.T0;
        if (pP_ptr->pSa_dat_head[3].weight > 10000) {
            pEm->Free.em36.R1 = 3;
            pEm->Free.em36.T1 = (Rnd() & 0x3F) + 0x40;
            pEm->Free.em36.T0 = 0;
            pEm->Free.em36.T2 = Rnd() + Rnd() * 2 +
                                         Rnd() * 4 + Rnd() * 8 +
                                         Rnd() * 16;
            if (Rnd() & 1) {
                Snd_se_enem(6, pEm);
            } else {
                Snd_se_enem(14, pEm);
            }
            pO_ptr = &pEm->pSin_parts_ptr[4];
            Sv0.x = 0;
            Sv0.y = 0x100 - Rnd() * 2;
            Sv0.z = 0x100 - Rnd() * 2;
            Esp_call(Rnd() * 4 + 0x1FA0, pEm->Cdir.y, &pO_ptr->Workm, &Sv0);
            Sv0.x = 0;
            Sv0.y = 0x100 - Rnd() * 2;
            Sv0.z = 0x100 - Rnd() * 2;
            Esp_call((Rnd() * 4 + 0x1FA0) | 0x10000, pEm->Cdir.y, &pO_ptr->Workm, &Sv0);
            rumble_add_motor0((Rnd() & 3) + 2, Rnd() & 3);
            rumble_add_motor1((Rnd() & 3) + 3, 250, Rnd() & 3);
        }
        break;
    case 3:
        pP_ptr->pSa_dat_head[3].weight -= pEm->Free.em36.T0;
        if (pP_ptr->pSa_dat_head[3].weight < pEm->Free.em36.T2) {
            pEm->Free.em36.R1 = 2;
            pEm->Free.em36.T0 = Rnd() * 4 + 0x800;
        }
        pEm->Free.em36.T0 += pEm->Free.em36.T1;
        break;
    }
}

void em36_pose_death_thrash(ENEMY_WORK *pEm, PARTS_W *part) {
    SVECTOR v;
    s32 kind;
    PARTS_W *pP_ptr;

    switch (pEm->Free.em36.R1) {
    case 0:
        pEm->Free.em36.R1 = 1;
        pEm->Free.em36.T0 = 0;
        pEm->Free.em36.T2 = 0;
        pEm->Free.em36.T1 = 0;
    case 1:
        if (part->pSa_dat_head[6].weight != 0) {
            part->pSa_dat_head[6].weight >>= 1;
        }
        part->pSa_dat_head[3].weight -= pEm->Free.em36.T0;
        if (part->pSa_dat_head[3].weight < -0xFD0) {
            pEm->Free.em36.R1 = 2;
        }
        pEm->Free.em36.T0 += 0x20;
        break;
    case 2:
        part->pSa_dat_head[3].weight += 0x20 + (Rnd() << 2) * (1 - (pEm->Free.em36.T2 & 1) * 2);
        if (part->pSa_dat_head[3].weight > 8000) {
            part->pSa_dat_head[3].weight = 8000;
        }
        if (part->pSa_dat_head[3].weight < -5000) {
            part->pSa_dat_head[3].weight = -5000;
        }
        if (++pEm->Free.em36.T2 > 300) {
            pEm->Free.em36.R1 = 3;
        }
        kind = 0x1FA0;
        if (pEm->Free.em36.T2 > 150) {
            kind = 0x17D0;
        }
        if (pEm->Free.em36.T2 > 250) {
            kind = 0xFD0;
        }
        if (pEm->Free.em36.T2 & 1) {
            pP_ptr = &pEm->pSin_parts_ptr[4];
            v.x = 0x80 - Rnd();
            v.y = 0x80 - Rnd();
            v.z = 0x80 - Rnd();
            Esp_call((((Rnd() & 1) + (Rnd() & 0x10)) << 16) |
                                     (kind + Rnd() * 4),
                                 pEm->Cdir.y, &pP_ptr->Workm, &v);
        }
        break;
    case 3:
        part->pSa_dat_head[3].weight += 0x40;
        if (part->pSa_dat_head[3].weight > 12000) {
            pEm->Free.em36.R1 = 4;
        }
        break;
    case 4:
        part->pSa_dat_head[3].weight -= 0x80;
        if (part->pSa_dat_head[3].weight < 0) {
            pEm->Free.em36.R1 = 5;
        }
        break;
    case 5:
        break;
    }
}

/* Sets the four routine bytes of objects 3 to 6, its arms, from R, whose lowest byte is Routine_0. */
void Em36_set_em37_all(u32 R) {
    Global *pG = &G;
    s32 routine = byteswap32(R);

    *(s32 *)&pG->pEnemy[3]->Routine_0 = routine;
    *(s32 *)&pG->pEnemy[4]->Routine_0 = routine;
    *(s32 *)&pG->pEnemy[5]->Routine_0 = routine;
    *(s32 *)&pG->pEnemy[6]->Routine_0 = routine;
}

/* Sets the four routine bytes of one arm, object No + 3, from R, whose lowest byte is Routine_0. */
void Em36_set_em37_1set(u32 No, u32 R) {
    ENEMY_WORK *pKem = G.pEnemy[No + 3];

    *(s32 *)&pKem->Routine_0 = byteswap32(R);
}

/* Shakes the screen (STATUS_QUAKE_SMALL, STATUS_QUAKE_BIG) and the pad while it moves forward fast, or while Q_timer
   runs, set by the bite and by a heavy hit. */
void Em36_mv_quake(ENEMY_WORK *pEm) {
    pEm->Free.em36.Q0_t &= ~EM36_Q0_BODY;
    pEm->Free.em36.Q1_t &= ~EM36_Q1_BODY;
    if (pEm->Free.em36.Q_timer != 0) {
        pEm->Free.em36.Q_timer--;
        pEm->Free.em36.Q0_t |= EM36_Q0_BODY;
        rumble_add_motor1(3, 100, 0);
        rumble_add_motor1_ramp(20, 100, 0, 3);
    }
    if (pEm->Spd.v.x > 120) {
        pEm->Free.em36.Q1_t |= EM36_Q1_BODY;
        rumble_add_motor1(3, 150, 0);
        rumble_add_motor1_ramp(30, 150, 0, 3);
    }
    if (pEm->Spd.v.x > 20) {
        pEm->Free.em36.Q0_t |= EM36_Q0_BODY;
        rumble_add_motor1(3, 100, 0);
        rumble_add_motor1_ramp(20, 100, 0, 3);
    }
    if (pEm->Free.em36.Q0_t == 0) {
        G.Status_flg &= ~STATUS_QUAKE_SMALL;
    } else {
        G.Status_flg |= STATUS_QUAKE_SMALL;
    }
    if (pEm->Free.em36.Q1_t == 0) {
        G.Status_flg &= ~STATUS_QUAKE_BIG;
    } else {
        G.Status_flg |= STATUS_QUAKE_BIG;
    }
}

/* Sets where eye No is to look: D_x goes to Tate_d, down the texture, and D_y to Yoko_d, across it. */
void Em36_core_set_dest(u8 No, s16 D_x, s16 D_y) {
    MEDAMA *pMe = &Em36_Me[No];

    pMe->Tate_d = D_x;
    pMe->Yoko_d = D_y;
}

/* Steps Em36_Me[No]: pos moves to target with a speed and a direction (speed * 2 / 3 on a direction flip, a snap
   when |speed| < 3, a clamp to min and max), then the part's eye texture scrolls by the step. Tmp_t and Tmp_y hold
   the old directions, then the old position. */
void Em36_core_me_mv(ENEMY_WORK *pEm, u8 No) {
    MEDAMA *pMe = &Em36_Me[No];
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
    if (pMe->Tate == pMe->Tate_d) {
        if (abs_s32(pMe->Tate_mv) < 3) {
            pMe->Tate = pMe->Tate_d;
            pMe->Tate_a = 0;
            pMe->Tate_mv = 0;
        }
    }
    if (pMe->Yoko == pMe->Yoko_d) {
        if (abs_s32(pMe->Yoko_mv) < 3) {
            pMe->Yoko = pMe->Yoko_d;
            pMe->Yoko_a = 0;
            pMe->Yoko_mv = 0;
        }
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

/* Blood from parts 0, 4, 5, then 6 and 1, every 8 frames, from the blow that kills it (EM36_ETC_DIE_AFTER_MOVE)
   until the move it is in ends (EM36_ETC_NO_INTERRUPT). */
void Em36_die_wait(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    PARTS_W *pP_ptr;

    if (!(pEm->Free.em36.Etc_flg & EM36_ETC_DIE_AFTER_MOVE)) {
        return;
    }
    if (!(pEm->Free.em36.Etc_flg & EM36_ETC_NO_INTERRUPT)) {
        return;
    }
    Sv0.x = 0x80 - Rnd();
    Sv0.y = 0x80 - Rnd();
    Sv0.z = 0x80 - Rnd();
    /* pP_ptr is set again before each call, as in the game */
    if (!(pEm->anim.b[1] & 7)) {
        pP_ptr = &pEm->pSin_parts_ptr[0];
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0),
                             pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        pP_ptr = &pEm->pSin_parts_ptr[4];
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0),
                             pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        pP_ptr = &pEm->pSin_parts_ptr[5];
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0),
                             pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    }
    if ((pEm->anim.b[1] & 7) == 4) {
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0),
                             pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Sv0.x += 1200;
        Sv0.y += 400;
        Esp_call(((Rnd() & 1) << 16) | (Rnd() * 4 + 0x1FA0),
                             pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
    }
}
