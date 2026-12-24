#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "snd.h"
#include "em2d.h"
#include "em_life.h"

void Em2d_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv00_br(ENEMY_WORK *pEm);
void Em2d_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv01_br(ENEMY_WORK *pEm);
void Em2d_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv02_br(ENEMY_WORK *pEm);
void Em2d_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv03_br(ENEMY_WORK *pEm);
void Em2d_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv04_br(ENEMY_WORK *pEm);
void Em2d_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv05_br(ENEMY_WORK *pEm);
void Em2d_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv06_br(ENEMY_WORK *pEm);
void Em2d_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_mv07_br(ENEMY_WORK *pEm);
void Em2d_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2d_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

u8 P_hand[][7] = {
    { 1, 2, 3, 4, 5, 6, 7 },
    { 8, 9, 0xA, 0xB, 0xC, 0xD, 0xE },
};

ObjMoveFunc Em2d_routine_0[] = {
    Em2d_Init,
    Em2d_Move,
    Em2d_Damage,
    Em2d_Die,
    Em2d_Scenario,
    NULL,
    NULL,
    Em2d_Dead,
};

ObjMoveFunc Em2d_Move_type[] = {
    Em2d_Move_type00,
    Em2d_Move_type01,
};

ObjFunc Em2d_mv_br_type00[] = {
    Em2d_mv00_br,
    Em2d_mv01_br,
    Em2d_mv02_br,
    Em2d_mv03_br,
    Em2d_mv04_br,
    Em2d_mv05_br,
    Em2d_mv06_br,
    Em2d_mv07_br,
};

ObjMoveFunc Em2d_mv_type00[] = {
    Em2d_mv00,
    Em2d_mv01,
    Em2d_mv02,
    Em2d_mv03,
    Em2d_mv04,
    Em2d_mv05,
    Em2d_mv06,
    Em2d_mv07,
};

ObjFunc Em2d_mv_br_type01[] = {
    Em2d_mv00_br,
    Em2d_mv01_br,
    Em2d_mv02_br,
    Em2d_mv03_br,
    Em2d_mv04_br,
    Em2d_mv05_br,
    Em2d_mv06_br,
    Em2d_mv07_br,
};

ObjMoveFunc Em2d_mv_type01[] = {
    Em2d_mv00,
    Em2d_mv01,
    Em2d_mv02,
    Em2d_mv03,
    Em2d_mv04,
    Em2d_mv05,
    Em2d_mv06,
    Em2d_mv07,
};

ObjMoveFunc Em2d_dm[] = {
    Em2d_dm00,
    Em2d_dm00,
    NULL,
    Em2d_dm00,
    Em2d_dm00,
    NULL,
    Em2d_dm00,
    Em2d_dm00,
    NULL,
};

ObjMoveFunc Em2d_die[] = {
    Em2d_die00,
    Em2d_die00,
    NULL,
    Em2d_die00,
    Em2d_die00,
    NULL,
    Em2d_die00,
    Em2d_die00,
    NULL,
};

ObjMoveFunc Pldamage_Em2d_tbl[] = {
    Em2d_pldm00,
    Em2d_pldm00,
    Em2d_pldm00,
    Em2d_pldm00,
};

u8 Se_call;

/* Each frame: the way to the player (Root_ck), then unless G.Stop_flg halts it the routine for Routine_0 and
   objects. The one with EM2D_TYPE_COUNTS counts down two waits for them all, G.Room_enemy_flg and Se_call. */
void Em12d(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (G.Room_enemy_flg != 0 && (pEm->Type & EM2D_TYPE_COUNTS)) {
        G.Room_enemy_flg--;
    }
    if (Se_call != 0 && (pEm->Type & EM2D_TYPE_COUNTS)) {
        Se_call--;
    }
    Em2d_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Oba_ck_em(pEm);
}

