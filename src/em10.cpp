#include "common.h"
#include "em10.h"
#include "game.h"
#include "collision.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "spl.h"
#define EM_LIFE_TYPE 0x10
#include "em_life.h"
#include "subpl_tbl.h"
#include "tm_rt.h"

void Em10_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv00_br(ENEMY_WORK *pEm);
void Em10_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv01_br(ENEMY_WORK *pEm);
void Em10_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv02_br(ENEMY_WORK *pEm);
void Em10_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv03_br(ENEMY_WORK *pEm);
void Em10_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv04_br(ENEMY_WORK *pEm);
void Em10_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv05_br(ENEMY_WORK *pEm);
void Em10_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv06_br(ENEMY_WORK *pEm);
void Em10_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv07_br(ENEMY_WORK *pEm);
void Em10_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv08_br(ENEMY_WORK *pEm);
void Em10_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv09_br(ENEMY_WORK *pEm);
void Em10_mv0a_br(ENEMY_WORK *pEm);
void Em10_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv0b_br(ENEMY_WORK *pEm);
void Em10_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv0c_br(ENEMY_WORK *pEm);
void Em10_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv0d_br(ENEMY_WORK *pEm);
void Em10_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv0e_br(ENEMY_WORK *pEm);
void Em10_mv0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv0f_br(ENEMY_WORK *pEm);
void Em10_mv0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv10_br(ENEMY_WORK *pEm);
void Em10_mv10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_mv11_br(ENEMY_WORK *pEm);
void Em10_mv11(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_dm08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_die01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_die02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_sce02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_sce03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_sce04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_pldm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em10_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em10_routine_0[] = {
    Em10_Init,
    Em10_Move,
    Em10_Damage,
    Em10_Die,
    Spl_Scenario,
    NULL,
    NULL,
    Em10_Dead,
    Em10_Scenario,
};

ObjMoveFunc Em10_Move_type[] = {
    Em10_Move_type00,
    Em10_Move_type01,
    Em10_Move_type00,
    Em10_Move_type01,
    Em10_Move_type00,
    Em10_Move_type01,
    Em10_Move_type00,
    Em10_Move_type01,
    Em10_Move_type00,
    Em10_Move_type01,
    Em10_Move_type00,
    Em10_Move_type01,
    Em10_Move_type00,
    Em10_Move_type01,
};

ObjFunc Em10_mv_br_type00[] = {
    Em10_mv00_br,
    Em10_mv01_br,
    Em10_mv02_br,
    Em10_mv03_br,
    Em10_mv05_br,
    Em10_mv06_br,
    Em10_mv08_br,
    Em10_mv07_br,
    Em10_mv0a_br,
    Em10_mv0b_br,
    Em10_mv0c_br,
    Em10_mv0d_br,
    Em10_mv0e_br,
    Em10_mv0f_br,
    Em10_mv10_br,
    Em10_mv11_br,
};

ObjMoveFunc Em10_mv_type00[] = {
    Em10_mv00,
    Em10_mv01,
    Em10_mv02,
    Em10_mv03,
    Em10_mv05,
    Em10_mv06,
    Em10_mv08,
    Em10_mv07,
    Em10_mv0a,
    Em10_mv0b,
    Em10_mv0c,
    Em10_mv0d,
    Em10_mv0e,
    Em10_mv0f,
    Em10_mv10,
    Em10_mv11,
};

ObjFunc Em10_mv_br_type01[] = {
    Em10_mv04_br,
    Em10_mv03_br,
    Em10_mv09_br,
};

ObjMoveFunc Em10_mv_type01[] = {
    Em10_mv04,
    Em10_mv03,
    Em10_mv09,
};

u16 Em10_walk_rnd[] = {
    0xBE, 0x8032, 0x96, 0x8040, 0x6E, 0x8040, 0xB4, 0x8034, 0x8C, 0x8034, 0x78, 0x803A,
    0x96, 0x804E, 0x8C, 0x8032, 0x96, 0x803E, 0x96, 0x8048, 0x6E, 0x8046, 0x78, 0x804A,
    0xB4, 0x8022, 0x6E, 0x8034, 0xC8, 0x8042, 0xB4, 0x8042,
};

ObjMoveFunc Em10_dm[][9] = {
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { Em10_dm05, Em10_dm02, NULL, Em10_dm05, Em10_dm01, NULL, Em10_dm05, Em10_dm00, NULL },
    { Em10_dm05, Em10_dm02, NULL, Em10_dm05, Em10_dm01, NULL, Em10_dm05, Em10_dm01, NULL },
    { Em10_dm05, Em10_dm01, Em10_dm01, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00 },
    { Em10_dm01, Em10_dm01, Em10_dm01, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00 },
    { Em10_dm01, Em10_dm01, Em10_dm01, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00, Em10_dm00 },
    { Em10_dm05, Em10_dm04, NULL, Em10_dm05, Em10_dm04, NULL, Em10_dm05, Em10_dm04, NULL },
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { Em10_dm08, Em10_dm08, NULL, Em10_dm08, Em10_dm08, NULL, Em10_dm08, Em10_dm08, NULL },
    { Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL, Em10_dm00, Em10_dm00, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { Em10_dm08, Em10_dm08, NULL, Em10_dm08, Em10_dm08, NULL, Em10_dm08, Em10_dm08, NULL },
};

ObjMoveFunc Em10_haidm[] = {
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
    Em10_dm06,
};

u8 Em10_dm00_usonum[] = {
    9, 0xF, 0xF, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0x14, 0, 0, 0,
    0, 0, 0, 0,
};

ObjMoveFunc Em10_die[][9] = {
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_dm05, Em10_die03, NULL, Em10_dm05, Em10_die03, NULL, Em10_dm05, Em10_die03, NULL },
    { Em10_dm05, Em10_die03, NULL, Em10_dm05, Em10_die03, NULL, Em10_dm05, Em10_die03, NULL },
    { Em10_dm05, Em10_dm02, NULL, Em10_dm05, Em10_die00, NULL, Em10_dm05, Em10_die00, NULL },
    { Em10_dm05, Em10_die02, NULL, Em10_dm05, Em10_die04, NULL, Em10_dm05, Em10_die00, NULL },
    { Em10_dm05, Em10_die02, Em10_die02, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00 },
    { Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00 },
    { Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00, Em10_die00 },
    { Em10_die00, Em10_die04, NULL, Em10_die00, Em10_die04, NULL, Em10_die00, Em10_die04, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
    { Em10_dm05, Em10_die02, NULL, Em10_dm05, Em10_die04, NULL, Em10_dm05, Em10_die00, NULL },
    { Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL, Em10_die00, Em10_die00, NULL },
};

ObjMoveFunc Em10_haidie[] = {
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
    Em10_die01,
};

ObjMoveFunc Em10_sce[] = {
    Em10_sce00,
    Em10_sce01,
    Em10_sce02,
    Em10_sce03,
    Em10_sce04,
};

ObjMoveFunc Pldamage_Em10_tbl[] = {
    Em10_pldm00,
    Em10_pldm00,
    Em10_pldm02,
    Em10_pldm02,
};

ObjMoveFunc Pldie_Em10_tbl[] = {
    Em10_pldie00,
    Em10_pldie00,
    NULL,
    NULL,
    NULL,
};

u8 Em10_pldm00_hajiki[4] = {
    0, 0, 0, 0,
};

u8 Em10_hajiki_no;

/* The object's frame: its way to the player or the second object, its timers, its routine, the arm it left on the
   player, its neck, its legs, the splashes in water, its sounds and its collision. */
void Em110(ENEMY_WORK *pEm) {
    Vec3i *pTv = &G.Player.M.t;
    SVECTOR Sv; // never used

    if (G.Status_flg & STATUS_PARTNER) {
        if ((pEm->L_spl & L_SPL_RANK_MASK) == L_SPL_NEAREST) {
            pTv = &G.pEnemy[1]->M.t;
        }
        if ((u8) Guide_check(pTv->x, pTv->z) == 0xFF) {
            pTv = &G.Player.M.t;
        }
    }
    Root_ck(pEm, pTv, pEm->Free.em10.Rnd_area, 0);
    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if ((pEm->Type & EM10_TYPE_CRAWLER) || (pEm->Free.em10.Etc_flg & EM10_ETC_DOWN)) {
        pEm->Be_flg |= EM_BE_HITTABLE_LOW;
    }
    if ((pEm->Be_flg & (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) == EM_BE_HITTABLE_LOW) {
        pEm->Be_flg |= EM_BE_HITTABLE_LOW;
        if ((G.Player.Type & EM_TYPE_NUMBER_MASK) != ITEM_SPARK_SHOT &&
            (G.Player.Type & EM_TYPE_NUMBER_MASK) != ITEM_GATLING_GUN) {
            if ((G.Player.Status_flg & EM_ST_AIM_UP) && G.Player.M.t.y - 1500 < pEm->M.t.y) {
                pEm->Be_flg &= ~EM_BE_HITTABLE_LOW;
            }
            if ((G.Player.Status_flg & EM_ST_AIM_LEVEL) && G.Player.M.t.y - 1000 < pEm->M.t.y) {
                pEm->Be_flg &= ~EM_BE_HITTABLE_LOW;
            }
        }
    }
    if (pEm->Free.em10.Dam_s != 0) {
        pEm->Free.em10.Dam_s--;
    }
    if (pEm->Free.em10.cooldown != 0) {
        pEm->Free.em10.cooldown--;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    if (pEm->Free.em10.Hanare_cnt != 0) {
        pEm->Free.em10.Hanare_cnt--;
        G.Room_enemy_flg |= 0x100;
    }
    Em10_routine_0[pEm->Routine_0](pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);
    Em10_ude_down(pEm);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->Free.em10.A_timer++;
    pEm->Neck_flg &= ~NECK_AHEAD_Y;
    if ((pEm->Type & EM_TYPE_NO_TARGET) || (pEm->Free.em10.Etc_flg & EM10_ETC_NECK_AHEAD)) {
        pEm->Neck_flg |= NECK_AHEAD_Y;
    }
    Rot_neck_em(pEm, pEm->Cdir.y);
    Em10_Kahannsin_walk(pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);
    if ((s16)pEm->Water != 0 && G.Player.Life >= 0) {
        if (pEm->pSin_parts_ptr->Workm.t.y - 500 < (s16)pEm->Water && (pEm->anim.b[1] & 0xF) == 1 &&
            pEm->Spd.v.x > 10) {
            Em10_water(pEm);
        }
        if ((*pEm->pNow_seq & (SEQ_SE | SEQ_SE_NO_MASK)) == SEQ_SE) {
            Em10_water(pEm);
        }
        if ((*pEm->pNow_seq & (SEQ_SE | SEQ_SE_NO_MASK)) == (SEQ_SE | SEQ_SE_NO(4))) {
            Em10_water(pEm);
        }
    }
    Em10_Kubigoro(pEm);
    pEm->Free.em10.Old_r = *(s32 *)&pEm->Routine_0;
    Em_seq_sound(pEm);
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
}

void Em10_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    u8 Em10_walk_no[8] = { 0, 2, 0, 2, 0, 2, 2, 0 };
    PARTS_W *pP_ptr;
    u32 Tex;

    *(s32 *)&pEm->Routine_0 = 0x1000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Life = Em10_life[(Rnd() >> (Rnd() & 3)) & 0xF];
    if (G.System_flg & SYS_EASY) {
        pEm->Life = Em10_life_easy[(Rnd() >> (Rnd() & 3)) & 0xF];
    }
    if (!(G.System_flg & SYS_EASY) && G.Enemy_num < 4) {
        pEm->Life += 15;
    }
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    pP_ptr = &pEm->pSin_parts_ptr[8];
    pP_ptr->Free.neck.Add_dir_y = 0x60;
    pP_ptr->Free.neck.Add_dir_z = 0x60;
    pP_ptr->Free.neck.L_rot_y = 0x200;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pP_ptr->Free.neck.L_rot_z = 0x138;
    pEm->Free.em10.Walk_no = Em10_walk_no[(Rnd() >> (Rnd() & 3)) & 7];
    pEm->Free.em10.Etc_flg = 0;
    pEm->Free.em10.Kahan_r0 = 0;
    pEm->Free.em10.Dm_r0 = 0;
    pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 16;
    pEm->Free.em10.Hanare_cnt = 0;
    pEm->Free.em10.Die_r0 = 0;
    pEm->Free.em10.A_timer = 0;
    pEm->Free.em10.Dam_s = 0;
    pEm->Free.em10.Fire_c = 0;
    pEm->Free.em10.Ude_down = 0;
    pEm->Free.em10.Ude_down_r0 = 0;
    if (pEm->Id == 17) {
        pEm->Life = 250;
        pEm->Free.em10.Etc_flg |= EM10_ETC_FAST_WALK;
    }
    if ((Rnd() >> (Rnd() & 3)) % 3 == 0) {
        pEm->Free.em10.Etc_flg |= EM10_ETC_FAST_WALK;
        pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 32;
    }
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].At_h = 1500;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    pEm->Eff_at_r = 500;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    if (pEm->Id == 19) {
        pEm->Parts0_pos_y = 0xE66;
    }
    if (pEm->Id == 30) {
        pEm->Parts0_pos_y = 0xE66;
    }
    pEm->anim.w = 0x1000000;
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_LIES) {
        pEm->anim.w = 0x16000000;
        *(s32 *)&pEm->Routine_0 = 0x1070000;
        pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_LIES_2) {
        pEm->anim.w = 0x17000000;
        *(s32 *)&pEm->Routine_0 = 0x1070000;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_DEAD) {
        pEm->anim.w = 0x16000000;
        *(s32 *)&pEm->Routine_0 = 0x1070000;
        pEm->Type = EM10_TYPE_LIES | EM_TYPE_NO_TARGET;
        pEm->Life = -1;
        pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_DEAD_2) {
        pEm->anim.w = 0x17000000;
        *(s32 *)&pEm->Routine_0 = 0x1070000;
        pEm->Type = EM10_TYPE_LIES_2 | EM_TYPE_NO_TARGET;
        pEm->Life = -1;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_COMES) {
        *(s32 *)&pEm->Routine_0 = 0x1010000;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_FEEDS) {
        pEm->anim.w = 0x12000000;
        *(s32 *)&pEm->Routine_0 = 0x1080000;
    }
    if (pEm->Type & EM10_TYPE_CRAWLER) {
        pEm->anim.w = 0x17000000;
        pEm->Atd[0].At_w = 200;
        pEm->Atd[0].At_d = 200;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;
        pEm->Type |= EM_TYPE_AIM_LAST;
        pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
        pEm->Life /= 2;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_CRAWL_WAITS) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
    }
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_CRAWL_COMES) {
        *(s32 *)&pEm->Routine_0 = 0x1000000;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_SCENE_HELD) {
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;
        *(s32 *)&pEm->Routine_0 = 0x10F0000;
        pEm->Free.em10.Dm_r0 = 0;
        pEm->Atd[0].At_w = 0;
        pEm->Atd[0].At_d = 0;
        pEm->Atd[0].W = 0;
        pEm->Atd[0].D = 0;
        pEm->anim.w = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
        pEm->Free.em10.Etc_flg = (pEm->Free.em10.Etc_flg & ~EM10_ETC_ON_BACK) | EM10_ETC_DOWN;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x100);
    }
    Kage_work_set(&pEm->pKage_work, 0, 0x2580190, 0, &pEm->pSin_parts_ptr->Workm.t);
    if (pEm->Id == 18) {
        if (Rnd() & 1) {
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[8].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
        if (!(Rnd() & 1)) {
            pP_ptr = pEm->pSin_parts_ptr;
            Texture_Move((MODEL_WORK *)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[16].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[1].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[2].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[3].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[4].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[5].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[6].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[7].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[9].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[10].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[11].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[12].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[13].Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);
            Texture_Move((MODEL_WORK *)&pEm->pSin_parts_ptr[14].Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
    }
    if (pEm->Id == 31) {
        if (!(pEm->Model_type & (MODEL_TYPE_SHARES_SUB | 0x40))) {
            Tex = (Rnd() + (Rnd() << (Rnd() & 3))) % 3;
        }
        if (pEm->Model_type & MODEL_TYPE_TEX_MASK) {
            Tex = (pEm->Model_type & MODEL_TYPE_TEX_MASK) - 1;
        }
        part_select_tex_row(pEm, pEm->pSin_parts_ptr, Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[1], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[2], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[3], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[4], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[5], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[6], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[7], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[10], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[13], Tex);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[16], Tex);
    }
    if (pEm->Type & EM10_TYPE_ON_FIRE) {
        Em10_Firedm(pEm);
    }
    pEm->pSin_parts_ptr[15].Be_flg = 0;
    pEm->pSin_parts_ptr[16].Be_flg = 0;
    G.pPldamage_Em[pEm->Id - 16] = Pldamege_Em110;
    G.pPldie_Em[pEm->Id - 16] = Pldie_Em110;
}

void Em10_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em10_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em10_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em10_mv_br_type00[pEm->Routine_1](pEm);
    Em10_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

void Em10_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em10_mv_br_type01[pEm->Routine_1](pEm);
    Em10_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

void Em10_mv00_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;
    s16 Dir0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    s16 Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x320);

    if (LL < 5000 && Dir0 == 0 && (pEm->Status_flg & EM_ST_SEES_PLAYER)) {
        *(s32 *)&pEm->Routine_0 = 0x1010000;
    }
    if (LL < 3000 && Dir1 != 0 && (G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP | ROOM_PL_AIM_GUN)) &&
        (pEm->Status_flg & EM_ST_SEES_PLAYER) &&
        !(Rnd() & 1)) {
        *(s32 *)&pEm->Routine_0 = 0x10C0000;
    }
    if (LL < 2000 && Dir0 != 0 && (pEm->Status_flg & EM_ST_SEES_PLAYER) && (G.Room_player_flg & (ROOM_PL_SHOT |
        ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP | ROOM_PL_AIM_GUN)) &&
        (Rnd() & 1)) {
        *(s32 *)&pEm->Routine_0 = 0x10C0000;
    }
}

/* Stands, and now and then walks about to a point Rnd_area picks. Goes after the player (routine 1) when it sees
   them within 7500, or has them within 3000 while it walks. */
void Em10_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = ((Rnd() & 0x1F) << 16) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Timer0 = Rnd() + 150;
            pEm->Timer1 = Rnd() + 300;
        case 1:
            Joint_move(pEm, Kan, Seq, 0x100);
            if (--pEm->Timer1 == -1) {
                if (pEm->Free.em10.Dam_s == 0 && (Rnd() & 1)) {
                    Snd_se_enem(11, pEm);
                    pEm->Free.em10.Dam_s = 150;
                }
                pEm->Timer1 = Rnd() + 300;
            }
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            if (pEm->Timer1 == 0 && !(Rnd() & 1)) {
                pEm->Routine_2 = 2;
            }
            if (pEm->Timer0 == 0 && pEm->L_pl < 7500 && (pEm->Status_flg & EM_ST_SEES_PLAYER)) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
            }
            if (pEm->Timer0 != 0) {
                pEm->Timer0--;
            }
            break;
        case 2:
            pEm->Routine_2 = 3;
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
            pEm->Timer0 = Rnd() + 150;
            pEm->Free.em10.Rnd_area = Rnd_area();
            pEm->Free.em10.Etc_flg |= EM10_ETC_WANDERS;
        case 3:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            Add_speedXZ(pEm, 0);
            if (--pEm->Timer0 == 0) {
                pEm->Routine_2 = 0;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_WANDERS;
            }
            if (pEm->L_pl < 3000) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_WANDERS;
            }
            if (pEm->L_pl < 7500 && (pEm->Status_flg & EM_ST_SEES_PLAYER)) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_WANDERS;
            }
            break;
    }
}

