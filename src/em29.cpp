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
#include "em29.h"
#include "em_life.h"

static u32 Hold_info;
static u32 Hold_num;
static u32 Critical_flg;
static u32 Hold_time;
static u32 gEm29PlayerDeadTimer;

void Em29_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_taiki_br(ENEMY_WORK *pEm);
void Em29_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_run_br(ENEMY_WORK *pEm);
void Em29_run(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_fly_br(ENEMY_WORK *pEm);
void Em29_fly(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_hold_br(ENEMY_WORK *pEm);
void Em29_hold(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_fall_br(ENEMY_WORK *pEm);
void Em29_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_die0(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_die1(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Pl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Pl0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

s32 gEm29HoldRumbleTbl[] = {
    0, 60, 90, 120, 150, 170, 190, 190,
    190, 190, 190, 190, 190, 190, 190, 190,
    190, 190, 190, 190, 190, 190, 190, 190,
    190, 190, 190, 190, 190, 190, 190, 190,
    190,
};

ObjMoveFunc Em29_pldm_tbl[] = {
    Em29_Pl00,
    Em29_Pl0f,
};

ObjMoveFunc Em29_routine_0[] = {
    Em29_Init,
    Em29_Move,
    Em29_Die,
    Em29_Die,
    Em29_Scenario,
    NULL,
    NULL,
    Em29_Dead,
};

ObjFunc Em29_mv_br[] = {
    Em29_taiki_br,
    Em29_run_br,
    Em29_fly_br,
    Em29_hold_br,
    Em29_fall_br,
};

ObjMoveFunc Em29_mv[] = {
    Em29_taiki,
    Em29_run,
    Em29_fly,
    Em29_hold,
    Em29_fall,
};

ObjMoveFunc Em29_die[] = {
    Em29_die0,
    Em29_die1,
};

HOLD_TBL Hold_tbl[] = {
    { 8, 245, -306, 10, 0, 0x800, 0xFC00 },
    { 8, 97, -316, -106, 0x2339, 0xFDDE, 0xEFBB },
    { 8, -43, -253, 50, 0x1F3E, 0xFFD7, 0xED1D },
    { 1, 150, -569, -102, 0x1CC, 0x7D0, 0xD62 },
    { 1, 207, -169, 90, 0xF42, 0x870, 0xBA0 },
    { 1, 134, -168, -194, 0xDDA, 0x870, 0xB1E },
    { 1, 182, 0, -40, 0x11C, 0x8EE, 0xBDC },
    { 2, 125, 353, 90, 0x8F, 0x5B4, 0xBE6 },
    { 3, 60, 279, -30, 0x1D, 0x834, 0xBE4 },
    { 5, 120, 256, 80, 0x10D, 0x62C, 0xB42 },
    { 6, 47, 136, -100, 0x45, 0x9DA, 0xBEC },
    { 9, -23, 230, -116, 0xDBB, 0xD58, 0xB3C },
    { 0xA, 80, -30, -50, 0x11D, 0xD1C, 0xD9E },
    { 0xB, -30, -30, -50, 0x85, 0xDF8, 0xC7D },
    { 0xC, -14, -20, -70, 0, 0xB32, 0xBE },
    { 0xD, 19, -4, 40, 0x500, 0x466, 0x754 },
    { 0xD, 82, 206, 37, 0x739, 0x24, 0x3C0 },
    { 0, -208, -674, 65, 0x90F, 0x732, 0x473 },
    { 0, -202, -314, -74, 0x6E9, 0x732, 0x3E7 },
    { 1, -177, -14, 162, 0xA81, 0x732, 0x3BF },
    { 2, 163, -14, -58, 0xF98, 0xD8C, 0xC17 },
    { 3, -180, -194, -8, 4, 0xA2, 0xB81 },
    { 4, -1, -354, -23, 0x40, 0xE5E, 0xC10 },
    { 6, -213, -354, 47, 0xF0B, 0xFDA, 0xBE9 },
    { 7, -23, -354, 47, 0xE2, 0xFDA, 0xBDF },
    { 0xA, 33, -354, 47, 0xFBF, 0xFDA, 0xD33 },
    { 0xD, -34, -214, 35, 0x37, 0xFDA, 0xC2F },
    { 1, -153, -214, -237, 0x195, 0xD32, 0xD51 },
    { 1, 8, -214, 226, 0x221, 0x31E, 0x9E1 },
    { 8, 245, -306, 10, 0, 0x800, 0xFC00 },
    { 8, 97, -316, -106, 0x2339, 0xFDDE, 0xEFBB },
    { 8, -43, -253, 50, 0x1F3E, 0xFFD7, 0xED1D },
};

/* The object's frame: the pad rumbles harder the more of them hold the player; then its routine, the tunnel's two
   ends, its death under a walking player's foot, and the kill once Critical_flg is set. */
void Em129(ENEMY_WORK *pEm) {
    HOLD_TBL *pH = &Hold_tbl[pEm->Free.em29.Target_no];

    if (pEm == G.pEnemy[2] && Hold_num != 0) {
        if (G.Player.Life > 0 && !(G.System_flg & SYS_PL_DEAD)) {
            rumble_add_motor1(1, gEm29HoldRumbleTbl[Hold_num], 0);
            gEm29HoldRumbleTbl[0x20] = 190;
        } else {
            rumble_add_motor1(1, gEm29HoldRumbleTbl[0x20], 0);
            if (G.Cbuf_id != 0 && gEm29HoldRumbleTbl[0x1F] != 0) {
                gEm29HoldRumbleTbl[0x20]--;
            }
            gEm29PlayerDeadTimer++;
        }
    }
    if ((*(s32 *)&pEm->Routine_0 & ~0xFF) == 0x01030100) {
        pEm->M.t.x = pH->Pos_x;
        pEm->M.t.y = pH->Pos_y;
        pEm->M.t.z = pH->Pos_z;
    }
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        Em29_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Em_seq_sound(pEm);
        if (pEm->Free.em29.Attribute & EM29_ATTR_ROAMING) {
            if (pEm->M.t.x > -0x1C84) {
                pEm->M.t.x = -0x1C84;
            }
            if (pEm->M.t.x < -0x6978) {
                pEm->M.t.x = -0x6978;
            }
            if (pEm->L_pl < 0x226 && G.Player.M.t.y - 0x20 < pEm->M.t.y &&
                pEm->Free.em29.Foot_die_flg == 0) {
                if (G.Player.Routine_1 >= 1 && G.Player.Routine_1 < 5) {
                    pEm->Free.em29.Foot_die_flg = 1;
                    pEm->Life = -1;
                    pEm->Free.em29.Attribute |= EM29_ATTR_STEPPED_ON;
                    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
                    if (gEm29PlayerDeadTimer < 160) {
                        rumble_add_motor0(2, 0);
                    }
                    *(s32 *)&pEm->Routine_0 = 0x03000000;
                }
            }
        }
        if (Hold_num < 3) {
            Hold_time = 0;
        }
        if (Critical_flg != 0 && !(pEm->Free.em29.Attribute & EM29_ATTR_LEAPT)) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
        }
        if (pEm->Free.em29.Spark_timer != 0) {
            if (pEm->Free.em29.Spark_timer == 1) {
                Dm_eff_disp_em29(pEm, 6, 0, 0xC00);
            }
            pEm->Free.em29.Spark_timer--;
        }
        Oba_set_ofs(pEm, &G.pEm->M.t);
    }
}

void Em229_Pldm(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em29_Dir_set(ENEMY_WORK *pEm);

/* Sets it up: its own Free fields cleared, parts 2 and 3 hidden, one box 1 wide with At_h 100. */
void Em29_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    struct EM29_FREE *vars;

    G.pPldamage_Em[25] = Em229_Pldm;
    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = 10;
    pEm->Neck_no = 0;
    Critical_flg = Hold_time = Hold_num = Hold_info = 0;
    pEm->Down_cnt = pEm->Sce_flg = pEm->Damage_flg = 0;
    pEm->Free.em29.R = 0;
    pEm->Free.em29.Spd_r = 0;
    pEm->Free.em29.Dest_dir = 0;
    pEm->Free.em29.Attribute = 0;
    pEm->Free.em29.Target_no = 0;
    pEm->Type |= EM_TYPE_AIM_LAST;
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_2;
    vars = &pEm->Free.em29;
    vars->Dest_y = vars->Dest_z = 0;
    pEm->Free.em29.Dest_x = 0;
    pEm->Free.em29.Foot_die_flg = 0;
    pEm->Free.em29.Spark_timer = 0;
    pEm->anim.w = 0x01000000;
    Joint_move(pEm, Kan, Seq, 0x100);
    pParts[2].Be_flg = 0;
    pParts[3].Be_flg = 0;
    pEm->Super_vector.y = 0xC00;
    pEm->Super_vector.x = 0;
    pEm->Super_vector.z = 0;
    pEm->Be_flg |= EM_BE_TURN_BY_SUPER;
    pEm->Super_matrix = gIdentityMatrix;
    pEm->nOba = 1;
    pEm->Atd[0].At_h = 100;
    pEm->Atd[0].Ofs_z = pEm->Atd[0].Ofs_y = pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].At_d = pEm->Atd[0].D = pEm->Atd[0].At_w = pEm->Atd[0].W = 1;
    pEm->Eff_at_r = 800;
    Em_init_super(pEm);
    pEm->Cdir.y = Rnd() * 16;
    pEm->Cdir.z = 0;
    Em29_Dir_set(pEm);
    pEm->Be_flg |= EM_BE_HITTABLE_ALL | EM_BE_THROUGH_CHARACTERS;
    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->M.t);
}

void Em29_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em29_mv_br[pEm->Routine_1](pEm);
    Em29_mv[pEm->Routine_1](pEm, Kan, Seq);
}

