#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "em27.h"
#include "em_life.h"

void Em27_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv00_br(ENEMY_WORK *pEm);
void Em27_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv01_br(ENEMY_WORK *pEm);
void Em27_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv02_br(ENEMY_WORK *pEm);
void Em27_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv03_br(ENEMY_WORK *pEm);
void Em27_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv04_br(ENEMY_WORK *pEm);
void Em27_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv05_br(ENEMY_WORK *pEm);
void Em27_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv06_br(ENEMY_WORK *pEm);
void Em27_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_mv07_br(ENEMY_WORK *pEm);
void Em27_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em27_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em27_routine_0[] = {
    Em27_Init,
    Em27_Move,
    Em27_Damage,
    Em27_Die,
    Em27_Scenario,
    NULL,
    NULL,
    Em27_Dead,
};

ObjFunc Em27_mv_br_type00[] = {
    Em27_mv00_br,
    Em27_mv01_br,
    Em27_mv02_br,
    Em27_mv03_br,
    Em27_mv04_br,
    Em27_mv05_br,
    Em27_mv06_br,
    Em27_mv07_br,
};

ObjMoveFunc Em27_mv_type00[] = {
    Em27_mv00,
    Em27_mv01,
    Em27_mv02,
    Em27_mv03,
    Em27_mv04,
    Em27_mv05,
    Em27_mv06,
    Em27_mv07,
};

ObjMoveFunc Em27_die[] = {
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
    Em27_die00,
};

ObjMoveFunc Pldamage_Em27_tbl[] = {
    Em27_pldm00,
};

ObjMoveFunc Pldie_Em27_tbl[] = {
    NULL,
};

/* The object's step routine through its table, then its history shift: Drf[0..3] take Drf[1..4], Drf[3]
   then Drf[6], Drf[6] Drf[7], Drf[7] the y angle. Drf[3] is written twice, and Drf[4] gets its own value
   back. */
void Em127(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt -= 1;
        }
        Em27_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        pEm->Free.em27.Drf[0] = pEm->Free.em27.Drf[1];
        pEm->Free.em27.Drf[1] = pEm->Free.em27.Drf[2];
        pEm->Free.em27.Drf[2] = pEm->Free.em27.Drf[3];
        pEm->Free.em27.Drf[3] = pEm->Free.em27.Drf[4];
        pEm->Free.em27.Drf[4] = pEm->Free.em27.Drf[3];
        pEm->Free.em27.Drf[3] = pEm->Free.em27.Drf[6];
        pEm->Free.em27.Drf[6] = pEm->Free.em27.Drf[7];
        pEm->Free.em27.Drf[7] = pEm->Cdir.y;
        Em_seq_sound(pEm);
        Oba_set_ofs(pEm, &pEm->M.t);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
}

/* The enemy's first frame, then by the number in Type: EM27_TYPE_HIDDEN and EM27_TYPE_RIDES start with all ten parts
   hidden (RIDES also gives enemy 2 its pSub1 animations), EM27_TYPE_COMES_OUT starts at the place of enemy 2's part
   4, EM27_TYPE_CRAWLS has a point more of life. nOba is written twice, as in the game. */
void Em27_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    SVECTOR Sv1; /* never used */
    MATRIX M; /* never used */
    PARTS_W *pP_ptr;
    u32 i;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Spd.v.x = 0x96;
    pEm->Life = (Rnd() & 1) + 1;
    pEm->Spd.v.x = 0x50;
    pEm->Atd[0].Ofs_y = -200;
    pEm->Atd[0].At_w = 200;
    pEm->Atd[0].At_h = 200;
    pEm->Atd[0].At_d = 200;
    pEm->Atd[0].W = 200;
    pEm->Atd[0].D = 200;
    pEm->nOba = 1;
    pEm->Eff_at_r = 300;
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_1;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 0;
    pEm->Free.em27.Etc_flg = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->nOba = 1;
    pEm->anim.w = 0;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    pEm->Type |= EM_TYPE_AIM_LAST;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW;
    Joint_move(pEm, Kan, Seq, 0x100);
    Kage_work_set(&pEm->pKage_work, 0, 0x012C0190, 0, &pEm->pSin_parts_ptr->Workm.t);
    if (!(pEm->Type & EM_TYPE_NUMBER_MASK)) {
        pEm->nOba = 0;
        pEm->Be_flg &= ~EM_BE_HITTABLE_LOW;
        pEm->Type |= EM_TYPE_NO_TARGET;
        pEm->pKage_work->Be_flg |= KAGE_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 10;
        do {
            i--;
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        } while (i != 0);
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM27_TYPE_RIDES) {
        pEm->Routine_1 = 3;
        pEm->Routine_2 = 0;
        G.pEnemy[2]->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.pEnemy[2]->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pEm->Be_flg &= ~EM_BE_HITTABLE_LOW;
        pEm->nOba = 0;
        pEm->Type |= EM_TYPE_NO_TARGET;
        pEm->pKage_work->Be_flg |= KAGE_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 10;
        do {
            i--;
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        } while (i != 0);
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM27_TYPE_COMES_OUT) {
        pEm->Routine_1 = 6;
        pEm->Be_flg &= ~EM_BE_HITTABLE_LOW;
        pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[5].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[9].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[1].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[4];
        Sv.x = 0;
        Sv.y = 50;
        Sv.z = 0;
        ApplyMatrixSV((MATRIX *) &pP_ptr->Workm, &Sv, &Sv);
        pEm->M.t.x = Sv.x + pP_ptr->Workm.t.x;
        pEm->M.t.y = Sv.y + pP_ptr->Workm.t.y;
        pEm->M.t.z = Sv.z + pP_ptr->Workm.t.z;
        pEm->Be_flg |= EM_BE_SCALED;
        pEm->Size = 0x800;
        pEm->Damage_cnt = DAMAGE_NO_HIT;
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM27_TYPE_CRAWLS) {
        pEm->Routine_1 = 1;
        pEm->Life = (Rnd() & 1) + 2;
    }
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em227;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em127;
}