void em10_play_footstep_se(ENEMY_WORK *pEm) {
    u32 bit = *pEm->pNow_seq & SEQ_SE;
    u32 id = *pEm->pNow_seq >> 28;

    if (bit && id < 2) {
        Snd_se_enem(id, pEm);
    }
}

/* Before Em10_mv01: may change it to a spit (0xE), beating on a wall the room marked (0xA), a turn to a noise
   behind it (0xC), a grab at the player within 1200 (3) or feeding on a dead one (8). */
void Em10_mv01_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;
    s16 Dir0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    s16 Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200);

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x514);
    if (pEm->Free.em10.cooldown == 0 && (pEm->L_spl & L_SPL_RANK_MASK) && (u32)(pEm->L_spl & L_SPL_DIST_MASK) < 2000 &&
        !Goto01_ck(pEm, pEm->Dir_spl, 0x100)) {
        *(s32 *)&pEm->Routine_0 = 0x10E0000;
        return;
    }
    if (pEm->Free.em10.cooldown == 0 && Dir1 == 0 && LL < 2000 && pEm->nFloor != G.Player.nFloor &&
        G.Player.Damage_cnt == 0) {
        *(s32 *)&pEm->Routine_0 = 0x10E0000;
    }
    if ((pEm->Sce_free0 & EM10_SCE_BEAT_MASK) && (pEm->Sca_info.w & SCA_HIT_WALL)) {
        *(s32 *)&pEm->Routine_0 = 0x10A0000;
    }
    if (LL < 3500 && Dir0 != 0 && (G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_LOUD_STEP | ROOM_PL_AIM_GUN)) &&
        !(Rnd() & 3)) {
        *(s32 *)&pEm->Routine_0 = 0x10C0000;
    }
    if (LL < 2500 && Dir0 != 0 && (G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP |
        ROOM_PL_AIM_GUN)) && !(Rnd() & 1)) {
        *(s32 *)&pEm->Routine_0 = 0x10C0000;
    }
    if (G.Player.Id != 15) {
        if (LL < 1200 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && pEm->nFloor == G.Player.nFloor) {
            if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_9) &&
                !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y + 0x100, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            }
            if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_12) &&
                !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y - 0x100, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            }
        }
    } else if (pEm->Free.em10.cooldown == 0 && Dir1 == 0 && LL < 2000 && G.Player.Damage_cnt == 0) {
        *(s32 *)&pEm->Routine_0 = 0x10E0000;
    }
    if (G.Player.Life == -0x8000 && Dir1 == 0 && LL < 1000) {
        *(s32 *)&pEm->Routine_0 = 0x1080600;
        pEm->Type |= EM_TYPE_NO_TARGET;
    }
}

/* Walks to Dest_x/z, straying a little by Em10_walk_rnd. On fire or in acid it loses life every 8th frame and dies
   of it. Changes to Em10_mv02 when the player is near and ahead. */
void Em10_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Dir;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
            pEm->Timer3 = (Rnd() & 0xF) * 2;
            pEm->Timer0 = Rnd() + (Em10_walk_rnd[pEm->Timer3] & 0x7FFF);
            pEm->Timer2 = (Rnd() & 0x1F) + 30;
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            pEm->anim.b[1] = Rnd() & 0x1F;
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            pEm->Timer1 = (Rnd() >> 3) + 100;
        case 1:
            if (--pEm->Timer0 == -1) {
                if (++pEm->Timer3 >= 32) {
                    pEm->Timer3 = 0;
                }
                pEm->Timer0 = (Rnd() & 0x1F) + (Em10_walk_rnd[pEm->Timer3] & 0x7FFF);
                pEm->Cdir.y += (Rnd() & 1) * 32 - 16;
            }
            if (pEm->L_pl > 5000) {
                Dir = 8 - ((Em10_walk_rnd[pEm->Timer3] >> 15) << 4);
            } else {
                Dir = 8;
            }
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, Dir);
            if (--pEm->Timer2 == -1) {
                pEm->Timer2 = (Rnd() & 0xF) + 30;
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
                if (pEm->Free.em10.Dam_s == 0) {
                    if (!(Rnd() & 0x1F)) {
                        Snd_se_enem(10, pEm);
                        pEm->Free.em10.Dam_s = 150;
                    } else if (!(Rnd() & 0x1F)) {
                        Snd_se_enem(11, pEm);
                        pEm->Free.em10.Dam_s = 150;
                    }
                }
            }
            if (pEm->L_pl < 3000) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            }
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            if (((pEm->Type & EM10_TYPE_ON_FIRE) || (pEm->Free.em10.Etc_flg & EM10_ETC_FAST_WALK)) &&
                pEm->anim.b[1] % 3 == 2) {
                em10_play_footstep_se(pEm);
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
                obj_step_anim_frame(pEm, pEm->pSeq_t_ptr);
            }
            Add_speedXZ(pEm, 0);
            if (--pEm->Timer1 == 0) {
                pEm->Timer1 = (Rnd() >> 3) + 100;
                if (!(Rnd() & 3) && pEm->L_pl < 5000) {
                    *(s32 *)&pEm->Routine_0 = 0x1020000;
                }
            }
            if ((pEm->Type & EM10_TYPE_ON_FIRE) || (pEm->Free.em10.Etc_flg & EM10_ETC_ACID)) {
                if (!(pEm->Free.em10.A_timer & 7) && (pEm->Free.em10.Etc_flg & EM10_ETC_LOSES_LIFE)) {
                    pEm->Cdir.y += 0x40 - (((Rnd() >> (Rnd() & 3)) & 1) << 7);
                    if (--pEm->Life < 0) {
                        *(s32 *)&pEm->Routine_0 = 0x30A0000;
                        if (pEm->Free.em10.Etc_flg & EM10_ETC_ACID) {
                            *(s32 *)&pEm->Routine_0 = 0x30B0000;
                        }
                        pEm->Damage_no = 4;
                        pEm->Damage_cnt |= DAMAGE_NO_HIT;
                        pEm->Free.em10.Etc_flg |= EM10_ETC_FALL_FORWARD;
                        break;
                    }
                }
                if (pEm->Free.em10.Etc_flg & EM10_ETC_ACID) {
                    pEm->Cdir.y -= (Rnd() >> 1) - 0x40;
                }
            }
            if (pEm->L_pl < 2000 &&
                !Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200) &&
                !(G.Player.Damage_cnt & DAMAGE_NO_HIT)) {
                *(s32 *)&pEm->Routine_0 = 0x1020000;
            }
            if ((G.Room_player_flg & ROOM_PL_LOUD_STEP) && pEm->L_pl < 2500 &&
                !Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x52C)) {
                *(s32 *)&pEm->Routine_0 = 0x1020000;
            }
            break;
    }
}

/* Before Em10_mv02: the same choices as before the walk, but it turns to a noise (0xC) only within 3000. */
void Em10_mv02_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;
    s16 Dir0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    s16 Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200);

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x514);
    if (pEm->Free.em10.cooldown == 0 && (pEm->L_spl & L_SPL_RANK_MASK) && (u32)(pEm->L_spl & L_SPL_DIST_MASK) < 2000 &&
        !Goto01_ck(pEm, pEm->Dir_spl, 0x100)) {
        *(s32 *)&pEm->Routine_0 = 0x10E0000;
        return;
    }
    if (pEm->Free.em10.cooldown == 0 && Dir1 == 0 && LL < 2000 && pEm->nFloor != G.Player.nFloor &&
        G.Player.Damage_cnt == 0) {
        *(s32 *)&pEm->Routine_0 = 0x10E0000;
    }
    if ((pEm->Sce_free0 & EM10_SCE_BEAT_MASK) && (pEm->Sca_info.w & SCA_HIT_WALL)) {
        *(s32 *)&pEm->Routine_0 = 0x10A0000;
    }
    if (LL < 3000 && Dir0 != 0 && (G.Room_player_flg & (ROOM_PL_SHOT | ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP |
        ROOM_PL_AIM_GUN)) && !(Rnd() & 1)) {
        *(s32 *)&pEm->Routine_0 = 0x10C0000;
    }
    if (G.Player.Id != 15) {
        if (LL < 1200 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && pEm->nFloor == G.Player.nFloor) {
            if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_9) &&
                !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y + 0x100, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            }
            if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_12) &&
                !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y - 0x100, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1030000;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            }
        }
    } else if (pEm->Free.em10.cooldown == 0 && Dir1 == 0 && LL < 2000 && G.Player.Damage_cnt == 0) {
        *(s32 *)&pEm->Routine_0 = 0x10E0000;
    }
    if (G.Player.Life == -0x8000 && Dir1 == 0 && LL < 1000) {
        *(s32 *)&pEm->Routine_0 = 0x1080600;
        pEm->Type |= EM_TYPE_NO_TARGET;
    }
}

/* Walks straight at Dest_x/z with the animation Walk_no + 4, turning off for a few frames when it rubs along a
   wall. Back to Em10_mv01 after 180 frames or more, or once the player is far or not ahead. */
void Em10_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.w = ((pEm->Free.em10.Walk_no + 4) << 24) + 0xF00;
            pEm->Timer0 = (Rnd() & 0x3F) + 180;
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(!(Rnd() & 1) ? 10 : 11, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            pEm->anim.b[1] = Rnd() & 0x1F;
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            pEm->Timer1 = (Rnd() & 0x1F) + 45;
            pEm->Timer2 = 0;
        case 1:
            if (pEm->Timer2 == 0) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            } else {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x10);
                pEm->Timer2--;
            }
            if ((pEm->Sca_info.w & SCA_HIT_WALL) && --pEm->Timer1 == -1) {
                pEm->Timer1 = (Rnd() & 0x1F) + 45;
                pEm->Timer2 = (Rnd() & 7) + 5;
            }
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            if (((pEm->Type & EM10_TYPE_ON_FIRE) || (pEm->Free.em10.Etc_flg & EM10_ETC_FAST_WALK)) &&
                pEm->anim.b[1] % 3 == 2) {
                em10_play_footstep_se(pEm);
                obj_step_anim_frame(pEm, pEm->pSeq_t_ptr);
            }
            Add_speedXZ(pEm, 0);
            if ((pEm->Type & EM10_TYPE_ON_FIRE) || (pEm->Free.em10.Etc_flg & EM10_ETC_ACID)) {
                if (!(pEm->Free.em10.A_timer & 7) && (pEm->Free.em10.Etc_flg & EM10_ETC_LOSES_LIFE) &&
                    --pEm->Life < 0) {
                    *(s32 *)&pEm->Routine_0 = 0x30A0000;
                    if (pEm->Free.em10.Etc_flg & EM10_ETC_ACID) {
                        *(s32 *)&pEm->Routine_0 = 0x30B0000;
                    }
                    pEm->Damage_no = 4;
                    pEm->Damage_cnt |= DAMAGE_NO_HIT;
                    pEm->Free.em10.Etc_flg |= EM10_ETC_FALL_FORWARD;
                    break;
                }
                if (pEm->Free.em10.Etc_flg & EM10_ETC_ACID) {
                    pEm->Cdir.y -= (Rnd() >> 1) - 0x40;
                }
            }
            if (--pEm->Timer0 == -1 || (G.Player.Damage_cnt & DAMAGE_NO_HIT)) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
            }
            if ((pEm->L_pl > 5000 ||
                 Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400)) &&
                pEm->Timer0 < 120) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
            }
            break;
    }
}

void Em10_mv03_br(ENEMY_WORK *pEm) {
}

/* Holds the player and bites once per turn of the animation; Gacha_ch shortens it. Pushed off it mostly falls and
   may knock the next one over; a crawler dies of it. */
void Em10_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv03_type[2][2][2] = { { { 0xB, 0xB }, { 0xE, 0xE } }, { { 0xB, 0xB }, { 0xE, 0xE } } };
    SVECTOR Sv;
    MATRIX M; // never used
    u8 Em10_mv03_atck[2][2][2] = { { { 0x10, 0x14 }, { 1, 5 } }, { { 0x10, 0x1E }, { 1, 0xA } } };
    u32 Flg;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pT;
    s32 n;
    u32 Life_ck;

    Flg = pEm->Type & EM10_TYPE_CRAWLER;
    if (pEm->Id == 23 || pEm->Id == 17) {
        Flg += 2;
    }
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Em10_mv03_type[0][Flg][0] << 24) + 0xF00;
            pEm->Routine_2 = 1;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x800);
            G.Player.pEnemy_ptr = pEm;
            Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
            *(s32 *)&G.Player.Routine_0 = (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) << 16) | 0x05000000;
            if (Flg & EM10_TYPE_CRAWLER) {
                G.Player.Routine_1 += 2;
            }
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Damage_cnt = 15;
            pEm->Be_flg |= EM_BE_PASS_EACH_OTHER;
            G.Player.Be_flg |= EM_BE_PASS_EACH_OTHER;
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 10 : 11, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            rumble_add_motor1_ramp(20, 0, 250, 0);
        case 1:
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 2:
            pEm->anim.w = (Em10_mv03_type[0][Flg][0] + 1) << 24;
            pEm->Routine_2 = 3;
            pEm->Timer0 = 148;
        case 3:
            Null_pos_set(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            n = Gacha_ch() * 5 + 2;
            pEm->Timer0 -= n;
            if (pEm->Timer0 < 0) {
                pEm->Routine_2 = 4;
                G.Player.Routine_2 = 4;
            }
            if (pEm->anim.b[1] == Em10_mv03_atck[0][Flg][0]) {
                rumble_add_motor1(6, 250, 0);
                rumble_add_motor0(10, 0);
                rumble_add_motor1(4, 250, 15);
                rumble_add_motor0(4, 13);
                Snd_se_enem(3, pEm);
                Life_ck = Pl_life_down(Em10_mv03_atck[0][Flg][1], Flg & 1);
                if (Life_ck & PL_LIFE_SPARED) {
                    pEm->Routine_2 = 4;
                    G.Player.Routine_2 = 4;
                    G.Player.Timer2 = 1;
                }
                if (Life_ck & PL_LIFE_DEAD) {
                    *(s32 *)&pEm->Routine_0 = 0x1060000;
                    *(s32 *)&G.Player.Routine_0 = (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) << 16) | 0x06000000;
                    G.System_flg |= SYS_CRITICAL_DEATH;
                }
            }
            break;
        case 4:
            pEm->anim.w = ((Em10_mv03_type[0][Flg][0] + 2) << 24) + 0x700;
            pEm->Routine_2 = 5;
            pEm->Timer0 = 0;
            pEm->Timer2 = 0;
            rumble_add_motor1(4, 250, 10);
        case 5:
            if ((G.options & OPTION_VIOLENCE_HIGH) && !(pEm->Free.em10.Etc_flg & (EM10_ETC_NO_ARM_9 |
                EM10_ETC_NO_ARM_12)) &&
                pEm->anim.b[1] == 3 &&
                !(Flg & EM10_TYPE_CRAWLER)) {
                if (((Rnd() >> (Rnd() & 3)) & 0xF) == 0) {
                    pEm->Free.em10.Ude_down_r0 = 1;
                    pEm->Free.em10.Ude_flg = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player);
                    pEm->Free.em10.Ude_flg |= Rnd() & EM10_UDE_ARM_12;
                    pEm->Free.em10.Etc_flg |= EM10_ETC_NO_ARM_12;
                    if (pEm->Free.em10.Ude_flg & EM10_UDE_ARM_12) {
                        pEm->Free.em10.Etc_flg &= ~EM10_ETC_NO_ARM_12;
                        pEm->Free.em10.Etc_flg |= EM10_ETC_NO_ARM_9;
                    }
                }
            }
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            if (Flg & EM10_TYPE_CRAWLER) {
                if ((!(G.Player.Id & PL_ID_CLAIRE) && G.Player.Id < 12) || G.Player.Id == 12 || G.Player.Id == 13) {
                    if (pEm->anim.b[1] == 22) {
                        pP_ptr = &pEm->pSin_parts_ptr[8];

                        pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
                        pP_ptr->Free.bomb.V0_x = pEm->Cdir.y;
                        pP_ptr->Free.bomb.Cnt0 = 0;
                        pP_ptr->Free.bomb.V0_z = 0;
                        pP_ptr->Free.bomb.V0_y = 0;
                        pP_ptr->Free.bomb.G = 0;
                        pP_ptr->Free.bomb.Gxz = 0;
                        pP_ptr->Poly_rgb.w = 0x101040;
                        pP_ptr = pEm->pSin_parts_ptr;
                        Sv.x = 0;
                        Sv.y = -600;
                        Sv.z = 0;
                        Esp_call(0x08001000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                        Snd_se_enem(2, pEm);
                        rumble_add_motor1(4, 250, 0);
                    }
                } else if (pEm->anim.b[1] == 27) {
                    if (G.options & OPTION_VIOLENCE_HIGH) {
                        pEm->Free.em10.Etc_flg |= EM10_ETC_HEAD_LAUNCH;
                    }
                    Snd_se_enem(8, pEm);
                    rumble_add_motor1(4, 250, 0);
                }
                if (pEm->anim.b[1] >= 23 && pEm->anim.b[1] <= 41 && (pEm->anim.b[1] & 1)) {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Sv.x = 0;
                    Sv.y = 100;
                    Sv.z = 0;
                    Esp_call(0x1000, pEm->Cdir.y + (Rnd() << 2) - 0x200, &pP_ptr->Workm, &Sv);
                }
                if (Flg & EM10_TYPE_CRAWLER) {
                    break;
                }
            }
            if (pEm->anim.b[1] == 7) {
                pEm->Routine_2 = 7;
            }
            break;
        case 6:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            pEm->Life = -1;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            break;
        case 7:
            Spd_get(pEm, Kan, Seq, 0);
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 = 8;
        case 8:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            pEm->Spd.v.x -= 30;
            Add_speedXZ(pEm, 0);
            if (((Rnd() >> (Rnd() & 3)) & 0xF) != 2 && pEm->anim.b[1] == 22) {
                *(s32 *)&pEm->Routine_0 = 0x1050000;
                pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 16;
                pEm->Timer2 = 1;
                pEm->Routine_2 = 1;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_KNOCKED;
                pEm->anim.w = ((pEm->Timer2 * 10 + 10) << 16) + 0x2000A00;
                pEm->Free.em10.Dm_r0 = 0;
                pEm->Timer3 = 0;
                pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
                pEm->Damage_cnt |= DAMAGE_NO_HIT;
                pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
                pEm->Type |= EM_TYPE_AIM_LAST;
                pEm->Free.em10.Etc_flg |= EM10_ETC_DOWN | EM10_ETC_NECK_AHEAD;
                Snd_se_enem((Rnd() & 1) ? 12 : 13, pEm);
                pEm->Timer0 = 1;
                break;
            }
            if (pEm->anim.b[1] >= 7 && pEm->anim.b[1] <= 24 && pEm->At_em_no != 0xFF) {
                pT = G.pEnemy[pEm->At_em_no];
                if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & EM10_TYPE_CRAWLER) && pT->Damage_cnt == 0 &&
                    !(pT->Free.em10.Etc_flg & EM10_ETC_KNOCKED) && !(pT->Type & EM_TYPE_AIM_LAST)) {
                    *(s32 *)&pT->Routine_0 = 0x1090000;
                    pT->Timer3 = Cdir_ck(pEm, pT);
                    Snd_se_enem(4, pEm);
                }
            }
            break;
        case 9:
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            break;
    }
}

