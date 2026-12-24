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
#include "em37.h"
#include "em_life.h"

void Em37_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv00_br(ENEMY_WORK *pEm);
void Em37_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv01_br(ENEMY_WORK *pEm);
void Em37_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv02_br(ENEMY_WORK *pEm);
void Em37_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv03_br(ENEMY_WORK *pEm);
void Em37_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv04_br(ENEMY_WORK *pEm);
void Em37_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv05_br(ENEMY_WORK *pEm);
void Em37_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv06_br(ENEMY_WORK *pEm);
void Em37_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv07_br(ENEMY_WORK *pEm);
void Em37_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv08_br(ENEMY_WORK *pEm);
void Em37_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv09_br(ENEMY_WORK *pEm);
void Em37_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv0a_br(ENEMY_WORK *pEm);
void Em37_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv0b_br(ENEMY_WORK *pEm);
void Em37_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv0c_br(ENEMY_WORK *pEm);
void Em37_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv0d_br(ENEMY_WORK *pEm);
void Em37_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_mv0e_br(ENEMY_WORK *pEm);
void Em37_mv0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em37_wait_trigger_check(ENEMY_WORK *pEm);
void em37_wait_trigger(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em37_pldm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em37_player_knocked_down(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em37_player_stagger_steps(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

SVECTOR Em37_pos_xyz[] = {
    { 965, -2243, -1933, 0 },
    { 1615, -706, -2440, 0 },
    { 1409, -683, 2495, 2048 },
    { 957, -2426, 1958, 2048 },
};

ObjMoveFunc Em37_routine_0[] = {
    Em37_Init,
    Em37_Move,
    Em37_Damage,
    Em37_Die,
    Em37_Scenario,
    NULL,
    NULL,
    Em37_Dead,
};

ObjMoveFunc Em37_Move_type[] = {
    Em37_Move_type00,
    Em37_Move_type00,
};

ObjFunc Em37_mv_br_type00[] = {
    Em37_mv00_br,
    Em37_mv01_br,
    Em37_mv02_br,
    Em37_mv03_br,
    Em37_mv04_br,
    Em37_mv05_br,
    Em37_mv06_br,
    Em37_mv07_br,
    Em37_mv08_br,
    Em37_mv09_br,
    Em37_mv0a_br,
    Em37_mv0b_br,
    Em37_mv0c_br,
    Em37_mv0d_br,
    Em37_mv0e_br,
    em37_wait_trigger_check,
};

ObjMoveFunc Em37_mv_type00[] = {
    Em37_mv00,
    Em37_mv01,
    Em37_mv02,
    Em37_mv03,
    Em37_mv04,
    Em37_mv05,
    Em37_mv06,
    Em37_mv07,
    Em37_mv08,
    Em37_mv09,
    Em37_mv0a,
    Em37_mv0b,
    Em37_mv0c,
    Em37_mv0d,
    Em37_mv0e,
    em37_wait_trigger,
};

ObjFunc Em37_mv_br_type01[] = {};

ObjMoveFunc Em37_mv_type01[] = {};

/* By Timer3: the head moves from the first frame to the second and bites from the third to the fourth. */
u8 Em37_mv03_tbl[2][4] = {
    { 0x1E, 0x37, 0x3C, 0x46 },
    { 0x26, 0x32, 0x34, 0x3C },
};

s16 Em37_mv03_dir_tbl[] = {
    896, 1088, 2976, 3200,
};

/* By child (No): the turn it takes, then the one it starts from. */
s16 Em37_mv08_tbl[4][6] = {
    { 768, 0, 32, 2304, 0, 128 },
    { 1536, 0, 32, 2816, 0, 128 },
    { 2560, 0, 32, 64, 0, -64 },
    { 3584, 0, 32, 1920, 0, 128 },
};

s16 Em37_mv0b_tbl[16][4] = {
    { 1920, 0, 128, 0 },
    { 64, 0, -64, 0 },
    { 64, 0, -64, 0 },
    { 1536, 0, 128, 0 },
    { 2048, 0, 128, 0 },
    { 2560, 0, 128, 0 },
    { 896, 0, 128, 0 },
    { 2048, 0, 128, 0 },
    { 2944, 0, 128, 0 },
    { 3072, 0, 128, 0 },
    { 896, 0, 128, 0 },
    { 1280, 0, 128, 0 },
    { 2304, 0, 128, 0 },
    { 2816, 0, 128, 0 },
    { 64, 0, -64, 0 },
    { 1920, 0, 128, 0 },
};

Vec3s gEm37RiseBiteTbl[] = {
    { 23, -128, 34 },
    { 21, -256, 32 },
    { 21, -256, 32 },
    { 23, -128, 34 },
};

ObjMoveFunc Em37_dm[] = {};

u8 Em37_Dm_cnt[18][2] = {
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
    { 1, 0 },
};

ObjMoveFunc Pldamage_Em37_tbl[] = {
    Em37_pldm00,
    Em37_pldm00,
    Em37_pldm01,
    em37_player_knocked_down,
    em37_player_stagger_steps,
};

ObjMoveFunc Pldie_Em37_tbl[] = {};

JH_TBL G5s_jh0_tbl[] = {
    { 1, 0x1000 },
    { 0xD, 0x1000 },
    { 0x19, 0x1000 },
    { 0x25, 0x1000 },
    { 0x31, 0x1000 },
    { 2, 0xCE0 },
    { 0xE, 0xCE0 },
    { 0x1A, 0xCE0 },
    { 0x26, 0xCE0 },
    { 0x32, 0xCE0 },
    { 3, 0x9C0 },
    { 0xF, 0x9C0 },
    { 0x1B, 0x9C0 },
    { 0x27, 0x9C0 },
    { 0x33, 0x9C0 },
    { 4, 0x640 },
    { 0x10, 0x640 },
    { 0x1C, 0x640 },
    { 0x28, 0x640 },
    { 0x34, 0x640 },
    { 5, 0x320 },
    { 0x11, 0x320 },
    { 0x1D, 0x320 },
    { 0x29, 0x320 },
    { 0x35, 0x320 },
    { 6, 0 },
    { 0x12, 0 },
    { 0x1E, 0 },
    { 0x2A, 0 },
    { 0x36, 0 },
};

JH_HEAD G5s_jh0_head[] = {
    { 0, 1, 0x1E, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { -3750, 0, 0, 0 },
     G5s_jh0_tbl },
};

JH_TBL G5s_jh1_tbl[] = {
    { 7, 0xC00 },
    { 0x13, 0xC00 },
    { 0x1F, 0xC00 },
    { 0x2B, 0xC00 },
    { 0x37, 0xC00 },
    { 8, 0x800 },
    { 0x14, 0x800 },
    { 0x20, 0x800 },
    { 0x2C, 0x800 },
    { 0x38, 0x800 },
    { 9, 0x400 },
    { 0x15, 0x400 },
    { 0x21, 0x400 },
    { 0x2D, 0x400 },
    { 0x39, 0x400 },
    { 0xA, 0 },
    { 0x16, 0 },
    { 0x22, 0 },
    { 0x2E, 0 },
    { 0x3A, 0 },
};

JH_HEAD G5s_jh1_head[] = {
    { 1, 2, 0x14, NULL, NULL, NULL, NULL, { -3750, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { -6753, 0, 0, 0 },
     G5s_jh1_tbl },
};

JH_TBL G5s_jh2_tbl[] = {
    { 0xB, 0xC00 },
    { 0x17, 0xC00 },
    { 0x23, 0xC00 },
    { 0x2F, 0xC00 },
    { 0x3B, 0xC00 },
    { 0xC, 0x800 },
    { 0x18, 0x800 },
    { 0x24, 0x800 },
    { 0x30, 0x800 },
    { 0x3C, 0x800 },
    { 0x3D, 0x400 },
    { 0x3E, 0x400 },
    { 0x3F, 0x400 },
    { 0x40, 0x400 },
    { 0x41, 0x400 },
    { 0, 0 },
};

JH_HEAD G5s_jh2_head[] = {
    { 2, 3, 0x10, NULL, NULL, NULL, NULL, { -6753, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { -8261, 0, 0, 0 },
     G5s_jh2_tbl },
};

/* One arm of em36: kept at its place on object 2's part 2 (Nemoto_no; 1 leaves it where it is), it runs its
   routine, the quake, its sounds and its boxes. An EM37_TYPE_BOXES object only places its boxes (Em37_ob_at1). */
void Em137(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Type == EM37_TYPE_BOXES) {
            Em37_ob_at1(pEm);
            pEm->Be_flg &= ~EM_BE_ACTIVE;
            return;
        }
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Routine_0 != 0) {
            switch (pEm->Free.em37.Nemoto_no) {
            case 0:
                pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[2];
                Sv = Em37_pos_xyz[pEm->Free.em37.No];
                ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
                pEm->M.t.x = pP_ptr->Workm.t.x + Sv.x;
                pEm->M.t.y = pP_ptr->Workm.t.y + Sv.y;
                pEm->M.t.z = pP_ptr->Workm.t.z + Sv.z;
                break;
            case 1:
                break;
            case 2:
                pP_ptr = &G.pEnemy[2]->pSin_parts_ptr[2];
                Sv = Em37_pos_xyz[pEm->Free.em37.No];
                Sv.z /= 2;
                Sv.y /= 2;
                Sv.y -= 1300;
                if (pEm->Free.em37.No >= 1 && pEm->Free.em37.No < 3) {
                    Sv.y -= 200;
                }
                ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
                pEm->M.t.x = pP_ptr->Workm.t.x + Sv.x;
                pEm->M.t.y = pP_ptr->Workm.t.y + Sv.y;
                pEm->M.t.z = pP_ptr->Workm.t.z + Sv.z;
                break;
            }
        }
        Em37_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Em37_hari_quake(pEm);
        if (!(pEm->Free.em37.etc_flg & EM37_ETC_PARTS_KEEP_SIZE)) {
            PARTS_W *q = pEm->pSin_parts_ptr;

            q[1].Size.x = q[0].Size.x;
            q[2].Size.x = q[0].Size.x;
            q[3].Size.x = q[0].Size.x;
        }
        Em_seq_sound(pEm);
        Em37_ob_at(pEm);
        G.pEnemy[pEm->Free.em37.No + 7]->Be_flg |= EM_BE_ACTIVE;
        G.pEnemy[pEm->Free.em37.No + 7]->Be_flg &= ~EM_BE_SOFT_PUSH;
        if (pEm->Be_flg & EM_BE_SOFT_PUSH) {
            G.pEnemy[pEm->Free.em37.No + 7]->Be_flg |= EM_BE_SOFT_PUSH;
        }
    }
}

/* Drawn after the parts (pTafter_func): the skin, when part 0 is drawn. */
void Em37_after(ENEMY_WORK *pEm) {
    if (pEm->pSin_parts_ptr->Be_flg & PARTS_BE_ACTIVE) {
        G5s_Jh_move(pEm);
    }
}

void Pldie_Em137(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
s32 G5s_Jh_init(ENEMY_WORK *pEm, u32 Mem_top);
ENEMY_WORK *EM37_Set_enemy_work(u8 Id, ENEMY_WORK *pMoto);

/* Sets the object up: its state, its hit boxes, its shadow, and its index among the children (No);
   a child (Type 8) stops there. The parent takes the kind's routines, its parts' states and its place
   beside the third object, then makes its child. */
void Em37_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    MATRIX M;
    Global *pG = &G;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pKem;
    u32 i;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = -1;
    pEm->D_life_d = pEm->D_life_c = pEm->D_life_u = -0x7E;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 3;
    pEm->Free.em37.Nemoto_no = 0;
    pEm->Free.em37.etc_flg = 0;
    pEm->Free.em37.Q_timer = 0;
    pEm->Free.em37.part4_timer = 0;
    pEm->Free.em37.part4_step = 0;
    pEm->nOba = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -0x1F4;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x1F4;
    pEm->Atd[0].At_h = 0x1F4;
    pEm->Atd[0].At_d = 0x1F4;
    pEm->Atd[0].W = 0x1F4;
    pEm->Atd[0].D = 0x1F4;
    pEm->Atd[1].Ofs_x = 0;
    pEm->Atd[1].Ofs_y = -0x1F4;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 0x4B0;
    pEm->Atd[1].At_h = 0x1F4;
    pEm->Atd[1].At_d = 0x4B0;
    pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    pEm->Atd[1].W = 0x4B0;
    pEm->Atd[1].D = 0x4B0;
    pEm->Atd[2].At_w = 0x258;
    pEm->Atd[2].At_d = 0x258;
    pEm->Atd[2].W = 0x258;
    pEm->Atd[2].D = 0x258;
    pEm->Atd[3].At_w = 0x2BC;
    pEm->Atd[3].At_d = 0x2BC;
    pEm->Atd[3].W = 0x2BC;
    pEm->Atd[3].D = 0x2BC;
    pEm->Atd[2].Ofs_x = 0;
    pEm->Atd[2].Ofs_y = -0x1F4;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Atd[2].At_h = 0x1F4;
    pEm->Atd[3].Ofs_x = 0;
    pEm->Atd[3].Ofs_y = -0x1F4;
    pEm->Atd[3].Ofs_z = 0;
    pEm->Atd[3].At_h = 0x1F4;
    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->pSin_parts_ptr->Workm.t);
    for (i = 3; pEm != pG->pEnemy[i]; i++) {
    }
    pEm->Free.em37.No = i - 3;
    if (pEm->Type == EM37_TYPE_BOXES) {
        pEm->nOba = 4;
        pEm->Atd[0].At_w = 0x320;
        pEm->Atd[0].At_d = 0x320;
        pEm->Atd[0].W = 0x320;
        pEm->Atd[0].D = 0x320;
        pEm->Atd[1].At_w = 0x258;
        pEm->Atd[1].At_d = 0x258;
        pEm->Atd[1].W = 0x258;
        pEm->Atd[1].D = 0x258;
        pEm->Atd[2].At_w = 0x258;
        pEm->Atd[2].At_d = 0x258;
        pEm->Atd[2].W = 0x258;
        pEm->Atd[2].D = 0x258;
        pEm->Atd[3].At_w = 0x258;
        pEm->Atd[3].At_d = 0x258;
        pEm->Atd[3].W = 0x258;
        pEm->Atd[3].D = 0x258;
        return;
    }
    pEm->Eff_at_r = 0x320;
    pEm->anim.w = 0;
    Joint_move(pEm, Kan, Seq, 0x100);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em237;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em137;
    pP_ptr = pEm->pSin_parts_ptr;
    pEm->Be_flg |= EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS;
    pP_ptr[0].Size.x = 0;
    pP_ptr[0].Size.y = 0x1000;
    pP_ptr[0].Size.z = 0x1000;
    pP_ptr[1].Size.x = 0;
    pP_ptr[1].Size.y = 0x1000;
    pP_ptr[1].Size.z = 0x1000;
    pP_ptr[2].Size.x = 0;
    pP_ptr[2].Size.y = 0x1000;
    pP_ptr[2].Size.z = 0x1000;
    pP_ptr[3].Size.x = 0;
    pP_ptr[3].Size.y = 0x1000;
    pP_ptr[3].Size.z = 0x1000;
    pP_ptr[0].block.prim_color = 0x808080FF;
    pP_ptr[0].Be_flg |= PARTS_BE_SCALE | PARTS_BE_NO_JOINT_DRAW;
    pP_ptr[1].Be_flg |= PARTS_BE_SCALE_POS | PARTS_BE_NO_JOINT_DRAW;
    pP_ptr[2].Be_flg |= PARTS_BE_SCALE_POS | PARTS_BE_NO_JOINT_DRAW;
    pP_ptr[3].Be_flg |= PARTS_BE_SCALE_POS | PARTS_BE_NO_JOINT_DRAW;
    if (pEm->M.t.y == 0) {
        G.pFree_work = G5s_Jh_init(pEm, G.pFree_work);
    }
    pEm->pTafter_func = Em37_after;
    if (!(pEm->Type & EM_TYPE_NUMBER_MASK)) {
        Sv = (Em37_pos_xyz - 3)[i];
        RotMatrix(&pG->pEnemy[2]->Cdir, &M);
        ApplyMatrixSV(&M, &Sv, &Sv);
        pEm->M.t.x = pG->pEnemy[2]->M.t.x + Sv.x;
        pEm->M.t.y = pG->pEnemy[2]->M.t.y + Sv.y;
        pEm->M.t.z = pG->pEnemy[2]->M.t.z + Sv.z;
    }
    pEm->Routine_1 = 8;
    pKem = EM37_Set_enemy_work(0x34, pEm);
    pKem->Be_flg = 0;
    pKem->Type = EM37_TYPE_BOXES;
    Em37_Init(pKem, Kan, Seq);
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == 1) {
        pEm->Routine_1 = 0xF;
        pEm->Free.em37.Nemoto_no = 1;
    }
}

