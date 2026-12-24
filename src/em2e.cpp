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
#include "spl.h"
#include "em2e.h"
#define EM_LIFE_TYPE 0x2E
#include "em_life.h"

void Em2e_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_reverse(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_struck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_struck000(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_struck001(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_struck002(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_poison(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_poison00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_poison10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_poison20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_neck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_neck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_neck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_neck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_open(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_fall00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_fall10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_fall20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_gas(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_catch(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_catch00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_catch10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_catch20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2e_move_wait_event(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2e_event_wait_flag(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2e_event_wake(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_dmg_fire2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Die_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2e_die_grenade(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em2e_die_rocket(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Pl_dmg00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Pl_dmg10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Pl_dmg20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Pl_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Pl_die10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Pl_die20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2e_Mv_flower00(ENEMY_WORK *pEm, EM2E_FREE *pFp);
void Em2e_Mv_flower10(ENEMY_WORK *pEm, EM2E_FREE *pFp);
void Em2e_Mv_flower20(ENEMY_WORK *pEm, EM2E_FREE *pFp);

EM2E_HITSIZE Arm_hit_size[4] = {
    { 21, 1000 },
    { 23, 800 },
    { 15, 1000 },
    { 17, 800 },
};

EM2E_HAND Hand_tbl[] = {
    { 0xE, 2, 0, 0xC8, 0 },
    { 0xF, 2, 0, 0, 0 },
    { 0x14, 1, 0, 0x12C, 0 },
    { 0x15, 1, 0, 0, 0 },
    { 1, 2, 0, 0, 0 },
    { 5, 1, 0, 0, 0 },
    { 9, 2, 0, 0xFFF6, 0xFF9C },
    { 0xA, 1, 0, 0xFFEC, 0x96 },
};

u8 Hand_set_tbl[] = {
    2, 3, 5, 6,
    0, 1, 4, 7,
    0, 3, 6, 7,
    1, 2, 6, 7,
};

u8 fire_rnd_tbl[] = {
    0, 1, 9, 0xE, 5, 0xA, 0x14, 0x11, 2, 0x15, 0xA, 0, 7, 0xF, 3, 9,
};

ObjMoveFunc Em2e_routine_0[] = {
    Em2e_Init,
    Em2e_Move,
    Em2e_Damage,
    Em2e_Die,
    Em2e_Scenario,
    NULL,
    NULL,
    Em2e_Dead,
};

u8 Type_rno_tbl[] = {
    0, 1, 0, 1, 8, 8, 9, 0xB,
};

ObjMoveFunc em2e_move_tbl[] = {
    Em2e_Mv_taiki,
    Em2e_Mv_walk,
    Em2e_Mv_reverse,
    Em2e_Mv_turn,
    Em2e_Mv_struck,
    Em2e_Mv_poison,
    Em2e_Mv_neck,
    Em2e_Mv_open,
    Em2e_Mv_fall,
    Em2e_Mv_gas,
    Em2e_Mv_catch,
    em2e_move_wait_event,
};

u8 no_atck_rnd[] = {
    0xF, 0x1E, 0x3C, 0x2D, 0xF, 0x1E, 0x3C, 0x2D,
};

ObjMoveFunc Mv_struck00_tbl[] = {
    Em2e_Mv_struck000,
    Em2e_Mv_struck001,
    Em2e_Mv_struck002,
};

ObjMoveFunc mv_poison_tbl[] = {
    Em2e_Mv_poison00,
    Em2e_Mv_poison10,
    Em2e_Mv_poison20,
    Em2e_Mv_poison30,
};

u8 poison_time_tbl[] = {
    0x1E, 0xF, 0, 0xF, 0xF, 0, 0xF, 0x1E,
};

ObjMoveFunc mv_neck_tbl[] = {
    Em2e_Mv_neck00,
    Em2e_Mv_neck10,
    Em2e_Mv_neck20,
};

ObjMoveFunc mv_fall_tbl[] = {
    Em2e_Mv_fall00,
    Em2e_Mv_fall10,
    Em2e_Mv_fall20,
};

ObjMoveFunc move_catch_tbl[] = {
    Em2e_Mv_catch00,
    Em2e_Mv_catch10,
    Em2e_Mv_catch20,
};

ObjMoveFunc gEm2eWaitEventTbl[] = {
    em2e_event_wait_flag,
    em2e_event_wake,
};

ObjMoveFunc em2e_dmg_tbl[] = {
    Em2e_dmg_nml,
    Em2e_dmg_nml,
    Em2e_dmg_nml,
    Em2e_dmg_combo,
    Em2e_dmg_nml,
    Em2e_dmg_nml,
    Em2e_dmg_nml,
    Em2e_dmg_nml,
    Em2e_dmg_gnml,
    Em2e_dmg_fire,
    Em2e_dmg_H2SO4,
    Em2e_dmg_nml,
    Em2e_dmg_nml,
    Em2e_dmg_spark,
    Em2e_dmg_combo,
    Em2e_dmg_fire2,
    Em2e_dmg_ftl,
    Em2e_dmg_combo,
    Em2e_dmg_ftl,
};

u8 combo_mark_rnd[] = {
    0xB, 0xA, 0xE, 0x14, 0, 1, 5, 0x15,
};

ObjMoveFunc em2e_die_tbl[] = {
    Em2e_Die_nml,
    Em2e_Die_nml,
    Em2e_Die_nml,
    Em2e_Die_nml,
    Em2e_Die_ftl,
    Em2e_Die_ftl,
    Em2e_Die_ftl,
    Em2e_Die_ftl,
    em2e_die_grenade,
    Em2e_Die_fire,
    Em2e_Die_H2SO4,
    Em2e_Die_nml,
    Em2e_Die_nml,
    Em2e_Die_spark,
    Em2e_Die_nml,
    Em2e_Die_fire,
    em2e_die_rocket,
    Em2e_Die_nml,
    em2e_die_rocket,
};

ObjMoveFunc pldmg_tbl[] = {
    Em2e_Pl_dmg00,
    Em2e_Pl_dmg10,
    Em2e_Pl_dmg20,
};

ObjMoveFunc pldie_tbl[] = {
    Em2e_Pl_die00,
    Em2e_Pl_die10,
    Em2e_Pl_die20,
};

Em2eSubFunc move_flower_tbl[] = {
    Em2e_Mv_flower00,
    Em2e_Mv_flower10,
    Em2e_Mv_flower20,
};

EM2E_BLOOD_TBL blood_id_tbl_em2e[] = {
    { 0, 1, 0x10, 0x1800 },
    { 0, 1, 0x10, 0x1000 },
    { 0x85, 4, 0, 0x1000 },
    { 0x85, 1, 0, 0x1000 },
    { 0, 5, 0x18, 0x1000 },
    { 0, 5, 0, 0x800 },
    { 0, 5, 0x18, 0x1800 },
    { 0x84, 7, 8, 0xC00 },
    { 0x84, 7, 8, 0x1400 },
    { 0x86, 0, 0, 0x1000 },
    { 0x84, 0xC, 0, 0x1800 },
    { 0, 0, 0, 0 },
};

/* Each frame unless G.Stop_flg halts it: clears the last order to the arms (Hand_req), then the timers, the
   routine, a spark while Biri_cnt runs, objects, walls and the parts' world matrices. Stay counts the frames it has
   not moved. */
void Em12e(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Free.em2e.Hand_req != 0) {
            pEm->Free.em2e.Hand_req = 0;
            pEm->Free.em2e.Req_att = 0;
        }
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em2e.No_fire != 0) {
            pEm->Free.em2e.No_fire--;
        }
        Em2e_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        if (pEm->Free.em2e.Biri_cnt != 0) {
            pEm->Free.em2e.Biri_cnt--;
            Set_blood_em2e(pEm, fire_rnd_tbl[Rnd() & 0xF], 9);
        }
        if (pEm->Free.em2e.Nomove_flg != 0) {
            Oba_ck_em2e(pEm);
        } else {
            Oba_ck_em(pEm);
        }
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
        Get_workm(pEm);
        if (pEm->M.t.x == pEm->Old_x && pEm->M.t.z == pEm->Old_z) {
            pEm->Free.em2e.Stay++;
        } else {
            pEm->Free.em2e.Stay = 0;
        }
    }
}

/* Start: health, hit box, shadow, and the arms it spawns (kind 0x2F), four of them, or three with
   EM2E_TYPE_THREE_ARMS. */
void Em2e_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;
    PARTS_W *pP_ptr;
    EM2E_HAND *handset;
    ENEMY_WORK *pSet;
    u8 *tbl;
    u8 i;
    s32 penalty;
    u8 act;

    *(s32 *)&pEm->Routine_0 = (Type_rno_tbl[pEm->Type & EM2E_TYPE_KIND_MASK] << 16) + 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) {
        pEm->Free.w[i] = 0;
    }
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    if (G.System_flg & SYS_EASY) {
        penalty = 20;
        pEm->Life = Em2e_life_easy[Rnd() & 0xF];
    } else {
        penalty = 50;
        pEm->Life = Em2e_life[Rnd() & 0xF];
    }
    pEm->Life += Rnd() & 3;
    if (Flg_ck(G.Common_flg, COMMON_FLG_ANTI_BOW_GAS) != 0) {
        pEm->Life -= penalty;
    }
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;
    pFp->Life_half = pEm->Life >> 1;
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->Neck_no = 9;
    pEm->Neck_flg = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    pP_ptr->Free.neck.Add_dir_y = 12;
    pP_ptr->Free.neck.L_rot_y = 0x200;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pP_ptr->Free.neck.Add_dir_z = 0;
    pP_ptr->Free.neck.L_rot_z = 0;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 800;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].At_w = 700;
    pEm->Atd[0].At_d = 600;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;
    pEm->Eff_at_r = 800;
    for (i = 0; i < 26; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg |= PARTS_BE_OWN_VIEW;
    }
    pFp->Twins_flg = Ck_em_id(pEm, &pFp->pTg_em, 0x2E, 1);
    pFp->Stick_cnt = 90;
    tbl = &Hand_set_tbl[(Rnd() & 3) * 4];
    act = Rnd() & 3;
    for (i = 0; i < ((pEm->Type & EM2E_TYPE_THREE_ARMS) ? 3 : 4); i++) {
        handset = &Hand_tbl[*tbl++];
        pSet = Set_enemy_work(0x2F);
        if (pSet != NULL) {
            pSet->Type = handset->No + 1;
            pSet->Free.em2f.Att = handset->Att;
            pSet->Free.em2f.Set_fx = handset->Fx;
            pSet->Free.em2f.Set_fy = handset->Fy;
            pSet->Free.em2f.Set_fz = handset->Fz;
            pSet->pEnemy_ptr = pEm;
            pSet->nFloor = pEm->nFloor;
            pSet->Free.em2f.Act_type = i == act;
            pSet->Free.em2f.Hand_no = i;
            pFp->Hand_rest |= 1 << i;
            Kage_work_set(&pSet->pKage_work, 0, 0x320190, 0, &pSet->M.t);
        }
    }
    pEm->Type &= ~(EM2E_TYPE_THREE_ARMS | 0xE0);
    if (pEm->Id == 0x2E) {
        G.pPldamage_Em[0x1E] = Pldamage_Em22e;
        G.pPldie_Em[0x1E] = Pldie_Em22e;
    } else {
        G.pPldamage_Em[0x29] = Pldamage_Em22e;
        G.pPldie_Em[0x29] = Pldie_Em22e;
    }
    switch (pEm->Type) {
        case 4 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET:
        case 5 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET:
            pEm->anim.w = 0x0C5A0000;
            Joint_move(pEm, Kan, Seq, 0x40);
            pEm->Be_flg |= EM_BE_THROUGH_WALLS | EM_BE_NO_SHADOW;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Kage_work_set(&pEm->pKage_work, 0xFE0C, 0x03840708, 0, &pEm->pSin_parts_ptr[10].Workm.t);
            break;
        case 6:
            pEm->Be_flg &= ~(EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH);
            Kage_work_set(&pEm->pKage_work, 0xFD440000, 0x07080384, 0, &pEm->M.t);
            pEm->Atd[0].Ofs_x = 100;
            pEm->Atd[0].Ofs_z = -300;
            pEm->Atd[0].At_w = 1000;
            pEm->Atd[0].At_d = 500;
            break;
        default:
            pEm->anim.w = 0;
            Joint_move(pEm, Kan, Seq, 0x40);
            Kage_work_set(&pEm->pKage_work, 0xFE70, 0x03E80898, 0, &pEm->pSin_parts_ptr[10].Workm.t);
            break;
    }
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_2;
}

void Em2e_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    if (pFp->No_atck != 0) {
        pFp->No_atck--;
    }
    if (pFp->No_catch != 0) {
        pFp->No_catch--;
    }
    if (pFp->No_poison != 0) {
        pFp->No_poison--;
    }
    if (pFp->No_atck2[0] != 0) {
        pFp->No_atck2[0]--;
    }
    if (pFp->No_atck2[1] != 0) {
        pFp->No_atck2[1]--;
    }
    if (pFp->No_rev != 0) {
        pFp->No_rev--;
    }
    Get_target_pl_em2e(pEm);
    em2e_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    Hand_atck_ck(pEm);
    Em2e_Move_flower(pEm);
    Rot_neck_em(pEm, pEm->Cdir.y + (pEm->Free.em2e.Rev_flg << 0xB));
    Set_flower(pEm);
    pEm->Free.em2e.Rno1_stk = pEm->Routine_1;
    pEm->Free.em2e.Rno2_stk = pEm->Routine_2;
    pEm->Free.em2e.Rno3_stk = pEm->Routine_3;
    if (pFp->Twins_flg != 0 && pFp->pTg_em->Life < 0) {
        pFp->Twins_flg = 0;
    }
    if ((G.Room_enemy_flg & EM2E_ROOM_PL_LIFE_0) && G.Player.Life > 0) {
        G.Room_enemy_flg &= ~EM2E_ROOM_PL_LIFE_0;
    }
}

/* Waits until a living target comes within 10000, and walks (routine 1) 30 frames later. Kind 2, placed with
   EM_TYPE_NO_TARGET and _AIM_LAST, does nothing until the script sets Sce_free0. */
void Em2e_Mv_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    switch (pEm->Routine_2) {
    case 0:
        if (pEm->Type == (2 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET)) {
            if (pEm->Sce_free0 == 0) {
                return;
            }
            pEm->Type &= EM_TYPE_NUMBER_MASK;
        }
        pEm->Routine_2 = 1;
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_SWAY;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        pEm->anim.w =pEm->Free.em2e.Rev_flg * 0x0D000000 + 0x3F00;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pEm->Free.em2e.Nomove_flg = 1;
        /* fallthrough */
    case 1:
        if ((pEm->Free.em2e.Target_pl != 0) ? ((u32)(pEm->L_spl & L_SPL_DIST_MASK) < 10000) : (pEm->L_pl < 10000)) {
            if (pTg->Life >= 0) {
                pEm->Routine_2 = 2;
                pEm->Timer0 = 0x1E;
                pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_SWAY_2;
                pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
                pEm->Neck_flg &= ~NECK_AHEAD_Y;
            }
        }
        break;
    case 2:
        if (--pEm->Timer0 == 0) {
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em2e.Stay = 0;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x40);
    Head_open_ck(pEm);
    Fire_die_ck(pEm);
}

/* With Die_cnt at EM2E_DIE_BURN it burns to death (Em2e_Die_fire), or with Sick_flg set is dead at once (Routine_0 7).
   Nothing gives it that value. */
void Fire_die_ck(ENEMY_WORK *pEm) {
    if (pEm->Free.em2e.Die_cnt == EM2E_DIE_BURN) {
        if (pEm->Free.em2e.Sick_flg == 0) {
            *(s32 *)&pEm->Routine_0 = 0x030A0000;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x07000000;
        }
    }
}

/* Walks toward the target by the way Root_ck finds. Once Stick_cnt has run out it stands for 90 frames; after 120
   frames without getting on it turns aside (routine 3). */
void Em2e_Mv_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    EM2E_FREE *pFp;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    pFp = &pEm->Free.em2e;
    switch (pEm->Routine_2) {
    case 0:
        if (pEm->Type == (2 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET)) {
            if (pEm->Sce_free0 == 0) {
                return;
            }
            pEm->Type &= EM_TYPE_NUMBER_MASK;
        }
        pEm->Routine_2 = 1;
        pEm->anim.w = ((pEm->Free.em2e.Rev_flg * 0xD + 1) << 0x18) + 0x3F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x40);
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pFp->Hand_req = EM2E_HAND_REQ_SWAY_2;
        pFp->Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        pFp->Nomove_flg = 0;
        pEm->Free.em2e.Stay = 0;
        break;
    case 1:
        Root_ck(pEm, &pTg->M.t, 0, 0);
        pEm->Cdir.y += Em2e_goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 6);
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x40);
        Add_speedXZ(pEm, 0);
        if (pFp->Stick_cnt == 0) {
            pEm->Routine_2 = 2;
        }
        if (pFp->Stay > 120) {
            pEm->Routine_1 = 3;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        break;
    case 2:
        pEm->Routine_2 = 3;
        pEm->Timer0 = 0x5A;
        /* fallthrough */
    case 3:
        Root_ck(pEm, &pTg->M.t, 0, 0);
        pEm->Cdir.y += Em2e_goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 6);
        pFp->No_atck = 0;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x40);
        if (--pEm->Timer0 == 0) {
            pEm->Routine_2 = 1;
            pEm->Free.em2e.Stay = 0;
        }
        break;
    }
    Mv_walk00(pEm);
}

/* What walking may turn into: reversing (routine 2) with the target behind it within 3000, waiting (0) once it is
   dead, an attack (Em2e_atck_ck), opening the head (Head_open_ck) or burning (Fire_die_ck). */
void Mv_walk00(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg;
    s32 dist;
    s16 r;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Free.em2e.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    Em_seq_sound(pEm);
    pEm->Cdir.y += 0x800 + (pEm->Free.em2e.Rev_flg << 0xB);
    r = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x200);
    pEm->Cdir.y -= 0x800 + (pEm->Free.em2e.Rev_flg << 0xB);
    if (dist < 3000 && r == 0 && pEm->Free.em2e.No_rev == 0) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    if (pTg->Life < 0) {
        pEm->Routine_1 = 0;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Em2e_atck_ck(pEm);
    Head_open_ck(pEm);
    Fire_die_ck(pEm);
}

// Picks the attack on the target by its distance and side: the kill, the hold, the strike or the poison.
// (Rev_flg once through pFp and once through pEm: 1 instruction differs the other way)
void Em2e_atck_ck(ENEMY_WORK *pEm) {
    s32 range;
    ENEMY_WORK *pTg;
    s16 sa;
    s16 sb;
    s32 dist;
    s16 neck;
    PARTS_W *pP_ptr;
    EM2E_FREE *pFp;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    pFp = &pEm->Free.em2e;
    if (pEm->Free.em2e.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    if (pTg->Life < 0) {
        return;
    }
    if (G.Room_enemy_flg & EM2E_ROOM_HOLDING) {
        pFp->No_catch = 0x1E;
        pFp->No_atck = 0x1E;
        return;
    }
    pP_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    neck = pP_ptr->Cdir.y;
    if (pFp->Target_pl == 0 && (G.Room_enemy_flg & EM2E_ROOM_PL_LIFE_0) && !(pEm->Free.em2e.Die_cnt & EM2E_DIE_BURN) &&
        pFp->Rev_flg == 0) {
        sa = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, (pEm->Free.em2e.Rev_flg << 0xB) + 0x100);
        if (dist < 0xA8D && sa == 0 && pTg->Life == 0) {
            pEm->Routine_1 = 6;
            *(s16 *)&pEm->Routine_2 = 0;
            pTg->Life = -1;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        }
        return;
    }
    if (pFp->Twins_flg != 0 && pFp->pTg_em->Free.em2e.Rev_flg == 0 && (G.Room_enemy_flg & EM2E_ROOM_PL_LIFE_0)) {
        return;
    }
    if (pFp->No_catch == 0) {
        sb = Parts_to_pl(pEm, 0xB, 1, &range);
        sa = Parts_to_pl(pEm, 0xB, 0x200, &range);
        if (range < 0x5DD && sa == 0 && (0x800 - neck) * sb >= 0 && !(pEm->Free.em2e.Die_cnt & EM2E_DIE_BURN) &&
            pFp->Target_pl == 0 && !(pTg->Damage_cnt & DAMAGE_NO_HIT)) {
            pEm->Routine_1 = 0xA;
            *(s16 *)&pEm->Routine_2 = 0;
            G.Room_enemy_flg |= EM2E_ROOM_HOLDING;
            rumble_add_motor0(3, 0);
            rumble_add_motor1(6, 0x96, 0);
            return;
        }
    }
    pEm->Cdir.y += neck;
    sa = Em2e_goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x100);
    pEm->Cdir.y -= neck;
    if (dist < 0xFA1 && sa == 0 && pFp->No_atck == 0 && !(G.Room_enemy_flg & EM2E_ROOM_STRIKING) &&
        pTg->Routine_0 == 1 &&
        pTg->Routine_1 != 2) {
        pEm->Routine_1 = 4;
        *(s16 *)&pEm->Routine_2 = 0;
        return;
    }
    pEm->Cdir.y += neck;
    sa = Em2e_goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x100);
    pEm->Cdir.y -= neck;
    if (dist >= 0xFA0 && dist < 0x2329 && sa == 0 && pFp->No_poison == 0 && !(pEm->Free.em2e.Die_cnt & EM2E_DIE_BURN)) {
        pEm->Routine_1 = 5;
        *(s16 *)&pEm->Routine_2 = 0;
        pFp->Poison_type = 0;
    }
}