/* Before Em10_mv04: grabs the player (routine 1) within 1300 on the same floor, on a side where it still has an
   arm. */
void Em10_mv04_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100);
    if (LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && pEm->nFloor == G.Player.nFloor) {
        if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_9) && !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y + 0x100,
            0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        }
        if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_12) && !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y - 0x100,
            0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        }
    }
}

/* Crawls to Dest_x/z, turning only in the part of the animation that moves it. */
void Em10_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x5000F00;
            pEm->Routine_2 = 1;
            pEm->Timer0 = (Rnd() & 7) + 7;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->anim.b[1] = Rnd() & 0xF;
            Spd_get(pEm, Kan, Seq, 0);
        case 1:
            if (pEm->Spd.v.x > 20) {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x18);
                if (--pEm->Timer0 == -1) {
                    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x18);
                    pEm->Timer0 = (Rnd() & 7) + 7;
                }
            }
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            break;
    }
}

void Em10_mv05_br(ENEMY_WORK *pEm) {
}

void Em10_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

void Em10_mv06_br(ENEMY_WORK *pEm) {
}

/* Falls on its front or back (Timer2), the hit box shrinking with it, lies for a time out of Em10_mv06_timer, gets
   up and walks (Em10_mv01). */
void Em10_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv06_mot[3][2] = { { 1, 2 }, { 0x17, 0x16 }, { 8, 9 } };
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    u16 Em10_mv06_timer[16] = { 0x5A, 0x1E, 0xAA, 0xA0, 0xA, 0x28, 0x64, 0x32,
                                0x6E, 0x14, 0x23, 0x46, 0x1E, 0xB4, 0x1E, 0x3C };

    switch (pEm->Routine_2) {
        case 0:
            pEm->Timer2 = Rnd() & 1;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            if (pEm->Timer2 != 0) {
                pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            }
            pEm->anim.w = (Em10_mv06_mot[0][pEm->Timer2] << 24) + ((pEm->Timer2 * 5 + 10) << 16) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Free.em10.Dm_r0 = 0;
            pEm->Timer3 = 0;
            pEm->Free.em10.Etc_flg |= EM10_ETC_DOWN | EM10_ETC_NECK_AHEAD;
            pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Type |= EM_TYPE_AIM_LAST;
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 12 : 13, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            pEm->Timer0 = 0;
            pEm->Spd.v.x = 11;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->Atd[0].At_w > 20) {
                pEm->Atd[0].At_w -= 10;
                pEm->Atd[0].At_d -= 10;
                if (pEm->Atd[0].W > 200) {
                    pEm->Atd[0].W -= 10;
                    pEm->Atd[0].D -= 10;
                }
            }
            if (pEm->anim.b[2] == 0 || pEm->Timer0 != 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
        case 2:
            pEm->Routine_2 = 3;
            pEm->anim.w = (Em10_mv06_mot[1][pEm->Timer2] << 24) + 0xF00;
            pEm->Timer1 = Em10_mv06_timer[(Rnd() >> (Rnd() & 3)) & 0xF] +
                        (Rnd() & 0xF);
            pEm->Atd[0].W = 200;
            pEm->Atd[0].D = 200;
            pEm->Atd[0].Ofs_y = -350;
            pEm->Atd[0].At_h = 350;
            pEm->Atd[0].At_w = 0;
            pEm->Atd[0].At_d = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Spd.v.x = Rnd() & 3;
            if (pEm->Type & EM10_TYPE_ON_FIRE) {
                pEm->Spd.v.x = 0;
                pEm->Timer1 = Em10_mv06_timer[(Rnd() >> (Rnd() & 3)) & 0xF] >> 1;
            }
        case 3:
            if (pEm->Spd.v.x == 0) {
                pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            }
            if (--pEm->Timer1 == -1) {
                pEm->Routine_2 = 6;
            }
            break;
        case 4:
            pEm->Timer0 = (Rnd() & 0xF) + 3;
            pEm->Routine_2 = 5;
        case 5:
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 3;
            }
            if (--pEm->Timer1 == -1) {
                pEm->Routine_2 = 6;
            }
            break;
        case 6:
            pEm->anim.w = (Em10_mv06_mot[2][pEm->Timer2] << 24) + 0xF00;
            pEm->Routine_2 = 7;
            pEm->Free.em10.Etc_flg |= EM10_ETC_GETTING_UP;
            pEm->Free.em10.Mot_dm = 1;
            if (pEm->Free.em10.Etc_flg & EM10_ETC_ON_BACK) {
                pEm->Free.em10.Mot_dm = 0;
            }
            if (pEm->Timer3 == 1) {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x1F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            if (pEm->Free.em10.Dam_s == 0 && !(Rnd() & 3)) {
                Snd_se_enem(11, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            pEm->Spd.v.x = 11;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_NECK_AHEAD;
        case 7:
            if (pEm->Atd[0].At_w < 500) {
                pEm->Atd[0].At_w += 10;
                pEm->Atd[0].At_d += 10;
                if (pEm->Atd[0].W < 500) {
                    pEm->Atd[0].W += 10;
                    pEm->Atd[0].D += 10;
                }
            }
            if (pEm->Atd[0].Ofs_y > -1500) {
                pEm->Atd[0].Ofs_y -= 10;
                pEm->Atd[0].At_h += 10;
            }
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_GETTING_UP;
                pEm->Routine_2 = 8;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_DOWN;
            }
            if (pEm->anim.b[1] == 0x37) {
                pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            }
            break;
        case 8:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            pEm->Type &= ~EM_TYPE_AIM_LAST;
            pEm->Free.em10.Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GETTING_UP);
            break;
    }
}

void Em10_mv07_br(ENEMY_WORK *pEm) {
}

/* Lies on the floor until EM_TYPE_NO_TARGET is cleared, then gets up. */
void Em10_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x17000000;
            if (pEm->Free.em10.Etc_flg & EM10_ETC_ON_BACK) {
                pEm->anim.w = 0x16000000;
            }
            Joint_move(pEm, Kan, Seq, 0x100);
            pEm->Routine_2 = 1;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Neck_flg |= NECK_OFF;
        case 1:
            if (!(pEm->Type & EM_TYPE_NO_TARGET)) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pEm->anim.w = ((Rnd() & 0xF) << 16) + 0x8000F00;
            if (pEm->Free.em10.Etc_flg & EM10_ETC_ON_BACK) {
                pEm->anim.w = ((Rnd() & 0xF) << 16) + 0x9000F00;
            }
            pEm->Routine_2 = 3;
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 12 : (Rnd() & 1) ? 11 : 10, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
        case 3:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 4:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            pEm->Neck_flg &= ~NECK_OFF;
            break;
    }
}

void Em10_mv08_br(ENEMY_WORK *pEm) {
}

void Em10_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x18000F00;
            pEm->Routine_2 = 1;
            Set_base_pos((ENEMY_WORK *)&G.Player, Kan, Seq, 0);
            Snd_se_enem((Rnd() & 1) ? 10 : 11, pEm);
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1080000;
            pEm->Type |= EM_TYPE_NO_TARGET;
            break;
    }
}

/* Before Em10_mv09: grabs the player (routine 1) when it sees them ahead within 1300 on the same floor. */
void Em10_mv09_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200) == 0 &&
        LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && (pEm->Status_flg & EM_ST_SEES_PLAYER) &&
        pEm->nFloor == G.Player.nFloor) {
        *(s32 *)&pEm->Routine_0 = 0x1010000;
        G.Player.Damage_cnt |= DAMAGE_NO_HIT;
    }
}

/* Lies still; only Em10_mv09_br ends it. */
void Em10_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x17000000;
    }
}

void Em10_mv0a_br(ENEMY_WORK *pEm) {
}

void Em10_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv0a_mot[8] = { 0x12, 0x13, 0x14, 0x12, 0x13, 0x14, 0x12, 0x13 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.w = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x700;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = 200;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x13D0, Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
            if (!(pEm->Type & EM_TYPE_NO_TARGET)) {
                pEm->Routine_2 = 3;
            }
            break;
        case 2:
            pEm->anim.w = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x30000;
            pEm->Routine_2 = 1;
            break;
        case 3:
            pEm->Routine_2 = 4;
            pEm->anim.w = 0x15000F00;
            pEm->Free.em10.Mot_dm = 2;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Free.em10.Etc_flg |= EM10_ETC_GETTING_UP;
            if (pEm->Free.em10.Dam_s == 0) {
                if (!(Rnd() & 1)) {
                    if (Rnd() & 1) {
                        Snd_se_enem(11, pEm);
                    } else if (Rnd() & 1) {
                        Snd_se_enem(10, pEm);
                    }
                }
                pEm->Free.em10.Dam_s = 150;
            }
        case 4:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_2 = 5;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_GETTING_UP;
            }
            break;
        case 5:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_GETTING_UP;
            break;
        case 6:
            pEm->Routine_2 = 7;
            pEm->anim.w = ((Rnd() & 7) << 16) + 0x15000F00;
        case 7:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100 | LATE_BACKWARD);
            break;
        case 8:
            pEm->Routine_2 = 0;
            break;
    }
}

void Em10_mv0b_br(ENEMY_WORK *pEm) {
}

/* Knocked away when the player throws another one off, forward or, with Timer3 1, backward. Slides to a stop, then
   falls (Em10_mv06) seven times in eight or walks on. */
void Em10_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv0b_mot[2][2] = { { 3, 3 }, { 4, 0xD } };
    u8 Em10_mv06_mot[3][2] = { { 1, 2 }, { 0x17, 0x16 }, { 8, 9 } };

    switch (pEm->Routine_2) {
        case 0:
            pEm->Timer2 = Rnd() & 1;
            pEm->anim.w = (Em10_mv0b_mot[pEm->Timer3][pEm->Timer2] << 24) + ((Rnd() & 3) << 16);
            if (pEm->Timer3 != 0 && pEm->Timer2 != 0) {
                pEm->anim.b[1] = (Rnd() & 3) + 20;
            }
            pEm->Routine_2 = 1;
            pEm->Spd.v.x = 400;
            pEm->Spd.v.z = 0;
            pEm->Timer1 = 0;
            pEm->Timer0 = pEm->Timer3 * 0x800;
            pEm->Free.em10.Etc_flg = (pEm->Free.em10.Etc_flg & ~EM10_ETC_GETTING_UP) | EM10_ETC_KNOCKED;
            if (pEm->Free.em10.Dam_s == 0 && (Rnd() & 1)) {
                Snd_se_enem(12, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
        case 1:
            Add_speedXZ(pEm, pEm->Timer0);
            pEm->Spd.v.x -= 30;
            if (pEm->Spd.v.x < 0) {
                pEm->Spd.v.x = 0;
                pEm->Timer1++;
            }
            if (pEm->Timer1 == 1 && ((Rnd() >> (Rnd() & 3)) & 7)) {
                *(s32 *)&pEm->Routine_0 = 0x1050000;
                pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 16;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_KNOCKED;
                pEm->Timer2 = pEm->Timer3;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
                if (pEm->Timer2 != 0) {
                    pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
                }
                pEm->anim.w = (Em10_mv06_mot[0][pEm->Timer2] << 24) + ((pEm->Timer2 * 5 + 10) << 16) + 0xF00;
                pEm->Routine_2 = 1;
                pEm->Free.em10.Dm_r0 = 0;
                pEm->Timer3 = 0;
                pEm->Free.em10.Etc_flg |= EM10_ETC_DOWN | EM10_ETC_NECK_AHEAD;
                pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
                pEm->Damage_cnt |= DAMAGE_NO_HIT;
                pEm->Type |= EM_TYPE_AIM_LAST;
                if (pEm->Free.em10.Dam_s == 0) {
                    Snd_se_enem((Rnd() & 1) ? 12 : 13, pEm);
                    pEm->Free.em10.Dam_s = 150;
                }
                pEm->Timer0 = 0;
                break;
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_KNOCKED;
            break;
    }
}

void Em10_mv0c_br(ENEMY_WORK *pEm) {
}

/* Turns to the way Sce_free0 gives and plays the room's own animations there for 60 frames or more; EM10_SCE1_BLOW
   in Sce_free1 tells the room of each blow. */
void Em10_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv0c_mot[3] = { 0, 2, 4 };
    s16 Dir;

    pEm->Sce_free1 |= EM10_SCE1_BEATING;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + ((Rnd() & 3) << 16) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Timer2 = 0;
            if (pEm->Sce_free0 & EM10_SCE_BEAT_WALL_2) {
                pEm->Timer2 = (Rnd() & 1) + 1;
            }
        case 1:
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            Dir = Goto01_ck(pEm, pEm->Sce_free0 & EM10_SCE_DIR_MASK, 0x20);
            pEm->Cdir.y += Dir;
            if (Dir == 0) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pEm->anim.w = ((Em10_mv0c_mot[pEm->Timer2] + (Rnd() & 1)) << 24) +
                          ((Rnd() & 7) << 16) + 0xF00;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0x7F) + 60;
        case 3:
            if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x100)) {
                pEm->anim.w = ((Em10_mv0c_mot[pEm->Timer2] + (Rnd() & 1)) << 24) +
                              ((Rnd() & 7) << 16) + 0xF00;
            }
            pEm->Sce_free1 &= ~EM10_SCE1_BLOW;
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                pEm->Sce_free1 |= EM10_SCE1_BLOW;
            }
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 4;
            }
            break;
        case 4:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            break;
    }
}

void Em10_mv0d_br(ENEMY_WORK *pEm) {
}

/* Throws itself forward. From frame 18 on it catches a player ahead within 1800 and bites them as a crawler;
   otherwise it lies on the floor (Em10_mv06, step 2). */
void Em10_mv0d(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0xA000F00;
            pEm->Routine_2 = 1;
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x80);
            pEm->Timer0 = 0;
            pEm->Free.em10.Dm_r0 = 0;
            pEm->Timer3 = 0;
            pEm->Free.em10.Etc_flg = (pEm->Free.em10.Etc_flg & ~EM10_ETC_ON_BACK) | EM10_ETC_DOWN;
            pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Type |= EM_TYPE_AIM_LAST;
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 10 : 11, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
        case 1:
            if (++pEm->Timer0 & 1) {
                Spd_get(pEm, Kan, Seq, 0);
            } else {
                pEm->Spd.v.x >>= 2;
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            if (pEm->anim.b[1] >= 18) {
                if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100) == 0 &&
                    pEm->L_pl < 1800 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) &&
                    pEm->nFloor == G.Player.nFloor) {
                    *(s32 *)&pEm->Routine_0 = 0x1010000;
                    pEm->Type = (pEm->Type & ~EM_TYPE_KIND_MASK) | EM10_TYPE_CRAWL_WAITS;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                }
            } else {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1050200;
            pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 16;
            pEm->Timer2 = 0;
            break;
    }
}

/* In the first frames of the step forward of Em10_mv0e: grabs the player (routine 3) within 1300 on the same floor,
   on a side where it still has an arm. */
void Em10_mv0e_br(ENEMY_WORK *pEm) {
    u32 LL = pEm->L_pl;

    if (pEm->Routine_2 == 3 && LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) &&
        pEm->anim.b[1] <= 10 && pEm->nFloor == G.Player.nFloor && G.Player.Id != 15) {
        if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_9) && !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y + 0x100,
            0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1030000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        }
        if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_12) && !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y - 0x100,
            0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1030000;
            G.Player.Damage_cnt |= DAMAGE_NO_HIT;
        }
    }
}

/* Turns round to the player, then takes one step at them and walks on (Em10_mv01). */
void Em10_mv0e(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x19000700;
            pEm->Routine_2 = 1;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            pEm->Timer0 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0xBE);
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(10, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            pEm->Spd.v.x = 11;
        case 1:
            if (!Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x140)) {
                pEm->Timer0 = 0;
                pEm->Routine_2 = 2;
            }
            pEm->Cdir.y += pEm->Timer0;
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pEm->anim.w = 0x1B000700;
            pEm->Routine_2 = 3;
        case 3:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
            }
            Add_speedXZ(pEm, 0);
            if (pEm->anim.b[1] == 25) {
                *(s32 *)&pEm->Routine_0 = 0x1010000;
            }
            break;
    }
}

void Em10_mv0f_br(ENEMY_WORK *pEm) {
}

/* Sets the object up anew: life, hit box, and every part back to its start; Id 31 picks its texture row by
   Model_type. Tex is unset when Model_type has a top bit and no low ones: the game passes it on anyway. */
void Em10_mv0f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    u8 Em10_walk_no[8] = { 0, 2, 0, 2, 0, 2, 0, 2 };
    PARTS_W *pP_ptr;
    u32 i;
    u32 Tex;
    s16 Cnt;

    *(s32 *)&pEm->Routine_0 = 0x1000000;
    obj_link_parts(pEm, pEm->pKan_t_ptr);
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Life = Em10_life[Rnd() & 0xF];
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;
    pEm->Free.em10.Walk_no = Em10_walk_no[Rnd() & 7];
    pEm->Free.em10.Etc_flg = 0;
    pEm->Free.em10.Kahan_r0 = 0;
    pEm->Free.em10.Dm_r0 = 0;
    Cnt = Rnd() & 0xF;
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;
    pEm->Free.em10.Hanare_cnt = 0;
    pEm->Free.em10.Die_r0 = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Be_flg = EM_BE_ACTIVE | EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    pEm->Free.em10.Dm_cnt = Cnt + 16;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].At_h = 1500;
    if (pEm->Id == 19) {
        pEm->Parts0_pos_y = 0xE66;
    }
    if (pEm->Id == 30) {
        pEm->Parts0_pos_y = 0xE66;
    }
    pEm->anim.w = 0x1000000;
    Joint_move(pEm, Kan, Seq, 0x100);
    if ((pEm->Type & EM_TYPE_KIND_MASK) == EM10_TYPE_COMES) {
        *(s32 *)&pEm->Routine_0 = 0x1010000;
    }
    if (pEm->Id == 31) {
        if (!(pEm->Model_type & (MODEL_TYPE_SHARES_SUB | 0x40))) {
            Tex = Rnd() % 3;
        }
        if (pEm->Model_type & MODEL_TYPE_TEX_MASK) {
            Tex = (pEm->Model_type & MODEL_TYPE_TEX_MASK) - 1;
        }
        pP_ptr = pEm->pSin_parts_ptr;
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[1];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[2];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[4];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[5];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[6];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[7];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[9];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[10];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[12];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[13];
        part_select_tex_row(pEm, pP_ptr, Tex);
        pP_ptr = &pEm->pSin_parts_ptr[16];
        part_select_tex_row(pEm, pP_ptr, Tex);
    }
    pP_ptr = pEm->pSin_parts_ptr;
    i = pEm->Parts_num;
    do {
        pP_ptr->Workm = gIdentityMatrix;
        pP_ptr->M.m = gIdentityRotation;
        pP_ptr->Attribute = 0;
        *(s32 *)&pP_ptr->Cdir = 0;
        pP_ptr->Cdir.z = 0;
        pP_ptr->Be_flg = PARTS_BE_ACTIVE;
        pP_ptr->Poly_rgb.w = 0x808080;
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.Add_dir_y = 0;
        pP_ptr->Free.neck.Add_dir_z = 0;
        pP_ptr->Free.neck.L_rot_y = 0;
        pP_ptr->Free.neck.L_rot_z = 0;
        pP_ptr++;
    } while (--i != 0);
    pEm->pSin_parts_ptr[15].Be_flg = 0;
    pEm->pSin_parts_ptr[16].Be_flg = 0;
}

void Em10_mv10_br(ENEMY_WORK *pEm) {
}