/* No checks: Em29_taiki ends the routine itself. */
void Em29_taiki_br(ENEMY_WORK *pEm) {

}

void Em29_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em29.Attribute |= EM29_ATTR_ROAMING;
    switch (pEm->Routine_2) {
    case 0:
        if (Mot_play(pEm, 1, 0, 0) == 0) {
            break;
        }
        if (Rnd() & 2) {
            pEm->Routine_2++;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    case 1:
        if ((pEm->Routine_2 -= Mot_play(pEm, 0, 0, 0)) == 0) {
            break;
        }
        if (!(Rnd() & 2)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        } else {
            pEm->Routine_2--;
        }
        break;
    }
}

/* No checks: Em29_run ends the routine itself. */
void Em29_run_br(ENEMY_WORK *pEm) {

}

/* Crawls on the tunnel's round wall, its place on it the angle R, toward one random heading after another. Between
   two, one time in four, it waits (routine 0) or, high on the wall, may leap at the player (2). */
void Em29_run(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Spd;
    s32 turn;

    pEm->Free.em29.Attribute |= EM29_ATTR_ROAMING;
    switch (pEm->Routine_2) {
    case 0:
        pEm->Free.em29.R = Direction_ck(-0x6270, -0x708, pEm->M.t.z, pEm->M.t.y);
        pEm->Spd.v.x = 0;
        pEm->Routine_2++;
    case 1:
        if (!(Rnd() & 3)) {
            if (pEm->M.t.y < -0x708 && !(Rnd() & 3)) {
                *(s32 *)&pEm->Routine_0 = 0x01020000;
                return;
            }
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            return;
        }
        if ((Rnd() & 3) == 2) {
            Snd_se_enem(0, pEm);
        }
        pEm->Free.em29.Dest_dir = pEm->Cdir.y - 0x400 + Rnd() * 8;
        pEm->Routine_2++;
    case 2:
        if (pEm->Spd.v.x < 0x8C) {
            pEm->Spd.v.x += 0x14;
        }
        Spd.z = pEm->Spd.v.x;
        Spd.x = 0;
        Spd.y = 0;
        turn = Goto01_ck(pEm, pEm->Free.em29.Dest_dir, 0x20);
        if ((s16)turn == 0) {
            pEm->Routine_2 = 1;
        }
        pEm->Cdir.y += turn;
        Rot_vector(pEm->Cdir.y, &Spd, &Spd);
        pEm->Free.em29.Spd_r = Spd.z * 0x64000 / 1130400;
        pEm->Free.em29.R = (pEm->Free.em29.R + pEm->Free.em29.Spd_r) & 0xFFF;
        pEm->M.t.x += Spd.x;
        pEm->M.t.z = rcos(pEm->Free.em29.R) * 0x708 / 4096 - 0x6270;
        pEm->M.t.y = -(rsin(pEm->Free.em29.R) * 0x708) / 4096 - 0x708;
        pEm->Super_vector.y = 0xC00;
        pEm->Super_vector.z = 0xC00 - pEm->Free.em29.R;
        RotMatrix(&pEm->Super_vector, pEm->pSuper);
        break;
    }
}