/* Changes front and back: Em2e_Mv_rev00 for Routine_2 0, else Em2e_Mv_rev10. */
void Em2e_Mv_reverse(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em2e_Mv_rev00(pEm, Kan, Seq);
    } else {
        Em2e_Mv_rev10(pEm, Kan, Seq);
    }
}

/* Reverses with a step: plays animation 7 of its side and moves by it, the hit box staying behind, then Mv_rev00_0. */
void Em2e_Mv_rev00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pEm->anim.w =((pEm->Free.em2e.Rev_flg * 0xD + 7) << 0x18) + 0x3F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x40);
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        pFp->Nomove_flg = 1;
    } else {
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
            Mv_rev00_0(pEm);
            return;
        }
        Add_speedXZ(pEm, 0);
    }
    pEm->Atd[0].Ofs_x -= pEm->Spd.v.x;
}

/* Ends a reversal: Rev_flg changes over, the hit box goes to the other side, and it walks again, free to attack and
   with no new reversal for 60 frames. By chance it spits instead (routine 5) when the target is running (its
   Routine_1 2). */
void Mv_rev00_0(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg;
    EM2E_FREE *pFp;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    pFp = &pEm->Free.em2e;
    pFp->Rev_flg ^= 1;
    pEm->Atd[0].Ofs_x = (pFp->Rev_flg == 0) ? 0x320 : -0x320;
    pFp->No_rev = 0x3C;
    pEm->Routine_1 = 1;
    *(s16 *)&pEm->Routine_2 = 0;
    pEm->Neck_flg &= ~NECK_AHEAD_Y;
    Head_open_ck(pEm);
    if ((*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x01020000 && ((0xBD0 >> (Rnd() & 0xF)) & 1)) {
        pEm->Routine_1 = 5;
        pFp->Poison_type = 1;
    }
    pFp->No_poison = 0;
    pFp->No_atck = 0;
    pFp->No_catch = 0;
}

/* Reverses on the spot: animation 5 of its side while the hit box slides across, then Mv_rev00_0, which clears the
   No_atck set just before. */
void Em2e_Mv_rev10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pEm->anim.w = (pEm->Free.em2e.Rev_flg * 0xD + 5) << 0x18;
    }
    pEm->Atd[0].Ofs_x += pFp->Rev_flg != 0 ? 0x2B : -0x2B;
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        pEm->Free.em2e.No_atck = no_atck_rnd[Rnd() & 7];
        Mv_rev00_0(pEm);
    }
}

