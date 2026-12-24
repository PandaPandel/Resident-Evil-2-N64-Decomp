#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "draw.h"
#include "enemy.h"
#include "gmath.h"
#include "model.h"
#include "player.h"
#include "spl.h"
#include "tm_rt.h"
#include "subpl_tbl.h"

void Spl_mv40(ENEMY_WORK *pEm);
void Spl_mv42(ENEMY_WORK *pEm);
void Spl_mv41(ENEMY_WORK *pEm);
void Spl_mv44(ENEMY_WORK *pEm);
void Spl_mv45(ENEMY_WORK *pEm);
void Spl_mv47(ENEMY_WORK *pEm);
void Spl_mv49(ENEMY_WORK *pEm);
void Spl_mv48(ENEMY_WORK *pEm);
void Spl_mv4a(ENEMY_WORK *pEm);
void Spl_mv4b(ENEMY_WORK *pEm);
void Spl_mv50(ENEMY_WORK *pEm);
void Spl_mv51(ENEMY_WORK *pEm);
void Spl_mv00(ENEMY_WORK *pEm);
void Spl_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_in40(ENEMY_WORK *pEm);
void Spl_in42(ENEMY_WORK *pEm);
void Spl_in41(ENEMY_WORK *pEm);
void Spl_in44(ENEMY_WORK *pEm);
void Spl_in45(ENEMY_WORK *pEm);
void Spl_in47(ENEMY_WORK *pEm);
void Spl_in48(ENEMY_WORK *pEm);
void Spl_in4a(ENEMY_WORK *pEm);
void Spl_in4b(ENEMY_WORK *pEm);
void Spl_in50(ENEMY_WORK *pEm);
void spl_init_kind5a(ENEMY_WORK *pEm);
void Spl_in51(ENEMY_WORK *pEm);
void Spl_in00(ENEMY_WORK *pEm);
void Spl_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Spl_dead00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Spl_routine_0[] = {
    Spl_Init,
    Spl_Auto,
    Spl_Damage,
    Spl_Die,
    Spl_Scenario,
    NULL,
    NULL,
    Spl_Dead,
    Spl_Sp_Move,
};

ObjFunc Spl_mv[] = {
    Spl_mv40,
    Spl_mv41,
    Spl_mv42,
    Spl_mv41,
    Spl_mv44,
    Spl_mv45,
    Spl_mv44,
    Spl_mv47,
    Spl_mv48,
    Spl_mv49,
    Spl_mv4a,
    Spl_mv4b,
    Spl_mv00,
    Spl_mv00,
    Spl_mv00,
    Spl_mv45,
    Spl_mv50,
    Spl_mv51,
    Spl_mv50,
    Spl_mv51,
    Spl_mv50,
    Spl_mv51,
    Spl_mv50,
    Spl_mv51,
    Spl_mv50,
    Spl_mv51,
    Spl_mv50,
    Spl_mv51,
};

ObjFunc Spl_in[] = {
    Spl_in40,
    Spl_in41,
    Spl_in42,
    Spl_in41,
    Spl_in44,
    Spl_in45,
    Spl_in44,
    Spl_in47,
    Spl_in48,
    Spl_in47,
    Spl_in4a,
    Spl_in4b,
    Spl_in00,
    Spl_in00,
    Spl_in00,
    Spl_in45,
    Spl_in50,
    Spl_in51,
    Spl_in50,
    Spl_in51,
    Spl_in50,
    Spl_in51,
    Spl_in50,
    Spl_in51,
    Spl_in50,
    Spl_in51,
    spl_init_kind5a,
    Spl_in51,
};

ObjMoveFunc Spl_dm[] = {
    Spl_dm00,
    Spl_dm00,
    Spl_dm01,
    Spl_dm01,
};

ObjMoveFunc Spl_die[] = {
    Spl_die00,
};

ObjMoveFunc Spl_dead[] = {
    Spl_dead00,
    NULL,
};

/* Each frame for a character (Id 0x40 on): the way to go (Spl_Root_ck_sys), then unless G.Stop_flg halts it
   (STOP_PARTNER the partner, STOP_ENEMIES the rest) the routine for Routine_0, the head, its kind's own part (Spl_mv),
   objects and walls. */
void Spl(ENEMY_WORK *pEm) {
    VECTOR Tv0; // never used
    SVECTOR Sv0;

    Spl_Root_ck_sys(pEm);
    if (pEm == G.pEnemy[1]) {
        if (G.Stop_flg & STOP_PARTNER) {
            return;
        }
    } else if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    Spl_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Rot_neck(pEm, pEm->Cdir.y);
    Spl_mv[pEm->Id - 0x40](pEm);
    Oba_ck_em(pEm);
    if (pEm->Id == 0x45 || pEm->Id == 0x4F) {
        Sca_ck_em(pEm, SCA_ID_STOPS_SHERRY);
    } else {
        Sca_ck_em(pEm, SCA_ID_STOPS_PARTNER);
    }
}

