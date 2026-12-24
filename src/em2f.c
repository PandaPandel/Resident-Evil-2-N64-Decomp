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
#include "spl.h"
#include "em2f.h"
#include "em_life.h"

void Em2f_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void move_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void move_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void move_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_neck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_dmg(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_ivyfall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_move_gas(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_down(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_omake(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_omake00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_omake10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_oki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2f_damage_burst(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2f_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

u32 gEm2fDieCount = 0;

ObjMoveFunc Em2f_routine_0[] = {
    Em2f_Init,
    Em2f_Move,
    Em2f_Damage,
    Em2f_Die,
    Em2f_Scenario,
    NULL,
    NULL,
    Em2f_Dead,
};

ObjMoveFunc Mv_move_tbl[] = {
    Em2f_move_taiki,
    Em2f_move_taiki,
    Em2f_move_taiki,
    Em2f_move_atck,
    Em2f_move_neck,
    Em2f_move_dmg,
    Em2f_move_color,
    Em2f_move_ivyfall,
    Em2f_move_gas,
    Em2f_move_hole,
};

ObjMoveFunc move_atck_tbl_em2f[] = {
    move_atck00,
    move_atck10,
    move_atck20,
};

u8 atck_wait_tbl[8] = {
    8, 0xF, 8, 4, 8, 0xF, 8, 4,
};

ObjMoveFunc Em2f_dmg_tbl[] = {
    Em2f_dmg_down,
    Em2f_dmg_fall,
    Em2f_dmg_omake,
    Em2f_dmg_oki,
    Em2f_dmg_H2SO4,
    em2f_damage_burst,
};

ObjMoveFunc dmg_omake_tbl[] = {
    Em2f_dmg_omake00,
    Em2f_dmg_omake10,
};

ObjMoveFunc em2f_die_tbl[] = {
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_fire,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_fire,
    Em2f_Die_nml,
    Em2f_Die_nml,
    Em2f_Die_nml,
};

EM2F_BLOOD_TBL blood_id_tbl_em2f[] = {
    { 0, 0x11, { 0, 0 }, 0x1000 },
    { 0, 0x11, { 0, 0 }, 0x800 },
    { 4, 0xF, { 0, 8 }, 0xC00 },
    { 6, 0, { 0, 0 }, 0x1000 },
    { 5, 6, { 0, 0 }, 0x1000 },
    { 5, 6, { 0, 0 }, 0x800 },
};

JH_TBL Iv_jh0_tbl[] = {
    { 0, 0x1000 },
    { 1, 0x1000 },
    { 3, 0x1000 },
    { 5, 0x1000 },
    { 2, 0x834 },
    { 4, 0x834 },
    { 6, 0x834 },
    { 0x12, 0x2BC },
    { 0xE, 0x2BC },
    { 0xA, 0x2BC },
};

JH_HEAD Iv_jh0_head[] = {
    { 0, 1, 0xA, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 0, -883, 0, 0 },
     Iv_jh0_tbl },
};

JH_TBL Iv_jh1_tbl[] = {
    { 0x11, 0xE00 },
    { 0xD, 0xE00 },
    { 9, 0xE00 },
    { 0x13, 0xA00 },
    { 0xF, 0xA00 },
    { 0xB, 0xA00 },
    { 0x10, 0x800 },
    { 0xC, 0x800 },
    { 8, 0x800 },
    { 0x15, 0x200 },
    { 0x14, 0x200 },
    { 0x16, 0x200 },
    { 7, 0 },
};

JH_HEAD Iv_jh1_head[] = {
    { 1, 2, 0xD, NULL, NULL, NULL, NULL, { 0, -883, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 0, -1766, 0, 0 },
     Iv_jh1_tbl },
};

/* Each frame unless G.Stop_flg halts it: the waits, the routine for Routine_0, a shade darker once told to
   (Col_flg) while the body dies (its Die_cnt), then objects and walls. */
void Em12f(ENEMY_WORK *pEm) {
    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    if (pEm->Free.em2f.No_atck != 0) {
        pEm->Free.em2f.No_atck--;
    }
    Em2f_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    if (pEm->Free.em2f.Set60A == 0) {
        EM2E_FREE *sub = &pEm->pEnemy_ptr->Free.em2e;

        if (pEm->Free.em2f.Col_flg != 0 && sub->Die_cnt != 0) {
            Pcolor_dec_em2f(pEm);
        }
    }
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
}

/* pTafter_func of an arm, run after its shadow: draws its skin (Iv_Jh_move). */
void Em2f_after(ENEMY_WORK *pEm) {
    Iv_Jh_move(pEm);
}

void Em2f_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Life = -1;
    pEm->Neck_flg = NECK_OFF;
    pEm->Neck_no = 0;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Free.em2f.No_atck = 0;
    pEm->Free.em2f.Set_dirz = 0;
    pEm->Free.em2f.On_flg = 0;
    pEm->Free.em2f.Hit_flg = 0;
    pEm->Free.em2f.Col_flg = 0;
    pEm->Free.em2f.Sick_flg = 0;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS | EM_BE_NO_SHADOW;
    for (i = 1; i < 3; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg |= PARTS_BE_OWN_VIEW;
    }
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -500;
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].At_h = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Eff_at_r = 1200;
    pEm->anim.w = ((Rnd() & 0xF) << 16) + 0x700;
    pEm->Type |= EM_TYPE_AIM_LAST;
    if (!(pEm->Type & EM2F_TYPE_KIND_MASK)) {
        Kage_work_set(&pEm->pKage_work, 0, 0x320190, 0, &pP_ptr->Workm.t);
        G.pFree_work = Iv_Jh_init(pEm, G.pFree_work);
        gEm2fDieCount = 0;
        pEm->Be_flg |= EM_BE_NO_SHADOW | EM_BE_HIDDEN;
        pEm->Type |= EM_TYPE_NO_TARGET;
        return;
    }
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
    pEm->pTafter_func = Em2f_after;
    pEm->Free.em2f.Set60A = 0;
    pEm->Free.em2f.burst = 0;
    if ((pEm->Type & EM2F_TYPE_KIND_MASK) < 0x20) {
        pEm->Type |= EM_TYPE_NO_TARGET;
        pEm->Free.em2f.Base_dir = pEm->Cdir.y = Rnd() << 1;
        On_Ivyparts(pEm, 0);
        return;
    }
    pEm->Cdir.x = 0x400;
    pEm->Routine_1 = 9;
    pEm->Free.em2f.Set60A = 1;
    pEm->Be_flg |= EM_BE_NO_BOLT_BLOOD | EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH;
    Kage_work_set(&pEm->pKage_work, 0, 0x320190, 0, &pP_ptr->Workm.t);
    if (pEm->Type == (EM_TYPE_AIM_LAST | 0x21)) {
        pEm->Life = -1;
    } else {
        pEm->Life = 1;
        pEm->Cdir.y = 0x800;
    }
}

void Em2f_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if ((u8)pEm->Type == 0) {
        Em2f_Mv_dummy();
    } else {
        Em2f_Mv_move(pEm, Kan, Seq);
    }
}

void Em2f_Mv_dummy(void) {

}

/* The routine for Routine_1, then an order from the body (Set_req), unless it is a hole's arm (Set60A). Hand_req
   less 1 is the routine; with EM2E_HAND_REQ_ONE_ARM it is for the arm whose Hand_no is Req_att, else for all on the
   sides Req_att names (Att). */
void Em2f_Mv_move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pIvf;
    u8 req;

    Mv_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    if (pEm->Free.em2f.Set60A == 0) {
        pIvf = &pEm->pEnemy_ptr->Free.em2e;
        if (pIvf->Hand_req != 0) {
            req = (pIvf->Hand_req & EM2E_HAND_REQ_ORDER_MASK) - 1;
            if (pEm->Routine_1 != req) {
                if (pIvf->Hand_req & EM2E_HAND_REQ_ONE_ARM) {
                    if (pIvf->Req_att == pEm->Free.em2f.Hand_no) {
                        Set_req(pEm, req);
                    }
                } else if (pEm->Free.em2f.Att & pIvf->Req_att) {
                    Set_req(pEm, req);
                }
            }
        }
    }
}