void Em37_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em37_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em37_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em37_mv_br_type00[pEm->Routine_1](pEm);
    Em37_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Nothing calls it, and both its tables are empty. */
void Em37_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em37_mv_br_type01[pEm->Routine_1](pEm);
    Em37_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

void Em37_mv00_br(ENEMY_WORK *pEm) {
}

/* Entry 0 of Em37_mv_type00, hidden: part 0 is not drawn, and it stays so until another routine is set. */
void Em37_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->anim.w = 0x3F00;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Timer0 = (Rnd() & 0x3F) + 60;
        pEm->pSin_parts_ptr->Be_flg &= ~PARTS_BE_ACTIVE;
    }
}

void Em37_mv01_br(ENEMY_WORK *pEm) {
}

/* Entry 1 of Em37_mv_type00: shoots out toward the player's part 0 to its full length, waits 10 to 25 frames, then
   draws back to entry 0. */
void Em37_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    PARTS_W *pTa;
    s32 L;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0x09000000;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pTa = G.Player.pSin_parts_ptr;
        L = SquareRoot0((pTa->Workm.t.y - pEm->M.t.y) * (pTa->Workm.t.y - pEm->M.t.y) +
                        (pTa->Workm.t.z - pEm->M.t.z) * (pTa->Workm.t.z - pEm->M.t.z));
        pEm->Cdir.z = catan((L << 12) /
                                             (pTa->Workm.t.x - pEm->M.t.x));
        pTa = G.Player.pSin_parts_ptr;
        pEm->Cdir.x = Direction_ck(pEm->M.t.y, -pEm->M.t.z, pTa->Workm.t.y, -pTa->Workm.t.z);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x100;
        if (pP_ptr->Size.x > 0x800) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0xF00;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x100);
        pP_ptr->Size.x += 0x100;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }
        break;
    case 3:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 4;
            pEm->anim.w = 0xF00;
        }
        break;
    case 4:
        Joint_move(pEm, Kan, Seq, 0x7D);
        pP_ptr->Size.x -= 0x200;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