void Em27_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em27_Move_type00(pEm, Kan, Seq);
}

void Em27_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em27_mv_br_type00[pEm->Routine_1](pEm);
    Em27_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Empty: in routine 0 it does nothing. */
void Em27_mv00_br(ENEMY_WORK *pEm) {

}

/* Empty: in routine 0 it does nothing. */
void Em27_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Leaps (routine 2) when the player is within 3000 and straight ahead. */
void Em27_mv01_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;
    s16 r = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);

    if (LL < 3000 && r == 0) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
    }
}

/* Crawls toward Dest_x, Dest_z, weaving (Timer1), faster and slower by turns. Every 20 to 51 frames, by chance, it
   stops (routine 5) or lies in wait (7). A player walking within 400 crushes it. */
void Em27_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Add;
    SVECTOR Sv;
    SVECTOR Sv1;
    MATRIX M;

    if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP))) {
        *(s32 *)&pEm->Routine_0 = 0x03010100;
        pEm->Damage_no = 0;
        pEm->Spd.v.x = 0;
        Esp_call(0x81FA0, Rnd() * 16, &pEm->M, 0);
        Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
        Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x09000000;
        pEm->Timer0 = 0;
        rumble_add_motor0(1, 0);
        rumble_add_motor1(5, 0x50, 0);
        return;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 1;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Timer0 = (Rnd() & 0x1F) + 20;
    case 1:
        pEm->Spd.v.x -= 10;
        if (pEm->Spd.v.x < 30) {
            pEm->Spd.v.x = 30;
        }
        if (pEm->Spd.v.x > 120) {
            pEm->Spd.v.x -= 30;
        }
        if (--pEm->Timer2 == -1) {
            pEm->Timer2 = (Rnd() & 0xF) + 10;
            pEm->Timer3 = pEm->Timer2 >> 1;
        }
        if (pEm->Timer2 > pEm->Timer3) {
            pEm->Spd.v.x += pEm->Timer2 * 3;
        } else {
            pEm->Spd.v.x -= 20;
        }
        Add = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        if (!(Rnd() & 3)) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, -((Rnd() & 1) * 32));
        }
        if (Add > 0) {
            pEm->Timer1 += 4;
            if (pEm->Timer1 < -64) {
                pEm->Timer1 += 8;
            }
            if (pEm->Timer1 < -128) {
                pEm->Timer1 += 16;
            }
            if (pEm->Timer1 < -256) {
                pEm->Timer1 += 16;
            }
        }
        if (Add < 0) {
            pEm->Timer1 -= 4;
            if (pEm->Timer1 > -64) {
                pEm->Timer1 -= 8;
            }
            if (pEm->Timer1 > 128) {
                pEm->Timer1 -= 16;
            }
            if (pEm->Timer1 > 256) {
                pEm->Timer1 -= 16;
            }
        }
        pEm->Cdir.y += pEm->Timer1;
        Sv.x = 0;
        Sv.y = pEm->Free.em27.Drf[0];
        Sv.z = 0;
        RotMatrix(&Sv, &M);
        Sv.x = pEm->Spd.v.x;
        Sv.y = 0;
        Sv.z = 0;
        ApplyMatrixSV(&M, &Sv, &Sv1);
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->M.t.x += Sv1.x;
        pEm->M.t.z += Sv1.z;
        if (pEm->Timer0 == 0 || --pEm->Timer0 == 0) {
            if (Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x01050000;
                if (Rnd() & 1) {
                    *(s32 *)&pEm->Routine_0 = 0x01070000;
                }
            }
            pEm->Timer0 = (Rnd() & 0x1F) + 20;
        }
        break;
    }
}

/* No checks: Em27_mv02 ends the routine itself. */
void Em27_mv02_br(ENEMY_WORK *pEm) {

}

/* Leaps at the player: within 700 of it, if it can be hurt, it climbs it (routine 4). Landing, it crawls on (1) or,
   half the time, lies in wait (7). */
void Em27_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w =0x02000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.y = -180;
        pEm->Spd.v.x += 200;
        if (pEm->Spd.v.x > 300) {
            pEm->Spd.v.x = 300;
        }
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x28);
        Joint_move(pEm, Kan, Seq, 0x200);
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd.v.y += pEm->Timer0 * 15;
        if (pEm->Spd.v.y > 0 && pEm->Timer1 == 0) {
            pEm->Timer1 = 1;
            pEm->anim.w =0x03000700;
        }
        pEm->Timer0++;
        if (pEm->Ground < pEm->M.t.y) {
            pEm->M.t.y = pEm->Ground;
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Spd.v.x -= 150;
            if (Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
            }
        }
        if (pEm->L_pl < 700 && G.Player.Damage_cnt == 0) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
        }
        break;
    }
}

/* No checks: Em27_mv03 ends the routine itself. */
void Em27_mv03_br(ENEMY_WORK *pEm) {

}

/* Ride host: on enemy 2, moving with its first part (steps 2, 6 and 7), then down to the ground (8, 9) and away
   toward the point (Sce_free0, Sce_free1). Each step that follows enemy 2 has its own copy of the same tail. */