/* Turns a quarter of a turn away from the target, to either side when it faces it, then walks; Mv_walk00's checks
   go on. */
void Em2e_Mv_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s16 r;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        r = Em2e_goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 1);
        r = -r;
        pEm->Timer0 = r;
        if (r == 0) {
            pEm->Timer0 = (Rnd() & 1) ? 1 : -1;
        }
        pEm->Timer1 = 0x400;
        pEm->Timer0 *= 6;
    }
    pEm->Cdir.y += pEm->Timer0;
    pEm->Timer1 -= 6;
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, 0x40);
    if (pEm->Timer1 < 0) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Mv_walk00(pEm);
}

/* The strike: the step for Routine_2. */
void Em2e_Mv_struck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Mv_struck00_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Fire_die_ck(pEm);
}

/* Starts the strike: damage 15, animation 2 of its side, and EM2E_ROOM_STRIKING, which keeps the others from
   striking. */
void Em2e_Mv_struck000(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Routine_2 = 1;
    pEm->Free.em2e.Dmg_point = 0xF;
    pEm->anim.w =((pEm->Free.em2e.Rev_flg * 0xD + 2) << 0x18) + 0x3F00;
    pEm->Neck_flg &= ~NECK_AHEAD_Y;
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, 0x40);
    pEm->Spd.v.z = 0;
    pEm->Spd.v.x = 0;
    G.Room_enemy_flg |= EM2E_ROOM_STRIKING;
    pEm->Timer2 = 0;
    pEm->Free.em2e.Stick_cnt = 0x5A;
    pEm->Free.em2e.Nomove_flg = 0;
}

/* The swing: in frames with SEQ_MARK_1 the arms hit, once (Arm_hit_ck). A frame with SEQ_MARK_2 lets the others
   strike, and goes to step 2 when an arm's end, part 17 or 23, is in a wall. */
void Em2e_Mv_struck001(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s16 eos;
    s32 chr_type;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x40);
    Em2e_goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x300);
    Spd_get(pEm, Kan, Seq, 0);
    eos = Joint_move(pEm, Kan, Seq, 0x40);
    Add_speedXZ(pEm, 0);
    pEm->Atd[0].Ofs_x -= pEm->Spd.v.x;
    chr_type = *pEm->pNow_seq;
    Em_seq_sound(pEm);
    if ((chr_type & SEQ_MARK_1) && pEm->Timer2 == 0) {
        pEm->Timer2 = Arm_hit_ck(pEm);
    }
    if (chr_type & SEQ_MARK_2) {
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pEm->Free.em2e.No_atck2[0]++;
        pEm->Free.em2e.No_atck2[1]++;
        if (Ck_schit_parts(pEm, 0x11, 0x28) || Ck_schit_parts(pEm, 0x17, 0x28)) {
            *(s16 *)&pEm->Routine_2 = 0x200;
        }
    }
    if (eos != 0) {
        Mv_struck001_0(pEm);
    }
}

/* Ends the strike: random waits before the next strike and spit, 15 frames before the next hold when it hit, and it
   walks again. */
void Mv_struck001_0(ENEMY_WORK *pEm) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    pFp->No_atck = no_atck_rnd[Rnd() & 7];
    pFp->No_poison = no_atck_rnd[Rnd() & 7] + 0x1E;
    pFp->No_catch = (pEm->Timer2 != 0) ? 0xF : 0;
    pEm->Atd[0].Ofs_x = (pEm->Free.em2e.Rev_flg == 0) ? 0x320 : -0x320;
    pEm->Routine_1 = 1;
    *(s16 *)&pEm->Routine_2 = 0;
    Head_open_ck(pEm);
}

/* After an arm met a wall: animation 6 of its side, in which the arms can still hit once, then Mv_struck001_0. */
void Em2e_Mv_struck002(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w =((pEm->Free.em2e.Rev_flg * 0xD + 6) << 0x18) + 0x3F00;
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        Mv_struck001_0(pEm);
    }
    Add_speedXZ(pEm, 0);
    if ((*pEm->pNow_seq & SEQ_MARK_1) && pEm->Timer2 == 0) {
        pEm->Timer2 = Arm_hit_ck(pEm);
    }
}

/* The spit: the step for Routine_2. */
void Em2e_Mv_poison(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    mv_poison_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* Starts the spit: Em_next is the effect's kind, Poison_type, 8 more when Id is not 0x2E. With the head closed it
   opens it first (step 2), else step 1. */
void Em2e_Mv_poison00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;
    u8 v = pFp->Poison_type;

    if (pEm->Id != 0x2E) {
        v += 8;
    }
    pFp->Em_next = v;
    pFp->Stick_cnt = 0x5A;
    pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
    pFp->Nomove_flg = 0;
    *(s16 *)&pEm->Routine_2 = 0x100;
    pEm->anim.w =pEm->Free.em2e.Rev_flg * 0x0D000000 + 0x3F00;
    if (pFp->Flower_flg == 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        pFp->Flower_r0 = 1;
        pFp->Flower_r1 = 0;
        pFp->Flower_free = 0x20;
    }
}

/* Spits (effect 0x1D) from part 11 at the frame with SEQ_MARK_1, and ends at the one with SEQ_MARK_2. */
void Em2e_Mv_poison10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR sv;
    PARTS_W *pP_ptr;
    PARTS_W *pO_ptr;
    s32 chr_type;
    s32 dir;

    Joint_move(pEm, Kan, Seq, 0x40);
    chr_type = *pEm->pNow_seq;
    if (pEm->Routine_3 == 0) {
        if (chr_type & SEQ_MARK_1) {
            pP_ptr = pEm->pSin_parts_ptr;
            pEm->Routine_3 = 1;
            pO_ptr = &pP_ptr[pEm->Neck_no];
            dir = pEm->Cdir.y + pO_ptr->Cdir.y + (pEm->Free.em2e.Rev_flg << 0xB);
            sv.x = sv.y = sv.z = 0;
            Esp_call((pEm->Free.em2e.Em_next << 0x10) | 0x1D000C00, dir, &pP_ptr[11].Workm, &sv);
            Snd_se_enem(3, pEm);
        }
    } else if (chr_type & SEQ_MARK_2) {
        Em2e_Mv_poison30(pEm, Kan, Seq);
    }
}