/* Routines 0 to 2: sways with the animation of that number, begun at a frame of its own for each arm (Hand_no), at
   its first angle to the body. */
void Em2f_move_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em2f.Set_dirz = 0;
        pEm->Free.em2f.Set_dir = pEm->Free.em2f.Base_dir;
        pEm->anim.w = (pEm->Routine_1 << 24) + ((pEm->Free.em2f.Hand_no << (pEm->Routine_1 + 2)) << 16) + 0x700;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    On_Ivyparts(pEm, 0);
}

/* The strike: the step for Routine_2. A target that is safe from hits (DAMAGE_NO_HIT) counts as hit already. */
void Em2f_move_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *target;

    move_atck_tbl_em2f[pEm->Routine_2](pEm, Kan, Seq);
    if (pEm->pEnemy_ptr->Free.em2e.Target_pl != 0) {
        target = G.pEnemy[1];
    } else {
        target = (ENEMY_WORK *)&G.Player;
    }
    if (target->Damage_cnt & DAMAGE_NO_HIT) {
        pEm->Free.em2f.Hit_flg = 1;
    }
    On_Ivyparts(pEm, 0);
}

void move_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Routine_2++;
    pEm->Timer0 = pEm->Free.em2f.Hand_no * 2 + ((Rnd() & 3) + 1);
    Joint_move(pEm, Kan, Seq, 0x200);
}