void Em27_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv;
    SVECTOR Sv1;
    u8 Em27_mv03_tbl[8] = { 4, 4, 5, 4, 5, 5, 4, 5 };
    MATRIX M;
    PARTS_W *pP_ptr;
    u32 i;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000700;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 5;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->Sce_free0 & EM27_SCE_START) {
            G.pEnemy[2]->Routine_0 = 8;
            G.pEnemy[2]->Routine_1 = 0;
            G.pEnemy[2]->Routine_2 = 0;
            pEm->Routine_2 = 2;
            pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[9].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        }
        break;
    case 2:
        if (--pEm->Timer0 == -1) {
            pEm->anim.b[0] = Em27_mv03_tbl[Rnd() & 7];
            pEm->anim.b[2] = 7;
            pEm->Timer0 = (Rnd() & 7) | 8;
            Esp_call(0x107D0, pEm->Cdir.y, &pEm->pSin_parts_ptr[4].Workm, 0);
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        Sv0.x = 0;
        Sv0.y = -400;
        Sv0.z = -200;
        ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);
        pEm->M.t.x = Sv0.x + G.pEnemy[2]->pSin_parts_ptr->Workm.t.x;
        pEm->M.t.y = Sv0.y + G.pEnemy[2]->pSin_parts_ptr->Workm.t.y;
        pEm->M.t.z = Sv0.z + G.pEnemy[2]->pSin_parts_ptr->Workm.t.z;
        pEm->Cdir.y = G.pEnemy[2]->Cdir.y;
        break;
    case 3:
        pEm->pSin_parts_ptr[5].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[9].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->Routine_2 = 4;
        pEm->anim.w = 0;
        Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 5:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Routine_2 = 6;
        pEm->anim.w = 0x06000700;
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        for (i = 10; i != 0; i--) {
            pP_ptr->Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        }
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(0x20FA0, pEm->Cdir.y, &pP_ptr->Workm, 0);
        /* fallthrough */
    case 6:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->anim.w = 0x0E000700;
            pEm->Routine_2 = 8;
        }
        pEm->Timer0 += pEm->Spd.v.x;
        pEm->Timer1 += pEm->Spd.v.y;
        Sv0.x = pEm->Timer0 + 100;
        Sv0.y = pEm->Timer1;
        Sv0.z = -100;
        ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);
        pEm->M.t.x = Sv0.x + G.pEnemy[2]->pSin_parts_ptr->Workm.t.x;
        pEm->M.t.y = Sv0.y + G.pEnemy[2]->pSin_parts_ptr->Workm.t.y;
        pEm->M.t.z = Sv0.z + G.pEnemy[2]->pSin_parts_ptr->Workm.t.z;
        pEm->Cdir.y = G.pEnemy[2]->Cdir.y;
        break;
    case 7:
        Joint_move(pEm, Kan, Seq, 0x200);
        Sv0.x = pEm->Timer0 + 100;
        Sv0.y = pEm->Timer1;
        Sv0.z = -100;
        ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);
        pEm->M.t.x = Sv0.x + G.pEnemy[2]->pSin_parts_ptr->Workm.t.x;
        pEm->M.t.y = Sv0.y + G.pEnemy[2]->pSin_parts_ptr->Workm.t.y;
        pEm->M.t.z = Sv0.z + G.pEnemy[2]->pSin_parts_ptr->Workm.t.z;
        pEm->Cdir.y = G.pEnemy[2]->Cdir.y;
        break;
    case 8:
        pEm->Spd.v.y = 100;
        pEm->Spd.v.x = 300;
        pEm->Spd.v.z = 0;
        pEm->Timer0 = 0;
        pEm->Routine_2 = 9;
        pEm->anim.w = 0x03000700;
        pP_ptr = pEm->pSin_parts_ptr;
        Esp_call(0x10FA0, pEm->Cdir.y, &pP_ptr->Workm, 0);
        Esp_call(0x1388, pEm->Cdir.y, &pP_ptr->Workm, 0);
        /* fallthrough */
    case 9:
        Joint_move(pEm, Kan, Seq, 0x200);
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd.v.y += pEm->Timer0 * 15;
        pEm->Timer0++;
        if (pEm->Ground < pEm->M.t.y) {
            pEm->M.t.y = pEm->Ground;
            pEm->Routine_2 = 10;
        }
        break;
    case 10:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 11;
        pEm->Spd.v.x = 80;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Timer0 = (Rnd() & 0x1F) + 20;
        /* fallthrough */
    case 11:
        Goto00(pEm, pEm->Sce_free0, pEm->Sce_free1, 0x10);
        if (pEm->Spd.v.x < 60) {
            pEm->Spd.v.x = 60;
        }
        if (pEm->Spd.v.x > 150) {
            pEm->Spd.v.x -= 30;
        }
        if (--pEm->Timer2 == -1) {
            pEm->Timer2 = 10;
            pEm->Timer3 = 5;
        }
        if (pEm->Timer2 > pEm->Timer3) {
            pEm->Spd.v.x += pEm->Timer2 * 4;
        } else {
            pEm->Spd.v.x -= 40;
        }
        Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        Sv.x = 0;
        Sv.y = pEm->Free.em27.Drf[0];
        Sv.z = 0;
        RotMatrix(&Sv, &M);
        Sv.x = pEm->Spd.v.x;
        Sv.y = 0;
        Sv.z = 0;
        ApplyMatrixSV(&M, &Sv, &Sv1);
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->M.t.x += Sv1.x;
        pEm->M.t.z += Sv1.z;
        break;
    }
}

/* No checks: Em27_mv04 ends the routine itself. */
void Em27_mv04_br(ENEMY_WORK *pEm) {

}

/* On the player: climbs (steps 0, 1), circles the body (2 to 5), goes to part 8 (6) and bites, damage 10, at the
   cost of 1 of its own life (7, 8). Shaken loose (Hajiki, Em27_gacha_ch) or done, it drops (9, 10). A killing bite:
   it shrinks into the player and is hidden (11 to 14). */