void Em37_mv02_br(ENEMY_WORK *pEm) {
}
void Em37_trans(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em37_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

/* Entry 2 of Em37_mv_type00: turned to the player, it grows while it bends down to near the floor; a player it
   touches goes to routine 2 and loses no life here. Then it curls up and draws back to entry 0. */
void Em37_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    SVECTOR Sv0;
    s32 X;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        Goto00(pEm, G.Player.pSin_parts_ptr->Workm.t.x, G.Player.pSin_parts_ptr->Workm.t.z, 0x800);
        pEm->Cdir.z = -0x40;
        pEm->Timer1 = 40;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        pEm->Cdir.x = 0;
        pEm->Timer3 = 0;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += pEm->Timer0;
        pEm->Timer0 += 2;
        if (pP_ptr->Size.x > 0xDDC) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x01003F00;
        }
        if (pP_ptr->Size.x > 0x800 && pEm->Timer3 == 0) {
            pEm->anim.w = 0x09003F00;
            pEm->Timer3 = 1;
        }
        if (pEm->Timer2 == 0) {
            pEm->Cdir.z -= pEm->Timer1;
            pEm->Timer1--;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += pEm->Timer0;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }
        if (pEm->Timer2 == 0) {
            pEm->Cdir.z -= pEm->Timer1;
            pEm->Timer1 -= 8;
        }
        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv0.x = 0x5DC;
        Sv0.y = 0;
        Sv0.z = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.y += pP_ptr->Workm.t.y;
        Sv0.z += pP_ptr->Workm.t.z;
        if (Sv0.y > -400 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
            pEm->Timer2 = 1;
            pEm->Timer1 = 0x40;
        }
        if ((pEm->Free.em37.etc_flg & EM37_ETC_TOUCH) && G.Player.Damage_cnt == 0) {
            *(s32 *)&G.Player.Routine_0 = 0x02020000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            G.Player.pEnemy_ptr = pEm;
            rumble_add_motor0(3, 0);
            rumble_add_motor1(10, 0xFA, 0);
        }
        if (Sv0.z < -27000) {
            pEm->Cdir.y -= 0x20;
        }
        if (Sv0.z > -19800) {
            pEm->Cdir.y += 0x20;
        }
        break;
    case 3:
        if (pEm->Timer2 == 0) {
            pEm->Cdir.z -= pEm->Timer1;
            pEm->Timer1 -= 8;
        }
        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv0.x = 0x5DC;
        Sv0.y = 0;
        Sv0.z = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.y += pP_ptr->Workm.t.y;
        Sv0.z += pP_ptr->Workm.t.z;
        if (Sv0.z < -27000) {
            pEm->Cdir.y -= 0x20;
        }
        if (Sv0.z > -19800) {
            pEm->Cdir.y += 0x20;
        }
        if (Sv0.y > -400 && pEm->Timer2 == 0) {
            pEm->Timer2 = 1;
            pEm->Timer1 = 0x40;
            pEm->Timer0 = (Rnd() & 0xF) + 20;
            pEm->Routine_2 = 4;
        }
        if ((pEm->Free.em37.etc_flg & EM37_ETC_TOUCH) && G.Player.Damage_cnt == 0) {
            *(s32 *)&G.Player.Routine_0 = 0x02020000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            G.Player.pEnemy_ptr = pEm;
            rumble_add_motor0(3, 0);
            rumble_add_motor1(10, 0xFA, 0);
        }
        break;
    case 4:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 5;
            pEm->anim.w = 0x3F00;
            pEm->Timer0 = 8;
        }
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr[0].Cdir.z += pEm->Timer1;
        pP_ptr[1].Cdir.z -= pEm->Timer1;
        pP_ptr[2].Cdir.z -= pEm->Timer1;
        pP_ptr[3].Cdir.z -= pEm->Timer1 >> 1;
        pEm->Timer1 -= pEm->Timer2 * 2;
        Em37_move(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr;
        X = (pEm->Cdir.z + pP_ptr[0].Cdir.z + pP_ptr[1].Cdir.z + pP_ptr[2].Cdir.z + pP_ptr[3].Cdir.z) & 0xFFF;
        if (X > 0x800 && X < 0x1000) {
            pP_ptr[0].Cdir.z -= pEm->Timer1;
            pP_ptr[1].Cdir.z += pEm->Timer1;
            pP_ptr[2].Cdir.z += pEm->Timer1;
            pP_ptr[3].Cdir.z += pEm->Timer1 >> 1;
            Em37_move(pEm, pEm->pSin_parts_ptr);
            pEm->Timer1 = 0;
            pEm->Timer2 = 0;
            pEm->Timer0 = 5;
        }
        break;
    case 5:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x -= pEm->Timer0;
        pEm->Timer0 += 8;
        pEm->Cdir.z += 4;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

void Em37_mv03_br(ENEMY_WORK *pEm) {
}

/* A child rises, picks one of two bites, and takes hold of the player if the bite flag is set in
   the range: which hold follows from the player's state and where the child stands. */
void Em37_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->Cdir.z = -0x240;
        pEm->Cdir.y = 0;
        pEm->Cdir.x = Em37_mv03_dir_tbl[pEm->Free.em37.No];
        G.pEnemy[2]->Free.em36.Syoku_flg |= 1 << (pEm->Free.em37.No + 4);
        Snd_se_enem(0, pEm);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0xC00) {
            pEm->Routine_2 = 2;
            pEm->Timer3 = Rnd() & 1;
            pEm->anim.w = ((pEm->Timer3 + 7) << 24) + 0x1F00;
        }
        if (pP_ptr->Size.x > 0x7E8) {
            pEm->Cdir.z += 0x20;
            if (pEm->Cdir.z > 0x20) {
                pEm->Cdir.z = 0x20;
            }
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }
        if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->anim.b[1] &&
            pEm->anim.b[1] < Em37_mv03_tbl[pEm->Timer3][1]) {
            pEm->Cdir.z += 8;
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x80)) {
            pEm->Routine_2 = 4;
            pEm->anim.w = 0x1F00;
        }
        if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->anim.b[1] &&
            pEm->anim.b[1] < Em37_mv03_tbl[pEm->Timer3][1]) {
            pEm->Cdir.z += 8;
        }
        if (Em37_mv03_tbl[pEm->Timer3][2] < pEm->anim.b[1] &&
            pEm->anim.b[1] < Em37_mv03_tbl[pEm->Timer3][3]) {
            pEm->Cdir.z += 4;
            if ((pEm->Free.em37.etc_flg & EM37_ETC_TOUCH_OUTER) && G.Player.Damage_cnt == 0 &&
                G.pEnemy[2]->Life >= 0) {
                if (Pl_life_down(0xF, 0) == PL_LIFE_DEAD) {
                    *(s32 *)&G.Player.Routine_0 = 0x03000000;
                } else {
                    *(s32 *)&G.Player.Routine_0 = ((~Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) & 1) << 16) + 0x05000000;
                    if (pEm->L_pl > 6000) {
                        *(s32 *)&G.Player.Routine_0 = 0x05020000;
                        G.Player.Cdir.y = 0xD80;
                        if (pEm->Free.em37.No < 2) {
                            G.Player.Cdir.y = 0x280;
                        }
                    }
                }
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                Snd_se_enem(3, pEm);
                rumble_add_motor0(3, 0);
                rumble_add_motor1(0xA, 0xFA, 0);
            }
        }
        break;
    case 4:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x -= 0x40;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            G.pEnemy[2]->Free.em36.Syoku_flg &= ~(1 << (pEm->Free.em37.No + 4));
        }
        break;
    }
}

void Em37_mv04_br(ENEMY_WORK *pEm) {
}

/* Entry 4 of Em37_mv_type00: sways with one of animations 9 to 12, turning after the player, until another routine
   is set. */
void Em37_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (((Rnd() & 3) + 9) << 24) +
                       ((Rnd() % 90) << 16) + 0x3F00;
        pEm->Routine_2 = 1;
        pEm->Timer1 = (Rnd() & 0xF) + 60;
        pEm->Timer2 = 3;
    case 1:
        Goto00_x(pEm, G.Player.pSin_parts_ptr->Workm.t.y, G.Player.pSin_parts_ptr->Workm.t.z, 8);
        Joint_move(pEm, Kan, Seq, 0x40);
        if (--pEm->Timer1 == -1) {
            pEm->anim.w = (((Rnd() % 3) + 9) << 24) +
                           ((Rnd() % 90) << 16) + 0x3F00;
            pEm->Timer0 = (Rnd() & 0xF) + 60; /* sic: Timer1 is the one that ran out, so this happens once */
        }
        break;
    }
}

