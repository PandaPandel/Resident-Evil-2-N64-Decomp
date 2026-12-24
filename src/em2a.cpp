#include "common.h"
#include "game.h"
#include "collision.h"
#include "dm_esp.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "em2a.h"
#include "em_life.h"

void Em2a_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_taiki_br(ENEMY_WORK *pEm);
void Em2a_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_walk_br(ENEMY_WORK *pEm);
void Em2a_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_walkf_br(ENEMY_WORK *pEm);
void Em2a_walkf(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_c_br(ENEMY_WORK *pEm);
void Em2a_att_c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att2_r_br(ENEMY_WORK *pEm);
void Em2a_att2_r(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att2_l_br(ENEMY_WORK *pEm);
void Em2a_att2_l(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_w_br(ENEMY_WORK *pEm);
void Em2a_att_w_em2a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_t_br(ENEMY_WORK *pEm);
void Em2a_att_t(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_cf_br(ENEMY_WORK *pEm);
void Em2a_att_cf(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_117_br(ENEMY_WORK *pEm);
void Em2a_117(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_30a_br(ENEMY_WORK *pEm);
void Em2a_30a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_602_br(ENEMY_WORK *pEm);
void Em2a_602(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_507_br(ENEMY_WORK *pEm);
void Em2a_507(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_604l_br(ENEMY_WORK *pEm);
void Em2a_604l(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_604c_br(ENEMY_WORK *pEm);
void Em2a_20d_br(ENEMY_WORK *pEm);
void Em2a_20d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_cri_br(ENEMY_WORK *pEm);
void Em2a_cri(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_612_br(ENEMY_WORK *pEm);
void Em2a_612(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_pl_dm_c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_dm_down(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_dm_no(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_pl_dm(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_pl_dm_b_em2a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

DM_ESP Blood_tbl_em2a[] = {
    { { 200, 400, -200 }, 16384, 0 },
    { { 200, 600, 300 }, 16384, 0 },
    { { 200, 900, 0 }, 16384, 0 },
    { { 200, 700, -100 }, 16384, 0 },
    { { 200, 1100, 500 }, 16384, 0 },
    { { 200, 1100, -300 }, 16384, 0 },
    { { 200, 100, 200 }, 16384, 8 },
    { { 200, 200, -100 }, 16384, 0 },
    { { 200, 0, 100 }, 16384, 8 },
    { { 200, 0, 100 }, 16384, 0 },
    { { 200, -100, 400 }, 16000, 8 },
    { { 300, 200, 100 }, 16405, 11 },
    { { 200, -300, 200 }, 16384, 8 },
    { { 200, -300, -100 }, 16384, 8 },
    { { 200, -200, -300 }, 16384, 8 },
    { { 200, 0, -100 }, 16384, 8 },
    { { 100, 200, 200 }, 16000, 13 },
    { { 300, -58, -59 }, 16406, 9 },
    { { -300, 500, 200 }, 18500, 0 },
    { { -300, 700, -200 }, 18500, 0 },
    { { -300, 900, 0 }, 18500, 0 },
    { { -300, 1100, -400 }, 18500, 0 },
    { { -300, 600, -500 }, 18500, 0 },
    { { -300, 1100, 400 }, 18500, 0 },
    { { -300, -200, -100 }, 18500, 8 },
    { { -300, 0, 200 }, 18500, 8 },
    { { -300, 100, -100 }, 18500, 8 },
    { { -300, -100, 100 }, 18500, 0 },
    { { -300, 100, -300 }, 18500, 0 },
    { { -300, 300, 0 }, 18500, 0 },
    { { -200, -300, 200 }, 18300, 8 },
    { { -150, -200, -100 }, 18300, 8 },
    { { -200, 0, -200 }, 18300, 8 },
    { { -120, -200, 300 }, 18500, 8 },
    { { -100, 300, -100 }, 18500, 10 },
    { { -150, -100, -100 }, 18300, 9 },
};

JH_TBL Ty_jh0_tbl[] = {
    { 0, 0x1000 },
    { 1, 0x1000 },
    { 2, 0x1000 },
    { 3, 0x1000 },
    { 4, 0x1000 },
    { 5, 0x1000 },
    { 6, 0x1000 },
    { 7, 0x1000 },
    { 8, 0x1000 },
    { 9, 0x1000 },
    { 0xA, 0x1000 },
    { 0xB, 0x1000 },
    { 0xC, 0x1000 },
    { 0xD, 0x1000 },
    { 0x1C, 0x1000 },
    { 0x1D, 0x1000 },
    { 0x24, 0x1000 },
    { 0x25, 0x1000 },
    { 0x28, 0x1000 },
    { 0x29, 0x1000 },
    { 0x2E, 0x1000 },
    { 0x2F, 0x1000 },
    { 0x32, 0x1000 },
    { 0x37, 0x1000 },
    { 0x54, 0x1000 },
    { 0x55, 0x1000 },
    { 0x56, 0x1000 },
    { 0x57, 0x1000 },
    { 0x58, 0x1000 },
    { 0x59, 0x1000 },
    { 0x5A, 0x1000 },
    { 0x5B, 0x1000 },
    { 0x18, 0x1000 },
    { 0x2A, 0x1000 },
};

JH_HEAD Ty_jh0_head[] = {
    { 0, 1, 0x22, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 26, -42, 335, 0 },
     Ty_jh0_tbl },
};

JH_TBL Ty_jh1_tbl[] = {
    { 0x15, 0x1000 },
    { 0x16, 0x1000 },
    { 0x17, 0x1000 },
    { 0x1F, 0x1000 },
    { 0x22, 0x1000 },
    { 0x30, 0x1000 },
    { 0x36, 0x1000 },
    { 0x4A, 0x1000 },
    { 0x4B, 0x1000 },
    { 0x4C, 0x1000 },
    { 0x41, 0x800 },
    { 0x42, 0x800 },
    { 0x43, 0x800 },
    { 0x44, 0x800 },
    { 0x45, 0x800 },
    { 0x46, 0x800 },
    { 0x47, 0x800 },
    { 0x48, 0 },
    { 0x49, 0 },
    { 0x4D, 0 },
    { 0xE, 0 },
    { 0x11, 0 },
    { 0x13, 0 },
    { 0x20, 0 },
    { 0x26, 0 },
    { 0x31, 0 },
    { 0x35, 0 },
    { 0x5C, 0 },
    { 0x5D, 0 },
    { 0x5E, 0 },
    { 0x5F, 0 },
    { 0x60, 0 },
    { 0x61, 0 },
    { 0x62, 0 },
    { 0x63, 0 },
    { 0x64, 0 },
    { 0x65, 0 },
    { 0x66, 0 },
};

JH_HEAD Ty_jh1_head[] = {
    { 1, 2, 0x26, NULL, NULL, NULL, NULL, { 26, -42, 335, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 17, -994, 315, 0 },
     Ty_jh1_tbl },
};

JH_TBL Ty_jh2_tbl[] = {
    { 0x19, 0x1000 },
    { 0x1A, 0x1000 },
    { 0x1B, 0x1000 },
    { 0x1E, 0x1000 },
    { 0x23, 0x1000 },
    { 0x2D, 0x1000 },
    { 0x33, 0x1000 },
    { 0x4E, 0x1000 },
    { 0x4F, 0x1000 },
    { 0x50, 0x1000 },
    { 0x3A, 0x800 },
    { 0x3B, 0x800 },
    { 0x3C, 0x800 },
    { 0x3D, 0x800 },
    { 0x3E, 0x800 },
    { 0x3F, 0x800 },
    { 0x40, 0x800 },
    { 0x10, 0 },
    { 0x12, 0 },
    { 0x14, 0 },
    { 0x21, 0 },
    { 0x27, 0 },
    { 0x2C, 0 },
    { 0x34, 0 },
    { 0x51, 0 },
    { 0x52, 0 },
    { 0x53, 0 },
    { 0x67, 0 },
    { 0x68, 0 },
    { 0x69, 0 },
    { 0x6A, 0 },
    { 0x6B, 0 },
    { 0x6C, 0 },
    { 0x6D, 0 },
    { 0x6E, 0 },
    { 0x6F, 0 },
    { 0x70, 0 },
    { 0x71, 0 },
};

JH_HEAD Ty_jh2_head[] = {
    { 4, 5, 0x26, NULL, NULL, NULL, NULL, { 26, -42, -335, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 },
     { 17, -994, -315, 0 }, Ty_jh2_tbl },
};

JH_TBL Ty_jh3_tbl[] = {
    { 0x38, 0x800 },
    { 0x39, 0x800 },
};

JH_HEAD Ty_jh3_head[] = {
    { 1, 4, 2, NULL, NULL, NULL, NULL, { 26, -42, 335, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 26, -42, -335, 0 },
     Ty_jh3_tbl },
};

JH_TBL Ty_jh4_tbl[] = {
    { 0xF, 0x800 },
    { 0x2B, 0x800 },
};

JH_HEAD Ty_jh4_head[] = {
    { 2, 5, 2, NULL, NULL, NULL, NULL, { 17, -994, 315, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 17, -994, -315, 0 },
     Ty_jh4_tbl },
};

DM_ESP Flame_tbl[] = {
    { { 330, 100, 200 }, 6834, 8 },
    { { 290, -300, -300 }, 5734, 8 },
    { { 300, 0, 0 }, 6476, 2 },
    { { -400, 0, 0 }, 6476, 2 },
    { { -300, -400, 0 }, 6476, 6 },
    { { 300, -100, 0 }, 6476, 5 },
    { { 100, 100, 0 }, 5256, 13 },
};

DM_ESP2 Spark_tbl_em2a[] = {
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -500, 0, 0 }, 0, 0, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 300, 0, 0 }, 0, 0, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -500, 100, 0 }, 0, 5, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -400, -500, 100 }, 0, 7, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 350, -400, 100 }, 0, 8, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, -100 }, 0, 0xA, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 300, -200, 0 }, 0, 3, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 350, 500, 100 }, 0, 4, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
};

u8 Em2a_sce_rtn[] = {
    9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x11,
};

ObjMoveFunc Em2a_routine_0[] = {
    Em2a_Init,
    Em2a_Move,
    Em2a_Damage,
    Em2a_Die,
    Em2a_Scenario,
    NULL,
    NULL,
    Em2a_Dead,
};

ObjFunc Em2a_mv_br[] = {
    Em2a_taiki_br,
    Em2a_walk_br,
    Em2a_walkf_br,
    Em2a_att_c_br,
    Em2a_att2_r_br,
    Em2a_att2_l_br,
    Em2a_att_w_br,
    Em2a_att_t_br,
    Em2a_att_cf_br,
    Em2a_117_br,
    Em2a_30a_br,
    Em2a_602_br,
    Em2a_507_br,
    Em2a_604l_br,
    Em2a_604c_br,
    Em2a_20d_br,
    Em2a_cri_br,
    Em2a_612_br,
};

ObjMoveFunc Em2a_mv[] = {
    Em2a_taiki,
    Em2a_walk,
    Em2a_walkf,
    Em2a_att_c,
    Em2a_att2_r,
    Em2a_att2_l,
    Em2a_att_w_em2a,
    Em2a_att_t,
    Em2a_att_cf,
    Em2a_117,
    Em2a_30a,
    Em2a_602,
    Em2a_507,
    Em2a_604l,
    Em2a_604c,
    Em2a_20d,
    Em2a_cri,
    Em2a_612,
};

ObjMoveFunc Em2a_damage[] = {
    Em2a_dm_f,
    Em2a_dm_b,
    NULL,
    Em2a_dm_down,
    Em2a_dm_no,
};

ObjMoveFunc Em2a_pldm_tbl[] = {
    Em2a_pl_dm,
    Em2a_pl_dm_b_em2a,
    Em2a_pl_dm_c,
    NULL,
};

/* Sets up the five joints of its skin (Ty_jh0_head to Ty_jh4_head) from Mem_top on; returns where they end. */
s32 Ty_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    return Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh4_head,
        Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh3_head,
            Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh2_head,
                Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh1_head,
                    Jh_set(pEm, pEm->pSin_parts_ptr, Ty_jh0_head, Mem_top)))));
}