/* Move: spits from the head at frame 10, then waits out a cooldown */
void Em10_mv10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x11000F00;
            pEm->Routine_2 = 1;
            pEm->Spd.v.x = 11;
        case 1:
            if (pEm->anim.b[1] == 10) {
                Esp_call(0xA001000, pEm->Cdir.y, &pEm->pSin_parts_ptr[8].Workm, 0);
                Snd_se_enem(5, pEm);
            }
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1000000;
                pEm->Free.em10.cooldown = 60;
            }
            break;
    }
}

void Em10_mv11_br(ENEMY_WORK *pEm) {
}

/* Holds the first frame of the room's animation 0 until the script sets EM10_SCE_START in Sce_free0, plays it
   through, then gets up (Em10_mv06, step 6). */
void Em10_mv11(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0;
            Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x100);
            if (pEm->Sce_free0 & EM10_SCE_START) {
                pEm->Routine_2 = 1;
                pEm->anim.w = 0;
            }
            break;
        case 1:
            Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0);
            if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1050600;
                pEm->Timer3 = 0;
                pEm->Timer2 = 0;
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                pEm->Type &= ~EM_TYPE_NO_TARGET;
                pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Dispatches on Type and Etc_flg: Em10_haidm's handler for a crawler (EM10_TYPE_CRAWLER), Em10_dm07, routine
   0x1050000 when Dm_cnt has run down, routine 0x1050600, or Em10_dm's handler by Routine_1 and Damage_no. */
void Em10_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;
    s32 limit;

    if (G.Player.Routine_0 == 5 && G.Player.pEnemy_ptr == pEm) {
        G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
        G.Player.Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
        *(s32 *)&G.Player.Routine_0 = 0x1000000;
        G.Player.Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
    }
    if (pEm->Type & EM10_TYPE_CRAWLER) {
        Em10_haidm[pEm->Routine_1 - 1](pEm, Kan, Seq);
    } else if (pEm->Free.em10.Etc_flg & EM10_ETC_GETTING_UP) {
        Em10_dm07(pEm, Kan, Seq);
    } else {
        limit = 0;
        if ((pEm->Type & EM10_TYPE_FALLS_SOON) && pEm->Routine_1 != 1) {
            limit = 23;
        }
        if (pEm->Routine_2 == 0 && pEm->Free.em10.Dm_cnt <= limit) {
            if (pEm->Free.em10.Dm_r0 == 1 || pEm->Routine_1 == 1) {
                pEm->Free.em10.Dm_r0 = 1;
                *(s32 *)&pEm->Routine_0 = 0x1050000;
                pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 16;
                if (pEm->Damage_no % 3 == 0) {
                    pP_ptr = &pEm->pSin_parts_ptr[1];
                    Sv.x = 0;
                    Sv.y = 800;
                    Sv.z = 0;
                    Esp_call(0x17D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                } else {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Sv.x = pP_ptr->M.t.x;
                    Sv.y = pP_ptr->M.t.y + 500;
                    Sv.z = pP_ptr->M.t.z;
                    pP_ptr = pEm->pSin_parts_ptr;
                    Esp_call(0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                }
                return;
            }
            pEm->Free.em10.Dm_r0 = 1;
        }
        if (pEm->Free.em10.Etc_flg & EM10_ETC_DOWN) {
            pEm->Timer3 = 1;
            *(s32 *)&pEm->Routine_0 = 0x1050600;
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
                pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
            }
            if (pEm->Routine_1 == 11) {
                Em10_Ryudm(pEm);
            }
            if (pEm->Routine_1 == 9 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Tudm(pEm);
            }
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
            if (pEm->Routine_1 == 16) {
                if (!(pEm->Type & EM10_TYPE_ON_FIRE) && pEm->Free.em10.Fire_c >= 9) {
                    Em10_Firedm(pEm);
                    pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
                }
                pEm->Free.em10.Fire_c++;
            }
        } else {
            if (!(pEm->Free.em10.Etc_flg & (EM10_ETC_NO_ARM_9 | EM10_ETC_NO_ARM_12)) && pEm->D_life_c < 0 &&
                (pEm->Damage_flg & (DAMAGE_FLG_SIDE_PART9 | DAMAGE_FLG_SIDE_PART12))) {
                Snd_se_enem(9, pEm);
                if (pEm->Damage_flg & DAMAGE_FLG_SIDE_PART12) {
                    pP_ptr = &pEm->pSin_parts_ptr[12];
                    pEm->Free.em10.Etc_flg |= EM10_ETC_NO_ARM_12;
                } else {
                    pP_ptr = &pEm->pSin_parts_ptr[9];
                    pEm->Free.em10.Etc_flg |= EM10_ETC_NO_ARM_9;
                }
                if ((Rnd() & 1) && pEm->Id != 0x1E) {
                    pO_ptr = &pEm->pSin_parts_ptr[15];
                    pP_ptr->block.model = pO_ptr->block.model;
                    pP_ptr->block.pTmd2 = pO_ptr->block.pTmd2;
                    pP_ptr->block.pPacket = pO_ptr->block.pPacket;
                    pP_ptr->block.pPacket2 = pO_ptr->block.pPacket2;
                }
                Esp_call(0x1F40, Rnd() << 4, &pP_ptr->Workm, 0);
                pP_ptr++;
                pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_DROPPED : 0;
                pP_ptr->Old.x = pEm->Cdir.y + 0x800;
                pP_ptr->Old.z = 10;
                pP_ptr->Old.y = -200;
                pP_ptr->Timer3 = 0;
                pP_ptr->Timer1 = 50;
                pP_ptr->Old2.x = 0;
                pP_ptr->Old2.y = pEm->Cdir.y;
                pP_ptr->Old2.z = 0x400;
                Esp_call(0x1B58, Rnd() << 4, &pP_ptr->Workm, 0);
            }
            Em10_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
        }
    }
}

/* Hit without falling: the upper body is bent away from the shot and swings back, Dm_cnt goes down by the weapon's
   Em10_dm00_usonum. Then it bites, lunges, turns round or walks on. */
void Em10_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    MATRIX M;
    VECTOR V; // never used
    PARTS_W *pP_ptr;
    u32 LL = pEm->L_pl;
    u8 Cnt;
    s16 Dir;

    if (pEm->Free.em10.Dm_r0 == 1) {
        Em10_dm01(pEm, Kan, Seq);
        return;
    }
    switch (pEm->Routine_2) {
        case 0:
            if (pEm->Free.em10.Walk_no != pEm->anim.b[0]) {
                pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
            }
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(!(Rnd() & 1) ? 12 : 11, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            pEm->Timer3 = 24;
            if (pEm->Routine_1 == 16) {
                if (!(pEm->Type & EM10_TYPE_ON_FIRE) && pEm->Free.em10.Fire_c >= 9) {
                    Em10_Firedm(pEm);
                    pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
                }
                pEm->Timer3 = 2;
                pEm->Free.em10.Fire_c++;
            }
            Cnt = pEm->anim.b[1];
            pEm->anim.b[1] = 0;
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            pEm->anim.b[1] = Cnt;
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Dir = 0;
            pEm->Routine_2 = 1;
            pEm->Timer1 = 1;
            pEm->Timer0 = 0;
            pEm->Free.em10.Dm_cnt -= Em10_dm00_usonum[pEm->Routine_1 - 1];
            if (!(pEm->Type & EM10_TYPE_FALLS_SOON) && pEm->Free.em10.Dm_cnt <= 0 && pEm->Life > 80) {
                pEm->Free.em10.Dm_cnt = (Rnd() & 0xF) + 16;
            }
            if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
                pEm->Timer1 = -1;
                Dir = 0x800;
            }
            if (pEm->Routine_1 != 16) {
                if (pEm->Damage_no % 3 != 0) {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Sv.x = pP_ptr->M.t.x - pEm->Timer1 * 100;
                    Sv.y = pP_ptr->M.t.y + 300;
                    Sv.z = pP_ptr->M.t.z;
                    pP_ptr = pEm->pSin_parts_ptr;
                    Esp_call(0x17D0, pEm->Cdir.y - Dir, &pP_ptr->Workm, &Sv);
                } else {
                    pP_ptr = &pEm->pSin_parts_ptr[1];
                    Sv.x = 0;
                    Sv.y = 800;
                    Sv.z = 0;
                    Esp_call(0x17D0, pEm->Cdir.y - Dir, &pP_ptr->Workm, &Sv);
                }
            }
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
        case 1:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            pEm->Spd.v.x >>= 1;
            pEm->Spd.v.z >>= 1;
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = -(pEm->Timer0 * pEm->Timer3 * 8) * pEm->Timer1;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix(&pP_ptr->M, &M);
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = pEm->Timer0 * pEm->Timer3 * 8 * pEm->Timer1;
            pP_ptr++;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix2(&M, &pP_ptr->M);
            if (pEm->Timer0++ >= 3) {
                pEm->Routine_2 = 2;
                pEm->Timer0 = 16;
                if (pEm->Routine_1 == 14) {
                    Em10_Spdm(pEm);
                }
            }
            break;
        case 2:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = -(pEm->Timer0 * pEm->Timer3) * pEm->Timer1;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix(&pP_ptr->M, &M);
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = pEm->Timer0 * pEm->Timer3 * pEm->Timer1;
            pP_ptr++;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix2(&M, &pP_ptr->M);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 3;
            }
            if (LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && pEm->nFloor == G.Player.nFloor &&
                !(G.pEnemy[1]->Be_flg & EM_BE_ACTIVE)) {
                if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_9) &&
                    !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y + 0x100, 0x120)) {
                    *(s32 *)&pEm->Routine_0 = 0x1030000;
                }
                if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_12) &&
                    !Dir_pos_ck(&pEm->M.t, &G.Player.M.t, pEm->Cdir.y - 0x100, 0x120)) {
                    *(s32 *)&pEm->Routine_0 = 0x1030000;
                }
            }
            break;
        case 3:
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
            if (!Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200) && pEm->L_pl < 4000 &&
                !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && (Rnd() & 0xF) == 0) {
                *(s32 *)&pEm->Routine_0 = 0x10B0000;
                return;
            }
            if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) && Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x10C0000;
                return;
            }
            if (Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x1020000;
                return;
            }
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            if (pEm->Free.em10.Walk_no != pEm->anim.b[0]) {
                return;
            }
            *(s32 *)&pEm->Routine_0 = 0x1010100;
            pEm->Timer3 = (Rnd() & 0xF) << 1;
            pEm->Timer0 = 30;
            pEm->Timer2 = (Rnd() & 0x1F) + 30;
            pEm->Timer1 = Rnd() + 300;
            break;
    }
    if (pEm->Free.em10.Walk_no == pEm->anim.b[0]) {
        Add_speedXZ(pEm, 0);
    }
}

/* Damage: knocked back. Blood by Damage_no % 3; acid (Routine_1 11) eats an arm, parts n * 3 + 10 and the next
   (EM10_ETC_NO_ARM_9 or _12). Then picks the next routine from L_pl and Goto00_ck. */
void Em10_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Spd[2] = { -450, 0 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    s16 Dir;
    s32 n;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Timer1 = 10;
            pEm->Routine_2 = 1;
            pEm->anim.w = ((4 - ((pEm->Damage_flg & DAMAGE_FLG_BEHIND) >> 5)) << 24) + 0x300;
            pEm->Spd.v.x = Spd[(pEm->Damage_flg >> 5) & 1];
            pEm->Spd.v.z = 0;
            Add_speedXZ(pEm, 0);
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 12 : 13, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            Dir = 0;
            pEm->Timer2 = 1;
            if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
                Dir = 0x800;
                pEm->Timer2 = -1;
            }
            if (pEm->Damage_no % 3 != 0) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = pP_ptr->M.t.x - pEm->Timer2 * 100;
                Sv.y = pP_ptr->M.t.y + 300;
                Sv.z = pP_ptr->M.t.z;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(0x17D0, pEm->Cdir.y - Dir, &pP_ptr->Workm, &Sv);
            } else {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.x = 0;
                Sv.y = 800;
                Sv.z = 0;
                Esp_call(0x17D0, pEm->Cdir.y - Dir, &pP_ptr->Workm, &Sv);
                pEm->Timer2 = 0;
            }
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
                pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
            }
            if (pEm->Routine_1 == 11) {
                if (!(pEm->Free.em10.Etc_flg & EM10_ETC_ACID) && !(Rnd() & 1)) {
                    n = (Rnd() >> (Rnd() & 3)) & 1;
                    pEm->Free.em10.Etc_flg |= EM10_ETC_NO_ARM_9;
                    if (n != 0) {
                        pEm->Free.em10.Etc_flg = (pEm->Free.em10.Etc_flg & ~EM10_ETC_NO_ARM_9) | EM10_ETC_NO_ARM_12;
                    }
                    pP_ptr = &pEm->pSin_parts_ptr[n * 3 + 10];
                    pP_ptr->Be_flg |= PARTS_BE_MELT;
                    pP_ptr->Free.ryu.Gt3_y = 0;
                    pP_ptr->Free.ryu.Gt4_y = 0;
                    pP_ptr->Free.ryu.R_timer = RYU_DROPS | 50;
                    pP_ptr->Free.ryu.Gt3_gy = 5;
                    pP_ptr->Free.ryu.Gt4_gy = 5;
                    pP_ptr->Poly_rgb.w = 0x304040;
                    Esp_call(0x40F0BB8, pEm->Cdir.y, &pP_ptr->Workm, 0);
                    pP_ptr++;
                    pP_ptr->Be_flg |= PARTS_BE_MELT;
                    pP_ptr->Free.ryu.Gt3_y = 0;
                    pP_ptr->Free.ryu.Gt4_y = 0;
                    pP_ptr->Free.ryu.R_timer = RYU_DROPS | 50;
                    pP_ptr->Free.ryu.Gt3_gy = 5;
                    pP_ptr->Free.ryu.Gt4_gy = 5;
                    pP_ptr->Poly_rgb.w = 0x304040;
                    Esp_call(0x40F07D0, pEm->Cdir.y, &pP_ptr->Workm, 0);
                }
                Em10_Ryudm(pEm);
            }
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0);
            if (pEm->Timer1 != 0 && pEm->Timer2 != 0) {
                if (!(pEm->Timer1 & 1)) {
                    pP_ptr = pEm->pSin_parts_ptr;
                    if (pEm->Free.em10.Dm_r0 == 0) {
                        Esp_call(0x1F40, pEm->Cdir.y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd.v);
                    } else {
                        pEm->Spd.v.y -= 500;
                        Esp_call(0x13E8, pEm->Cdir.y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd.v);
                    }
                }
                pEm->Timer1--;
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            if (pEm->Free.em10.Dm_cnt <= 0) {
                pEm->Free.em10.Dm_cnt = (Rnd() & 0x10) + 15;
                pEm->Free.em10.Dm_r0 = 0;
            }
            if (!Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200) && pEm->L_pl < 4000 &&
                !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && (Rnd() & 3) == 0) {
                *(s32 *)&pEm->Routine_0 = 0x10B0000;
            } else {
                if (pEm->L_pl < 3000 &&
                    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x384) && Rnd() & 1) {
                    *(s32 *)&pEm->Routine_0 = 0x10C0000;
                } else if (Rnd() & 1) {
                    *(s32 *)&pEm->Routine_0 = 0x1020000;
                }
            }
            break;
    }
}

/* Sets it on fire (EM10_TYPE_ON_FIRE): effect 5 on the body and up to two more parts, and the parts darkened unless
   the flamethrower (Routine_1 16) did it. */