void Em2e_Mv_poison20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;
    SVECTOR sv;
    PARTS_W *pP_ptr;
    s16 dir;

    switch (pEm->Routine_3) {
    case 0:
        if (pFp->Flower_r1 == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        pEm->Routine_3 = 2;
        pFp->Flower_r0 = 2;
        pFp->Flower_r1 = 0;
        pFp->Flower_free = 0x20;
        pP_ptr = pEm->pSin_parts_ptr;
        dir = pEm->Cdir.y + pP_ptr[9].Cdir.y + (pEm->Free.em2e.Rev_flg << 0xB);
        sv.x = sv.y = sv.z = 0;
        Esp_call((pEm->Free.em2e.Em_next << 0x10) | 0x1D000C00, dir, &pP_ptr[11].Workm, &sv);
        Snd_se_enem(3, pEm);
        break;
    case 2:
        if (pFp->Flower_r1 != 0) {
            Em2e_Mv_poison30(pEm, Kan, Seq);
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x40);
}

/* Ends the spit: walks again, the next one 60 to 90 frames off. */
void Em2e_Mv_poison30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 time = poison_time_tbl[Rnd() & 7] + 60;

    pEm->Routine_1 = 1;
    *(s16 *)&pEm->Routine_2 = 0;
    pEm->Spd.v.z = 0;
    pEm->Spd.v.x = 0;
    pEm->Free.em2e.No_poison = time;
}

/* The killing hold on the player: the step for Routine_2, the arms kept from striking (No_atck2). */
void Em2e_Mv_neck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    mv_neck_tbl[pEm->Routine_2](pEm, Kan, Seq);
    pEm->Free.em2e.No_atck2[0] = 1;
    pEm->Free.em2e.No_atck2[1] = 1;
}

/* Draws the player in: turned toward it and pulled at 100 a frame until within 1500, then step 1. */
void Em2e_Mv_neck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    s16 ck = 0;
    s16 d2;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_RAISE;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pEm->anim.w = ((pEm->Free.em2e.Rev_flg * 0xD) << 0x18) + 0x3F00;
        G.Room_enemy_flg |= EM2E_ROOM_STRIKING;
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        pPl->pEnemy_ptr = pEm;
        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        *(s32 *)&pPl->Routine_0 = 0x06000000;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pPl->Damage_cnt |= DAMAGE_NO_HIT;
        ((ENEMY_WORK *)&G.Player)->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
        pPl->Spd.v.x = 0x64;
        pPl->Spd.v.z = 0;
        Snd_se_enem(0xC, pEm);
    }
    Joint_move(pEm, Kan, Seq, 0x40);
    d2 = Goto00_ck(pPl, pEm->M.t.x, pEm->M.t.z, 0x100);
    if (d2 != 0) {
        pPl->Cdir.y += d2;
    } else {
        ck = 1;
    }
    if (pEm->L_pl >= 0x5DD) {
        Add_speedXZ(pPl, Direction_ck(pPl->M.t.x, pPl->M.t.z, pEm->M.t.x, pEm->M.t.z) - pPl->Cdir.y);
    } else {
        ck |= 2;
    }
    if (ck == 3) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Free.em2e.Req_att = 0xFF;
    }
}

/* Lifts the player: animations 8 and 9, with the player in step 1 of its own death routine (Pldie_Em22e), then step
   2. */
void Em2e_Mv_neck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    switch (pEm->Routine_3) {
    case 0:
        pEm->anim.w = 0x08003F00;
        pEm->Routine_3 = 1;
        pEm->Free.em2e.Flower_flg = 0;
        pEm->Cdir.y += pEm->Free.em2e.Rev_flg << 0xB;
        Set_base_pos(pPl, Kan, Seq, 0);
        pPl->Cdir.y = pEm->Cdir.y + 0x800;
        pPl->Routine_1 = 1;
        pPl->Routine_2 = 0;
        pPl->Routine_3 = 0;
        G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
        rumble_add_motor0(3, 0);
        rumble_add_motor0(4, 8);
        rumble_add_motor0(3, 0x14);
        rumble_add_motor1(0x14, 0xC8, 0);
        rumble_add_motor1_ramp(0x1E, 0xC8, 0x32, 0x14);
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
            pEm->Routine_3 = 2;
            pEm->anim.w = 0x09003F00;
        }
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
            *(s16 *)&pEm->Routine_2 = 0x200;
        }
        break;
    }
}

/* Bites the player's head off: at the frame with SEQ_MARK_1 part 8 goes, and parts 15 to 18 for an odd Id. After
   that it stands with its head open. */
void Em2e_Mv_neck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    u32 chr_type;
    u32 i;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x0A003F00;
        rumble_add_motor1(0x14, 0x78, 0);
        rumble_add_motor1_ramp(0x1E, 0x78, 0x28, 0x14);
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
            pEm->Routine_3 = 2;
            pEm->anim.w = 0x3F00;
        }
        chr_type = *pEm->pNow_seq;
        if (chr_type & SEQ_MARK_1) {
            rumble_add_motor0(0x1E, 0);
            rumble_add_motor1(3, 0xC8, 5);
            rumble_add_motor1(3, 0xC8, 0xF);
            rumble_add_motor1(8, 0xC8, 0x19);
            rumble_add_motor1_ramp(0x3C, 0xC8, 0, 0x21);
            pPl->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_ACTIVE;
            if (pPl->Id & PL_ID_CLAIRE) {
                for (i = 0xF; i < 0x13; i++) {
                    pP_ptr = &pPl->pSin_parts_ptr[i];
                    pP_ptr->Be_flg &= ~PARTS_BE_ACTIVE;
                }
            }
            Snd_se_enem(7, pEm);
            Set_blood_em2e(pPl, 8, 8);
        }
        if (chr_type & SEQ_MARK_2) {
            Set_blood_em2e(pEm, Rnd() % 3 + 0xB, 4);
            if (!(Rnd() & 3)) {
                Set_blood_em2e(pEm, Rnd() % 3 + 0xB, 5);
            }
        }
        if (chr_type & SEQ_MARK_3) {
            Set_blood_em2e(pPl, 8, 8);
        }
        break;
    case 2:
        pEm->Free.em2e.Flower_flg = 1;
        pEm->Free.em2e.Flower_rate = 0x100;
        if (!(Rnd() & 0xF)) {
            Set_blood_em2e(pEm, Rnd() % 3 + 0xB, 4);
        }
        Joint_move(pEm, Kan, Seq, 0x40);
        break;
    }
}

/* Opens its head, then walks again and can be hurt. */
void Em2e_Mv_open(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w =pEm->Free.em2e.Rev_flg * 0x0D000000 + 0x3F00;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pFp->Flower_r0 = 1;
        pFp->Flower_r1 = 0;
        pFp->Flower_free = 8;
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pFp->Nomove_flg = 0;
    } else {
        if (!(Rnd() & 7)) {
            Set_blood_em2e(pEm, Rnd() % 3 + 0xB, 4);
        }
        if (pFp->Flower_r1 != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
    }
    Joint_move(pEm, Kan, Seq, 0x40);
}

/* The drop from above: the step for Routine_2, the arms kept from striking (No_atck2). */
void Em2e_Mv_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    mv_fall_tbl[pEm->Routine_2](pEm, Kan, Seq);
    pEm->Free.em2e.No_atck2[0] = 1;
    pEm->Free.em2e.No_atck2[1] = 1;
}

/* Waits above, turned to the target, until a living one comes within 4000; kind 5, placed with EM_TYPE_NO_TARGET and
   _AIM_LAST, waits for the script to set Sce_free0. */
void Em2e_Mv_fall00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    pEm->Neck_flg = NECK_OFF;
    pEm->Neck_no = 0;
    if (pEm->Type == (5 | EM_TYPE_AIM_LAST | EM_TYPE_NO_TARGET)) {
        if (pEm->Sce_free0 != 0) {
            *(s16 *)&pEm->Routine_2 = 0x100;
        }
    } else if ((pEm->Free.em2e.Target_pl != 0) ? ((u32)(pEm->L_spl & L_SPL_DIST_MASK) < 4000) : (pEm->L_pl < 4000)) {
        if (pTg->Life >= 0) {
            *(s16 *)&pEm->Routine_2 = 0x100;
        }
    }
    pEm->Cdir.y = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
    pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_IVYFALL;
    pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
}

/* Falls, faster by 80 a frame up to 640, until it reaches the ground. */
void Em2e_Mv_fall10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Spd.v.y = 0xF0;
        pEm->Free.em2e.Nomove_flg = 0;
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_NO_SHADOW) | EM_BE_NOT_PUSHED;
    }
    pEm->Spd.v.y += 0x50;
    if (pEm->Spd.v.y > 0x280) {
        pEm->Spd.v.y = 0x280;
    }
    Add_speedXYZ(pEm, 0, 0);
    if (pEm->M.t.y >= pEm->Ground) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        pEm->Type &= EM_TYPE_NUMBER_MASK;
        pEm->M.t.y = pEm->Ground;
        Snd_se_enem(0xA, pEm);
    }
}

void Em2e_Mv_fall20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Timer0 = 0xF;
        pEm->Routine_3 = 1;
        pEm->Neck_no = 9;
        pEm->Neck_flg &= ~NECK_OFF;
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x40) == 0) {
            if (Joint_move(pEm, Kan, Seq, 0x40) == 0) {
                break;
            }
        }
        pEm->Routine_3 = 2;
        pEm->anim.w =0x0C000000;
        Joint_move(pEm, Kan, Seq, 0x40 | LATE_BACKWARD);
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_OKI;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x40 | LATE_BACKWARD);
        Joint_move(pEm, Kan, Seq, 0x40 | LATE_BACKWARD);
        if (*pEm->pNow_seq & SEQ_MARK_2) {
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
        break;
    }
}