void Em37_mv05_br(ENEMY_WORK *pEm) {
}

/* Entry 5 of Em37_mv_type00: comes out to full length toward the player's height, then sways (entry 4). */
void Em37_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->Cdir.z = -0x20;
        pEm->Cdir.y = 0;
        pEm->Cdir.x = Direction_ck(pEm->M.t.y, -pEm->M.t.z, G.Player.pSin_parts_ptr->Workm.t.y,
                                           -G.Player.pSin_parts_ptr->Workm.t.z);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x800) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x9001F00;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            *(s32 *)&pEm->Routine_0 = 0x1040000;
        }
        break;
    }
}

void Em37_mv06_br(ENEMY_WORK *pEm) {
}

/* Entry 6 of Em37_mv_type00: draws back to nothing, then entry 0. */
void Em37_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x1F00;
            pEm->Routine_2 = 1;
        case 1:
            Joint_move(pEm, Kan, Seq, 0x80);
            pP_ptr->Size.x -= 0x40;
            if (pP_ptr->Size.x < 0) {
                pP_ptr->Size.x = 0;
                *(s32 *)&pEm->Routine_0 = 0x1000000;
            }
            break;
    }
}

void Em37_mv07_br(ENEMY_WORK *pEm) {
}

/* Entry 7 of Em37_mv_type00: animation 7 once, turning after the player, then sways (entry 4). */
void Em37_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.w = 0x7001F00;
        case 1:
            Goto00_x(pEm, G.Player.pSin_parts_ptr->Workm.t.y - 500, G.Player.pSin_parts_ptr->Workm.t.z, 0x40);
            if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x1040000;
            }
            break;
    }
}

void Em37_mv08_br(ENEMY_WORK *pEm) {
}

/* Entry 8 of Em37_mv_type00, for em36's entrance: comes out, strikes with a quake, trembles and draws in. At steps
   5, 7 and 9 it waits for Em36_mv02 to write the next Routine_2. */
void Em37_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0; // never used
    u8 Mot_tbl[4] = { 0xE, 0xE, 0x10, 0xF }; /* the animation of each child, by No */
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = Mot_tbl[pEm->Free.em37.No] << 24;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        if (pEm->Free.em37.No == 1) {
            pP_ptr->Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_NO_JOINT_DRAW;
            pEm->Free.em37.Nemoto_no = 2;
        }
        pEm->Cdir.x = 0;
        pEm->Cdir.y = 0;
        pEm->Cdir.z = 0;
        pP_ptr->Size.x = 0;
        break;
    case 1:
        pEm->Routine_2 = 2;
        pEm->Free.em37.Nemoto_no = 1;
        Snd_se_enem(0, pEm);
        /* fallthrough */
    case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
        pP_ptr->Size.x += 0x100;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
        }
        break;
    case 3:
        pEm->anim.w = 0x700;
        pEm->Timer0 = 0;
        pEm->Routine_2 = 4;
        Snd_se_enem(2, pEm);
        pEm->Free.em37.Q_timer = 7;
        /* fallthrough */
    case 4:
        if (pEm->Timer0 < 5) {
            pEm->M.t.x -= pEm->Timer0 * 10;
        }
        if (pEm->Timer0 >= 6 && pEm->Timer0 < 35) {
            pEm->M.t.x += 10;
        }
        if (pEm->Timer0 == 36) {
            pEm->Routine_2 = 5;
        }
        pEm->Timer0++;
        break;
    case 5:
        pEm->Timer0 = 0;
        break;
    case 6:
        if (pEm->Timer0 < 20) {
            pEm->M.t.x -= pEm->Timer0;
        }
        if (pEm->Timer0 >= 16 && pEm->Timer0 < 0xB4) {
            pEm->M.t.x += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->M.t.y += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->M.t.z += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
        }
        if (pEm->Timer0 > 0xA0) {
            pEm->M.t.x += 5;
        }
        if (pEm->Timer0 == 0xB4) {
            pEm->Routine_2 = 7;
        }
        pEm->Timer0++;
        break;
    case 7:
        break;
    case 8:
        Joint_move(pEm, Kan, Seq, 0x200);
        pP_ptr->Size.x -= 0x40;
        if (pEm->Free.em37.No >= 2) {
            pEm->Cdir.y += 0x10;
        } else {
            pEm->Cdir.y -= 0x10;
        }
        if (pP_ptr->Size.x < 0x800) {
            pP_ptr->Size.x = 0;
            pEm->Routine_2 = 9;
            Snd_se_enem(0, pEm);
        }
        break;
    case 9:
        break;
    }
}

void Em37_mv09_br(ENEMY_WORK *pEm) {
}

/* Entry 9 of Em37_mv_type00, for em36's entrance: swings down until its end leaves the room's bounds, strikes with
   a quake, curls, trembles and draws in. At steps 6 and 8 it waits for Em36_mv02 to write the next Routine_2. */
void Em37_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    s32 X;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0;
        pEm->Cdir.x = Em37_mv08_tbl[pEm->Free.em37.No][3];
        pEm->Cdir.y = Em37_mv08_tbl[pEm->Free.em37.No][4];
        pEm->Cdir.z = Em37_mv08_tbl[pEm->Free.em37.No][5];
        pEm->Timer1 = 0x40;
        pEm->Free.em37.Nemoto_no = 2;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Size.x = 0;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->nOba = 4;
        Snd_se_enem(0, pEm);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += pEm->Timer0;
        pEm->Timer0 += 8;
        if (pP_ptr->Size.x > 0xC00) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x2001F00;
        }
        pEm->Cdir.z -= pEm->Timer1;
        pEm->Timer1 -= 4;
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x += pEm->Timer0;
        pEm->Timer0 += 0x10;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            pEm->Routine_2 = 3;
            Snd_se_enem(0xF, pEm);
        }
    case 3: {
        SVECTOR Sv0;

        pEm->Cdir.z -= pEm->Timer1;
        if (pEm->Routine_2 == 3) {
            pEm->Timer1 -= 4;
        }
        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv0.x = 0x5DC;
        Sv0.y = 0;
        Sv0.z = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.y += pP_ptr->Workm.t.y;
        Sv0.z += pP_ptr->Workm.t.z;
        if (Sv0.y > 0 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if (Sv0.y < -5000 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if (Sv0.z < -27000 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if (Sv0.z > -19800 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        break;
    }
    case 4:
        pEm->Timer1 = 0x40;
        pEm->Timer0 = 60;
        pEm->Routine_2 = 5;
        pEm->Timer2 = 1;
        pEm->Free.em37.Nemoto_no = 1;
        Snd_se_enem(2, pEm);
        pEm->Free.em37.Q_timer = 7;
    case 5:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 6;
            pEm->anim.w = 0x3F00;
            pEm->Timer0 = 8;
            pEm->Free.em37.Pos_x = pP_ptr[3].Workm.t.x - pP_ptr[0].Workm.t.x;
            pEm->Free.em37.Size_x = pP_ptr[0].Size.x;
            pEm->Free.em37.Px = pP_ptr[0].Workm.t.x;
        }
        pP_ptr[0].Cdir.z += pEm->Timer1;
        pP_ptr[1].Cdir.z -= pEm->Timer1;
        pP_ptr[2].Cdir.z -= pEm->Timer1;
        pP_ptr[3].Cdir.z -= pEm->Timer1 >> 1;
        pEm->Timer1 -= pEm->Timer2 * 2;
        if (pEm->Timer1 == 0) {
            pEm->Timer0 = 0;
        }
        Em37_move(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr;
        X = (pEm->Cdir.z + pP_ptr[0].Cdir.z + pP_ptr[1].Cdir.z + pP_ptr[2].Cdir.z + pP_ptr[3].Cdir.z) & 0xFFF;
        if (X > 0x800 && X < 0x1000) {
            pP_ptr[0].Cdir.z -= pEm->Timer1;
            pP_ptr[1].Cdir.z += pEm->Timer1;
            pP_ptr[2].Cdir.z += pEm->Timer1;
            pP_ptr[3].Cdir.z += pEm->Timer1 >> 1;
            Em37_move(pEm, pEm->pSin_parts_ptr);
            pEm->Timer1 = 0;
            pEm->Timer2 = 0;
        }
        break;
    case 6:
        pEm->Timer0 = 0;
        break;
    case 7:
        if (pEm->Timer0 < 10) {
            pP_ptr[0].Cdir.z -= pEm->Timer0 * 2;
            pP_ptr[1].Cdir.z += pEm->Timer0 * 2;
            pP_ptr[2].Cdir.z += pEm->Timer0 * 2;
            pP_ptr[3].Cdir.z += pEm->Timer0;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }
        if (pEm->Timer0 >= 8 && pEm->Timer0 < 0xAF) {
            pEm->M.t.x += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->M.t.y += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->M.t.z += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
        }
        if (pEm->Timer0 > 0xA5) {
            pP_ptr[0].Cdir.z += 4;
            pP_ptr[1].Cdir.z -= 4;
            pP_ptr[2].Cdir.z -= 4;
            pP_ptr[3].Cdir.z -= 2;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }
        if (pEm->Timer0 == 0xB4) {
            pEm->Routine_2 = 8;
        }
        pEm->Timer0++;
        break;
    case 8:
        break;
    case 9:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x -= pEm->Timer0;
        pEm->Timer0 += 4;
        pEm->Cdir.z += 8;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            pEm->Routine_2 = 10;
            Snd_se_enem(0, pEm);
        }
        break;
    }
}

void Em37_mv0a_br(ENEMY_WORK *pEm) {
}

/* Entry 0xA of Em37_mv_type00: comes out to full length, then sways with animations 9 to 11, a new one every 60 to
   75 frames. Step 4, written by Em36_mv02, plays animation 7 or 8 once. */
void Em37_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->Cdir.x = Em37_mv08_tbl[pEm->Free.em37.No][0];
        pEm->Cdir.y = Em37_mv08_tbl[pEm->Free.em37.No][1];
        pEm->Cdir.z = Em37_mv08_tbl[pEm->Free.em37.No][2];
        pEm->Free.em37.Nemoto_no = 0;
        Snd_se_enem(0, pEm);
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x800) {
            pEm->Routine_2 = 2;
            pEm->anim.w = (((pEm->Free.em37.No % 3) + 9) << 24) + 0x1F00;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
        }
        break;
    case 3:
        Joint_move(pEm, Kan, Seq, 0x40);
        if (--pEm->Timer0 == -1) {
            pEm->anim.w = (((Rnd() % 3) + 9) << 24) +
                             ((Rnd() % 90) << 16) + 0x3F00;
            pEm->Timer0 = (Rnd() & 0xF) + 60;
        }
        break;
    case 4:
        pEm->Routine_2 = 5;
        pEm->anim.w = (((Rnd() & 1) + 7) << 24) + 0x1F00;
        /* fallthrough */
    case 5:
        if (Joint_move(pEm, Kan, Seq, 0x80)) {
            pEm->Routine_2 = 3;
            pEm->anim.w = (((Rnd() % 3) + 9) << 24) + 0x3F00;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
        }
        break;
    }
}