/* Moves the skin over the five joints with the parts, then draws it. */
void Ty_Jh_move(ENEMY_WORK *pEm) {
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh0_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh1_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh2_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh3_head);
    MulJh(pEm, pEm->pSin_parts_ptr, Ty_jh4_head);
    Jh_sort(pEm, pEm->pSin_parts_ptr);
}

/* Returns 1, once per attack (Timer0), when part Parts_no is within At_dis of the player and the animation between
   frames Start and End. Keeps the part's place in Pold_x and Pold_z. */
s32 Em2a_Att_ck(ENEMY_WORK *pEm, u32 Parts_no, u16 Start, u16 End, u32 At_dis) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    u32 Dis;
    Vec3i *pos = &G.Player.M.t;

    Dis = SquareRoot0((pos->x - pParts[Parts_no].Workm.t.x) * (pos->x - pParts[Parts_no].Workm.t.x) +
                       (pos->z - pParts[Parts_no].Workm.t.z) * (pos->z - pParts[Parts_no].Workm.t.z));
    pEm->Free.em2a.Pold_x = pParts[Parts_no].Workm.t.x;
    pEm->Free.em2a.Pold_z = pParts[Parts_no].Workm.t.z;
    if (pEm->anim.b[1] >= Start && End >= pEm->anim.b[1] && pEm->Timer0 == 0 && At_dis >= Dis) {
        pEm->Timer0 = 1;
        return 1;
    }
    return 0;
}

// True once, when a part's sweep from its old to its new position crosses the player inside the
// frame window.
s32 Att_ck2(ENEMY_WORK *pEm, u32 Parts_no, u16 Start, u16 End, u32 At_dis, u32 At_w) {
    ENEMY_WORK *player = (ENEMY_WORK *)&G.Player;
    s16 Old_x = pEm->Free.em2a.Pold_x;
    s16 Old_z = pEm->Free.em2a.Pold_z;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    u32 Dis;
    s32 Dir0;
    s32 Dir1;
    s32 Dir2;

    pEm->Free.em2a.Pold_x = pParts[Parts_no].Workm.t.x;
    pEm->Free.em2a.Pold_z = pParts[Parts_no].Workm.t.z;
    if (pEm->anim.b[1] >= Start && End >= pEm->anim.b[1]) {
        Dis = SquareRoot0((pEm->M.t.x - pParts[Parts_no].Workm.t.x) * (pEm->M.t.x - pParts[Parts_no].Workm.t.x) +
                          (pEm->M.t.z - pParts[Parts_no].Workm.t.z) * (pEm->M.t.z - pParts[Parts_no].Workm.t.z));
        Dis += SquareRoot0((pEm->M.t.x - Old_x) * (pEm->M.t.x - Old_x) +
                           (pEm->M.t.z - Old_z) * (pEm->M.t.z - Old_z)) + 500 + At_w;
        Dis >>= 1;
        if (pEm->Timer0 == 0 && pEm->L_pl < Dis) {
            Dir0 = Direction_ck(pEm->M.t.x, pEm->M.t.z, Old_x, Old_z);
            Dir1 = Direction_ck(pEm->M.t.x, pEm->M.t.z, pParts[Parts_no].Workm.t.x, pParts[Parts_no].Workm.t.z);
            if (Dir1 < Dir0) {
                Dir2 = Dir0;
                Dir0 = Dir1;
                Dir1 = Dir2;
            }
            Dir1 = (Dir1 - Dir0) & 0xFFF;
            if (Dir1 >= 0x800) {
                Dir0 = Dir1 + Dir0 - 0x1000;
                Dir1 = 0x1000 - Dir1;
            }
            Dir0 -= At_dis;
            Dir1 += At_dis * 2;
            Dir2 = (Direction_ck(pEm->M.t.x, pEm->M.t.z, player->M.t.x, player->M.t.z) - Dir0) & 0xFFF;
            if (Dir2 > 0 && Dir2 < Dir1) {
                pEm->Timer0 = 1;
                return 1;
            }
        }
    }
    return 0;
}

/* Hurts the player by Att (Pl_life_down); when that kills, sends the player to routine 3. */
void Em2a_add_dm(u32 Att) {
    if (Pl_life_down(Att, 0) & PL_LIFE_DEAD) {
        *(s32 *)&G.Player.Routine_0 = 0x3000000;
    }
}

u32 S_rnd_em2a(u8 N, u32 *pBuf, u32 *pBuf2) {
    u32 b;

    if (*pBuf > 32 || --*pBuf == 0) {
        *pBuf = N;
        *pBuf2 = 0x80000000 >> (Rnd() % N);
    }
    b = *pBuf2;
    *pBuf2 = b << 1;
    return b >> 31;
}

/* The angle from pEm to the player, less its own heading, as -0x800..0x7FF. */
s32 Get_dir_pl_em2a(ENEMY_WORK *pEm) {
    s16 Dir;

    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, ((ENEMY_WORK *)&G.Player)->M.t.x, ((ENEMY_WORK *)&G.Player)->M.t.z);
    Dir = (Dir - pEm->Cdir.y) & 0xFFF;
    if (Dir > 0x800) {
        Dir |= 0xF000;
    }
    return Dir;
}

/* Sends the player to routine 2, a hit from in front or, when both face the same way, from behind. */
void Pl_dm_set_normal(ENEMY_WORK *pEm) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    *(s32 *)&pPl->Routine_0 = 0x02000000;
    pPl->Routine_1 += Cdir_ck(pPl, pEm);
    pPl->pEnemy_ptr = pEm;
}