void Em2e_Mv_gas(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pEm->Routine_2 = 1;
        pEm->Be_flg |= EM_BE_NOT_PUSHED | EM_BE_SCALED;
        pEm->anim.w =((pEm->Free.em2e.Rev_flg * 0xD + 0xC) << 0x18) + 0x760000;
        Joint_move(pEm, Kan, Seq, 0x100);
        pFp->Hand_req = EM2E_HAND_REQ_GAS;
        pFp->Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        pFp->Flower_rate = 0x60;
        pFp->Flower_flg = 1;
        pFp->Sick_flg = 1;
        pEm->Size = 0x1000;
        break;
    case 1:
        pEm->Size += 4;
        if (pEm->Size > 0x1100) {
            pEm->Routine_2 = 2;
            pEm->Size = 0x1100;
        }
        break;
    case 2:
        pEm->Size -= 4;
        if (pEm->Size <= 0x1000) {
            pEm->Routine_2 = 1;
            pEm->Size = 0x1000;
        }
        break;
    }
    pFp->No_atck2[0] = 1;
    pFp->No_atck2[1] = 1;
    Fire_die_ck(pEm);
}

/* The hold: the step for Routine_2, the arms kept from striking (No_atck2). */
void Em2e_Mv_catch(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_catch_tbl[pEm->Routine_2](pEm, Kan, Seq);
    pEm->Free.em2e.No_atck2[0] = 1;
    pEm->Free.em2e.No_atck2[1] = 1;
}

/* Seizes the player: puts it in its held routine (Pldamage_Em22e) and turns it round to it, then holds (step 1). */
void Em2e_Mv_catch00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    s16 r;
    u8 flower;

    if (pEm->Routine_3 == 0) {
        flower = pEm->Free.em2e.Flower_flg;
        pEm->Routine_3 = 1;
        pEm->Free.em2e.Nomove_flg = 1;
        pEm->Timer0 = 0x1E;
        pEm->Timer1 = 0x2D;
        pEm->Free.em2e.hold_cnt = 0x83;
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_RAISE;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        pEm->Free.em2e.Flower_flg = 0;
        pEm->Free.em2e.Stick_cnt = 0x5A;
        pEm->anim.w = ((pEm->Free.em2e.Rev_flg * 0xD + 8) << 0x18) + 0x3F00;
        pEm->Free.em2e.Em_next = flower;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        pPl->pEnemy_ptr = pEm;
        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        *(s32 *)&pPl->Routine_0 = 0x05000000;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pPl->Damage_cnt |= DAMAGE_NO_HIT;
        ((ENEMY_WORK *)&G.Player)->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
        Set_base_pos(pPl, Kan, Seq, 0);
        Snd_se_enem(0xD, pEm);
    }
    r = Goto00_ck(pPl, pEm->M.t.x, pEm->M.t.z, 0x100);
    if (r != 0) {
        pPl->Cdir.y += r;
    }
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        pPl->Cdir.y = pEm->Cdir.y + ((pEm->Free.em2e.Rev_flg ^ 1) << 0xB);
    }
}

/* Holds the player: after 45 frames, then 25, three spits with damage 20. With no life left (EM2E_ROOM_PL_LIFE_0)
   the head comes next (Em2e_Mv_neck20). It lets go when the player struggles free (Gacha_ch), dies, or hold_cnt runs
   out. */
void Em2e_Mv_catch10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR sv;
    u32 d0;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_SWAY_2;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        pEm->anim.w = ((pEm->Free.em2e.Rev_flg * 0xD + 9) << 0x18) + 0x3F00;
        /* fallthrough */
    case 1:
        if (--pEm->Timer1 == 0) {
            pEm->Routine_3 = 2;
            pEm->Free.em2e.hold_cnt--;
        }
        break;
    case 2:
        if ((G.Room_enemy_flg & EM2E_ROOM_PL_LIFE_0) && pEm->Free.em2e.Rev_flg == 0) {
            pEm->Routine_1 = 6;
            *(s16 *)&pEm->Routine_2 = 0x200;
            Set_base_pos(pPl, Kan, Seq, 0);
            Em2e_Mv_neck20(pEm, Kan, Seq);
            pPl->Routine_0 = 6;
            pPl->Routine_1 = 2;
            pPl->Routine_2 = 0;
            pPl->Routine_3 = 0;
            G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
            return;
        }
        pEm->Routine_3 = 3;
        pEm->Timer2 = 3;
        pEm->Timer3 = 1;
        Snd_se_enem(3, pEm);
        /* fallthrough */
    case 3:
        if (--pEm->Timer3 == 0) {
            pP_ptr = &pEm->pSin_parts_ptr[11];
            sv.x = pEm->Free.em2e.Rev_flg != 0 ? -0xC8 : 0xC8;
            sv.y = -0x1C2;
            sv.z = 0;
            Esp_call(0x1D030C00, pEm->Cdir.y + (pEm->Free.em2e.Rev_flg << 0xB), &pP_ptr->Workm, &sv);
            pEm->Timer3 = 4;
            if (--pEm->Timer2 == 0) {
                pEm->Routine_3 = 1;
                pEm->Timer1 = 0x19;
                d0 = Pl_life_down(0x14, 0);
                if (d0 != PL_LIFE_DEAD) {
                    pPl->Routine_2 = 2;
                    pPl->Routine_3 = 0;
                    if (d0 != 0) {
                        G.Room_enemy_flg |= EM2E_ROOM_PL_LIFE_0;
                    }
                } else {
                    pPl->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS);
                    Em2e_Pl_to_die(pPl);
                    pEm->Atd[0].At_w = 0x12C;
                    pEm->Atd[0].At_d = 0x12C;
                    *(s16 *)&pEm->Routine_2 = 0x200;
                    pEm->Be_flg = (pEm->Be_flg | EM_BE_NOT_PUSHED) & ~EM_BE_THROUGH_CHARACTERS;
                }
            }
        }
        break;
    }
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        pEm->anim.b[2] = 0x3F;
    }
    pEm->Timer0 -= Gacha_ch();
    if ((pEm->Timer0 < 0 && pPl->Life >= 0) || !(pEm->Free.em2e.hold_cnt & 0x7F)) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        pPl->Routine_1 = 2;
        pPl->Routine_2 = 0;
        pPl->Routine_3 = 0;
        pEm->Free.em2e.hold_cnt = 0;
    }
}

/* Lets go: animation 11 of its side, then walks again, with waits before the next strike, spit and hold. */
void Em2e_Mv_catch20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w =((pEm->Free.em2e.Rev_flg * 0xD + 0xB) << 0x18) + 0x3F00;
        pFp->Flower_flg = pFp->Em_next;
    }
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
        pFp->No_atck = 0x1E;
        pFp->No_poison = 0x1E;
        pFp->No_catch = 0x2D;
        G.Room_enemy_flg &= ~EM2E_ROOM_HOLDING;
        pEm->Free.em2e.Nomove_flg = 0;
        pEm->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS);
    }
}

void em2e_move_wait_event(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    gEm2eWaitEventTbl[pEm->Routine_2](pEm, Kan, Seq);
}

void em2e_event_wait_flag(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w =0x0C000000;
        pEm->Neck_flg |= NECK_AHEAD_Y;
        Joint_move(pEm, Kan, Seq, 0x40 | LATE_BACKWARD);
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_IVYFALL;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
    }
    if (Flg_ck(G.Common_flg, COMMON_FLG_ROOM_60B_SHUTTER_OPEN) != 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
    }
}

void em2e_event_wake(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = 0x33;
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x40 | LATE_BACKWARD) != 0) {
            pEm->anim.w =0x7F00;
            pEm->Routine_3 = 2;
        }
        if (pEm->Timer0 != 0) {
            pEm->Timer0--;
            pFp->Hand_req = EM2E_HAND_REQ_STRIKE;
            pFp->Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x20);
        if (pEm->Sce_free0 != 0) {
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em2e.Stay = 0;
            pEm->Type &= EM_TYPE_NUMBER_MASK;
            pFp->No_poison = 0x2D;
        }
        break;
    }
}

void Em2e_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    em2e_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    Hand_atck_ck(pEm);
    Em2e_Move_flower(pEm);
    Rot_neck_em(pEm, pEm->Cdir.y + (pEm->Free.em2e.Rev_flg << 0xB));
    Set_flower(pEm);
}

/* A hit that does not stop it: the arms recoil (Hand_req 6), blood, but not for kind 1, and sound 2, but not for
   kind 0x10; then the routine it was in goes on (Rno1_stk), and from waiting it starts to walk. */
void Em2e_dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em2e.Sick_flg == 0) {
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_RECOIL;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
    }
    if (pEm->Routine_1 != 1) {
        if (pEm->Damage_no % 3 != 0 || pEm->Free.em2e.Sick_flg != 0) {
            Set_blood_em2e(pEm, 0xA, 1);
        } else {
            Set_blood_em2e(pEm, ((Rnd() & 1) * 4) | 3, 1);
        }
    }
    if (pEm->Routine_1 != 0x10) {
        Snd_se_enem(2, pEm);
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (pEm->Free.em2e.Rno1_stk != 0) {
        *(s32 *)&pEm->Routine_0 = (pEm->Free.em2e.Rno1_stk << 0x10) + (pEm->Free.em2e.Rno2_stk << 8) + pEm->Free.em2e.Rno3_stk + 0x01000000;
        return;
    }
    *(s32 *)&pEm->Routine_0 = 0x01010000;
    pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_SWAY_2;
    pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
    pEm->Neck_flg &= ~NECK_AHEAD_Y;
}

/* The animation's number, n of the front set or of the back one (13 on). */
static inline s32 front_or_back_no(ENEMY_WORK *pEm, s32 n) {
    return pEm->Free.em2e.Rev_flg * 0xD + n;
}

/* Damage: the heavy hit: it staggers by the side the hit came from, then walks on. */
void Em2e_dmg_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em2e.Sick_flg != 0) {
        Em2e_dmg_nml(pEm, Kan, Seq);
        return;
    }
    if (pEm->Routine_2 == 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
        pEm->anim.w = (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) + front_or_back_no(pEm, 3)) << 0x18;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x400);
        *(s32 *)&pEm->Spd_base_x = 0;
        pEm->Spd_base_z = 0;
        if (pEm->Free.em2e.Sick_flg == 0) {
            pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_RECOIL;
            pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        }
        if (pEm->Damage_no % 3 != 0 || pEm->Free.em2e.Sick_flg != 0) {
            Set_blood_em2e(pEm, 0xA, 0);
        } else {
            Set_blood_em2e(pEm, ((Rnd() & 1) * 4) | 3, 0);
        }
        Snd_se_enem(0xB, pEm);
        pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
        return;
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
        if (pEm->Free.em2e.Sick_flg == 0) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x01090000;
        }
        pEm->Atd[0].Ofs_x = (pEm->Free.em2e.Rev_flg == 0) ? 0x320 : -0x320;
        return;
    }
    Add_speedXZ(pEm, 0);
}