void Em2d_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    PARTS_W *pP_ptr;
    u8 i;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Spd.v.x = 0;
    pEm->Spd.v.z = 0;
    pEm->Spd.v.y = 0;
    G.pPldamage_Em[0x1D] = Pldamege_Em22d;
    pEm->Timer0 = Rnd() & 0xF;
    pEm->Life = 250;
    pEm->Free.em2d.Se_first = 0;
    pEm->D_life_u = -0x7E;
    pEm->D_life_c = -0x7E;
    pEm->D_life_d = -0x7E;
    pEm->Free.em2d.Dir_y = pEm->Cdir.y;
    pEm->Free.em2d.Pos_x = pEm->M.t.x;
    pEm->Free.em2d.Pos_z = pEm->M.t.z;
    if (pEm->Type & EM2D_TYPE_ARM_2) {
        i = 7;
        pP_ptr = &pEm->pSin_parts_ptr[P_hand[1][0]];
        pEm->Neck_flg = 0;
        pEm->Neck_no = P_hand[1][0];
        pP_ptr->Free.neck.Add_dir_y = 0x60;
        pP_ptr->Free.neck.Add_dir_z = 0x60;
        pP_ptr->Free.neck.L_rot_y = 0x200;
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.L_rot_z = 0x138;
        do {
            pP_ptr = &pEm->pSin_parts_ptr[P_hand[0][i - 1]];
            pP_ptr->Be_flg = 0;
        } while (--i != 0);
        Hand_display(pEm, 1, 0);
    } else {
        i = 7;
        pP_ptr = &pEm->pSin_parts_ptr[P_hand[0][0]];
        pEm->Neck_flg = 0;
        pEm->Neck_no = P_hand[0][0];
        pP_ptr->Free.neck.Add_dir_y = 0x60;
        pP_ptr->Free.neck.Add_dir_z = 0x60;
        pP_ptr->Free.neck.L_rot_y = 0x200;
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.L_rot_z = 0x138;
        do {
            pP_ptr = &pEm->pSin_parts_ptr[P_hand[1][i - 1]];
            pP_ptr->Be_flg = 0;
        } while (--i != 0);
        Hand_display(pEm, 0, 0);
    }
    G.Room_enemy_flg = 0;
    Se_call = 0;
    pEm->nOba = 1;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_h = 500;
    pEm->Atd[0].At_d = 800;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;
    pEm->Eff_at_r = 800;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->anim.w = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Be_flg |= EM_BE_NOT_PUSHED | EM_BE_NO_SHADOW | EM_BE_PASS_EACH_OTHER;
    Kage_work_set(&pEm->pKage_work, 0, 0x02BC0258, 0, &pEm->pSin_parts_ptr->Workm.t);
}

void Em2d_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2d_Move_type[pEm->Type & EM2D_TYPE_ARM_2](pEm, Kan, Seq);
}

void Em2d_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2d_mv_br_type00[pEm->Routine_1](pEm);
    Em2d_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

void Em2d_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2d_mv_br_type01[pEm->Routine_1](pEm);
    Em2d_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

/* Hidden and done waiting: with the player ahead within 3000 it comes out (step 3); within 2500 it is out at once
   and watches (routine 1). Either way it is drawn from then on and can be hurt. */
void Em2d_mv00_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;
    s16 Dir0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    s16 Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x2F8);

    if (LL < 2500 && Dir0 == 0 && pEm->Routine_2 >= 2) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        Hand_display(pEm, pEm->Type & EM2D_TYPE_ARM_2, 1);
        pEm->M.t.x = pEm->Free.em2d.Pos_x;
        pEm->Damage_cnt = 0;
        pEm->M.t.z = pEm->Free.em2d.Pos_z;
        if (pEm->Free.em2d.Se_first == 1) {
            if (Se_call == 0) {
                Snd_se_enem(4, pEm);
                Se_call = 60;
            }
        } else {
            pEm->Free.em2d.Se_first = 1;
        }
    } else if (LL < 3000 && Dir1 == 0 && pEm->Routine_2 == 2) {
        pEm->Routine_2 = 3;
        Hand_display(pEm, pEm->Type & EM2D_TYPE_ARM_2, 1);
        pEm->Damage_cnt = 0;
        if (pEm->Free.em2d.Se_first == 1) {
            if (Se_call == 0) {
                Snd_se_enem(4, pEm);
                Se_call = 60;
            }
        } else {
            pEm->Free.em2d.Se_first = 1;
        }
    }
}

/* Hidden: set back 400 from its place, safe from hits, for Timer0 frames, then until Em2d_mv00_br sees the player.
   Step 3 comes out with animation 0, then watches (routine 1). */
