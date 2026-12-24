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
#include "em30.h"
#include "em_life.h"

void Em30_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Move_type05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv00_br(ENEMY_WORK *pEm);
void Em30_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv01_br(ENEMY_WORK *pEm);
void Em30_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv02_br(ENEMY_WORK *pEm);
void Em30_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv03_br(ENEMY_WORK *pEm);
void Em30_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv04_br(ENEMY_WORK *pEm);
void Em30_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv05_br(ENEMY_WORK *pEm);
void Em30_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv06_br(ENEMY_WORK *pEm);
void Em30_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv07_br(ENEMY_WORK *pEm);
void Em30_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv08_br(ENEMY_WORK *pEm);
void Em30_mv09_br(ENEMY_WORK *pEm);
void Em30_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv0a_br(ENEMY_WORK *pEm);
void Em30_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_san_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_san_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_san_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_mv0b_br(ENEMY_WORK *pEm);
void Em30_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_mv0c_br(ENEMY_WORK *pEm);
void Em30_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em30_core_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr);
void Em30_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr);

ObjMoveFunc Em30_routine_0[] = {
    Em30_Init,
    Em30_Move,
    Em30_Damage,
    Em30_Die,
    Em30_Scenario,
    NULL,
    NULL,
    Em30_Dead,
};

s16 Em30_dest[][2] = {
    { -8800, -8000 },
    { -8800, 1200 },
};

s16 Em30_dest303[][2] = {
    { -25000, -25400 },
    { -12200, -25300 },
    { -17800, -19700 },
    { -23600, -14500 },
    { -12300, -14500 },
};

s16 Em30_hani[][4] = {
    { -12000, -17000, 6200, 19400 },
    { -18100, -1400, 5200, 6300 },
};

s16 Em30_hani303[][4] = {
    { -25500, -26500, 4100, 2700 },
    { -14100, -26600, 3000, 2500 },
    { -19200, -21400, 2700, 3800 },
    { -25300, -15600, 3900, 2400 },
    { -14500, -15600, 3400, 2700 },
};

s8 Em30_me_tate = 0;

s8 Em30_me_yoko = 0;

s16 Em30_me_tate_mv = 0;

s16 Em30_me_yoko_mv = 0;

s16 Em30_me_tate_a = 0;

s16 Em30_me_yoko_a = 0;

s8 Em30_me_tate_d = 0;

s8 Em30_me_yoko_d = 0;

ObjMoveFunc Em30_Move_type[] = {
    Em30_Move_type00,
    Em30_Move_type00,
    Em30_Move_type00,
    Em30_Move_type00,
    Em30_Move_type00,
    Em30_Move_type05,
};

ObjFunc Em30_mv_br_type00[] = {
    Em30_mv00_br,
    Em30_mv01_br,
    Em30_mv02_br,
    Em30_mv03_br,
    Em30_mv04_br,
    Em30_mv05_br,
    Em30_mv06_br,
    Em30_mv02_br,
    Em30_mv07_br,
    Em30_mv08_br,
    Em30_mv09_br,
    Em30_mv0a_br,
    Em30_mv0b_br,
    Em30_mv0c_br,
};

ObjMoveFunc Em30_mv_type00[] = {
    Em30_mv00,
    Em30_mv01,
    Em30_mv02,
    Em30_mv03,
    Em30_mv04,
    Em30_mv05,
    Em30_mv06,
    Em30_mv02,
    Em30_mv07,
    Em30_mv08,
    Em30_mv09,
    Em30_mv0a,
    Em30_mv0b,
    Em30_mv0c,
};

ObjFunc Em30_mv_br_type01[] = {};

ObjMoveFunc Em30_mv_type01[] = {};

s16 Em30_dir[] = {
    0, 0,
};

s16 Em30_dir303[] = {
    3072, 3072, 0, 1024, 1024,
};

s8 Em30_iki[] = {
    12, 23, 35, 43, 51, 60, 66, 71, 75, 79, 82, 86, 89, 92, 94, 96,
    97, 98, 99, 100, 99, 98, 97, 96, 94, 92, 89, 87, 85, 83, 80, 78,
    75, 72, 68, 65, 62, 58, 54, 49, 44, 39, 34, 29, 24, 19, 13, 7,
    0, -6, -15, -11, -26, -30, -32, -34, -35, -35, -34, -31, -25, -20, -10, 0,
};

u8 Em30_kuchi_mv09[][2] = {
    { 0, 5 },
    { 1, 4 },
    { 2, 0x28 },
    { 1, 4 },
    { 0, 2 },
    { 0xFF, 0 },
};

u8 Em30_kuchi_mv09_01[][2] = {
    { 0, 5 },
    { 1, 4 },
    { 2, 0x40 },
    { 1, 4 },
    { 0, 2 },
    { 0xFF, 0 },
};

void (*Em30_san_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr) = {
    Em30_san_mv00,
    Em30_san_mv01,
    Em30_san_mv02,
};

u8 Em30_Dm_cnt[] = {
    1, 4, 4, 4, 0xA, 0x14, 6, 7, 0xA, 0xA, 0x14, 6, 4, 0x14, 1, 0,
    0x14, 2, 0, 0,
};

ObjMoveFunc Pldamage_Em30_tbl[] = {
    Em30_pldm00,
    Em30_pldm00,
};

ObjMoveFunc Pldie_Em30_tbl[] = {
    Em30_pldie00,
};

void (*Em30_core_me_sa_tbl[])(ENEMY_WORK *pEm, PARTS_W *pP_ptr) = {
    Em30_core_mv00,
    Em30_core_mv01,
    Em30_core_mv02,
    NULL,
    NULL,
};

/* The object's frame: its way to the player, or to a point of Em30_dest while it flees (EM30_ETC_FLEEING); its
   timers, its routine, the turn of part 3 toward the player, the eye, its sounds and its collision. */
void Em130(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR Dv = *(VECTOR *)&G.Player.M.t;
    s16 Dir;
    PARTS_W *pP_ptr;

    if (pEm->Free.em30.Etc_flg & EM30_ETC_FLEEING) {
        if (G.Room_no != 3) {
            Dv.v.x = Em30_dest[pEm->Free.em30.Nige & 0xF][0];
            Dv.v.z = Em30_dest[pEm->Free.em30.Nige & 0xF][1];
        } else {
            Dv.v.x = Em30_dest303[pEm->Free.em30.Nige & 0xF][0];
            Dv.v.z = Em30_dest303[pEm->Free.em30.Nige & 0xF][1];
        }
    }
    Root_ck(pEm, &Dv.v, 0, 0);
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em30.Etc_flg & EM30_ETC_DM_DECAY) {
            if (--pEm->Free.em30.Dm_timer0 == 0xFF) {
                if (pEm->Free.em30.Dm_cnt != 0) {
                    pEm->Free.em30.Dm_cnt--;
                }
                pEm->Free.em30.Dm_timer0 = 0xF;
                if (pEm->Free.em30.Dm_cnt == 0) {
                    pEm->Free.em30.Etc_flg &= ~EM30_ETC_DM_DECAY;
                }
            }
        }
        if (pEm->Free.em30.Etc_flg & EM30_ETC_LOW_LIFE) {
            pEm->Free.em30.Etc_flg |= EM30_ETC_ANGRY;
        }
        if (pEm->Free.em30.At_timer != 0) {
            pEm->Free.em30.At_timer--;
        }
        if (pEm->Free.em30.Fire_c != 0) {
            pEm->Free.em30.Fire_c--;
        }
        pEm->Free.em30.Iki_timer = (pEm->Free.em30.Iki_timer + 1) & 0x3F;
        Em30_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Em30_mgdm(pEm);
        pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir.y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800) {
            Dir -= 0xFFF;
        }
        pP_ptr = &pEm->pSin_parts_ptr[3];
        pP_ptr->Cdir.y += Dir;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= Dir;
        Em30_core_me_mv(pEm, &pEm->pSin_parts_ptr[4]);
        Em30_core_me_sa(pEm, &pEm->pSin_parts_ptr[4]);
        if (!(pEm->Free.em30.Etc_flg & EM30_ETC_NO_SEQ_SOUND)) {
            Em_seq_sound(pEm);
        }
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
}

void Em30_after(void) {

}

/* Sets the object up: its fields, the routine tables at pPldamage_Em/pPldie_Em, the parts parented to other parts,
   and the step for its kind (Type & EM_TYPE_NUMBER_MASK). */