/* No checks: Em29_fly ends the routine itself. */
void Em29_fly_br(ENEMY_WORK *pEm) {

}

s32 Em29_sel_hold(void);

/* Leaps for a free place on the player (Em29_sel_hold): within 200 of it it holds on (routine 3) and the player
   starts its routine while held, or its death once Hold_time is past 225. After 90 frames, back at the tunnel's
   wall, it gives up and waits (0). */
void Em29_fly(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    MATRIX Tmp_m2;
    MATRIX Tmp_m;
    VECTOR Vec; // never used
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    s32 z;
    s32 y;
    s32 r;

    pEm->Free.em29.Attribute |= EM29_ATTR_ROAMING;
    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(3, pEm);
        pParts[2].Be_flg = PARTS_BE_ACTIVE;
        pParts[3].Be_flg = PARTS_BE_ACTIVE;
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Spd.v.x = 0;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Free.em29.Target_no = Em29_sel_hold();
        pEm->Free.em29.Attribute |= EM29_ATTR_LEAPT;
        pEm->Routine_2++;
    case 1:
        if (Mot_play(pEm, 2, 0, 0) != 0) {
            Em_init_super(pEm);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x800);
            pEm->Timer0 = 0;
            pEm->Be_flg |= EM_BE_SE_SECOND_HALF;
            pEm->Routine_2++;
        }
        break;
    case 2: {
        HOLD_TBL *pH;
        PARTS_W *pPl_Parts;

        Mot_play(pEm, 3, 0, 0);
        z = -0x6270 - pEm->M.t.z;
        y = -0x708 - pEm->M.t.y;
        r = SquareRoot0(z * z + y * y);
        pEm->Timer2++;
        if (pEm->Timer2 == 16) {
            pEm->Timer2 = 0;
            Snd_se_enem(3, pEm);
        }
        if (r > 1800) {
            if ((pEm->Free.em29.Attribute & EM29_ATTR_HELD) || pEm->Timer0 >= 90) {
                pEm->Free.em29.Attribute &= ~EM29_ATTR_HELD;
                Em29_Dir_set(pEm);
                pParts[2].Be_flg = 0;
                pParts[3].Be_flg = 0;
                pEm->Free.em29.Attribute &= ~EM29_ATTR_LEAPT;
                Hold_info &= ~(1 << pEm->Free.em29.Target_no);
                pEm->Be_flg &= ~EM_BE_SE_SECOND_HALF;
                *(s32 *)&pEm->Routine_0 = 0x01000000;
                return;
            }
            pEm->Spd.v.y = 0;
            pEm->M.t.z = -0x6270 - z * 1800 / r;
            pEm->M.t.y = -0x708 - y * 1800 / r;
        }
        if (pEm->Timer0 < 90) {
            pEm->Timer0++;
        }
        pH = &Hold_tbl[pEm->Free.em29.Target_no];
        pPl_Parts = G.Player.pSin_parts_ptr;
        RotMatrix((SVECTOR *) &pH->Dir_x, &Tmp_m);
        Tmp_m.t.x = pH->Pos_x;
        Tmp_m.t.y = pH->Pos_y;
        Tmp_m.t.z = pH->Pos_z;
        CompM(&pPl_Parts[pH->Parts_no].Workm, &Tmp_m, &Tmp_m2);
        pEm->Free.em29.Dest_x = Tmp_m2.t.x;
        pEm->Free.em29.Dest_y = Tmp_m2.t.y;
        pEm->Free.em29.Dest_z = Tmp_m2.t.z;
        if (SquareRoot0((pEm->M.t.x - Tmp_m2.t.x) * (pEm->M.t.x - Tmp_m2.t.x) +
                        (pEm->M.t.z - Tmp_m2.t.z) * (pEm->M.t.z - Tmp_m2.t.z)) < 200 &&
              abs_s32(pEm->M.t.y - pEm->Free.em29.Dest_y) < 200) {
            pEm->Free.em29.Attribute = (pEm->Free.em29.Attribute | EM29_ATTR_HELD) & ~EM29_ATTR_ROAMING;
            Hold_num++;
            if (G.Player.Damage_cnt == 0) {
                G.Player.Routine_0 = 5;
                G.Player.Routine_1 = 0;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                *(s16 *)&G.Player.Routine_2 = 0;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                if ((u32) Hold_time > 225) {
                    *(s32 *)&G.Player.Routine_0 = 0x03000000;
                    G.Player.Life = -1;
                    G.Player.Damage_cnt = DAMAGE_NO_HIT;
                    Critical_flg = 1;
                    G.System_flg |= SYS_PL_DEAD;
                }
            }
            *(s32 *)&pEm->Routine_0 = 0x01030000;
            pEm->Be_flg &= ~EM_BE_SE_SECOND_HALF;
            if (gEm29PlayerDeadTimer < 160) {
                rumble_add_motor0(4, 0);
                rumble_add_motor1_ramp(12, 140, 50, 1);
            }
        } else {
            if (!(pEm->Free.em29.Attribute & EM29_ATTR_HELD) && pEm->Timer0 < 90) {
                Goto00(pEm, pEm->Free.em29.Dest_x, pEm->Free.em29.Dest_z, 0x40);
                y = pEm->Free.em29.Dest_y - (pEm->M.t.y + pEm->Spd.v.y);
                if (y > 100) {
                    y = 100;
                }
                if (y < -100) {
                    y = -100;
                }
                pEm->Spd.v.y = y;
            } else {
                pEm->Spd.v.y++;
            }
            pEm->M.t.y += pEm->Spd.v.y;
            if (pEm->Spd.v.x < 200) {
                pEm->Spd.v.x += pEm->Timer1++;
            }
            Add_speedXZ(pEm, 0);
        }
        break;
    }
    }
}