void Em2d_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 0x190;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        pEm->Cdir.y = pEm->Free.em2d.Dir_y;
        pEm->M.t.x = pEm->Free.em2d.Pos_x;
        pEm->M.t.z = pEm->Free.em2d.Pos_z;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Add_speedXZ(pEm, 0x800);
    case 1:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->M.t.x = pEm->Free.em2d.Pos_x;
            pEm->M.t.z = pEm->Free.em2d.Pos_z;
        } else if (pEm->anim.b[1] <= 10) {
            pEm->Spd.v.x = 0x32;
            pEm->Spd.v.z = 0;
            pEm->Spd.v.y = 0;
            Add_speedXZ(pEm, 0);
        }
        break;
    }
}

/* Lunges (routine 3) at a player within 900 of its hand. */
void Em2d_mv01_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used

    if ((s16)L_pos_ckXZ(&G.Player.M.t, &pEm->pSin_parts_ptr[P_hand[pEm->Type & EM2D_TYPE_ARM_2][2]].Workm.t, 0x384)) {
        *(s32 *)&pEm->Routine_0 = 0x01030000;
    }
}

/* Watches: animation 1 or 2, turning after the player but no more than 0x180 from the way it first faced; after 60
   to 91 frames it draws back (routine 5). One time in two it starts with a sound. */
void Em2d_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (((Rnd() & 1) + 1) << 24) + 0xF00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() & 0x1F) + 0x3C;
        if (Rnd() & 1) {
            if (Rnd() & 1) {
                Snd_se_enem(0, pEm);
            } else {
                Snd_se_enem(1, pEm);
            }
        }
    case 1:
        pEm->Cdir.y += Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        if (pEm->Cdir.y > pEm->Free.em2d.Dir_y + 0x180) {
            pEm->Cdir.y = pEm->Free.em2d.Dir_y + 0x180;
        }
        if (pEm->Cdir.y < pEm->Free.em2d.Dir_y - 0x180) {
            pEm->Cdir.y = pEm->Free.em2d.Dir_y - 0x180;
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01050000;
        }
        break;
    }
}

void Em2d_mv02_br(ENEMY_WORK *pEm) {

}

void Em2d_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* From frame 5 of the lunge, with the player within 600 of its hand and no hold just over (G.Room_enemy_flg): holds
   the player (routine 4), or when another has hit or holds it (DAMAGE_NO_HIT) only goes along (routine 6). */
void Em2d_mv03_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used

    if ((s16)L_pos_ckXZ(&G.Player.M.t, &pEm->pSin_parts_ptr[P_hand[pEm->Type & EM2D_TYPE_ARM_2][2]].Workm.t, 0x258) &&
        pEm->anim.b[1] >= 5 && G.Room_enemy_flg == 0) {
        if (!(G.Player.Damage_cnt & DAMAGE_NO_HIT)) {
            *(s32 *)&pEm->Routine_0 = 0x01040000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x01060000;
        }
    }
}

void Em2d_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x03000F00;
        pEm->Routine_2 = 1;
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x30);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01050000;
        break;
    }
}

/* No checks: Em2d_mv04 ends the routine itself. */
void Em2d_mv04_br(ENEMY_WORK *pEm) {

}

/* Holds the player (Em2d_pldm00) with animation 5, a sound and rumble each time round, for 150 frames, or fewer
   when the player struggles (Gacha_ch); it takes no life. Then no arm holds for 120 frames (G.Room_enemy_flg) and
   it draws back (routine 5). */
void Em2d_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pPt;
    s32 step;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x05000F00;
        pPt = &pEm->pSin_parts_ptr[P_hand[pEm->Type & EM2D_TYPE_ARM_2][2]];
        G.Player.M.t.x = pPt->Workm.t.x;
        G.Player.M.t.z = pPt->Workm.t.z;
        G.Player.pEnemy_ptr = pEm;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        *(s32 *)&G.Player.Routine_0 = 0x05000000;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        rumble_add_motor0(4, 0);
        rumble_add_motor1(4, 250, 0);
        rumble_add_motor1_ramp(100, 50, 150, 0);
        pEm->Timer1 = 150;
        if (G.Player.Life > 100) {
            pEm->Timer1 = 150;
        }
        break;
    case 1:
        if (pEm->anim.b[1] == 0) {
            rumble_add_motor0(2, 0);
            rumble_add_motor1(1, 180, 0);
            rumble_add_motor1(2, 250, 1);
            if (Rnd() & 1) {
                Snd_se_enem(5, pEm);
            } else {
                Snd_se_enem(7, pEm);
            }
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        step = Gacha_ch() * 2 + 1;
        pEm->Timer1 -= step;
        if ((u16)pEm->Timer1 > 0x7FFF) {
            pEm->Routine_2 = 2;
            G.Player.Routine_2 = 2;
        }
        break;
    case 2:
        G.Room_enemy_flg = 120;
        *(s32 *)&pEm->Routine_0 = 0x01050000;
        break;
    }
}