void Em27_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    MATRIX M; // never used
    u8 Em27_kam[4] = { 0, 8, 10, 11 };
    s32 x;
    s32 z;
    s32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 < 9) {
        if (G.Room_enemy_flg & EM27_ROOM_DROP_OFF) {
            pEm->Routine_2 = 9;
        }
        if (pEm->Routine_2 < 9 && (G.Player.Damage_cnt & DAMAGE_NO_HIT)) {
            pEm->Routine_2 = 9;
        }
    }
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x7000300;
            pEm->Routine_2 = 1;
            pEm->Free.em27.Dir_h = Direction_ck(G.Player.M.t.x, G.Player.M.t.z,
                                                pEm->M.t.x, pEm->M.t.z);
            pEm->Free.em27.Dir_h = (pEm->Free.em27.Dir_h - G.Player.Cdir.y) & 0xFFF;
            pEm->Timer0 = 0x40 - ((Rnd() & 1) << 7);
            pEm->Free.em27.Hajiki = (Rnd() & 0x3F) + 390;
            pEm->Free.em27.Etc_flg &= ~EM27_ETC_DIES_LANDING;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            rumble_add_motor1(8, 80, 0);
        case 1:
            Joint_move(pEm, Kan, Seq, 0x200);
            Em27_pl_on(pEm, 300, pEm->Free.em27.Dir_h + G.Player.Cdir.y);
            pEm->Free.em27.Dir_h += pEm->Timer0;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
            pEm->M.t.y -= 150;
            if ((u16)abs_s32(G.Player.pSin_parts_ptr->Workm.t.y + 300 - pEm->M.t.y) < 300) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0x1F) + 60;
            pEm->Timer1 = 4;
            pEm->Timer2 = 7;
            pEm->Timer3 = 8;
        case 3:
            Joint_move(pEm, Kan, Seq, 0x200);
            Em27_pl_on(pEm, 300, pEm->Free.em27.Dir_h + G.Player.Cdir.y);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 4;
            }
            pEm->M.t.y -= 3;
            pEm->Free.em27.Dir_h += pEm->Timer1;
            pEm->Timer1 += pEm->Timer3;
            if (--pEm->Timer2 == -1) {
                pEm->Timer2 = 15;
                pEm->Timer3 *= -1;
            }
            pEm->Free.em27.Hajiki -= Em27_gacha_ch() * 16;
            if (pEm->Free.em27.Hajiki < 0) {
                pEm->Routine_2 = 9;
                pEm->Cdir.y += 0x800;
            }
            break;
        case 4:
            pEm->Timer0 = (Rnd() & 0xF) + 15;
            pEm->Routine_2 = 5;
            if (Rnd() & 1) {
                Snd_se_enem(1, pEm);
            }
            pEm->Timer3 = 0;
            rumble_add_motor1(8, 100, 0);
        case 5:
            Joint_move(pEm, Kan, Seq, 0x200);
            if (--pEm->Timer0 == -1) {
                if (G.Player.Routine_0 != 5) {
                    G.Player.Routine_0 = 5;
                    G.Player.Routine_1 = 0;
                    G.Player.Routine_2 = 0;
                }
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                pEm->Timer3 = EM27_TIMER3_COUNTS | 4;
            }
            if (pEm->Timer3 & EM27_TIMER3_COUNTS) {
                if ((--pEm->Timer3 & EM27_TIMER3_COUNT_MASK) == 0) {
                    pEm->Routine_2 = 6;
                }
            }
            Em27_pl_on(pEm, 300, pEm->Free.em27.Dir_h + G.Player.Cdir.y);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
            pEm->Free.em27.Hajiki -= Em27_gacha_ch() * 16;
            if (pEm->Free.em27.Hajiki < 0) {
                pEm->Routine_2 = 9;
                pEm->Cdir.y += 0x800;
            }
            break;
        case 6: {
            u16 Rot;

            pEm->Timer1 = 0x140;
            Rot = (0x340 - pEm->Free.em27.Dir_h) & 0xFFF;
            if (Rot < 0x280) {
                pEm->Timer1 = 0;
                pEm->Free.em27.Dir_h = 0x200;
            }
            pEm->Free.em27.Dir_h -= pEm->Timer1;
            if (Rot <= 0x800) {
                pEm->Free.em27.Dir_h += pEm->Timer1 << 1;
            }
            pEm->M.t.y -= 200;
            if ((u16)abs_s32(G.Player.pSin_parts_ptr[8].Workm.t.y - pEm->M.t.y) < 200) {
                pEm->Routine_2 = 7;
            }
            Em27_pl_on(pEm, 300, pEm->Free.em27.Dir_h + G.Player.Cdir.y);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
            pEm->Free.em27.Hajiki -= Em27_gacha_ch() * 16;
            if (pEm->Free.em27.Hajiki < 0) {
                pEm->Routine_2 = 9;
                pEm->Cdir.y += 0x800;
            }
            break;
        }
        case 7:
            pEm->anim.w = 0x8000700;
            pEm->Routine_2 = 8;
            pEm->Timer0 = (Rnd() & 0xF) + 45;
            if (--pEm->Life < 0) {
                pEm->Free.em27.Etc_flg |= EM27_ETC_DIES_LANDING;
            }
            if (Pl_life_down(10, 0) == PL_LIFE_DEAD) {
                pEm->Routine_2 = 11;
                G.System_flg |= SYS_CRITICAL_DEATH;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                break;
            }
        case 8:
            Joint_move(pEm, Kan, Seq, 0x200);
            x = G.Player.M.t.x;
            z = G.Player.M.t.z;
            G.Player.M.t.x = G.Player.pSin_parts_ptr[8].Workm.t.x;
            G.Player.M.t.z = G.Player.pSin_parts_ptr[8].Workm.t.z;
            Em27_pl_on(pEm, 350, pEm->Free.em27.Dir_h + G.Player.Cdir.y);
            G.Player.M.t.x = x;
            G.Player.M.t.z = z;
            Goto00(pEm, x, z, 0x400);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 9;
                pEm->Cdir.y += 0x800;
            }
            if ((pEm->Timer0 & 3) == 0 && pEm->Timer0 > 10) {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                Sv0.x = 100;
                Sv0.y = 200;
                Sv0.z = 0;
                Esp_call((Rnd() * 2 + 0x5F4) | 0x10000,
                                     pEm->Cdir.y + 0xA00 - Rnd() * 4, &pP_ptr->Workm, &Sv0);
            }
            if ((pEm->Timer0 & 7) == 0) {
                Snd_se_enem(Em27_kam[Rnd() & 3], pEm);
                rumble_add_motor0((Rnd() & 1) + 1, Rnd() & 3);
                rumble_add_motor1((Rnd() & 3) + 2, 150, Rnd() & 3);
            }
            break;
        case 9:
            pEm->Spd.v.y = 100;
            pEm->Spd.v.x = 120;
            pEm->Routine_2 = 10;
            pEm->Spd.v.z = 0;
            pEm->Timer0 = 0;
            pEm->anim.w = 0x3000000;
            pEm->Cdir.y += 0x900 - Rnd() * 2;
            if (pEm->Free.em27.Etc_flg & EM27_ETC_DIES_LANDING) {
                pEm->Cdir.y = G.Player.Cdir.y - 0x100 - Rnd() * 2;
                pEm->Spd.v.y = 300;
                pEm->Spd.v.x = 200;
            }
            if (!(G.Player.Damage_cnt & DAMAGE_NO_HIT) && G.Player.Routine_0 == 5) {
                G.Player.Routine_2 = 2;
            }
            if (!(G.Player.Damage_cnt & DAMAGE_NO_HIT) && G.Player.Routine_0 != 5) {
                G.Player.Routine_0 = 5;
                G.Player.Routine_1 = 0;
                G.Player.Routine_2 = 2;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            }
            G.Room_enemy_flg |= EM27_ROOM_DROP_OFF;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        case 10:
            if (pEm->anim.b[1] == 1) {
                G.Room_enemy_flg &= ~EM27_ROOM_DROP_OFF;
            }
            Joint_move(pEm, Kan, Seq, 0x200);
            Add_speedXYZ(pEm, 0, 0);
            pEm->Spd.v.y += pEm->Timer0 * 15;
            pEm->Timer0++;
            if (pEm->M.t.y > pEm->Ground) {
                pEm->M.t.y = pEm->Ground;
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                if (pEm->Free.em27.Etc_flg & EM27_ETC_DIES_LANDING) {
                    *(s32 *)&pEm->Routine_0 = 0x03010000;
                    pEm->Damage_no = 0;
                }
            }
            break;
        case 11:
            pEm->anim.w = 0xF000F00;
            pEm->Routine_2 = 12;
            pEm->Timer0 = 120;
            pEm->Timer1 = 250;
            G.Player.Life = -1;
            G.Player.Routine_2 = 4;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->M.t.y -= 100;
            pEm->pSin_parts_ptr[2].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[3].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pEm->Size = 0x1000;
            pEm->Be_flg |= EM_BE_SCALED;
            rumble_add_motor0(2, 0);
            rumble_add_motor1(3, 150, 0);
            rumble_add_motor0(1, 3);
            rumble_add_motor1(2, 150, 5);
            rumble_add_motor0(2, 7);
            rumble_add_motor1(4, 150, 9);
            rumble_add_motor0(3, 12);
            rumble_add_motor1(2, 150, 16);
            rumble_add_motor0(2, 18);
            rumble_add_motor1(4, 150, 20);
            rumble_add_motor0(1, 22);
            rumble_add_motor1(3, 150, 26);
            rumble_add_motor0(3, 22);
            rumble_add_motor1(3, 150, 31);
            rumble_add_motor0(3, 29);
            rumble_add_motor1_ramp(20, 200, 100, 37);
            rumble_add_motor0(2, 37);
            rumble_add_motor0(3, 41);
            rumble_add_motor0(3, 48);
            rumble_add_motor0(2, 55);
            rumble_add_motor1(80, 140, 55);
            rumble_add_motor0(5, 70);
            rumble_add_motor1(15, 250, 75);
            rumble_add_motor0(3, 90);
            rumble_add_motor1(10, 250, 95);
            rumble_add_motor1_ramp(90, 200, 0, 135);
        case 12:
            pEm->Size -= 15;
            Joint_move(pEm, Kan, Seq, 0x100);
            x = G.Player.M.t.x;
            z = G.Player.M.t.z;
            G.Player.M.t.x = G.Player.pSin_parts_ptr[8].Workm.t.x;
            G.Player.M.t.z = G.Player.pSin_parts_ptr[8].Workm.t.z;
            Em27_pl_on(pEm, pEm->Timer1, pEm->Free.em27.Dir_h + G.Player.Cdir.y);
            G.Player.M.t.x = x;
            G.Player.M.t.z = z;
            Goto00(pEm, x, z, 0x400);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 13;
            }
            if ((pEm->Timer0 & 3) == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                Sv0.x = 100;
                Sv0.y = 200;
                Sv0.z = 0;
                Esp_call((Rnd() * 2 + 0xDC4) | 0x10000,
                                     pEm->Cdir.y + 0xA00 - Rnd() * 4, &pP_ptr->Workm, &Sv0);
                Esp_call((Rnd() * 2 + 0x5F4) | 0x10000,
                                     pEm->Cdir.y + 0xA00 - Rnd() * 4, &pP_ptr->Workm, &Sv0);
                Esp_call((Rnd() * 2 + 0x5F4) | 0x10000,
                                     pEm->Cdir.y + 0xA00 - Rnd() * 4, &pP_ptr->Workm, &Sv0);
                if (pEm->Timer0 < 30) {
                    Esp_call((Rnd() * 2 + 0x9DC) | 0x30000,
                                         pEm->Cdir.y + 0xA00 - Rnd() * 4, &pP_ptr->Workm, &Sv0);
                }
            }
            if ((pEm->Timer0 & 7) == 0) {
                Snd_se_enem(Em27_kam[Rnd() & 3], pEm);
            }
            if (pEm->Timer0 == 60) {
                G.Player.Routine_2 = 6;
                pEm->pSin_parts_ptr[1].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
                Snd_se_enem(4, pEm);
            }
            if (pEm->Timer0 < 60) {
                pEm->Timer1 -= 2;
                pEm->M.t.y += 5;
            }
            if (pEm->Timer0 == 5) {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                Sv0.x = 100;
                Sv0.y = 200;
                Sv0.z = 0;
                Esp_call(0x11F40, pEm->Cdir.y + 0x800, &pP_ptr->Workm, &Sv0);
                pP_ptr = pEm->pSin_parts_ptr;
                for (i = 10; i != 0; i--) {
                    pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
                    pP_ptr++;
                }
                Snd_se_enem(4, pEm);
            }
            break;
        case 13:
            pEm->Routine_2 = 14;
            *(s32 *)&G.Player.Routine_0 = 0x5000800;
            break;
        case 14:
            break;
    }
}