void Em10_Firedm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;
    SVECTOR Sv;

    pEm->Type |= EM10_TYPE_ON_FIRE;
    Sv.x = 0;
    Sv.y = 200;
    Sv.z = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    if (Rnd() & 1) {
        Esp_call(0x5032710, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        if (pEm->pSin_parts_ptr[8].Be_flg & PARTS_BE_ACTIVE) {
            Esp_call(0x5031388, pEm->Cdir.y, &pEm->pSin_parts_ptr[8].Workm, 0);
        }
        if (pEm->pSin_parts_ptr[3].Be_flg & PARTS_BE_ACTIVE) {
            Esp_call(0x50313E8, pEm->Cdir.y, &pEm->pSin_parts_ptr[3].Workm, &Sv);
        }
    } else {
        Esp_call(0x5032710, pEm->Cdir.y, &pP_ptr->Workm, 0);
        if (pEm->pSin_parts_ptr[3].Be_flg & PARTS_BE_ACTIVE) {
            Esp_call(0x5031388, pEm->Cdir.y, &pEm->pSin_parts_ptr[3].Workm, &Sv);
        }
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Sv.y = -200;
        if (pP_ptr->Be_flg & PARTS_BE_ACTIVE) {
            Esp_call(0x50313E8, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
        }
    }
    if (pEm->Routine_1 != 16) {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Poly_rgb.w = 0x404040;
        pEm->pSin_parts_ptr[1].Poly_rgb.w = 0x484848;
        pEm->pSin_parts_ptr[2].Poly_rgb.w = 0x707070;
        pEm->pSin_parts_ptr[5].Poly_rgb.w = 0x707070;
        pEm->pSin_parts_ptr[8].Poly_rgb.w = 0x505050;
        pEm->pSin_parts_ptr[9].Poly_rgb.w = 0x505050;
        pEm->pSin_parts_ptr[10].Poly_rgb.w = 0x484848;
        pEm->pSin_parts_ptr[11].Poly_rgb.w = 0x404040;
        pEm->pSin_parts_ptr[12].Poly_rgb.w = 0x505050;
        pEm->pSin_parts_ptr[13].Poly_rgb.w = 0x404040;
        pEm->pSin_parts_ptr[14].Poly_rgb.w = 0x404040;
    }
}

/* Acid hit: tints the parts and spawns the effect on parts 0, 12 and 3. */
void Em10_Ryudm(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    PARTS_W *pP_ptr;

    pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE | EM10_ETC_ACID;
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Poly_rgb.w = 0x304040;
    pEm->pSin_parts_ptr[1].Poly_rgb.w = 0x304040;
    pEm->pSin_parts_ptr[2].Poly_rgb.w = 0x405050;
    pEm->pSin_parts_ptr[5].Poly_rgb.w = 0x405050;
    pEm->pSin_parts_ptr[8].Poly_rgb.w = 0x304040;
    pEm->pSin_parts_ptr[9].Poly_rgb.w = 0x506060;
    pEm->pSin_parts_ptr[12].Poly_rgb.w = 0x506060;
    Esp_call(0x40F1770, pEm->Cdir.y, &pEm->pSin_parts_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    if (pP_ptr[12].Be_flg & PARTS_BE_ACTIVE) {
        Esp_call(0x40F0FA0, pEm->Cdir.y, &pP_ptr[12].Workm, 0);
    }
    if (pEm->pSin_parts_ptr[3].Be_flg & PARTS_BE_ACTIVE) {
        Esp_call(0x40F0FA0, pEm->Cdir.y, &pEm->pSin_parts_ptr[3].Workm, 0);
    }
}

/* Grenade or rocket hit: the burning effect on parts 0 and 3, and the parts darkened. */
void Em10_Tudm(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    Sv.x = 0;
    Sv.y = 200;
    Sv.z = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(0x5032710, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    if (pEm->pSin_parts_ptr[3].Be_flg & PARTS_BE_ACTIVE) {
        Esp_call(0x50313E8, pEm->Cdir.y, &pEm->pSin_parts_ptr[3].Workm, &Sv);
    }
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Poly_rgb.w = 0x404040;
    pEm->pSin_parts_ptr[1].Poly_rgb.w = 0x484848;
    pEm->pSin_parts_ptr[2].Poly_rgb.w = 0x707070;
    pEm->pSin_parts_ptr[5].Poly_rgb.w = 0x707070;
    pEm->pSin_parts_ptr[9].Poly_rgb.w = 0x505050;
    pEm->pSin_parts_ptr[10].Poly_rgb.w = 0x484848;
    pEm->pSin_parts_ptr[11].Poly_rgb.w = 0x404040;
    pEm->pSin_parts_ptr[12].Poly_rgb.w = 0x505050;
    pEm->pSin_parts_ptr[13].Poly_rgb.w = 0x404040;
    pEm->pSin_parts_ptr[14].Poly_rgb.w = 0x404040;
}

/* The Spark Shot's hit: effect 6 four times at random places on the body, once on parts 9 and 3, and effect 4 on
   the body. */
void Em10_Spdm(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call(((Rnd() << 3) + 0x13E8) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call(((Rnd() << 3) + 0x1000) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call(((Rnd() << 3) + 0x1000) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call(((Rnd() << 3) + 0xC18) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call((Rnd() << 3) | 0x40C1000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[9];
    Esp_call(((Rnd() << 3) + 0xC18) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call(((Rnd() << 3) + 0xC18) | 0x6000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
}

/* Damage: cut in half. (1 in place of one: 19 instructions differ) */
void Em10_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Spd[2] = { -250, 100 };
    SVECTOR Sv; // never used
    MATRIX M;
    MATRIX M1;
    PARTS_W *pP_ptr;
    s32 one = 1;
    u32 i;

    if (pEm->Free.em10.Die_r0 == one) {
        Em10_die04(pEm, Kan, Seq);
        return;
    }
    if (pEm->Free.em10.Die_r0 == 2) {
        Em10_die03(pEm, Kan, Seq);
        return;
    }
    switch (pEm->Routine_2) {
        case 0:
            if (G.Player.Be_flg & EM_BE_AIM_UP) {
                pEm->Free.em10.Die_r0 = 2;
                Em10_die03(pEm, Kan, Seq);
                return;
            }
            if ((s16)pEm->Water != 0 || (G.Status_flg & STATUS_PARTNER) ||
                !(G.options & OPTION_VIOLENCE_HIGH) || ((Rnd() & 3) && pEm->Routine_0 == 3)) {
                pEm->Free.em10.Die_r0 = one;
                Em10_die04(pEm, Kan, Seq);
                return;
            }
            pEm->Routine_2 = 1;
            pEm->Super_vector.x = 0;
            pEm->Super_vector.y = 0;
            pEm->Super_vector.z = 0;
            pEm->Timer0 = 0;
            pEm->Timer3 = 0;
            pEm->anim.w = ((4 - ((pEm->Damage_flg & DAMAGE_FLG_BEHIND) >> 5)) << 24) + 0x300;
            pEm->Spd.v.x = Spd[(pEm->Damage_flg >> 5) & 1];
            pEm->Spd.v.z = 0;
            Add_speedXZ(pEm, 0);
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Free.color.Color1 = 0x40;
            pP_ptr->Free.color.Color2 = 0x101030;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            Esp_call(0x1770, Rnd() << 4, &pP_ptr->Workm, 0);
            Esp_call(((Rnd() + 2000) << 1) | 0x8000000, Rnd() << 4, &pP_ptr->Workm, 0);
            i = (Rnd() & 3) + 2;
            do {
                i--;
                Esp_call((Rnd() + 0xC00) | 0x9020000, Rnd() << 4, &pP_ptr->Workm, 0);
            } while (i != 0);
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 12 : 13, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            Snd_se_enem(9, pEm);
            pEm->Free.em10.Ground = pEm->Ground;
            Em_dead_flg_on(pEm);
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0);
            if (pEm->Routine_2 == 2) {
                pP_ptr = pEm->pSin_parts_ptr;
                RotMatrix(&pEm->Super_vector, &M);
                MulMatrix(&pP_ptr->M, &M);
                pP_ptr++;
                TransposeMatrix(&M, &M1);
                MulMatrix2(&M1, &pP_ptr->M);
            }
            if (pEm->anim.b[1] != 0 && !(pEm->anim.b[1] & 3)) {
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call((Rnd() << 3) + 0x1770, Rnd() << 4, &pP_ptr->Workm, &pEm->Spd.v);
            }
            break;
        case 2:
            pP_ptr = pEm->pSin_parts_ptr;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pP_ptr->Old.y = -200;
            pP_ptr->Cdir.x = 0;
            pP_ptr->Cdir.y = 0;
            pP_ptr->Cdir.z = 0x400;
            pEm->M.t.y = pEm->Free.em10.Ground;
            pEm->Free.em10.Etc_flg |= EM10_ETC_CUT_IN_HALF;
            if (pEm->Routine_0 == 3) {
                pEm->Life = 10;
            }
            pEm->Type = EM10_TYPE_CRAWLER | EM_TYPE_AIM_LAST;
            pEm->Atd[0].At_w = 200;
            pEm->Atd[0].At_d = 200;
            pEm->Atd[0].W = 200;
            pEm->Atd[0].D = 200;
            pEm->Atd[0].Ofs_y = -350;
            pEm->Atd[0].At_h = 350;
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
            pEm->anim.w = 0x5000F00;
            Joint_move(pEm, Kan, Seq, 0x100);
            return;
    }
    if (pEm->Routine_2 < 2) {
        pP_ptr = pEm->pSin_parts_ptr;
        if (pEm->anim.b[1] < 10) {
            pEm->Super_vector.y = 0;
            pEm->Super_vector.x -= pEm->Timer3 * 16;
            pEm->Super_vector.z += pEm->Timer3 * 24;
            pEm->Timer3++;
        }
        if (pEm->anim.b[1] > 10 && pEm->anim.b[1] <= 29) {
            pEm->Super_vector.x += pEm->Timer3 * 8;
            pEm->Super_vector.y -= pEm->Timer0 * 2;
            pEm->Super_vector.z -= pEm->Timer3 * 2;
            pEm->Timer3--;
            pEm->Timer0++;
        }
        if (pEm->anim.b[1] > 30 && pEm->anim.b[1] <= 49) {
            pEm->Super_vector.x -= pEm->Timer3 * 4;
            pEm->Super_vector.y += pEm->Timer0 * 2;
            pEm->Super_vector.z -= pEm->Timer3 * 2;
            pEm->Timer3++;
            pEm->Timer0--;
        }
        RotMatrix(&pEm->Super_vector, &M);
        MulMatrix(&pP_ptr->M, &M);
        pP_ptr++;
        TransposeMatrix(&M, &M1);
        MulMatrix2(&M1, &pP_ptr->M);
    }
    if (pEm->anim.b[1] == 20 && pEm->Routine_2 == 1) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSuper = &pEm->Super_matrix;
        pP_ptr--;
        pEm->Super_matrix = pP_ptr->Workm;
        pEm->Timer1 = 10;
        pEm->Timer2 = 2;
        pEm->Super_matrix.t.x = pEm->M.t.x;
        pEm->Super_matrix.t.z = pEm->M.t.z;
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Esp_call(0x31000, Rnd() << 4, &pP_ptr->Workm, 0);
        Snd_se_enem(9, pEm);
    }
    if (pEm->anim.b[1] >= 20 && pEm->Routine_2 == 1) {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr[1].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        pP_ptr[2].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        pP_ptr[3].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        pP_ptr[4].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        pP_ptr[5].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        pP_ptr[6].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        pP_ptr[7].Be_flg |= PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
        RotMatrix(&pEm->Cdir, &pEm->M);
        CompM(&pEm->M, &pP_ptr->M, &M);
        ((s32 *)&pEm->Super_matrix)[0] = ((s32 *)&M)[0];
        ((s32 *)&pEm->Super_matrix)[1] = ((s32 *)&M)[1];
        ((s32 *)&pEm->Super_matrix)[2] = ((s32 *)&M)[2];
        ((s32 *)&pEm->Super_matrix)[3] = ((s32 *)&M)[3];
        ((s32 *)&pEm->Super_matrix)[4] = ((s32 *)&M)[4];
        pEm->Super_matrix.t.y = pP_ptr->M.t.y + pEm->Free.em10.Ground;
        if (pEm->Timer2 != 0) {
            pEm->M.t.y += pEm->Timer1;
            pEm->Timer1 += 5;
            if (pEm->anim.b[1] >= 35) {
                pEm->Timer1 += 50;
            }
        }
        if (pEm->Free.em10.Ground - (pP_ptr->M.t.y + 200) < pEm->M.t.y && pEm->Timer2 != 0) {
            pEm->Timer1 = -(pEm->Timer1 >> 3);
            pEm->M.t.y = pEm->Free.em10.Ground - (pP_ptr->M.t.y + 300);
            pEm->Timer2--;
            Snd_se_enem(4, pEm);
        }
    }
}

void Em10_dm03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Spd[2] = { -450, 250 };
    SVECTOR Sv; // never used

    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Timer1 = 10;
            pEm->anim.w = ((4 - ((pEm->Damage_flg & DAMAGE_FLG_BEHIND) >> 5)) << 24) + 0x300;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            break;
    }
}

/* Hit by a bow gun bolt: pushed along the bolt's Dir_y until the speed is gone, then walks on. A bolt in part 3 or
   6 is passed on to Em10_dm05 through Damage_no. */
void Em10_dm04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    MATRIX M;
    SVECTOR Rot;
    PARTS_W *pP_ptr;
    s16 Dir;

    switch (pEm->Routine_2) {
        case 0:
            pP_ptr = pEm->pDamage_work;
            pEm->Timer2 = pP_ptr->Free.bow.Hit_no;
            if (pP_ptr->Free.bow.Hit_no == 3 || pP_ptr->Free.bow.Hit_no == 6) {
                pEm->Damage_no = 3;
                break;
            }
            pEm->Timer0 = pP_ptr->Free.bow.Dir_y;
            pP_ptr = pEm->pSin_parts_ptr;
            pEm->Routine_2 = 1;
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
            pP_ptr->Be_flg &= ~PARTS_BE_OWN_WORKM;
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem((Rnd() & 1) ? 12 : 13, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            pEm->Spd.v.x = 300;
            pEm->Timer3 = 50;
            pEm->Spd.v.y = 0;
            pEm->Spd.v.z = 0;
            pEm->Timer1 = 0;
            Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
            pP_ptr = &pEm->pSin_parts_ptr[pEm->Timer2];
            Esp_call((Rnd() << 3) + 0x1770, Dir, &pP_ptr->Workm, 0);
        case 1:
            Rot.x = 0;
            Rot.y = pEm->Timer0;
            Rot.z = 0;
            RotMatrix((SVECTOR *)&Rot, &M);
            ApplyMatrixSV(&M, &pEm->Spd.v, &Rot);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            pEm->M.t.x += Rot.x;
            pEm->M.t.z += Rot.z;
            pEm->Spd.v.x -= pEm->Timer1;
            pEm->Timer1 += pEm->Timer3;
            if (pEm->Spd.v.x < 0) {
                pEm->Routine_2 = 6;
            }
            break;
        case 2:
            pP_ptr = pEm->pSin_parts_ptr;
            pEm->Routine_2 = 3;
            pEm->Timer3 = (Rnd() & 0x3F) + 30;
            pEm->Timer1 = pP_ptr->M.t.y;
            pEm->Timer0 = 0x1000;
        case 3:
            if (--pEm->Timer3 == -1) {
                pEm->Routine_2 = 4;
            }
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            pP_ptr = pEm->pSin_parts_ptr;
            M = pP_ptr->M;
            HMatrix(&gIdentityMatrix, &M, &pP_ptr->M, pEm->Timer0);
            pP_ptr->M.t.y = pEm->Timer1;
            if (pEm->Timer0 > 0x400) {
                pEm->Timer0 -= 0x200;
            }
            break;
        case 4:
            pEm->Routine_2 = 5;
            pEm->Timer3 = 20;
        case 5:
            if (--pEm->Timer3 == -1) {
                pEm->Routine_2 = 6;
            }
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            pP_ptr = pEm->pSin_parts_ptr;
            M = pP_ptr->M;
            HMatrix(&gIdentityMatrix, &M, &pP_ptr->M, pEm->Timer0);
            pP_ptr->M.t.y = pEm->Timer1;
            pEm->Timer0 += 0x99;
            break;
        case 6:
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg &= ~PARTS_BE_OWN_WORKM;
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            if (Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x1020000;
            }
            break;
    }
}

/* Damage: legs shot off. When Timer3 comes up set, part 3 flies off (part 4 goes with it), half the time 5 and 6 too
   (and 7). Then it dies (0x7000000) or goes on as a crawler (EM10_TYPE_CRAWLER). */
void Em10_dm05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Spd[2] = { -450, 250 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x1000F00;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->anim.b[1] = Rnd() & 7;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 = 1;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            if (pEm->Routine_1 != 12) {
                pEm->Timer3 = Rnd() & 1;
                if (pEm->Timer3 != 0) {
                    pP_ptr = &pEm->pSin_parts_ptr[3];
                    pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
                    pP_ptr->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
                    pP_ptr->Free.bomb.Cnt0 = 0;
                    pP_ptr->Free.bomb.V0_z = 0;
                    pP_ptr->Free.bomb.V0_y = -10;
                    pP_ptr->Free.bomb.G = 0;
                    pP_ptr->Free.bomb.Gxz = 0;
                    pP_ptr->Poly_rgb.w = 0x10104F;
                    Esp_kill(5, 3, &pP_ptr->Workm);
                    pEm->pSin_parts_ptr[4].Be_flg = 0;
                    Snd_se_enem(2, pEm);
                    if (Rnd() & 1) {
                        pP_ptr = &pEm->pSin_parts_ptr[5];
                        pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
                        pP_ptr->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
                        pP_ptr->Free.bomb.Cnt0 = 0;
                        pP_ptr->Free.bomb.V0_z = 0;
                        pP_ptr->Free.bomb.V0_y = -10;
                        pP_ptr->Free.bomb.G = 0;
                        pP_ptr->Free.bomb.Gxz = 0;
                        pP_ptr->Poly_rgb.w = 0x10104F;
                        Esp_call(0x1770, 0, &pP_ptr->Workm, 0);
                        Esp_call(0x8001000, Rnd() << 4, &pP_ptr->Workm, 0);
                        Esp_kill(5, 3, &pP_ptr->Workm);
                        pP_ptr = &pEm->pSin_parts_ptr[6];
                        pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
                        pP_ptr->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
                        pP_ptr->Free.bomb.Cnt0 = 0;
                        pP_ptr->Free.bomb.V0_z = 0;
                        pP_ptr->Free.bomb.V0_y = -10;
                        pP_ptr->Free.bomb.G = 0;
                        pP_ptr->Free.bomb.Gxz = 0;
                        pP_ptr->Poly_rgb.w = 0x10104F;
                        Esp_call(0x1770, 0, &pP_ptr->Workm, 0);
                        Esp_kill(5, 3, &pP_ptr->Workm);
                        pEm->pSin_parts_ptr[7].Be_flg = 0;
                    }
                }
                pP_ptr = &pEm->pSin_parts_ptr[3];
                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x1388, 0, &pP_ptr->Workm, &Sv);
                Sv.y = 400;
                Esp_call(0x1770, Rnd() << 2, &pP_ptr->Workm, &Sv);
                Sv.y = 800;
                Esp_call(0xFA0, Rnd() << 4, &pP_ptr->Workm, &Sv);
                Esp_call(0x8001000, Rnd() << 4, &pP_ptr->Workm, 0);
            }
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(12, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            Em_dead_flg_on(pEm);
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            if (pEm->Routine_0 == 3) {
                if (!(Rnd() & 3) && pEm->Timer3 != 0) {
                    *(s32 *)&pEm->Routine_0 = 0x7000000;
                    pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
                    break;
                }
                pEm->Life = 10;
            }
            if ((s16)pEm->Water != 0 || (G.Status_flg & STATUS_PARTNER)) {
                *(s32 *)&pEm->Routine_0 = 0x7000000;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
                break;
            }
            pEm->Atd[0].At_w = 200;
            pEm->Atd[0].At_d = 200;
            pEm->Atd[0].W = 200;
            pEm->Atd[0].D = 200;
            pEm->Atd[0].Ofs_y = -350;
            pEm->Atd[0].At_h = 350;
            pEm->Type = EM10_TYPE_CRAWLER | EM_TYPE_AIM_LAST;
            pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
            if (!(Rnd() & 1)) {
                *(s32 *)&pEm->Routine_0 = 0x1020000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x1000000;
            }
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            break;
    }
}

void Em10_dm06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Spd[2] = { -450, 250 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = ((Rnd() & 7) << 16) + 0x6000300;
            pEm->Routine_2 = 1;
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = 0;
            Esp_call(0x1770, 0, &pP_ptr->Workm, &Sv);
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(12, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
                pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
            }
            if (pEm->Routine_1 == 11) {
                Em10_Ryudm(pEm);
            }
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
            if (pEm->Routine_1 == 16) {
                if (!(pEm->Type & EM10_TYPE_ON_FIRE) && pEm->Free.em10.Fire_c >= 9) {
                    Em10_Firedm(pEm);
                    pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
                }
                pEm->Free.em10.Fire_c++;
            }
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            break;
        case 2:
            pEm->Type = EM10_TYPE_CRAWLER;
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            break;
    }
}

/* Hit while it gets up (EM10_ETC_GETTING_UP): the upper body is bent aside while the animation goes on, then it
   takes up the routine it was in (Next_r) at the next step. */
void Em10_dm07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    MATRIX M;
    MATRIX M1;
    VECTOR V; // never used
    PARTS_W *pP_ptr;

    Sv.x = 0;
    Sv.y = 0;
    Sv.z = 0;
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Timer0 = 0;
            pEm->Timer1 = 1;
            pEm->Timer2 = 0;
            if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
                pEm->Timer1 = -1;
            }
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.y = 300;
            Esp_call(0x17D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            pEm->anim.b[2] = 15;
            if ((pEm->Free.em10.Old_r & 0xFF000000) == 0x1000000) {
                pEm->Free.em10.Next_r = pEm->Free.em10.Old_r;
            }
            if (pEm->Life < 0) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                pEm->Life = 0;
                pEm->Timer2 = 1;
                Esp_call(0x31F40, Rnd() << 4, &pP_ptr->Workm, &Sv);
                pEm->anim.b[2] = 15;
            }
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(12, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE) && pEm->Damage_no < 3) {
                Em10_Firedm(pEm);
                pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
            }
            pEm->Timer3 = 24;
            if (pEm->Routine_1 == 16) {
                if (!(pEm->Type & EM10_TYPE_ON_FIRE) && pEm->Free.em10.Fire_c >= 9) {
                    Em10_Firedm(pEm);
                    pEm->Free.em10.Etc_flg |= EM10_ETC_LOSES_LIFE;
                }
                pEm->Timer3 = 2;
                pEm->Free.em10.Fire_c++;
            }
            if (pEm->Routine_1 == 15 || pEm->Routine_1 == 18) {
                pEm->Timer3 = 2;
            }
            if (pEm->Routine_1 == 11 && pEm->Damage_no < 3) {
                Em10_Ryudm(pEm);
            }
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                *(s32 *)&pEm->Routine_0 = pEm->Free.em10.Next_r;
                pEm->Free.em10.Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GETTING_UP);
                pEm->Atd[0].At_w = 500;
                pEm->Atd[0].At_d = 500;
                pEm->Atd[0].W = 500;
                pEm->Atd[0].D = 500;
                pEm->Atd[0].Ofs_y = -1500;
                pEm->Atd[0].At_h = 1500;
                pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
                pEm->Type &= ~EM_TYPE_AIM_LAST;
                pEm->Routine_2++;
                break;
            }
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.z = -(pEm->Timer0 * pEm->Timer3 * 8) * pEm->Timer1;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix(&pP_ptr->M, &M);
            pP_ptr++;
            TransposeMatrix(&M, &M1);
            MulMatrix2(&M1, &pP_ptr->M);
            if (pEm->Timer0++ >= 3) {
                pEm->Routine_2 = 2;
                pEm->Timer0 = 16;
            }
            break;
        case 2:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                *(s32 *)&pEm->Routine_0 = pEm->Free.em10.Next_r;
                pEm->Free.em10.Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GETTING_UP);
                pEm->Atd[0].At_w = 500;
                pEm->Atd[0].At_d = 500;
                pEm->Atd[0].W = 500;
                pEm->Atd[0].D = 500;
                pEm->Atd[0].Ofs_y = -1500;
                pEm->Atd[0].At_h = 1500;
                pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
                pEm->Type &= ~EM_TYPE_AIM_LAST;
                pEm->Routine_2++;
                break;
            }
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.z = -(pEm->Timer0 * pEm->Timer3) * pEm->Timer1;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix(&pP_ptr->M, &M);
            pP_ptr++;
            TransposeMatrix(&M, &M1);
            MulMatrix2(&M1, &pP_ptr->M);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 3;
            }
            break;
        case 3:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                *(s32 *)&pEm->Routine_0 = pEm->Free.em10.Next_r;
                pEm->Free.em10.Etc_flg &= ~(EM10_ETC_DOWN | EM10_ETC_GETTING_UP);
                pEm->Atd[0].At_w = 500;
                pEm->Atd[0].At_d = 500;
                pEm->Atd[0].W = 500;
                pEm->Atd[0].D = 500;
                pEm->Atd[0].Ofs_y = -1500;
                pEm->Atd[0].At_h = 1500;
                pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
                pEm->Type &= ~EM_TYPE_AIM_LAST;
                pEm->Routine_2++;
            }
            break;
    }
}