void Em30_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv; // never used
    u8 Me4[][15] = { { 14, 19, 22, 24, 25, 26, 27, 35, 36, 37, 38, 39, 40, 42, 50 } };
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;
    u32 i;
    u32 pTmp; /* one temporary for the swap of every field */

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->Life = 0x1F4;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = 0x190;
    }
    pEm->D_life_u = -0x7E;
    pEm->D_life_c = -0x7E;
    pEm->D_life_d = -0x7E;
    pEm->Neck_no = 3;
    pEm->Neck_flg = 0;
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Free.neck.Add_dir_y = 0x20;
    pP_ptr->Free.neck.Add_dir_z = 0x20;
    pP_ptr->Free.neck.L_rot_y = 0x264;
    pP_ptr->Free.neck.L_rot_z = 0x138;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pEm->Free.em30.Dm_timer0 = 0;
    pEm->Free.em30.Dm_cnt = 0;
    pEm->Free.em30.At_timer = 0;
    pEm->Free.em30.Iki_timer = 0;
    pEm->Free.em30.Me_r_0 = 0;
    pEm->Free.em30.Me_r_1 = 0;
    pEm->Free.em30.Mg_rout0 = 0;
    pEm->Free.em30.Fire_c = 0;
    Em30_me_tate = 0;
    Em30_me_yoko = 0;
    Em30_me_tate_mv = 0;
    Em30_me_yoko_mv = 0;
    Em30_me_tate_a = 0;
    Em30_me_yoko_a = 0;
    Em30_me_tate_d = 0;
    Em30_me_yoko_d = 0;
    pEm->Atd[0].Ofs_y = -0x5DC;
    pEm->Free.em30.Etc_flg = 0;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x320;
    pEm->Atd[0].At_h = 0x5DC;
    pEm->Atd[0].At_d = 0x320;
    pEm->Atd[0].W = 0x320;
    pEm->Atd[0].D = 0x320;
    pEm->Eff_at_r = 0x1F4;
    pEm->anim.w = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    Joint_move(pEm, Kan, Seq, 0x100);
    Kage_work_set(&pEm->pKage_work, 0, 0x02BC0320, 0, &pEm->pSin_parts_ptr->Workm.t);
    G.pPldamage_Em[pEm->Id - 0x10] = Pldamege_Em130;
    G.pPldie_Em[pEm->Id - 0x10] = Pldie_Em130;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
    pEm->pSin_parts_ptr[16].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    pP_ptr = &pEm->pSin_parts_ptr[17];
    pO_ptr = &pEm->pSin_parts_ptr[6];
    pP_ptr->Be_flg = 0;
    pP_ptr->pSuper = &pO_ptr->Workm;
    pP_ptr->M.t.y = 0x86;
    pP_ptr->M.t.z = 0x1E;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr->M.t.x = 0xC;
    pP_ptr->Cdir.x = -0xC8;
    pP_ptr->Cdir.y = 0;
    pP_ptr->Cdir.z = 0;
    RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
    pEm->pSin_parts_ptr[18].Be_flg = 0;
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM30_TYPE_WALKS) {
        pEm->Routine_1 = 1;
        return;
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == 3) {
        pEm->Routine_1 = 0xC;
        pEm->Type &= EM_TYPE_FLAGS_MASK;
        return;
    }
    pEm->Routine_1 = 0xA;
    pEm->Parts0_pos_y = 0xEB8;
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pEm->Type |= EM_TYPE_NO_TARGET;
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    pP_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    pP_ptr->pSa_dat_head[3].weight = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);
    i = 0x10;
    pP_ptr = pEm->pSin_parts_ptr;
    do {
        i--;
        pP_ptr->Be_flg |= PARTS_BE_SCALE;
        pP_ptr->Size.x = 0xC28;
        pP_ptr->Size.y = 0xEB8;
        pP_ptr->Size.z = 0xC28;
        pP_ptr++;
    } while (i != 0);
    pEm->pSin_parts_ptr[1].Be_flg &= ~PARTS_BE_SCALE;
    pEm->pSin_parts_ptr[2].Be_flg &= ~PARTS_BE_SCALE;
    pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_SCALE;
    pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_SCALE;
    pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_SCALE;
    pP_ptr = &pEm->pSin_parts_ptr[16];
    pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    pTmp = (s32) pP_ptr->block.tex_files;
    pO_ptr = &pEm->pSin_parts_ptr[6];
    pP_ptr->block.tex_files = pO_ptr->block.tex_files;
    pO_ptr->block.tex_files = (s32 *) pTmp;
    pTmp = (s32) pP_ptr->block.tex_handles;
    pP_ptr->block.tex_handles = pO_ptr->block.tex_handles;
    pO_ptr->block.tex_handles = (s32 *) pTmp;
    pTmp = pP_ptr->block.vtx_buf;
    pP_ptr->block.vtx_buf = pO_ptr->block.vtx_buf;
    pO_ptr->block.vtx_buf = pTmp;
    pTmp = (s32) pP_ptr->block.model;
    pP_ptr->block.model = pO_ptr->block.model;
    pO_ptr->block.model = (ModelHeader *) pTmp;
    pTmp = pP_ptr->block.tex_cols;
    pP_ptr->block.tex_cols = pO_ptr->block.tex_cols;
    pO_ptr->block.tex_cols = pTmp;
    pTmp = pP_ptr->block.tex_rows;
    pP_ptr->block.tex_rows = pO_ptr->block.tex_rows;
    pO_ptr->block.tex_rows = pTmp;
    pTmp = pP_ptr->block.prim_color;
    pP_ptr->block.prim_color = pO_ptr->block.prim_color;
    pO_ptr->block.prim_color = pTmp;
    pTmp = (s32) pP_ptr->block.mesh;
    pP_ptr->block.mesh = pO_ptr->block.mesh;
    pO_ptr->block.mesh = (PartMesh *) pTmp;
    if (G.pEnemy[2]->Be_flg != 0) {
        pP_ptr = &pEm->pSin_parts_ptr[18];
        pO_ptr = &G.pEnemy[2]->pSin_parts_ptr[8];
        pP_ptr->pSuper = &pO_ptr->Workm;
        pP_ptr->M.t.x = 0xEB;
        pP_ptr->pOya_parts = pO_ptr;
        pP_ptr->M.t.y = -0xB7;
        pP_ptr->M.t.z = 0;
        if (G.pEnemy[2]->Id == 0x44) {
            pP_ptr->M.t.x = 0xF6;
            pP_ptr->M.t.y = -0xFB;
            pP_ptr->M.t.z = 0;
        }
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == 2) {
        PARTS_W *t = pEm->pSin_parts_ptr;

        t[17].Be_flg = PARTS_BE_ACTIVE;
        pEm->Routine_1 = 0xB;
        pP_ptr = &t[17];
        t[17].Be_flg |= PARTS_BE_SCALE;
        pP_ptr->Size.x = 0x1000;
        pP_ptr->Size.y = 0x1000;
        pP_ptr->Size.z = 0;
        pP_ptr = &pEm->pSin_parts_ptr[18];
        pP_ptr->Be_flg = PARTS_BE_ACTIVE | PARTS_BE_SCALE | PARTS_BE_NO_JOINT_DRAW;
        pP_ptr->Size.x = 0x1000;
        pP_ptr->Size.y = 0x1000;
        pP_ptr->Size.z = 0x1000;
        pEm->Timer3 = 0;
        pP_ptr->pSa_dat_head[3].weight = 0;
        pP_ptr->pSa_dat_head[4].weight = 0x1000;
        pEm->anim.w = 0x14000000;
        pEm->Type |= EM_TYPE_NO_TARGET;
        Joint_move(pEm, Kan, Seq, 0x100);
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == EM30_TYPE_PART18_ONLY) {
        PARTS_W *t = pEm->pSin_parts_ptr;

        pP_ptr = &t[18];
        pP_ptr->pSuper = &t->Workm;
        pP_ptr->pOya_parts = pEm->pSin_parts_ptr;
        t[18].Be_flg = PARTS_BE_ACTIVE;
        pP_ptr->pSa_dat_head[3].weight = 0x1000;
        pP_ptr->pSa_dat_head[4].weight = 0;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr->M.t.x = 0;
        pP_ptr->M.t.y = 0;
        pP_ptr->M.t.z = 0;
        i = 0x10;
        pEm->Routine_1 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->pKage_work->Be_flg = 0;
        pP_ptr = pEm->pSin_parts_ptr;
        do {
            i--;
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        } while (i != 0);
    }
    if ((pEm->Type & EM_TYPE_NUMBER_MASK) == 4) {
        pEm->Routine_1 = 0xD;
        pEm->Type &= EM_TYPE_FLAGS_MASK;
    }
}

void Em30_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em30_Move_type[pEm->Type & EM_TYPE_KIND_MASK](pEm, Kan, Seq);
}

void Em30_Move_type00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em30_mv_br_type00[pEm->Routine_1](pEm);
    Em30_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

/* Nothing calls it, and both its tables are empty. */
void Em30_Move_type01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em30_mv_br_type01[pEm->Routine_1](pEm);
    Em30_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_Move_type05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em30_syoku(pEm, &pEm->pSin_parts_ptr[18]);
}

/* Decides nothing: the results of both checks are thrown away. */
void Em30_mv00_br(ENEMY_WORK *pEm) {
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x320);
}

/* Swells and shrinks without end between the two shapes: Size and height of the body, and the pose weights of parts
   1, 2, 4 and 5 (Timer3 is the direction). */
void Em30_mv00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 1;
        pEm->Timer3 = 1;
        pEm->Timer2 = 1;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x80);
        pP_ptr = pEm->pSin_parts_ptr;
        for (i = 16; i != 0; i--, pP_ptr++) {
            pP_ptr->Size.x += pEm->Timer3 * 0x23;
            pP_ptr->Size.y += pEm->Timer3 * 0x23;
            pP_ptr->Size.z += pEm->Timer3 * 0x23;
        }
        pEm->Parts0_pos_y += pEm->Timer3 * 0x10;
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSa_dat_head[3].weight -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->pSa_dat_head[3].weight -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[5];
        pP_ptr->pSa_dat_head[3].weight -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head[3].weight -= pEm->Timer3 * 200;
        pP_ptr->pSa_dat_head[4].weight += pEm->Timer3 * 200;
        if (pP_ptr->pSa_dat_head[3].weight < 0) {
            pEm->Timer3 *= -1;
        }
        if (pP_ptr->pSa_dat_head[3].weight > 0x1000) {
            pEm->Timer3 *= -1;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSa_dat_head[3].weight -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
        break;
    }
}

/* Before Em30_mv01, by the player's distance: steps back (5) or a short blow (3) when close, a swing (2 or 7) up to
   3000, the finishing blow (4) at a player who is hurt already. */
void Em30_mv01_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;
    s16 Dir1;
    s16 Dir2;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x270);
    Dir2 = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    if (Dir2 == 0 && LL < 1500) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
        if (pEm->Free.em30.At_timer < 10 && (Rnd() & 1)) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
        }
    }
    if (pEm->Free.em30.At_timer == 0 && G.Player.Damage_cnt == 0) {
        if (Dir2 == 0 && LL < 3000 && LL > 1800) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
            if ((pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) && (Rnd() & 3)) {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
            }
            if (pEm->Free.em30.Etc_flg & EM30_ETC_HIT_WALL) {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
            }
        }
        if (Dir1 == 0 && LL < 2500 && LL > 1800 && !(Rnd() & 3)) {
            *(s32 *)&pEm->Routine_0 = 0x01070000;
        }
        if (Dir2 == 0 && LL < 1800) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
        }
    }
    if (G.Player.Damage_cnt != 0 && LL < 3000) {
        *(s32 *)&pEm->Routine_0 = 0x01040000;
    }
}

/* Walks to Dest_x/z, faster while outside the area of the current cut. Once angry (EM30_ETC_ANGRY, set in Em30_mv07)
   it uses another walk. */