/* No checks: Em29_hold ends the routine itself. */
void Em29_hold_br(ENEMY_WORK *pEm) {

}

void Em29_hold(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = G.Player.pSin_parts_ptr;
    HOLD_TBL *pH = &Hold_tbl[pEm->Free.em29.Target_no];

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(3, pEm);
        pEm->Be_flg |= EM_BE_PLACE_BY_SUPER | EM_BE_TURN_BY_SUPER;
        pEm->Cdir.x = pH->Dir_x;
        pEm->Cdir.y = pH->Dir_y;
        pEm->Cdir.z = pH->Dir_z;
        pEm->pSuper = &pParts[pH->Parts_no].Workm;
        pEm->Timer0 = (Rnd() >> 4) + 0x5A;
        pEm->Routine_2++;
    case 1:
        pEm->M.t.x = pH->Pos_x;
        pEm->M.t.y = pH->Pos_y;
        pEm->M.t.z = pH->Pos_z;
        Mot_play(pEm, 2, 0, 0);
        if (G.Padd1_trg != 0 || gStickDirsTrg != 0) {
            pEm->Timer0 -= 8;
        } else {
            pEm->Timer0 -= 1;
        }
        if (pEm->Timer0 < 0 && Critical_flg == 0) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
            if (--Hold_num == 0) {
                G.Player.Routine_0 = 1;
                G.Player.Routine_1 = 0;
                *(s16 *)&G.Player.Routine_2 = 0;
            }
        }
        break;
    }
    if (Hold_num >= 3) {
        Hold_time++;
    }
}