/* Timer0 out, starts the swing: animation 4, and in Timer1 its angle, a quarter turn to its side of the body,
   either one when Att is 3, and up to 0x100 more toward the target. */
void move_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pIv;
    ENEMY_WORK *pTg;

    if (--pEm->Timer0 == 0) {
        pEm->anim.w = 0x04000700;
        pIv = pEm->pEnemy_ptr;
        pEm->Free.em2f.Hit_flg = 0;
        pEm->Routine_2++;
        if (pIv->Free.em2e.Target_pl != 0) {
            pTg = G.pEnemy[1];
        } else {
            pTg = (ENEMY_WORK *)&G.Player;
        }
        pEm->Timer1 = pIv->Cdir.y;
        if (pEm->Free.em2f.Att == (EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT)) {
            pEm->Timer1 += 0x400 + ((Rnd() & 1) << 11);
        } else {
            pEm->Timer1 += (pEm->Free.em2f.Att & EM2E_SIDE_RIGHT) ? 0x400 : -0x400;
        }
        pEm->Timer1 += Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x100);
    }
    Joint_move(pEm, Kan, Seq, 0x200);
}

/* The swing at that angle: tilts one way until the frames marked SEQ_MARK_1, then back; in those marked SEQ_MARK_2 it
   hits, once, damage 5 (Atck_hit_ck_em2f). At the end move_atck20_0. */
void move_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 eos;
    u32 chr_type;

    pEm->Free.em2f.Set_dir = pEm->Timer1 - pEm->pEnemy_ptr->Cdir.y;
    eos = Joint_move(pEm, Kan, Seq, 0x200);
    Em_seq_sound(pEm);
    chr_type = *pEm->pNow_seq;
    if ((chr_type & SEQ_MARK_2) && pEm->Free.em2f.Hit_flg == 0) {
        pEm->Free.em2f.Hit_flg = Atck_hit_ck_em2f(pEm, 5);
    }
    if (!(chr_type & SEQ_MARK_1)) {
        pEm->Free.em2f.Set_dirz += (pEm->Free.em2f.Att & EM2E_SIDE_LEFT) ? -0x14 : 0x14;
    } else {
        pEm->Free.em2f.Set_dirz += (pEm->Free.em2f.Att & EM2E_SIDE_LEFT) ? 0x14 : -0x14;
    }
    if (eos) {
        move_atck20_0(pEm);
    }
}

/* Ends the strike: sways again (routine 2). */
void move_atck20_0(ENEMY_WORK *pEm) {
    if (pEm->Routine_0 == 1) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Free.em2f.Act_type &= 0x7F;
    }
}

void move_atck30(void) {

}

/* Move: arm raised while the body holds or kills the player, lowered at the body's next order */
void Em2f_move_neck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pIv;
    EM2E_FREE *pIvf;
    ENEMY_WORK *pTg;

    pIv = pEm->pEnemy_ptr;
    pIvf = &pIv->Free.em2e;
    switch (pEm->Routine_2) {
    case 4:
        break;
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = (((Rnd() & 1) + 5) << 24) + ((Rnd() & 7) << 16) + 0x700;
        if (pIvf->Target_pl != 0) {
            pTg = G.pEnemy[1];
        } else {
            pTg = (ENEMY_WORK *)&G.Player;
        }
        pEm->Timer0 = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
        /* fallthrough */
    case 1:
        pEm->Free.em2f.Set_dir = pEm->Timer0 - pIv->Cdir.y;
        pEm->Free.em2f.Set_dirz -= (Rnd() & 0x1F) | 0x100;
        if (pEm->Free.em2f.Set_dirz < -0x3FF) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        if (pIvf->Req_att != 0) {
            pEm->Routine_2 = 3;
            pEm->anim.w = (pEm->Free.em2f.Hand_no << 19) + 0x01000700;
        }
        break;
    case 3:
        pEm->Free.em2f.Set_dir = pEm->Timer0 - pIv->Cdir.y;
        pEm->Free.em2f.Set_dirz += (Rnd() & 0x1F) | 0x100;
        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->Free.em2f.Set_dirz >= 0) {
            pEm->Routine_2 = 4;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    On_Ivyparts(pEm, 0);
}