void Em30_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        if (pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) {
            pEm->anim.w = 0x0C001F00;
        }
        pEm->Routine_2 = 1;
        /* fallthrough */
    case 1:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338) != 0) {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (pEm->anim.b[2] >= 0x10) {
            pEm->Spd.v.x >>= 1;
        }
        if (Hit_ck_point4(&pEm->M.t, G.Cccut) == 0) {
            pEm->Spd.v.x += 0x28;
        }
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            if (!(Rnd() & 3)) {
                Snd_se_enem(7, pEm);
            }
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

void Em30_mv02_br(ENEMY_WORK *pEm) {

}

/* Move: swing. Em30_mv02_ikari has the hokan flag, the move number and the blend weight of each swing. */
void Em30_mv02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    u8 Em30_mv02_end[2] = { 0x1E, 0x14 };
    u16 Em30_mv02_ikari[4][3] = { { 0xF, 0, 0x100 }, { 3, 0x21, 0x400 }, { 0xF, 0, 0x100 }, { 3, 0x11, 0x400 } };
    u8 Ck;
    s16 Dir;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = (Em30_mv02_ikari[pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY][1] << 16) + 0x04000000 +
                          (Em30_mv02_ikari[pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY][0] << 8);
            if (pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) {
                Snd_se_enem(3, pEm);
            }
            pEm->Routine_2 = 1;
            pEm->Timer2 = 0;
            if (pEm->Routine_1 == 7) {
                pEm->anim.w = (Em30_mv02_ikari[(pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) + 2][1] << 16) + 0x0B000000 +
                              (Em30_mv02_ikari[(pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) + 2][0] << 8);
                pEm->Timer2 = 1;
                pEm->Free.em30.Etc_flg &= ~EM30_ETC_HIT_WALL;
            }
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Timer3 = 0;
            pEm->Timer1 = 0;
            /* fallthrough */
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (pEm->anim.b[2] != 0) {
                pEm->Spd.v.x >>= 1;
                pEm->Spd.v.z >>= 1;
            }
            if (Joint_move(pEm, Kan, Seq, Em30_mv02_ikari[pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY][2]) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Free.em30.At_timer = pEm->Timer1 + 0x1E;
            }
            Add_speedXZ(pEm, 0);
            if (pEm->anim.b[1] >= 6 && pEm->anim.b[1] < Em30_mv02_end[pEm->Timer2] && pEm->Timer3 == 0) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
                if (pEm->L_pl >= 0xED9 ||
                    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x52C) != 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                    pEm->Free.em30.At_timer = 0xA;
                    if (!(Rnd() & 3)) {
                        *(s32 *)&pEm->Routine_0 = 0x01080000;
                    }
                }
            }
            if (pEm->Timer2 == 0) {
                if (pEm->anim.b[1] == 0x2E && (pEm->Timer3 == 0 || !(Rnd() & 3))) {
                    pEm->anim.w = (Em30_mv02_ikari[pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY][0] << 8) + 0x08000000;
                    pEm->Timer3 = 1;
                }
            } else if (pEm->anim.b[1] == 0x1E && pEm->Timer3 == 0) {
                pEm->anim.w = (Em30_mv02_ikari[pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY][0] << 8) + 0x08000000;
                pEm->Timer3 = 1;
            }
            if (*pEm->pNow_seq & EM30_SEQ_HIT_MASK) {
                Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
                if (pEm->Timer3 != 0) {
                    if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) != 0) {
                        pEm->Cdir.y += 0x80;
                    }
                }
                Sv0.x = 0x1F4;
                Sv0.y = 0x183;
                Sv0.z = 0;
                Sv1.x = 0x44C;
                Sv1.y = 0x183;
                Sv1.z = 0;
                Em30_hand(pEm, &M);
                if ((L_pos_ckXZM(&M, &G.Player.M.t, 0x384, &Sv0) != 0 ||
                    L_pos_ckXZM(&M, &G.Player.M.t, 0x384, &Sv1) != 0) && G.Player.Damage_cnt == 0) {
                    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z) - 0x400;
                    Ck = (((G.Player.Cdir.y - Dir) + 0x400) & 0xFFF) < 0x800;
                    if (pEm->Timer3 != 0) {
                        Ck ^= 1;
                        Dir -= 0x800;
                    }
                    Pl_life_down(0x1E, 1);
                    if (pEm->Timer2 == 0) {
                        *(s32 *)&G.Player.Routine_0 = ((Ck + 4) << 16) + 0x02000000;
                        if (Ck == 0) {
                            G.Player.Cdir.y = Dir + 0x800;
                        }
                    } else {
                        *(s32 *)&G.Player.Routine_0 = ((Ck + 4) << 16) + 0x02000000;
                        if (Ck == 0 && pEm->Timer3 == 0) {
                            *(s32 *)&G.Player.Routine_0 = 0x02050100;
                            G.Player.anim.b[0] = 5;
                            G.Player.anim.b[1] = 5;
                            G.Player.anim.b[2] = 3;
                            G.Player.Spd.v.x = 0x96;
                            G.Player.Spd.v.y = 0;
                            G.Player.Spd.v.z = 0;
                        } else if (pEm->Timer3 != 0 && Ck == 0) {
                            G.Player.Cdir.y = Dir + 0x800;
                        }
                    }
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer3 = 1;
                    pEm->Free.em30.Etc_flg &= ~EM30_ETC_ANGRY;
                    Snd_se_enem(6, pEm);
                    pEm->Timer1 = 0xF;
                    rumble_add_motor0(2, 0);
                    rumble_add_motor1(6, 0xFA, 0);
                }
                Sv0.x = 0x320;
                Sv0.y = 0x183;
                Sv0.z = 0;
                ApplyMatrixSV(&M, &Sv0, &Sv0);
                M.t.x += Sv0.x;
                M.t.y += 0x96 + Sv0.y;
                M.t.z += Sv0.z;
                Sca_get_ground(&M.t, 0x190, SCA_ID_STOPS_PLAYER, 1);
                if (Ground_in_flg != 0) {
                    pP_ptr = &pEm->pSin_parts_ptr[6];
                    *(s32 *)&pEm->Routine_0 = 0x01060000;
                    pEm->Free.em30.At_timer = 0x1E;
                    Sv0.x = 0x320;
                    Sv0.y = 0x183;
                    Sv0.z = 0;
                    pP_ptr->Workm = M;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.x -= (Rnd() & 0x7F) - 0x40;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.y -= Rnd() - 0x80;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                    Sv0.z -= (Rnd() & 0x7F) - 0x40;
                    Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                }
            }
            break;
    }
}

void Em30_mv03_br(ENEMY_WORK *pEm) {

}

/* The short blow: while the animation's hit frames last, a player within reach of the hand (part 6) is hurt
   (Pl_life_down 20) and knocked over; then it walks on. */
void Em30_mv03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x02000F00;
        if (pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) {
            pEm->anim.w = 0x020A0F00;
        }
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 = 1;
        /* fallthrough */
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em30.At_timer = 0xF;
        }
        Add_speedXZ(pEm, 0);
        if (*pEm->pNow_seq & EM30_SEQ_HIT_MASK) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            Sv0.x = 0x1F4;
            Sv0.y = 0x183;
            Sv0.z = 0;
            Sv1.x = 0x3E8;
            Sv1.y = 0x183;
            Sv1.z = 0;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            if ((L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 0x320, &Sv0) != 0 ||
                 L_pos_ckXZM(&pP_ptr->Workm, &G.Player.M.t, 0x320, &Sv1) != 0) && G.Player.Damage_cnt == 0) {
                Pl_life_down(0x14, 1);
                G.Player.anim.b[0] = 5;
                G.Player.anim.b[1] = 5;
                G.Player.anim.b[2] = 3;
                G.Player.Spd.v.x = 0x96;
                G.Player.Spd.v.y = 0;
                G.Player.Spd.v.z = 0;
                G.Player.pEnemy_ptr = pEm;
                G.Player.Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                *(s32 *)&G.Player.Routine_0 = 0x02050100;
                pEm->Free.em30.Etc_flg &= ~EM30_ETC_ANGRY;
                Snd_se_enem(6, pEm);
                rumble_add_motor0(2, 0);
                rumble_add_motor1(6, 0xFA, 0);
            }
        }
        break;
    }
}

void Em30_mv04_br(ENEMY_WORK *pEm) {

}

/* Move: finishing blow. Walks up to the player, kills it with one blow, strikes the body once more and
   walks off. */
void Em30_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    u32 LL;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x01001F00;
            if (pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) {
                pEm->anim.w = 0x0C001F00;
            }
            pEm->Routine_2 = 1;
            pEm->Timer0 = 0x3C;
            pEm->Timer1 = 0x5A;
            pEm->Timer3 = 0;
            /* fallthrough */
        case 1:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            Spd_get(pEm, Kan, Seq, 1);
            if (pEm->anim.b[2] > 0x14) {
                pEm->Spd.v.x >>= 1;
            }
            Joint_move(pEm, Kan, Seq, 0x80 | LATE_BACKWARD);
            LL = pEm->L_pl;
            if (LL > 0x960) {
                pEm->Spd.v.x >>= 1;
            }
            if (pEm->Timer0 == 0 || --pEm->Timer0 == 0) {
                if (LL > 0x7D0) {
                    if (LL < 0xCE4 && Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100) == 0) {
                        pEm->Routine_2 = 2;
                    }
                }
            }
            if (LL > 0x7D0 && LL < 0xCE4 && Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100) == 0) {
                pEm->Timer3 = 1;
            }
            if (--pEm->Timer1 == -1) {
                if (pEm->Timer3 == 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                    if (!(Rnd() & 1)) {
                        *(s32 *)&pEm->Routine_0 = 0x01080000;
                    }
                } else {
                    pEm->Routine_2 = 2;
                }
                pEm->Free.em30.At_timer = 0xA;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            pEm->anim.w = 0x06000F00;
            if (pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) {
                pEm->anim.b[1] = 0xA;
            }
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Routine_2 = 3;
            pEm->Timer3 = 0;
            /* fallthrough */
        case 3:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                pEm->Routine_2 = 4;
                if (pEm->Timer3 == 0) {
                    *(s32 *)&pEm->Routine_0 = 0x01010000;
                    pEm->Free.em30.At_timer = 0xA;
                    if (!(Rnd() & 1)) {
                        *(s32 *)&pEm->Routine_0 = 0x01080000;
                    }
                }
            }
            Add_speedXZ(pEm, 0);
            if (*pEm->pNow_seq & EM30_SEQ_HIT_MASK) {
                Em30_hand(pEm, &M);
                if (*pEm->pNow_seq & SEQ_MARK_1) {
                    Sca_get_ground(&M.t, 0xC8, SCA_ID_STOPS_PLAYER, 1);
                    if (Ground_in_flg != 0) {
                        pP_ptr = &pEm->pSin_parts_ptr[6];
                        *(s32 *)&pEm->Routine_0 = 0x01060000;
                        pEm->Free.em30.At_timer = 0x1E;
                        Sv0.x = 0x320;
                        Sv0.y = 0x183;
                        Sv0.z = 0;
                        pP_ptr->Workm = M;
                        Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                        Sv0.x -= (Rnd() & 0x7F) - 0x40;
                        Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                        Sv0.y -= Rnd() - 0x80;
                        Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                        Sv0.z -= (Rnd() & 0x7F) - 0x40;
                        Esp_call(0x01061FA0, pEm->Cdir.y, &pP_ptr->Workm, &Sv0);
                        return;
                    }
                }
                Sv0.x = 0x12C;
                Sv0.y = 0x183;
                Sv0.z = 0;
                Sv1.x = 0x44C;
                Sv1.y = 0x183;
                Sv1.z = 0;
                if ((L_pos_ckXZM(&M, &G.Player.M.t, 0x258, &Sv0) != 0 ||
                    L_pos_ckXZM(&M, &G.Player.M.t, 0x258, &Sv1) != 0) && G.Player.Life >= 0) {
                    Pl_life_down(0x1F4, 0);
                    G.Player.pEnemy_ptr = pEm;
                    G.System_flg |= SYS_CRITICAL_DEATH;
                    G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(s32 *)&G.Player.Routine_0 = 0x06000000;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer3 = 1;
                    pEm->Free.em30.Etc_flg &= ~EM30_ETC_ANGRY;
                    Snd_se_enem(1, pEm);
                }
            }
            break;
        case 4:
            pEm->anim.w = 0x01001F00;
            pEm->Routine_2 = 5;
            pEm->Timer0 = 0x3C;
            /* fallthrough */
        case 5:
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            Spd_get(pEm, Kan, Seq, 1);
            if (pEm->anim.b[2] > 0x14) {
                pEm->Spd.v.x >>= 1;
            }
            Joint_move(pEm, Kan, Seq, 0x80 | LATE_BACKWARD);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 6;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 6:
            pEm->anim.w = 0x06000F00;
            pEm->Routine_2 = 7;
            pEm->Timer3 = 0;
            /* fallthrough */
        case 7:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                pEm->Routine_2 = 8;
            }
            if (*pEm->pNow_seq & SEQ_MARK_2) {
                if (pEm->Timer3 == 0) {
                    Snd_se_enem(1, pEm);
                    pEm->Timer3 = 1;
                    Esp_call(0x21000, pEm->Cdir.y, &G.Player.pSin_parts_ptr->Workm, NULL);
                    Esp_call(0x21000, pEm->Cdir.y, &G.Player.pSin_parts_ptr[8].Workm, NULL);
                }
            }
            Add_speedXZ(pEm, 0);
            break;
        case 8:
            pEm->Routine_2 = 9;
            pEm->anim.w = 0x13001F00;
            /* fallthrough */
        case 9:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->anim.b[2] = 0x1C;
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
            Add_speedXZ(pEm, 0);
            break;
        case 10:
            pEm->anim.w = 0x01001F00;
            pEm->Routine_2 = 0xB;
            /* fallthrough */
        case 11:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x20);
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x80);
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Before Em30_mv05: back to walking (1) once the player is ahead and over 2500 away. */
void Em30_mv05_br(ENEMY_WORK *pEm) {
    SVECTOR Sv; // never used
    VECTOR V;
    MATRIX M;
    u32 LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x5F4);
    Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x338);
    if ((s16)Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) == 0 && LL > 2500) {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
}