void Em37_mv0b_br(ENEMY_WORK *pEm) {
}

/* Entry 0xB of Em37_mv_type00, for Em36_mv01: swings down like Em37_mv09; a player it touches is hurt (Pl_life_down
   15) and goes to routine 5. Its end then holds its place while em36 moves up; Em36_mv01 writes steps 7 and 9. */
void Em37_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    SVECTOR Sv0;
    s32 start;
    s32 Ck;
    s32 X;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0;
        start = (Rnd() & 3) * 4;
        pEm->Cdir.x = Em37_mv0b_tbl[pEm->Free.em37.No + start][0];
        pEm->Cdir.y = Em37_mv0b_tbl[pEm->Free.em37.No + start][1];
        pEm->Cdir.z = Em37_mv0b_tbl[pEm->Free.em37.No + start][2];
        pEm->Timer1 = 0x40;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        pEm->Free.em37.Nemoto_no = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Size.x = 0;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        Snd_se_enem(0, pEm);
        G.pEnemy[2]->Free.em36.Syoku_flg &= ~(1 << (pEm->Free.em37.No + 4));
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += pEm->Timer0;
        pEm->Timer0 += 8;
        if (pP_ptr->Size.x > 0xC00) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x02001F00;
        }
        pEm->Cdir.z -= pEm->Timer1;
        pEm->Timer1 -= 4;
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x += pEm->Timer0;
        pEm->Timer0 += 0x10;
        if (pP_ptr->Size.x > 0x1000) {
            pP_ptr->Size.x = 0x1000;
            pEm->Routine_2 = 3;
            Snd_se_enem(0xF, pEm);
        }
        /* fallthrough */
    case 3:
        pEm->Cdir.z -= pEm->Timer1;
        if (pEm->Routine_2 == 3) {
            pEm->Timer1 -= 4;
        }
        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        Sv0.x = 0x5DC;
        Sv0.y = 0;
        Sv0.z = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.y += pP_ptr->Workm.t.y;
        Sv0.z += pP_ptr->Workm.t.z;
        if (Sv0.y > 0 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if (Sv0.y < -5000 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if (Sv0.z < -27000 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if (Sv0.z > -19800 && pEm->Timer2 == 0) {
            pEm->Routine_2 = 4;
        }
        if ((pEm->Free.em37.etc_flg & EM37_ETC_TOUCH) && G.Player.Damage_cnt == 0) {
            Pl_life_down(0xF, 1);
            Ck = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
            G.Player.pEnemy_ptr = pEm;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            *(s32 *)&G.Player.Routine_0 = ((~Ck & 1) << 16) + 0x05000000;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            rumble_add_motor0(3, 0);
            rumble_add_motor1(5, 0xFA, 0);
        }
        break;
    case 4:
        pEm->Timer1 = 0x40;
        pEm->Timer0 = 60;
        pEm->Routine_2 = 5;
        pEm->Timer2 = 1;
        Snd_se_enem(2, pEm);
        pEm->Free.em37.Q_timer = 7;
        pEm->Free.em37.part4_step = 1;
        /* fallthrough */
    case 5:
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 6;
            pEm->anim.w = 0x3F00;
            pEm->Timer0 = 8;
            pEm->Free.em37.Pos_x = pEm->M.t.x + 0x2000;
            pEm->Free.em37.Size_x = pP_ptr->Size.x;
        }
        pP_ptr[0].Cdir.z += pEm->Timer1;
        pP_ptr[1].Cdir.z -= pEm->Timer1;
        pP_ptr[2].Cdir.z -= pEm->Timer1;
        pP_ptr[3].Cdir.z -= pEm->Timer1 >> 1;
        pEm->Timer1 -= pEm->Timer2 * 2;
        if (pEm->Timer1 == 0) {
            pEm->Timer0 = 0;
        }
        Em37_move(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr;
        Ck = (pEm->Cdir.z + pP_ptr[0].Cdir.z + pP_ptr[1].Cdir.z + pP_ptr[2].Cdir.z + pP_ptr[3].Cdir.z) & 0xFFF;
        if (Ck > 0x800 && Ck < 0x1000) {
            pP_ptr[0].Cdir.z -= pEm->Timer1;
            pP_ptr[1].Cdir.z += pEm->Timer1;
            pP_ptr[2].Cdir.z += pEm->Timer1;
            pP_ptr[3].Cdir.z += pEm->Timer1 >> 1;
            Em37_move(pEm, pEm->pSin_parts_ptr);
            pEm->Timer1 = 0;
            pEm->Timer2 = 0;
        }
        break;
    case 6:
        pEm->Free.em37.etc_flg |= EM37_ETC_PARTS_KEEP_SIZE;
        pP_ptr[0].Be_flg = (pP_ptr[0].Be_flg & ~PARTS_BE_SCALE) | PARTS_BE_SCALE_WORLD;
        pP_ptr[1].Be_flg &= ~PARTS_BE_SCALE_POS;
        X = pEm->Free.em37.Pos_x - pEm->M.t.x;
        pP_ptr->Size.x = ((X << 8) / 0x2000 * pEm->Free.em37.Size_x) >> 8;
        pEm->Timer0 = 0;
        break;
    case 7:
        if (pEm->Timer0 < 10) {
            pP_ptr[0].Cdir.z -= pEm->Timer0 * 2;
            pP_ptr[1].Cdir.z += pEm->Timer0 * 2;
            pP_ptr[2].Cdir.z += pEm->Timer0 * 2;
            pP_ptr[3].Cdir.z += pEm->Timer0;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }
        if (pEm->Timer0 >= 6 && pEm->Timer0 < 0x50) {
            pEm->M.t.x += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->M.t.y += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->M.t.z += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
        }
        if (pEm->Timer0 > 0x50) {
            pP_ptr[0].Cdir.z += 4;
            pP_ptr[1].Cdir.z -= 4;
            pP_ptr[2].Cdir.z -= 4;
            pP_ptr[3].Cdir.z -= 2;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }
        if (pEm->Timer0 == 0x5A) {
            pEm->Routine_2 = 8;
        }
        X = pEm->Free.em37.Pos_x - pEm->M.t.x;
        pP_ptr->Size.x = ((X << 8) / 0x2000 * pEm->Free.em37.Size_x) >> 8;
        pEm->Timer0++;
        /* fallthrough */
    case 8:
        pEm->Timer2 = 0;
        pEm->anim.w = 0x3F00;
        X = pEm->Free.em37.Pos_x - pEm->M.t.x;
        pP_ptr->Size.x = ((X << 8) / 0x2000 * pEm->Free.em37.Size_x) >> 8;
        break;
    case 9:
        pEm->Cdir.z--;
        pP_ptr->Size.x += 0x80;
        if (pEm->Free.em37.Size_x < pP_ptr->Size.x) {
            pP_ptr->Size.x = pEm->Free.em37.Size_x;
            pP_ptr[0].Be_flg = (pP_ptr[0].Be_flg | PARTS_BE_SCALE) & ~PARTS_BE_SCALE_WORLD;
            pP_ptr[1].Be_flg |= PARTS_BE_SCALE_POS;
            pEm->Routine_2 = 10;
            pEm->Free.em37.etc_flg &= ~EM37_ETC_PARTS_KEEP_SIZE;
            Snd_se_enem(0, pEm);
        }
        Joint_move(pEm, Kan, Seq, 0x40);
        break;
    case 10:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x -= pEm->Timer0;
        pEm->Timer0++;
        pEm->Cdir.z--;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

void Em37_mv0c_br(ENEMY_WORK *pEm) {
}

/* Entry 0xC of Em37_mv_type00: comes out to full length, plays animation 0x16 while it bends up, then draws back to
   entry 0. */
void Em37_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->Cdir.z = 0x40;
        pEm->Cdir.y = 0;
        pEm->Cdir.x = Em37_mv03_dir_tbl[pEm->Free.em37.No] - 0x400;
        G.pEnemy[2]->Free.em36.Syoku_flg |= 1 << (pEm->Free.em37.No + 4);
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x1000) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x16001F00;
            pP_ptr->Size.x = 0x1000;
        }
        break;
    case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        pEm->Cdir.z += 8;
        break;
    case 3:
        pEm->Routine_2 = 4;
        pEm->anim.w = 0x3F00;
    case 4:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x -= 0x80;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            G.pEnemy[2]->Free.em36.Syoku_flg &= ~(1 << (pEm->Free.em37.No + 4));
        }
        pEm->Cdir.z -= 4;
        break;
    }
}