/* No checks: Em29_fall ends the routine itself. */
void Em29_fall_br(ENEMY_WORK *pEm) {

}

/* Shaken off: falls from its place on the player, turning upright, frees the place (Hold_info) and waits on the
   ground (routine 0). */
void Em29_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    SVECTOR Vec = { 20, 0, 0 }; // never used
    MATRIX Tmp_m;
    MATRIX Tmp_m2;
    s32 dir;
    s16 Gnd;

    switch (pEm->Routine_2) {
    case 0: {
        VECTOR Vec; // never used
        HOLD_TBL *pH = &Hold_tbl[pEm->Free.em29.Target_no];
        PARTS_W *pPl_Parts;

        pEm->Be_flg &= ~EM_BE_PLACE_BY_SUPER;
        pPl_Parts = G.Player.pSin_parts_ptr;
        RotMatrix((SVECTOR *) &pH->Dir_x, &Tmp_m);
        Tmp_m.t.x = pH->Pos_x;
        Tmp_m.t.y = pH->Pos_y;
        Tmp_m.t.z = pH->Pos_z;
        CompM(&pPl_Parts[pH->Parts_no].Workm, &Tmp_m, &Tmp_m2);
        pEm->M.t.x = Tmp_m2.t.x;
        pEm->M.t.y = Tmp_m2.t.y;
        pEm->M.t.z = Tmp_m2.t.z;
        dir = Direction_ck(G.Player.M.t.x, G.Player.M.t.z, pEm->M.t.x, pEm->M.t.z);
        pEm->Spd.v.x = 50;
        pEm->Spd.v.z = 0;
        Rot_vector(dir, &pEm->Spd.v, &pEm->Spd.v);
        pEm->Cdir.x = 0;
        pEm->Cdir.y = 0;
        pEm->Cdir.z = 0;
        pEm->pSuper = &pEm->Super_matrix;
        Em_init_super(pEm);
        pEm->Timer0 = 0;
        pEm->Spd.v.y = 20;
        pEm->Routine_2++;
    }
    case 1:
        Add_speedXZ(pEm, 0);
        pEm->Timer0 += 2;
        pEm->Spd.v.y += pEm->Timer0;
        pEm->M.t.y += pEm->Spd.v.y;
        if (abs_s32(pEm->Super_vector.z - 0xC00) > 16) {
            if (pEm->Super_vector.z < 0xC00) {
                pEm->Super_vector.z -= 16;
            } else {
                pEm->Super_vector.z += 16;
            }
            RotMatrix(&pEm->Super_vector, pEm->pSuper);
        }
        Gnd = Sca_get_ground(&pEm->M.t, 1, SCA_ID_STOPS_ENEMIES, 0);
        if (Ground_in_pos < Gnd) {
            Gnd = Ground_in_pos;
        }
        if (pEm->M.t.y >= Gnd) {
            Snd_se_enem(1, pEm);
            pEm->M.t.y = Gnd;
            Em29_Dir_set(pEm);
            pParts[2].Be_flg = 0;
            pParts[3].Be_flg = 0;
            pEm->Free.em29.Attribute &= ~EM29_ATTR_LEAPT;
            Hold_info &= ~(1 << pEm->Free.em29.Target_no);
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

/* Picks the death (Damage_no): 1 when the player's foot is on it (Attribute's 4), else 0. */
void Em29_die_ck(ENEMY_WORK *pEm) {
    if (pEm->Free.em29.Attribute & EM29_ATTR_STEPPED_ON) {
        pEm->Damage_no = 1;
    } else {
        pEm->Damage_no = 0;
    }
}

void Em29_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        Dm_eff_em29(pEm, pEm->Routine_1);
        pEm->Routine_1 = 0xFF;
        Em29_die_ck(pEm);
    }
    Em29_die[pEm->Damage_no](pEm, Kan, Seq);
}