/* Steps back from the player, facing them: the walk played in reverse for 60 frames. */
void Em30_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        if (pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY) {
            pEm->anim.w = 0x0C001F00;
        }
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x3C;
        /* fallthrough */
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        Spd_get(pEm, Kan, Seq, 1);
        if (pEm->anim.b[2] > 20) {
            pEm->Spd.v.x >>= 1;
        }
        Joint_move(pEm, Kan, Seq, 0x80 | LATE_BACKWARD);
        Add_speedXZ(pEm, 0);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    }
}

void Em30_mv06_br(ENEMY_WORK *pEm) {

}

/* Its blow hit a wall. Staggers, then walks on, grows angry (Em30_mv07) or strikes at once (Em30_mv04, step 2);
   EM30_ETC_HIT_WALL makes the next swing the second kind. */
void Em30_mv06(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x07000200;
        pEm->Routine_2 = 1;
        pEm->Free.em30.Etc_flg |= EM30_ETC_HIT_WALL;
        /* fallthrough */
    case 1:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em30.At_timer = 0x28;
            if (!(Rnd() & 1)) {
                *(s32 *)&pEm->Routine_0 = 0x01080000;
            }
            if (!(Rnd() & 1) && G.Player.Damage_cnt == 0 &&
                Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100) == 0) {
                *(s32 *)&pEm->Routine_0 = 0x01040200;
            }
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

void Em30_mv07_br(ENEMY_WORK *pEm) {

}

/* Turns to the player and grows angry: EM30_ETC_ANGRY stays set until a blow lands. Angry, it has another walk and
   starts its swings further into the animation. */
void Em30_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x11000700;
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x40);
        pEm->Free.em30.Etc_flg |= EM30_ETC_ANGRY;
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em30.At_timer = 0xA;
            pEm->Free.em30.Etc_flg |= EM30_ETC_ANGRY;
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

void Em30_mv08_br(ENEMY_WORK *pEm) {

}

/* Beaten, it leaves: goes to the nearest point of Em30_dest (Em30_dest303 in room 3), turns to the wall by
   Em30_dir, plays its last animation there with Life -1 and stays. */
void Em30_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 i;
    s32 x;
    s32 z;
    u32 L;
    u32 LL;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x0E001F00;
        pEm->Routine_2 = 1;
        if (G.Room_no != 3) {
            i = 2;
            LL = 0x7FFFFFFF;
            do {
                x = pEm->M.t.x - Em30_dest[i - 1][0];
                z = pEm->M.t.z - Em30_dest[i - 1][1];
                L = SquareRoot0(x * x + z * z);
                if (L < LL) {
                    LL = L;
                    pEm->Free.em30.Nige = i - 1;
                }
            } while (--i != 0);
        } else {
            i = 5;
            LL = 0x7FFFFFFF;
            do {
                x = pEm->M.t.x - Em30_dest303[i - 1][0];
                z = pEm->M.t.z - Em30_dest303[i - 1][1];
                L = SquareRoot0(x * x + z * z);
                if (L < LL) {
                    LL = L;
                    pEm->Free.em30.Nige = i - 1;
                }
            } while (--i != 0);
        }
        pEm->Free.em30.Etc_flg |= EM30_ETC_FLEEING;
        /* fallthrough */
    case 1:
        if (G.Room_no != 3) {
            i = 2;
            do {
                if (Hani_ck(&pEm->M.t, Em30_hani[i - 1]) != 0) {
                    pEm->Routine_2 = 2;
                    pEm->Timer1 = Em30_dir[i - 1];
                }
            } while (--i != 0);
        } else {
            i = 5;
            do {
                if (Hani_ck(&pEm->M.t, Em30_hani303[i - 1]) != 0) {
                    pEm->Routine_2 = 2;
                    pEm->Timer1 = Em30_dir303[i - 1];
                }
            } while (--i != 0);
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        pEm->Life = 0;
        break;
    case 2:
        Goto01(pEm, pEm->Timer1, 0x20);
        if (G.Room_no == 3) {
            if (Goto01_ck(pEm, pEm->Timer1, 0x10) == 0 && (pEm->Sca_info.w & SCA_HIT_WALL)) {
                pEm->Routine_2 = 3;
                pEm->Be_flg |= EM_BE_THROUGH_WALLS;
            }
        } else {
            if (Goto01_ck(pEm, pEm->Timer1, 0x10) == 0 && (pEm->Sca_info.w & SCA_HIT_WALL) &&
                pEm->M.t.x >= -0x2133) {
                pEm->Routine_2 = 3;
                pEm->Be_flg |= EM_BE_THROUGH_WALLS;
            }
        }
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        pEm->Life = 0;
        break;
    case 3:
        pEm->anim.w = 0x10001F00;
        pEm->Routine_2 = 4;
        pEm->Life = -1;
        /* fallthrough */
    case 4:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            pEm->Routine_2 = 5;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 5:
        break;
    }
}

void Em30_mv09_br(ENEMY_WORK *pEm) {

}

/* The scene where it changes shape, started by EM30_SCE_START: walks in, swaps the models of parts 6 and 16, grows
   to full size with blood from part 2, opens the eye and then fights. */
