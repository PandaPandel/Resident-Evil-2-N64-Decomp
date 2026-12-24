#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "enemy.h"
#include "model.h"
#include "ovl_entries.h"
#include "snd.h"
#include "em38.h"
#include "em_life.h"

void Em38_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_mv00_br(ENEMY_WORK *pEm);
void Em38_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_mv01_br(ENEMY_WORK *pEm);
void Em38_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em38_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em38_routine_0[] = {
    Em38_Init,
    Em38_Move,
    Em38_Damage,
    Em38_Die,
    Em38_Scenario,
    NULL,
    NULL,
    Em38_Dead,
};

ObjMoveFunc Em38_Move_type[] = {
    Em38_Move_type00,
    Em38_Move_type01,
};

ObjFunc Em38_mv_br_type00[] = {
    Em38_mv00_br,
    Em38_mv01_br,
};

ObjMoveFunc Em38_mv_type00[] = {
    Em38_mv00,
    Em38_mv01,
};

ObjFunc Em38_mv_br_type01[] = {};

ObjMoveFunc Em38_mv_type01[] = {};

ObjMoveFunc Em38_dm[17 * 9] = {
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
    Em38_dm01,
    Em38_dm01,
    NULL,
};

u8 Em38_Dm_cnt[18][2] = {
    { 1, 2 },
    { 2, 1 },
    { 2, 1 },
    { 6, 1 },
    { 8, 2 },
    { 0xA, 2 },
    { 2, 1 },
    { 3, 1 },
    { 2, 2 },
    { 0x14, 3 },
    { 0x14, 3 },
    { 9, 0 },
    { 2, 1 },
    { 0xA, 0 },
    { 1, 0 },
    { 2, 0 },
    { 0x14, 0 },
    { 0, 0 },
};

ObjMoveFunc Em38_die[] = {
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
    Em38_die00,
    Em38_die00,
    NULL,
};

ObjMoveFunc Pldamage_Em38_tbl[] = {
    Em38_pldm00,
    Em38_pldm00,
};

ObjMoveFunc Pldie_Em38_tbl[] = {
    NULL,
};

void Em138(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        Em38_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
}

void Em38_after(void) {

}

// object setup
void Em38_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = 200;
    pEm->D_life_u = -0x7E;
    pEm->D_life_c = -0x7E;
    pEm->D_life_d = -0x7E;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 800;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;
    pEm->Eff_at_r = 800;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    Kage_work_set(&pEm->pKage_work, 0, 0x02BC0320, 0, &pEm->pSin_parts_ptr->Workm.t);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em138;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em138;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
}

void Em38_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em38_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em38_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em38_mv_br_type00[pEm->Routine_1](pEm);
    Em38_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Its twins (Aida_Move_type00 ...) call a per-kind table, then a shared one. Here both tables are empty and stand at
   Em38_dm's address, so it would run the damage table's. */
void Em38_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em38_mv_br_type01[pEm->Routine_1](pEm);
    Em38_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

void Em38_mv00_br(ENEMY_WORK *pEm) {
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x320);
    pEm->Routine_1 = 1;
}

void Em38_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x700;
            pEm->Routine_2 = 1;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
        case 1:
            Joint_move(pEm, Kan, Seq, 0x200);
            break;
    }
}

void Em38_mv01_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
}

void Em38_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em38_mv02_br(void) {

}

void Em38_mv02(void) {

}

void Em38_mv03_br(void) {

}

void Em38_mv03(void) {

}

void Em38_mv04_br(void) {

}

void Em38_mv04(void) {

}

void Em38_mv05_br(void) {

}

void Em38_mv05(void) {

}

void Em38_mv06_br(void) {

}

void Em38_mv06(void) {

}

void Em38_mv07_br(void) {

}

void Em38_mv07(void) {

}

void Em38_mv08_br(void) {

}

void Em38_mv08(void) {

}

void Em38_mv09_br(void) {

}

void Em38_mv09(void) {

}

void Em38_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em38_dm[(pEm->Routine_1 - 1) * 9 + pEm->Damage_no](pEm, Kan, Seq);
}

void Em38_dm00(void) {

}

void Em38_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em38_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em38_die[(pEm->Routine_1 - 1) * 9 + pEm->Damage_no](pEm, Kan, Seq);
}

void Em38_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em38_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em38_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em38_sce00(void) {

}

void Em38_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Pldamege_Em138(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em38_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em38_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = (pEm->Routine_1 << 0x18) + 0x300;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        if (pEm->Routine_1 == 0) {
            Snd_se_stad(0x04000001, &pEm->M.t);
        } else {
            Snd_se_stad(0x04010001, &pEm->M.t);
        }
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Neck_flg = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            G.Status_flg &= ~STATUS_NO_MENU;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

// the player pushed back (x speed 800, slowing); no table lists it
void Em38_pldm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x1060300;
            pEm->Routine_2 = 1;
            pEm->Spd.v.x = 800;
            pEm->Spd.v.z = 0;
            G.Status_flg |= STATUS_NO_MENU;
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            pEm->Spd.v.x -= 150;
            if (pEm->Spd.v.x < 300) {
                pEm->Spd.v.x = 300;
            }
            break;
        case 2:
            pEm->anim.w = 0x2000300;
            pEm->Routine_2 = 3;
        case 3:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            pEm->Spd.v.x -= 20;
            if (pEm->Spd.v.x < 0) {
                pEm->Spd.v.x = 0;
            }
            break;
        case 4:
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            G.Status_flg &= ~STATUS_NO_MENU;
            break;
    }
    Add_speedXZ(pEm, 0x800);
}

void Pldie_Em138(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em38_tbl[pEm->Routine_1](pEm, Kan, Seq);
}