void Em37_mv0d_br(ENEMY_WORK *pEm) {
}

/* A child rises toward the player, turns and bites: while its animation is at frames 0x1A-0x20
   and the bite flag is set it takes hold of the player, then lets go and sinks back. */
void Em37_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->Cdir.z = gEm37RiseBiteTbl[pEm->Free.em37.No].y;
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        pEm->Cdir.x = 0;
        G.pEnemy[2]->Free.em36.Syoku_flg |= 1 << (pEm->Free.em37.No + 4);
        Snd_se_enem(0, pEm);
        pEm->Be_flg |= EM_BE_SOFT_PUSH;
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0xDF4) {
            pEm->Routine_2 = 2;
            pEm->anim.w = (gEm37RiseBiteTbl[pEm->Free.em37.No].x << 24) + 0x1F00;
            pEm->Timer1 = 0;
        }
        pEm->Cdir.z -= 8;
        break;
    case 2:
        pP_ptr->Size.x += 0x40;
        if (pP_ptr->Size.x > 0x1000) {
            pEm->Routine_2 = 3;
            pP_ptr->Size.x = 0x1000;
        }
        pEm->Timer3 = 0;
    case 3:
        if (pEm->anim.b[1] >= 0x15) {
            pEm->Cdir.z += pEm->Timer1;
            pEm->Timer1 += 8;
            if (pEm->Cdir.z > 0) {
                pEm->Cdir.z = 0;
            }
        }
        if (pEm->anim.b[1] >= 0x1A && pEm->anim.b[1] < 0x21 && (pEm->Free.em37.etc_flg & EM37_ETC_TOUCH_OUTER)) {
            if (G.Player.Damage_cnt == 0) {
                Pl_life_down(0xF, 1);
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                *(s32 *)&G.Player.Routine_0 = 0x05030000;
                Snd_se_enem(3, pEm);
                pEm->Timer3 = 1;
                rumble_add_motor0(3, 0);
                rumble_add_motor1(0xA, 0xFA, 0);
            }
            if ((pEm->Free.em37.etc_flg & EM37_ETC_TOUCH_OUTER) && G.Player.Damage_cnt != 0 && pEm->Timer3 == 0 &&
                G.Player.Life >= 0) {
                Pl_life_down(0xA, 1);
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                *(s32 *)&G.Player.Routine_0 = 0x05040000;
                Snd_se_enem(3, pEm);
                pEm->Timer3 = 1;
                rumble_add_motor0(3, 0);
                rumble_add_motor1(0xA, 0xFA, 0);
            }
        }
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        break;
    case 4:
        pEm->Routine_2 = 5;
        pEm->anim.w = 0x3F00;
    case 5:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x -= 0x80;
        if (pP_ptr->Size.x < 0) {
            pP_ptr->Size.x = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            G.pEnemy[2]->Free.em36.Syoku_flg &= ~(1 << (pEm->Free.em37.No + 4));
            pEm->Be_flg &= ~EM_BE_SOFT_PUSH;
        }
        break;
    }
}

void Em37_mv0e_br(ENEMY_WORK *pEm) {
}

/* Entry 0xE of Em37_mv_type00, its end: comes out bleeding, thrashes 100 to 131 frames, falls and hits the floor
   four times, darkens, then shrinks and lies still. */
void Em37_mv0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    SVECTOR Sv;

    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= PARTS_BE_ACTIVE;
        pEm->Cdir.z = 0;
        pEm->Cdir.y = 0;
        pEm->Cdir.x = 0;
        G.pEnemy[2]->Free.em36.Syoku_flg |= 1 << (pEm->Free.em37.No + 4);
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        G.pEnemy[pEm->Free.em37.No + 7]->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        pP_ptr->Size.x += 0x100;
        if (pP_ptr->Size.x > 0x800) {
            pEm->Routine_2 = 2;
            pEm->anim.w = (((Rnd() & 3) + 0x11) << 24) + 0x1F00;
        }
        if (!(pEm->anim.b[1] & 1)) {
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call((((Rnd() & 1) + 0x10) << 16) | (Rnd() * 8 + 0x2770),
                     pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        break;
    case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr->Size.x += 0x100;
        if (pP_ptr->Size.x > 0x1000) {
            pEm->Routine_2 = 3;
            pEm->anim.w = (((Rnd() & 1) + 0x11) << 24) + 0x1F00;
            pEm->Free.em37.Nemoto_no = 1;
            pEm->Timer0 = (Rnd() & 0x1F) + 100;
            pEm->Timer1 = 0;
            pEm->Timer2 = 3;
        }
        if (!(pEm->anim.b[1] & 3)) {
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call((((Rnd() & 1) + 0x10) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x80)) {
            pEm->anim.w = (((Rnd() & 1) + 0x11) << 24) + 0x1F00;
        }
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 4;
            pEm->anim.w = (((Rnd() & 1) + 0x13) << 24) + 0x3F00;
            pEm->Timer2 = 3;
        }
        if (!(pEm->anim.b[1] & 7)) {
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        break;
    case 4:
        Joint_move(pEm, Kan, Seq, 0x40);
        pEm->M.t.y += pEm->Timer0;
        pEm->Timer0 += 2;
        if (pEm->Timer0 > 60) {
            pEm->Timer0 += 30;
        } else {
            if (!(pEm->anim.b[1] & 1)) {
                Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                         pEm->Cdir.y, &pP_ptr->Workm, NULL);
            }
            if (!(pEm->anim.b[1] & 7)) {
                Sv.x = 0x80 - Rnd();
                Sv.y = 0x80 - Rnd();
                Sv.z = 0x80 - Rnd();
                Esp_call((((Rnd() & 1) + 0x10) << 16) | (Rnd() * 8 + 0x1FA0),
                         pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
        }
        if (pEm->M.t.y > -50) {
            pEm->M.t.y -= pEm->Timer0;
            pEm->Timer0 *= -1;
            pEm->Timer0 >>= 4;
            if (--pEm->Timer2 == -1) {
                pEm->Routine_2 = 5;
                pEm->Timer0 = 150;
            }
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr[0].Workm, NULL);
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr[1].Workm, NULL);
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr[2].Workm, NULL);
            Snd_se_enem(1, pEm);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(10, 0xFA, 0);
        }
        break;
    case 5:
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            pEm->anim.w = (((Rnd() & 1) + 0x13) << 24) + 0x3F00;
        }
        if (--pEm->Timer0 == -1) {
            pEm->anim.w = (((Rnd() + Rnd()) % 3 + 9) << 24) + 0x7F00;
            pEm->Routine_2 = 6;
        }
        if (!(pEm->Timer0 & 3)) {
            pP_ptr->Poly_rgb.w += 0xFFFEFEFF;
            pP_ptr->block.prim_color = byteswap32(pP_ptr->Poly_rgb.w) | 0xFF;
        }
        if (!(pEm->anim.b[1] & 1)) {
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call(((Rnd() & 1) << 16) | (Rnd() * 8 + 0x1FA0),
                     pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        break;
    case 6:
        Joint_move(pEm, Kan, Seq, 0x20);
        pP_ptr->Size.x -= 6;
        pP_ptr->Size.y -= 0x20;
        pP_ptr->Size.z += 0x10;
        if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x20) {
            pP_ptr->Poly_rgb.w -= 1;
        }
        if (pP_ptr->Poly_rgb.w & 0xFF00) {
            pP_ptr->Poly_rgb.w -= 0x100;
        }
        if ((pP_ptr->Poly_rgb.w & 0xFF0000) != 0x300000) {
            pP_ptr->Poly_rgb.w -= 0x10000;
        }
        pP_ptr->block.prim_color = byteswap32(pP_ptr->Poly_rgb.w) | 0xFF;
        if (pEm->anim.b[2] == 0x40) {
            pEm->Routine_2 = 7;
        }
        break;
    case 7:
        break;
    }
}

void em37_wait_trigger_check(ENEMY_WORK *pEm) {
}

