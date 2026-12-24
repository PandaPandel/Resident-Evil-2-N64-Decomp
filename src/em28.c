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
#include "em28.h"
#include "em_life.h"

void Em28_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv00_br(ENEMY_WORK *pEm);
void Em28_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv01_br(ENEMY_WORK *pEm);
void Em28_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv02_br(ENEMY_WORK *pEm);
void Em28_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv03_br(ENEMY_WORK *pEm);
void Em28_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv04_br(ENEMY_WORK *pEm);
void Em28_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv05_br(ENEMY_WORK *pEm);
void Em28_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv06_br(ENEMY_WORK *pEm);
void Em28_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv07_br(ENEMY_WORK *pEm);
void Em28_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv08_br(ENEMY_WORK *pEm);
void Em28_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_mv09_br(ENEMY_WORK *pEm);
void Em28_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em28_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em28_routine_0[] = {
    Em28_Init,
    Em28_Move,
    Em28_Damage,
    Em28_Die,
    Em28_Scenario,
    NULL,
    NULL,
    Em28_Dead,
};

s8 Em28_iki[] = {
    12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96,
    97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85, 83, 80, 78,
    75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7,
    0, -6, -15, -11, -26, -30, -32, -34, -35, -35, -34, -31, -25, -20, -10, 0,
};

s8 Em28_me_tate = 0;

s8 Em28_me_yoko = 0;

s16 Em28_me_tate_mv = 0;

s16 Em28_me_yoko_mv = 0;

s16 Em28_me_tate_a = 0;

s16 Em28_me_yoko_a = 0;

s8 Em28_me_tate_d = 0;

s8 Em28_me_yoko_d = 0;

ObjMoveFunc Em28_Move_type[] = {
    Em28_Move_type00,
    Em28_Move_type01,
};

ObjFunc Em28_mv_br_type00[] = {
    Em28_mv00_br,
    Em28_mv01_br,
    Em28_mv02_br,
    Em28_mv03_br,
    Em28_mv04_br,
    Em28_mv05_br,
    Em28_mv06_br,
    Em28_mv07_br,
    Em28_mv08_br,
    Em28_mv09_br,
};

ObjMoveFunc Em28_mv_type00[] = {
    Em28_mv00,
    Em28_mv01,
    Em28_mv02,
    Em28_mv03,
    Em28_mv04,
    Em28_mv05,
    Em28_mv06,
    Em28_mv07,
    Em28_mv08,
    Em28_mv09,
};

/* no entries: Em28_dm follows at once */
ObjFunc Em28_mv_br_type01[0] = {};

ObjMoveFunc Em28_dm[] = {
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm02,
    Em28_dm02,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
    Em28_dm01,
    Em28_dm01,
    NULL,
};

u8 Em28_Dm_cnt[][2] = {
    { 2, 3 },
    { 2, 1 },
    { 2, 1 },
    { 2, 1 },
    { 0xA, 3 },
    { 0xF, 3 },
    { 4, 2 },
    { 6, 2 },
    { 0x10, 0 },
    { 0x10, 0 },
    { 0x14, 0 },
    { 6, 0 },
    { 2, 1 },
    { 0x10, 0 },
    { 1, 0 },
    { 4, 0 },
    { 0x14, 0 },
    { 2, 0 },
};

ObjMoveFunc Pldamage_Em28_tbl[] = {
    Em28_pldm00,
    Em28_pldm00,
};

ObjMoveFunc Pldie_Em28_tbl[] = {
    NULL,
    NULL,
};

/* The object's frame: its routine and timers, the eye, the breathing (EM28_ETC_BREATHES), the severed arm, the turn
   of parts 2 to 4 toward the player, then its boxes against the other objects and the room. */
void Em128(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    s16 Dir;
    PARTS_W *pP_ptr;
    ENEMY_WORK **ppEm;
    s16 Tmp;

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    if (pEm->Free.em28.Dm_cnt & EM28_DM_TIMER_MASK) {
        pEm->Free.em28.Dm_cnt--;
    }
    Em28_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (pEm->Free.em28.Ko_timer != 0) {
        pEm->Free.em28.Ko_timer--;
    }
    if (pEm->Free.em28.At_timer != 0) {
        pEm->Free.em28.At_timer--;
    }
    if (pEm->Free.em28.Fire_c != 0) {
        pEm->Free.em28.Fire_c--;
    }
    if (*pEm->pNow_seq & SEQ_SE) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 7 - Rnd() % 14;
    }
    Em28_core_me_mv(pEm, &pEm->pSin_parts_ptr[1]);
    if (pEm->Free.em28.Etc_flg & EM28_ETC_BREATHES) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Tmp = pP_ptr->pSa_dat_head[3].weight;
        pP_ptr->pSa_dat_head[3].weight = Tmp - Em28_iki[pEm->Free.em28.Iki_timer] * 5;
        pEm->Free.em28.Iki_timer = (pEm->Free.em28.Iki_timer + 1) & 0x3F;
        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);
        pP_ptr->pSa_dat_head[3].weight = Tmp;
    }
    Em28_mgdm(pEm);
    Em28_ude(pEm, &pEm->pSin_parts_ptr[9]);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    if (!(pEm->Free.em28.Etc_flg & EM28_ETC_NO_NECK_TURN)) {
        Rot_neck_em_n(pEm, pEm->Cdir.y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800) {
            Dir -= 0xFFF;
        }
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Dir /= 3;
        pP_ptr->Cdir.y += Dir;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= Dir;
        pP_ptr++;
        pP_ptr->Cdir.y += Dir;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= Dir;
        pP_ptr++;
        pP_ptr->Cdir.y += Dir;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= Dir;
    }
    Em_seq_sound(pEm);
    Oba_set_ofs(pEm, &pEm->M.t);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pEm->Atd[1].X = pP_ptr->Workm.t.x;
    pEm->Atd[1].Z = pP_ptr->Workm.t.z;
    pP_ptr = &pEm->pSin_parts_ptr[18];
    pEm->Atd[2].X = pP_ptr->Workm.t.x;
    pEm->Atd[2].Z = pP_ptr->Workm.t.z;
    pEm->At_em_no = 0xFF;
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
        if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE)) {
            Oba_ck_hit(*ppEm, pEm);
        }
    }
    Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
}

/* Drawn after the parts (pTafter_func): the skin over its joints. */
void Em28_after(ENEMY_WORK *pEm) {
    Kg_Jh_move(pEm);
}