void Em30_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    u32 i;
    u32 pTmp;

    if (pEm->Routine_2 < 4) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
        Sa_parts_allmv(pEm, pP_ptr);
    }
    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x0E001F00;
            pEm->Timer0 = 0x78;
            pEm->Neck_flg |= NECK_AHEAD_Y;
            if (pEm->Sce_free0 & EM30_SCE_START) {
                pEm->Routine_2 = 1;
            }
            break;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x80);
            Add_speedXZ(pEm, 0);
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 2;
                pEm->Timer0 = 0x50;
                pEm->Timer1 = 5;
                pEm->anim.w = 0x12001F00;
                pEm->Timer3 = 0;
                pEm->Timer2 = 1;
            }
            break;
        case 2:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
                pEm->Routine_2 = 3;
                pEm->Timer0 = 0x5A;
                pEm->Timer1 = 5;
                pEm->anim.w = 0x0F001F00;
                pEm->Timer2 = 1;
            }
            Add_speedXZ(pEm, 0);
            if (pEm->anim.b[1] == 0x76) {
                PARTS_W *pO_ptr = &pEm->pSin_parts_ptr[6];

                pP_ptr = &pEm->pSin_parts_ptr[16];
                pTmp = (s32) pP_ptr->block.tex_files;
                pP_ptr->block.tex_files = pO_ptr->block.tex_files;
                pO_ptr->block.tex_files = (s32 *) pTmp;
                pTmp = (s32) pP_ptr->block.tex_handles;
                pP_ptr->block.tex_handles = pO_ptr->block.tex_handles;
                pO_ptr->block.tex_handles = (s32 *) pTmp;
                pTmp = pP_ptr->block.vtx_buf;
                pP_ptr->block.vtx_buf = pO_ptr->block.vtx_buf;
                pO_ptr->block.vtx_buf = pTmp;
                pTmp = (s32) pP_ptr->block.model;
                pP_ptr->block.model = pO_ptr->block.model;
                pO_ptr->block.model = (ModelHeader *) pTmp;
                pTmp = pP_ptr->block.tex_cols;
                pP_ptr->block.tex_cols = pO_ptr->block.tex_cols;
                pO_ptr->block.tex_cols = pTmp;
                pTmp = pP_ptr->block.tex_rows;
                pP_ptr->block.tex_rows = pO_ptr->block.tex_rows;
                pO_ptr->block.tex_rows = pTmp;
                pTmp = pP_ptr->block.prim_color;
                pP_ptr->block.prim_color = pO_ptr->block.prim_color;
                pO_ptr->block.prim_color = pTmp;
                pTmp = (s32) pP_ptr->block.mesh;
                pP_ptr->block.mesh = pO_ptr->block.mesh;
                pO_ptr->block.mesh = (PartMesh *) pTmp;
            }
            break;
        case 3:
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 4;
                pEm->Free.em30.K_timer = 0;
                pEm->Free.em30.K_seq = 0;
                pEm->Free.em30.K_zan = 0;
            }
            if (pEm->Timer0 < 0x28) {
                pP_ptr = &pEm->pSin_parts_ptr[2];
                pP_ptr->pSa_dat_head[3].weight += pEm->Timer1 * pEm->Timer2;
                pEm->Timer1 += 5;
                pEm->Timer2 *= -1;
                Sa_parts_allmv(pEm, pP_ptr);
            }
            break;
        case 4:
            i = 0x10;
            pP_ptr = pEm->pSin_parts_ptr;
            pEm->Parts0_pos_y = 0x1000;
            do {
                pP_ptr->Size.x += 0x1E;
                pP_ptr->Size.y += 0xA;
                pP_ptr->Size.z += 0x1E;
                if (pP_ptr->Size.z > 0x1000) {
                    pP_ptr->Be_flg &= ~PARTS_BE_SCALE;
                }
                pP_ptr++;
                i--;
            } while (i != 0);
            if (pEm->anim.b[1] == 0xF) {
                pP_ptr = &pEm->pSin_parts_ptr[2];
                Sv.x = 0x64;
                Sv.y = 0;
                Sv.z = -0xC8;
                Esp_call(0x1000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                Sv.y = -0xC8;
                Esp_call(0x11000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                Sv.y = -0x190;
                Esp_call(0xC18, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                Sv.y = -0x258;
                Esp_call(0x830, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
                Sv.y = 0xC8;
                Esp_call(0x10830, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
            }
            if (pEm->anim.b[1] > 0x14) {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                pP_ptr->pSa_dat_head[3].weight -= 0xC8;
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr = &pEm->pSin_parts_ptr[2];
                pP_ptr->pSa_dat_head[3].weight -= 0xC8;
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->pSa_dat_head[3].weight -= 0xC8;
                pP_ptr->pSa_dat_head[4].weight += 0xC8;
                if (pP_ptr->pSa_dat_head[3].weight < 0) {
                    pP_ptr->pSa_dat_head[3].weight = 0;
                    pP_ptr->pSa_dat_head[4].weight = 0x1000;
                }
                Sa_parts_allmv(pEm, pP_ptr);
            }
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->pSa_dat_head[3].weight += pEm->Timer1 * pEm->Timer2;
            pEm->Timer2 *= -1;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[5];
            pP_ptr->pSa_dat_head[3].weight -= 0x64;
            if (pP_ptr->pSa_dat_head[3].weight < 0) {
                pP_ptr->pSa_dat_head[3].weight = 0;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            Sa_parts_offset_allmv(pEm, pP_ptr);
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
                pEm->Routine_2 = 5;
                pEm->anim.w = 0x13001F00;
                pEm->Timer0 = 0x5A;
                pEm->Timer3 = 0xA;
                pEm->Free.em30.Iki_timer = 0;
                pEm->Neck_flg &= ~NECK_AHEAD_Y;
            }
            Add_speedXZ(pEm, 0);
            Em30_kuchi_mv(pEm, &pEm->pSin_parts_ptr[3], Em30_kuchi_mv09_01);
            break;
        case 5:
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 6;
                Em30_me_tate_d = 0;
                Em30_me_yoko_d = 0;
                pEm->Free.em30.K_timer = 0;
                pEm->Free.em30.K_seq = 0;
                pEm->Free.em30.K_zan = 0;
                pEm->Free.em30.Etc_flg |= EM30_ETC_NO_SEQ_SOUND;
            }
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->pSa_dat_head[3].weight = -Em30_iki[pEm->Free.em30.Iki_timer] * 5;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->pSa_dat_head[3].weight = -Em30_iki[pEm->Free.em30.Iki_timer] * 5;
            Sa_parts_allmv(pEm, pP_ptr);
            if (pEm->Timer1 > 0) {
                pP_ptr = &pEm->pSin_parts_ptr[2];
                pP_ptr->pSa_dat_head[3].weight += pEm->Timer1 * pEm->Timer2;
                pEm->Timer1 -= 0xA;
                pEm->Timer2 *= -1;
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Timer0 < 0x46) {
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->pSa_dat_head[4].weight -= pEm->Timer3 * 0xA;
                pEm->Timer3++;
                if (pP_ptr->pSa_dat_head[4].weight < 0) {
                    pP_ptr->pSa_dat_head[4].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Timer0 == 0x28) {
                Em30_me_tate_d = -0xA;
                Em30_me_yoko_d = 0xE;
            }
            if (pEm->Timer0 == 0xA) {
                Em30_me_tate_d = -0xA;
                Em30_me_yoko_d = -0xE;
            }
            break;
        case 6:
            Spd_get(pEm, Kan, Seq, 0);
            pEm->anim.b[2] = 0x1C;
            Joint_move(pEm, Kan, Seq, 0x80);
            if (pEm->anim.b[1] == 0x32) {
                pEm->Routine_2 = 7;
                pEm->anim.w = 0x13001F00;
                pEm->Free.em30.K_timer = 0;
                pEm->Free.em30.K_seq = 0;
            }
            Add_speedXZ(pEm, 0);
            Sa_parts_offset_allmv(pEm, &pEm->pSin_parts_ptr[5]);
            Em30_kuchi_mv(pEm, &pEm->pSin_parts_ptr[3], Em30_kuchi_mv09);
            break;
        case 7:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
                pEm->Type &= ~EM_TYPE_NO_TARGET;
                pEm->Free.em30.Etc_flg &= ~EM30_ETC_NO_SEQ_SOUND;
            }
            Add_speedXZ(pEm, 0);
            Sa_parts_offset_allmv(pEm, &pEm->pSin_parts_ptr[5]);
            Em30_kuchi_mv(pEm, &pEm->pSin_parts_ptr[3], Em30_kuchi_mv09);
            break;
    }
}

void Em30_mv0a_br(ENEMY_WORK *pEm) {

}

/* Move: event drop part, then the work every step shares: the eye, the last part and the breathing. */
void Em30_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;

    switch (pEm->Routine_2) {
        case 0:
            i = 0x10;
            pEm->anim.w = 0x14000000;
            pEm->Timer2 = 0x3C;
            pEm->Routine_2 = 1;
            pEm->Free.em30.Dm_timer0 = 0;
            pEm->Free.em30.Dm_cnt = 0;
            pP_ptr = &pEm->pSin_parts_ptr[18];
            pP_ptr->Timer0 = 0;
            pP_ptr->Timer1 = 0;
            pP_ptr = pEm->pSin_parts_ptr;
            do {
                i--;
                pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
                pP_ptr++;
            } while (i != 0);
            pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[10].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[11].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[12].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[13].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[14].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pEm->pSin_parts_ptr[15].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            pP_ptr = &pEm->pSin_parts_ptr[4];
            pP_ptr->pSa_dat_head[3].weight = 0;
            pP_ptr->pSa_dat_head[4].weight = 0x1000;
            Sa_parts_allmv(pEm, pP_ptr);
            /* fallthrough */
        case 1:
            pEm->Spd.v.z = 0;
            pEm->Spd.v.x = pEm->Timer2 >> 2;
            if (pEm->Sce_free0 & EM30_SCE_START) {
                pEm->Routine_2 = 2;
                pEm->Timer3 = 1;
            }
            break;
        case 2:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x100);
            pP_ptr = &pEm->pSin_parts_ptr[17];
            pP_ptr->Size.z += 0x199;
            pP_ptr->pSa_dat_head[3].weight = 0x1000 - pEm->Timer3 * 0x1000;
            pP_ptr->pSa_dat_head[4].weight = pEm->Timer3 * 0x1000;
            Sa_parts_allmv(pEm, pP_ptr);
            pEm->Timer3 = (pEm->Timer3 + 1) & 1;
            break;
        case 3:
            pEm->Timer0 = 0x2D;
            pEm->Routine_2 = 4;
            pEm->Timer1 = 0x80;
            pEm->Timer2 = 6;
            pEm->Timer0 = 0;
            /* fallthrough */
        case 4:
            pP_ptr = &pEm->pSin_parts_ptr[17];
            pP_ptr->pSa_dat_head[3].weight -= pEm->Timer1;
            Sa_parts_allmv(pEm, pP_ptr);
            if (--pEm->Timer2 == -1) {
                pEm->Timer2 = 6;
                pEm->Timer1 *= -1;
            }
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 5;
                pEm->Timer0 = 0;
            }
            break;
        case 5:
            pP_ptr = &pEm->pSin_parts_ptr[17];
            if (pEm->Timer0 >= 0x10) {
                pP_ptr->Size.z += 0x14;
                pP_ptr->pSa_dat_head[3].weight -= 0x200;
                Sa_parts_allmv(pEm, pP_ptr);
            } else {
                pP_ptr->pSa_dat_head[3].weight += 0x100;
                Sa_parts_allmv(pEm, pP_ptr);
                pP_ptr->Size.z -= 0x14;
            }
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 6;
                pEm->Timer0 = 0x1E;
                pEm->Timer1 = 0;
                pEm->Free.em30.Dm_timer0 = 1;
                pEm->Free.em30.Dm_cnt = 0;
                pP_ptr = &pEm->pSin_parts_ptr[18];
                pP_ptr->Timer0 = 0;
                pP_ptr->Timer1 = 0;
            }
            break;
        case 6:
            pP_ptr = &pEm->pSin_parts_ptr[17];
            pP_ptr->pSa_dat_head[4].weight += 0x100;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr->Cdir.x += pEm->Timer1;
            pEm->Timer1 += 3;
            if (pEm->Timer0 < 5) {
                pEm->Timer1 -= 6;
            }
            RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
            if (--pEm->Timer0 == -1) {
                pP_ptr = &pEm->pSin_parts_ptr[17];
                pP_ptr->Be_flg |= PARTS_BE_OWN_WORKM | PARTS_BE_OWN_VIEW;
                pP_ptr->Cdir.x = 0x258;
                pP_ptr->Cdir.y = 0;
                pP_ptr->Cdir.z = 0x400;
                RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
                MulMatrix(&pP_ptr->Workm, &pP_ptr->M);
                pP_ptr->Workm.t.x = -0x3543;
                pP_ptr->Workm.t.z = -0x4450;
                pEm->Timer3 = 1;
                if (G.pEnemy[2]->Id == 0x44) {
                    pP_ptr->Workm.t.x = -0x51BA;
                    pP_ptr->Workm.t.z = -0x61BC;
                    pEm->Timer3 = 0;
                }
                pEm->Routine_2 = 7;
                pEm->Timer0 = 0x1E;
                pEm->Timer2 = 3;
                pEm->anim.w = 0x1F00;
                if (pEm->Timer3 != 0) {
                    pP_ptr->Workm.t.y -= 0x7D0;
                }
            }
            break;
        case 7:
            Joint_move(pEm, Kan, Seq, 0x80);
            {
                s16 top;

                pP_ptr = &pEm->pSin_parts_ptr[17];
                pP_ptr->Cdir.x = pEm->Timer1;
                pP_ptr->Cdir.y = 0;
                pP_ptr->Cdir.z = 0;
                pEm->Timer1 -= 2;
                RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
                MulMatrix2(&pP_ptr->M, &pP_ptr->Workm);
                pP_ptr->Workm.t.y += pEm->Timer0;
                pEm->Timer0 += 9;
                top = pEm->Timer3 != 0 ? 0x96 : 0;
                if (top < pP_ptr->Workm.t.y) {
                    pP_ptr->Workm.t.y = top;
                    pEm->Timer0 = -(pEm->Timer0 >> 3);
                    if (--pEm->Timer2 == -1) {
                        pEm->Routine_2 = 8;
                        pEm->Timer0 = 8;
                        pEm->anim.w = 0x01001F00;
                        pEm->Timer3 = 0;
                        pEm->Timer2 = 0;
                    }
                    pP_ptr->pSa_dat_head[4].weight -= 0x100;
                }
            }
            pP_ptr->pSa_dat_head[4].weight -= 0x100;
            Sa_parts_allmv(pEm, pP_ptr);
            pEm->Spd.v.x = -0x14;
            pEm->Spd.v.z = 0;
            Add_speedXZ(pEm, 0);
            break;
        case 8:
            pP_ptr = &pEm->pSin_parts_ptr[17];
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 9;
                pEm->Timer0 = 8;
            }
            pP_ptr->pSa_dat_head[4].weight += 0x40;
            Sa_parts_allmv(pEm, pP_ptr);
            if (pEm->Sce_free0 & EM30_SCE_CUE_2) {
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->pSa_dat_head[4].weight -= pEm->Timer3 * 0xA;
                if (pEm->Timer3 < 0x5A) {
                    pEm->Timer3++;
                }
                if (pP_ptr->pSa_dat_head[4].weight < 0) {
                    pP_ptr->pSa_dat_head[4].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Sce_free0 & EM30_SCE_WALK) {
                Spd_get(pEm, Kan, Seq, 0);
                Joint_move(pEm, Kan, Seq, 0x80);
                Add_speedXZ(pEm, 0);
            }
            break;
        case 9:
            pP_ptr = &pEm->pSin_parts_ptr[17];
            pP_ptr->pSa_dat_head[4].weight -= 0x40;
            if (--pEm->Timer0 == -1) {
                pEm->Routine_2 = 8;
                pEm->Timer0 = 8;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            if (pEm->Sce_free0 & EM30_SCE_CUE_2) {
                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->pSa_dat_head[4].weight -= pEm->Timer3 * 0xA;
                if (pEm->Timer3 < 0x5A) {
                    pEm->Timer3++;
                }
                if (pP_ptr->pSa_dat_head[4].weight < 0) {
                    pP_ptr->pSa_dat_head[4].weight = 0;
                }
                Sa_parts_allmv(pEm, pP_ptr);
            }
            if (pEm->Sce_free0 & EM30_SCE_WALK) {
                Spd_get(pEm, Kan, Seq, 0);
                Joint_move(pEm, Kan, Seq, 0x80);
                Add_speedXZ(pEm, 0);
            }
            break;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_TO_SIDE_1) {
        Em30_me_tate_d = -0xA;
        Em30_me_yoko_d = 0xE;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_TO_SIDE_2) {
        Em30_me_tate_d = -0xA;
        Em30_me_yoko_d = -0xE;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_STRAIGHT) {
        Em30_me_tate_d = 0;
        Em30_me_yoko_d = 0;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_SHUTS) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head[4].weight += pEm->Timer2 * 0xA;
        if (pEm->Timer2 < 0x5A) {
            pEm->Timer2++;
        }
        if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
            pP_ptr->pSa_dat_head[4].weight = 0x1000;
        }
        Sa_parts_allmv(pEm, pP_ptr);
    }
    Em30_san(pEm, &pEm->pSin_parts_ptr[18]);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Runs part 18's step, Dm_timer0 in Em30_san_tbl. */