/* Id 0x40 after its routine: keeps part 16 where part 0 is. */
void Spl_mv40(ENEMY_WORK *pEm) {
    PARTS_W *pO = pEm->pSin_parts_ptr;

    pO[16].M = pO[0].M;
}

/* Id 0x42 after its routine: the change that SPL_TYPE_CHANGE asks for (Spl_chenge04). */
void Spl_mv42(ENEMY_WORK *pEm) {
    Spl_chenge04(pEm);
}

/* Ids 0x41 and 0x43 after their routine: with SPL_TYPE_SWAP_PART11 part 11 takes part 15's model, once; then the
   changes of Spl_chenge09 and Spl_chenge10. */
void Spl_mv41(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_SWAP_PART11) {
        PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
        PARTS_W *src = &pP_ptr[15];
        PARTS_W *dst = &pP_ptr[11];

        pEm->Type &= ~SPL_TYPE_SWAP_PART11;
        dst->block.tex_files = src->block.tex_files;
        dst->block.tex_handles = src->block.tex_handles;
        dst->block.vtx_buf = src->block.vtx_buf;
        dst->block.model = src->block.model;
        dst->block.tex_cols = src->block.tex_cols;
        dst->block.tex_rows = src->block.tex_rows;
        dst->block.prim_color = src->block.prim_color;
        dst->block.mesh = src->block.mesh;
        pP_ptr[11].Be_flg = PARTS_BE_ACTIVE;
        pP_ptr[15].Be_flg = 0;
    }
    Spl_chenge09(pEm);
    Spl_chenge10(pEm);
}

/* Ids 0x44 and 0x46 after their routine: keeps part 15 where part 0 is, then Spl_chenge05's change. */
void Spl_mv44(ENEMY_WORK *pEm) {
    PARTS_W *pO = pEm->pSin_parts_ptr;

    pO[15].M = pO[0].M;
    Spl_chenge05(pEm);
}

/* Ids 0x45 and 0x4F after their routine: swings Sherry's pendant, part 15, while COMMON_FLG_SHERRY_WEARS_PENDANT is
   on. */
void Spl_mv45(ENEMY_WORK *pEm) {
    if (Flg_ck(G.Common_flg, COMMON_FLG_SHERRY_WEARS_PENDANT)) {
        Op_PartsSort06(pEm);
    }
}

/* Id 0x47 after its routine: the change that SPL_TYPE_CHANGE asks for (Spl_chenge06). */
void Spl_mv47(ENEMY_WORK *pEm) {
    Spl_chenge06(pEm);
}

/* Id 0x49 after its routine: the change that SPL_TYPE_CHANGE asks for (Spl_chenge07). */
void Spl_mv49(ENEMY_WORK *pEm) {
    Spl_chenge07(pEm);
}

/* Id 0x48 after its routine: Spl_chenge02, which changes nothing. */
void Spl_mv48(ENEMY_WORK *pEm) {
    Spl_chenge02(pEm);
}

/* Id 0x4A after its routine: a step of the change that SPL_TYPE_CHANGE_2 asks for (Spl_chenge00). */
void Spl_mv4a(ENEMY_WORK *pEm) {
    Spl_chenge00(pEm);
}

void Spl_mv4b(ENEMY_WORK *pEm) {
}

/* The even Ids from 0x50 on after their routine: SPL_TYPE_CHANGE gives part 0 texture row 1, once, unless Leon has
   changed his outfit (ZAPPING_FLG_LEON_STARS_OUTFIT, _LEON_BLACK_OUTFIT). */
void Spl_mv50(ENEMY_WORK *pEm) {
    if (Flg_ck(G.Zapping_flg, ZAPPING_FLG_LEON_STARS_OUTFIT) == 0) {
        if (Flg_ck(G.Zapping_flg, ZAPPING_FLG_LEON_BLACK_OUTFIT) == 0) {
            if (pEm->Type & SPL_TYPE_CHANGE) {
                pEm->Type = pEm->Type & ~SPL_TYPE_CHANGE;
                part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
            }
        }
    }
}

/* The odd Ids from 0x51 on after their routine: swings the four pieces of hair (Op_PartsSort05). */
void Spl_mv51(ENEMY_WORK *pEm) {
    Op_PartsSort05(pEm);
}

void Spl_mv00(ENEMY_WORK *pEm) {
}