/* How hard the player shakes this frame: 1 for a button just pressed, 3 more when it walks. */
s32 Em27_gacha_ch(void) {
    u32 R = (G.Key_trg & KEY_STRUGGLE) != 0;

    if (G.Room_player_flg & ROOM_PL_QUIET_STEP) {
        R += 3;
    }
    return R;
}

/* No checks: Em27_mv05 ends the routine itself. */
void Em27_mv05_br(ENEMY_WORK *pEm) {

}

/* Brakes to a stop turned to the player, waits 30 to 61 frames, then crawls on (routine 1), half the time after
   speeding up away from it. A player walking within 400 crushes it. */
void Em27_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP))) {
        *(s32 *)&pEm->Routine_0 = 0x03010100;
        pEm->Damage_no = 0;
        pEm->Spd.v.x = 0;
        Esp_call(0x81FA0, Rnd() * 16, &pEm->M, 0);
        Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
        Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x09000000;
        pEm->Timer0 = 0;
        rumble_add_motor0(1, 0);
        rumble_add_motor1(5, 0x50, 0);
        return;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01000F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100);
        Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Spd.v.x -= pEm->Timer0 * 2;
        pEm->Timer0++;
        if (pEm->Spd.v.x < 0) {
            pEm->Routine_2 = 2;
            pEm->Timer0 = (Rnd() & 0x1F) + 30;
            pEm->Timer2 = 0;
        }
        break;
    case 2:
        pEm->Timer2 = 0;
        if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200)) {
            pEm->Timer2 = 1;
        }
        if (!Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20)) {
            pEm->Timer2 = 0;
        }
        if (pEm->Timer2 != 0) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x80);
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 3;
            if (Rnd() & 1) {
                pEm->Routine_1 = 1;
                pEm->Routine_2 = 0;
            }
        }
        break;
    case 3:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 4;
        pEm->Timer1 = Rnd() + 30;
    case 4:
        Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, -8);
        pEm->Spd.v.x += 10;
        if (pEm->Spd.v.x > 100) {
            pEm->Spd.v.x = 100;
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    }
}