/* Sends the player to routine 5 with pEm's animations for it. pSv is where part Parts_no was: a blow from behind
   turns the player along pEm's heading (Routine_1 1), any other turns the player to face pEm. */
void Pl_dm_set_em2a(ENEMY_WORK *pEm, SVECTOR *pSv, s32 Parts_no) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    PARTS_W *pParts;

    *(s32 *)&pPl->Routine_0 = 0x05000000;
    pParts = &pEm->pSin_parts_ptr[Parts_no];
    if (((Direction_ck(pSv->x, pSv->z, pPl->Old_x, pPl->Old_z) - pPl->Cdir.y + 0x400) & 0xFFF) < 0x800) {
        Goto01(pPl, pEm->Cdir.y, 0x200);
        pSv->x = pPl->M.t.x + (pParts->Workm.t.x - pSv->x);
        pSv->z = pPl->M.t.z + (pParts->Workm.t.z - pSv->z);
        pPl->Routine_1++;
    } else {
        Goto01(pPl, pEm->Cdir.y - 0x800, 0x200);
        pSv->x = pPl->M.t.x - (pParts->Workm.t.x - pSv->x);
        pSv->z = pPl->M.t.z - (pParts->Workm.t.z - pSv->z);
    }
    pPl->pEnemy_ptr = pEm;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
}