void Spl_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Sub_waist_pos[28] = {
        4219, 4178, 4219, 4178, 4506, 4096, 4506, 4096, 4342, 4096, 3927, 4096, 0, 0,
        0, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096, 4096,
    }; /* per kind: 0x40 and up index these */
    u16 Sub_at_size[2][28] = {
        {
            85, 75, 85, 75, 86, 45, 86, 75, 85, 75, 85, 75, 0, 75,
            0, 45, 85, 75, 85, 75, 85, 75, 85, 75, 85, 75, 85, 75,
        },
        {
            500, 350, 500, 350, 86, 250, 86, 350, 450, 350, 450, 350, 0, 0,
            0, 250, 450, 350, 450, 350, 450, 350, 450, 350, 450, 350, 450, 350,
        },
    };
    s16 Kage_size[2][28] = {
        {
            500, 420, 500, 420, 500, 370, 500, 420, 500, 420, 500, 420, 500, 500,
            500, 370, 500, 420, 500, 420, 500, 420, 500, 420, 500, 420, 500, 420,
        },
        {
            600, 520, 600, 520, 600, 460, 600, 520, 600, 520, 600, 520, 600, 600,
            600, 460, 600, 520, 600, 520, 600, 520, 600, 520, 600, 520, 600, 520,
        },
    };
    s16 first;
    s32 half;
    PARTS_W *pP_ptr;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    first = Sub_waist_pos[pEm->Id - 0x40];
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Spl_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;
    pEm->pEnemy_ptr = pEm;
    pEm->pEnemy_neck = pEm;
    pEm->anim.w = 0;
    pEm->Parts0_pos_y = first;
    Joint_move(pEm, Kan, Seq, 0x100);
    if (pEm->Id != 0x4B) {
        pEm->Neck_no = 8;
        pEm->Neck_flg = 0;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Free.neck.Add_dir_y = 0x60;
        pP_ptr->Free.neck.Add_dir_z = 0x60;
        pP_ptr->Free.neck.L_rot_y = 0x200;
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.L_rot_z = 0x138;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z | NECK_SCRIPT;
    }
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    half = Sub_at_size[0][pEm->Id - 0x40];
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].Ofs_y = -half * 18;
    pEm->Atd[0].At_w = Sub_at_size[1][pEm->Id - 0x40];
    pEm->Atd[0].At_h = Sub_at_size[0][pEm->Id - 0x40] * 18;
    pEm->Atd[0].At_d = Sub_at_size[1][pEm->Id - 0x40];
    pEm->Atd[0].W = Sub_at_size[1][pEm->Id - 0x40];
    pEm->Atd[0].D = Sub_at_size[1][pEm->Id - 0x40];
    Kage_work_set(&pEm->pKage_work, 0,
                         Kage_size[0][pEm->Id - 0x40] | (Kage_size[1][pEm->Id - 0x40] << 16), 0,
                         &pEm->pSin_parts_ptr[0].Workm.t);
    pEm->Type |= EM_TYPE_GOES_STRAIGHT;
    if (pEm->Type & SPL_TYPE_PARTNER) {
        G.Status_flg |= STATUS_PARTNER;
        pEm->Type &= ~EM_TYPE_GOES_STRAIGHT;
    } else {
        pEm->Type |= EM_TYPE_NO_TARGET;
        pEm->Life = -1;
        pEm->Max_life = -1;
        if (pEm->Id == 0x41 || pEm->Id == 0x43 || pEm->Id == 0x45 || pEm->Id == 0x4F) {
            G.Status_flg &= ~STATUS_PARTNER;
        }
    }
    if (pEm->Type & EM_TYPE_NO_TARGET) {
        pEm->Routine_0 = 4;
        pEm->Routine_1 = 6;
    }
    Spl_in[pEm->Id - 0x40](pEm);
}

/* Id 0x40's start: with SPL_TYPE_SWAP_PART11 part 11 takes part 15's model; part 16 lies over part 0, hidden;
   texture row 0, shape key 4 at 0. SPL_TYPE_CHANGE_2 starts it changed: key 4 full and part 16 shown (with
   OPTION_VIOLENCE_HIGH), and Spl_chenge08's textures. */