void Em29_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em29_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Shot: drops to the ground, turning upright, and slides down the tunnel's wall until it stops. */
void Em29_die0(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    s16 Gnd;

    switch (pEm->Routine_2) {
    case 4:
        break;
    case 0:
        pEm->Timer0 = 0;
        pEm->Spd.v.y = 50;
        pEm->Routine_2++;
    case 1:
        pEm->Timer0 += 2;
        pEm->Spd.v.y += pEm->Timer0;
        pEm->M.t.y += pEm->Spd.v.y;
        if (abs_s32(pEm->Super_vector.z - 0xC00) > 16) {
            if (pEm->Super_vector.z < 0xC00) {
                pEm->Super_vector.z -= 16;
            } else {
                pEm->Super_vector.z += 16;
            }
            RotMatrix(&pEm->Super_vector, pEm->pSuper);
        }
        Gnd = Sca_get_ground(&pEm->M.t, 1, SCA_ID_STOPS_ENEMIES, 0);
        if (Ground_in_pos < Gnd) {
            Gnd = Ground_in_pos;
        }
        if (Gnd >= -0x1C1F && pEm->M.t.y >= Gnd) {
            pEm->M.t.y = Gnd;
            pParts[2].Be_flg = PARTS_BE_ACTIVE;
            pParts[3].Be_flg = PARTS_BE_ACTIVE;
            pEm->Spd.v.y = 20;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->Routine_2 += Mot_play(pEm, 4, 0, 0);
    case 3:
        pEm->M.t.y += pEm->Spd.v.y;
        Em29_Dir_set(pEm);
        if (pEm->M.t.z == pEm->Old_z) {
            pEm->Routine_2++;
        }
        break;
    }
}

/* Trodden on: sound 2, an effect, and animation 4's first frame for good. */
void Em29_die1(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(2, pEm);
        Svec.x = pEm->M.t.x;
        Svec.y = pEm->M.t.y;
        Svec.z = pEm->M.t.z;
        pParts[2].Be_flg = PARTS_BE_ACTIVE;
        pParts[3].Be_flg = PARTS_BE_ACTIVE;
        Esp_call(0x100C00, 0, &gIdentityMatrix, &Svec);
        pEm->Routine_2++;
    case 1:
        pEm->anim.b[1] = 0;
        Mot_play(pEm, 4, 0, 0);
        break;
    }
}