void Dm_eff_em2a(ENEMY_WORK *pEm) {
    pEm->Free.em2a.Dm_eff_rtn = 0;
    switch (pEm->Free.em2a.Dm_wep) {
    case ITEM_KNIFE:
        break;
    case ITEM_HAND_GUN_VP70:
    case ITEM_HAND_GUN_BROWNING:
    case ITEM_C_HAND_GUN:
        Dm_eff_blood_em2a(pEm, 1, 0, 6, 0x1000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_MAGNUM:
    case ITEM_C_MAGNUM:
        Dm_eff_blood_em2a(pEm, 1, 0, 6, 0x1600, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_SHOTGUN:
        Dm_eff_blood_em2a(pEm, 4, 0, 6, 0x1500, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        Dm_eff_blood_em2a(pEm, 2, 0, 6, 0x1400, DM_BLOOD_BY_SIDE);
        break;
    case ITEM_C_SHOTGUN:
        Dm_eff_blood_em2a(pEm, 4, 0, 6, 0x1500, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        Dm_eff_blood_em2a(pEm, 4, 0, 6, 0x1400, DM_BLOOD_BY_SIDE);
        break;
    case ITEM_G_LAUNCHER_GRENADE:
        Dm_eff_blood_em2a(pEm, 5, 5, 4, 0x1000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_G_LAUNCHER_FLAME:
        Dm_eff_flame(pEm);
        break;
    case ITEM_G_LAUNCHER_ACID:
        Dm_eff_blood_em2a(pEm, 5, 4, 9, 0x1500, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_BOW_GUN:
        break;
    case ITEM_COLT_SAA:
        Dm_eff_blood_em2a(pEm, 1, 0, 6, 0x1000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_SPARK_SHOT:
        Dm_eff_spark_em2a(pEm);
        break;
    case ITEM_FLAMETHROWER:
        Dm_eff_blood_em2a(pEm, 5, 5, 4, 0x1600, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_S_MACHINE_GUN:
    case ITEM_GATLING_GUN:
        Dm_eff_0f_em2a(pEm);
        break;
    case ITEM_R_LAUNCHER:
    case ITEM_MACHINE_GUN:
        break;
    }
}

void Dm_eff_blood_em2a(ENEMY_WORK *pEm, u32 No, s32 Id, s32 Type, s32 Zoom, s32 Flg) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    u32 base = 0;
    u32 range = 36;
    DM_ESP *pEsp;
    SVECTOR Svec; // never used

    if (Flg & DM_BLOOD_BY_SIDE) {
        if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
            base = 18;
        }
        range = 18;
    }
    if (Flg & DM_BLOOD_BY_DAMAGE) {
        range = 6;
        base += (pEm->Damage_no % 3) * 6;
    }
    while (No-- > 0) {
        pEsp = &Blood_tbl_em2a[base + Rnd() % range];
        Esp_call((Id << 24) | (Type << 16) | Zoom, pEm->Cdir.y + pEsp->Dir_y, &pParts[pEsp->Parts].Workm,
                 (SVECTOR *)&pEsp->pos);
    }
}

/* The sub machine gun and the Gatling gun, 0xF and 0x12: blood at the hit, then again at frames 4, 7 and 10 while
   KEY_FIRE is held. */
void Dm_eff_0f_em2a(ENEMY_WORK *pEm) {
    static s32 Damage_no;
    static s32 Damage_old;

    switch (pEm->Free.em2a.Dm_eff_rtn) {
    case 0:
        Damage_no = pEm->Damage_no;
        Dm_eff_blood_em2a(pEm, 1, 0, 6, 0x1000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        pEm->Free.em2a.Dm_eff_func = Dm_eff_0f_em2a;
        pEm->Free.em2a.Dm_eff_rtn++;
        return;
    case 4:
    case 7:
    case 10:
        Damage_old = pEm->Damage_no;
        pEm->Damage_no = Damage_no;
        if (G.Key & KEY_FIRE) {
            Dm_eff_blood_em2a(pEm, 1, 0, 6, 0x1000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        }
        pEm->Damage_no = Damage_old;
        if (pEm->Free.em2a.Dm_eff_rtn == 10) {
            pEm->Free.em2a.Dm_eff_func = NULL;
        }
        break;
    }
    pEm->Free.em2a.Dm_eff_rtn++;
}

void Dm_eff_disp_em2a(ENEMY_WORK *pEm, u32 No, s32 Id, s32 Type, s32 Zoom, DM_ESP *pEsp) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    MATRIX *pos;

    while (No-- > 0) {
        pos = &pParts[pEsp->Parts].Workm;
        Esp_call((Id << 24) | (Type << 16) | (Zoom + (Rnd() << 1)),
                             pEm->Cdir.y + pEsp->Dir_y, pos, (SVECTOR *)&pEsp->pos);
        pEsp++;
    }
}

void Dm_eff_flame(ENEMY_WORK *pEm) {
    DM_ESP *pEsp = Flame_tbl;
    u32 No;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    MATRIX *pos;

    for (No = 0; No < 7; No++) {
        pos = &pParts[pEsp->Parts].Workm;
        Esp_call(pEsp->Dir_y | 0x05040000, pEm->Cdir.y, pos, (SVECTOR *)&pEsp->pos);
        pEsp++;
    }
}

/* The Spark Shot, 0xE: each frame starts the next row of Spark_tbl_em2a (effect 6 on a part), over 24 frames. */
void Dm_eff_spark_em2a(ENEMY_WORK *pEm) {
    static DM_ESP2 *pEsp2;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    MATRIX *pMat;

    if (pEm->Free.em2a.Dm_eff_rtn == 0) {
        pEsp2 = Spark_tbl_em2a;
        pEm->Free.em2a.Dm_eff_func = Dm_eff_spark_em2a;
        pEm->Free.em2a.Dm_eff_rtn++;
        return;
    }
    do {
        if (!(pEsp2->Next_flg & SPARK_NONE)) {
            pMat = &pParts[pEsp2->Parts].Workm;
            Esp_call(((Rnd() << 1) + 0x1000) | 0x06000000, 0, pMat, (SVECTOR *)&pEsp2->pos);
        }
    } while ((pEsp2++)->Next_flg & SPARK_MORE);
    if (pEm->Free.em2a.Dm_eff_rtn == 24) {
        pEm->Free.em2a.Dm_eff_func = NULL;
    }
    pEm->Free.em2a.Dm_eff_rtn++;
}

/* Turns Cdir.y away from (Vec_x, Vec_z) by Add_dir (toward it when Add_dir is negative). */
void Goto00_r(ENEMY_WORK *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir) {
    s16 Dir;
    s32 t;
    u16 d;

    Dir = (Direction_ck(pEm->M.t.x, pEm->M.t.z, Vec_x, Vec_z) + 0x800) & 0xFFF;
    t = Add_dir;
    if (t & 0x8000) {
        Add_dir = -t;
        Dir = (Dir + 0x800) & 0xFFF;
    }
    d = (Add_dir + (Dir - pEm->Cdir.y)) & 0xFFF;
    if (d < (Add_dir << 1)) {
        pEm->Cdir.y = Dir;
        return;
    }
    pEm->Cdir.y -= Add_dir;
    if (d <= 0x800) {
        pEm->Cdir.y += Add_dir + Add_dir;
    }
}

s32 Sca_escape(ENEMY_WORK *pEm) {
    SCA_DATA *pSca = pEm->pSca_hit_data;
    s16 Dir;

    if (pSca == NULL) {
        return 1;
    }
    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pSca->X + (pSca->W >> 1), pSca->Z + (pSca->D >> 1));
    Dir = (Dir - pEm->Cdir.y) & 0xFFF;
    if (Dir > 0x800) {
        Dir |= 0xF000;
    }
    if (Dir > 0) {
        return -1;
    }
    return 1;
}

/* The object's frame: its routine, its attacks' waits, the running damage effect (Dm_eff_func), its sounds, then
   its collision. Old_dis is how far it moved. */
void Em12a(ENEMY_WORK *pEm) {
    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    Em2a_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (pEm->Free.em2a.LRpunch_wait != 0) {
        pEm->Free.em2a.LRpunch_wait--;
    }
    if (pEm->Free.em2a.Cfpunch_wait != 0) {
        pEm->Free.em2a.Cfpunch_wait--;
    }
    if (pEm->Free.em2a.blow_wait != 0) {
        pEm->Free.em2a.blow_wait--;
    }
    if (pEm->Free.em2a.grab_wait != 0) {
        pEm->Free.em2a.grab_wait--;
    }
    if (pEm->Free.em2a.Dm_eff_func != NULL) {
        pEm->Free.em2a.Dm_eff_func(pEm);
    }
    if (!(pEm->Free.em2a.Attribute & EM2A_ATTR_NO_SEQ_SOUND)) {
        Em_seq_sound(pEm);
    }
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    pEm->Free.em2a.Old_dis = SquareRoot0((pEm->M.t.x - pEm->Old_x) * (pEm->M.t.x - pEm->Old_x) +
                                         (pEm->M.t.z - pEm->Old_z) * (pEm->M.t.z - pEm->Old_z));
}

/* Drawn after the parts (pTafter_func): the skin over its joints. */
void Em2a_after(ENEMY_WORK *pEm) {
    Ty_Jh_move(pEm);
}

void Em22a_Pldamage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* Health from the table of the difficulty (SYS_EASY). */
#define EM2A_SET_LIFE(work, i)                                                     \
    (work)->Life = (G.System_flg & SYS_EASY) ? Em2a_life_easy[i] + 20000 \
                                                         : Em2a_life[i] + 20000

/* Bits 8-9 of Type. */
#define EM2A_SET_LEVEL(work, level)                              \
    do {                                                           \
        (work)->Type = ((work)->Type & ~EM2A_TYPE_LEVEL_MASK) | ((level) << 8);   \
    } while (0)

/* Sets the object up: health and level by difficulty and room, its parts and its handlers. */
void Em2a_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    PARTS_W *part;
    u32 St_room;

    if ((pEm->Type & EM2A_TYPE_SCENE_MASK) != 7) {
        s32 old1 = pEm->pKan_t_ptr;

        Kan = Seq = pEm->pSub0_kan_t_ptr;
        pEm->pKan_t_ptr = Seq;
        Seq = pEm->pSub0_seq_t_ptr;
        pEm->pSub0_kan_t_ptr = old1;
        pEm->pSub0_seq_t_ptr = pEm->pSeq_t_ptr;
        pEm->pSeq_t_ptr = Seq;
    }
    G.pPldamage_Em[26] = Em22a_Pldamage;
    *(s32 *)&pEm->Routine_0 = 0x01010000;
    pEm->Free.em2a.Attribute = 0;
    pEm->anim.w = 0xFF000000;
    if (pEm->Type & EM_TYPE_NO_TARGET) {
        pEm->Routine_1 = Em2a_sce_rtn[pEm->Type & EM2A_TYPE_SCENE_MASK];
    }
    switch ((pEm->Type & EM2A_TYPE_LEVEL_MASK) >> 8) {
    case 0:
        pEm->Life = 20250;
        break;
    case 1:
        pEm->Free.em2a.Attribute |= 6;
        EM2A_SET_LIFE(pEm, 0);
        break;
    case 2:
        pEm->Free.em2a.Attribute |= 0x4B;
        EM2A_SET_LIFE(pEm, 1);
        break;
    case 3:
        pEm->Free.em2a.Attribute |= 0x1A;
        EM2A_SET_LIFE(pEm, 2);
        break;
    }
    St_room = ((G.Stage_no + 1) << 8) + G.Room_no;
    if (St_room == 0x117) {
        EM2A_SET_LIFE(pEm, 3);
        EM2A_SET_LEVEL(pEm, 1);
    }
    if (St_room == 0x10D) {
        EM2A_SET_LIFE(pEm, 4);
        EM2A_SET_LEVEL(pEm, 1);
    }
    if (St_room == 0x507) {
        EM2A_SET_LIFE(pEm, 5);
        EM2A_SET_LEVEL(pEm, 1);
    }
    if (St_room == 0x109) {
        EM2A_SET_LIFE(pEm, 6);
        EM2A_SET_LEVEL(pEm, 1);
    }
    if (St_room == 0x20D) {
        EM2A_SET_LIFE(pEm, 7);
        EM2A_SET_LEVEL(pEm, 1);
    }
    if (St_room == 0x20C) {
        EM2A_SET_LIFE(pEm, 8);
        EM2A_SET_LEVEL(pEm, 2);
    }
    if (St_room == 0x602) {
        EM2A_SET_LIFE(pEm, 9);
        EM2A_SET_LEVEL(pEm, 2);
    }
    pEm->Be_flg = EM_BE_ACTIVE;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Free.em2a.Pold_z = 0;
    pEm->Free.em2a.Pold_x = 0;
    pEm->Free.em2a.Dm_eff_rtn = 0;
    pEm->Free.em2a.Dm_eff_func = NULL;
    pEm->Free.em2a.LRpunch_wait = 0;
    pEm->Free.em2a.Cfpunch_wait = 0;
    pEm->Free.em2a.blow_wait = 0;
    pEm->Free.em2a.grab_wait = 0;
    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pEm->Neck_no = 9;
    pEm->pEnemy_neck = (ENEMY_WORK *)&G.Player;
    pEm->Neck_flg = 0;
    part = &pEm->pSin_parts_ptr[9];
    part->Free.neck.Add_dir_y = 0x14;
    part->Free.neck.Add_dir_z = 0x14;
    part->Free.neck.L_rot_y = 0x230;
    part->Free.neck.L_rot_z = 0x138;
    part->Free.neck.N_rot_y = 0;
    part->Free.neck.N_rot_z = 0;
    pEm->anim.w = 0x01000000;
    Joint_move(pEm, Kan, Seq, 0x100);
    pParts->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    pEm->pTafter_func = Em2a_after;
    G.pFree_work = Ty_Jh_init(pEm, G.pFree_work);
    pEm->Atd[0].W = 700;
    pEm->Atd[0].Ofs_y = -0x6A4;
    pEm->Atd[0].At_h = 0x6A4;
    pEm->Eff_at_r = 800;
    pEm->Be_flg |= EM_BE_HITTABLE_ALL;
    pEm->Atd[0].At_w = 700;
    pEm->Atd[0].D = 700;
    pEm->Atd[0].At_d = 700;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    Kage_work_set(&pEm->pKage_work, 0, 0x02EE0226, 0, &pEm->M.t);
}

void Em2a_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2a_mv_br[pEm->Routine_1](pEm);
    Em2a_mv[pEm->Routine_1](pEm, Kan, Seq);
    Mot_play_init(pEm, pEm->Free.em2a.Rno_bak);
    pEm->Free.em2a.Rno_bak = *(s32 *)&pEm->Routine_0;
}

/* Picks the next step from the player's Life, the distance L_pl and the angle Get_dir_pl_em2a
   gives; a step word is stored only when one test passes. */
void Em2a_brain(ENEMY_WORK *pEm) {
    SVECTOR Svec;
    Vec3i Vec;
    s16 Dir;
    s16 Dir2;
    s32 near;

    if (G.Player.Routine_0 == 5) {
        if (G.Player.Routine_1 == 1) {
            return;
        }
    }
    if (G.Player.Life < 0) {
        return;
    }
    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
    Dir2 = Get_dir_pl_em2a(pEm);
    if (abs_s32(Dir2) < 0x2AA && pEm->L_pl < 2000) {
        if (G.Player.Life <= 70) {
            Svec.z = 0;
            Svec.x = G.Player.Atd[0].At_w + 0x12C;
            Rot_vector(Dir, &Svec, &Svec);
            Vec.x = Svec.x + G.Player.M.t.x;
            Vec.z = Svec.z + G.Player.M.t.z;
            if (Sca_ck_hit(&Vec, 0, 1 << G.Player.nFloor, SCA_ID_STOPS_PLAYER) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01060000;
                return;
            }
        }
    }
    if (G.Player.Life < 0x33 && pEm->Free.em2a.grab_wait == 0) {
        if (abs_s32(Dir2) < 0x2AA && pEm->L_pl < 2200) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
            return;
        }
    }
    if (pEm->Free.em2a.LRpunch_wait != 0 && pEm->Free.em2a.blow_wait == 0) {
        if (abs_s32(Dir2) < 0x2AA && pEm->L_pl < 2200) {
            *(s32 *)&pEm->Routine_0 = 0x01060000;
            return;
        }
    }
    if (G.Player.Life >= 0x29) {
        if (pEm->Free.em2a.LRpunch_wait == 0) {
            near = 0;
            if (pEm->L_pl < 0x898) {
                if (abs_s32(Dir2) < 800 && (abs_s32(Dir2) >= 36 || pEm->L_pl < 1600)) {
                    if ((pEm->Free.em2a.Attribute & 0x40) && (Rnd() & 2)) {
                        pEm->Free.em2a.Attribute &= ~0x20;
                    } else {
                        pEm->Free.em2a.Attribute |= 0x20;
                    }
                    if (Dir2 > 0) {
                        *(s32 *)&pEm->Routine_0 = 0x01040000;
                    } else {
                        *(s32 *)&pEm->Routine_0 = 0x01050000;
                    }
                    return;
                }
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            }
        }
    } else if (pEm->Free.em2a.LRpunch_wait == 0 && pEm->L_pl < 0x7D0) {
        if (abs(Dir2) < 0x1F4) {
            pEm->Free.em2a.Attribute |= 0x20;
            if (Dir2 > 0) {
                *(s32 *)&pEm->Routine_0 = 0x01040000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01050000;
            }
            return;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
    }
    if (pEm->Free.em2a.Cfpunch_wait == 0 && (pEm->Type & EM2A_TYPE_LEVEL_MASK) != 0x100 && pEm->Routine_1 != 2 &&
        G.Player.Life >= 0x51 && (Rnd() & 0x1F) == 8 && (pEm->L_pl > 3200 && pEm->L_pl < 3700)) {
        if (abs_s32(Dir2) < 200) {
            *(s32 *)&pEm->Routine_0 = 0x01080000;
        }
    }
}

/* Empty: in routine 0 it does nothing. */
void Em2a_taiki_br(ENEMY_WORK *pEm) {

}

/* Empty: in routine 0 it does nothing. */
void Em2a_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* No checks: Em2a_walk makes them itself (Em2a_brain). */
void Em2a_walk_br(ENEMY_WORK *pEm) {

}

void Em2a_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 near;

    Em2a_brain(pEm);
    if ((pEm->Type & EM2A_TYPE_LEVEL_MASK) == 0x100) {
        near = pEm->L_pl <= 6500;
    } else {
        near = pEm->L_pl <= 5500;
    }
    if (!near) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
        return;
    }
    Get_dir_pl_em2a(pEm);
    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->anim.b[1] = 0;
        pEm->Routine_2++;
    case 1:
        Mot_play_sp(pEm, 1, 0xF, 0);
        if (pEm->pSca_hit_data != 0) {
            if (Goto01_ck(pEm, Sca_get_dir(&pEm->M.t, pEm->pSca_hit_data) * 0x400 + 0x800, 0x50) == 0) {
                pEm->Timer0++;
            } else if (pEm->Timer0 < 16) {
                pEm->Timer0 = 0;
            }
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x30);
        if (pEm->pSca_hit_data != 0 && pEm->Timer0 > 60) {
            pEm->Cdir.y += Sca_escape(pEm) << 5;
            if (pEm->Timer0 >= 93) {
                pEm->Timer0 = 0;
            }
        }
        break;
    }
}

/* No checks: Em2a_walkf makes them itself (Em2a_brain). */
void Em2a_walkf_br(ENEMY_WORK *pEm) {

}

/* The walk from afar (animation 8), toward Dest_x, Dest_z: Em2a_brain may pick an attack, and within 3800 of a
   living player it takes the near walk (routine 1). After 60 frames of facing a wall it touches it is turned aside
   one step (Sca_escape). */
void Em2a_walkf(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    Em2a_brain(pEm);
    if (G.Player.Life >= 0 && pEm->L_pl < 3800) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        return;
    }
    Get_dir_pl_em2a(pEm);
    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Routine_2++;
    case 1:
        Mot_play_sp(pEm, 8, 0xF, 0);
        if (pEm->pSca_hit_data != 0) {
            if (Goto01_ck(pEm, Sca_get_dir(&pEm->M.t, pEm->pSca_hit_data) * 0x400 + 0x800, 0x50) == 0) {
                pEm->Timer0++;
            } else if (pEm->Timer0 < 16) {
                pEm->Timer0 = 0;
            }
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        if (pEm->Timer0 > 60) {
            pEm->Cdir.y += Sca_escape(pEm) << 5;
            if (pEm->Timer0 >= 49) {
                pEm->Timer0 = 0;
            }
        }
        break;
    }
}