void Spl_in40(ENEMY_WORK *pEm) {
    PARTS_W *parts;
    PARTS_W *pO_ptr;

    pEm->pSin_parts_ptr[15].Be_flg = 0;
    if (pEm->Type & SPL_TYPE_SWAP_PART11) {
        PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
        PARTS_W *src = &pP_ptr[15];

        pO_ptr = &pP_ptr[11];
        pO_ptr->block.tex_files = src->block.tex_files;
        pO_ptr->block.tex_handles = src->block.tex_handles;
        pO_ptr->block.vtx_buf = src->block.vtx_buf;
        pO_ptr->block.model = src->block.model;
        pO_ptr->block.tex_cols = src->block.tex_cols;
        pO_ptr->block.tex_rows = src->block.tex_rows;
        pO_ptr->block.prim_color = src->block.prim_color;
        pO_ptr->block.mesh = src->block.mesh;
        pP_ptr[15].Be_flg = 0;
        pP_ptr[11].Be_flg = PARTS_BE_ACTIVE;
    }
    parts = pEm->pSin_parts_ptr;
    pO_ptr = &parts[16];
    pO_ptr->Be_flg = 0;
    pO_ptr->pSuper = parts[0].pSuper;
    pO_ptr->pOya_parts = parts[0].pOya_parts;
    pO_ptr->M.t.x = parts[0].M.t.x;
    pO_ptr->M.t.y = parts[0].M.t.y;
    pO_ptr->M.t.z = parts[0].M.t.z;
    pO_ptr->Cdir.x = 0;
    pO_ptr->Cdir.y = 0;
    pO_ptr->Cdir.z = 0;
    RotMatrix(&pO_ptr->Cdir, &pO_ptr->M);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 0);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 0);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[10], 0);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 0);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[13], 0);
    pO_ptr = pEm->pSin_parts_ptr;
    pO_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pO_ptr);
    pO_ptr = &pEm->pSin_parts_ptr[16];
    pO_ptr->pSa_dat_head[4].weight = 0;
    Sa_parts_allmv(pEm, pO_ptr);
    if (pEm->Type & SPL_TYPE_CHANGE_2) {
        if (G.options & OPTION_VIOLENCE_HIGH) {
            pO_ptr = pEm->pSin_parts_ptr;
            pO_ptr->pSa_dat_head[4].weight = 0x1000;
            Sa_parts_allmv(pEm, pO_ptr);
            pO_ptr = &pEm->pSin_parts_ptr[16];
            pO_ptr->Be_flg |= PARTS_BE_ACTIVE;
            pO_ptr->pSa_dat_head[4].weight = 0x1000;
            Sa_parts_allmv(pEm, pO_ptr);
        }
        Spl_chenge08(pEm);
    }
}

/* Id 0x42's start: hides part 15, or with SPL_TYPE_SWAP_PART11 gives its model to part 11. */
void Spl_in42(ENEMY_WORK *pEm) {
    pEm->pSin_parts_ptr[15].Be_flg = 0;
    if (pEm->Type & SPL_TYPE_SWAP_PART11) {
        PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
        PARTS_W *src = &pP_ptr[15];
        PARTS_W *dst = &pP_ptr[11];

        dst->block.tex_files = src->block.tex_files;
        dst->block.tex_handles = src->block.tex_handles;
        dst->block.vtx_buf = src->block.vtx_buf;
        dst->block.model = src->block.model;
        dst->block.tex_cols = src->block.tex_cols;
        dst->block.tex_rows = src->block.tex_rows;
        dst->block.prim_color = src->block.prim_color;
        dst->block.mesh = src->block.mesh;
        pP_ptr[15].Be_flg = 0;
        pP_ptr[11].Be_flg = PARTS_BE_ACTIVE;
    }
}

/* The start of Ids 0x41 and 0x43: part 11 takes part 15's model as the partner (SPL_TYPE_PARTNER) or with
   SPL_TYPE_SWAP_PART11; part 16 hangs from part 0, shown with SCENARIO_FLG_ADA_HAS_LOCKET. Sets up the joint skin and,
   with a partner in the game, its own moves and its life (partner_life). */
void Spl_in41(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;

    if (pEm->Type & SPL_TYPE_PARTNER) {
        pEm->Type |= SPL_TYPE_SWAP_PART11;
    }
    pEm->pSin_parts_ptr[15].Be_flg = 0;
    if (pEm->Type & SPL_TYPE_SWAP_PART11) {
        PARTS_W *parts = pEm->pSin_parts_ptr;

        pEm->Type &= ~SPL_TYPE_SWAP_PART11;
        pP_ptr = &parts[15];
        pO_ptr = &parts[11];
        pO_ptr->block.tex_files = pP_ptr->block.tex_files;
        pO_ptr->block.tex_handles = pP_ptr->block.tex_handles;
        pO_ptr->block.vtx_buf = pP_ptr->block.vtx_buf;
        pO_ptr->block.model = pP_ptr->block.model;
        pO_ptr->block.tex_cols = pP_ptr->block.tex_cols;
        pO_ptr->block.tex_rows = pP_ptr->block.tex_rows;
        pO_ptr->block.prim_color = pP_ptr->block.prim_color;
        pO_ptr->block.mesh = pP_ptr->block.mesh;
        parts[11].Be_flg = PARTS_BE_ACTIVE;
        parts[15].Be_flg = 0;
    }
    pO_ptr = &pEm->pSin_parts_ptr[16];
    pP_ptr = pEm->pSin_parts_ptr;
    pO_ptr->Be_flg = 0;
    pO_ptr->pSuper = &pP_ptr[0].Workm;
    pO_ptr->M.t.x = 0x42;
    pO_ptr->pOya_parts = pP_ptr;
    pO_ptr->M.t.y = -654;
    pO_ptr->M.t.z = 0;
    pO_ptr->Cdir.x = 0;
    pO_ptr->Cdir.y = 0;
    pO_ptr->Cdir.z = 0;
    pO_ptr->Free.hair.rot_z = 0;
    pO_ptr->Free.hair.rot_x = 0;
    if (Flg_ck(G.Scenario_flg, SCENARIO_FLG_ADA_HAS_LOCKET)) {
        pO_ptr->Be_flg = PARTS_BE_ACTIVE;
    }
    pEm->pSin_parts_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    pEm->pTbefore_func = Aida_before;
    pEm->pTafter_func = Aida_after;
    if (!(pEm->Type & SPL_TYPE_SKIN_READY)) {
        G.pFree_work = Aida_Jh_init(pEm, G.pFree_work);
    }
    pEm->Type |= SPL_TYPE_SKIN_READY;
    if (G.Status_flg & STATUS_PARTNER) {
        pEm->pEnemy_neck = (ENEMY_WORK *)&G.Player;
        pEm->Routine_0 = 1;
        pEm->Neck_flg = 0;
        pEm->Routine_1 = 0;
        pEm->Life = G.partner_life;
        pEm->Max_life = 200;
    }
    pEm->Free.spl.Move_flg = 0;
    pEm->Free.spl.Sake_timer = 0;
    pEm->Free.spl.Sake_dir = 0;
    pEm->Free.spl.pl_touch_count = 0;
    pEm->Free.spl.attack_wait = 0;
    pEm->D_life_u = 0;
}