void Em2f_move_dmg(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x05000700;
        pEm->Free.em2f.Set_dirz = 0;
        pEm->Free.em2f.Set_dir = pEm->Free.em2f.Base_dir;
    }
    if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    On_Ivyparts(pEm, 0);
}

void Em2f_move_color(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em2f.Col_flg = 1;
    Joint_move(pEm, Kan, Seq, 0x200);
    pEm->Free.em2f.Act_type &= 0x7F;
    if (pEm->Free.em2f.Sick_flg == 0) {
        pEm->Routine_1 = 2;
    } else {
        pEm->Routine_1 = 8;
    }
    *(s16 *)&pEm->Routine_2 = 0;
}

/* While the body drops (Em2e_Mv_fall): held tilted a quarter turn (Set_dirz). */
void Em2f_move_ivyfall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2F_FREE *pFp = &pEm->Free.em2f;

    Joint_move(pEm, Kan, Seq, 0x200);
    pFp->Set_dirz = 0x400;
    On_Ivyparts(pEm, 0);
}

void Em2f_move_gas(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 state;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em2f.Sick_flg = 1;
        pEm->Free.em2f.Set_dirz = 0x400;
        pEm->anim.w = (Rnd() & 7) << 16;
        Joint_move(pEm, Kan, Seq, 0x200);
        state = pEm->Free.em2f.Act_type;
        if (state == 1 && pEm->Free.em2f.Col_flg == 0) {
            *(s32 *)&pEm->Routine_0 = 0x02020000;
            pEm->Free.em2f.No_atck = 0;
            pEm->Timer2 = state;
        }
    }
    On_Ivyparts(pEm, 0);
}

void Em2f_move_hole(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em2f_move_hole00(pEm, Kan, Seq);
    } else {
        Em2f_move_hole10(pEm, Kan, Seq);
    }
    pEm->Free.em2f.Rno2_stk = pEm->Routine_2;
    pEm->Free.em2f.Rno3_stk = pEm->Routine_3;
    if (pEm->Sce_free0 == EM2F_SCE_BURN || (G.Room_enemy_flg & EM2F_ROOM_BURN)) {
        pEm->Life = -1;
        *(s32 *)&pEm->Routine_0 = 0x030A0000;
    }
}

/* The hole's arm waits, in animation 1 or 2 by chance. Step 1, the strike, when the player is within 2000 and
   No_atck is out; kind 0x21 never strikes. */
void Em2f_move_hole00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = (((Rnd() & 1) + 1) << 24) + ((Rnd() & 0xF) << 16) + 0x700;
    }
    if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
        pEm->anim.w = (((Rnd() & 1) + 1) << 24) + 0x700;
    }
    if (pEm->Type != (EM_TYPE_AIM_LAST | 0x21) && pEm->Free.em2f.No_atck == 0 && pEm->L_pl < 2000) {
        *(s16 *)&pEm->Routine_2 = 0x100;
    }
}

/* The hole's arm strikes (animation 4): in frames marked SEQ_MARK_2 it hits, once, damage 1; then it waits again,
   with no strike for 30 to 45 frames. */
void Em2f_move_hole10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x04000700;
        pEm->Cdir.y = 0x400;
        pEm->Free.em2f.Hit_flg = 0;
    }
    if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Free.em2f.No_atck = (Rnd() & 0xF) + 0x1E;
        pEm->Cdir.y = 0x800;
    }
    Em_seq_sound(pEm);
    if ((*pEm->pNow_seq & SEQ_MARK_2) && pEm->Free.em2f.Hit_flg == 0) {
        pEm->Free.em2f.Hit_flg = Atck_hit_ck_em2f(pEm, 1);
    }
}

void Em2f_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2f_dmg_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Damage routine 0, the body's death: the arm swings out, sinks until part 2 is at the floor, and lies there
   through two animations. The one with Act_type 1, unless darkened (Col_flg), then goes on striking from the ground
   (Em2f_dmg_omake), with 2 tries (Em_keep). */