void Pldie_Em128(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* Sets its life (600, or 450 in an easy game, SYS_EASY), its three hit boxes and its shadow. EM28_TYPE_GROWN starts
   full grown and walking; any other type starts with its parts shrunk, to emerge (Em28_mv08). */
void Em28_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv; // never used

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = 600;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = 450;
    }
    pEm->D_life_u = -0x7E;
    pEm->D_life_c = -0x7E;
    pEm->D_life_d = -0x7E;
    pEm->Neck_no = 4;
    pEm->Neck_flg = 0;
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_1;
    pP_ptr->Free.neck.Add_dir_y = 0x20;
    pP_ptr->Free.neck.Add_dir_z = 0x20;
    pP_ptr->Free.neck.L_rot_y = 0x32C;
    pP_ptr->Free.neck.L_rot_z = 0x138;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pEm->Free.em28.Ko_timer = 10;
    pEm->Free.em28.Re_timer = 0;
    pEm->Free.em28.Kudure_t = (Rnd() >> 1) + 120;
    pEm->Free.em28.Ude_life = 6;
    pEm->Free.em28.At_timer = 0;
    pEm->Free.em28.Iki_timer = 0;
    pEm->Free.em28.Dm_cnt = 0;
    pEm->Free.em28.Mg_rout0 = 0;
    pEm->Free.em28.Fire_c = 0;
    Em28_me_tate = 0;
    Em28_me_yoko = 0;
    Em28_me_tate_mv = 0;
    Em28_me_yoko_mv = 0;
    Em28_me_tate_a = 0;
    Em28_me_yoko_a = 0;
    Em28_me_tate_d = 0;
    Em28_me_yoko_d = 0;
    pEm->Free.em28.Etc_flg = 0;
    pEm->nOba = 3;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 1300;
    pEm->Atd[0].At_d = 1300;
    pEm->Atd[0].W = 1300;
    pEm->Atd[0].D = 1300;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[1].At_w = 800;
    pEm->Atd[1].At_h = 1500;
    pEm->Atd[1].At_d = 800;
    pEm->Atd[1].W = 800;
    pEm->Atd[1].D = 800;
    pEm->Atd[1].Ofs_x = 0;
    pEm->Atd[1].Ofs_y = -1500;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[2].At_w = 800;
    pEm->Atd[2].At_d = 800;
    pEm->Atd[2].W = 800;
    pEm->Atd[2].D = 800;
    pEm->Atd[2].At_h = 1500;
    pEm->Atd[2].Ofs_x = 0;
    pEm->Atd[2].Ofs_y = -1500;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Eff_at_r = 800;
    pEm->anim.w = 0x01000000;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    Joint_move(pEm, Kan, Seq, 0x100);
    Kage_work_set(&pEm->pKage_work, 0, 0x05140514, 0, &pEm->M.t);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em228;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em128;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Be_flg &= ~PARTS_BE_OWN_WORKM;
    pP_ptr->Be_flg &= ~PARTS_BE_SCALE_WORLD;
    pP_ptr->Poly_rgb.w = 0x808080;
    Parts_size_set(pP_ptr, 0x1000, 0x1000, 0x1000);
    pP_ptr++;
    pP_ptr->Be_flg &= ~PARTS_BE_OWN_M;
    pP_ptr->Be_flg &= ~PARTS_BE_SCALE_WORLD;
    pP_ptr->Poly_rgb.w = 0x808080;
    Parts_size_set(pP_ptr, 0x1000, 0x1000, 0x1000);
    pP_ptr++;
    pP_ptr->Be_flg &= ~PARTS_BE_OWN_M;
    pP_ptr->Be_flg &= ~PARTS_BE_SCALE_WORLD;
    pP_ptr->Poly_rgb.w = 0x808080;
    Parts_size_set(pP_ptr, 0x1000, 0x1000, 0x1000);
    pP_ptr++;
    pP_ptr->Be_flg &= ~PARTS_BE_OWN_M;
    pP_ptr->Be_flg &= ~PARTS_BE_SCALE_WORLD;
    pP_ptr->Poly_rgb.w = 0x808080;
    Parts_size_set(pP_ptr, 0x1000, 0x1000, 0x1000);
    pEm->pSin_parts_ptr[2].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    G.pFree_work = Kg_Jh_init(pEm, G.pFree_work);
    pEm->pTafter_func = Em28_after;
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM28_TYPE_GROWN) {
        pEm->Routine_1 = 1;
        pEm->Type = 0;
        pEm->Free.em28.Etc_flg |= EM28_ETC_BREATHES;
        return;
    }
    pEm->Type |= EM_TYPE_NO_TARGET;
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    pP_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    pEm->anim.w = 0x0C000000;
    Joint_move(pEm, Kan, Seq, 0x100 | LATE_BACKWARD);
    pEm->Routine_1 = 8;
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0, 0x1000, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0, 0x1000, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0, 0x1000, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[11];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[14];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x1000, 0, 0x1000);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    pP_ptr->Be_flg |= PARTS_BE_SCALE;
    Parts_size_set(pP_ptr, 0x400, 0xC00, 0x400);
    pP_ptr = &pEm->pSin_parts_ptr[17];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x400, 0xC00, 0x400);
    pP_ptr = &pEm->pSin_parts_ptr[18];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x800, 0xC00, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[19];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x800, 0xC00, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[20];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x800, 0xC00, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[21];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x800, 0xC00, 0x800);
    pP_ptr = &pEm->pSin_parts_ptr[22];
    pP_ptr->Be_flg |= PARTS_BE_SCALE | PARTS_BE_SCALE_POS;
    Parts_size_set(pP_ptr, 0x800, 0xC00, 0x800);
    pEm->Neck_flg |= NECK_AHEAD_Y;
}

void Em28_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em28_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em28_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em28_mv_br_type00[pEm->Routine_1](pEm);
    Em28_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Em28_mv_br_type01 has no entries and Em28_dm follows it at once, so both calls run Em28_dm's entry. */
void Em28_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em28_mv_br_type01[pEm->Routine_1](pEm);
    Em28_dm[pEm->Routine_1](pEm, Kan, Seq);
}

/* Walks (routine 1) at once; the results of its two facing tests are not used. */
void Em28_mv00_br(ENEMY_WORK *pEm) {
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 800);
    *(s32 *)&pEm->Routine_0 = 0x01010000;
}

/* Stands (animation 0). It never runs: Em28_mv00_br has set routine 1 before it is called. */
void Em28_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = ((Rnd() & 0x1F) << 16) + 0x3F00;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
    case 1:
        Joint_move(pEm, Kan, Seq, 0x40);
        break;
    }
}

/* Walking: turns round (routine 2) when the player, within 6000, has been beside or behind it for 60 frames
   (Re_timer), and lets Em27s out (6) with fewer than five enemies, Ko_timer out and no wall ahead. A player ahead:
   swings (3) within 3500, backs off (9) within 2000. */
void Em28_mv01_br(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    Vec3i V;
    MATRIX M;
    u32 LL;
    s16 out_wide;
    s16 Dir1;

    LL = pEm->L_pl;
    out_wide = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x4C8);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400)) {
        pEm->Free.em28.Re_timer++;
    }
    if (pEm->Free.em28.Kudure_t != 0) {
        pEm->Free.em28.Kudure_t--;
    }
    if (out_wide && LL < 6000 && pEm->Free.em28.Re_timer > 60) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
    }
    RotMatrix(&pEm->Cdir, &M);
    Sv.x = 2000;
    Sv.y = 0;
    Sv.z = 0;
    ApplyMatrix(&M, &Sv, &V);
    V.x += pEm->M.t.x;
    V.z += pEm->M.t.z;
    if (G.Enemy_num < 5 && pEm->Free.em28.Ko_timer == 0 &&
        !Sca_ck_hit(&V, 400, 1 << (pEm->Ground / -1800), SCA_ID_STOPS_ENEMIES)) {
        *(s32 *)&pEm->Routine_0 = 0x01060000;
    }
    if (!Dir1 && LL < 3500 && G.Player.Damage_cnt == 0 && pEm->Free.em28.At_timer == 0) {
        *(s32 *)&pEm->Routine_0 = 0x01030000;
    }
    if (!Dir1 && LL < 2000) {
        *(s32 *)&pEm->Routine_0 = 0x01090000;
    }
}

/* Walks toward Dest_x, Dest_z, turning only in the frames where the animation moves; 50 a frame faster outside the
   cut's area. */
void Em28_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01003F00;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
    case 1:
        if (pEm->Spd.v.x >= 16) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        }
        if (pEm->Spd.v.x > 10) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        }
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x40);
        if (!Hit_ck_point4(&pEm->M.t,G.Cccut)) {
            pEm->Spd.v.x += 50;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* No checks: Em28_mv02 ends the routine itself. */
void Em28_mv02_br(ENEMY_WORK *pEm) {

}

/* Turns round (animation 8), then walks (routine 1). Hits do not stop it until then (Dm_cnt). */
void Em28_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em28.Dm_cnt < 3) {
        pEm->Free.em28.Dm_cnt |= EM28_DM_NO_STOP | 2;
    }
    if (pEm->Free.em28.Ude_life < 2) {
        pEm->Free.em28.Ude_life = 1;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x08001F00;
        pEm->Routine_2 = 1;
        pEm->Free.em28.Re_timer = 0;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pEm->Free.em28.Etc_flg |= EM28_ETC_NO_DEATH;
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, -0x20);
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x80)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Cdir.y += 0x800;
            pEm->Free.em28.Kudure_t = (Rnd() >> 1) + 120;
            pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
            pEm->Free.em28.Etc_flg &= ~EM28_ETC_NO_DEATH;
            break;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* No checks: Em28_mv03 ends the routine itself. */
void Em28_mv03_br(ENEMY_WORK *pEm) {

}

/* The swing of its arm: in frames 54 to 75 it hits a player near parts 10 or 12, once, damage 30, and starts its
   Em28_pldm00. Called off before frame 30 when the player is over 4500 off or beside it. Hits do not stop it
   (Dm_cnt). */
void Em28_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    s32 hit;

    if (pEm->Free.em28.Dm_cnt < 3) {
        pEm->Free.em28.Dm_cnt |= EM28_DM_NO_STOP | 2;
    }
    if (pEm->Free.em28.Ude_life < 2) {
        pEm->Free.em28.Ude_life = 1;
    }
    pEm->Free.em28.At_timer = 15;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04003F00;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Neck_flg |= NECK_AHEAD_Y;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Cdir.y += 0x400;
            pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            pEm->Free.em28.Kudure_t = (Rnd() >> 1) + 120;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] >= 6 && pEm->anim.b[1] < 30) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
            if (pEm->L_pl > 4500 ||
                Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x4C8)) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em28.At_timer = 15;
                pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
            }
        }
        pEm->Cdir.y += 0x200;
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 4);
        pEm->Cdir.y -= 0x200;
        if (pEm->anim.b[1] >= 54 && pEm->anim.b[1] < 76) {
            pEm->Cdir.y += 0x200;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            pEm->Cdir.y -= 0x200;
            if (pEm->Timer0 == 0) {
                pP_ptr = pEm->pSin_parts_ptr;
                hit = L_pos_ckXZ(&pP_ptr[12].Workm.t, &G.Player.M.t, 800) ||
                      L_pos_ckXZ(&pP_ptr[10].Workm.t, &G.Player.M.t, 1000);
                if (hit && G.Player.Damage_cnt == 0) {
                    if (Pl_life_down(30, 0) == PL_LIFE_DEAD) {
                        *(s32 *)&G.Player.Routine_0 = 0x03000000;
                    } else {
                        *(s32 *)&G.Player.Routine_0 = 0x05000000;
                        if ((((s16)(Direction_ck(G.Player.M.t.x, G.Player.M.t.z,
                                                 pEm->M.t.x, pEm->M.t.z) - 0x400)
                              - G.Player.Cdir.y + 0x400) & 0xFFF) < 0x800) {
                            G.Player.Routine_1++;
                        }
                    }
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer0 = 1;
                    pEm->Timer1 = 4;
                    rumble_add_motor0(3, 0);
                    rumble_add_motor1(10, 200, 0);
                    Snd_se_enem(6, pEm);
                }
            }
        }
        if (pEm->Timer0 != 0 && pEm->Timer1 != 0) {
            pEm->Timer1--;
            Esp_call((pEm->Timer1 * 200 + 0x818) | 0x10000, 0, &pEm->pSin_parts_ptr[12].Workm, 0);
        }
        break;
    case 2:
        pEm->Free.em28.At_timer = 30;
        break;
    }
}