/* The start of Ids 0x44 and 0x46: part 15 lies over part 0, hidden; texture row 0, shape key 3 at 0.
   SPL_TYPE_CHANGE_2 starts it changed: key 3 full and part 15 shown (with OPTION_VIOLENCE_HIGH), and SPL_TYPE_CHANGE
   for Spl_chenge05. */
void Spl_in44(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    PARTS_W *pO_ptr = &pP_ptr[15];

    pO_ptr->Be_flg = 0;
    pO_ptr->pSuper = pP_ptr[0].pSuper;
    pO_ptr->pOya_parts = pP_ptr[0].pOya_parts;
    pO_ptr->M.t.x = pP_ptr[0].M.t.x;
    pO_ptr->M.t.y = pP_ptr[0].M.t.y;
    pO_ptr->M.t.z = pP_ptr[0].M.t.z;
    pO_ptr->Cdir.x = 0;
    pO_ptr->Cdir.y = 0;
    pO_ptr->Cdir.z = 0;
    RotMatrix(&pO_ptr->Cdir, &pO_ptr->M);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 0);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 0);
    part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 0);
    pO_ptr = pEm->pSin_parts_ptr;
    pO_ptr->pSa_dat_head[3].weight = 0;
    Sa_parts_allmv(pEm, pO_ptr);
    pO_ptr = &pEm->pSin_parts_ptr[15];
    pO_ptr->pSa_dat_head[3].weight = 0;
    Sa_parts_allmv(pEm, pO_ptr);
    if (pEm->Type & SPL_TYPE_CHANGE_2) {
        if (G.options & OPTION_VIOLENCE_HIGH) {
            pO_ptr = pEm->pSin_parts_ptr;
            pO_ptr->pSa_dat_head[3].weight = 0x1000;
            Sa_parts_allmv(pEm, pO_ptr);
            pO_ptr = &pEm->pSin_parts_ptr[15];
            pO_ptr->Be_flg |= PARTS_BE_ACTIVE;
            pO_ptr->pSa_dat_head[3].weight = 0x1000;
            Sa_parts_allmv(pEm, pO_ptr);
        }
        pEm->Type |= SPL_TYPE_CHANGE;
    }
}

/* The start of Ids 0x45 and 0x4F: with a partner in the game its own moves and its life (partner_life); the pendant,
   part 15, hangs from part 0, shown with COMMON_FLG_SHERRY_WEARS_PENDANT. */