void Em30_san(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    Em30_san_tbl[pEm->Free.em30.Dm_timer0](pEm, pP_ptr);
}

/* Step 0: part 18 is not drawn. */
void Em30_san_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
}

/* Step 1: part 18 flickers between two poses with effect 0 at each turn, then narrows to nothing and is hidden. */
void Em30_san_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR Sv;

    switch (pEm->Free.em30.Dm_cnt) {
    case 0:
        pP_ptr->Timer0 = 0x1000;
        pEm->Free.em30.Dm_cnt = 1;
        pP_ptr->Timer2 = 1;
        pP_ptr->Timer3 = (Rnd() & 3) + 1;
        pP_ptr->Timer1 = 0x1E;
        pP_ptr->Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        /* fallthrough */
    case 1:
        if (--pP_ptr->Timer1 == -1) {
            pEm->Free.em30.Dm_cnt = 2;
            pP_ptr->Timer1 = 0x3C;
        }
        break;
    case 2:
        pP_ptr->Size.x -= 0x14;
        if (--pP_ptr->Timer1 == -1) {
            pEm->Free.em30.Dm_cnt = 3;
        }
        break;
    case 3:
        pP_ptr->Size.x -= 0x200;
        if (pP_ptr->Size.x < 0) {
            pEm->Free.em30.Dm_cnt = 4;
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        }
        break;
    case 4:
        break;
    }
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - pP_ptr->Timer0;
    pP_ptr->pSa_dat_head[4].weight = pP_ptr->Timer0;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr->Timer0 += pP_ptr->Timer2 * 0x400;
    Sv.x = 0x10;
    Sv.y = 0x70;
    Sv.z = 0;
    if (pEm->Free.em30.Dm_cnt < 4) {
        if (--pP_ptr->Timer3 == -1) {
            pP_ptr->Timer2 *= -1;
            pP_ptr->Timer3 = (Rnd() & 3) + 1;
            Esp_call((Rnd() + 0xDDC) | 0x140000, 0, &pP_ptr->Workm, &Sv);
        }
        if (pP_ptr->Timer0 < 0) {
            pP_ptr->Timer2 = 1;
            pP_ptr->Timer3 = (Rnd() & 3) + 1;
            pP_ptr->Timer0 += pP_ptr->Timer2 * 0x400;
            Esp_call((Rnd() + 0xDDC) | 0x140000, 0, &pP_ptr->Workm, &Sv);
        }
        if (pP_ptr->Timer0 > 0x1000) {
            pP_ptr->Timer2 = -1;
            pP_ptr->Timer3 = (Rnd() & 3) + 1;
            pP_ptr->Timer0 += pP_ptr->Timer2 * 0x400;
            Esp_call((Rnd() + 0xDDC) | 0x140000, 0, &pP_ptr->Workm, &Sv);
        }
    }
}

void Em30_san_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {

}

void Em30_mv0b_br(ENEMY_WORK *pEm) {

}

/* A walk led by the script through Sce_free0: EM30_SCE_START, then EM30_SCE_CUE_2 plays the room's animation 0 and
   EM30_SCE_WALK lets it walk on. */
void Em30_mv0b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        pEm->Timer0 = 0x3C;
        pEm->Neck_flg = 0;
        if (pEm->Sce_free0 & EM30_SCE_START) {
            pEm->Routine_2 = 1;
        }
        break;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        if (pEm->Sce_free0 & EM30_SCE_CUE_2) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        Kan = pEm->pRoom_kan_t_ptr;
        Seq = pEm->pRoom_seq_t_ptr;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        if (pEm->Sce_free0 & EM30_SCE_WALK) {
            pEm->Routine_2 = 4;
        }
        break;
    case 4:
        pEm->anim.w = 0x01001F00;
        pEm->Timer0 = 0x3C;
        pEm->Routine_2 = 5;
        /* fallthrough */
    case 5:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        break;
    }
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_mv0c_br(ENEMY_WORK *pEm) {

}

/* The scripted walk with only parts 4 to 6 and 10 to 15 drawn. Sce_free0: EM30_SCE_START and EM30_SCE_CUE_2 as in
   Em30_mv0b, EM30_SCE_WALK walks on, EM30_SCE_STAND stands, EM30_SCE_EYE_OPENS and EM30_SCE_EYE_SHUTS open and
   close the eye, EM30_SCE_EYE_TO_SIDE_1, EM30_SCE_EYE_TO_SIDE_2 and EM30_SCE_EYE_STRAIGHT turn it. */
void Em30_mv0c(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01001F00;
        pEm->Timer0 = 0x3C;
        pEm->Neck_flg = 0;
        pEm->Timer3 = 0;
        pEm->Timer2 = 0;
        if (pEm->Sce_free0 & EM30_SCE_START) {
            pEm->Routine_2 = 1;
        }
        i = 16;
        pP_ptr = pEm->pSin_parts_ptr;
        for (; i != 0; i--) {
            pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            pP_ptr++;
        }
        pEm->pSin_parts_ptr[4].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[5].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[6].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[10].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[11].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[12].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[13].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[14].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pEm->pSin_parts_ptr[15].Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head[3].weight = 0;
        pP_ptr->pSa_dat_head[4].weight = 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        break;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        if (pEm->Sce_free0 & EM30_SCE_CUE_2) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        pEm->anim.w = 0x1F00;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        Kan = pEm->pRoom_kan_t_ptr;
        Seq = pEm->pRoom_seq_t_ptr;
        Spd_get(pEm, Kan, Seq, 0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        break;
    case 4:
        pEm->anim.w = 0x01001F00;
        pEm->Timer0 = 0x3C;
        if (pEm->Sce_free0 & EM30_SCE_WALK) {
            pEm->Routine_2 = 5;
        }
        break;
    case 5:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        if (pEm->Sce_free0 & EM30_SCE_STAND) {
            pEm->Routine_2 = 6;
            pEm->anim.w = 0;
            Joint_move(pEm, Kan, Seq, 0x80);
        }
        break;
    case 6:
        break;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_OPENS) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head[4].weight -= pEm->Timer3 * 0xA;
        if (pEm->Timer3 < 0x5A) {
            pEm->Timer3++;
        }
        if (pP_ptr->pSa_dat_head[4].weight < 0) {
            pP_ptr->pSa_dat_head[4].weight = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_TO_SIDE_1) {
        Em30_me_tate_d = -0xA;
        Em30_me_yoko_d = 0xE;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_TO_SIDE_2) {
        Em30_me_tate_d = -0xA;
        Em30_me_yoko_d = -0xE;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_STRAIGHT) {
        Em30_me_tate_d = 0;
        Em30_me_yoko_d = 0;
    }
    if (pEm->Sce_free0 & EM30_SCE_EYE_SHUTS) {
        pP_ptr = &pEm->pSin_parts_ptr[4];
        pP_ptr->pSa_dat_head[4].weight += pEm->Timer2 * 0xA;
        if (pEm->Timer2 < 0x5A) {
            pEm->Timer2++;
        }
        if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
            pP_ptr->pSa_dat_head[4].weight = 0x1000;
        }
        Sa_parts_allmv(pEm, pP_ptr);
    }
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->pSa_dat_head[3].weight = 0x1000 - Em30_iki[pEm->Free.em30.Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
}

void Em30_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Dir;

    if (pEm->Routine_2 == 0) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        Sv.x = 0;
        Sv.y = Dir;
        Sv.z = 0;
        RotMatrix(&Sv, &M);
        Sv.x = 0x64;
        Sv.y = 0x100 - Rnd() * 2;
        Sv.z = 0x80 - Rnd();
        if (pEm->Damage_no % 3 == 0) {
            Sv.x = 0x64;
            Sv.y = 0x3BC - Rnd() * 2;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.x += pP_ptr->Workm.t.x;
        Sv.y += pP_ptr->Workm.t.y;
        Sv.z += pP_ptr->Workm.t.z;
        if (pEm->Routine_1 != 0x10) {
            Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Dir, &gIdentityMatrix, &Sv);
            Sv.y -= (Rnd() & 0x3F) - 0x40;
            Esp_call(Rnd() * 8 + 0x17D0, Dir, &gIdentityMatrix, &Sv);
            if (pEm->Routine_1 != 1) {
                Snd_se_enem(8, pEm);
            }
        }
        pEm->Free.em30.Me_r_0 = 1;
        pEm->Free.em30.Me_r_1 = 0;
        if (pEm->Damage_no < 3) {
            if (pEm->Routine_1 == 9) {
                Em30_bomdm(pEm);
            }
            if (pEm->Routine_1 == 0x11) {
                em30_spawn_rocket_hit(pEm);
            }
            if (pEm->Routine_1 == 0xA) {
                Em30_firedm(pEm);
            }
            if (pEm->Routine_1 == 0xB) {
                Em30_ryudm(pEm);
            }
        }
        if (pEm->Routine_1 == 0x10 && pEm->Free.em30.Fire_c == 0) {
            Em30_firedm(pEm);
            pEm->Free.em30.Fire_c = 0x2D;
        }
        if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
            pEm->Free.em30.Mg_rout0 = 1;
        }
        if (pEm->Routine_1 == 0xE) {
            Em30_spdm(pEm);
        }
        if (!(pEm->Free.em30.Etc_flg & EM30_ETC_LOW_LIFE) && pEm->Life < 200) {
            pEm->Free.em30.Dm_cnt = 0x32;
            pEm->Free.em30.Etc_flg |= EM30_ETC_LOW_LIFE;
        }
        if (pEm->Free.em30.Etc_flg & EM30_ETC_FLINCHING) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            Em30_dm00(pEm, Kan, Seq);
            return;
        }
        if (!(pEm->Free.em30.Etc_flg & EM30_ETC_ANGRY)) {
            if (pEm->Routine_1 == 9) {
                pEm->Free.em30.Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1] >> 1;
                if (pEm->Damage_no < 3) {
                    pEm->Free.em30.Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1] >> 1;
                }
            } else {
                pEm->Free.em30.Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1];
            }
            if (!(pEm->Free.em30.Etc_flg & EM30_ETC_DM_DECAY)) {
                pEm->Free.em30.Etc_flg |= EM30_ETC_DM_DECAY;
                pEm->Free.em30.Dm_timer0 = 0xF;
            }
        }
        if (pEm->Free.em30.Dm_cnt < 12) {
            *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
            Em30_Move(pEm, Kan, Seq);
            return;
        }
        pEm->Free.em30.Dm_cnt = 0;
        pEm->Free.em30.Dm_timer0 = 0;
        pEm->Free.em30.Etc_flg &= ~EM30_ETC_DM_DECAY;
    }
    Em30_dm00(pEm, Kan, Seq);
}