/* No checks: Em2a_att_c ends the routine itself. */
void Em2a_att_c_br(ENEMY_WORK *pEm) {

}

// The grab: part 12 catches the player in frames 0x38-0x3B and takes 50 life; when that kills, the
// player goes to routine 5 and pEm to Em2a_cri.
/* Routine 3 (animation 2): in frames 0x38 to 0x3B part 12 hits a player within 850, once, damage 50. A killing blow
   starts the player's Em2a_pl_dm_c and its own Em2a_cri. Called off before frame 52, and not tried again for 30
   frames, when the player is off to the side or over 4200 away. */
void Em2a_att_c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR Svec;
    SVECTOR Bpos;
    s16 a;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
    case 1:
        a = Get_dir_pl_em2a(pEm);
        if ((pEm->anim.b[1] > 0 && pEm->anim.b[1] < 52) && (abs_s32(a) > 850 || pEm->L_pl > 4200)) {
            pEm->Routine_2 = 3;
            pEm->Free.em2a.grab_wait = 30;
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            break;
        }
        pEm->Routine_2 += Mot_play_sp(pEm, 2, 0xF, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 4);
        Svec.x = pEm->Free.em2a.Pold_x;
        Svec.z = pEm->Free.em2a.Pold_z;
        if (Em2a_Att_ck(pEm, 12, 0x38, 0x3B, 0x352)) {
            Snd_se_enem(2, pEm);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(8, 0xFF, 0);
            rumble_add_motor1_ramp(4, 0xFF, 40, 8);
            Pl_dm_set_em2a(pEm, &Svec, 12);
            Bpos.x = pParts[12].Workm.t.x;
            Bpos.y = pParts[12].Workm.t.y;
            Bpos.z = pParts[12].Workm.t.z;
            if (Bpos.y < pEm->Ground - 3000) {
                Bpos.y = pEm->Ground - 3000;
            }
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            Em2a_add_dm(50);
            if (G.Player.Life < 0) {
                G.Player.Life = -1;
                *(s32 *)&pPl->Routine_0 = 0x05020000;
                G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
                *(s32 *)&pEm->Routine_0 = 0x01100000;
            }
        }
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x1010000;
        break;
    case 3:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 4);
        pEm->anim.b[1] = 0;
        Mot_play(pEm, 2, 0xF, 0);
        if (--pEm->Timer0 == 0) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
        }
        break;
    }
}

/* No checks: Em2a_att2_r ends the routine itself. */
void Em2a_att2_r_br(ENEMY_WORK *pEm) {

}

/* Routine 4, a swing of part 12 (animation 6): hits the player in frames 5 to 14, once, damage 20, then it walks
   (routine 1), with no other swing for 35 frames (LRpunch_wait). */
void Em2a_att2_r(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR Svec;
    SVECTOR Bpos;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
    case 1:
        if (Mot_play_sp(pEm, 6, 3, 0)) {
            pEm->Free.em2a.LRpunch_wait = 35;
            *(s32 *)&pEm->Routine_0 = 0x1010000;
        }
        Goto00(pEm, pPl->M.t.x, pPl->M.t.z, 8);
        Svec.x = pEm->Free.em2a.Pold_x;
        Svec.z = pEm->Free.em2a.Pold_z;
        if (Att_ck2(pEm, 12, 5, 14, 600, pPl->Atd[0].At_w * 2)) {
            Snd_se_enem(2, pEm);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(5, 220, 0);
            rumble_add_motor1_ramp(4, 220, 40, 5);
            Pl_dm_set_em2a(pEm, &Svec, 12);
            Bpos.x = pParts[12].Workm.t.x;
            Bpos.y = pParts[12].Workm.t.y;
            Bpos.z = pParts[12].Workm.t.z;
            if (Bpos.y < pEm->Ground - 3000) {
                Bpos.y = pEm->Ground - 3000;
            }
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            Em2a_add_dm(20);
        }
        pEm->Spd.v.z = 100;
        break;
    }
}

/* No checks: Em2a_att2_l ends the routine itself. */
void Em2a_att2_l_br(ENEMY_WORK *pEm) {

}

/* Routine 5, a swing of part 15 (animation 7): hits the player in frames 5 to 14, once, damage 20, then it walks
   (routine 1), with no other swing for 35 frames (LRpunch_wait). */