void em37_wait_trigger(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *parts = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xD000000;
        pEm->Cdir.z = 0;
        pEm->Cdir.y = 0;
        pEm->Cdir.x = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        G.pEnemy[pEm->Free.em37.No + 7]->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        parts->Size.x = 0x1000;
        if (pEm->Sce_free0 & EM37_SCE_START) {
            pEm->Routine_2 = 1;
        }
        break;
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x40);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x1080000;
        pEm->Free.em37.Nemoto_no = 0;
        parts->Size.x = 0;
        pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
        G.pEnemy[pEm->Free.em37.No + 7]->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
        break;
    }
}

void Em37_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em37_dm[(pEm->Routine_1 - 1) * 9 + pEm->Damage_no](pEm, Kan, Seq);
}

void Em37_dm00(void) {
}

void Em37_dm01(void) {
}

void Em37_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em37_tbl[(pEm->Routine_1 - 1) * 9 + pEm->Damage_no](pEm, Kan, Seq);
}

void Em37_die00(void) {
}

/* Routine_0 4: runs Pldamage_Em37_tbl by Routine_1, the same as Pldamege_Em237. */
void Em37_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em37_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em37_sce00(void) {
}

void Em37_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

/* Routine_0 5 of a player this arm hits: runs Pldamage_Em37_tbl by Routine_1. */
void Pldamege_Em237(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em37_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player bitten: animation 3 or 4 by Routine_1, pulled toward em36 (object 2) 800 at first and half as far each
   frame, then free again. */
void Em37_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    MATRIX M;
    SVECTOR Sv0;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = (((pEm->Routine_1 & 1) + 3) << 24) + 0x300;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad((((pEm->Routine_1 & 1) + 1) << 16) | 0x4000001, &pEm->M.t);
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        Sv0.y = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.pEnemy[2]->M.t.x,
                                      G.pEnemy[2]->M.t.z);
        Sv0.x = 0;
        Sv0.z = 0;
        RotMatrix(&Sv0, &M);
        Sv0.x = 800;
        Sv0.y = 0;
        ApplyMatrixSV(&M, &Sv0, &pEm->Spd.v);
    case 1:
        pEm->Routine_2 += Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x200);
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        pEm->Spd.v.x >>= 1;
        pEm->Spd.v.z >>= 1;
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x1000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        break;
    }
}

/* The player knocked over: thrown back along x until they hit a wall, then they fall, get up and can move again. */
void Em37_pldm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02060300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 800;
        pEm->Spd.v.z = 0;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        Snd_se_stad(0x04010001, &pEm->M.t);
        pEm->Timer2 = 5;
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        /* fallthrough */
    case 2:
        pEm->M.t.x -= 100;
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
        }
        if ((pEm->Sca_info.w & SCA_HIT_WALL) && pEm->Timer2 == 0) {
            pEm->Routine_2 = 3;
            pEm->anim.w = 0x300;
            pEm->Spd.v.x = 0;
            Snd_se_stad(0x04020001, &pEm->M.t);
            Snd_se_stad(0x02290001, &pEm->M.t);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(6, 0xFA, 0);
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->anim.w = 0x01000300;
            pEm->Routine_2 = 4;
        }
        break;
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 5;
            pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
            pEm->Neck_flg = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            G.Status_flg &= ~STATUS_NO_MENU;
        }
        break;
    case 5:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x200 | LATE_BACKWARD) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
    Add_speedXZ(pEm, 0x800);
}

void em37_player_knocked_down(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    MATRIX m;
    SVECTOR rot;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04070700;
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad(0x04020001, &pEm->M.t);
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        rot.y = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.pEnemy[2]->M.t.x,
                             G.pEnemy[2]->M.t.z);
        rot.x = 0;
        rot.z = 0;
        RotMatrix(&rot, &m);
        rot.x = 600;
        rot.y = 0;
        ApplyMatrixSV(&m, &rot, &pEm->Spd.v);
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->anim.w = 0x03000300;
            pEm->Routine_2 = 2;
            pEm->Timer0 = 15;
        }
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        pEm->Spd.v.x >>= 1;
        pEm->Spd.v.z >>= 1;
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x400);
        if (--pEm->Timer0 == -1) {
            pEm->anim.w = 0x01000300;
            pEm->Routine_2 = 3;
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 4;
            pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
            pEm->Neck_flg = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            G.Status_flg &= ~STATUS_NO_MENU;
        }
        break;
    case 4:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x200 | LATE_BACKWARD)) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

void em37_player_stagger_steps(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    MATRIX m;
    SVECTOR rot;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05000700;
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad(0x04020001, &pEm->M.t);
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        rot.y = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.pEnemy[2]->M.t.x,
                             G.pEnemy[2]->M.t.z);
        rot.x = 0;
        rot.z = 0;
        RotMatrix(&rot, &m);
        rot.x = 600;
        rot.y = 0;
        ApplyMatrixSV(&m, &rot, &pEm->Spd.v);
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->anim.w = 0x03000300;
            pEm->Routine_2 = 2;
            pEm->Timer0 = 15;
        }
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        pEm->Spd.v.x >>= 1;
        pEm->Spd.v.z >>= 1;
        if (pEm->anim.b[1] == 3 || pEm->anim.b[1] == 11) {
            Snd_se_walk(2, 0, pEm);
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x400);
        if (--pEm->Timer0 == -1) {
            pEm->anim.w = 0x01000300;
            pEm->Routine_2 = 3;
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->anim.w = 0x06000700;
            pEm->Routine_2 = 4;
            pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
            pEm->Neck_flg = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            G.Status_flg &= ~STATUS_NO_MENU;
        }
        break;
    case 4:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x200 | LATE_BACKWARD)) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

/* Would run the player's death by it, but Pldie_Em37_tbl has no entries. */
void Pldie_Em137(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em37_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Works out the object's turn and the world matrices of parts 0 to 3, for code that needs them before drawing. */
void Em37_trans(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, &pP_ptr[0].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr[1].Workm, &pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(&pP_ptr[2].Workm, &pP_ptr[3].M, &pP_ptr[3].Workm);
}

/* Remakes the matrices of parts 0 to 3 after their Cdir was changed by hand. */
void Em37_move(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    RotMatrix(&pP_ptr[0].Cdir, &pP_ptr[0].M);
    RotMatrix(&pP_ptr[1].Cdir, &pP_ptr[1].M);
    RotMatrix(&pP_ptr[2].Cdir, &pP_ptr[2].M);
    RotMatrix(&pP_ptr[3].Cdir, &pP_ptr[3].M);
}

/* Sets up its three joints (G5s_jh0_head to G5s_jh2_head) from Mem_top on; returns where they end. */
s32 G5s_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    return Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh2_head,
                  Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh1_head,
                         Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh0_head, Mem_top)));
}

/* Moves the skin over the three joints with the parts, then draws it. */
void G5s_Jh_move(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    s32 n;
    s32 i;

    MulJh(pEm, pP_ptr, G5s_jh0_head);
    MulJh(pEm, pP_ptr, G5s_jh1_head);
    MulJh(pEm, pP_ptr, G5s_jh2_head);
    if (gCamera.jh_move_count != 0) {
        if (++gCamera.jh_move_count == 8) {
            gCamera.jh_move_count = 0;
        }
        n = pP_ptr->block.mesh->items->num_vertices;
        for (i = 0; i < n; i++) { /* empty in the game too */
        }
    }
    Jh_sort(pEm, pP_ptr);
}

/* Turns Cdir.x toward (Vec_y, Vec_z) by Add_dir, seen from the side: Vec_y is a height, set against the
   object's own y. */
void Goto00_x(ENEMY_WORK *pEm, s32 Vec_y, s32 Vec_z, s16 Add_dir) {
    s16 Dir;
    u16 d;

    Dir = Direction_ck(pEm->M.t.y, -pEm->M.t.z, Vec_y, -Vec_z);
    d = (Add_dir + (Dir - pEm->Cdir.x)) & 0xFFF;
    if (d < (Add_dir << 1)) {
        pEm->Cdir.x = Dir;
        return;
    }
    Dir = pEm->Cdir.x - Add_dir;
    pEm->Cdir.x = Dir;
    if (d < 0x801) {
        pEm->Cdir.x = Dir + (Add_dir << 1);
    }
}

/* Places its four boxes on part 1, part 0 and between them. EM37_ETC_TOUCH would tell that the player touches one, but
   Oba_ck_hit answers 0 while its second object has EM_BE_NOT_PUSHED, which Em37_Init sets. */