/* No checks: Em2d_mv05 ends the routine itself. */
void Em2d_mv05_br(ENEMY_WORK *pEm) {

}

/* Draws back: animation 4, 30 a frame, safe from hits; then it is no longer drawn, its Life is -1 and it stays in
   routine 7. */
void Em2d_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000F00;
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_enem(6, pEm);
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Timer0 = (Rnd() & 0x1F) + 0x1E;
            Hand_display(pEm, pEm->Type & EM2D_TYPE_ARM_2, 0);
            *(s32 *)&pEm->Routine_0 = 0x01070000;
            pEm->Life = -1;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        }
        pEm->Spd.v.x = 0x1E;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        Add_speedXZ(pEm, 0x800);
        break;
    }
}

/* No checks: Em2d_mv06 ends the routine itself. */
void Em2d_mv06_br(ENEMY_WORK *pEm) {

}

void Em2d_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05000F00;
        pEm->Routine_2 = 1;
        break;
    case 1:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (!(G.Player.Damage_cnt & DAMAGE_NO_HIT)) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

/* Empty: in routine 7 it does nothing. */
void Em2d_mv07_br(ENEMY_WORK *pEm) {

}

/* Empty: in routine 7 it does nothing. */
void Em2d_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em2d_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used

    Em2d_dm[pEm->Damage_no](pEm, Kan, Seq);
}

void Em2d_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    MATRIX M;
    VECTOR V;

    *(s32 *)&pEm->Routine_0 = 0x01050000;
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    Snd_se_enem((Rnd() & 1) ? 2 : 3, pEm);
}

void Em2d_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2d_die[pEm->Damage_no](pEm, Kan, Seq);
}

void Em2d_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pPt = &pEm->pSin_parts_ptr[P_hand[pEm->Type & EM2D_TYPE_ARM_2][0]];
    SVECTOR Sv;

    Sv.x = 0;
    Sv.y = 0;
    Sv.z = 0;
    Esp_call(0x21000, pEm->Cdir.y, &pPt->Workm, &Sv);
    pEm->Life = 0xFA;
    *(s32 *)&pEm->Routine_0 = 0x01050000;
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    Snd_se_enem((Rnd() & 1) ? 2 : 3, pEm);
}

void Em2d_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em2d_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em2d_sce00(void) {

}

void Em2d_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The entry of Pldamage_Em2d_tbl for Routine_1, as Pldamege_Em22d. Nothing calls it. */
void Pldie_Em22d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em2d_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Hand_display(ENEMY_WORK *pEm, u8 L_r, u8 On_off) {
    u8 i = 7;
    PARTS_W *pP_ptr;

    do {
        pP_ptr = &pEm->pSin_parts_ptr[P_hand[L_r][i - 1]];
        if (On_off) {
            pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        } else {
            pP_ptr->Be_flg &= ~PARTS_BE_ACTIVE;
        }
    } while (--i);

    if (On_off) {
        pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
    } else {
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    }
}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Pldamege_Em22d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em2d_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player held by an arm: turned at once to face it, or its back to it when both face the same way, with
   animation 0; let go (Em2d_mv04 sets step 2), animation 1, then normal again. */
void Em2d_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pAi = pEm->pEnemy_ptr;
    u8 Cdir_ck_flg;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 1;
        Snd_se_stad((((Rnd() & 1) + 1) << 16) | 0x04000001, &pEm->M.t);
        Cdir_ck_flg = Cdir_ck(pEm, pAi);
        Goto00(pEm, pAi->M.t.x, pAi->M.t.z, 0x800);
        if (Cdir_ck_flg) {
            pEm->Cdir.y += 0x800;
        }
    case 1:
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 2:
        pEm->anim.w = 0x01000700;
        pEm->Routine_2 = 3;
    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 4:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
        break;
    }
}