void Em2f_dmg_down(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() & 1) ? 24 : -24;
        pEm->Free.em2f.Set_dir = pEm->Free.em2f.Base_dir;
        pEm->anim.w = (pEm->Free.em2f.Hand_no << 19) + 0x01000F00;
        /* fallthrough */
    case 1:
        pEm->Free.em2f.Set_dir += 24;
        pEm->Free.em2f.Set_dirz += pEm->Timer0;
        if (abs_s32(pEm->Free.em2f.Set_dirz) >= 0x400) {
            pEm->Routine_2 = 2;
            pEm->Timer0 = pEm->Timer0 > 0 ? 8 : -8;
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 2:
        pEm->Free.em2f.Set_dir -= 8;
        pEm->Free.em2f.Set_dirz -= pEm->Timer0;
        if (pEm->pSin_parts_ptr[2].Workm.t.y >= pEm->pEnemy_ptr->Ground) {
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 7) + 15;
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Routine_2 = 4;
            pEm->anim.w = (pEm->Free.em2f.Hand_no << 16) + 0x03000F00;
        }
        break;
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            if (pEm->Free.em2f.Act_type == 1 && pEm->Free.em2f.Col_flg == 0) {
                pEm->Routine_1 = 2;
                *(s16 *)&pEm->Routine_2 = 0;
                pEm->Free.em2f.No_atck = 0;
                pEm->Free.em2f.Em_keep = 2;
            } else {
                pEm->Routine_2 = 5;
            }
        }
        break;
    case 5:
        break;
    }
    On_Ivyparts(pEm, 0);
}

/* Damage routine 1, the arm cut off (Cut_hand): blood, then it falls, faster by 40 a frame, and lies on the ground
   in animation 2. */
void Em2f_dmg_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 turn;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Free.em2f.Set_dir = pEm->Free.em2f.Base_dir + 0x400;
        if (Rnd() & 1) {
            turn = 0x400;
        } else {
            turn = -0x400;
        }
        pEm->Free.em2f.Set_dirz = turn;
        pEm->Spd.v.y = 0x28;
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x05000700;
        Set_blood_em2f(pEm, 0, 1);
    case 1:
        pEm->M.t.y += pEm->Spd.v.y;
        pEm->Spd.v.y += 0x28;
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->Routine_2 = 2;
            pEm->M.t.y = pEm->Ground;
            pEm->anim.w = ((Rnd() & 0x1F) << 16) + 0x02000700;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
}

void Em2f_dmg_omake(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->pEnemy_ptr->Free.em2e;

    if (pEm->Routine_2 < 2) {
        dmg_omake_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
    if (pEm->Free.em2f.Sick_flg != 0) {
        if (pFp->Hand_req == EM2E_HAND_REQ_COLOR) {
            Em2f_move_color(pEm, Kan, Seq);
            pEm->Routine_0 = 1;
            return;
        }
        if (pFp->Hand_req == EM2E_HAND_REQ_H2SO4) {
            Em2f_move_color(pEm, Kan, Seq);
            pEm->Routine_1 = 4;
            *(s16 *)&pEm->Routine_2 = 0;
        }
    }
    On_Ivyparts(pEm, 0);
}

void Em2f_dmg_omake00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pIvf = &pEm->pEnemy_ptr->Free.em2e;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = (Rnd() & 0x1F) + 0x1E;
    case 1:
        if (--pEm->Timer0 == 0) {
            pEm->Routine_3 = 2;
            pEm->anim.w = 0x033C0700;
        }
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
            pEm->Routine_3 = 0;
        }
        break;
    }
    if (pIvf->Target_pl != 0 ? ((u32)pEm->L_spl & L_SPL_DIST_MASK) < 1000 : pEm->L_pl < 1000) {
        if (pEm->Free.em2f.No_atck == 0) {
            *(s16 *)&pEm->Routine_2 = 0x100;
        }
    }
}

/* A strike from the ground (animation 4): turns toward Set_dirz 0x800, in frames marked SEQ_MARK_2 hits, once,
   damage 5, goes back the way it came and lies again. The next not before 60 frames, until one has hit or Em_keep of
   them have not. */