/* Damage: flinch. Pushed back and turned a little, then it walks on or lunges at random. */
void Em10_dm08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    u8 Em10_dm08_mot[8] = { 0x1D, 0x1C, 0x1E, 0x1C, 0x1C, 0x1D, 0x1C, 0x1E };

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Em10_dm08_mot[Rnd() & 7] << 24) + 0x700;
            pEm->Routine_2 = 1;
            pEm->Timer0 = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x,
                                     G.Player.M.t.z);
            if (pEm->Damage_no % 3 != 0) {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv.x = 0x100 - (Rnd() << 1);
                Sv.y = 0x138 - (Rnd() << 2);
                Sv.z = 0x100 - (Rnd() << 1);
                Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 3) + 0x1B58), pEm->Timer0, &pP_ptr->Workm, &Sv);
            } else {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.x = 0x7F - Rnd();
                Sv.y = 0x39F - Rnd();
                Sv.z = 0x7F - Rnd();
                Esp_call(((Rnd() & 1) << 16) | ((Rnd() << 3) + 0x17D0), pEm->Timer0, &pP_ptr->Workm, &Sv);
            }
            if (pEm->Free.em10.Dam_s == 0) {
                Snd_se_enem(12, pEm);
                pEm->Free.em10.Dam_s = 150;
            }
            pEm->Timer0 = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x,
                                     G.Player.M.t.z);
            pEm->Spd.v.x = (Rnd() & 0x3F) + 20;
            pEm->Spd.v.z = 0x40 - (Rnd() & 0x7F);
            Add_speedXZ(pEm, (pEm->Timer0 - pEm->Cdir.y) + 0x800);
            pEm->Cdir.y -= (Rnd() & 0x7F) - 0x40;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2: {

            *(s32 *)&pEm->Routine_0 = 0x1010000;
            if (Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x1020000;
            }
            if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x200) == 0 && pEm->L_pl < 5000 &&
                !(G.Player.Damage_cnt & DAMAGE_NO_HIT) && (Rnd() & 7) == 0) {
                *(s32 *)&pEm->Routine_0 = 0x10B0000;
            }
            break;
        }
    }
}

void Em10_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (!(pEm->Free.em10.Etc_flg & EM10_ETC_COUNTED)) {
        G.Zonbi_cnt++;
        pEm->Free.em10.Etc_flg |= EM10_ETC_COUNTED;
    }
    pEm->Free.em10.Etc_flg &= ~EM10_ETC_NECK_AHEAD;
    if (G.Player.Routine_0 == 5 && G.Player.pEnemy_ptr == pEm) {
        G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
        G.Player.Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
        *(s32 *)&G.Player.Routine_0 = 0x1000000;
        G.Player.Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
    }
    if (pEm->Routine_2 == 0) {
        pEm->pSin_parts_ptr[3].Be_flg |= PARTS_BE_OWN_VIEW;
        pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_OWN_VIEW;
        pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_OWN_VIEW;
        pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_OWN_VIEW;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_OWN_VIEW;
    }
    if (pEm->Type & EM10_TYPE_CRAWLER) {
        Em10_haidie[pEm->Routine_1 - 1](pEm, Kan, Seq);
    } else if (pEm->Free.em10.Etc_flg & EM10_ETC_GETTING_UP) {
        Em10_die05(pEm, Kan, Seq);
    } else if (pEm->Free.em10.Etc_flg & EM10_ETC_DOWN) {
        Esp_call(0x1F40, 0, &pEm->pSin_parts_ptr->Workm, 0);
        Snd_se_enem((Rnd() & 1) ? 13 : 11, pEm);
        if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
            Em10_Firedm(pEm);
        }
        if (pEm->Routine_1 == 11) {
            Em10_Ryudm(pEm);
        }
        if ((pEm->Routine_1 == 9 || pEm->Routine_1 == 17) && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
            Em10_Tudm(pEm);
        }
        if (pEm->Routine_1 == 14) {
            Em10_Spdm(pEm);
        }
        *(s32 *)&pEm->Routine_0 = 0x7090000;
    } else {
        Em10_die[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
    }
}

/* Die: collapse. Blood on parts 0 and 1 by Damage_no % 3, the weapon's own effect by Routine_1; then it is dead
   (0x7000000), or at random goes on as a crawler (EM10_TYPE_CRAWLER). */
void Em10_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv06_mot[2] = { 1, 2 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Timer2 = Rnd() & 1;
            if (pEm->Free.em10.Etc_flg & EM10_ETC_FALL_FORWARD) {
                pEm->Timer2 = 0;
            }
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            if (pEm->Timer2 != 0) {
                pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            }
            pEm->anim.w = (Em10_mv06_mot[pEm->Timer2] << 24) + ((pEm->Timer2 * 5) << 17) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Neck_flg |= NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            if (pEm->Damage_no % 3 != 0) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = pP_ptr->M.t.x;
                Sv.y = pP_ptr->M.t.y + 300;
                Sv.z = pP_ptr->M.t.z;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(0x1FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            } else {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.x = 0;
                Sv.y = 800;
                Sv.z = 0;
                Esp_call(0x17D0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            Snd_se_enem((Rnd() & 1) ? 13 : 11, pEm);
            Em_dead_flg_on(pEm);
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
            }
            pEm->Timer3 = 0;
            if (pEm->Routine_1 == 11) {
                Em10_Ryudm(pEm);
                if (Rnd() & 1) {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    pP_ptr->Be_flg |= PARTS_BE_MELT;
                    pP_ptr->Free.ryu.R_timer = RYU_DROPS | 30;
                    pP_ptr->Free.ryu.Gt3_y = 0;
                    pP_ptr->Free.ryu.Gt4_y = 0;
                    pP_ptr->Free.ryu.Gt3_gy = 10;
                    pP_ptr->Free.ryu.Gt4_gy = 10;
                    pP_ptr->Poly_rgb.w = 0x304040;
                    Esp_call(0x40F0FA0, pEm->Cdir.y, &pP_ptr->Workm, 0);
                    pEm->Timer3 = 1;
                }
            }
            if ((pEm->Routine_1 == 9 || pEm->Routine_1 == 17) && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Tudm(pEm);
            }
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
            if (pEm->Routine_1 == 16 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
            }
            pEm->Spd.v.x = 11;
        case 1:
            if (pEm->Damage_no % 3 != 0 && pEm->anim.b[1] >= pEm->Timer2 * 10 + 4 &&
                pEm->Timer2 * 10 + 16 >= pEm->anim.b[1] && (pEm->anim.b[1] & 1)) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = pP_ptr->M.t.x;
                Sv.y = pP_ptr->M.t.y + 500;
                Sv.z = pP_ptr->M.t.z;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call((Rnd() << 3) + 0xFD0, Rnd() << 4,
                         &pP_ptr->Workm, &Sv);
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            if (!(Rnd() & 3) && !(pEm->Free.em10.Etc_flg & EM10_ETC_ON_BACK) && (s16)pEm->Water == 0 &&
                pEm->Timer3 == 0 && !(G.Status_flg & STATUS_PARTNER)) {
                pEm->Atd[0].At_w = 200;
                pEm->Atd[0].At_d = 200;
                pEm->Atd[0].W = 200;
                pEm->Atd[0].D = 200;
                pEm->Atd[0].Ofs_y = -350;
                pEm->Atd[0].At_h = 350;
                pEm->Life = 1;
                pEm->Type = EM10_TYPE_CRAWLER | EM_TYPE_AIM_LAST;
                pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE)) | EM_BE_HITTABLE_LOW;
                if (!(Rnd() & 7)) {
                    *(s32 *)&pEm->Routine_0 = 0x1000000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x1020000;
                }
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            }
            break;
    }
}

void Em10_die01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv06_mot[2] = { 1, 2 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x7000F00;
            pEm->Routine_2 = 1;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            pEm->Neck_flg |= NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = 0;
            Sv.y = 300;
            Sv.z = 0;
            Esp_call(0x1FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            Snd_se_enem((Rnd() & 1) ? 13 : 11, pEm);
            Em_dead_flg_on(pEm);
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
            }
            if (pEm->Routine_1 == 11 && !(pEm->Free.em10.Etc_flg & EM10_ETC_ACID)) {
                Em10_Ryudm(pEm);
            }
            if ((pEm->Routine_1 == 9 || pEm->Routine_1 == 17) && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Tudm(pEm);
            }
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
    }
}

/* Die: head and arms blown off. Falls at once, or walks on for a moment first. */
void Em10_die02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Spd[2] = { -450, 250 };
    SVECTOR Sv;
    u8 Em10_die02_mot[2] = { 2, 1 };
    PARTS_W *pP_ptr;
    PARTS_W *pO;
    PARTS_W *pBody;

    if (pEm->Free.em10.Die_r0 == 1) {
        Em10_die04(pEm, Kan, Seq);
        return;
    }
    switch (pEm->Routine_2) {
        case 0:
            if ((Rnd() & 3) && !(G.Player.Be_flg & EM_BE_AIM_UP) && pEm->Routine_1 != 9 &&
                pEm->Routine_1 != 17) {
                pEm->Free.em10.Die_r0 = 1;
                Em10_die04(pEm, Kan, Seq);
                return;
            }
            if ((pEm->Routine_1 == 9 || pEm->Routine_1 == 17) && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Tudm(pEm);
            }
            if (((Rnd() >> (Rnd() & 7)) & 3) != 0 && pEm->Routine_1 == 9) {
                pEm->Free.em10.Die_r0 = 1;
                Em10_die04(pEm, Kan, Seq);
                return;
            }
            pEm->Timer3 = (u16) (pEm->Damage_flg & DAMAGE_FLG_BEHIND) >> 5;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            if (pEm->Timer3 == 0) {
                pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            }
            pEm->Routine_2 = 1;
            pEm->Timer1 = 10;
            pEm->anim.w = ((4 - pEm->Timer3) << 24) + 0x300;
            pEm->Spd.v.x = Spd[pEm->Timer3];
            pEm->Spd.v.z = 0;
            Add_speedXZ(pEm, 0);
            pEm->Neck_flg = NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pO = &pEm->pSin_parts_ptr[8];
            pO->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
            pO->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
            pO->Free.bomb.V0_z = 400;
            pO->Free.bomb.V0_y = -100;
            pO->Free.bomb.Cnt0 = 0;
            pO->Free.bomb.G = 10;
            pO->Free.bomb.Gxz = -50;
            pO->Poly_rgb.w = 0x101030;
            Esp_call(3000, Rnd() << 4, &pO->Workm, NULL);
            Esp_kill(5, 3, &pO->Workm);
            pO = &pEm->pSin_parts_ptr[9];
            if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_9)) {
                pO->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_DROPPED : 0;
                pO->Old.x = pEm->Cdir.y + 0x800;
                pO->Old.z = 100;
                pO->Timer3 = 0;
                pO->Old.y = 0;
                pO->Timer1 = 30;
                pO->Old2.x = 0;
                pO->Old2.y = pEm->Cdir.y;
                pO->Old2.z = 0x400;
                pO = &pEm->pSin_parts_ptr[10];
                pO->Be_flg |= PARTS_BE_COLOR_CH;
                pO->Free.color.Color1 = 0x40;
                pO->Free.color.Color2 = 0x101010;
            } else {
                pO->Be_flg = 0;
                pO[1].Be_flg = 0;
                Esp_kill(5, 3, &pO[1].Workm);
                pO[2].Be_flg = 0;
                Esp_kill(5, 3, &pO[2].Workm);
            }
            pO = &pEm->pSin_parts_ptr[12];
            if (!(pEm->Free.em10.Etc_flg & EM10_ETC_NO_ARM_12) && !(Rnd() & 1)) {
                pO->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_DROPPED : 0;
                pO->Old.x = pEm->Cdir.y + 0x800;
                pO->Old.z = 100;
                pO->Timer3 = 0;
                pO->Old.y = 0;
                pO->Timer1 = 30;
                pO->Old2.x = 0;
                pO->Old2.y = pEm->Cdir.y;
                pO->Old2.z = 0x400;
                pO++;
                pO->Be_flg |= PARTS_BE_COLOR_CH;
                pO->Free.color.Color1 = 0x40;
                pO->Free.color.Color2 = 0x101010;
            }
            pO = &pEm->pSin_parts_ptr[11];
            pO->Be_flg |= PARTS_BE_COLOR_CH;
            pO->Free.color.Color1 = 0x40;
            pO->Free.color.Color2 = 0x101010;
            pO = pEm->pSin_parts_ptr;
            pO->Free.color.Color1 = 0x20;
            pO->Free.color.Color2 = 0x20;
            pO->Be_flg |= PARTS_BE_COLOR_CH;
            if (G.options & OPTION_VIOLENCE_HIGH) {
                pBody = pEm->pSin_parts_ptr;
                pO = &pBody[16];
                pBody->block.tex_files = pO->block.tex_files;
                pBody->block.tex_handles = pO->block.tex_handles;
                pBody->block.vtx_buf = pO->block.vtx_buf;
                pBody->block.model = pO->block.model;
                pBody->block.tex_cols = pO->block.tex_cols;
                pBody->block.tex_rows = pO->block.tex_rows;
                pBody->block.prim_color = pO->block.prim_color;
                pBody->block.mesh = pO->block.mesh;
            }
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.x = 0;
            Sv.y = -500;
            Sv.z = 0;
            Esp_call(0x1F40, pEm->Cdir.y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &Sv);
            Esp_call(((Rnd() + 4000) << 2) | 0x8000000, Rnd() << 4, &pP_ptr->Workm, &Sv);
            Snd_se_enem(2, pEm);
            Em_dead_flg_on(pEm);
            pEm->Spd.v.x = 11;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
            Add_speedXZ(pEm, 0);
            if (pEm->Timer1 != 0) {
                if (!(pEm->Timer1 & 1)) {
                    pP_ptr = pEm->pSin_parts_ptr;
                    Esp_call(0x1F40, pEm->Cdir.y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd.v);
                    Esp_call(0x1F40, pEm->Cdir.y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd.v);
                }
                pEm->Timer1--;
            }
            break;
        case 2:
            if (Rnd() & 1) {
                pEm->Routine_2 = 5;
                break;
            }
            pEm->anim.w = (Em10_die02_mot[pEm->Timer3] << 24) + ((pEm->Timer3 * 15 + 10) << 16) + 0x700;
            pEm->Routine_2 = 3;
        case 3:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
        case 4:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
        case 5:
            pEm->Routine_2 = 6;
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
            pEm->Timer0 = (Rnd() & 0x1F) + 15;
        case 6:
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 3;
                pEm->anim.w = 0x1000700;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            }
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Dies with the head shot off (part 8). Falls at once, or half the time walks on for 30 frames or more first. */
void Em10_die03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv06_mot[2] = { 1, 2 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    s16 Dir;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Timer2 = Rnd() & 1;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            if (pEm->Timer2 != 0) {
                pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            }
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pEm->anim.w = (Em10_mv06_mot[pEm->Timer2] << 24) + ((pEm->Timer2 * 5) << 17) + 0x300;
            pEm->Routine_2 = 1;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Sv.x = pP_ptr->M.t.x;
            Sv.y = pP_ptr->M.t.y + 300;
            Sv.z = pP_ptr->M.t.z;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(0x1F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
            Sv.y -= 400;
            Esp_call(0x8001B58, Dir, &pP_ptr->Workm, &Sv);
            Esp_call(0x21F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            pEm->Neck_flg = NECK_OFF;
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
            pP_ptr->Free.bomb.V0_x = Dir + 0x800;
            pP_ptr->Free.bomb.V0_z = 400;
            pP_ptr->Free.bomb.V0_y = -100;
            pP_ptr->Free.bomb.G = 10;
            pP_ptr->Free.bomb.Cnt0 = 0;
            pP_ptr->Free.bomb.Gxz = -50;
            pP_ptr->Poly_rgb.w = 0x101040;
            Esp_kill(5, 3, &pP_ptr->Workm);
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Free.color.Color1 = 0x40;
            pP_ptr->Free.color.Color2 = 0x101010;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            Snd_se_enem(2, pEm);
            Em_dead_flg_on(pEm);
            pEm->Spd.v.x = 11;
            if (Rnd() & 1) {
                pEm->Routine_2 = 3;
                break;
            }
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
        case 3:
            pEm->Routine_2 = 4;
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
            pEm->Timer0 = (Rnd() & 0x3F) + 30;
        case 4:
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 1;
                pEm->anim.w = 0x1000F00;
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            }
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Dies thrown back from the player, sliding to a stop as it falls. Blood on the body, or on the part the bolt hit
   (Routine_1 12). */
void Em10_die04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv06_mot[2] = { 1, 2 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    u32 i;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Neck_flg |= NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Timer0 = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x,
                                             G.Player.M.t.z);
            i = (Rnd() & 3) + 1;
            if (pEm->Routine_1 != 12) {
                pP_ptr = pEm->pSin_parts_ptr;
                Sv.x = 0;
                Sv.y = -300;
                Sv.z = 0;
                Esp_call(0x1FA0, pEm->Timer0, &pP_ptr->Workm, &Sv);
                Sv.x = 0;
                Sv.y = -100;
                Sv.z = 0;
                Esp_call(0x17D0, pEm->Timer0, &pP_ptr->Workm, &Sv);
                do {
                    i--;
                    Sv.x = 0x100 - Rnd() * 2;
                    Sv.y = 0x38 - Rnd() * 2;
                    Sv.z = 0x100 - Rnd() * 2;
                    Esp_call(((Rnd() << 2) + 0x600) | 0x9020000,
                                         pEm->Timer0 - ((u32)(Rnd() << 2) - 0x200), &pP_ptr->Workm,
                                         &Sv);
                } while (i != 0);
            } else {
                pP_ptr = pEm->pDamage_work;
                pEm->Timer2 = pP_ptr->Free.bow.Hit_no;
                pP_ptr = &pEm->pSin_parts_ptr[pEm->Timer2];
                Esp_call(0x17D0, pEm->Timer0, &pP_ptr->Workm, 0);
            }
            pEm->Timer2 = ~Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) & 1;
            pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            if (pEm->Timer2 != 0) {
                pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            }
            pEm->anim.w = (Em10_mv06_mot[pEm->Timer2] << 24) + 0xF0F00;
            pEm->Routine_2 = 1;
            Snd_se_enem((Rnd() & 1) ? 13 : 11, pEm);
            Em_dead_flg_on(pEm);
            pEm->Spd.v.x = 400;
            pEm->Spd.v.z = 0;
        case 1:
            if (pEm->Routine_1 != 12 && pEm->anim.b[1] >= pEm->Timer2 * 10 + 4 &&
                pEm->Timer2 * 10 + 16 >= pEm->anim.b[1] && (pEm->anim.b[1] & 1)) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = pP_ptr->M.t.x;
                Sv.y = pP_ptr->M.t.y + 500;
                Sv.z = pP_ptr->M.t.z;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call((Rnd() << 3) + 0xFD0,
                                     Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, pEm->Timer2 << 11);
            pEm->Spd.v.x -= 50;
            if (pEm->Spd.v.x < 0) {
                pEm->Spd.v.x = 0;
            }
            if (pEm->Spd.v.x == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
    }
}