/* No checks: Em27_mv06 ends the routine itself. */
void Em27_mv06_br(ENEMY_WORK *pEm) {

}

/* Comes out of enemy 2's part 4, drops to the floor and grows to full size, writhing, then crawls (routine 1). A
   player walking within 400 crushes it as it grows. */
void Em27_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        i = 10;
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0x0C000000;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 30;
        pEm->Timer2 = 90;
        for (; i != 0; i--) {
            pP_ptr->Poly_rgb.w = 0xC0C0C0;
            pP_ptr++;
        }
        Snd_se_enem(7, pEm);
    case 1:
        if (pEm->Timer2 == 60) {
            pEm->pSin_parts_ptr[1].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        }
        pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[4];
        Sv.x = pEm->Timer0;
        Sv.y = pEm->Timer0 / 5 + 60;
        Sv.z = 64 - (Rnd() & 0x7F);
        ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
        pEm->M.t.x = Sv.x + pP_ptr->Workm.t.x;
        pEm->M.t.y = Sv.y + pP_ptr->Workm.t.y;
        pEm->M.t.z = Sv.z + pP_ptr->Workm.t.z;
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Timer0 += 5;
        if (--pEm->Timer2 == -1) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        pEm->Timer0 = 0;
        pEm->Routine_2 = 3;
        pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[7].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[9].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        Snd_se_enem(7, pEm);
    case 3:
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->M.t.y += pEm->Timer0;
        pEm->Timer0 += 30;
        if (pEm->Ground < pEm->M.t.y) {
            pEm->Routine_2 = 4;
            pEm->nFloor = 3;
            pEm->M.t.y = pEm->Ground;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
        break;
    case 4:
        pEm->anim.w = 0x0B000300;
        pEm->Timer0 = (Rnd() & 0x1F) + 120;
        pEm->Routine_2 = 5;
        pEm->Timer1 = 1;
        pEm->Be_flg |= EM_BE_HITTABLE_LOW;
        Snd_se_enem(5, pEm);
    case 5:
        pEm->Size += 18 + pEm->Timer1 * 30;
        pEm->Timer1 *= -1;
        if (pEm->Size > 0x1000) {
            pEm->Size = 0x1000;
        }
        if (pEm->Timer0 == 60) {
            pEm->anim.w = 0x09000300;
        }
        if ((pEm->Timer0 & 0x3F) && !(Rnd() & 0x1F)) {
            Snd_se_enem(5, pEm);
        }
        pEm->Spd.v.x = 16 - (Rnd() & 0x1F);
        pEm->Spd.v.z = 16 - (Rnd() & 0x1F);
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        pEm->Cdir.y -= Rnd() - 128;
        if (pEm->Timer0 < 90) {
            i = 10;
            pP_ptr = pEm->pSin_parts_ptr;
            for (; i != 0; i--) {
                pP_ptr->Poly_rgb.w -= 0x10101;
                pP_ptr++;
            }
        }
        Joint_move(pEm, Kan, Seq, 0x400);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Spd.v.x = 80;
            pEm->Be_flg &= ~EM_BE_SCALED;
        }
        if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP))) {
            *(s32 *)&pEm->Routine_0 = 0x03010100;
            pEm->Damage_no = 0;
            pEm->Spd.v.x = 0;
            Esp_call(0x81FA0, Rnd() * 16, &pEm->M, 0);
            Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
            Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
            pEm->anim.w = ((Rnd() & 7) << 16) + 0x09000000;
            pEm->Timer0 = 0;
            rumble_add_motor0(1, 0);
            rumble_add_motor1(5, 0x50, 0);
        }
        break;
    }
}