/* A hit that does not stop it: the arms recoil (EM2E_HAND_REQ_RECOIL), blood at a random part, a second time for kind
   0x12, sound 2, then the routine it was in goes on (Rno1_stk). */
void Em2e_dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em2e.Sick_flg == 0) {
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_RECOIL;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
    }
    Set_blood_em2e(pEm, combo_mark_rnd[Rnd() & 7], 0);
    if (pEm->Routine_1 == 0x12) {
        Set_blood_em2e(pEm, combo_mark_rnd[Rnd() & 7], 1);
    }
    Snd_se_enem(2, pEm);
    *(s32 *)&pEm->Routine_0 = (pEm->Free.em2e.Rno1_stk << 0x10) + (pEm->Free.em2e.Rno2_stk << 8) + pEm->Free.em2e.Rno3_stk + 0x01000000;
}

void Em2e_dmg_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        if (pEm->Damage_no % 3 != 0 || pEm->Free.em2e.Sick_flg != 0) {
            Set_blood_em2e(pEm, 0xB, 2);
        } else {
            Set_blood_em2e(pEm, 5, 2);
        }
    }
    Em2e_dmg_nml(pEm, Kan, Seq);
}

/* Raises max effects of blood_id_tbl_em2e's kind type, at parts listed in fire_rnd_tbl from a random entry on. */
void Set_dmg_fire(ENEMY_WORK *pEm, u32 type, s32 max) {
    u32 d0 = Rnd() & 7;
    u32 i;

    for (i = 0; i < max; i++) {
        Set_blood_em2e(pEm, fire_rnd_tbl[d0 + i], type);
    }
}

/* A hit of kind 0xA: six effects over the parts, then the usual hit (Em2e_dmg_nml). */
void Em2e_dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Set_dmg_fire(pEm, 2, 6);
    }
    Em2e_dmg_nml(pEm, Kan, Seq);
}

/* A hit of kind 0xB: the usual hit (Em2e_dmg_nml), but in place of the recoil one arm by chance is ordered into
   Em2f_dmg_H2SO4; two effects over the parts. */
void Em2e_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2e_dmg_nml(pEm, Kan, Seq);
    pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_H2SO4 | EM2E_HAND_REQ_ONE_ARM;
    pEm->Free.em2e.Req_att = Rnd() & 3;
    Set_dmg_fire(pEm, 7, 2);
}

/* A hit of kind 0xE: two sparks at random parts and 15 frames of more (Biri_cnt), then the usual hit
   (Em2e_dmg_nml). */
void Em2e_dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Set_blood_em2e(pEm, fire_rnd_tbl[Rnd() & 0xF], 0xA);
    Set_blood_em2e(pEm, fire_rnd_tbl[Rnd() & 0xF], 0xA);
    pEm->Free.em2e.Biri_cnt = 0xF;
    Em2e_dmg_nml(pEm, Kan, Seq);
}

void Em2e_dmg_fire2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0 && pEm->Free.em2e.No_fire == 0) {
        pEm->Free.em2e.No_fire = 0x3C;
        Set_dmg_fire(pEm, 2, 6);
    }
    Em2e_dmg_nml(pEm, Kan, Seq);
}

void Em2e_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    em2e_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    Rot_neck_em(pEm, pEm->Cdir.y + (pEm->Free.em2e.Rev_flg << 0xB));
    Em_dead_flg_on(pEm);
}

/* A plain death: Em2e_Die_nml00 first, with blood unless the hit was of kind 1, then Em2e_Die_nml10. */
void Em2e_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em2e_Die_nml00(pEm, Kan, Seq);
        if (pEm->Routine_1 != 1) {
            Set_blood_em2e(pEm, 0xA, 1);
        }
    } else {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

/* Starts a death: lets go of a held player, then plays animation 12 of its side; with Sick_flg set it is dead at
   once (Routine_0 7). */
void Em2e_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    if (pEm->Free.em2e.hold_cnt != 0) {
        pPl->Routine_1 = 2;
        pPl->Routine_2 = 0;
        pPl->Routine_3 = 0;
        pEm->Free.em2e.hold_cnt = 0;
    }
    if (pEm->Free.em2e.Sick_flg != 0) {
        *(s32 *)&pEm->Routine_0 = 0x07000000;
        return;
    }
    pEm->Routine_2 = 1;
    pEm->anim.w =((pEm->Free.em2e.Rev_flg * 0xD + 0xC) << 0x18) + 0x3F00;
    G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
    pEm->Neck_flg |= NECK_AHEAD_Y;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
}

/* Falls over, moving by the animation, with orders to the arms as it goes, then is dead (Routine_0 7). */
void Em2e_Die_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        *(s32 *)&pEm->Routine_0 = 0x07000000;
    }
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    if (pEm->Free.em2e.Sick_flg == 0) {
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_RECOIL;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
    }
    if (*pEm->pNow_seq & SEQ_MARK_1) {
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_DOWN;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
    }
}

/* Colours parts st to ed - 1 and, with OPTION_VIOLENCE_HIGH, throws them forward (Parts_bomb). */
void Break_parts(ENEMY_WORK *pEm, u32 st, u32 ed) {
    PARTS_W *pP_ptr;
    u32 i;

    for (i = st; i < ed; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
        pP_ptr->Be_flg &= ~PARTS_BE_OWN_VIEW;
        pP_ptr->Free.bomb.V0_x = pEm->Cdir.y;
        pP_ptr->Free.bomb.Cnt0 = 0;
        pP_ptr->Free.bomb.V0_z = 0x12C;
        pP_ptr->Free.bomb.V0_y = -0x96;
        pP_ptr->Free.bomb.G = 0xA;
        pP_ptr->Free.bomb.Gxz = -0x64;
        pP_ptr->Poly_rgb.w = 0x104010;
    }
}

void Em2e_Die_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 kind = pEm->Routine_1;
    u32 d0;
    u32 d1;

    if (pEm->Routine_2 == 0) {
        Em2e_Die_nml00(pEm, Kan, Seq);
        pEm->Neck_flg |= NECK_OFF;
        if (pEm->Damage_no % 3 != 0 || pEm->Free.em2e.Sick_flg != 0) {
            d0 = 0xC;
            d1 = 0xE;
        } else {
            d0 = 6;
            d1 = 9;
        }
        Set_blood_em2e(pEm, d0 - 1, 0);
        if (pEm->Damage_no < 3 || kind == 6 || kind == 8) {
            Break_parts(pEm, d0, d1);
        }
    } else {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

void em2e_die_grenade(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em2e_Die_gnml(pEm, Kan, Seq);
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_BURST;
        pEm->Free.em2e.Req_att = (Rnd() % 3) | 0x80;
        return;
    }
    Em2e_Die_nml10(pEm, Kan, Seq);
}

void Em2e_Die_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 d0;
    u32 d1;

    Em2e_Die_nml00(pEm, Kan, Seq);
    pEm->Neck_flg |= NECK_OFF;
    if (pEm->Damage_no % 3 != 0 || pEm->Free.em2e.Sick_flg != 0) {
        d0 = 0xC;
        d1 = 0xE;
    } else {
        d0 = 6;
        d1 = 9;
    }
    Set_blood_em2e(pEm, d0 - 1, 0);
    Set_blood_em2e(pEm, d0 - 1, 3);
    Break_parts(pEm, d0, d1);
}

/* Burns to death: twelve effects over the parts, the same order to all the arms (Hand_req 7), the colours darkening
   all the while. With Sick_flg set it does not fall, but is dead after 120 frames. */
void Em2e_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    if (pFp->Sick_flg == 0) {
        if (pEm->Routine_2 == 0) {
            Set_dmg_fire(pEm, 3, 6);
            Set_dmg_fire(pEm, 3, 6);
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
            Em2e_Die_nml00(pEm, Kan, Seq);
            G.Room_enemy_flg &= ~EM2E_ROOM_STRIKING;
            pFp->Hand_req = EM2E_HAND_REQ_COLOR;
            pFp->Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
            pFp->Die_cnt = EM2E_DIE_DARKENS;
        } else {
            Em2e_Die_nml10(pEm, Kan, Seq);
        }
    } else if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x78;
        Set_dmg_fire(pEm, 3, 6);
        Set_dmg_fire(pEm, 3, 6);
        pFp->Hand_req = EM2E_HAND_REQ_COLOR;
        pFp->Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        pFp->Die_cnt = EM2E_DIE_DARKENS;
    } else {
        if (--pEm->Timer0 == 0) {
            *(s32 *)&pEm->Routine_0 = 0x07000000;
        }
    }
    Pcolor_dec_em2e(pEm);
}

void Em2e_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0) {
        Em2e_Die_nml00(pEm, Kan, Seq);
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_H2SO4;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        Set_dmg_fire(pEm, 8, 4);
        for (i = 0; i < 26; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x3F2F5F;
        }
    } else {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

void Em2e_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM2E_FREE *pFp = &pEm->Free.em2e;
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0) {
        Em2e_Die_nml00(pEm, Kan, Seq);
        Set_blood_em2e(pEm, fire_rnd_tbl[Rnd() & 0xF], 0xA);
        Set_blood_em2e(pEm, fire_rnd_tbl[Rnd() & 0xF], 0xA);
        Set_blood_em2e(pEm, fire_rnd_tbl[Rnd() & 0xF], 0xA);
        pEm->Neck_no = 0;
        pFp->Biri_cnt = 0x2D;
        pFp->Hand_req = EM2E_HAND_REQ_COLOR;
        pFp->Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        for (i = 0; i < 26; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x3F3F3F;
        }
    } else {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
    pFp->Die_cnt = EM2E_DIE_DARKENS;
}