/* Staggers back in one of two animations, by whether it faces the same way as the player, then goes to move 8. */
void Em30_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = ((0xA - Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) << 0x18) + 0x300;
        pEm->Routine_2 = 1;
        pEm->Free.em30.Etc_flg |= EM30_ETC_FLINCHING;
        if (pEm->Routine_1 == 0xB) {
            Snd_se_enem(0, pEm);
        }
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01080000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Free.em30.Etc_flg &= ~EM30_ETC_FLINCHING;
            Snd_se_enem(7, pEm);
        }
        Add_speedXZ(pEm, 0);
        break;
    }
}

/* Fire damage: effect 5 on parts 2, 0, 5 and 15. */
void Em30_firedm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

/* Acid damage: effect 4 on parts 0, 2, 3 (twice), 5, 7, 10 and 15. */
void Em30_ryudm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[7];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

/* Blast damage: effect 5, then effect 4, on parts 2, 0 and 15. */
void Em30_bomdm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1000) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x13E8) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x830) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x830) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[15];
    Esp_call((Rnd() * 4 + 0x448) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

void em30_spawn_rocket_hit(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x3AF8) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x2770) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[5];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[8];
    Esp_call((Rnd() * 4 + 0x1FA0) | 0x05040000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Esp_call((Rnd() * 4 + 0x17D0) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, 0);
}

/* The Spark Shot's damage: effect 6 scattered around parts 0, 1, 2 (twice), 4, 7 and 13, and effect 4 on parts 1, 4
   and 10. */
void Em30_spdm(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[2];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0xFE28 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[2];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x17D0) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[0];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x1BB8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[7];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Sv.x = 0x80 - Rnd();
    Sv.y = 0x80 - Rnd();
    Sv.z = 0x80 - Rnd();
    Esp_call((Rnd() * 8 + 0x13E8) | 0x06000000, pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[1];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[10];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    Esp_call((Rnd() * 4 + 0x1000) | 0x040F0000, pEm->Cdir.y, &pP_ptr->Workm, NULL);
}

/* Eight effects along a line from the object: state 1 takes the direction to the player, then each frame of state 2
   steps Mg_timer0 and places the points Sv1, Sv1 + Sv2, ... Sv1 + 7 * Sv2, every other one with random jitter. */
void Em30_mgdm(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    SVECTOR Sv2;
    MATRIX M;
    s16 Dir;
    PARTS_W *pP_ptr;

    switch (pEm->Free.em30.Mg_rout0) {
        case 1:
            pEm->Free.em30.Mg_rout0 = 2;
            pEm->Free.em30.Mg_timer0 = 0;
            pEm->Free.em30.Mg_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z,
                                                      G.Player.M.t.x, G.Player.M.t.z);
            /* fallthrough */
        case 2:
            Sv0.x = 0;
            Dir = pEm->Free.em30.Mg_dir;
            Sv0.z = 0;
            Sv0.y = Dir;
            RotMatrix(&Sv0, &M);
            Sv0.x = -(pEm->Free.em30.Mg_timer0 * 100);
            Sv0.y = 200;
            ApplyMatrixSV(&M, &Sv0, &Sv1);
            Sv0.x = -100;
            Sv0.y = -500;
            Sv0.z = 0;
            if (pEm->Damage_no % 3 == 0) {
                Sv0.y = 500;
            }
            ApplyMatrixSV(&M, &Sv0, &Sv2);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            Sv0.x = pEm->M.t.x + Sv1.x;
            Sv0.y = pP_ptr->Workm.t.y + Sv1.y;
            Sv0.z = pEm->M.t.z + Sv1.z;
            Esp_call((0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            if (pEm->Free.em30.Mg_timer0 == 1) {
                Esp_call(0x217D0, Dir + 0x800, &gIdentityMatrix, &Sv0);
                Esp_call(0x20C18, Dir + 0x800, &gIdentityMatrix, &Sv0);
            }
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 1);
            Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 1);
            Esp_call((0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 3 - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 3 - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 2);
            Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 2);
            Esp_call((0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 5 - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 5 - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 6;
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 6;
            Esp_call((0x65C - pEm->Free.em30.Mg_timer0 * 0x24 - Rnd()) | 0x10000, Dir, &gIdentityMatrix, &Sv0);
            pEm->Free.em30.Mg_timer0++;
            Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 7 - (Rnd() - 0x80);
            Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 7 - (Rnd() - 0x80);
            Esp_call(((1 - (Rnd() & 1)) << 16) | (0x65C - pEm->Free.em30.Mg_timer0 * 0x1E - Rnd()), Dir,
                     &gIdentityMatrix, &Sv0);
            if (pEm->Free.em30.Mg_timer0++ > 0x10) {
                pEm->Free.em30.Mg_rout0 = 0;
            }
            break;
        case 0:
            break;
    }
}

void Em30_dm01(void) {

}

void Em30_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    MATRIX M;
    PARTS_W *pP_ptr;
    s16 Dir;

    if ((pEm->Free.em30.Etc_flg & EM30_ETC_LIFE_OUT) && pEm->Routine_2 == 0) {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z);
        Sv.x = 0;
        Sv.y = Dir;
        Sv.z = 0;
        RotMatrix(&Sv, &M);
        Sv.x = 0x64;
        Sv.y = 0x100 - Rnd() * 2;
        Sv.z = 0x80 - Rnd();
        if (pEm->Damage_no % 3 == 0) {
            Sv.x = 0x64;
            Sv.y = 0x3BC - Rnd() * 2;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.x += pP_ptr->Workm.t.x;
        Sv.y += pP_ptr->Workm.t.y;
        Sv.z += pP_ptr->Workm.t.z;
        if (pEm->Routine_1 != 0x10) {
            Esp_call((Rnd() * 8 + 0x17D0) | 0x10000, Dir, &gIdentityMatrix, &Sv);
            Sv.y -= (Rnd() & 0x3F) - 0x40;
            Esp_call(Rnd() * 8 + 0x17D0, Dir, &gIdentityMatrix, &Sv);
            if (pEm->Routine_1 != 1) {
                Snd_se_enem(8, pEm);
            }
        }
        if (pEm->Damage_no < 3) {
            if (pEm->Routine_1 == 9) {
                Em30_bomdm(pEm);
            }
            if (pEm->Routine_1 == 0x11) {
                em30_spawn_rocket_hit(pEm);
            }
            if (pEm->Routine_1 == 0xA) {
                Em30_firedm(pEm);
            }
            if (pEm->Routine_1 == 0xB) {
                Em30_ryudm(pEm);
            }
        }
        if (pEm->Routine_1 == 0xE) {
            Em30_spdm(pEm);
        }
        if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
            pEm->Free.em30.Mg_rout0 = 1;
        }
        if (pEm->Routine_1 == 0x10) {
            Em30_firedm(pEm);
        }
        *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
        if ((u16)*(s16 *)&pEm->Routine_0 == 0x109) {
            Em30_mv08(pEm, Kan, Seq);
            return;
        }
    }
    Em30_die00(pEm, Kan, Seq);
}

/* Life is gone but it is not dead: staggers, turns on the player and swings twice more (Pl_life_down 30 each), then
   leaves (Em30_mv08). */
void Em30_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    MATRIX M;
    s16 Dir;
    u8 Ck;

    pEm->Life = 0;
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = ((0xA - Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) << 0x18) + 0x300;
        pEm->Free.em30.Me_r_0 = 2;
        pEm->Routine_2 = 1;
        pEm->Free.em30.Me_r_1 = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Free.em30.Etc_flg |= EM30_ETC_ANGRY | EM30_ETC_LIFE_OUT;
        Em_dead_flg_on(pEm);
        if (pEm->Damage_no < 3) {
            if (pEm->Routine_1 == 9) {
                Em30_bomdm(pEm);
            }
            if (pEm->Routine_1 == 0x11) {
                em30_spawn_rocket_hit(pEm);
            }
            if (pEm->Routine_1 == 0xA) {
                Em30_firedm(pEm);
            }
            if (pEm->Routine_1 == 0xB) {
                Em30_ryudm(pEm);
            }
        }
        if (pEm->Routine_1 == 0xE) {
            Em30_spdm(pEm);
        }
        if (pEm->Routine_1 == 5 || pEm->Routine_1 == 6) {
            pEm->Free.em30.Mg_rout0 = 1;
        }
        /* fallthrough */
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->anim.w = 0x11000700;
            pEm->Routine_2 = 2;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 2:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        Spd_get(pEm, Kan, Seq, 0);
        Add_speedXZ(pEm, 0);
        if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
            pEm->anim.w = 0x04210300;
            pEm->Routine_2 = 3;
            Spd_get(pEm, Kan, Seq, 0);
            pEm->Timer3 = 0;
            Snd_se_enem(3, pEm);
        }
        break;
    case 3:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01090000;
        }
        Add_speedXZ(pEm, 0);
        if (pEm->anim.b[1] == 0x2E && pEm->Timer3 == 0) {
            pEm->anim.w = 0x08000300;
            pEm->Timer3 = 1;
        }
        if (*pEm->pNow_seq & EM30_SEQ_HIT_MASK) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
            if (pEm->Timer3 != 0 &&
                Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x400) != 0) {
                pEm->Cdir.y += 0x80;
            }
            Sv0.x = 0x1F4;
            Sv0.y = 0x183;
            Sv0.z = 0;
            Sv1.x = 0x44C;
            Sv1.y = 0x183;
            Sv1.z = 0;
            Em30_hand(pEm, &M);
            if ((L_pos_ckXZM(&M, &G.Player.M.t, 0x384, &Sv0) != 0 ||
                L_pos_ckXZM(&M, &G.Player.M.t, 0x384, &Sv1) != 0) && G.Player.Damage_cnt == 0) {
                Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x, G.Player.M.t.z) - 0x400;
                Ck = (((G.Player.Cdir.y - Dir) + 0x400) & 0xFFF) < 0x800;
                if (pEm->Timer3 != 0) {
                    Ck ^= 1;
                    Dir -= 0x800;
                }
                Pl_life_down(0x1E, 1);
                *(s32 *)&G.Player.Routine_0 = ((Ck + 4) << 0x10) + 0x02000000;
                if (Ck == 0) {
                    G.Player.Cdir.y = Dir + 0x800;
                }
                G.Player.pEnemy_ptr = pEm;
                G.Player.Damage_cnt |= DAMAGE_NO_HIT;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                Snd_se_enem(6, pEm);
            }
        }
        break;
    }
}

/* Routine_0 4: runs Pldamage_Em30_tbl, the table of a player it hits, by its own Routine_1. */
void Em30_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em30_sce00(void) {

}