void Em2f_dmg_omake10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 diff;
    s32 dirz;
    s32 y;
    u32 chr_type;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x04000700;
        pEm->Timer2 = 0;
        pEm->Timer3 = 0;
        pEm->Free.em2f.Hit_flg = 0;
        pEm->Timer0 = pEm->Free.em2f.Set_dir;
        pEm->Timer1 = pEm->Free.em2f.Set_dirz;
        pEm->Free.em2f.Set_dirz &= 0xFFF;
    case 1:
        diff = 0x800 - pEm->Free.em2f.Set_dirz;
        if (abs_s32(diff) > 0x100) {
            dirz = pEm->Free.em2f.Set_dirz;
            if (diff > 0) {
                y = dirz + 0x100;
            } else {
                y = dirz - 0x100;
            }
            pEm->Free.em2f.Set_dirz = y;
            pEm->Timer2++;
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        Em_seq_sound(pEm);
        chr_type = *pEm->pNow_seq;
        if ((chr_type & SEQ_MARK_2) && pEm->Free.em2f.Hit_flg == 0) {
            pEm->Free.em2f.Hit_flg = Atck_hit_ck_em2f(pEm, 5);
        }
        if (chr_type & SEQ_MARK_1) {
            pEm->Routine_3 = 2;
        }
        break;
    case 2:
        if (pEm->Timer3 == 0 && Joint_move(pEm, Kan, Seq, 0x200) != 0) {
            pEm->Timer3 = 1;
        }
        if (pEm->Timer2 != 0) {
            pEm->Free.em2f.Set_dirz += pEm->Timer1 > 0 ? -0x100 : 0x100;
            pEm->Timer2--;
            break;
        }
        pEm->Routine_3 = 3;
        pEm->anim.w = 0x033C0700;
        pEm->Free.em2f.Set_dirz = pEm->Timer1;
        break;
    case 3:
        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->anim.b[2] == 0) {
            pEm->Free.em2f.Em_keep = pEm->Free.em2f.Hit_flg != 0 ? 0 : pEm->Free.em2f.Em_keep - 1;
            if (pEm->Free.em2f.Em_keep != 0) {
                *(s16 *)&pEm->Routine_2 = 0;
                pEm->Free.em2f.No_atck = 0x3C;
            } else {
                *(s16 *)&pEm->Routine_2 = 0x200;
            }
        }
        break;
    }
}

void Em2f_dmg_oki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2F_FREE *pFp = &pEm->Free.em2f;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pFp->Set_dirz = 0x400;
        pEm->anim.w = (pEm->Free.em2f.Hand_no << 19) + 0xF00;
    case 1:
        pFp->Set_dirz -= 0x20;
        if (pFp->Set_dirz < 0) {
            pFp->Set_dirz = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    On_Ivyparts(pEm, 0);
}

/* Damage routine 4: the arm changes colour and shrinks by 0x20 a frame from 0x1000 to 0xA00; then its three parts
   run down (Parts_ryu). */
void Em2f_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Size = 0x1000;
        pEm->Be_flg |= EM_BE_SCALED;
        for (i = 0; i < 3; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x3F2F5F;
        }
        Set_blood_em2f(pEm, 0, 2);
        if (pEm->Free.em2f.Sick_flg == 0) {
            pEm->anim.w = ((Rnd() & 7) << 16) + 0x5000700;
        }
    case 1:
        pEm->Size -= 0x20;
        if (pEm->Size < 0xA00) {
            pEm->Routine_2 = 2;
            pEm->Size = 0xA00;
            for (i = 0; i < 3; i++) {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Free.ryu.Gt3_y = 0;
                pP_ptr->Free.ryu.Gt4_y = 0;
                pP_ptr->Free.ryu.R_timer = 30;
                pP_ptr->Free.ryu.Gt3_gy = 20;
                pP_ptr->Free.ryu.Gt4_gy = 20;
                pP_ptr->Be_flg |= PARTS_BE_MELT;
            }
        }
        if (pEm->Free.em2f.Sick_flg == 0) {
            Joint_move(pEm, Kan, Seq, 0x100);
        }
        break;
    case 2:
        break;
    }
    On_Ivyparts(pEm, 0);
}

void em2f_damage_burst(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *part;
    u32 i = 0;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em2f.burst = 1;
        for (; i < 3; i++) {
            part = pEm->pSin_parts_ptr;

            part += i;
            part->Poly_rgb.w = 0x104010;
            Set_blood_em2f(pEm, i, 0);
        }
    }
}

void Em2f_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em2f.Set60A != 0) {
        em2f_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    }
}

/* A hole's arm does not die of this: Life is 1 again and it goes on where it was (routine 9). The fifth time and
   after, for all arms together, EM2F_ROOM_FLG_STILL_UNHARMED is set. */
void Em2f_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 hi;
    s32 lo;

    if (gEm2fDieCount < 4) {
        gEm2fDieCount++;
    } else {
        Flg_on(G.Room_flg, EM2F_ROOM_FLG_STILL_UNHARMED);
    }
    pEm->Life = 1;
    hi = pEm->Free.em2f.Rno2_stk << 8;
    lo = pEm->Free.em2f.Rno3_stk + 0x90000;
    *(s32 *)&pEm->Routine_0 = hi + lo + 0x1000000;
    Em2f_move_hole(pEm, Kan, Seq);
}