void Em28_mv04_br(ENEMY_WORK *pEm) {

}

/* Animation 2, moving with it, then routine 5. Nothing starts routine 4. */
void Em28_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02003F00;
        pEm->Routine_2 = 1;
        pEm->Neck_flg |= NECK_AHEAD_Y;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            *(s32 *)&pEm->Routine_0 = 0x01050000;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

void Em28_mv05_br(ENEMY_WORK *pEm) {

}

/* Animation 3, moving with it, then walks (routine 1). Only Em28_mv04 leads here. */
void Em28_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x03003F00;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* No checks: Em28_mv06 ends the routine itself. */
void Em28_mv06_br(ENEMY_WORK *pEm) {

}

/* Spawn em27: one at once, one 20 frames later, and half the time a third 10 frames after that. */
void Em28_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pKo;
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    if (pEm->Free.em28.Dm_cnt < 3) {
        pEm->Free.em28.Dm_cnt |= EM28_DM_NO_STOP | 2;
    }
    if (pEm->Free.em28.Ude_life < 2) {
        pEm->Free.em28.Ude_life = 1;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x05003F00;
        pEm->Routine_2 = 1;
        if (!(pEm->Free.em28.Etc_flg & EM28_ETC_ENEMY3_REMOVED)) {
            G.pEnemy[3]->Be_flg = 0;
            pEm->Free.em28.Etc_flg |= EM28_ETC_ENEMY3_REMOVED;
            G.Enemy_num--;
        }
        pKo = Set_enemy_work(0x27);
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pKo->M.t.x = pP_ptr->Workm.t.x;
        pKo->M.t.y = pEm->M.t.y;
        pKo->M.t.z = pP_ptr->Workm.t.z;
        pKo->Cdir.y = pEm->Cdir.y - (Rnd() - 0x80);
        pKo->Type = 2;
        pEm->Timer0 = 120;
        pEm->Neck_flg |= NECK_AHEAD_Y;
    case 1:
        if (pEm->Timer0 == 100) {
            if (G.Enemy_num < 5) {
                pKo = Set_enemy_work(0x27);
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pKo->M.t.x = pP_ptr->Workm.t.x;
                pKo->M.t.y = pEm->M.t.y;
                pKo->M.t.z = pP_ptr->Workm.t.z;
                pKo->Cdir.y = pEm->Cdir.y - (Rnd() - 0x80) + 0x800;
                pKo->Type = 2;
            }
        }
        if (pEm->Timer0 == 90) {
            if (G.Enemy_num < 5 && (Rnd() & 1)) {
                pKo = Set_enemy_work(0x27);
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pKo->M.t.x = pP_ptr->Workm.t.x;
                pKo->M.t.y = pEm->M.t.y;
                pKo->M.t.z = pP_ptr->Workm.t.z;
                pKo->Cdir.y = pEm->Cdir.y - (Rnd() - 0x80) + 0x400;
                pKo->Type = 2;
            }
        }
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            pEm->anim.b[2] = 0x3F;
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        if (pEm->Timer0 < 60 && !(pEm->Timer0 & 0xF)) {
            pP_ptr = &pEm->pSin_parts_ptr[4];
            Sv.x = 0x80 - Rnd();
            Sv.y = 0;
            Sv.z = 0x80 - Rnd();
            Esp_call(0x151000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
            pEm->Free.em28.Ko_timer = Rnd() + 300;
            if (G.Enemy_num < 4) {
                pEm->Free.em28.Ko_timer >>= 1;
            }
            if (pEm->L_pl < 4000 && G.Player.Damage_cnt == 0) {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
            }
        }
        break;
    case 2:
        break;
    }
}

void Em28_mv07_br(ENEMY_WORK *pEm) {

}

/* Animation 0x0A, moving with it, then walks (routine 1). Nothing starts routine 7. */
void Em28_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x0A003F00;
        pEm->Routine_2 = 1;
        pEm->Free.em28.Kudure_t = (Rnd() >> 1) + 120;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* No checks: Em28_mv08 ends the routine itself. */
void Em28_mv08_br(ENEMY_WORK *pEm) {

}