/* Takes 1 from each colour of every part, down to 0. */
void Pcolor_dec_em2e(ENEMY_WORK *pEm) {
    u32 i;
    PARTS_W *pP_ptr;
    u32 v, a, b, c;

    for (i = 0; i < 26; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        v = pP_ptr->Poly_rgb.w;
        a = v & 0xFF;
        if (a != 0) {
            a--;
        }
        b = v & 0xFF00;
        if (b != 0) {
            b -= 0x100;
        }
        c = v & 0xFF0000;
        if (c & 0xFF0000) {
            c -= 0x10000;
        }
        pP_ptr->Poly_rgb.w = c | b | a;
    }
}

void em2e_die_rocket(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em2e_Die_gnml(pEm, Kan, Seq);
        pEm->Free.em2e.Hand_req = EM2E_HAND_REQ_BURST;
        pEm->Free.em2e.Req_att = EM2E_SIDE_LEFT | EM2E_SIDE_RIGHT;
        if (Rnd() & 1) {
            Break_parts(pEm, 0xE, 0x14);
            Set_blood_em2e(pEm, 0xE, 0);
        } else {
            Break_parts(pEm, 0x14, 0x1A);
            Set_blood_em2e(pEm, 0x14, 0);
        }
    } else {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

void Em2e_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Pldamage_Em22e(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pldmg_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player seized (Em2e_Mv_catch00): animation 0, drawn in over 8 frames to 1471 before it (Catch_pos_set), then
   held (Em2e_Pl_dmg10). */
void Em2e_Pl_dmg00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = pEm->pEnemy_ptr;
    s32 Ofs;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w =0x3F00;
        pEm->Neck_flg |= NECK_OFF;
        pEm->Timer1 = SquareRoot0((pEm->M.t.x - pTg->M.t.x) * (pEm->M.t.x - pTg->M.t.x) +
                                  (pEm->M.t.z - pTg->M.t.z) * (pEm->M.t.z - pTg->M.t.z)) - 0x5BF;
        pEm->Timer2 = 7;
        Snd_se_stad(0x04010001, &pEm->M.t);
    }
    if (pEm->Timer2 != 0) {
        Ofs = pEm->Timer2-- * (pEm->Timer1 >> 3);
    } else {
        Ofs = 0;
    }
    Catch_pos_set(pEm, pTg, Ofs + 0x5BF);
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

/* The player held: animation 1, drawn in further, from 1471 to 1187, over 31 frames. When Em2e_Mv_catch10 hurts it
   (step 2): a cry, blood and rumble. */
void Em2e_Pl_dmg10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = pEm->pEnemy_ptr;
    s32 Ofs;

    switch (pEm->Routine_2) {
    case 1:
        break;
    case 0:
        pEm->anim.w = 0x01001F00;
        pEm->Routine_2 = 1;
        pEm->Timer2 = 0x1F;
        rumble_add_motor1(0x14, 0x78, 0);
        rumble_add_motor1_ramp(0x1E, 0x78, 0x28, 0x14);
        break;
    case 2:
        if (pEm->Routine_3 == 0) {
            pEm->Routine_3 = 1;
            pEm->Timer3 = 1;
        }
        if (--pEm->Timer3 == 0) {
            *(s16 *)&pEm->Routine_2 = 0x100;
            Snd_se_stad(0x04020001, &pEm->M.t);
            Set_blood_em2e(pEm, 0, 8);
            rumble_add_motor0(0xA, 0);
            rumble_add_motor1(6, 0xFA, 2);
            rumble_add_motor1(0x14, 0x78, 8);
            rumble_add_motor1_ramp(0x14, 0x78, 0x28, 0x1C);
        }
        break;
    }
    if (pEm->Timer2 != 0) {
        Ofs = pEm->Timer2 * 0x11C / 31;
        pEm->Timer2--;
    } else {
        Ofs = 0;
    }
    Catch_pos_set(pEm, pTg, Ofs + 0x4A3);
    if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
        pEm->anim.b[2] = 0x1F;
    }
}

void Em2e_Pl_dmg20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w =0x04001F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x40);
        pEm->Timer0 = 0x4A3;
        return;
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS);
    }
    Add_speedXZ(pEm, 0x800);
    pEm->Timer0 += pEm->Spd.v.x;
    if (pEm->Timer0 >= 0x73A) {
        pEm->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS);
    }
}

/* The player's death routine in its hold (G.pPldie_Em): the entry for Routine_1. */
void Pldie_Em22e(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pldie_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player about to be killed: animation 3, over and over, while Em2e_Mv_neck00 draws it in. */
void Em2e_Pl_die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w =0x03003F00;
        pEm->Neck_flg |= NECK_OFF;
    }
    Joint_move(pEm, Kan, Seq, 0x40);
}

/* The player lifted (Em2e_Mv_neck10): animations 0 and 1, moved by them with the heading turned half round, then
   Em2e_Pl_die20. */
void Em2e_Pl_die10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w =0x3F00;
        pEm->Neck_flg |= NECK_OFF;
        /* fallthrough */
    case 1:
        pEm->Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        pEm->Cdir.y -= 0x800;
        if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
            pEm->Routine_2 = 2;
            pEm->anim.w =0x01003F00;
        }
        break;
    case 2:
        pEm->Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        pEm->Cdir.y -= 0x800;
        if (Joint_move(pEm, Kan, Seq, 0x40) != 0) {
            pEm->Routine_1 = 2;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        break;
    }
}

void Em2e_Pl_die20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w =0x02003F00;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
        /* fallthrough */
    case 1:
        pEm->Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        pEm->Cdir.y -= 0x800;
        pEm->Routine_1 += Joint_move(pEm, Kan, Seq, 0x40);
        break;
    case 2:
        break;
    }
}

void Em2e_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em2e.Die_cnt = 0;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
    Em2e_kage_move(pEm);
}

/* The dead one's shadow as a stain: a new colour, then it grows for 90 frames. */
void Em2e_kage_move(ENEMY_WORK *pEm) {
    KAGE_WORK *pKage = pEm->pKage_work;

    switch (pEm->Free.em2e.Kage_routine) {
    case 0:
        pEm->Free.em2e.Kage_routine = 1;
        Kage_work_color_set(pKage, 0x6F3F3F00);
        pEm->Timer3 = 0x5A;
    case 1:
        pKage->Half_x += 8;
        pKage->Half_z += 8;
        if (--pEm->Timer3 == 0) {
            pEm->Free.em2e.Kage_routine = 2;
        }
        break;
    case 2:
        break;
    }
}

/* The head's opening and closing: the step for Flower_r0. */
void Em2e_Move_flower(ENEMY_WORK *pEm) {
    move_flower_tbl[pEm->Free.em2e.Flower_r0](pEm, &pEm->Free.em2e);
}

/* Leaves the head as it is. */
void Em2e_Mv_flower00(ENEMY_WORK *pEm, EM2E_FREE *pFp) {

}

/* Opens the head by Flower_free a frame, up to 0x100; Flower_r1 says when it is done. */
void Em2e_Mv_flower10(ENEMY_WORK *pEm, EM2E_FREE *pFp) {
    if (pFp->Flower_r1 == 0) {
        pFp->Flower_flg = 1;
        pFp->Flower_rate += pFp->Flower_free;
        if (pFp->Flower_rate >= 0x100) {
            pFp->Flower_r1 = 1;
            pFp->Flower_rate = 0x100;
        }
    }
}

/* Closes the head by Flower_free a frame, down to 0; Flower_r1 says when it is done, and Flower_flg is cleared
   then. */
void Em2e_Mv_flower20(ENEMY_WORK *pEm, EM2E_FREE *pFp) {
    if (pFp->Flower_r1 == 0) {
        pFp->Flower_flg = 1;
        pFp->Flower_rate -= pFp->Flower_free;
        if (pFp->Flower_rate <= 0) {
            pFp->Flower_r1 = 1;
            pFp->Flower_rate = 0;
            pFp->Flower_flg = 0;
        }
    }
}

/* The target: the player, or the partner when there is one, this is the enemy nearest to it (L_SPL_NEAREST in L_spl),
   it is nearer than the player, and the two are not both within 6000. Target_pl keeps which. */
ENEMY_WORK *Get_target_pl_em2e(ENEMY_WORK *pEm) {
    void *pTg = (ENEMY_WORK *)&G.Player;
    s32 L_pl;
    s32 dist_spl;

    L_pl = pEm->L_pl;
    pEm->Free.em2e.Target_pl = 0;
    dist_spl = pEm->L_spl & L_SPL_DIST_MASK;
    if ((G.Status_flg & STATUS_PARTNER) && (L_pl > 6000 || dist_spl > 6000) &&
        (pEm->L_spl & L_SPL_RANK_MASK) == L_SPL_NEAREST && dist_spl < L_pl) {
        pTg = G.pEnemy[1];
        pEm->Free.em2e.Target_pl = 1;
    }
    return pTg;
}

/* 1 when part No is within R of pTg, on the same floor and not held: hurts it by Dmg_point and starts its damage or
   death routine; with EM2E_DIE_BURN in Die_cnt it cannot kill. A hit the player is spared (PL_LIFE_SPARED) sets
   EM2E_ROOM_PL_LIFE_0. */
s32 Arm_ck_main(ENEMY_WORK *pEm, ENEMY_WORK *pTg, u32 No, s32 R) {
    s32 flg = (pEm->Free.em2e.Die_cnt & EM2E_DIE_BURN) ? 1 : 0;
    s32 ck;

    if (L_pos_ckXZ(&pTg->M.t, &pEm->pSin_parts_ptr[No].Workm.t, R) != 0 && !(pTg->Damage_cnt & DAMAGE_NO_HIT) &&
        pEm->nFloor == pTg->nFloor) {
        if (pTg->Life >= 0) {
            if (pTg == (ENEMY_WORK *)&G.Player) {
                ck = Pl_life_down(pEm->Free.em2e.Dmg_point, flg);
            } else {
                ck = Spl_life_down(pEm, pEm->Free.em2e.Dmg_point, flg);
            }
            switch (ck) {
            case PL_LIFE_SPARED:
                G.Room_enemy_flg |= EM2E_ROOM_PL_LIFE_0;
                /* fallthrough */
            case 0:
                Em2e_Pl_to_dmg(pTg, pEm->Free.em2e.Rev_flg ^ Cdir_ck(pEm, pTg));
                break;
            case PL_LIFE_DEAD:
                Em2e_Pl_to_die(pTg);
                break;
            }
        }
        Snd_se_enem(1, pEm);
        return 1;
    }
    return 0;
}