/* A hole's arm burns: darkens and shrinks away to nothing over 129 frames, with effects at its parts every 12, then
   is dead (Routine_0 7). EM2F_ROOM_BURN makes the other hole arms burn as well. */
void Em2f_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Size = 0x1000;
        pEm->Be_flg |= EM_BE_SCALED;
        pEm->anim.w = (((Rnd() & 1) + 5) << 24) + ((Rnd() & 7) << 16) + 0x700;
        pEm->Timer0 = 1;
        pEm->Cdir.y = 0x800;
        Em_dead_flg_on(pEm);
        if (!(G.Room_enemy_flg & EM2F_ROOM_BURN)) {
            Snd_se_enem(8, pEm);
        }
        G.Room_enemy_flg |= EM2F_ROOM_BURN;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    if (--pEm->Timer0 == 0) {
        pEm->Be_flg &= ~EM_BE_SCALED;
        for (i = 0; i < 3; i++) {
            Set_blood_em2f(pEm, i, pEm->Size > 0x800 ? 4 : 5);
        }
        pEm->Timer0 = 12;
        pEm->Be_flg |= EM_BE_SCALED;
    }
    Pcolor_dec_em2f(pEm);
    pEm->Size -= 0x20;
    if (pEm->Size < 0) {
        pEm->Size = 0;
        *(s32 *)&pEm->Routine_0 = 0x7000000;
        pEm->Type |= EM_TYPE_NO_TARGET;
    }
}

void Em2f_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em2f_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Type |= EM_TYPE_DIE_HIDDEN | EM_TYPE_NO_TARGET;
}

/* Puts the place of part no in pSv; returns the part. */
PARTS_W *Get_parts_pos(ENEMY_WORK *pTg, SVECTOR *pSv, u32 no) {
    PARTS_W *pP_ptr = &pTg->pSin_parts_ptr[no];

    pSv->x = pP_ptr->Workm.t.x;
    pSv->y = pP_ptr->Workm.t.y;
    pSv->z = pP_ptr->Workm.t.z;
    return pP_ptr;
}

/* Puts the arm on the body: at the place of part Type - 1 (low byte), with the body's angles plus Set_dir and
   Set_dirz, and with mode set the part's own too. */
void On_Ivyparts(ENEMY_WORK *pEm, u32 mode) {
    SVECTOR sv;
    SVECTOR sv2;
    MATRIX M;
    ENEMY_WORK *pTg = pEm->pEnemy_ptr;
    PARTS_W *pP_ptr;

    pP_ptr = Get_parts_pos(pTg, &sv, (u8)pEm->Type - 1);
    pEm->M.t.x = sv.x;
    pEm->M.t.y = sv.y;
    pEm->M.t.z = sv.z;
    sv.x = pTg->Cdir.x + pP_ptr->Cdir.x;
    sv.y = pTg->Cdir.y + pP_ptr->Cdir.y;
    sv.z = pTg->Cdir.z + pP_ptr->Cdir.z;
    RotMatrix(&sv, &M);
    sv2.x = pEm->Free.em2f.Set_fx;
    sv2.y = pEm->Free.em2f.Set_fy;
    sv2.z = pEm->Free.em2f.Set_fz;
    ApplyMatrixSV(&M, &sv2, &sv);
    pEm->Cdir.x = pTg->Cdir.x;
    pEm->Cdir.y = pTg->Cdir.y + pEm->Free.em2f.Set_dir;
    pEm->Cdir.z = pTg->Cdir.z + pEm->Free.em2f.Set_dirz;
    if (mode != 0) {
        pEm->Cdir.x += pP_ptr->Cdir.x;
        pEm->Cdir.y += pP_ptr->Cdir.y;
        pEm->Cdir.z += pP_ptr->Cdir.z;
    }
}

void Em2f_Pl_to_dmg(ENEMY_WORK *pPl, u8 dir);
void Em2f_Pl_to_die(ENEMY_WORK *pPl);

/* 1 when part 1 or 2 is within 700 of the player (pl set: the partner), on the same floor: damage dmg, which cannot
   kill, and its damage routine. -1 when it is held already. A hit that leaves 0 sets EM2E_ROOM_PL_LIFE_0. */