/* Emerge: its parts grow to full size one group after another, by Timer0. */
void Em28_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    s16 wave[32] = { 5, 14, 26, 37, 44, 48, 50, 48, 45, 40, 33, 26, 19, 14, 7, 0, -5, -10, -15, -19, -23, -26, -28,
                    -30, -29, -27, -23, -19, -16, -11, -6, -1 };
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x0C000700;
        pEm->Timer0 = 0;
        pEm->Timer1 = 1;
        pEm->pSin_parts_ptr[4].Size.x = 0x200;
        pEm->Timer3 = (Rnd() & 7) + 7;
        pEm->Timer2 = 5;
        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr[0].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pP_ptr[1].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pP_ptr[2].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        if (pEm->Sce_free0 & EM28_SCE_START) {
            pEm->Routine_2 = 1;
        }
        pEm->pSin_parts_ptr[2].Poly_rgb.w = 0x608060;
        pEm->pSin_parts_ptr[4].Poly_rgb.w = 0x608060;
        pP_ptr = &pEm->pSin_parts_ptr[9];
        pP_ptr[0].Poly_rgb.w = 0x608060;
        pP_ptr[1].Poly_rgb.w = 0x608060;
        pP_ptr[2].Poly_rgb.w = 0x608060;
        pP_ptr[3].Poly_rgb.w = 0x608060;
        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr[0].Poly_rgb.w = 0x608060;
        pP_ptr[1].Poly_rgb.w = 0x608060;
        pP_ptr[2].Poly_rgb.w = 0x608060;
        pP_ptr = &pEm->pSin_parts_ptr[16];
        pP_ptr[0].Poly_rgb.w = 0x608060;
        pP_ptr[1].Poly_rgb.w = 0x608060;
        break;
    case 1:
        if (--pEm->Timer3 == -1) {
            pEm->Routine_2 = 2;
            Snd_se_enem(8, pEm);
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_2 = 1;
            pEm->Timer3 = (Rnd() & 7) + 7;
            if (--pEm->Timer2 == -1) {
                pEm->Routine_2 = 3;
                pEm->Timer3 = 120;
                pEm->Timer2 = 0;
                Em28_me_tate_d = 0;
                Em28_me_yoko_d = 0;
                Snd_se_enem(9, pEm);
            }
        }
        break;
    case 3:
        pEm->anim.b[2] = 0x30;
        pEm->Timer0++;
        Joint_move(pEm, Kan, Seq, 0x40);
        if (--pEm->Timer3 == -1) {
            pEm->Routine_2 = 4;
            pEm->anim.w = 0x0D003F00;
        }
        break;
    case 4:
        pEm->Timer0++;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x40);
        if (pEm->Timer0 & 0x10) {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        break;
    case 5:
        pEm->pSin_parts_ptr[1].pSa_dat_head[3].weight = 0;
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        Em28_me_tate_d = 0;
        Em28_me_yoko_d = 0;
        pEm->Type &= ~EM_TYPE_NO_TARGET;
        pP_ptr = &pEm->pSin_parts_ptr[16];
        pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[2].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[3].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[4].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[5].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[6].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
        break;
    }
    pEm->Timer1 *= -1;
    if (pEm->Timer0 >= 2 && pEm->Timer0 < 15) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Sv.x = 0x3F4 - Rnd() * 4;
        Sv.y = -200;
        Sv.z = 0x200 - Rnd() * 4;
        Esp_call((Rnd() * 8 + 0x17D0) | 0x80000, Rnd() * 16, &pP_ptr->Workm, &Sv);
        Sv.x = 0x3F4 - Rnd() * 4;
        Sv.y = -200;
        Sv.z = 0x200 - Rnd() * 4;
        Esp_call((Rnd() * 8 + 0x17D0) | 0x100000, Rnd() * 16, &pP_ptr->Workm, &Sv);
    }
    if (pEm->Timer0 >= 2 && !(pEm->Free.em28.Etc_flg & EM28_ETC_BODY_GROWN)) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSa_dat_head[3].weight -= wave[pEm->Timer2] * 3;
        pEm->Timer2 = (pEm->Timer2 + 1) & 0x1F;
        if (pP_ptr->pSa_dat_head[3].weight < 0) {
            pP_ptr->pSa_dat_head[3].weight = 0;
            pEm->Free.em28.Etc_flg |= EM28_ETC_BODY_GROWN | EM28_ETC_BREATHES;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);
        if (!(pEm->Timer2 & 1)) {
            Sv.x = 0x3F4 - Rnd() * 4;
            Sv.y = -200;
            Sv.z = 0x200 - Rnd() * 4;
            Esp_call((((Rnd() & 1) * 8 + 8) << 16) | (Rnd() * 8 + 0xC18), Rnd() * 16, &pP_ptr[0].Workm, &Sv);
        }
    }
    if (pEm->Timer0 > 230) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        if (pP_ptr->Size.x < 0x1000) {
            pP_ptr->Size.x += (pEm->Timer0 & 1) * 100 - 10;
            if (pEm->Timer2 < 5) {
                Sv.x = 0x40 - (Rnd() & 0x7F);
                Sv.y = 0x40 - (Rnd() & 0x7F);
                Sv.z = 0x40 - (Rnd() & 0x7F);
            }
            pP_ptr = &pEm->pSin_parts_ptr[2];
            if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x80) {
                pP_ptr->Poly_rgb.w += 0x10001;
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->Poly_rgb.w += 0x10001;
            }
        } else {
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
        }
    }
    if (pEm->Timer0 > 160) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr[2].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        if (pP_ptr->Size.x < 0x1000) {
            pP_ptr->Size.x += 10 + (pEm->Timer0 & 1) * 70;
            pP_ptr[1].Size.x += 10 + (pEm->Timer0 & 1) * 70;
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40;
            Sv.z = 0x40 - (Rnd() & 0x7F);
            Esp_call((Rnd() * 4) | 0x81000, Rnd() * 16, &pP_ptr[0].Workm, &Sv);
            Sv.y = -0x40;
            Esp_call((((Rnd() & 1) * 8 + 8) << 16) | (Rnd() * 4 + 0xC18), Rnd() * 16, &pP_ptr[0].Workm, &Sv);
        } else {
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            if (!(pEm->Timer0 & 7)) {
                Sv.x = 0x40 - (Rnd() & 0x7F);
                Sv.y = 0x40 - (Rnd() & 0x7F);
                Sv.z = 0x40 - (Rnd() & 0x7F);
                Esp_call((((Rnd() & 1) * 8 + 8) << 16) | (Rnd() * 4 + 0xC18), Rnd() * 16, &pP_ptr[0].Workm, &Sv);
            }
        }
    }
    if (pEm->Timer0 > 100) {
        pP_ptr = &pEm->pSin_parts_ptr[9];
        if (pP_ptr->Size.y < 0x1000) {
            pP_ptr[0].Size.y += wave[pEm->Timer2] * 3;
            pP_ptr[1].Size.y += wave[pEm->Timer2] * 3;
            pP_ptr[2].Size.y += wave[pEm->Timer2] * 3;
            pP_ptr[3].Size.y += wave[pEm->Timer2] * 3;
        } else {
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[2].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[3].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x80) {
                pP_ptr[0].Poly_rgb.w += 0x10001;
                pP_ptr[1].Poly_rgb.w += 0x10001;
                pP_ptr[2].Poly_rgb.w += 0x10001;
                pP_ptr[3].Poly_rgb.w += 0x10001;
            }
        }
        if (pEm->Timer2 < 15 || !(pEm->Timer0 & 7)) {
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40 - (Rnd() & 0x7F);
            Sv.z = 0x40 - (Rnd() & 0x7F);
            Esp_call((Rnd() * 8 + 0x830) | 0x80000, Rnd() * 16, &pP_ptr->Workm, &Sv);
        }
    }
    if (pEm->Timer0 > 60) {
        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr[0].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pP_ptr[1].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pP_ptr[2].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        if (pP_ptr->Size.y < 0x1000) {
            pP_ptr[0].Size.y += 20 + (pEm->Timer0 & 1) * 80;
            pP_ptr[1].Size.y += 20 + (pEm->Timer0 & 1) * 80;
            pP_ptr[2].Size.y += 20 + (pEm->Timer0 & 1) * 80;
            if (pEm->Timer0 & 1) {
                Sv.x = 0x40 - (Rnd() & 0x7F);
                Sv.y = 0x40 - (Rnd() & 0x7F);
                Sv.z = 0x40 - (Rnd() & 0x7F);
            }
        } else {
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[2].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x80) {
                pP_ptr[0].Poly_rgb.w += 0x10001;
                pP_ptr[1].Poly_rgb.w += 0x10001;
                pP_ptr[2].Poly_rgb.w += 0x10001;
            }
        }
        if (pEm->Timer2 < 15) {
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40 - (Rnd() & 0x7F);
            Sv.z = 0x40 - (Rnd() & 0x7F);
        }
    }
    if (pEm->Timer0 >= 2) {
        pP_ptr = &pEm->pSin_parts_ptr[16];
        if (pP_ptr->Size.y < 0x1000 && !(pEm->Free.em28.Etc_flg & EM28_ETC_GROWN_16_Y)) {
            pP_ptr[0].Size.y += wave[pEm->Timer2] * 3;
            pP_ptr[1].Size.y += wave[pEm->Timer2] * 3;
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40 - (Rnd() & 0x7F);
            Sv.z = 0x40 - (Rnd() & 0x7F);
            Esp_call((((Rnd() & 1) * 8 + 8) << 16) | (Rnd() * 8 + 0xC18), Rnd() * 16, &pP_ptr[0].Workm, &Sv);
        } else {
            pP_ptr[0].Size.y = 0x1000;
            pP_ptr[1].Size.y = 0x1000;
            pEm->Free.em28.Etc_flg |= EM28_ETC_GROWN_16_Y;
            if (pEm->Timer0 > 200) {
                if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x80) {
                    pP_ptr[0].Poly_rgb.w += 0x10001;
                    pP_ptr[1].Poly_rgb.w += 0x10001;
                }
            }
        }
        if (pEm->Timer2 < 15 || !(pEm->Timer0 & 7)) {
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40 - (Rnd() & 0x7F);
            Sv.z = 0x40 - (Rnd() & 0x7F);
        }
        if (pP_ptr->Size.x < 0x1000 && !(pEm->Free.em28.Etc_flg & EM28_ETC_GROWN_16_XZ)) {
            pP_ptr[0].Size.x += wave[pEm->Timer2] * 3;
            pP_ptr[1].Size.x += wave[pEm->Timer2] * 3;
            pP_ptr[0].Size.z += wave[pEm->Timer2] * 3;
            pP_ptr[1].Size.z += wave[pEm->Timer2] * 3;
        } else {
            pP_ptr[0].Size.x = 0x1000;
            pP_ptr[1].Size.x = 0x1000;
            pP_ptr[0].Size.z = 0x1000;
            pP_ptr[1].Size.z = 0x1000;
            pEm->Free.em28.Etc_flg |= EM28_ETC_GROWN_16_XZ;
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
        }
        if (pEm->Timer0 >= 2) {
            pP_ptr = &pEm->pSin_parts_ptr[18];
            if (pP_ptr->Size.y < 0x1000 && !(pEm->Free.em28.Etc_flg & EM28_ETC_GROWN_18_Y)) {
                pP_ptr[0].Size.y += wave[pEm->Timer2] * 3;
                pP_ptr[1].Size.y += wave[pEm->Timer2] * 3;
                pP_ptr[2].Size.y += wave[pEm->Timer2] * 3;
                pP_ptr[3].Size.y += wave[pEm->Timer2] * 3;
                pP_ptr[4].Size.y += wave[pEm->Timer2] * 3;
                Sv.x = 0x40 - (Rnd() & 0x7F);
                Sv.y = 0x40 - (Rnd() & 0x7F);
                Sv.z = 0x40 - (Rnd() & 0x7F);
            } else {
                pP_ptr[0].Size.y = 0x1000;
                pP_ptr[1].Size.y = 0x1000;
                pP_ptr[2].Size.y = 0x1000;
                pP_ptr[3].Size.y = 0x1000;
                pP_ptr[4].Size.y = 0x1000;
                pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pP_ptr[2].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pP_ptr[3].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pP_ptr[4].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
                pEm->Free.em28.Etc_flg |= EM28_ETC_GROWN_18_Y;
            }
            if (pEm->Timer2 < 15 || !(pEm->Timer0 & 7)) {
                Sv.x = 0x40 - (Rnd() & 0x7F);
                Sv.y = 0x40 - (Rnd() & 0x7F);
                Sv.z = 0x40 - (Rnd() & 0x7F);
            }
            if (pP_ptr->Size.x < 0x1000 && !(pEm->Free.em28.Etc_flg & EM28_ETC_GROWN_18_XZ)) {
                pP_ptr[0].Size.x += 10 + (pEm->Timer0 & 1) * 20;
                pP_ptr[1].Size.x += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[2].Size.x += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[3].Size.x += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[4].Size.x += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[0].Size.z += 10 + (pEm->Timer0 & 1) * 20;
                pP_ptr[1].Size.z += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[2].Size.z += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[3].Size.z += 10 + (pEm->Timer0 & 1) * 10;
                pP_ptr[4].Size.z += 10 + (pEm->Timer0 & 1) * 10;
                return;
            }
            pP_ptr[0].Size.x = 0x1000;
            pP_ptr[1].Size.x = 0x1000;
            pP_ptr[2].Size.x = 0x1000;
            pP_ptr[3].Size.x = 0x1000;
            pP_ptr[4].Size.x = 0x1000;
            pP_ptr[0].Size.z = 0x1000;
            pP_ptr[1].Size.z = 0x1000;
            pP_ptr[2].Size.z = 0x1000;
            pP_ptr[3].Size.z = 0x1000;
            pP_ptr[4].Size.z = 0x1000;
            pEm->Free.em28.Etc_flg |= EM28_ETC_GROWN_18_XZ;
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[2].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[3].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[4].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
        }
    }
}