/* No checks: Em27_mv07 ends the routine itself. */
void Em27_mv07_br(ENEMY_WORK *pEm) {

}

/* Brakes to a stop turned to the player and lies in wait for 60 to 91 frames: with the player within 2500 it darts
   forward (animation 0x0D). Then it crawls (routine 1). A player walking within 400 crushes it. */
void Em27_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP))) {
        *(s32 *)&pEm->Routine_0 = 0x03010100;
        pEm->Damage_no = 0;
        pEm->Spd.v.x = 0;
        Esp_call(0x81FA0, Rnd() * 16, &pEm->M, 0);
        Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
        Esp_call(0x817D0, Rnd() * 16, &pEm->M, 0);
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x09000000;
        pEm->Timer0 = 0;
        rumble_add_motor0(1, 0);
        rumble_add_motor1(5, 0x50, 0);
        return;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x40);
        Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Spd.v.x -= pEm->Timer0 * 5;
        pEm->Timer0++;
        if (pEm->Spd.v.x < 0) {
            pEm->Routine_2 = 2;
            pEm->Timer0 = (Rnd() & 0x1F) + 60;
            pEm->Timer2 = 0;
        }
        break;
    case 2:
        if (pEm->L_pl < 2500) {
            pEm->Routine_2 = 3;
            pEm->anim.w = 0x0D000700;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100);
            break;
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Spd.v.x = 80;
        }
        break;
    case 3:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Spd.v.x = 100;
            pEm->Spd.v.z = 0;
            break;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* Puts it at distance L from the player in direction Dir, on the ground plane. */
void Em27_pl_on(ENEMY_WORK *pEm, u32 L, s16 Dir) {
    SVECTOR Sv0;
    MATRIX M;

    Sv0.x = 0;
    Sv0.y = Dir;
    Sv0.z = 0;
    RotMatrix(&Sv0, &M);
    Sv0.x = L;
    Sv0.y = 0;
    Sv0.z = 0;
    ApplyMatrixSV(&M, &Sv0, &Sv0);
    pEm->M.t.x = Sv0.x + G.Player.M.t.x;
    pEm->M.t.z = Sv0.z + G.Player.M.t.z;
}

void Em27_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em27_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em27_die[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

void Em27_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage = pEm->pKage_work;
    PARTS_W *pP_ptr;
    u32 i;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x09000F00;
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        Esp_call(0x817D0, 0, &pP_ptr->Workm,0);
        pEm->Life = -1;
        pEm->Timer3 = 0;
        if (pEm->Routine_1 == 9 || pEm->Routine_1 == 10 || pEm->Routine_1 == 16 || pEm->Routine_1 == 17) {
            Esp_call((Rnd() * 4 + 0xC18) | 0x05040000, pEm->Cdir.y, &pEm->M, 0);
            pEm->Timer3 = 1;
        }
        if (pEm->Routine_1 == 11 || pEm->Routine_1 == 14) {
            Esp_call((Rnd() * 4 + 0xC18) | 0x040F0000, pEm->Cdir.y, &pEm->M, 0);
            pEm->Timer3 = 1;
        }
        if (pEm->Routine_1 == 12) {
            pEm->Spd.v.x = 0;
            pEm->Spd.v.z = 0;
        }
        Snd_se_enem(3, pEm);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Spd.v.x -= pEm->Timer0 * 20;
        pEm->Timer0++;
        if (pEm->Spd.v.x < 0) {
            pEm->Routine_2 = 2;
            pEm->Timer0 = Rnd() & 7;
            pP_ptr = pEm->pSin_parts_ptr;
            for (i = 10; i != 0; i--) {
                pP_ptr->Be_flg |= PARTS_BE_SCALE_WORLD;
                pP_ptr->Size.x = 0x1000;
                pP_ptr->Size.y = 0x1000;
                pP_ptr->Size.z = 0x1000;
                pP_ptr++;
            }
        }
        break;
    case 2:
        if (pEm->Timer0 == 30 || pEm->Timer0 == 60) {
            pEm->anim.b[2] = 7;
            pEm->anim.b[0]++;
        }
        if (!(++pEm->Timer0 & 0x1F) && pEm->Timer3 == 0) {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = (Rnd() >> 1) + 64;
            Sv.y = 200;
            Sv.z = 64 - (Rnd() >> 1);
            Esp_call(0x805F4, Rnd() * 16, &pP_ptr->Workm,&Sv);
        }
        pP_ptr = pEm->pSin_parts_ptr;
        for (i = 10; i != 0; i--) {
            pP_ptr->Size.x += 10;
            pP_ptr->Size.y -= 40;
            pP_ptr->Size.z += 10;
            pP_ptr++;
        }
        pP_ptr = pEm->pSin_parts_ptr;
        if (pP_ptr->Poly_rgb.b[3] != 32) {
            for (i = 10; i != 0; i--) {
                pP_ptr->Poly_rgb.w -= 0x10001;
                pP_ptr++;
            }
            pP_ptr--;
        }
        if ((pKage->Prim[0].col.w & 0xFF0000) != 0x200000) {
            pKage->Prim[0].col.w -= 0x40000;
            pKage->Prim[0].col.w += 0x03000300;
            pKage->Prim[0].col.c.code = 1;
            pKage->Half_x += 10;
            pKage->Half_z += 10;
        }
        if (pP_ptr->Size.y < 0) {
            pEm->Routine_2 = 3;
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 3:
        *(s32 *)&pEm->Routine_0 = 0x07000000;
        break;
    }
    if (pEm->M.t.y < pEm->Ground) {
        pEm->M.t.y += 100;
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
        }
    }
}