/* The player's routine while held (G.pPldamage_Em): Em29_Pl0f for a player with Id 0x0F, else Em29_Pl00. */
void Em229_Pldm(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 i = G.Player.Id == 0xF;
    Em29_pldm_tbl[i](pEm, Kan, Seq);
}

void Em29_Pl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0;
        Snd_se_stad(0x4000001, &pEm->M.t);
        pEm->Routine_2++;
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->anim.w = 0x1000000;
            pEm->Routine_2++;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x400);
        break;
    }
}

/* The held player with Id 0x0F: animation 0x0F of the room's table over and over, with a sound at the start. */
void Em29_Pl0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF000000;
        Snd_se_stad(0x4000001, &pEm->M.t);
        pEm->Routine_2++;
    case 1:
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        break;
    }
}

/* Puts it back on the tunnel's round wall, at the angle R where it is now, and turns Super_matrix to stand on it. */
void Em29_Dir_set(ENEMY_WORK *pEm) {
    pEm->Free.em29.R = Direction_ck(-0x6270, -0x708, pEm->M.t.z, pEm->M.t.y);
    pEm->M.t.z = rcos(pEm->Free.em29.R) * 0x708 / 4096 - 0x6270;
    pEm->M.t.y = -(rsin(pEm->Free.em29.R) * 0x708) / 4096 - 0x708;
    pEm->Super_vector.y = 0xC00;
    pEm->Super_vector.z = 0xC00 - pEm->Free.em29.R;
    RotMatrix(&pEm->Super_vector, pEm->pSuper);
}