/* Backing off: turns round (routine 2) when the player, within 5000, has been beside or behind it for long
   (Re_timer), walks (1) with the player over 3500 off, and in the last 30 frames swings (3) at one ahead within
   3500. */
void Em28_mv09_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V; // never used
    MATRIX M; // never used
    u32 LL;
    s16 out_wide;
    s16 Dir1;

    LL = pEm->L_pl;
    out_wide = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400)) {
        pEm->Free.em28.Re_timer += 2;
    }
    if (out_wide && LL < 5000 && pEm->Free.em28.Re_timer > 90) {
        *(s32 *)&pEm->Routine_0 = 0x01020000;
    }
    if (!Dir1 && LL < 3500 && G.Player.Damage_cnt == 0 && pEm->Free.em28.At_timer == 0 &&
        pEm->Timer0 < 30) {
        *(s32 *)&pEm->Routine_0 = 0x01030000;
    }
    if (LL > 3500) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
}

/* Backs off at 10 a frame, the walk in reverse, for 130 to 161 frames, then walks (routine 1). */
void Em28_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01003F00;
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Timer0 = (Rnd() & 0x1F) + 0x82;
        pEm->Spd.v.x = 0xA;
        pEm->Spd.v.z = 0;
        /* fallthrough */
    case 1:
        if (pEm->Spd.v.x >= 0x10) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 4);
        }
        if (pEm->Spd.v.x >= 0xB) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 4);
        }
        Joint_move(pEm, Kan, Seq, 0x40 | LATE_BACKWARD);
        Add_speedXZ(pEm, 0x800);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        return;
    }
}

/* Fire damage: effect 5 on parts 2, 0, 5 and 16. */
void Em28_firedm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Acid damage: effect 4 on parts 2, 0, 5 and 16. */
void Em28_ryudm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Blast damage: effect 5 on parts 2, 0 and 16, effect 4 on parts 2, 0 and 13. */
void Em28_bomdm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x13E8) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Esp_call((Rnd() * 4 + 0xC18) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

void em28_hit_effects_kind11(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x3328) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x3E58) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[16];
    Esp_call((Rnd() * 4 + 0x3328) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x2770) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    Esp_call((Rnd() * 4 + 0x2770) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x2770) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Seven bursts from its parts, and two of another kind when Flg is set. */
void Em28_spdm(ENEMY_WORK *pEm, u8 Flg) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[0];
    Sv.x = 0x80 - Rnd();
    Sv.y = -872 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sv.x = 0x80 - Rnd();
    Sv.y = -872 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    if (Flg) {
        pP_ptr = &pEm->pSin_parts_ptr[2];
        Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
        pP_ptr = &pEm->pSin_parts_ptr[0];
        Esp_call((Rnd() * 4 + 0x1FA0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    }
}

/* After a hit by a magnum (Mg_rout0 1): for four frames a line of effects runs out behind it, away from the player,
   each smaller than the last. */
void Em28_mgdm(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    SVECTOR Sv2;
    MATRIX M;
    PARTS_W *pP_ptr;
    u16 dir;

    switch (pEm->Free.em28.Mg_rout0) {
    case 0:
        break;
    case 1:
        pEm->Free.em28.Mg_rout0 = 2;
        pEm->Free.em28.Mg_timer0 = 0;
        pEm->Free.em28.Mg_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        /* fallthrough */
    case 2:
        Sv0.x = 0;
        dir = pEm->Free.em28.Mg_dir;
        Sv0.y = dir;
        Sv0.z = 0;
        RotMatrix(&Sv0, &M);
        Sv0.x = -(pEm->Free.em28.Mg_timer0 * 0xC8) - 0xC8;
        Sv0.y = 0xC8;
        ApplyMatrixSV(&M, &Sv0, &Sv1);
        Sv0.x = -0xC8;
        Sv0.y = 0;
        Sv0.z = 0;
        ApplyMatrixSV(&M, &Sv0, &Sv2);
        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.x = pEm->M.t.x + Sv1.x;
        Sv0.y = pP_ptr->Workm.t.y;
        Sv0.z = pEm->M.t.z + Sv1.z;
        Esp_call((0x1080 - pEm->Free.em28.Mg_timer0 * 0xA0 - Rnd()) | 0x90000, dir, &gIdentityMatrix, &Sv0);
        pEm->Free.em28.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z - (Rnd() - 0x80);
        Esp_call(((9 - (Rnd() & 1)) << 16) | (0x1080 - pEm->Free.em28.Mg_timer0 * 0xA0 - Rnd()), dir,
                 &gIdentityMatrix, &Sv0);
        if (pEm->Free.em28.Mg_timer0 == 1) {
            Esp_call(0xA1000, dir + 0x800, &gIdentityMatrix, &Sv0);
        }
        pEm->Free.em28.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 1);
        Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 1);
        Esp_call((0x1080 - pEm->Free.em28.Mg_timer0 * 0xA0 - Rnd()) | 0x90000, dir, &gIdentityMatrix, &Sv0);
        pEm->Free.em28.Mg_timer0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 3 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 3 - (Rnd() - 0x80);
        Esp_call(((9 - (Rnd() & 1)) << 16) | (0x1080 - pEm->Free.em28.Mg_timer0 * 0xA0 - Rnd()), dir,
                 &gIdentityMatrix, &Sv0);
        if (pEm->Free.em28.Mg_timer0++ >= 0xD) {
            pEm->Free.em28.Mg_rout0 = 0;
        }
        return;
    }
}

void Em28_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 dir;
    s16 seen;

    if (pEm->Routine_2 == 0) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
        if (pEm->Routine_1 != 0x10) {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
            Sv.x = 0;
            Sv.y = dir;
            Sv.z = 0x80 - Rnd();
            RotMatrix(&Sv, &M);
            Sv.x = 0x320;
            Sv.y = 0;
            if (pEm->Damage_no == 0) {
                Sv.x = 0x1F4;
                Sv.y = 0xC8;
            }
            ApplyMatrixSV(&M, &Sv, &Sv);
            Sv.x += pP_ptr->Workm.t.x;
            Sv.y += pP_ptr->Workm.t.y;
            Sv.z += pP_ptr->Workm.t.z;
            Esp_call((Rnd() * 8 + 0x1FA0) | 0x90000, dir, &gIdentityMatrix, &Sv);
            if (Em28_Dm_cnt[pEm->Routine_1 - 1][0] >= 4) {
                Sv.y -= (Rnd() & 0x3F) - 0x40;
                Esp_call((Rnd() * 8 + 0x1FA0) | 0x80000, dir, &gIdentityMatrix, &Sv);
            }
            if (!(Rnd() & 3)) {
                Esp_call(0x1017D0, dir, &gIdentityMatrix, &Sv);
                Esp_call(0x1F0817D0, dir - ((u32)(Rnd() << 2) - 0x200), &gIdentityMatrix, &Sv);
            }
        }
        if (pEm->Free.em28.Ude_life != 0) {
            pEm->Free.em28.Ude_life -= Em28_Dm_cnt[pEm->Routine_1 - 1][1];
            if (pEm->Free.em28.Ude_life <= 0) {
                pEm->Free.em28.Ude_life = 1;
            }
            pEm->Cdir.y -= 0x23E;
            seen = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x1C2);
            pEm->Cdir.y += 0x23E;
            if (seen == 0 && pEm->Free.em28.Ude_life == 1) {
                pEm->Free.em28.Ude_life = 0;
            }
        }
        if (pEm->Routine_1 == 9) {
            Em28_bomdm(pEm);
        }
        if (pEm->Routine_1 == 0x11) {
            em28_hit_effects_kind11(pEm);
        }
        if (pEm->Routine_1 == 0xA) {
            Em28_firedm(pEm);
        }
        if (pEm->Routine_1 == 0xB) {
            Em28_ryudm(pEm);
        }
        if (pEm->Routine_1 == 0xE) {
            Em28_spdm(pEm, 1);
        }
        if (pEm->Routine_1 == 0x10 && pEm->Free.em28.Fire_c == 0) {
            Em28_firedm(pEm);
            pEm->Free.em28.Fire_c = 0x2D;
        }
        if ((pEm->Routine_1 == 5 || pEm->Routine_1 == 6) && pEm->Free.em28.Mg_rout0 == 0) {
            pEm->Free.em28.Mg_rout0 = 1;
        }
        pEm->Free.em28.Etc_flg &= ~EM28_ETC_NO_DEATH;
        if (pEm->Free.em28.Dm_cnt != 0) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            if (pEm->Routine_0 != 2) {
                Em28_Move(pEm, Kan, Seq);
                return;
            }
            if ((pEm->Free.em28.Etc_flg & EM28_ETC_KEEPS_ARM) && pEm->Free.em28.Ude_life == 0) {
                pEm->Free.em28.Ude_life = 1;
            }
        }
    }
    if (pEm->Free.em28.Ude_life == 0) {
        Em28_dm00(pEm, Kan, Seq);
        return;
    }
    Em28_dm[(pEm->Routine_1 - 1) * 9 + pEm->Damage_no](pEm, Kan, Seq);
}