void Em2a_att2_l(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR Svec;
    SVECTOR Bpos;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
    case 1:
        if (Mot_play_sp(pEm, 7, 3, 0)) {
            pEm->Free.em2a.LRpunch_wait = 35;
            *(s32 *)&pEm->Routine_0 = 0x1010000;
        }
        Goto00(pEm, pPl->M.t.x, pPl->M.t.z, 8);
        Svec.x = pEm->Free.em2a.Pold_x;
        Svec.z = pEm->Free.em2a.Pold_z;
        if (Att_ck2(pEm, 15, 5, 14, 600, pPl->Atd[0].At_w * 2)) {
            Snd_se_enem(2, pEm);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(5, 220, 0);
            rumble_add_motor1_ramp(4, 220, 40, 5);
            Pl_dm_set_em2a(pEm, &Svec, 15);
            Bpos.x = pParts[15].Workm.t.x;
            Bpos.y = pParts[15].Workm.t.y;
            Bpos.z = pParts[15].Workm.t.z;
            if (Bpos.y < pEm->Ground - 3000) {
                Bpos.y = pEm->Ground - 3000;
            }
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            Em2a_add_dm(20);
        }
        break;
    }
}

/* No checks: Em2a_att_w_em2a ends the routine itself. */
void Em2a_att_w_br(ENEMY_WORK *pEm) {

}

/* By Routine_2: 0 and 1 turn toward the player and, when Em2a_Att_ck passes, send the player to
   the damage routine, take 40 life and raise two Esp_calls at part 12 (y at least Ground - 3000);
   2 goes back to the walk. */
void Em2a_att_w_em2a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Bpos;
    PARTS_W *pParts = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
    case 1:
        pEm->Routine_2 += Mot_play_sp(pEm, 0xC, 0xF, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
        if (Em2a_Att_ck(pEm, 0xC, 0x2F, 0x32, 0x226) != 0) {
            Snd_se_enem(2, pEm);
            *(s32 *)&G.Player.Routine_0 = 0x02000000;
            G.Player.Routine_1 += Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
            Bpos.x = pParts[12].Workm.t.x;
            Bpos.y = pParts[12].Workm.t.y;
            Bpos.z = pParts[12].Workm.t.z;
            if (Bpos.y < pEm->Ground - 3000) {
                Bpos.y = pEm->Ground - 3000;
            }
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            Bpos.y += 100;
            Esp_call(0x2B00, 0, &gIdentityMatrix, &Bpos);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(8, 0xFF, 0);
            rumble_add_motor1_ramp(4, 0xFF, 40, 8);
            Em2a_add_dm(40);
        }
        break;
    case 2:
        pEm->Free.em2a.blow_wait = 50;
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        break;
    }
}

/* No checks: Em2a_att_t ends the routine itself. */
void Em2a_att_t_br(ENEMY_WORK *pEm) {

}

/* Routine 7 (animation 15): part 15 hits a player within 950 in frames 14 to 19, once, damage 10, then it walks
   (routine 1). Step 2 is a second blow of 10 at frame 22, the animation in reverse. Nothing in this file starts the
   routine or its step 2. */
void Em2a_att_t(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR Svec;
    SVECTOR Bpos;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
    case 1:
        if (Mot_play_sp(pEm, 15, 15, 0)) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
        }
        Goto00(pEm, pPl->M.t.x, pPl->M.t.z, 8);
        Svec.x = pEm->Free.em2a.Pold_x;
        Svec.z = pEm->Free.em2a.Pold_z;
        if (Em2a_Att_ck(pEm, 15, 14, 19, 950)) {
            Snd_se_enem(2, pEm);
            Goto00(pPl, pEm->M.t.x, pEm->M.t.z, 0x100);
            *(s32 *)&pPl->Routine_0 = 0x2000000;
            Bpos.x = pParts[15].Workm.t.x;
            Bpos.y = pParts[15].Workm.t.y;
            Bpos.z = pParts[15].Workm.t.z;
            if (Bpos.y < pEm->Ground - 3000) {
                Bpos.y = pEm->Ground - 3000;
            }
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(8, 220, 0);
            rumble_add_motor1_ramp(6, 220, 40, 8);
            Em2a_add_dm(10);
            pEm->Free.em2a.Attribute |= 0x20;
        }
        break;
    case 2:
        pEm->anim.b[0] = 15;
        if (Mot_play_sp(pEm, 15, 0, 1)) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
        }
        Goto00(pEm, pPl->M.t.x, pPl->M.t.z, 8);
        if (pEm->anim.b[1] == 22) {
            Snd_se_enem(2, pEm);
            Goto00(pPl, pEm->M.t.x, pEm->M.t.z, 0x100);
            Pl_dm_set_normal(pEm);
            Bpos.x = pParts[15].Workm.t.x;
            Bpos.y = pParts[15].Workm.t.y;
            Bpos.z = pParts[15].Workm.t.z;
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            rumble_add_motor0(3, 0);
            rumble_add_motor1_ramp(12, 160, 40, 0);
            Em2a_add_dm(10);
        }
        break;
    }
}

/* No checks: Em2a_att_cf ends the routine itself. */
void Em2a_att_cf_br(ENEMY_WORK *pEm) {

}

/* Routine 8 (animation 3), turning to the player: in frames 21 to 25 part 12 hits a player within 750, once, damage
   30; then it walks (routine 1). Not again for 200 frames (Cfpunch_wait). */
void Em2a_att_cf(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;
    SVECTOR Bpos;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Free.em2a.Cfpunch_wait = 200;
        pEm->Timer0 = 0;
    case 1:
        pEm->Routine_2 += Mot_play_sp(pEm, 3, 15, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 24);
        Svec.x = pEm->Free.em2a.Pold_x;
        Svec.z = pEm->Free.em2a.Pold_z;
        if (Em2a_Att_ck(pEm, 12, 21, 25, 750)) {
            Snd_se_enem(2, pEm);
            rumble_add_motor0(3, 0);
            rumble_add_motor1(8, 220, 0);
            rumble_add_motor1_ramp(4, 220, 40, 8);
            Pl_dm_set_em2a(pEm, &Svec, 12);
            Bpos.x = pParts[12].Workm.t.x;
            Bpos.y = pParts[12].Workm.t.y;
            Bpos.z = pParts[12].Workm.t.z;
            Esp_call(0x2400, 0, &gIdentityMatrix, &Bpos);
            Em2a_add_dm(30);
        }
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x1010000;
        break;
    }
}

/* No checks: Em2a_117 ends the routine itself. */
void Em2a_117_br(ENEMY_WORK *pEm) {

}

/* For the script: once Sce_free0 is set it is put in place for animation 14; at frame 51 it is lifted 1000 a frame
   for ten frames, sets Sce_free1 and is put at a second place, and at the animation's end it walks (routine 1). */
void Em2a_117(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 10;
        pEm->Routine_2++;
        pEm->Sce_free0 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS | EM_BE_NO_SHADOW;
    case 1:
        if (pEm->Sce_free0 != 0) {
            G.Status_flg |= STATUS_CUT_LOCKED;
            pEm->M.t.x = -23867;
            pEm->M.t.y = -11400;
            pEm->M.t.z = 504;
            pEm->Cdir.y = 0x800;
            pEm->Routine_2++;
        }
        break;
    case 2:
        if (Mot_play_sp(pEm, 14, 0, 0)) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            pEm->Be_flg &= ~(EM_BE_THROUGH_WALLS | EM_BE_NO_SHADOW);
        }
        if (pEm->anim.b[1] == 51) {
            if (pEm->Timer0 != 0) {
                pEm->Timer0--;
                pEm->M.t.y -= 1000;
                if (pEm->Timer0 == 0) {
                    pEm->Sce_free1 = EM2A_SCE1_GO_ON;
                }
                pEm->anim.b[1] = 50;
            } else {
                pEm->M.t.x = -25650;
                pEm->M.t.y = -14401;
                pEm->M.t.z = -4200;
                pEm->Cdir.y = 0xC20;
                pEm->Type &= ~EM_TYPE_NO_TARGET;
            }
        }
        break;
    }
}

/* No checks: Em2a_30a does not end. */
void Em2a_30a_br(ENEMY_WORK *pEm) {

}

void Em2a_30a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Sce_free0 = 0;
        pEm->Neck_flg |= NECK_TO_POINT;
        pEm->Routine_2++;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    case 1:
        if (!(pEm->Sce_free0 & EM2A_SCE_START)) {
            break;
        }
        pEm->Routine_2++;
    case 2:
        Mot_play_sp(pEm, 1, 0, 0);
        if (pEm->Sce_free0 & EM2A_SCE_STOP) {
            pEm->anim.w = 0x1F00;
            pEm->Routine_2++;
        }
        break;
    case 3:
        pEm->anim.b[0] = 0;
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x80);
        if (pEm->Sce_free0 & EM2A_SCE_GO_ON) {
            pEm->Routine_2++;
        }
        break;
    case 4:
        Mot_play_sp(pEm, 1, 0x1F, 0);
        break;
    }
}

/* No checks: Em2a_602 ends the routine itself. */
void Em2a_602_br(ENEMY_WORK *pEm) {

}