void Em37_ob_at(ENEMY_WORK *pEm) {
    PARTS_W *parts = pEm->pSin_parts_ptr;
    PARTS_W *pP_ptr = &parts[1];
    SVECTOR Sv;

    pEm->Atd[0].X = pP_ptr->Workm.t.x;
    pEm->Atd[0].Y = pP_ptr->Workm.t.y;
    pEm->Atd[0].Z = pP_ptr->Workm.t.z;
    pEm->Atd[1].X = parts[0].Workm.t.x;
    pEm->Atd[1].Y = parts[0].Workm.t.y;
    pEm->Atd[1].Z = parts[0].Workm.t.z;
    Sv.x = pEm->Atd[1].X - pEm->Atd[0].X;
    Sv.y = pEm->Atd[1].Y - pEm->Atd[0].Y;
    Sv.z = pEm->Atd[1].Z - pEm->Atd[0].Z;
    pEm->Atd[2].X = pEm->Atd[0].X + (Sv.x >> 2);
    pEm->Atd[2].Y = pEm->Atd[0].Y + (Sv.y >> 2);
    pEm->Atd[2].Z = pEm->Atd[0].Z + (Sv.z >> 2);
    pEm->Atd[3].X = pEm->Atd[0].X + (Sv.x >> 1);
    pEm->Atd[3].Y = pEm->Atd[0].Y + (Sv.y >> 1);
    pEm->Atd[3].Z = pEm->Atd[0].Z + (Sv.z >> 1);
    pEm->At_em_no = 0xFF;
    pEm->Free.em37.etc_flg &= ~(EM37_ETC_TOUCH | EM37_ETC_TOUCH_OUTER);
    pEm->Free.em37.etc_flg |= Oba_ck_hit((ENEMY_WORK *)&G.Player, pEm) << 1;
}

/* Places the four boxes of an EM37_TYPE_BOXES object on parts 3, 2 and 1 of its arm and between the last two; sets
   the arm's EM37_ETC_TOUCH and EM37_ETC_TOUCH_OUTER when one touches the player. */
void Em37_ob_at1(ENEMY_WORK *pEm) {
    ENEMY_WORK *pO = G.pEnemy[pEm->Free.em37.No - 1];
    PARTS_W *parts = pO->pSin_parts_ptr;
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    pP_ptr = &parts[3];
    pEm->Atd[0].X = pP_ptr->Workm.t.x;
    pEm->Atd[0].Y = pP_ptr->Workm.t.y;
    pEm->Atd[0].Z = pP_ptr->Workm.t.z;
    pP_ptr = &parts[2];
    pEm->Atd[1].X = pP_ptr->Workm.t.x;
    pEm->Atd[1].Y = pP_ptr->Workm.t.y;
    pEm->Atd[1].Z = pP_ptr->Workm.t.z;
    pP_ptr = &parts[1];
    pEm->Atd[2].X = pP_ptr->Workm.t.x;
    pEm->Atd[2].Y = pP_ptr->Workm.t.y;
    pEm->Atd[2].Z = pP_ptr->Workm.t.z;
    Sv.x = pEm->Atd[1].X - pEm->Atd[2].X;
    Sv.y = pEm->Atd[1].Y - pEm->Atd[2].Y;
    Sv.z = pEm->Atd[1].Z - pEm->Atd[2].Z;
    pEm->Atd[3].X = pEm->Atd[2].X + (Sv.x >> 1);
    pEm->Atd[3].Y = pEm->Atd[2].Y + (Sv.y >> 1);
    pEm->Atd[3].Z = pEm->Atd[2].Z + (Sv.z >> 1);
    pEm->At_em_no = 0xFF;
    pO->Free.em37.etc_flg &= ~(EM37_ETC_TOUCH | EM37_ETC_TOUCH_OUTER);
    pO->Free.em37.etc_flg |= Oba_ck_hit(pEm, (ENEMY_WORK *)&G.Player) * (EM37_ETC_TOUCH | EM37_ETC_TOUCH_OUTER);
}

/* Clones pMoto into a new object: takes the first free slot of pEnemy[2..] (up to 0x20 tries;
   Work_no is the count left), carves the object out of pFree_work, copies pMoto's model, routines and
   position, and resets its state. */
ENEMY_WORK *EM37_Set_enemy_work(u8 Id, ENEMY_WORK *pMoto) {
    Global *pG = &G;
    ENEMY_WORK **ppEm = &pG->pEnemy[2];
    u32 Mem_top;
    ENEMY_WORK *pEm;
    s32 n = 0x20;

    while ((*ppEm)->Be_flg & EM_BE_ACTIVE) {
        n--;
        ppEm++;
        if (n == 0) {
            break;
        }
    }
    if (ppEm >= pG->ppEnemy_end) {
        pG->ppEnemy_end = ppEm + 1;
    }
    Mem_top = pG->pFree_work;
    *ppEm = (ENEMY_WORK *) Mem_top;
    pG->Enemy_num++;
    pEm = (ENEMY_WORK *) Mem_top;
    pEm->pSa_dat = pMoto->pSa_dat;
    pEm->pSeq_t_ptr = pMoto->pSeq_t_ptr;
    pEm->pKan_t_ptr = pMoto->pKan_t_ptr;
    pEm->pSub0_seq_t_ptr = pMoto->pSub0_seq_t_ptr;
    pEm->pSub0_kan_t_ptr = pMoto->pSub0_kan_t_ptr;
    pEm->pSub1_seq_t_ptr = pMoto->pSub1_seq_t_ptr;
    pEm->pSub1_kan_t_ptr = pMoto->pSub1_kan_t_ptr;
    pEm->pRoom_seq_t_ptr = pMoto->pRoom_seq_t_ptr;
    pEm->pRoom_kan_t_ptr = pMoto->pRoom_kan_t_ptr;
    pEm->block.model = pMoto->block.model;
    pEm->Poly_rgb = 0x808080;
    pEm->block.prim_color = 0x808080FF;
    pEm->Model_type = pMoto->Model_type;
    pEm->Clut = pMoto->Clut;
    pEm->Tpage = pMoto->Tpage;
    pEm->block.pTmd2 = (TMD_MEM *) ((u8 *) pEm->block.model + 0x1C);
    pEm->Id = pMoto->Id;
    pEm->Type = pMoto->Type;
    pEm->nFloor = pMoto->nFloor;
    pEm->Ground = pMoto->Ground;
    pEm->pTbefore_func = pMoto->pTbefore_func;
    pEm->pTafter_func = pMoto->pTafter_func;
    pEm->Sc_id = pMoto->Sc_id;
    pEm->Atd[0] = pMoto->Atd[0];
    *(AT_DATA *) &pEm->Atd[1].X = *(AT_DATA *) &pMoto->Atd[1].X;
    *(AT_DATA *) &pEm->Atd[2].X = *(AT_DATA *) &pMoto->Atd[2].X;
    pEm->Super_matrix = pMoto->Super_matrix;
    pEm->Super_vector = pMoto->Super_vector;
    pEm->pSuper = pMoto->pSuper;
    pEm->Old_x = pMoto->Old_x;
    pEm->Old_y = pMoto->Old_y;
    pEm->Old_z = pMoto->Old_z;
    pEm->Size = pMoto->Size;
    pEm->Em_set_flg = pMoto->Em_set_flg;
    pEm->nOba = pMoto->nOba;
    Mem_top = (s32) model_copy_for_obj(pMoto, pEm, (u8 *) pEm + 0x300);
    pEm->M.t.x = pMoto->M.t.x;
    pEm->M.t.y = pMoto->M.t.y;
    pEm->M.t.z = pMoto->M.t.z;
    pEm->Cdir.x = 0;
    pEm->Cdir.y = 0;
    pEm->Cdir.z = 0;
    pEm->M.m = gIdentityRotation;
    pEm->Be_flg = EM_BE_ACTIVE;
    pEm->Work_no = n;
    *(s32 *)&pEm->Routine_0 = 0;
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Status_flg = 0;
    pEm->Spd.b[6] = 0;
    pEm->Sce_flg = 0;
    pEm->Spl_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->Timer0 = 0;
    pEm->Timer1 = 0;
    pEm->Root_ck_cnt = pG->Enemy_num & 7;
    pEm->pTbefore_func = NULL;
    pEm->pTafter_func = NULL;
    pEm->pOn_om = NULL;
    pG->pFree_work = (s32) PartsWork_set(pEm, (PARTS_W *) Mem_top);
    return pEm;
}

/* While Q_timer runs, sets this arm's bit in em36's Q0_t and shakes the pad. */
void Em37_hari_quake(ENEMY_WORK *pEm) {
    G.pEnemy[2]->Free.em36.Q0_t &= ~(2 << pEm->Free.em37.No);
    if (pEm->Free.em37.Q_timer != 0) {
        pEm->Free.em37.Q_timer--;
        G.pEnemy[2]->Free.em36.Q0_t |= 2 << pEm->Free.em37.No;
        rumble_add_motor1(3, 0x82, 0);
        rumble_add_motor1_ramp(0x19, 0x82, 0, 3);
    }
}

void em37_show_part4(ENEMY_WORK *pEm) {
    switch (pEm->Free.em37.part4_step) {
    case 0:
        break;
    case 1:
        pEm->pSin_parts_ptr[4].Be_flg = (pEm->pSin_parts_ptr[4].Be_flg & ~PARTS_BE_NO_JOINT_DRAW) | PARTS_BE_OWN_WORKM;
        pEm->Free.em37.part4_step = 2;
        pEm->Free.em37.part4_timer = 150;
    case 2:
        if (--pEm->Free.em37.part4_timer == 0xFFFF) {
            pEm->Free.em37.part4_step = 3;
        }
        break;
    case 3:
        pEm->pSin_parts_ptr[4].Be_flg = (pEm->pSin_parts_ptr[4].Be_flg | PARTS_BE_NO_JOINT_DRAW) & ~PARTS_BE_OWN_WORKM;
        pEm->Free.em37.part4_step = 0;
        break;
    }
}