/* Loses its arm (EM28_ETC_ARM_COMES_OFF, Em28_ude): animation 2, writhes for 180 frames, then has a new one grow
   (animation 0x0B), and walks (routine 1). */
void Em28_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    PARTS_W *parts;
    PARTS_W *part;

    pEm->Free.em28.Dm_cnt |= 0x52;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02001F00;
        pEm->Routine_2 = 1;
        pEm->Free.em28.Etc_flg |= EM28_ETC_ARM_COMES_OFF;
        pEm->pSin_parts_ptr[9].Be_flg |= PARTS_BE_OWN_WORKM;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Free.em28.Etc_flg |= EM28_ETC_WRITHING;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] == 0x23) {
            rumble_add_motor1(8, 0x96, 0);
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            pEm->Routine_2 = 2;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr[10].Be_flg |= PARTS_BE_OWN_M;
            pP_ptr[11].Be_flg |= PARTS_BE_OWN_M;
            pP_ptr[12].Be_flg |= PARTS_BE_OWN_M;
            pEm->anim.w = 0x09001F00;
            pEm->Timer0 = 0xB4;
            pEm->Timer3 = 0;
        }
        Add_speedXZ(pEm, 0);
        MulMatrix0(&pEm->pSin_parts_ptr[1].Workm, &pEm->pSin_parts_ptr[9].M, &pEm->pSin_parts_ptr[9].Workm);
        break;
    case 2:
        if (--pEm->Timer3 == -1) {
            pEm->Timer3 = (Rnd() & 1) + 1;
            pEm->Timer1 = 0x20 - (Rnd() & 0x3F);
            pEm->Spd.v.x = 0x10 - (Rnd() & 0x1F);
            pEm->Spd.v.z = 0x10 - (Rnd() & 0x1F);
        }
        pEm->Cdir.y += pEm->Timer1;
        pEm->M.t.x += pEm->Spd.v.x;
        pEm->M.t.z += pEm->Spd.v.z;
        Joint_move(pEm, Kan, Seq, 0x80);
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 3;
            pEm->pSin_parts_ptr[9].Timer0 = 0xFF;
        }
        if (!(pEm->Timer0 & 3)) {
            parts = pEm->pSin_parts_ptr;
            part = &parts[9];
            Sv.x = part->M.t.x - ((Rnd() & 0x7F) - 0x40);
            Sv.y = part->M.t.y - ((Rnd() & 0x7F) - 0x40);
            Sv.z = part->M.t.z - ((Rnd() & 0x7F) - 0x40);
            Esp_call((Rnd() * 8) | 0x91000, pEm->Cdir.y - 0x400, &parts[1].Workm, &Sv);
        }
        break;
    case 3:
        pEm->anim.w = 0x0B001F00;
        pEm->Routine_2 = 4;
        /* fallthrough */
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            pEm->Routine_2 = 5;
            pEm->anim.w = 0x03001F00;
        }
        break;
    case 5:
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em28.Ude_life = 6;
            pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
            pEm->Free.em28.Etc_flg &= ~EM28_ETC_WRITHING;
        }
        break;
    }
    if (!(pEm->anim.b[1] & 0xF)) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
    }
}

/* The arm that came off, four parts from pP_ptr, by R0: falls and bounces (0, 1), sinks flat and fades (2 to 6),
   and, once Em28_dm00 sets Timer0 to 0xFF, grows anew from its end up (7 to 9). */
void Em28_ude(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv;
    PARTS_W *pO;
    Vec3i *pPos;
    u32 i;

    if (pEm->Free.em28.Etc_flg & EM28_ETC_ARM_COMES_OFF) {
        pP_ptr->Be_flg |= PARTS_BE_OWN_WORKM;
        pEm->Free.em28.Etc_flg |= EM28_ETC_ARM_CAME_OFF;
        pEm->Free.em28.Etc_flg &= ~EM28_ETC_ARM_COMES_OFF;
        pP_ptr->Free.em28.R0 = 0;
    }
    if (!(pEm->Free.em28.Etc_flg & EM28_ETC_ARM_CAME_OFF)) {
        return;
    }
    pO = &pEm->pSin_parts_ptr[1];
    pPos = &pP_ptr->Workm.t;
    switch (pP_ptr->Free.em28.R0) {
    case 0:
        pP_ptr->Free.em28.R0 = 1;
        pP_ptr->Timer0 = 0x64;
        pP_ptr->Timer2 = 4;
        pP_ptr->Timer1 = 0;
        Sv.x = pP_ptr->M.t.x - ((Rnd() & 0x7F) - 0x40);
        Sv.y = pP_ptr->M.t.y - ((Rnd() & 0x7F) - 0x40);
        Sv.z = pP_ptr->M.t.z - ((Rnd() & 0x7F) - 0x40);
        Esp_call(0x91F40, pEm->Cdir.y - 0x400, &pO->Workm, &Sv);
        /* fallthrough */
    case 1:
        if (++pP_ptr->Timer1 < 0x5A && !(pP_ptr->Timer1 & 3)) {
            Sv.x = pP_ptr->M.t.x - ((Rnd() & 0x7F) - 0x40);
            Sv.y = pP_ptr->M.t.y - ((Rnd() & 0x7F) - 0x40);
            Sv.z = pP_ptr->M.t.z - ((Rnd() & 0x7F) - 0x40);
            Esp_call((Rnd() * 8 + 0x1000) | 0x80000, pEm->Cdir.y - 0x400, &pO->Workm, &Sv);
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40 - (Rnd() & 0x7F);
            Sv.z = 0x40 - (Rnd() & 0x7F);
            Esp_call((Rnd() * 8 + 0x1000) | 0x80000, 0, &pP_ptr->Workm, &Sv);
        }
        pP_ptr->Timer0 += 0x1E;
        pPos->y += pP_ptr->Timer0;
        if (pPos->y > pEm->Ground - 0xC8) {
            pPos->y = pEm->Ground - 0xC8;
            pP_ptr->Timer2--;
            pP_ptr->Timer0 *= -1;
            pP_ptr->Timer0 >>= 1;
            Sv.x = 0x40 - (Rnd() & 0x7F);
            Sv.y = 0x40 - (Rnd() & 0x7F);
            Sv.z = 0x40 - (Rnd() & 0x7F);
            Esp_call((Rnd() * 8) | 0x81000, 0, &pP_ptr->Workm, &Sv);
            if (pP_ptr->Timer2 == 0) {
                pP_ptr->Free.em28.R0 = 2;
            }
        }
        break;
    case 2:
        pP_ptr->Free.em28.R0 = 3;
        for (i = 4; i != 0; i--) {
            pO = pP_ptr + i - 1;
            pO->Be_flg |= PARTS_BE_SCALE_WORLD;
            Parts_size_set(pO, 0x1000, 0x1000, 0x1000);
        }
        pP_ptr->Timer0 = 0;
        /* fallthrough */
    case 3:
        pP_ptr->Timer0++;
        pPos->y += 2;
        for (i = 4; i != 0; i--) {
            pO = pP_ptr + i - 1;
            pO->Be_flg |= PARTS_BE_SCALE_WORLD;
            pO->Size.x += 0x14;
            pO->Size.y -= 0x28;
            pO->Size.z += 0x14;
            pO->Poly_rgb.w += 0xFFFEFFFF;
        }
        if (!(pP_ptr->Timer0 & 1)) {
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call((Rnd() * 4 + 0x448) | 0x80000, 0, &pP_ptr[(Rnd() & 1) + 1].Workm, &Sv);
        }
        if (pP_ptr->Size.y < 0x28) {
            pP_ptr->Free.em28.R0 = 4;
        }
        break;
    case 4:
        for (i = 4; i != 0; i--) {
            pO = pP_ptr + i - 1;
            Late_set((MODEL_WORK *)&pO->Attribute, 1);
            pO->Attribute |= PARTS_ATTR_FADE;
            pO->Poly_rgb.w -= 0x2000;
        }
        pP_ptr->Free.em28.R0 = 5;
        /* fallthrough */
    case 5:
        if (pP_ptr->Poly_rgb.b[3] != 0) {
            for (i = 4; i != 0; i--) {
                pO = pP_ptr + i - 1;
                pO->Poly_rgb.w += 0xFFFEFFFF;
            }
        }
        if (pP_ptr->Poly_rgb.w & 0xFF00) {
            for (i = 4; i != 0; i--) {
                pO = pP_ptr + i - 1;
                pO->Poly_rgb.w -= 0x100;
            }
        } else {
            pP_ptr->Free.em28.R0 = 6;
        }
        break;
    case 6:
        for (i = 4; i != 0; i--) {
            pO = pP_ptr + i - 1;
            pO->Attribute &= ~PARTS_ATTR_FADE;
            pO->Be_flg &= ~PARTS_BE_SCALE_WORLD;
            pO->Be_flg |= PARTS_BE_SCALE;
            pO->Be_flg &= ~PARTS_BE_OWN_WORKM;
            pO->Be_flg &= ~PARTS_BE_OWN_M;
            if (i != 1) {
                pO->Be_flg |= PARTS_BE_SCALE_POS;
            }
            pO->Poly_rgb.w = 0x508050;
            Parts_size_set(pO, 0x1000, 0, 0x1000);
        }
        pP_ptr->Free.em28.R0 = 7;
        pP_ptr->Timer0 = 0;
        /* fallthrough */
    case 7:
        if (pP_ptr->Timer0 == 0xFF) {
            pP_ptr->Free.em28.R0 = 8;
            pP_ptr->Timer2 = 4;
            pP_ptr->Timer0 = 0;
            pP_ptr->Timer1 = 1;
            pP_ptr->Timer3 = 0;
        }
        break;
    case 8:
        if (!(++pP_ptr->Timer0 & 3)) {
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call((Rnd() * 8 + 0xC18) | 0x80000, pEm->Cdir.y - 0x400, &pP_ptr->Workm, &Sv);
            Sv.x = 0x80 - Rnd();
            Sv.y = 0x80 - Rnd();
            Sv.z = 0x80 - Rnd();
            Esp_call((Rnd() * 8 + 0x830) | 0x110000, pEm->Cdir.y - 0x400, &pP_ptr->Workm, &Sv);
        }
        if (pP_ptr->Timer0 >= 0x3D && pP_ptr->Poly_rgb.b[3] != 0x80) {
            pO = pP_ptr;
            for (i = 4; i != 0; i--) {
                pO->Poly_rgb.w += 0x80008;
                pO++;
            }
        }
        pO = pP_ptr + pP_ptr->Timer2 - 1;
        pO->Size.y += pP_ptr->Timer1 * 0x78 + 0xF0;
        pP_ptr->Timer1 *= -1;
        if (pO->Size.y >= 0x1001) {
            pO->Size.y = 0x1000;
            pO->Be_flg &= ~PARTS_BE_SCALE;
            pO[1].Be_flg &= ~PARTS_BE_SCALE_POS;
            pP_ptr->Timer2--;
            pEm->Timer3 = 0;
            if (pP_ptr->Timer2 == 0) {
                pP_ptr->Free.em28.R0 = 9;
            }
        }
        break;
    case 9:
        break;
    }
}