/* For the script: once Sce_free0 is set it falls from 4000 up at 1000 a frame, lands (the rest of animation 0x0E)
   and, once Sce_free1 is set, walks (routine 1). */
void Em2a_602(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Sce_free0 = 0;
        pEm->Sce_free1 = 0;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sce_free0 == 0) {
            break;
        }
        pEm->M.t.y = -4000;
        pEm->anim.w = 0x0E330000;
        pEm->Type &= ~EM_TYPE_NO_TARGET;
        pEm->Routine_2++;
    case 2:
        pEm->anim.b[0] = 0xE;
        pEm->anim.b[1] = 0x33;
        Joint_move(pEm, Kan, Seq, 0x1000);
        if ((pEm->M.t.y += 1000) == 0) {
            pEm->Routine_2++;
        }
        break;
    case 3:
        pEm->anim.b[0] = 0xE;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x1000);
        break;
    case 4:
        if (pEm->Sce_free1 != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    }
}

/* No checks: Em2a_507 ends the routine itself. */
void Em2a_507_br(ENEMY_WORK *pEm) {

}

void Em2a_507(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Sce_free0 = 0;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sce_free0 & EM2A_SCE_LET_GO) {
            pEm->Routine_2 = 5;
            break;
        }
        if (pEm->Sce_free0 == 0) {
            break;
        }
        pEm->Routine_2++;
    case 2:
        Mot_play_sp(pEm, 1, 0xF, 0);
        if (!(pEm->Sce_free0 & EM2A_SCE_STOP)) {
            break;
        }
        pEm->Routine_2++;
    case 3:
        Mot_play(pEm, 0xC, 0x1F, 0);
        pEm->anim.b[1] = 1;
        if (!(pEm->Sce_free0 & EM2A_SCE_GO_ON)) {
            break;
        }
        pEm->anim.b[1] = 0;
        pEm->Routine_2++;
    case 4:
        pEm->Routine_2 += Mot_play_sp(pEm, 0xC, 0xF, 0);
        break;
    case 5:
        if (pEm->Sce_free0 & EM2A_SCE_LET_GO) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Type &= ~EM_TYPE_NO_TARGET;
        }
        break;
    }
}

/* No checks: Em2a_604l does not end. */
void Em2a_604l_br(ENEMY_WORK *pEm) {

}

/* A scripted object's 18 steps, moved on by the numbers scripts leave in Sce_free0. */
void Em2a_604l(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->M.t.y = -25000;
        pEm->Sce_free0 = 0;
        pEm->Timer0 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sce_free0 != 1) {
            break;
        }
        pEm->M.t.y = -24000;
        pEm->anim.w = 0x0E330000;
        pEm->Routine_2++;
    case 2:
        pEm->anim.b[0] = 0xE;
        pEm->anim.b[1] = 0x33;
        Joint_move(pEm, Kan, Seq, 0x1000);
        if ((pEm->M.t.y += 1000) == -18000) {
            pEm->Routine_2++;
        }
        break;
    case 3:
        pEm->anim.b[0] = 0xE;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x1000);
        break;
    case 4:
        if (pEm->Sce_free0 != 2) {
            break;
        }
        pEm->Routine_2++;
    case 5:
        Mot_play_sp(pEm, 1, 0xF, 0);
        if (pEm->Sce_free0 == 3) {
            pEm->Routine_2++;
        }
        break;
    case 6:
        pEm->Routine_2 += Mot_play_sp(pEm, 9, 0xF, 0);
        break;
    case 7:
        if (pEm->Sce_free0 != 4) {
            break;
        }
        pEm->anim.w = 0x01000F00;
        pEm->Routine_2++;
    case 8:
        pEm->anim.b[0] = 1;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x100);
        Add_speedXZ(pEm, 0);
        break;
    case 9:
        if (pEm->Sce_free0 != 5) {
            break;
        }
        pEm->anim.w = 0x01000000;
        pEm->Cdir.y += 0x800;
        pEm->Routine_2++;
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x1000);
        break;
    case 10:
        Mot_play_sp(pEm, 8, 3, 0);
        if (pEm->Sce_free0 != 6) {
            break;
        }
        pEm->anim.w = 0x02000300;
        pEm->Routine_2++;
    case 11:
        pEm->anim.b[0] = 2;
        if (pEm->Sce_free0 == 7) {
            pEm->anim.w = 0x03000300;
            pEm->Routine_2++;
        }
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400)) {
            pEm->anim.b[1] = 0x19;
        }
        break;
    case 12:
        pEm->anim.b[0] = 3;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400)) {
            pEm->Routine_2++;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 13:
        if (pEm->Sce_free0 != 8) {
            break;
        }
        pEm->anim.w = 0x04000000;
        pEm->Cdir.y += 0x800;
        pEm->Routine_2++;
    case 14:
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x1000);
        if (pEm->Sce_free0 != 8) {
            break;
        }
        pEm->anim.w = 0x04000000;
        pEm->Routine_2++;
        break;
    case 15:
        pEm->Routine_2++;
        break;
    case 16:
        pEm->anim.b[0] = 4;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x1000)) {
            pEm->anim.w = 0x300;
            pEm->Routine_2++;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 17:
        pEm->anim.b[0] = 0;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x400);
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* No checks: Em2a_604c does not end. */
void Em2a_604c_br(ENEMY_WORK *pEm) {

}

/* For the script: twelve steps, moved on by the numbers Sce_free0 takes: its own walk (animation 1) and blow (2),
   then animations 1, 4 and 0 of the room's table, turned round between them. */
void Em2a_604c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Sce_free0 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sce_free0 != 1) {
            break;
        }
        pEm->Routine_2++;
    case 2:
        Mot_play_sp(pEm, 1, 15, 0);
        if (pEm->Sce_free0 != 2) {
            break;
        }
        pEm->Routine_2++;
    case 3:
        pEm->Routine_2 += Mot_play_sp(pEm, 2, 15, 0);
        break;
    case 4:
        if (pEm->Sce_free0 != 6) {
            break;
        }
        pEm->Routine_2++;
    case 5:
        Mot_play_sp(pEm, 1, 15, 0);
        if (pEm->Sce_free0 != 3) {
            break;
        }
        pEm->anim.w = 0x01000700;
        pEm->Routine_2++;
        break;
    case 6:
        pEm->anim.b[0] = 1;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x200);
        Add_speedXZ(pEm, 0);
    case 7:
        if (pEm->Sce_free0 != 4) {
            break;
        }
        pEm->anim.w = 0x01000000;
        pEm->Cdir.y += 0x800;
        pEm->Routine_2++;
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x1000);
        break;
    case 8:
        Mot_play_sp(pEm, 1, 15, 0);
        if (pEm->Sce_free0 != 5) {
            break;
        }
        pEm->anim.w = 0x04000000;
        pEm->Routine_2++;
    case 9:
        pEm->anim.b[0] = 4;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x1000)) {
            pEm->anim.w = 0x000A0000;
            Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
            pEm->Routine_2++;
            break;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 10:
        pEm->Cdir.y += 0x400;
        pEm->Routine_2++;
    case 11:
        pEm->anim.b[0] = 0;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x1000);
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* No checks: Em2a_20d ends the routine itself. */
void Em2a_20d_br(ENEMY_WORK *pEm) {

}

/* For the script: once Sce_free0 is 1 it plays animation 0x10 from frame 0x1A, then walks (routine 1). */
void Em2a_20d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Sce_free0 = 0;
        pEm->anim.b[1] = 0;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sce_free0 != 1) {
            break;
        }
        pEm->anim.b[1] = 0x1A;
        pEm->anim.b[0] = 0x10;
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2++;
    case 2:
        pEm->anim.b[0] = 0x10;
        pEm->Routine_2 += Mot_play_sp(pEm, 0x10, 7, 0);
        break;
    case 3:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        pEm->Type &= ~EM_TYPE_NO_TARGET;
        break;
    }
}

/* No checks: Em2a_cri does not end. */
void Em2a_cri_br(ENEMY_WORK *pEm) {

}

/* The kill, by Routine_2: 0 to 2 bring the player to a point off pEm (2 with the rumble at frame
   0x2D and an effect at part 12 at 0x32); 3 loops frames 0x74 to 0x95. */