/* Dies while it gets up (EM10_ETC_GETTING_UP): falls back the way Em10_die05_tbl gives for Mot_dm and how far up it
   was. */
void Em10_die05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_die05_tbl[3][3] = { { 0x37, 0x16, 1 }, { 0x28, 0x17, 1 }, { 0, 1, 1 } };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            if (pEm->Free.em10.Mot_dm == 1) {
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
            }
            if (pEm->anim.b[1] < Em10_die05_tbl[pEm->Free.em10.Mot_dm][0]) {
                pEm->anim.w = (Em10_die05_tbl[pEm->Free.em10.Mot_dm][1] << 24) + 0x1F00;
                pEm->Timer3 = 0;
            } else {
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_ON_BACK;
                pEm->anim.w = (Em10_die05_tbl[pEm->Free.em10.Mot_dm][2] << 24) + 0x1E1F00;
                pEm->Timer3 = 1;
            }
            pEm->Routine_2 = 1;
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pEm->Neck_flg |= NECK_OFF;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Sv.x = pP_ptr->M.t.x;
            Sv.y = pP_ptr->M.t.y + 300;
            Sv.z = pP_ptr->M.t.z;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(0x1FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            Snd_se_enem((Rnd() & 1) ? 13 : 11, pEm);
            Em_dead_flg_on(pEm);
            if (pEm->Routine_1 == 10 && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Firedm(pEm);
            }
            if (pEm->Routine_1 == 11) {
                Em10_Ryudm(pEm);
                pP_ptr = &pEm->pSin_parts_ptr[8];
                pP_ptr->Be_flg |= PARTS_BE_MELT;
                pP_ptr->Free.ryu.R_timer = RYU_DROPS | 30;
                pP_ptr->Free.ryu.Gt3_y = 0;
                pP_ptr->Free.ryu.Gt4_y = 0;
                pP_ptr->Free.ryu.Gt3_gy = 10;
                pP_ptr->Free.ryu.Gt4_gy = 10;
                pP_ptr->Poly_rgb.w = 0x304040;
                Esp_call(0x040F0FA0, pEm->Cdir.y, &pP_ptr->Workm, 0);
            }
            if ((pEm->Routine_1 == 9 || pEm->Routine_1 == 17) && !(pEm->Type & EM10_TYPE_ON_FIRE)) {
                Em10_Tudm(pEm);
            }
            if (pEm->Routine_1 == 14) {
                Em10_Spdm(pEm);
            }
            pEm->Spd.v.x = 11;
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
                if (pEm->Timer3 == 0) {
                    pEm->Routine_2 = 2;
                } else {
                    pEm->Routine_2 = 3;
                }
            }
            break;
        case 2:
            Joint_move(pEm, Kan, Seq, 0x80);
            if (pEm->anim.b[2] == 0) {
                pEm->Routine_2 = 3;
            }
            break;
        case 3:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
    }
}

/* Routine_0 8, set by scripts: runs Em10_sce by Routine_1. */
void Em10_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em10_sce[pEm->Routine_1](pEm, Kan, Seq);
}

/* Stands and plays animation 0. */
void Em10_sce00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0xF00;
            pEm->Routine_2 = 1;
        case 1:
            Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
    }
}

/* Walks to Dest_x/z and does nothing else. */
void Em10_sce01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.w = (pEm->Free.em10.Walk_no << 24) + 0xF00;
        case 1:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x24);
            Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
            Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x100);
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Lunges at the character G.pEnemy[Sce_free3], holds it in the pair's animation (its Routine_0 becomes 4), then
   feeds on it (Em10_sce03). */
void Em10_sce02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pAt = G.pEnemy[pEm->Sce_free3];

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0xA000F00;
            pEm->Routine_2 = 1;
            Goto00(pEm, pAt->M.t.x, pAt->M.t.z, 0x400);
            pEm->Timer0 = 0;
            Snd_se_enem(10, pEm);
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            if (++pEm->Timer0 & 1) {
                Spd_get(pEm, Kan, Seq, 0);
            } else {
                pEm->Spd.v.x >>= 2;
            }
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            if (pEm->anim.b[1] == 0x11) {
                pEm->Routine_2 = 2;
            }
            break;
        case 2:
            pEm->anim.w = 0x18000F00;
            pEm->Routine_2 = 3;
            Set_base_pos(pAt, Kan, Seq, 0);
            *(s32 *)&pAt->Routine_0 = 0x4200000;
            pAt->pEnemy_ptr = pEm;
            pAt->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            pAt->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            pEm->Be_flg |= EM_BE_PASS_EACH_OTHER;
            pAt->Be_flg |= EM_BE_PASS_EACH_OTHER;
        case 3:
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 4:
            *(s32 *)&pEm->Routine_0 = 0x8030200;
            break;
    }
}

void Em10_sce03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv0a_mot[8] = { 0x12, 0x13, 0x14, 0x12, 0x13, 0x14, 0x12, 0x13 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pAt = G.pEnemy[pEm->Sce_free3];

    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->anim.w = ((Rnd() & 7) << 16) + 0x15000F00;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        case 1:
            Goto00(pEm, pAt->M.t.x, pAt->M.t.z, 0x10);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100 | LATE_BACKWARD);
            break;
        case 2:
            pEm->Routine_2 = 3;
            pEm->anim.w = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x700;
        case 3:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = 200;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x17B8, Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
            break;
        case 4:
            pEm->anim.w = (Em10_mv0a_mot[Rnd() & 7] << 24) + 0x30000;
            pEm->Routine_2 = 1;
            break;
    }
}

/* The head is shot off (part 8) and it falls dead: Em10_die03 without the player's shot. */
void Em10_sce04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 Em10_mv06_mot[2] = { 1, 2 };
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pEm->anim.w = 0x20A0300;
            pEm->Timer2 = 1;
            pEm->Routine_2 = 1;
            pEm->Free.em10.Etc_flg |= EM10_ETC_ON_BACK;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Sv.x = pP_ptr->M.t.x;
            Sv.y = pP_ptr->M.t.y + 300;
            Sv.z = pP_ptr->M.t.z;
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(0x1F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            Sv.y -= 400;
            Esp_call(0x8001B58, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            Esp_call(0x21F40, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            pEm->Neck_flg = NECK_OFF;
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
            pP_ptr->Free.bomb.V0_y = -100;
            pP_ptr->Free.bomb.V0_x = 0;
            pP_ptr->Free.bomb.Cnt0 = 0;
            pP_ptr->Free.bomb.V0_z = 0;
            pP_ptr->Free.bomb.G = 10;
            pP_ptr->Free.bomb.Gxz = 0;
            pP_ptr->Poly_rgb.w = 0x101040;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Free.color.Color1 = 0x40;
            pP_ptr->Free.color.Color2 = 0x101010;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            Snd_se_enem(2, pEm);
            Em_dead_flg_on(pEm);
        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->anim.b[2] == 0) {
                Foot_set_pl(pEm, 0, 1);
            }
            break;
        case 2:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
    }
}

void Em10_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage = pEm->pKage_work;
    PARTS_W *pP_ptr;
    u32 i;

    switch (pEm->Routine_1) {
        case 0:
            pEm->anim.w = 0x17000700;
            pEm->Neck_flg |= NECK_OFF;
            if (pEm->Free.em10.Etc_flg & EM10_ETC_ON_BACK) {
                pEm->anim.w = 0x16000700;
            }
            pEm->Life = -1;
            pEm->Routine_1 = 1;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
            Kage_work_color_set(pKage, G.blood_color);
            pEm->Timer2 = 0x78;
            pEm->Timer0 = 0x28;
            pEm->Free.em10.W_timer = 0;
            pEm->Spd.v.x = 0;
            Em_dead_flg_on(pEm);
            pEm->pSin_parts_ptr[3].Be_flg |= PARTS_BE_OWN_VIEW;
            pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_OWN_VIEW;
            pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_OWN_VIEW;
            pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_OWN_VIEW;
            pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_OWN_VIEW;
            if ((Rnd() % 3) != 0) {
                pEm->Routine_1 = 8;
                return;
            }
            pEm->Timer1 = 0;
        case 1:
            if (pEm->Timer2 != 0) {
                pEm->Timer2--;
                pKage->Half_x += 5;
                pKage->Half_z += 5;
            }
            pEm->Routine_1 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2:
            pEm->Timer3 = (Rnd() & 0xF) + 1;
            pEm->Routine_1 = 3;
            if (--pEm->Timer0 == -1) {
                pEm->Routine_1 = 4;
                pEm->Timer0 = 0x1E;
                break;
            }
        case 3:
            if (pEm->Timer2 != 0) {
                pEm->Timer2--;
                pKage->Half_x += 5;
                pKage->Half_z += 5;
            }
            if (--pEm->Timer3 == -1) {
                pEm->Routine_1 = 1;
            }
            break;
        case 4:
            if (--pEm->Timer3 == -1) {
                pEm->Routine_1 = 5;
            }
            break;
        case 6:
            pEm->Timer3 = (Rnd() & 0x3F) + 0x3C;
            pEm->Routine_1 = 4;
            if (--pEm->Timer0 == -1) {
                pEm->Routine_1 = 7;
                pEm->pSin_parts_ptr[3].Be_flg |= PARTS_BE_OWN_VIEW;
                pEm->pSin_parts_ptr[4].Be_flg |= PARTS_BE_OWN_VIEW;
                pEm->pSin_parts_ptr[6].Be_flg |= PARTS_BE_OWN_VIEW;
                pEm->pSin_parts_ptr[7].Be_flg |= PARTS_BE_OWN_VIEW;
                pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_OWN_VIEW;
            }
            break;
        case 8:
            if (pEm->Timer2 != 0) {
                pEm->Timer2--;
                pKage->Half_x += 5;
                pKage->Half_z += 5;
                if (pEm->Timer2 != 0) {
                    break;
                }
            }
            pEm->Routine_1 = 7;
            break;
        case 9:
            pEm->anim.w = 0x7000700;
            if (pEm->Free.em10.Etc_flg & EM10_ETC_ON_BACK) {
                pEm->anim.w = 0x16000700;
            }
            pEm->Routine_1 = 10;
        case 5:
        case 10:
            pEm->Routine_1 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 11:
            pEm->Routine_1 = 0;
            break;
    }
    pEm->Timer1++;
    if (pEm->Type & EM10_TYPE_ON_FIRE) {
        pP_ptr = pEm->pSin_parts_ptr;
        i = 15;
        if (pP_ptr->Poly_rgb.b[3] != 0x10 && !(pEm->Timer1 & 3)) {
            do {
                i--;
                pP_ptr->Poly_rgb.w -= 0x10101;
                pP_ptr++;
            } while (i != 0);
        }
    }
    if ((s16)pEm->Water != 0) {
        if (!(pEm->Free.em10.W_timer & 0x80)) {
            pEm->M.t.y -= 5;
            if (pEm->M.t.y < (s16)pEm->Water + 300) {
                pEm->M.t.y = (s16)pEm->Water + 300;
                pEm->Free.em10.W_timer = 0x80;
            }
        } else if (pEm->Free.em10.W_timer < 0xA0) {
            pEm->M.t.y -= 2;
        } else {
            pEm->M.t.y += 2;
            if (pEm->Free.em10.W_timer == 0xBF) {
                pEm->Free.em10.W_timer = 0x80;
            }
        }
        pEm->Free.em10.W_timer++;
    }
}

/* Routine_0 5 of a player this enemy holds: runs Pldamage_Em10_tbl by Routine_1, and splashes in water. */
void Pldamege_Em110(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em10_tbl[pEm->Routine_1](pEm, Kan, Seq);
    if ((s16)pEm->Water != 0 && pEm->pSin_parts_ptr->Workm.t.y - 500 < (s16)pEm->Water && (pEm->anim.b[1] & 0xF) == 1) {
        Em10_water(pEm);
    }
}

/* Player hold: bitten in the neck, Routine_1 & 1 for the side it stands on. The push that ends it knocks
   back the others that touch the player. */
void Em10_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    u8 Em10_pldm00_mot[2] = { 0, 3 };
    s16 Em10_pldm00_blo[2][3] = { { 0, 200, 100 }, { -100, 100, -200 } };
    PARTS_W *pP_ptr;
    ENEMY_WORK *pAi = pEm->pEnemy_ptr;
    ENEMY_WORK *pT;
    s16 Ck_flg;
    u32 i;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Em10_pldm00_mot[pEm->Routine_1] << 24) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Timer0 = 0x800;
            pEm->Timer2 = 0;
            Goto00(pEm, pAi->M.t.x, pAi->M.t.z, 0x800);
            if (pEm->Routine_1 & 1) {
                pEm->Cdir.y += 0x800;
                pEm->Timer0 = 0;
            }
            Em10_pldm00_hajiki[0] = 0xFF;
            Em10_pldm00_hajiki[1] = 0xFF;
            Em10_pldm00_hajiki[2] = 0xFF;
            Em10_pldm00_hajiki[3] = 0xFF;
            Em10_hajiki_no = 0;
            Snd_se_stad(((Rnd() & 1) << 17) | 0x4000001, &pEm->M.t);
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
            pEm->Timer1 = 0;
        case 1:
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 2:
            pEm->anim.w = (Em10_pldm00_mot[pEm->Routine_1] + 1) << 24;
            pEm->Routine_2 = 3;
        case 3:
            if (pEm->anim.b[1] == 15) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
                Sv.y = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
                Sv.z = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
                Esp_call(0x17D0, pEm->Cdir.y + Rnd() * 2 - 0x100 + (pEm->Routine_1 & 1) * 0x800, &pP_ptr->Workm, &Sv);
                pEm->Timer2 = 0;
            }
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 4:
            pEm->anim.w = ((Em10_pldm00_mot[pEm->Routine_1] + 2) << 24) + 0x700;
            pEm->Routine_2 = 5;
            if (pEm->Timer2 != 0) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = Em10_pldm00_blo[pEm->Routine_1 & 1][0];
                Sv.y = Em10_pldm00_blo[pEm->Routine_1 & 1][1];
                Sv.z = Em10_pldm00_blo[pEm->Routine_1 & 1][2];
                Esp_call(0x17D0, pEm->Cdir.y + Rnd() * 2 - 0x100 + (pEm->Routine_1 & 1) * 0x800, &pP_ptr->Workm, &Sv);
            }
        case 5:
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->anim.b[1] >= 9 && pEm->anim.b[1] <= 13) {
                Ck_flg = pEm->At_em_flg;
                i = 2;
                for (Ck_flg <<= 2; Ck_flg != 0; Ck_flg <<= 1) {
                    if ((Ck_flg & 0x8000) && !((pEm->Timer1 >> i) & 1)) {
                        pT = G.pEnemy[i];
                        if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & EM10_TYPE_CRAWLER) &&
                            pT->Damage_cnt == 0 &&
                            !(pT->Free.em10.Etc_flg & EM10_ETC_KNOCKED) && !(pT->Type & EM_TYPE_AIM_LAST)) {
                            *(s32 *)&pT->Routine_0 = 0x1090000;
                            pT->Timer3 = ~Cdir_ck2(pEm, pT) & 1;
                        }
                    }
                    i++;
                }
                pEm->Timer1 |= pEm->At_em_flg;
            }
            break;
        case 6:
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
            pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
            pAi->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
            break;
    }
}

void Em10_pldm01(void) {
}

/* Player hold: a crawler's bite (Routine_1 2, 3). Three animations from Em10_pldm02_mot[Routine_1 - 2], with Cdir.y
   turned by Timer0 around each move; blood on part 3 at frames 0 and 3; the last step clears EM_BE_NOT_PUSHED and
   EM_BE_PASS_EACH_OTHER on both objects. */
void Em10_pldm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    u8 Em10_pldm02_mot[2] = { 6, 10 };
    s16 Em10_pldm02_blo[2][3] = { { -400, -100, 0 }, { 200, -100, 0 } };
    PARTS_W *pP_ptr;
    ENEMY_WORK *pAi = pEm->pEnemy_ptr;

    pEm->Be_flg |= EM_BE_NOT_PUSHED;
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Em10_pldm02_mot[pEm->Routine_1 - 2] << 24) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Timer0 = 0x800;
            Goto00(pEm, pAi->M.t.x, pAi->M.t.z, 0x800);
            if (pEm->Routine_1 & 1) {
                pEm->Cdir.y += 0x800;
                pEm->Timer0 = 0;
            }
            Snd_se_stad(0x4000001, &pEm->M.t);
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        case 1:
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 2:
            pEm->anim.w = (Em10_pldm02_mot[pEm->Routine_1 - 2] + 1) << 24;
            pEm->Routine_2 = 3;
        case 3:
            if (pEm->anim.b[1] == 0) {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                Sv.x = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
                Sv.y = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
                Sv.z = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
                Esp_call(0xFD0, pEm->Cdir.y + Rnd() * 2 - 0x100 + (pEm->Routine_1 & 1) * 0x800, &pP_ptr->Workm, &Sv);
            }
            if (pEm->anim.b[1] == 3) {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                Sv.x = Em10_pldm02_blo[pEm->Routine_1 & 1][0];
                Sv.y = Em10_pldm02_blo[pEm->Routine_1 & 1][1];
                Sv.z = Em10_pldm02_blo[pEm->Routine_1 & 1][2];
                Esp_call(0x17D0, pEm->Cdir.y + Rnd() * 2 - 0x100 + (pEm->Routine_1 & 1) * 0x800, &pP_ptr->Workm, &Sv);
            }
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 4:
            pEm->anim.w = ((Em10_pldm02_mot[pEm->Routine_1 - 2] + 2) << 24) + 0x700;
            pEm->Routine_2 = 5;
        case 5:
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 6:
            pEm->anim.w = 0x9000000;
            pEm->Routine_2 = 7;
            if (pEm->Routine_1 & 1) {
                pEm->Timer0 = 0x800;
                pEm->Cdir.y += 0x800;
            }
        case 7:
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 8:
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            G.Player.Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
            pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
            pAi->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_PASS_EACH_OTHER);
            break;
    }
}