void Spl_in45(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;

    if (G.Status_flg & STATUS_PARTNER) {
        pEm->pEnemy_neck = (ENEMY_WORK *)&G.Player;
        pEm->Routine_0 = 1;
        pEm->Neck_flg = 0;
        pEm->Routine_1 = 0;
        pEm->Life = G.partner_life;
        pEm->Max_life = 200;
    }
    pP_ptr = pEm->pSin_parts_ptr;
    pEm->Free.spl.Move_flg = 0;
    pEm->Free.spl.Sake_timer = 0;
    pEm->Free.spl.Sake_dir = 0;
    pEm->Free.spl.pl_touch_count = 0;
    pEm->Free.spl.attack_wait = 0;
    pEm->D_life_u = 0;
    pO_ptr = &pP_ptr[15];
    pO_ptr->Be_flg = 0;
    pO_ptr->pSuper = &pP_ptr[0].Workm;
    pO_ptr->M.t.x = 8;
    pO_ptr->pOya_parts = pP_ptr;
    pO_ptr->M.t.y = -429;
    pO_ptr->M.t.z = 0;
    pO_ptr->Cdir.x = 0;
    pO_ptr->Cdir.y = 0;
    pO_ptr->Cdir.z = 0;
    RotMatrix(&pO_ptr->Cdir, &pO_ptr->M);
    pO_ptr->Free.hair.rot_z = 0;
    pO_ptr->Free.hair.rot_x = 0;
    pO_ptr->Be_flg |= PARTS_BE_OWN_WORKM;
    if (Flg_ck(G.Common_flg, COMMON_FLG_SHERRY_WEARS_PENDANT)) {
        pO_ptr->Be_flg |= PARTS_BE_ACTIVE;
    }
}

/* The start of Ids 0x47 and 0x49: hides part 15, or with SPL_TYPE_SWAP_PART11 gives its model to part 11. */
void Spl_in47(ENEMY_WORK *pEm) {
    pEm->pSin_parts_ptr[15].Be_flg = 0;
    if (pEm->Type & SPL_TYPE_SWAP_PART11) {
        PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
        PARTS_W *src = &pP_ptr[15];
        PARTS_W *dst = &pP_ptr[11];

        dst->block.tex_files = src->block.tex_files;
        dst->block.tex_handles = src->block.tex_handles;
        dst->block.vtx_buf = src->block.vtx_buf;
        dst->block.model = src->block.model;
        dst->block.tex_cols = src->block.tex_cols;
        dst->block.tex_rows = src->block.tex_rows;
        dst->block.prim_color = src->block.prim_color;
        dst->block.mesh = src->block.mesh;
        pP_ptr[15].Be_flg = 0;
        pP_ptr[11].Be_flg = PARTS_BE_ACTIVE;
    }
}

void Spl_in48(ENEMY_WORK *pEm) {
}

/* Id 0x4A's start: no shadow, and with SPL_TYPE_SWAP_PART11 part 11 takes part 15's model. The blend of double
   textures (gTexBlendLevel) starts at 0xFF and the 7 parts of Em4a_zobiparts_tbl at colour 0, for Spl_chenge00; with
   SPL_TYPE_CHANGE or SPL_TYPE_CHANGE_2 the blend is 0 at once. */
void Spl_in4a(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;
    PARTS_W *src;
    PARTS_W *pO_ptr;
    u32 i;

    gTexBlendLevel = 0xFF;
    pEm->pKage_work->Be_flg = 0;
    if (pEm->Type & SPL_TYPE_SWAP_PART11) {
        pP_ptr = pEm->pSin_parts_ptr;
        src = &pP_ptr[15];
        pO_ptr = &pP_ptr[11];
        pO_ptr->block.tex_files = src->block.tex_files;
        pO_ptr->block.tex_handles = src->block.tex_handles;
        pO_ptr->block.vtx_buf = src->block.vtx_buf;
        pO_ptr->block.model = src->block.model;
        pO_ptr->block.tex_cols = src->block.tex_cols;
        pO_ptr->block.tex_rows = src->block.tex_rows;
        pO_ptr->block.prim_color = src->block.prim_color;
        pO_ptr->block.mesh = src->block.mesh;
        pP_ptr[15].Be_flg = 0;
        pP_ptr[11].Be_flg = PARTS_BE_ACTIVE;
    }
    if ((pEm->Type & SPL_TYPE_CHANGE) || (pEm->Type & SPL_TYPE_CHANGE_2)) {
        gTexBlendLevel = 0;
        pEm->Type &= ~(SPL_TYPE_CHANGE | SPL_TYPE_CHANGE_2);
        return;
    }
    for (i = 7; i != 0; i--) {
        pO_ptr = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl[i - 1][0]];
        Late_set((MODEL_WORK *)&pO_ptr->Attribute, 1);
        pO_ptr->Timer0 = 0;
        pO_ptr->Poly_rgb.w = 0;
        pO_ptr->Attribute |= PARTS_ATTR_FADE;
    }
}

/* Id 0x4B's start: waits for the script (Routine_0 4, Routine_1 0x14, which does nothing), its head not turned. */
void Spl_in4b(ENEMY_WORK *pEm) {
    pEm->pSin_parts_ptr[0].M.t.y = 0;
    pEm->Neck_flg = NECK_OFF;
    pEm->Routine_0 = 4;
    pEm->Neck_no = 0;
    pEm->Routine_1 = 0x14;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
}

void Spl_in50(ENEMY_WORK *pEm) {
}