/* A hit that stops it: animation 6, then walks (routine 1). More hits do not stop it until then (Dm_cnt). */
void Em28_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    SVECTOR Sv; // never used
    MATRIX M;

    pEm->Free.em28.Dm_cnt |= EM28_DM_NO_STOP | 2;
    switch (pEm->Routine_2) {
    case 0:
        pP_ptr = &pEm->pSin_parts_ptr[0];
        pEm->anim.w = 0x06000700;
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Cdir.y += pP_ptr->Cdir.y;
        pP_ptr->Cdir.y = 0;
        pEm->Free.em28.Etc_flg |= EM28_ETC_KEEPS_ARM;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr[0].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pP_ptr[1].Be_flg &= ~(PARTS_BE_SCALE | PARTS_BE_SCALE_POS);
            pEm->Free.em28.Etc_flg &= ~EM28_ETC_KEEPS_ARM;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
    if (!(pEm->anim.b[1] & 0xF)) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
    }
}

/* A heavy hit: animation 6, then effects on four parts and animation 0x0A, then walks (routine 1). Damage 14 adds
   Em28_spdm's bursts, 17 Em28_ryudm's. More hits do not stop it until then (Dm_cnt). */
void Em28_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr; // never used

    pEm->Free.em28.Dm_cnt |= EM28_DM_NO_STOP | 2;
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->anim.w = 0x06000700;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Cdir.y += pP_ptr->Cdir.y;
        pP_ptr->Cdir.y = 0;
        if (pEm->Routine_1 == 17) {
            Em28_ryudm(pEm);
        }
        pEm->Free.em28.Etc_flg |= EM28_ETC_KEEPS_ARM;
    case 1:
        if (pEm->Routine_1 == 14 && !(pEm->anim.b[1] & 3)) {
            Em28_spdm(pEm, 0);
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->anim.w = 0x0A003F00;
            pEm->Routine_2 = 2;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
            pP_ptr = &pEm->pSin_parts_ptr[9];
            Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
            pP_ptr = &pEm->pSin_parts_ptr[13];
            Esp_call((Rnd() * 4 + 0x1FA0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
            pP_ptr = &pEm->pSin_parts_ptr[3];
            Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
            if (pEm->Routine_1 == 14) {
                Em28_spdm(pEm, 1);
            }
        }
        Add_speedXZ(pEm, 0);
        break;
    case 2:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x40)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em28.Dm_cnt &= EM28_DM_TIMER_MASK;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
    if (!(pEm->anim.b[1] & 3)) {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
    }
}

void Em28_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em28.Etc_flg & EM28_ETC_NO_DEATH) {
        *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
        pEm->Life = 0;
        Em28_Move(pEm, Kan, Seq);
    } else {
        Em28_die00(pEm, Kan, Seq);
    }
}