/* Picks a free entry of Hold_tbl and marks it in Hold_info: 32 random tries, then the first free one. */
s32 Em29_sel_hold(void) {
    u32 i;
    u32 Randam;
    u32 Flg;

    for (i = 0; i < 32; i++) {
        Randam = Rnd() >> 3;
        Flg = 1 << Randam;
        if (!(Hold_info & Flg)) {
            Hold_info |= Flg;
            return Randam;
        }
    }

    Flg = 1;
    for (Randam = 0; Randam < 32; Randam++) {
        if (!(Hold_info & Flg)) {
            Hold_info |= Randam; /* sic: the index, not its bit Flg */
            return Randam;
        }
        Flg <<= 1;
    }
}

void Dm_eff_em29(ENEMY_WORK *pEm, u32 Wep_no) {
    switch (Wep_no) {
    case ITEM_KNIFE:
    case ITEM_BOW_GUN:
        break;
    case ITEM_HAND_GUN_VP70:
    case ITEM_HAND_GUN_BROWNING:
    case ITEM_C_HAND_GUN:
    case ITEM_MAGNUM:
    case ITEM_C_MAGNUM:
    case ITEM_SHOTGUN:
    case ITEM_C_SHOTGUN:
        Dm_eff_disp_em29(pEm, 0, 16, 0x1000);
        break;
    case ITEM_G_LAUNCHER_ACID:
        Dm_eff_disp_em29(pEm, 4, 9, 0x800);
        break;
    case ITEM_COLT_SAA:
        Dm_eff_disp_em29(pEm, 0, 16, 0x1000);
        break;
    case ITEM_SPARK_SHOT:
        pEm->Free.em29.Spark_timer = 7;
        break;
    case ITEM_S_MACHINE_GUN:
        Dm_eff_disp_em29(pEm, 0, 16, 0x1000);
        break;
    case ITEM_GATLING_GUN:
        Dm_eff_disp_em29(pEm, 0, 16, 0x1000);
        break;
    case ITEM_G_LAUNCHER_GRENADE:
    case ITEM_G_LAUNCHER_FLAME:
    case ITEM_FLAMETHROWER:
    case ITEM_R_LAUNCHER:
    case ITEM_MACHINE_GUN:
        Dm_eff_disp_em29(pEm, 5, 4, 0x1300);
        break;
    }
}

/* Starts effect Id of kind Type and size Z on its first part, in a random direction. */
void Dm_eff_disp_em29(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Z) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    SVECTOR Sv = { 0 };

    Esp_call((Id << 24) | (Type << 16) | Z, (s8)Rnd() << 4, &pParts->Workm, &Sv);
}

/* Lets the part drop off (Parts_bomb), or hides it when the violence setting is low or medium (without
   OPTION_VIOLENCE_HIGH). Called by nothing. */
void Dm_eff_explosion(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    if (G.options & OPTION_VIOLENCE_HIGH) {
        pP_ptr->Be_flg |= PARTS_BE_THROWN;
    } else {
        pP_ptr->Be_flg = 0;
    }
    pP_ptr->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
    pP_ptr->Free.bomb.Cnt0 = 0;
    pP_ptr->Free.bomb.V0_z = 0;
    pP_ptr->Free.bomb.V0_y = -10;
    pP_ptr->Free.bomb.G = 0;
    pP_ptr->Free.bomb.Gxz = 0;
}