void Em30_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The player's routine when hit by it, by the player's Routine_1. */
void Pldamege_Em130(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player's routine when hit by it: one animation, by Routine_1 (0 or 1), then back to moving. */
void Em30_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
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

/* As Em28_pldm01: thrown back, then slowed to a stop. Called by nothing. */
void Em30_pldm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x01060300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 0x320;
        pEm->Spd.v.z = 0;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        Snd_se_stad(0x04010001, &pEm->M.t);
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Spd.v.x -= 0x96;
        if (pEm->Spd.v.x < 0x12C) {
            pEm->Spd.v.x = 0x12C;
        }
        break;
    case 2:
        pEm->anim.w = 0x02000300;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Spd.v.x -= 0x14;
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

/* The player's death by it: the one routine of Pldie_Em30_tbl. */
void Pldie_Em130(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldie_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player's death by it: animation 7 with its rumble, blood from parts 0 and 8 for ten frames, parts 0 and 8
   coloured from frame 5. */
void Em30_pldie00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x07000300;
        pEm->Routine_2 = 1;
        G.Status_flg |= STATUS_NO_MENU;
        pEm->Neck_flg = NECK_OFF;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        G.Player.Life = -1;
        Esp_call(0x21000, pEm->Cdir.y, &pEm->pSin_parts_ptr[8].Workm, 0);
        Snd_se_stad(0x04020001, &pEm->M.t);
        rumble_add_motor0(2, 0);
        rumble_add_motor1(0xA, 0xFA, 0);
        rumble_add_motor1_ramp(0x1E, 0xFA, 0x50, 0xA);
        rumble_add_motor0(2, 0x37);
        rumble_add_motor0(3, 0x3C);
        rumble_add_motor0(3, 0x42);
        rumble_add_motor0(8, 0x4B);
        rumble_add_motor1(0x1E, 0x78, 0x2D);
        rumble_add_motor1_ramp(0x1E, 0x78, 0, 0x4B);
        rumble_add_motor1(5, 0xFA, 0xAA);
        rumble_add_motor1_ramp(0x3C, 0xFA, 0, 0xAF);
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] == 0x17) {
            Snd_se_stad(0x04030001, &pEm->M.t);
        }
        if (pEm->anim.b[1] < 10) {
            pP_ptr = &pEm->pSin_parts_ptr[0];
            Esp_call(((Rnd() & 1) << 0x10) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, 0);
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Esp_call(((Rnd() & 1) << 0x10) | 0x1000, pEm->Cdir.y, &pP_ptr->Workm, 0);
        }
        if (pEm->anim.b[1] == 5) {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            pP_ptr->Free.color.Color1 = 0x40;
            pP_ptr->Free.color.Color2 = 0x202030;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Free.color.Color1 = 0x80;
            pP_ptr->Free.color.Color2 = 0x101030;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
        }
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->Routine_2 = 2;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        }
        break;
    case 2:
        break;
    }
}

/* Eases the eye (Em30_me_tate up and down, Em30_me_yoko across) toward Em30_me_tate_d and Em30_me_yoko_d
   with the speeds Em30_me_tate_mv and Em30_me_yoko_mv, keeps both within -0x11..0x14, and scrolls the
   eye's texture on the part by the change. Me3 and Me4 are never used. */
void Em30_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    u8 Me3[][7] = { { 6, 48, 55, 59, 62, 64, 79 } };   /* unused */
    u8 Me4[][15] = { { 14, 19, 22, 24, 25, 26, 27, 35, 36, 37, 38, 39, 40, 42, 50 } };  /* unused */
    s16 Tmp_t = Em30_me_tate_a;
    s16 Tmp_y = Em30_me_yoko_a;

    if (Em30_me_tate > Em30_me_tate_d) {
        Em30_me_tate_a = -1;
    }
    if (Em30_me_tate < Em30_me_tate_d) {
        Em30_me_tate_a = 1;
    }
    if (Em30_me_yoko > Em30_me_yoko_d) {
        Em30_me_yoko_a = -1;
    }
    if (Em30_me_yoko < Em30_me_yoko_d) {
        Em30_me_yoko_a = 1;
    }
    if (-Em30_me_tate_a == Tmp_t) {
        Em30_me_tate_mv = Em30_me_tate_mv * 2 / 3;
    }
    if (-Em30_me_yoko_a == Tmp_y) {
        Em30_me_yoko_mv = Em30_me_yoko_mv * 2 / 3;
    }
    if (Em30_me_tate == Em30_me_tate_d && abs_s32(Em30_me_tate_mv) < 3) {
        Em30_me_tate = Em30_me_tate_d;
        Em30_me_tate_a = 0;
        Em30_me_tate_mv = 0;
    }
    if (Em30_me_yoko == Em30_me_yoko_d && abs_s32(Em30_me_yoko_mv) < 3) {
        Em30_me_yoko = Em30_me_yoko_d;
        Em30_me_yoko_a = 0;
        Em30_me_yoko_mv = 0;
    }
    Em30_me_tate_mv += Em30_me_tate_a;
    Em30_me_yoko_mv += Em30_me_yoko_a;
    Tmp_t = Em30_me_tate;
    Tmp_y = Em30_me_yoko;
    Em30_me_tate += Em30_me_tate_mv;
    Em30_me_yoko += Em30_me_yoko_mv;
    if (Em30_me_tate > 0x14) {
        Em30_me_tate = 0x14;
    }
    if (Em30_me_tate < -0x11) {
        Em30_me_tate = -0x11;
    }
    if (Em30_me_yoko > 0x14) {
        Em30_me_yoko = 0x14;
    }
    if (Em30_me_yoko < -0x11) {
        Em30_me_yoko = -0x11;
    }
    Tmp_t = Em30_me_tate - Tmp_t;
    Tmp_y = Em30_me_yoko - Tmp_y;
    part_scroll_texcoords(pP_ptr, Tmp_y, Tmp_t, gEyeTexColumn);
}

/* Steps through a table of (value, frames) byte pairs: K_seq is the step, K_timer the frames left and
   K_zan the value now. A value of 0xFF stops it, frames of 0xFF start it over. a, b and c are never used. */
void Em30_kuchi_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u8 (*pSeq)[2]) {
    s8 a[5] = { 4, 0x20, 0x55, 0x5C, 0x68 };
    s8 b[3] = { 2, 9, 0x16 };
    s8 c[6] = { 0, 0x2F, 0x3E, 0x43, 0x5F, 0x43 };
    u8 Zan = pSeq[pEm->Free.em30.K_seq][0];

    if (Zan != 0xFF) {
        if (pSeq[pEm->Free.em30.K_seq][1] == 0xFF) {
            pEm->Free.em30.K_timer = 0;
            pEm->Free.em30.K_seq = 0;
        } else if (pEm->Free.em30.K_timer != 0) {
            pEm->Free.em30.K_timer--;
        } else {
            pEm->Free.em30.K_timer = pSeq[pEm->Free.em30.K_seq][1];
            pEm->Free.em30.K_zan = Zan;
            pEm->Free.em30.K_seq++;
        }
    }
}

/* Runs the eye part's pose routine, Me_r_0 in Em30_core_me_sa_tbl. */
void Em30_core_me_sa(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    Em30_core_me_sa_tbl[pEm->Free.em30.Me_r_0](pEm, pP_ptr);
}

void Em30_core_mv00(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {

}

/* Me_r_0 1, after a hit: the eye shuts, looks at a random point and opens again, then Me_r_0 is 0. */
void Em30_core_mv01(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em30.Me_r_1) {
    case 0:
        pP_ptr->pSa_dat_head[4].weight += 0x400;
        if (pP_ptr->pSa_dat_head[4].weight > 0x1000) {
            pP_ptr->pSa_dat_head[4].weight = 0x1000;
            pEm->Free.em30.Me_r_1 = 1;
            pEm->Free.em30.Me_timer0 = 0;
            Em30_me_yoko_d = 0xE - Rnd() % 28;
            Em30_me_tate_d = 0xE - Rnd() % 28;
        }
        break;
    case 1:
        pP_ptr->pSa_dat_head[4].weight -= pEm->Free.em30.Me_timer0;
        pEm->Free.em30.Me_timer0 += 100;
        if (pP_ptr->pSa_dat_head[4].weight < 0) {
            pP_ptr->pSa_dat_head[4].weight = 0;
            pEm->Free.em30.Me_r_0 = 0;
            pEm->Free.em30.Me_r_1 = 0;
            Em30_me_yoko_d = 0;
            Em30_me_tate_d = 0;
        }
        break;
    }
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Me_r_0 2, once Life is gone: the eye blinks half open and jumps to random points without end. */
void Em30_core_mv02(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Free.em30.Me_r_1) {
    case 0:
        pP_ptr->pSa_dat_head[4].weight += 0x400;
        if (pP_ptr->pSa_dat_head[4].weight > 0xC00) {
            pP_ptr->pSa_dat_head[4].weight = 0xC00;
            pEm->Free.em30.Me_r_1 = 1;
            pEm->Free.em30.Me_timer0 = 0;
            pEm->Free.em30.Me_timer1 = 3;
        }
        break;
    case 1:
        pP_ptr->pSa_dat_head[4].weight -= 500;
        pEm->Free.em30.Me_timer0 += 100;
        if (--pEm->Free.em30.Me_timer1 == -1) {
            pEm->Free.em30.Me_timer1 = 3;
            pEm->Free.em30.Me_r_1 = 2;
        }
        break;
    case 2:
        pP_ptr->pSa_dat_head[4].weight += 500;
        pEm->Free.em30.Me_timer0 -= 100;
        if (--pEm->Free.em30.Me_timer1 == -1) {
            pEm->Free.em30.Me_timer1 = 3;
            pEm->Free.em30.Me_r_1 = 1;
        }
        break;
    }
    Em30_me_yoko_d = 0xE - Rnd() % 28;
    Em30_me_tate_d = 0xE - Rnd() % 28;
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Types with 5 in Type: the part swells and shrinks without end between two keys of its pose (Routine_1 1 and 2). */
void Em30_syoku(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    switch (pEm->Routine_1) {
    case 0:
        pEm->Timer0 = 0x200;
        pEm->Routine_1 = 1;
        /* fallthrough */
    case 1:
        pP_ptr->pSa_dat_head[3].weight -= pEm->Timer0;
        pP_ptr->pSa_dat_head[4].weight += pEm->Timer0;
        if (pP_ptr->pSa_dat_head[4].weight > 0x624) {
            pEm->Timer0 -= 0x40;
            if (pEm->Timer0 < 0xC0) {
                pEm->Routine_1 = 2;
                pEm->Timer0 = 0xC0;
            }
        } else {
            pEm->Timer0 += 0x40;
            if (pEm->Timer0 > 0x180) {
                pEm->Timer0 = 0x180;
            }
        }
        break;
    case 2:
        pP_ptr->pSa_dat_head[3].weight += pEm->Timer0;
        pP_ptr->pSa_dat_head[4].weight -= pEm->Timer0;
        if (pP_ptr->pSa_dat_head[4].weight < 0x200) {
            pEm->Timer0 -= 0x30;
            if (pEm->Timer0 < 0x90) {
                pEm->Routine_1 = 1;
                pEm->Timer0 = 0x100;
            }
        } else {
            pEm->Timer0 += 0x30;
            if (pEm->Timer0 > 0x100) {
                pEm->Timer0 = 0x100;
            }
        }
        break;
    }
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Works out part 6's matrix in the world into pM, through parts 0, 1, 2, 4 and 5. */
void Em30_hand(ENEMY_WORK *pEm, MATRIX *pM) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, pM);
    CompM(pM, &pP_ptr[1].M, pM);
    CompM(pM, &pP_ptr[2].M, pM);
    CompM(pM, &pP_ptr[4].M, pM);
    CompM(pM, &pP_ptr[5].M, pM);
    CompM(pM, &pP_ptr[6].M, pM);
}