void Em28_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    s16 Em28_die00_hen[8] = { 31, 40, 22, -20, -30, 10, 22, 0 };
    KAGE_WORK *pKage = pEm->pKage_work;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pKo;
    u32 j;
    u32 i;
    s16 count;

    switch (pEm->Routine_2) {
    case 0:
        Em_dead_flg_on(pEm);
        pEm->anim.w = 0x07003F00;
        if (pEm->Free.em28.Etc_flg & EM28_ETC_WRITHING) {
            pEm->anim.b[1] = 50;
            Spd_get(pEm, Kan, Seq, 0);
        }
        pEm->Routine_2 = 1;
        pEm->Timer3 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        if (pEm->Free.em28.Etc_flg & EM28_ETC_ARM_CAME_OFF) {
            pEm->Free.em28.Etc_flg &= ~EM28_ETC_ARM_CAME_OFF;
            pEm->Timer3 = 1;
        }
        if (pEm->Routine_1 == 9) {
            Em28_bomdm(pEm);
        }
        if (pEm->Routine_1 == 17) {
            em28_hit_effects_kind11(pEm);
        }
        if (pEm->Routine_1 == 10) {
            Em28_firedm(pEm);
        }
        if (pEm->Routine_1 == 11) {
            Em28_ryudm(pEm);
        }
        if (pEm->Routine_1 == 14) {
            Em28_spdm(pEm, 1);
        }
        if ((pEm->Routine_1 == 5 || pEm->Routine_1 == 6) && pEm->Free.em28.Mg_rout0 == 0) {
            pEm->Free.em28.Mg_rout0 = 1;
        }
        if (pEm->Routine_1 == 16) {
            Em28_firedm(pEm);
        }
        pEm->Free.em28.Etc_flg |= EM28_ETC_NO_NECK_TURN;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move2(pEm, Kan, Seq, 0x40)) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x0E003F00;
            pEm->Timer0 = 0;
            pEm->Timer2 = (Rnd() & 0x1F) + 8;
            j = 23;
            i = 0;
            pP_ptr = pEm->pSin_parts_ptr;
            do {
                if (pEm->Timer3 == 0 || (i < 9 || i > 12)) {
                    pP_ptr->Be_flg |= PARTS_BE_SCALE_WORLD;
                    Parts_size_set(pP_ptr, 0x1000, 0x1000, 0x1000);
                }
                i++;
                pP_ptr++;
            } while (--j != 0);
            pEm->pSin_parts_ptr[1].Be_flg &= ~PARTS_BE_SCALE_WORLD;
            pEm->Timer3 = -1;
            Snd_se_enem(12, pEm);
        }
        Add_speedXZ(pEm, 0);
        if (!(pEm->anim.b[1] & 0xF)) {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        if (pEm->anim.b[1] == 49) {
            rumble_add_motor1(8, 150, 5);
        }
        break;
    case 2:
        Joint_move2(pEm, Kan, Seq, 0x40);
        if (pEm->Atd[0].At_w > 300) {
            pEm->Atd[0].At_w -= 6;
            pEm->Atd[0].At_d -= 6;
            pEm->Atd[0].W -= 6;
            pEm->Atd[0].D -= 6;
            pEm->Atd[1].At_w -= 3;
            pEm->Atd[1].At_d -= 3;
            pEm->Atd[1].W -= 3;
            pEm->Atd[1].D -= 3;
            pEm->Atd[2].At_w -= 3;
            pEm->Atd[2].At_d -= 3;
            pEm->Atd[2].W -= 3;
            pEm->Atd[2].D -= 3;
        }
        if (pEm->Timer0 == 60) {
            pEm->anim.w = 0x0F003F00;
        }
        if (pEm->Timer0 == 120) {
            pEm->anim.w = 0x10003F00;
        }
        pP_ptr = pEm->pSin_parts_ptr;
        if (pP_ptr->Size.y > 20) {
            for (j = 23; j != 0; j--) {
                if (pP_ptr->Size.y > 20) {
                    pP_ptr->Size.y -= 7;
                    pP_ptr->Size.x -= 4;
                    pP_ptr->Size.z -= 4;
                }
                pP_ptr++;
            }
        }
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSa_dat_head[4].weight += 10;
        if (pEm->Timer2 == 0) {
            pEm->Timer3 = 0;
            pEm->Timer2 = (Rnd() & 0x1F) + 12;
        } else {
            pEm->Timer2--;
        }
        if ((u8)pEm->Timer3 != 0xFF) {
            pP_ptr->pSa_dat_head[4].weight -= Em28_die00_hen[pEm->Timer3] * 2;
            if (++pEm->Timer3 >= 8) {
                pEm->Timer3 = -1;
            }
        }
        if ((pKage->Prim[0].col.w & 0xFF0000) != 0x100000) {
            pKage->Prim[0].col.w -= 0x10000;
            pKage->Prim[0].col.w += 0x01000100;
            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }
        if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
            pP_ptr->pSa_dat_head[4].weight = 0x1000;
            pEm->Routine_2 = 3;
        }
        if (pEm->Timer0 % 3 == 0) {
            if ((pP_ptr->Poly_rgb.w & 0xFF) != 0x40) {
                pP_ptr->Poly_rgb.w += 0xFFFEFFFF;
            }
            if ((pP_ptr->Poly_rgb.w & 0xFF00) != 0x6000) {
                pP_ptr->Poly_rgb.w -= 0x100;
            }
            if ((pP_ptr[1].Poly_rgb.w & 0xFF) != 0x40) {
                pP_ptr[1].Poly_rgb.w += 0xFFFEFFFF;
            }
            if ((pP_ptr[1].Poly_rgb.w & 0xFF00) != 0x6000) {
                pP_ptr[1].Poly_rgb.w -= 0x100;
            }
            if ((pP_ptr[3].Poly_rgb.w & 0xFF) != 0x40) {
                pP_ptr[3].Poly_rgb.w += 0xFFFEFFFF;
            }
            if ((pP_ptr[3].Poly_rgb.w & 0xFF00) != 0x6000) {
                pP_ptr[3].Poly_rgb.w -= 0x100;
            }
            Sv.x = 0x400 - Rnd() * 8;
            Sv.y = -200;
            Sv.z = 0x400 - Rnd() * 8;
            Esp_call((Rnd() * 8 + 0x830) | 0x90000, Rnd() * 16, &pP_ptr->Workm, &Sv);
        }
        pEm->Timer0++;
        do { // FAKE: holds the store above the next load, as the game has it (without it: 6 instructions differ)
        } while (0); // (36 forms tried: only the end of a block keeps the load down; read into j first: 3 differ)
        if (!(pEm->anim.b[1] & 7)) {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        break;
    case 3:
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pP_ptr = pEm->pSin_parts_ptr;
        for (j = 23; j != 0; j--) {
            pP_ptr->Be_flg = 0;
            pP_ptr++;
        }
        pEm->pSin_parts_ptr[1].Be_flg = PARTS_BE_ACTIVE;
        count = 4 - G.Enemy_num;
        if (count < 0) {
            count = 0;
        }
        while (count-- != 0) {
            pKo = Set_enemy_work(0x27);
            pKo->M.t.x = pEm->M.t.x;
            pKo->M.t.y = pEm->M.t.y;
            pKo->M.t.z = pEm->M.t.z;
            pKo->Cdir.y = Rnd() * 16;
            pKo->Type = 3;
        }
        pEm->Routine_2 = 4;
        pEm->Timer0 = 500;
        pEm->Timer1 = *(u16 *)&pEm->pSin_parts_ptr[1].pSa_dat_head[4].weight; // (no cast: 4 instructions differ)
        Em28_me_tate_d = 0;
        Em28_me_yoko_d = 10;
    case 4:
        pP_ptr = &pEm->pSin_parts_ptr[1];
        if (pEm->Timer2 == 0) {
            pEm->Timer3 = 0;
            pEm->Timer2 = (Rnd() & 0x3F) + 16;
        } else {
            pEm->Timer2--;
        }
        if ((u8)pEm->Timer3 != 0xFF) {
            pP_ptr->pSa_dat_head[4].weight = pEm->Timer1 + Em28_die00_hen[pEm->Timer3] * 3;
            if (++pEm->Timer3 >= 8) {
                pEm->Timer3 = -1;
            }
        }
        if (pEm->Timer0-- == 0) {
            pEm->Routine_2 = 5;
            pEm->Free.em28.Etc_flg &= ~EM28_ETC_BREATHES;
        }
        break;
    case 5:
        break;
    }
}

void Em28_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em28_sce00(void) {

}

void Em28_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Pldamege_Em228(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player struck by its arm: animation 0 or 1 by Routine_1, moving with it, safe from more hits until its end. */
void Em28_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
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

/* The player's routine when hit by it: thrown back, faster at first, then slowed to a stop on the ground. */
void Em28_pldm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01060300;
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
        pEm->anim.w = 0x02000300;
        pEm->Routine_2 = 3;
    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Spd.v.x -= 20;
        if (pEm->Spd.v.x < 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 4:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Neck_flg = NECK_OFF;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        G.Status_flg &= ~STATUS_NO_MENU;
        break;
    }
    Add_speedXZ(pEm, 0x800);
}

/* The player's death by it: the routine by its Routine_1. */
void Pldie_Em128(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Em36_core_me_mv's body on this overlay's globals: the speed moves the position to its target,
   within the limits, and the part's eye texture scrolls by the difference. The two tables are never read. */
void Em28_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    u8 Me3[] = { 0x10, 0xC, 0x30, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3F, 0x92, 0x93, 0x9A, 0x9E };
    u8 Me4[] = { 0xC, 1, 9, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A };
    s16 Tmp_t = Em28_me_tate_a;
    s16 Tmp_y = Em28_me_yoko_a;

    if (Em28_me_tate > Em28_me_tate_d) {
        Em28_me_tate_a = -1;
    }
    if (Em28_me_tate < Em28_me_tate_d) {
        Em28_me_tate_a = 1;
    }
    if (Em28_me_yoko > Em28_me_yoko_d) {
        Em28_me_yoko_a = -1;
    }
    if (Em28_me_yoko < Em28_me_yoko_d) {
        Em28_me_yoko_a = 1;
    }
    if (-Em28_me_tate_a == Tmp_t) {
        Em28_me_tate_mv = Em28_me_tate_mv * 2 / 3;
    }
    if (-Em28_me_yoko_a == Tmp_y) {
        Em28_me_yoko_mv = Em28_me_yoko_mv * 2 / 3;
    }
    if (Em28_me_tate == Em28_me_tate_d && abs_s32(Em28_me_tate_mv) < 3) {
        Em28_me_tate = Em28_me_tate_d;
        Em28_me_tate_a = 0;
        Em28_me_tate_mv = 0;
    }
    if (Em28_me_yoko == Em28_me_yoko_d && abs_s32(Em28_me_yoko_mv) < 3) {
        Em28_me_yoko = Em28_me_yoko_d;
        Em28_me_yoko_a = 0;
        Em28_me_yoko_mv = 0;
    }
    Tmp_t = Em28_me_tate;
    Tmp_y = Em28_me_yoko;
    Em28_me_tate_mv += Em28_me_tate_a;
    Em28_me_yoko_mv += Em28_me_yoko_a;
    Em28_me_tate += Em28_me_tate_mv;
    Em28_me_yoko += Em28_me_yoko_mv;
    if (Em28_me_tate > 3) {
        Em28_me_tate = 3;
    }
    if (Em28_me_tate < -3) {
        Em28_me_tate = -3;
    }
    if (Em28_me_yoko > 15) {
        Em28_me_yoko = 15;
    }
    if (Em28_me_yoko < -15) {
        Em28_me_yoko = -15;
    }
    Tmp_t = Em28_me_tate - Tmp_t;
    Tmp_y = Em28_me_yoko - Tmp_y;
    part_scroll_texcoords(pP_ptr, Tmp_y, Tmp_t, gEyeTexColumn);
}