void spl_init_kind5a(ENEMY_WORK *pEm) {
    pEm->pSin_parts_ptr[0].Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    pEm->pTbefore_func = obj_skin_draw_with_mirror;
    pEm->pTafter_func = Aida_after;
    if (!(pEm->Type & SPL_TYPE_SKIN_READY)) {
        G.pFree_work = obj_heap_load_stub(pEm, G.pFree_work);
    }
    pEm->Free.spl.Move_flg = 0;
    pEm->Free.spl.Sake_timer = 0;
    pEm->Free.spl.Sake_dir = 0;
    pEm->Free.spl.pl_touch_count = 0;
    pEm->D_life_u = 0;
    pEm->Type |= SPL_TYPE_SKIN_READY;
}

/* The start of the odd Ids from 0x51 on: hangs the four pieces of hair, parts 15 to 18, at rest and shows them. */
void Spl_in51(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    PARTS_W *p = &pP_ptr[15];

    p[0].M.t.x = -0x28;
    p[0].M.t.y = -0x170;
    p[0].M.t.z = 0;
    p[0].Free.hair.rot_z = 0;
    p[0].Free.hair.rot_x = 0;
    p[0].Cdir.y = 0;
    pP_ptr[15].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
    p[1].M.t.x = -0x30;
    p[1].M.t.y = -0x20;
    p[2].M.t.x = -0x5B;
    p[2].M.t.y = 0x61;
    p[3].M.t.x = -1;
    p[3].M.t.y = 0x7F;
    p[1].M.t.z = 0;
    p[1].Free.hair.rot_z = 0;
    p[1].Free.hair.rot_x = 0;
    p[1].Cdir.y = 0;
    p[2].M.t.z = 0;
    p[2].Free.hair.rot_z = 0;
    p[2].Free.hair.rot_x = 0;
    p[2].Cdir.y = 0;
    p[3].M.t.z = 0;
    p[3].Free.hair.rot_z = 0;
    p[3].Free.hair.rot_x = 0;
    p[3].Cdir.y = 0;
    p[1].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
    p[2].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
    p[3].Be_flg |= PARTS_BE_ACTIVE | PARTS_BE_OWN_WORKM;
}

void Spl_in00(ENEMY_WORK *pEm) {
}

/* The damage routine, by Routine_1: 0 and 1 hurt where it stands, 2 and 3 pushed along. */
void Spl_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_dm[pEm->Routine_1](pEm, Kan, Seq);
}

/* The death routine: the entry for Routine_1, of which there is only one. */
void Spl_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_die[pEm->Routine_1](pEm, Kan, Seq);
}

/* Dead: the entry for Routine_1; the only one does nothing. */
void Spl_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spl_dead[pEm->Routine_1](pEm, Kan, Seq);
}

void Spl_dead00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
}

/* Gives Ids 0x40 to 0x5B their routine, Spl; Em_move_tbl starts at Id 0x10. */
void Spl_set(void) {
    G.Em_move_tbl[0x30] = Spl;
    G.Em_move_tbl[0x31] = Spl;
    G.Em_move_tbl[0x32] = Spl;
    G.Em_move_tbl[0x33] = Spl;
    G.Em_move_tbl[0x34] = Spl;
    G.Em_move_tbl[0x35] = Spl;
    G.Em_move_tbl[0x36] = Spl;
    G.Em_move_tbl[0x37] = Spl;
    G.Em_move_tbl[0x38] = Spl;
    G.Em_move_tbl[0x39] = Spl;
    G.Em_move_tbl[0x3A] = Spl;
    G.Em_move_tbl[0x3B] = Spl;
    G.Em_move_tbl[0x3C] = Spl;
    G.Em_move_tbl[0x3D] = Spl;
    G.Em_move_tbl[0x3E] = Spl;
    G.Em_move_tbl[0x3F] = Spl;
    G.Em_move_tbl[0x40] = Spl;
    G.Em_move_tbl[0x41] = Spl;
    G.Em_move_tbl[0x42] = Spl;
    G.Em_move_tbl[0x43] = Spl;
    G.Em_move_tbl[0x44] = Spl;
    G.Em_move_tbl[0x45] = Spl;
    G.Em_move_tbl[0x46] = Spl;
    G.Em_move_tbl[0x47] = Spl;
    G.Em_move_tbl[0x48] = Spl;
    G.Em_move_tbl[0x49] = Spl;
    G.Em_move_tbl[0x4A] = Spl;
    G.Em_move_tbl[0x4B] = Spl;
}

/* Id 0x4A's change, while SPL_TYPE_CHANGE_2 is set: the 7 parts of Em4a_zobiparts_tbl go from colour 0 to 0x40 and
   back, a step a frame, and the blend of double textures (gTexBlendLevel) goes down by 2 a frame. */