s32 hit_ck_main_em2f(ENEMY_WORK *pEm, s32 pl, s16 dmg) {
    PARTS_W *pPt;
    ENEMY_WORK *pPl;
    s32 i;
    s32 r;

    if (pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    for (i = 1; i < 3; i++) {
        pPt = &pEm->pSin_parts_ptr[i];

        if (pPl->Life < 0) {
            continue;
        }
        if (L_pos_ckXZ(&pPl->M.t, &pPt->Workm.t, 700) == 0) {
            continue;
        }
        if (pEm->nFloor != pPl->nFloor) {
            continue;
        }
        if (pPl->Damage_cnt & DAMAGE_NO_HIT) {
            return -1;
        }
        if (pl == 0) {
            r = Pl_life_down(dmg, 1);
        } else {
            r = Spl_life_down(pEm, dmg, 1);
        }
        switch (r) {
        case PL_LIFE_SPARED:
            G.Room_enemy_flg |= EM2E_ROOM_PL_LIFE_0;
            /* fallthrough */
        case 0:
            Em2f_Pl_to_dmg(pPl, Cdir_ck(pEm, pPl));
            break;
        case PL_LIFE_DEAD:
            Em2f_Pl_to_die(pPl);
            break;
        }
        Snd_se_enem(0, pEm);
        return 1;
    }
    return 0;
}

/* hit_ck_main_em2f on the player, then on the partner when there is one: the first answer that is not 0. */
s32 Atck_hit_ck_em2f(ENEMY_WORK *pEm, s16 dmg) {
    s32 r;

    if ((r = hit_ck_main_em2f(pEm, 0, dmg)) != 0) {
        return r;
    }
    if (G.Status_flg & STATUS_PARTNER) {
        if ((r = hit_ck_main_em2f(pEm, 1, dmg)) != 0) {
            return r;
        }
    }
    return 0;
}

/* Puts the actor pPl in its damage routine, number 0 or 1 by dir, safe from other hits meanwhile, with rumble. */
void Em2f_Pl_to_dmg(ENEMY_WORK *pPl, u8 dir) {
    pPl->Routine_1 = dir;
    pPl->Routine_0 = 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
    pPl->Damage_cnt |= DAMAGE_NO_HIT;
    rumble_add_motor0(3, 0);
    rumble_add_motor1(4, 0xC8, 3);
}

/* Starts the death routine of the actor pPl. */
void Em2f_Pl_to_die(ENEMY_WORK *pPl) {
    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

/* Takes an order from the body (its Hand_req): routine req, or with EM2E_HAND_REQ_DAMAGE damage routine req & 0xF. */
void Set_req(ENEMY_WORK *pEm, u8 req) {
    if (!(req & EM2E_HAND_REQ_DAMAGE)) {
        pEm->Routine_1 = req;
        *(s16 *)&pEm->Routine_2 = 0;
    } else {
        *(s32 *)&pEm->Routine_0 = ((req & 0xF) << 16) + 0x2000000;
    }
}

/* Takes 1 from each colour of its three parts, down to 0. */
void Pcolor_dec_em2f(ENEMY_WORK *pEm) {
    u32 i;
    PARTS_W *pP_ptr;
    u32 p0;
    u32 p1;
    u32 p2;

    for (i = 0; i < 3; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        p0 = pP_ptr->Poly_rgb.w & 0xFF;
        if (p0) {
            p0 -= 1;
        }
        p1 = pP_ptr->Poly_rgb.w & 0xFF00;
        if (p1 & 0xFF00) {
            p1 -= 0x100;
        }
        p2 = pP_ptr->Poly_rgb.w & 0xFF0000;
        if (p2 & 0xFF0000) {
            p2 -= 0x10000;
        }
        pP_ptr->Poly_rgb.w = p2 | p1 | p0;
    }
}

void Set_blood_em2f(ENEMY_WORK *pEm, u8 parts, u8 type) {
    EM2F_BLOOD_TBL *tbl = &blood_id_tbl_em2f[type];
    s32 dir = pEm->Cdir.y;
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[parts];
    SVECTOR Sv;

    Sv.x = 0;
    Sv.y = 0;
    Sv.z = 0;
    Esp_call((tbl->Id << 24) | (tbl->Type << 16) | tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
}

/* Sets up the two joints of the arms' skin (Iv_jh0_head, Iv_jh1_head) in the buffer at Mem_top; returns its end. */
s32 Iv_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    return Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh1_head,
                  Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh0_head, Mem_top));
}

/* Moves the vertices of the arm's two joints and draws it, unless it has burst. */
void Iv_Jh_move(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;

    if (pEm->Free.em2f.burst == 0) {
        pP_ptr = pEm->pSin_parts_ptr;
        MulJh(pEm, pP_ptr, Iv_jh0_head);
        MulJh(pEm, pP_ptr, Iv_jh1_head);
        Aida_Jh_sort(pEm);
    }
}