void Em2a_cri(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;
    SVECTOR Bpos;
    Vec3i Vec;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    s16 Dir;

    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
    if (Cdir_ck((ENEMY_WORK *)&G.Player, pEm)) {
        Svec.x = 0x640;
        Svec.z = 0x12C;
    } else {
        Svec.x = 0x7D0;
        Svec.z = 0x10E;
        Approach_one(&pEm->M.t.y, G.Player.M.t.y + 0x82, 1);
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->Routine_2++;
    case 1:
        pEm->anim.b[0] = 2;
        pEm->Routine_2 += Mot_play_sp(pEm, 2, 3, 0);
        Rot_vector(pEm->Cdir.y, &Svec, &Svec);
        Vec.x = pEm->M.t.x + Svec.x;
        Vec.z = pEm->M.t.z + Svec.z;
        Approach(&G.Player.M.t, &Vec, 0x12C);
        Goto01(pEm, Dir + 0x60, 0x30);
        pEm->Timer0++;
        if (pEm->Timer0 >= 7) {
            pEm->anim.b[1] = 9;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->anim.b[0] = 0xC;
        pEm->Routine_2 += Mot_play(pEm, 0xC, 3, 0);
        if (pEm->anim.b[1] == 0x3F) {
            pEm->Routine_2++;
        }
        Rot_vector(pEm->Cdir.y, &Svec, &Svec);
        Vec.x = pEm->M.t.x + Svec.x;
        Vec.z = pEm->M.t.z + Svec.z;
        Approach(&G.Player.M.t, &Vec, 0xFA);
        if (pEm->anim.b[1] == 0x32) {
            Bpos.x = pParts[12].Workm.t.x;
            Bpos.y = pParts[12].Workm.t.y;
            Bpos.z = pParts[12].Workm.t.z;
            Esp_call(0x2800, 0, &gIdentityMatrix, &Bpos);
        }
        if (pEm->anim.b[1] == 0x2D) {
            rumble_add_motor0(4, 0);
            rumble_add_motor1(0xA, 0xFF, 0);
            rumble_add_motor1_ramp(8, 0xFF, 0x28, 0xA);
            rumble_add_motor0(3, 0x2E);
            rumble_add_motor1_ramp(0x10, 0xC8, 0x5A, 0x2E);
            rumble_add_motor1_ramp(0x28, 0x64, 0x28, 0x3E);
        }
        break;
    case 3:
        Goto01(pEm, Dir + 0x60, 0x30);
        pEm->Routine_2 += Mot_play(pEm, 0xD, 3, 0);
        if (pEm->anim.b[1] == 0x95) {
            pEm->anim.b[1] = 0x74;
        }
        break;
    }
}

/* No checks: Em2a_612 does not end. */
void Em2a_612_br(ENEMY_WORK *pEm) {

}

void Em2a_612(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Sce_free0 = 0;
        pEm->Attribute |= 0x80;
        pEm->Routine_2++;
        Mot_play_sp(pEm, 0, 0, 0);
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    case 1:
        if (pEm->Sce_free0 == 0) {
            break;
        }
        pEm->Routine_2++;
    case 2:
        Mot_play_sp(pEm, 0, 0, 0);
        if (pEm->Sce_free0 == 2) {
            pEm->Routine_2++;
        }
        break;
    }
}

/* The player killed by its blow (Em2a_att_c): turned to face it, or its back to it when both face the same way,
   through three animations, each begun with a sound; it stays in the last. */
void Em2a_pl_dm_c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pEnemy = pEm->pEnemy_ptr;
    s16 Dir = Cdir_ck(pEm, pEnemy);

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->anim.w = (((pEm->Routine_1 & 1) + 3) << 24) + 0x300;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        Snd_se_stad(((Dir + 1) << 16) | 0x4000001, &pEm->M.t);
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
    case 1:
        if (Dir) {
            Goto00_r(pEm, pEnemy->M.t.x, pEnemy->M.t.z, 0x40);
        } else {
            Goto00(pEm, pEnemy->M.t.x, pEnemy->M.t.z, 0x40);
        }
        if (pEm->anim.b[1] < 6 || G.Cbuf_id != 0) {
            Joint_move(pEm, Kan, Seq, 0x400);
        }
        if (pEm->anim.b[1] == 0x1A) {
            pEm->Routine_2++;
        }
        break;
    case 2:
        Snd_se_stad(((Dir + 1) << 16) | 0x4000001, &pEm->M.t);
        pEm->anim.w = 0x100300;
        pEm->Routine_2++;
    case 3:
        if (Dir) {
            Goto00_r(pEm, pEnemy->M.t.x, pEnemy->M.t.z, 0x10);
        } else {
            Goto00(pEm, pEnemy->M.t.x, pEnemy->M.t.z, 0x10);
        }
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        break;
    case 4:
        if (++pEm->Timer0 >= 0x24) {
            pEm->Routine_2++;
        }
        break;
    case 5:
        Snd_se_stad(((Dir + 1) << 16) | 0x4000001, &pEm->M.t);
        pEm->anim.w = 0x5000300;
        pEm->Routine_2++;
    case 6:
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (pEm->anim.b[1] == 0xC) {
            pEm->Routine_2++;
        }
        break;
    }
}

/* Picks the reaction (Damage_no): 3, down, with Life under 20000; else three hits in four 4, none (S_rnd_em2a); else
   1 when hit from behind (DAMAGE_FLG_BEHIND) and 0 from the front. */
void Em2a_damage_ck(ENEMY_WORK *pEm) {
    static u32 Buf0;
    static u32 Buf1;
    u8 next;

    if (pEm->Life < 20000) {
        next = 3;
    } else if (!S_rnd_em2a(4, &Buf0, &Buf1)) {
        next = 4;
    } else if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
        next = 1;
    } else {
        pEm->Damage_no = 0;
        return;
    }
    pEm->Damage_no = next;
}

void Em2a_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Free.em2a.Dm_wep = pEm->Routine_1;
        Dm_eff_em2a(pEm);
        pEm->Routine_1 = 0xFF;
        Em2a_damage_ck(pEm);
    }
    Em2a_damage[pEm->Damage_no](pEm, Kan, Seq);
}

void Em2a_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = Rnd() & 1;
    case 1:
        pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 4, 0xF, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

void Em2a_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 += Mot_play_sp(pEm, 9, 0xF, 0);
        break;
    case 1:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

void Em2a_dm_down(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        Em_dead_flg_on(pEm);
        pEm->Sce_free0 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Type |= EM_TYPE_NO_TARGET;
        pEm->Routine_3++;
    case 1:
        pEm->Routine_3 += Mot_play_sp(pEm, 0xA, 0xF, 0);
        break;
    case 2:
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        if (pEm->Sce_free0 != 0) {
            pEm->Sce_free0 = 0;
            pEm->Routine_3 = 3;
        }
        break;
    case 3:
        pEm->anim.b[1] = 0;
        Mot_play(pEm, 0xB, 0, 0);
        if (pEm->Sce_free0 != 0) {
            pEm->Routine_3++;
        }
        break;
    case 4:
        pEm->Routine_3 += Mot_play(pEm, 0xB, 0, 0);
        break;
    case 5:
        break;
    }
}

void Em2a_dm_no(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
    if (pEm->Routine_0 == 1) {
        Em2a_mv[pEm->Routine_1](pEm, Kan, Seq);
    } else {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
}

void Em2a_die_ck(ENEMY_WORK *pEm) {
    pEm->Damage_no = 0;
}

void Em2a_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Routine_1 = 0xFF;
        Em2a_die_ck(pEm);
    }
    /* sic: the player's table, called on the enemy */
    Em2a_pldm_tbl[pEm->Damage_no](pEm, Kan, Seq);
}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Em22a_Pldamage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2a_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player struck from the front: thrown back at 600 a frame, slowing, with animations 2 and 3 of pSub1's table,
   safe from other hits meanwhile, then normal again. */
void Em2a_pl_dm(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Tmp;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_stad(0x4010001, &pEm->M.t);
        pEm->anim.w = 0x2000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = -600;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
    case 1:
        if (pEm->anim.b[2] == 0) {
            pEm->Routine_2 = 2;
        }
        Add_speedXZ(pEm, 0);
        Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Spd.v.x += 0x70;
        break;
    case 2:
        pEm->anim.w = 0x3000300;
        pEm->Routine_2 = 3;
    case 3:
        Add_speedXZ(pEm, 0);
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Routine_2 += Tmp;
        pEm->Spd.v.x += 15;
        if (pEm->Spd.v.x > 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 4:
        *(s32 *)&pEm->Routine_0 = 0x1000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        break;
    }
}

/* The player's routine when struck from behind: thrown forward, slowing to a stop, then up again. */
void Em2a_pl_dm_b_em2a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Tmp;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_stad(0x4020001, &pEm->M.t);
        pEm->anim.w = 0x4000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 500;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
    case 1:
        Add_speedXZ(pEm, 0);
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (pEm->anim.b[2] != 0) {
            pEm->Spd.v.x -= 30;
        } else {
            pEm->Spd.v.x -= 60;
        }
        if (pEm->Spd.v.x < 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 2:
    case 4:
        pEm->anim.w = 0x1000300;
        pEm->Routine_2 = 5;
        pEm->Damage_cnt = 0;
    case 5:
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (Tmp != 0) {
            pEm->Routine_2 = 6;
            pEm->anim.w = 0x6000300;
        }
        break;
    case 6:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD)) {
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        }
        break;
    }
}

void Em2a_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em2a_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}