/* tests the arm's four hit spots against the player and, when there is one, the partner */
s8 Arm_hit_ck(ENEMY_WORK *pEm) {
    EM2E_HITSIZE *pAt = Arm_hit_size;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (Arm_ck_main(pEm, (ENEMY_WORK *)&G.Player, pAt->No, pAt->R) != 0) {
            return 1;
        }
        if ((G.Status_flg & STATUS_PARTNER) && Arm_ck_main(pEm, G.pEnemy[1], pAt->No, pAt->R) != 0) {
            return 1;
        }
        pAt++;
    }
    return 0;
}

/* Puts the actor pPl in its damage routine, number 2 or 3 by dir, safe from other hits meanwhile, with rumble. */
void Em2e_Pl_to_dmg(ENEMY_WORK *pPl, u8 dir) {
    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir + 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
    pPl->Damage_cnt |= DAMAGE_NO_HIT;
    rumble_add_motor0(3, 0);
    rumble_add_motor1(8, 0xC8, 0);
}

/* Starts the death routine of the actor pPl. */
void Em2e_Pl_to_die(ENEMY_WORK *pPl) {
    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

/* Turns the head's parts 11 to 13 by how far it is open (Flower_rate), while Flower_flg is set. */
void Set_flower(ENEMY_WORK *pEm) {
    PARTS_W *p;
    PARTS_W *pP_ptr;
    s16 rot;

    if (pEm->Free.em2e.Flower_flg != 0) {
        p = pEm->pSin_parts_ptr;
        rot = pEm->Free.em2e.Flower_rate;
        p[11].Cdir.z = -rot;
        RotMatrix(&p[11].Cdir, &p[11].M);
        pP_ptr = &p[12];
        pP_ptr->Cdir.y = rot;
        pP_ptr->Cdir.z = rot << 1;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr = &p[13];
        pP_ptr->Cdir.y = -rot;
        pP_ptr->Cdir.z = rot << 1;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
    }
}

/* At half its life (Life_half) or less, with the head still closed, goes to routine 7, which opens it; returns 1
   then. */
s32 Head_open_ck(ENEMY_WORK *pEm) {
    if (pEm->Life <= pEm->Free.em2e.Life_half && pEm->Life >= 0 && pEm->Free.em2e.Flower_flg == 0) {
        pEm->Routine_1 = 7;
        *(s16 *)&pEm->Routine_2 = 0;
        return 1;
    }
    return 0;
}

// When the target has stayed close for Stick_cnt frames, orders the arm on its side to strike; 1 when
// it does.
s32 Hand_atck_ck(ENEMY_WORK *pEm) {
    EM2E_FREE *pFp = &pEm->Free.em2e;
    ENEMY_WORK *pTg;
    s32 range;
    s32 dir;
    s16 att;

    if (pEm->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Free.em2e.Target_pl != 0) {
        range = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        range = pEm->L_pl;
    }
    dir = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x100);
    Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x700);
    if (pTg->Life < 0) {
        return 0;
    }
    if (range > 0x5DC) {
        pFp->Stick_cnt = 0x5A;
        return 0;
    }
    if (pFp->Stick_cnt != 0) {
        pFp->Stick_cnt--;
        return 0;
    }
    att = (s16)dir < 0 ? 1 : 2;
    if (pFp->No_atck2[att - 1] == 0 && !(G.Room_enemy_flg & EM2E_ROOM_HOLDING)) {
        pFp->Req_att = att;
        pFp->Hand_req = EM2E_HAND_REQ_STRIKE;
        pFp->No_atck2[pFp->Req_att - 1] = 0xF;
        return 1;
    }
    return 0;
}

/* Starts effect blood_id_tbl_em2e[type] at a part, toward the target. BLOOD_ON_PART in the entry's Id hangs it from
   the part's matrix, else it starts at the part's place. */
void Set_blood_em2e(ENEMY_WORK *pEm, u8 parts, u8 type) {
    EM2E_BLOOD_TBL *tbl = &blood_id_tbl_em2e[type];
    /* A second pointer set from pEm; its own name is not known. */
    ENEMY_WORK *obj = pEm;
    ENEMY_WORK *pTg;
    SVECTOR Sv;
    s32 dir;
    PARTS_W *pP_ptr;
    s32 Id;

    if (obj->Free.em2e.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
    pP_ptr = &obj->pSin_parts_ptr[parts];
    Id = tbl->Id & BLOOD_ESP_NO_MASK;
    if (!(tbl->Id & BLOOD_ON_PART)) {
        Sv.x = pP_ptr->Workm.t.x;
        Sv.y = pP_ptr->Workm.t.y;
        Sv.z = pP_ptr->Workm.t.z;
        Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir, &gIdentityMatrix, &Sv);
    } else {
        Sv.x = Sv.y = Sv.z = 0;
        Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
    }
}

/* Orders arm Id to come off (EM2E_HAND_REQ_FALL, EM2E_HAND_REQ_ONE_ARM) and takes it out of Hand_rest; returns 1 when
   it was gone already. Nothing calls it. */
s32 Cut_hand(ENEMY_WORK *pEm, u32 Id) {
    EM2E_FREE *pFp = &pEm->Free.em2e;

    if ((pFp->Hand_rest >> Id) & 1) {
        pFp->Hand_req = EM2E_HAND_REQ_FALL | EM2E_HAND_REQ_ONE_ARM;
        pFp->Req_att = Id;
        pFp->Hand_rest &= ~(1 << Id);
        return 0;
    }
    return 1;
}

/* Sca_ck_hit for part no: the walls within r of it. */
s32 Ck_schit_parts(ENEMY_WORK *pEm, u32 no, s32 r) {
    return Sca_ck_hit(&pEm->pSin_parts_ptr[no].Workm.t, r, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES);
}

/* Goto00_ck for the side it goes by: with Rev_flg set, its back. */
s16 Em2e_goto00_ck(ENEMY_WORK *pEm, s32 dx, s32 dz, s16 rot) {
    s16 rr = pEm->Cdir.y;

    pEm->Cdir.y = rr + (pEm->Free.em2e.Rev_flg << 0xB);
    rot = Goto00_ck(pEm, dx, dz, rot);
    pEm->Cdir.y = rr;
    return rot;
}

/* Builds the world matrices of parts 0, 1, 5, 9, 10, 14, 15, 20 and 21 from the object's. */
void Get_workm(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, &pP_ptr[0].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[5].M, &pP_ptr[5].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[9].M, &pP_ptr[9].Workm);
    CompM(&pP_ptr[9].Workm, &pP_ptr[10].M, &pP_ptr[10].Workm);
    CompM(&pP_ptr[10].Workm, &pP_ptr[14].M, &pP_ptr[14].Workm);
    CompM(&pP_ptr[14].Workm, &pP_ptr[15].M, &pP_ptr[15].Workm);
    CompM(&pP_ptr[10].Workm, &pP_ptr[20].M, &pP_ptr[20].Workm);
    CompM(&pP_ptr[20].Workm, &pP_ptr[21].M, &pP_ptr[21].Workm);
}

// Puts obj at Ofs from pTg, in the direction pTg's head faces.
void Catch_pos_set(ENEMY_WORK *pEm, ENEMY_WORK *pTg, s32 Ofs) {
    SVECTOR v0;
    SVECTOR v1;
    MATRIX M;
    PARTS_W *pP_ptr;

    pP_ptr = &pTg->pSin_parts_ptr[pTg->Neck_no];
    v0.x = pTg->Cdir.x;
    v0.y = (pP_ptr->Free.neck.N_rot_y + (pTg->Cdir.y + pP_ptr->Cdir.y) + (pTg->Free.em2e.Rev_flg << 0xB)) & 0xFFF;
    v0.z = pTg->Cdir.z;
    RotMatrix(&v0, &M);
    v1.x = Ofs;
    v1.z = 0;
    v1.y = 0;
    ApplyMatrixSV(&M, &v1, &v0);
    pEm->M.t.x = pTg->M.t.x + v0.x;
    pEm->M.t.z = pTg->M.t.z + v0.z;
}

/* Which way to turn by Rot for part No to face the player (Em2e_goto00_ck), measured from the part's place, with
   the neck's turn added for parts 9 and up. *Dist gets the distance. */
s16 Parts_to_pl(ENEMY_WORK *pEm, u32 No, s16 Rot, s32 *Dist) {
    s32 xx = pEm->M.t.x;
    s32 zz = pEm->M.t.z;
    s32 rr = pEm->Cdir.y;
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[No];
    ENEMY_WORK *pl;

    pEm->M.t.x = pP_ptr->Workm.t.x;
    pEm->M.t.z = pP_ptr->Workm.t.z;
    pl = (ENEMY_WORK *)&G.Player;
    if (No >= 9) {
        pP_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
        pEm->Cdir.y += pP_ptr->Free.neck.N_rot_y;
    }
    *Dist = SquareRoot0((pEm->M.t.x - pl->M.t.x) * (pEm->M.t.x - pl->M.t.x) +
                        (pEm->M.t.z - pl->M.t.z) * (pEm->M.t.z - pl->M.t.z));
    Rot = Em2e_goto00_ck(pEm, pl->M.t.x, pl->M.t.z, Rot);
    pEm->M.t.x = xx;
    pEm->M.t.z = zz;
    pEm->Cdir.y = rr;
    return Rot;
}

/* Pushes the object out of every other one except the player and the partner (pEnemy's first two). */
void Oba_ck_em2e(ENEMY_WORK *pEm) {
    ENEMY_WORK **ppEm;

    Oba_set_ofs(pEm, &pEm->M.t);
    pEm->At_em_no = 0xFF;
    for (ppEm = &G.pEnemy[2]; ppEm != G.ppEnemy_end; ppEm++) {
        if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE)) {
            Oba_ck_hit(*ppEm, pEm);
        }
    }
}