/* Routine_0 6 of a player this enemy kills: runs Pldie_Em10_tbl by Routine_1, and splashes with a sound in water. */
void Pldie_Em110(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em10_tbl[pEm->Routine_1](pEm, Kan, Seq);
    if ((s16)pEm->Water != 0 && pEm->pSin_parts_ptr->Workm.t.y - 500 < (s16)pEm->Water && (pEm->anim.b[1] & 0xF) == 1) {
        Em10_water(pEm);
        Snd_se_stad(0x2020001, &pEm->M.t);
    }
}

/* The player is bitten to death, bleeding from the head (part 8). Life goes to -0x8000, which brings the others to
   feed, and the body lies there twitching. */
void Em10_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    u8 Em10_pldie00_mot[2] = { 13, 15 };
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Em10_pldie00_mot[pEm->Routine_1] << 24) + 0xF00;
            pEm->Routine_2 = 1;
            pEm->Timer0 = 0x800;
            if (pEm->Routine_1 & 1) {
                pEm->Timer0 = 0;
            }
            pEm->Neck_flg |= NECK_OFF;
            Snd_se_stad(0x4030001, &pEm->M.t);
            pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
            rumble_add_motor1_ramp(33, 50, 150, 0);
            rumble_add_motor1(8, 250, 33);
            rumble_add_motor0(50, 65);
            rumble_add_motor1(6, 250, 75);
            rumble_add_motor1(6, 250, 86);
            rumble_add_motor1(6, 250, 115);
            rumble_add_motor1_ramp(90, 250, 0, 0x79);
        case 1:
            pEm->Cdir.y += pEm->Timer0;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= pEm->Timer0;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            if (pEm->anim.b[1] >= 0x29 && pEm->anim.b[1] <= 0x62 && !(pEm->anim.b[1] & 1)) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call((Rnd() << 3) + 0xBD0, Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
            if (pEm->anim.b[1] >= 0x64 && pEm->anim.b[1] <= 0x68) {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x17D0, Rnd() << 4, &pP_ptr->Workm, &Sv);
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.x = 0;
                Sv.y = 0;
                Sv.z = 0;
                Esp_call(0x1BD0, Rnd() << 4, &pP_ptr->Workm, &Sv);
                pP_ptr = &pEm->pSin_parts_ptr[8];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
                pP_ptr->Free.color.Color1 = 0x40;
                pP_ptr->Free.color.Color2 = 0x202030;
                pP_ptr = pEm->pSin_parts_ptr;
                pP_ptr->Free.color.Color1 = 0x80;
                pP_ptr->Free.color.Color2 = 0x101030;
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            }
            break;
        case 2:
            pEm->Routine_2 = 3;
            pEm->anim.b[0]++;
            pEm->anim.b[1] = 0;
            pEm->Life = -0x8000;
        case 3:
            pEm->anim.b[2] = 10;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 4:
            pEm->Routine_2 = 5;
            pEm->Timer3 = (Rnd() & 0x1F) + 3;
        case 5:
            if (--pEm->Timer3 == -1) {
                pEm->Routine_2 = 3;
            }
            break;
        case 6:
            *(s32 *)&pEm->Routine_0 = 0x7000000;
            break;
    }
}

/* The lower half once it is cut off (EM10_ETC_CUT_IN_HALF): walks on by itself, a second animation (K_move_no,
   K_move_cnt, K_hokan_flg) stepped through Joint_move_p, with Super_matrix for its place and its own shadow,
   pK_kage. */
void Em10_Kahannsin_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    JOINT_P Em10_Jp0 = { 0 };
    SVECTOR Spd;
    SVECTOR Sv;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Tmp;

    Em10_Jp0.On_parts_flg = 0x7E;
    if (!(pEm->Free.em10.Etc_flg & EM10_ETC_CUT_IN_HALF)) {
        return;
    }
    switch (pEm->Free.em10.Kahan_r0) {
        case 0:
            pEm->Free.em10.K_move_no = pEm->Free.em10.Walk_no;
            pEm->Free.em10.K_move_cnt = 0;
            pEm->Free.em10.K_hokan_flg = 7;
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pEm->Super_matrix.t.x = pP_ptr->Workm.t.x;
            pEm->Super_matrix.t.z = pP_ptr->Workm.t.z;
            pEm->Free.em10.Kahan_r0 = 1;
            pEm->Free.em10.K_dir_y = pEm->Cdir.y;
            pEm->Free.em10.K_timer0 = (Rnd() & 0x1F) + 10;
            Kage_work_set(&pEm->Free.em10.pK_kage, 0, 0x2BC01F4, 0, &pEm->Super_matrix.t);
        case 1:
            Em10_Jp0.Move_no = pEm->Free.em10.K_move_no;
            Em10_Jp0.Move_cnt = pEm->Free.em10.K_move_cnt;
            Em10_Jp0.Hokan_flg = pEm->Free.em10.K_hokan_flg;
            Joint_move_p(&Em10_Jp0, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x200);
            pEm->Free.em10.K_move_no = Em10_Jp0.Move_no;
            pEm->Free.em10.K_move_cnt = Em10_Jp0.Move_cnt;
            pEm->Free.em10.K_hokan_flg = Em10_Jp0.Hokan_flg;
            Spd.x = 0;
            Spd.y = pEm->Free.em10.K_dir_y;
            Spd.z = 0;
            RotMatrix(&Spd, &M);
            Spd.x = (Rnd() & 7) + 10;
            Spd.y = 0;
            ApplyMatrixSV(&M, &Spd, &Sv);
            pEm->Super_matrix.t.x += Sv.x;
            pEm->Super_matrix.t.z += Sv.z;
            if (--pEm->Free.em10.K_timer0 == 0xFF) {
                pEm->Free.em10.Kahan_r0 = 2;
            }
            break;
        case 2:
            pEm->Free.em10.K_move_no = 1;
            pEm->Free.em10.K_hokan_flg = 7;
            pEm->Free.em10.K_move_cnt = 0;
            pEm->Free.em10.Kahan_r0 = 3;
        case 3:
            Em10_Jp0.Move_no = pEm->Free.em10.K_move_no;
            Em10_Jp0.Move_cnt = pEm->Free.em10.K_move_cnt;
            Em10_Jp0.Hokan_flg = pEm->Free.em10.K_hokan_flg;
            pEm->Free.em10.Kahan_r0 += Joint_move_p(&Em10_Jp0, Kan, Seq, 0x200);
            pEm->Free.em10.K_move_no = Em10_Jp0.Move_no;
            pEm->Free.em10.K_move_cnt = Em10_Jp0.Move_cnt;
            pEm->Free.em10.K_hokan_flg = Em10_Jp0.Hokan_flg;
            Spd.x = 0;
            Spd.y = pEm->Free.em10.K_dir_y;
            Spd.z = 0;
            RotMatrix(&Spd, &M);
            Spd.x = 30;
            Spd.y = 0;
            ApplyMatrixSV(&M, &Spd, &Sv);
            pEm->Super_matrix.t.x += Sv.x;
            pEm->Super_matrix.t.z += Sv.z;
            break;
        case 4:
            pEm->pSin_parts_ptr[1].Be_flg |= PARTS_BE_OWN_WORKM;
            pEm->Free.em10.Kahan_r0 = 5;
            pEm->Free.em10.K_move_no = 0x16;
            pEm->Free.em10.K_move_cnt = 0;
            pEm->Free.em10.K_hokan_flg = 7;
            pEm->Free.em10.K_timer0 = (Rnd() & 0x1F) + 10;
            Kage_work_color_set(pEm->Free.em10.pK_kage, G.blood_color);
            if (Rnd() & 1) {
                pEm->Free.em10.Kahan_r0 = 8;
                return;
            }
        case 5:
            Em10_Jp0.Move_no = pEm->Free.em10.K_move_no;
            Em10_Jp0.Move_cnt = pEm->Free.em10.K_move_cnt;
            Em10_Jp0.Hokan_flg = pEm->Free.em10.K_hokan_flg;
            pEm->Free.em10.Kahan_r0 += Joint_move_p(&Em10_Jp0, Kan, Seq, 0x200);
            pEm->Free.em10.K_move_no = Em10_Jp0.Move_no;
            pEm->Free.em10.K_move_cnt = Em10_Jp0.Move_cnt;
            pEm->Free.em10.K_hokan_flg = Em10_Jp0.Hokan_flg;
            break;
        case 6:
            pEm->Free.em10.K_timer0 = (Rnd() & 0x1F) + 60;
            pEm->Free.em10.Kahan_r0 = 7;
            if (!(Rnd() & 0xF)) {
                pEm->Free.em10.Kahan_r0 = 8;
                return;
            }
        case 7:
            Em10_Jp0.Move_no = pEm->Free.em10.K_move_no;
            Em10_Jp0.Move_cnt = 0;
            Em10_Jp0.Hokan_flg = 0;
            Joint_move_p(&Em10_Jp0, Kan, Seq, 0x200);
            if (--pEm->Free.em10.K_timer0 == 0xFF) {
                pEm->Free.em10.Kahan_r0 = 5;
            }
            break;
        case 8:
            Em10_Jp0.Move_no = pEm->Free.em10.K_move_no;
            Em10_Jp0.Move_cnt = 0;
            Em10_Jp0.Hokan_flg = 0;
            Joint_move_p(&Em10_Jp0, Kan, Seq, 0x200);
            break;
    }
    if (pEm->Free.em10.Kahan_r0 < 4) {
        Tmp = pEm->Cdir.y;
        pEm->Cdir.y = pEm->Free.em10.K_dir_y;
        RotMatrix(&pEm->Cdir, &pEm->M);
        pEm->Cdir.y = Tmp;
        CompM(&pEm->M, &Em10_Jp0.P0_m, &M);
        ((s32 *)pEm->Super_matrix.m)[0] = ((s32 *)M.m)[0];
        ((s32 *)pEm->Super_matrix.m)[1] = ((s32 *)M.m)[1];
        ((s32 *)pEm->Super_matrix.m)[2] = ((s32 *)M.m)[2];
        ((s32 *)pEm->Super_matrix.m)[3] = ((s32 *)M.m)[3];
        ((s32 *)pEm->Super_matrix.m)[4] = ((s32 *)M.m)[4];
        pEm->Super_matrix.t.y = Em10_Jp0.P0_m.t.y + pEm->Free.em10.Ground;
    }
    MulKage(pEm->Free.em10.pK_kage, pEm->Ground, pEm->Free.em10.K_dir_y, (pEm->Be_flg & EM_BE_NO_SHADOW) >> 9);
}

/* The head (part 8) flying off: launches it (EM10_ETC_HEAD_LAUNCH), spins and moves it by its velocity, bounces it
   off walls and the floor, and ends it when the bounces left in Timer1 run out. */
void Em10_Kubigoro(ENEMY_WORK *pEm) {
    MATRIX M;
    SVECTOR TMP_SV = { 300, -300, 0 };
    VECTOR Tv0;
    PARTS_W *pP_ptr;
    s16 Ground;

    if (pEm->Free.em10.Etc_flg & (EM10_ETC_HEAD_LAUNCH | EM10_ETC_HEAD_FLYING)) {
        pP_ptr = &pEm->pSin_parts_ptr[8];
        if (pEm->Free.em10.Etc_flg & EM10_ETC_HEAD_LAUNCH) {
            pEm->Neck_flg = NECK_OFF;
            pP_ptr->Be_flg |= PARTS_BE_OWN_WORKM | PARTS_BE_OWN_VIEW;
            pEm->Free.em10.Etc_flg = (pEm->Free.em10.Etc_flg & ~EM10_ETC_HEAD_LAUNCH) | EM10_ETC_HEAD_FLYING;
            M = gIdentityMatrix;
            RotMatrixY(pEm->Cdir.y + 0x800, &M);
            ApplyMatrixSV(&M, &TMP_SV, (SVECTOR *)&pP_ptr->Old);
            pP_ptr->Timer1 = 2;
        }
        M = gIdentityMatrix;
        RotMatrixZ(0x80, &M);
        RotMatrixX(0x40, &M);
        CompM(&pP_ptr->Workm, &M, &pP_ptr->Workm);
        Tv0 = *(VECTOR *)&pP_ptr->Workm.t;
        pP_ptr->Workm.t.x += pP_ptr->Old.x;
        pP_ptr->Workm.t.y += pP_ptr->Old.y;
        pP_ptr->Workm.t.z += pP_ptr->Old.z;
        Ground = Sca_get_ground((Vec3i *)&Tv0, 100, SCA_ID_STOPS_EFFECTS, 1);
        if (Sca_ck_hit(&pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t.y / -1800), SCA_ID_STOPS_EFFECTS)) {
            *(VECTOR *)&pP_ptr->Workm.t = Tv0;
            Ground = Sca_get_ground(&pP_ptr->Workm.t, 100, SCA_ID_STOPS_EFFECTS, 1);
            pP_ptr->Old.x *= -1;
            pP_ptr->Old.z *= -1;
            Esp_call(1000, Rnd() << 4, &pP_ptr->Workm, 0);
            if (--pP_ptr->Timer1 == -1) {
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_HEAD_FLYING;
                pP_ptr->Be_flg = 0;
                Esp_kill(5, 3, &pP_ptr->Workm);
                return;
            }
            if (Sca_ck_hit(&pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t.y / -1800), SCA_ID_STOPS_EFFECTS)) {
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_HEAD_FLYING;
                pP_ptr->Be_flg = 0;
                Esp_kill(5, 3, &pP_ptr->Workm);
                return;
            }
        }
        pP_ptr->Old.y += 50;
        if (Ground - 200 < pP_ptr->Workm.t.y) {
            pP_ptr->Workm.t.y = Ground - 200;
            pP_ptr->Old.x >>= 1;
            pP_ptr->Old.z >>= 1;
            pP_ptr->Old.y = -(pP_ptr->Old.y >> 2);
            Tv0.v.z = 0;
            Tv0.v.y = 0;
            Tv0.v.x = 0;
            Esp_call(1000, Rnd() << 4, &pP_ptr->Workm, 0);
            Snd_se_enem(7, pEm);
            if (--pP_ptr->Timer1 == -1) {
                pEm->Free.em10.Etc_flg &= ~EM10_ETC_HEAD_FLYING;
                pP_ptr->Be_flg = 0;
                Esp_kill(5, 3, &pP_ptr->Workm);
            }
        }
    }
}

/* Four splashes at the water's surface, a quarter turn apart: two ahead of the body, two at it. */
void Em10_water(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    SVECTOR Sv1;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    CompM(&pEm->M, &pP_ptr->M, &pP_ptr->Workm);
    Sv.x = pP_ptr->Workm.t.x;
    Sv.y = pEm->Water;
    Sv.z = pP_ptr->Workm.t.z;
    Sv1.x = 300;
    Sv1.y = 0;
    Sv1.z = 0;
    ApplyMatrixSV(&pEm->M, &Sv1, &Sv1);
    Sv1.x += Sv.x;
    Sv1.y += Sv.y;
    Sv1.z += Sv.z;
    Esp_call(((Rnd() << 2) + 0xC00) | 0x1A000000, pEm->Cdir.y - (Rnd() << 2), &gIdentityMatrix, &Sv1);
    Esp_call(((Rnd() << 2) + 0xC00) | 0x1A000000, pEm->Cdir.y + 0x400 - (Rnd() << 2), &gIdentityMatrix, &Sv1);
    Esp_call(((Rnd() << 2) + 0xC00) | 0x1A000000, pEm->Cdir.y + 0x800 - (Rnd() << 2), &gIdentityMatrix, &Sv);
    Esp_call(((Rnd() << 2) + 0xC00) | 0x1A000000, pEm->Cdir.y + 0xC00 - (Rnd() << 2), &gIdentityMatrix, &Sv);
}

/* The arm it leaves on the player (by EM10_UDE_ARM_12): Ude_down_r0 1 hangs it on the player's first part, 2 lets
   it twitch and bleed for 60 frames, 3 drops it. Too far from that part it drops at once. */
void Em10_ude_down(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    MATRIX M;
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[(pEm->Free.em10.Ude_flg >> 1) * 3 + 9];

    switch (pEm->Free.em10.Ude_down_r0) {
        case 1:
            pP_ptr[0].Be_flg |= PARTS_BE_COLOR_CH | PARTS_BE_OWN_M | PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
            pP_ptr[1].Be_flg |= PARTS_BE_OWN_M | PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
            pP_ptr[2].Be_flg |= PARTS_BE_OWN_M | PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW;
            pP_ptr->Free.color.Color1 = 0x30;
            pP_ptr->Free.color.Color2 = 0x101020;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            pP_ptr->pSuper = &G.Player.pSin_parts_ptr->Workm;
            pP_ptr->pOya_parts = G.Player.pSin_parts_ptr;
            MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr->Workm, &pP_ptr->M);
            MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr[2].Workm, &M);
            pEm->Free.em10.U_pos_x = M.t.x >> 1;
            pEm->Free.em10.U_pos_y = M.t.y + 200;
            pEm->Free.em10.U_pos_z = M.t.z >> 1;
            pEm->Free.em10.Ude_down_r0 = 2;
            pEm->Free.em10.Ude_down = 60;
            Snd_se_enem(9, pEm);
            if (SquareRoot0(pEm->Free.em10.U_pos_x * pEm->Free.em10.U_pos_x + pEm->Free.em10.U_pos_z * pEm->Free.em10.U_pos_z) > 800) {
                pEm->Free.em10.Ude_down_r0 = 3;
                break;
            }
        case 2:
            if (--pEm->Free.em10.Ude_down == 0xFF) {
                pEm->Free.em10.Ude_down_r0 = 3;
            }
            MulLMatrix(&G.Player.pSin_parts_ptr->Workm, &pP_ptr[2].Workm, &M);
            pP_ptr->M.t.x += pEm->Free.em10.U_pos_x - M.t.x;
            pP_ptr->M.t.y += pEm->Free.em10.U_pos_y - M.t.y;
            pP_ptr->M.t.z += pEm->Free.em10.U_pos_z - M.t.z;
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = (Rnd() & 0xF) * (1 - ((pEm->Free.em10.Ude_down & 1) << 1)) - 8;
            RotMatrix((SVECTOR *)&Sv, &M);
            MulMatrix(&pP_ptr->M, &M);
            if (!(pEm->Free.em10.Ude_down & 3)) {
                Esp_call(((Rnd() & 1) << 16) | (Rnd() + 0xC18), pEm->Cdir.y, &pP_ptr->Workm, 0);
                Sv.x = 0;
                Sv.y = -500;
                Sv.z = (pEm->Free.em10.Ude_flg >> 1) * 500 - 250;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call((Rnd() & 1) | 0xC18, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            break;
        case 3:
            pP_ptr->Be_flg |= PARTS_BE_DROPPED;
            pP_ptr->Old.x = pEm->Cdir.y + 0x800;
            pP_ptr->Old.y = -20;
            pP_ptr->Timer3 = 0;
            pP_ptr->Old.z = 0;
            pP_ptr->Timer1 = 30;
            pP_ptr->Old2.x = 0;
            pP_ptr->Old2.y = G.Player.Cdir.y + ((~pEm->Free.em10.Ude_flg & EM10_UDE_SAME_WAY) << 11);
            pP_ptr->Old2.z = -0x400;
            pEm->Free.em10.Ude_down_r0 = 4;
            break;
        case 0:
        case 4:
            break;
    }
}