void Spl_chenge00(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;
    u32 i;

    if (!(pEm->Type & SPL_TYPE_CHANGE_2)) {
        return;
    }
    for (i = 7; i != 0; i--) {
        pP_ptr = &pEm->pSin_parts_ptr[Em4a_zobiparts_tbl[i - 1][0]];
        if (pP_ptr->Timer0 == 0) {
            pP_ptr->Poly_rgb.w += 0x10101;
            if ((pP_ptr->Poly_rgb.w & 0xFFFFFF) == 0x404040) {
                pP_ptr->Timer0 = 1;
            }
        }
        if (pP_ptr->Timer0 == 1) {
            pP_ptr->Poly_rgb.w -= 0x10101;
            if (!(pP_ptr->Poly_rgb.w & 0xFFFFFF)) {
                pP_ptr->Timer0 = 2;
                pEm->Type &= ~SPL_TYPE_CHANGE_2;
                pP_ptr->Attribute &= ~PARTS_ATTR_FADE;
            }
        }
    }
    gTexBlendLevel -= 2;
    if (gTexBlendLevel < 0) {
        gTexBlendLevel = 0;
    }
}

/* Empty; nothing calls it. */
void Spl_chenge01(void) {
}

/* Id 0x48 has no change: only clears the bit that asks for one (SPL_TYPE_CHANGE). */
void Spl_chenge02(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_CHANGE) {
        pEm->Type &= ~SPL_TYPE_CHANGE;
    }
}

/* Kind 0x42's change on SPL_TYPE_CHANGE: part 1 takes the model of part 16, parts 2 to 7 go, and the rest take
   texture row 1. */
void Spl_chenge04(ENEMY_WORK *pEm) {
    PARTS_W *src;
    PARTS_W *dst;
    s32 *first;

    if (pEm->Type & SPL_TYPE_CHANGE) {
        pEm->Type &= ~SPL_TYPE_CHANGE;
        src = &pEm->pSin_parts_ptr[16];
        first = src->block.tex_files;
        do { // FAKE: gives dst the tenth use that puts it in v0 before the values (without the loop 17 instructions differ)
            dst = &pEm->pSin_parts_ptr[1];
        } while (0);
        dst->block.tex_files = first;
        dst->block.tex_handles = src->block.tex_handles;
        dst->block.vtx_buf = src->block.vtx_buf;
        dst->block.model = src->block.model;
        dst->block.tex_cols = src->block.tex_cols;
        dst->block.tex_rows = src->block.tex_rows;
        dst->block.prim_color = src->block.prim_color;
        dst->block.mesh = src->block.mesh;
        src->Be_flg = 0;
        pEm->pSin_parts_ptr[2].Be_flg = 0;
        pEm->pSin_parts_ptr[3].Be_flg = 0;
        pEm->pSin_parts_ptr[4].Be_flg = 0;
        pEm->pSin_parts_ptr[5].Be_flg = 0;
        pEm->pSin_parts_ptr[6].Be_flg = 0;
        pEm->pSin_parts_ptr[7].Be_flg = 0;
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[10], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[13], 1);
    }
}

/* SPL_TYPE_CHANGE gives parts 0, 8, 9 and 12 texture row 1, once. */
void Spl_chenge05(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_CHANGE) {
        pEm->Type &= ~SPL_TYPE_CHANGE;
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
    }
}

/* SPL_TYPE_CHANGE gives parts 0, 8, 9 and 12 texture row 1, once. */
void Spl_chenge06(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_CHANGE) {
        pEm->Type &= ~SPL_TYPE_CHANGE;
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
    }
}

/* SPL_TYPE_CHANGE gives parts 0, 1, 2, 5, 8, 9, 10, 12 and 13 texture row 1, once. */
void Spl_chenge07(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_CHANGE) {
        pEm->Type &= ~SPL_TYPE_CHANGE;
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[1], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[2], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[5], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[10], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[13], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
    }
}

void Spl_chenge08(ENEMY_WORK *pEm) {
    if (G.options & OPTION_VIOLENCE_MASK) {
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[9], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[10], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[12], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[13], 1);
    }
}

/* SPL_TYPE_CHANGE gives parts 0 and 8 texture row 1, once. */
void Spl_chenge09(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_CHANGE) {
        pEm->Type &= ~SPL_TYPE_CHANGE;
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
    }
}

/* SPL_TYPE_CHANGE_2 gives parts 0 and 8 texture row 1, once, as SPL_TYPE_CHANGE does in Spl_chenge09. */
void Spl_chenge10(ENEMY_WORK *pEm) {
    if (pEm->Type & SPL_TYPE_CHANGE_2) {
        pEm->Type &= ~SPL_TYPE_CHANGE_2;
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[0], 1);
        part_select_tex_row(pEm, &pEm->pSin_parts_ptr[8], 1);
    }
}

/* Empty; nothing calls it. */
void Spl_chenge03(void) {
}