void Em27_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em27_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage = pEm->pKage_work;
    PARTS_W *pP_ptr;
    u32 i;
    SVECTOR Sv; // never used

    switch (pEm->Routine_1) {
    case 0:
        pEm->Life = -1;
        pEm->Routine_1 = 1;
        pEm->anim.w =0x09000000;
        pEm->Timer0 = 0;
        Joint_move(pEm, Kan, Seq, 0x100);
    case 1:
        if (++pEm->Timer0 == 31) {
            i = 10;
            pP_ptr = pEm->pSin_parts_ptr;
            for (; i != 0; i--) {
                Late_set((MODEL_WORK *)&pP_ptr->Attribute, 1);
                pP_ptr->Attribute |= PARTS_ATTR_FADE;
                pP_ptr->Poly_rgb.w -= 0x103010;
                pP_ptr++;
            }
        }
        if (pEm->Timer0 > 30) {
            pP_ptr = pEm->pSin_parts_ptr;
            i = 10;
            if (pP_ptr->Poly_rgb.b[3] != 0) {
                for (; i != 0; i--) {
                    pP_ptr->Poly_rgb.w -= 0x10001;
                    pP_ptr++;
                }
            }
            pP_ptr = pEm->pSin_parts_ptr;
            i = 10;
            if (pP_ptr->Poly_rgb.w & 0xFF00) {
                for (; i != 0; i--) {
                    pP_ptr->Poly_rgb.w -= 0x100;
                    pP_ptr++;
                }
            }
        }
        pP_ptr = pEm->pSin_parts_ptr;
        if (!(pP_ptr->Poly_rgb.w & 0xFFFFFF)) {
            pEm->Routine_1 = 2;
        }
        if (pKage->Prim[0].col.w & 0xFF0000) {
            pKage->Prim[0].col.w -= 0x10000;
        }
        if (pKage->Prim[0].col.w & 0xFF000000) {
            pKage->Prim[0].col.w -= 0x02000200;
        }
        pKage->Prim[0].col.c.code = 1;
        break;
    case 2:
        Kill_enemy_work(pEm);
        pKage->Be_flg = 0;
        break;
    }
}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Pldamege_Em227(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em27_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player with it on the body, by Routine_2, which Em27_mv04 sets: 0 struggles, 2 is free again and back to
   normal, 4 and 6 are bitten to death, 8 falls and is dead (Routine_0 7). */
void Em27_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv; // never used

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x700;
        pEm->Routine_2 = 1;
        Snd_se_stad(0x04000001, &pEm->M.t);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 2:
        pEm->anim.w = 0x04000700;
        pEm->Routine_2 = 3;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    case 4:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0x01000F00;
        pEm->Routine_2 = 5;
        pEm->Neck_flg = NECK_OFF;
        pP_ptr->Free.color.Color1 = 0x40;
        pP_ptr->Free.color.Color2 = 0x101010;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
    case 5:
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 6:
        pEm->anim.w = 0x02000F00;
        pEm->Routine_2 = 7;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
        pP_ptr->Free.color.Color1 = 0x40;
        pP_ptr->Free.color.Color2 = 0x101010;
    case 7:
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 8:
        pEm->anim.w = 0x03000F00;
        pEm->Routine_2 = 9;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        Esp_call(0x213E8, pEm->Cdir.y, &pP_ptr->Workm, 0);
        Esp_call(0x21000, pEm->Cdir.y + 0x800, &pP_ptr->Workm, 0);
    case 9:
        pP_ptr = &pEm->pSin_parts_ptr[8];
        if (pEm->anim.b[1] < 15 && !(pEm->anim.b[1] & 1)) {
            Esp_call(Rnd() * 8 + 0x400, pEm->Cdir.y, &pP_ptr->Workm, 0);
        }
        if (pEm->anim.b[1] == 45 || pEm->anim.b[1] == 48 || pEm->anim.b[1] == 5) {
            Esp_call(0x21000, pEm->Cdir.y, &pP_ptr->Workm, 0);
        }
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        break;
    case 10:
        *(s32 *)&pEm->Routine_0 = 0x07000000;
        break;
    }
}

void Pldie_Em127(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em27_tbl[pEm->Routine_1](pEm, Kan, Seq);
}
