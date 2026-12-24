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
#include "em33.h"
#include "em_life.h"

void Em33_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_tojo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_tojo00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_tojo10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_tojo20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_tojo30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_combo00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_combo10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_combo20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_critical(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_critical00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_critical10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_critical20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_jump(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_jump00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_jump10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_jump20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_yoro(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_ikaku(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_dmg_mag(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_sce00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_sce10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_sce20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_sce30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_sce40(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_pldmg_push(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_pldmg_combo1(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em33_Mv_core00(ENEMY_WORK *pEm, EM33_FREE *pFp);
void Em33_Mv_core10(ENEMY_WORK *pEm, EM33_FREE *pFp);
void Em33_Mv_core20(ENEMY_WORK *pEm, EM33_FREE *pFp);

s8 Em33_me_tate = 0;

s8 Em33_me_yoko = 0;

s16 Em33_me_tate_mv = 0;

s16 Em33_me_yoko_mv = 0;

s16 Em33_me_tate_a = 0;

s16 Em33_me_yoko_a = 0;

s8 Em33_me_tate_d = 0;

s8 Em33_me_yoko_d = 0;

s16 touch_tbl[] = {
    13, 1700, 19, 1500, 6, 800, 9, 1200, 6, 1200,
};

s16 esc_rot_tbl[] = {
    0x800, 0xA00, 0xC00, 0, 0x600, 0x400, 0xC00, 0xC00, 0x400, 0x400, 0xC00, 0,
};

u8 dieblood_type_tbl_em33[] = {
    0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2,
    1, 0, 0, 0,
};

u8 blood_pos_tbl[] = {
    0x18, 1, 3, 0,
};

u8 blood_rnd[] = {
    0x17, 0x19, 0x1A, 0x1B, 2, 4, 0x11, 0xB, 2, 3, 2, 3,
};

u8 Mof_parts[] = {
    2, 3, 6, 9, 0xA, 0x11, 0x12, 0x13,
};

ObjMoveFunc Em33_routine_0[] = {
    Em33_Init,
    Em33_Move,
    Em33_Damage,
    Em33_Die,
    Em33_Scenario,
    NULL,
    NULL,
    Em33_Dead,
};

ObjMoveFunc Em33_Move_tbl[] = {
    Em33_Mv_tojo,
    Em33_Mv_taiki,
    Em33_Mv_walk,
    Em33_Mv_turn,
    Em33_Mv_atck,
    Em33_Mv_combo,
    Em33_Mv_critical,
    Em33_Mv_jump,
    Em33_Mv_yoro,
    Em33_Mv_ikaku,
};

ObjMoveFunc Mv_tojo_tbl[] = {
    Em33_Mv_tojo00,
    Em33_Mv_tojo10,
    Em33_Mv_tojo20,
    Em33_Mv_tojo30,
};

ObjMoveFunc Mv_atck_tbl[] = {
    Em33_Mv_atck00,
    Em33_Mv_atck10,
    Em33_Mv_atck20,
};

ObjMoveFunc Mv_combo_tbl[] = {
    Em33_Mv_combo00,
    Em33_Mv_combo10,
    Em33_Mv_combo20,
};

ObjMoveFunc Mv_critical_tbl[] = {
    Em33_Mv_critical00,
    Em33_Mv_critical10,
    Em33_Mv_critical20,
};

ObjMoveFunc Mv_jump_tbl[] = {
    Em33_Mv_jump00,
    Em33_Mv_jump10,
    Em33_Mv_jump20,
};

s8 down_dest_tbl[] = {
    0, 2, 2, 10, 5, 5, 6, 10, 8, 8, 10, 0,
};

s8 jump_dest_tbl[2][11][11] = {
    { { 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0 }, { 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1 }, { 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1 }, { 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0 }, { 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0 }, { 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1 }, { 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1 }, { 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0 }, { 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0 }, { 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1 } },
    { { 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0 }, { 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0 }, { 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1 }, { 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0 }, { 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1 }, { 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1 }, { 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0 }, { 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1 } },
};

ObjMoveFunc em33_dmg_init[] = {
    Em33_dmg_nml,
    Em33_dmg_nml,
    Em33_dmg_nml,
    Em33_dmg_combo,
    Em33_dmg_mag,
    Em33_dmg_mag,
    Em33_dmg_nml,
    Em33_dmg_nml,
    Em33_dmg_fire,
    Em33_dmg_fire,
    Em33_dmg_H2SO4,
    Em33_dmg_nml,
    Em33_dmg_nml,
    Em33_dmg_spark,
    Em33_dmg_combo,
    Em33_dmg_fire,
    Em33_dmg_fire,
    Em33_dmg_combo,
    Em33_dmg_fire,
};

u8 yoro_tbl00[] = {
    0xA, 0xA, 0xA, 0xA, 0x14, 0xA, 0xA, 0xA, 0xA, 0x28, 0xA, 0xA, 0xA, 0x14, 4, 4,
    0x28, 4, 0xA, 0xA,
};

u8 yoro_tbl01[] = {
    0xA, 0xA, 0xA, 0xA, 0x14, 0xA, 0x14, 0x28, 0x14, 0x28, 0x28, 0xA, 0xA, 0x28, 0xA, 0x14,
    0x28, 4, 0xA, 0xA,
};

ObjMoveFunc Em33_sce_tbl[] = {
    Em33_sce00,
    Em33_sce10,
    Em33_sce20,
    Em33_sce30,
    Em33_sce40,
};

ObjMoveFunc pldamage_tbl[] = {
    Em33_pldmg_push,
    Em33_pldmg_push,
    Em33_pldmg_combo1,
    Em33_pldmg_combo1,
};

u8 catch_parts_tbl[] = {
    9, 6, 0x15, 0xF,
};

void (*Mv_core_tbl[])(ENEMY_WORK *, EM33_FREE *) = {
    Em33_Mv_core00,
    Em33_Mv_core10,
    Em33_Mv_core20,
};

EM33_BLOOD_TBL blood_id_tbl_em33[] = {
    { 0, 1, 0, 0x1800 },
    { 0, 1, 0, 0x2000 },
    { 0x85, 4, 0, 0x1800 },
    { 0x85, 1, 0, 0x1000 },
    { 0x84, 7, 8, 0x1000 },
    { 0x84, 7, 8, 0x1800 },
    { 1, 6, 0, 0x2000 },
    { 0x86, 0, 0, 0x1000 },
    { 0x84, 4, 8, 0x1800 },
    { 0, 5, 0, 0x2000 },
};

/* The enemy's update: counts its timers down, runs the step's routine and its parts, and counts
   Stay up while it stands still against a wall. */
void Em133(ENEMY_WORK *pEm) {
    EM33_FREE *pFp = &pEm->Free.em33;
    s32 xx;
    s32 zz;

    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    }
    if (pFp->No_atck[0] != 0) {
        pFp->No_atck[0]--;
    }
    if (pFp->No_atck[1] != 0) {
        pFp->No_atck[1]--;
    }
    if (pFp->No_jump != 0) {
        pFp->No_jump--;
    }
    if (pFp->No_fire != 0) {
        pFp->No_fire--;
    }
    Em33_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Rot_neck_em(pEm, pEm->Cdir.y);
    if (pFp->Biri_cnt != 0) {
        pFp->Biri_cnt--;
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 7) + 2], 7);
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 7) + 2], 7);
    }
    Em33_Mv_core(pEm, pFp);
    Em33_core_me_mv(pEm, &pEm->pSin_parts_ptr[11]);
    Em33_Mv_heart(pEm, pFp);
    Em33_magdmg(pEm);
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    xx = abs_s32(pEm->M.t.x - pEm->Old_x);
    zz = abs_s32(pEm->M.t.z - pEm->Old_z);
    if (xx < 12 && zz < 12 && (pEm->Sca_info.w & SCA_HIT_WALL)) {
        pEm->Free.em33.Stay++;
    } else {
        pEm->Free.em33.Stay = 0;
    }
}

/* The enemy's init: clears its words, sets its life (750 or 900), shadow, parts and routines. Type 1 starts
   in routine 1, the wait; type 0x6002 starts in the scenario. */
void Em33_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;
    u32 i;
    PARTS_W *pP_ptr;

    *(s32 *)&pEm->Routine_0 = 0x1000000;
    pEm->Down_cnt = pEm->Sce_flg = pEm->Damage_flg = 0;
    for (i = 0; i < 12; i++) {
        pEm->Free.w[i] = 0;
    }
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    pEm->Life = (G.System_flg & SYS_EASY) ? 750 : 900;
    pFp->Dmg_stk = 0x28;
    pEm->Be_flg |= EM_BE_HITTABLE_ALL;
    Kage_work_set(&pEm->pKage_work, 0, 0x6400640, 0, &pEm->M.t);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->Neck_no = 3;
    pEm->Neck_flg = 0;
    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Free.neck.Add_dir_y = 0x40;
    pP_ptr->Free.neck.Add_dir_z = 0x10;
    pP_ptr->Free.neck.L_rot_y = 0x100;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pP_ptr->Free.neck.L_rot_z = 0x20;
    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 0; i < 29; i++) {
        pP_ptr->Be_flg |= PARTS_BE_OWN_VIEW;
        pP_ptr++;
    }
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -2000;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_d = pEm->Atd[0].At_w = 0x44C;
    pEm->Atd[0].At_h = 2000;
    pEm->Atd[0].D = pEm->Atd[0].W = 1200;
    pEm->Eff_at_r = 900;
    Em33_me_tate = 0;
    Em33_me_yoko = 0;
    Em33_me_tate_mv = 0;
    Em33_me_yoko_mv = 0;
    Em33_me_tate_a = 0;
    Em33_me_yoko_a = 0;
    Em33_me_tate_d = 0;
    Em33_me_yoko_d = 0;
    pEm->anim.w = 0;
    Joint_move(pEm, Kan, Seq, 0x100);
    G.pPldamage_Em[35] = Pldamage_Em233;
    G.pPldie_Em[35] = Pldie_Em233;
    switch (pEm->Type) {
    case 1:
        pEm->Routine_1 = 1;
        break;
    case 0x6002:
        *(s32 *)&pEm->Routine_0 = 0x4000000;
        break;
    }
    Set_sabun(pEm, 11, 0, 0);
}

void Em33_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;

    Em33_Move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
    pFp->Spdx_stk = pEm->Spd.v.x;
    pFp->Spdy_stk = pEm->Spd.v.y;
    pFp->Spdz_stk = pEm->Spd.v.z;
    em33_update_camera_shake(pEm);
}

/* Routine_1 0, the scene where it takes this shape: runs Mv_tojo_tbl by Routine_2. */
void Em33_Mv_tojo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Mv_tojo_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* Prepares the parts for the change (the claws, parts 20 to 22, at height 0, the heart stopped, no hits taken) and
   waits for Sce_free0 to be 1. */
void Em33_Mv_tojo00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Sce_free1 = 0;
        pEm->anim.w = 0xA000F00;
        pEm->Neck_flg |= NECK_OFF;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Free.em33.Heart_stop = 1;
        pEm->Size = 0xD98;
        pEm->Be_flg |= EM_BE_SCALED;
        for (i = 0; i < 8; i++) {
            Set_sabun(pEm, Mof_parts[i], 0, 0xFFF);
        }
        for (i = 20; i < 23; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0;
            pP_ptr->Size.z = 0x1000;
        }
        Set_sabun(pEm, 11, 0, 0xFFF);
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
    }
    if (pEm->Sce_free0 == 1) {
        *(s16 *)&pEm->Routine_2 = 0x100;
    }
}

void Em33_Mv_tojo10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, 0x100);
    Add_speedXZ(pEm, 0);
    if (pEm->Sce_free0 == 2) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
    Em_seq_sound(pEm);
}

/* Entrance: runs the animation and lowers the morph weight Timer0 */
s32 Mv_tojo20_0(ENEMY_WORK *pEm, u32 Kan, u32 Seq, s16 Rate) {
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Timer0 -= Rate;
    if (pEm->Timer0 < 0) {
        pEm->Timer0 = 0;
    }
    return *pEm->pNow_seq >> 16;
}

/* Takes 0x200 off Timer0, not below 0, and gives it to parts 6 and 9 as the weight of their old shape. */
void Mv_tojo20_1(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Timer0 -= 0x200;
    if (pEm->Timer0 < 0) {
        pEm->Timer0 = 0;
    }
    Set_sabun(pEm, 9, 0, pEm->Timer0);
    Set_sabun(pEm, 6, 0, pEm->Timer0);
}

// The entrance, one step per Routine_3 value: its parts take shape one after the other (Set_sabun's
// weight goes from 0xFFF to 0) and Size grows.
void Em33_Mv_tojo20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;
    u32 chr_type;

    switch (pEm->Routine_3) {
    case 0:
        if (pEm->Sce_free0 == 3) {
            pEm->Routine_3 = 1;
        }
        break;
    case 1:
        pEm->Routine_3 = 2;
        pEm->Free.em33.Core_rno0 = 1;
        pEm->Free.em33.Core_rno1 = 1;
        pEm->anim.w = 0x5000F00;
        pEm->Timer0 = 31;
        pEm->Timer2 = 0;
    case 2:
        if (++pEm->Timer2 & 1) {
            Set_sabun(pEm, 10, 0, 0xFFF);
            Set_sabun(pEm, 17, 0, 0xFFF);
        } else {
            Set_sabun(pEm, 10, 0, 0xF00);
            Set_sabun(pEm, 17, 0, 0xF00);
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->anim.b[1] = 0;
        if (--pEm->Timer0 == 0) {
            pEm->Routine_3 = 3;
        }
        break;
    case 3:
        if (++pEm->Timer2 & 1) {
            Set_sabun(pEm, 10, 0, 0xFFF);
            Set_sabun(pEm, 17, 0, 0xFFF);
        } else {
            Set_sabun(pEm, 10, 0, 0xF00);
            Set_sabun(pEm, 17, 0, 0xF00);
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_3 = 4;
            pEm->Timer0 = 0xFFF;
        }
        break;
    case 4:
        chr_type = Mv_tojo20_0(pEm, Kan, Seq, 0x180);
        Set_sabun(pEm, 17, 0, pEm->Timer0);
        if (++pEm->Timer2 & 1) {
            Set_sabun(pEm, 10, 0, 0xFFF);
        } else {
            Set_sabun(pEm, 10, 0, 0xE00);
        }
        if (chr_type == 2) {
            pEm->Routine_3 = 5;
            pEm->Timer0 = 0xFFF;
        }
        break;
    case 5:
        chr_type = Mv_tojo20_0(pEm, Kan, Seq, 0x100);
        Set_sabun(pEm, 10, 0, pEm->Timer0);
        if (chr_type == 3) {
            pEm->Routine_3 = 6;
            pEm->Timer0 = 0xFFF;
            pEm->Timer1 = 0xFFF;
        }
        break;
    case 6:
        if (++pEm->Timer2 & 1) {
            Set_sabun(pEm, 9, 0, 0xFFF);
            Set_sabun(pEm, 6, 0, 0xFFF);
            Set_sabun(pEm, 2, 0, 0xFFF);
            Set_sabun(pEm, 3, 0, 0xFFF);
            Set_sabun(pEm, 18, 0, 0xFFF);
            Set_sabun(pEm, 19, 0, 0xFFF);
        } else {
            Set_sabun(pEm, 9, 0, 0xD00);
            Set_sabun(pEm, 6, 0, 0xD00);
            Set_sabun(pEm, 2, 0, 0xD00);
            Set_sabun(pEm, 3, 0, 0xD00);
            Set_sabun(pEm, 18, 0, 0xD00);
            Set_sabun(pEm, 19, 0, 0xD00);
        }
        pEm->Timer1 -= 0x100;
        if (pEm->Timer1 < 0) {
            pEm->Routine_3 = 7;
            pEm->Timer0 = pEm->Timer1 = 0xFFF;
            pEm->Timer3 = 4;
            Set_sabun(pEm, 11, 0, 0);
        } else {
            Set_sabun(pEm, 11, 0, pEm->Timer1);
        }
        break;
    case 7:
        pEm->Size += (++pEm->Timer2 & 1) ? 30 : -30;
        pEm->Timer1 -= 0x400;
        if (pEm->Timer1 < 0) {
            pEm->Timer1 = 0;
        }
        Set_sabun(pEm, 2, 0, pEm->Timer1);
        Set_sabun(pEm, 3, 0, pEm->Timer1);
        Set_sabun(pEm, 18, 0, pEm->Timer1);
        Set_sabun(pEm, 19, 0, pEm->Timer1);
        Mv_tojo20_1(pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, 0x100);
        if (--pEm->Timer3 == 0) {
            pEm->Routine_3 = 8;
        }
        break;
    case 8:
        pEm->Size += (++pEm->Timer2 & 1) ? 30 : -30;
        Mv_tojo20_1(pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, 0x100);
        if (*pEm->pNow_seq & SEQ_MARK_3) {
            pEm->Routine_3 = 9;
        }
        break;
    case 9:
        pEm->Size += 500;
        if (pEm->Size >= 0x1180) {
            pEm->Size = 0x11FF;
            pEm->Routine_3 = 10;
        }
        Mv_tojo20_1(pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, 0x100);
        break;
    case 10:
        pEm->Size -= 5;
        if (pEm->Size < 0xFFF) {
            pEm->Size = 0xFFF;
        }
        Mv_tojo20_1(pEm, Kan, Seq);
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->Routine_3 = 11;
            pEm->Free.em33.Heart_stop = 0;
            pEm->anim.w = 0x6000F00;
            Snd_se_enem(11, pEm);
        }
        break;
    case 11:
        for (i = 20; i < 23; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Size.y += 0x100;
            if (pP_ptr->Size.y >= 0x1000) {
                pP_ptr->Size.y = 0xFFF;
            }
        }
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->Routine_3 = 12;
            pEm->Timer0 = 30;
        }
        break;
    case 12:
        if (--pEm->Timer0 == 0) {
            pEm->Sce_free1 = EM33_SCE1_DONE;
            *(s16 *)&pEm->Routine_2 = 0x300;
        }
        break;
    }
    Em_seq_sound(pEm);
}

/* One frame later, ends the scene: every part in its new shape at full size, hits taken again, and on to the wait
   (Routine_1 1). */
void Em33_Mv_tojo30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        return;
    }
    pEm->Type &= EM33_TYPE_KIND_MASK;
    pEm->Be_flg &= ~EM_BE_SCALED;
    pEm->Neck_flg &= ~NECK_OFF;
    for (i = 0; i < 8; i++) {
        Set_sabun(pEm, Mof_parts[i], 0, 0);
    }
    for (i = 20; i < 23; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg &= ~PARTS_BE_SCALE;
    }
    pEm->Free.em33.Core_rno0 = 0;
    pEm->Free.em33.Core_rno1 = 1;
    pEm->Routine_1 = 1;
    *(s16 *)&pEm->Routine_2 = 0;
    pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
}

void Em33_Mv_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0xF00;
        pEm->Timer0 = 60;
        Snd_se_enem(10, pEm);
        pEm->Neck_flg &= ~NECK_OFF;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    if (--pEm->Timer0 == 0) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

/* Walks to the player. When it has stood against a wall for 20 frames it turns the way esc_rot_tbl gives for its
   area first. Every frame it may change to an attack, a turn or a jump. */
void Em33_Mv_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    s16 rot;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.x = 0;
        pEm->Free.em33.Turn_on = 0;
        pEm->Free.em33.Stay = 0;
        pEm->anim.w = ((pEm->Free.em33.Status + 1) << 24) + 0xF00;
        pEm->Neck_flg &= ~NECK_OFF;
    case 1:
        Root_ck(pEm, &pTg->M.t, 0, 0);
        rot = (pEm->L_pl > 5000) ? 0x20 : 0x18;
        if (pTg->Life >= 0) {
            pEm->Cdir.y += Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, rot);
        }
        Spd_get(pEm, Kan, Seq, 0);
        if (pEm->Free.em33.Stay > 20) {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        pEm->Routine_2 = 3;
        pEm->Free.em33.Em_keep = esc_rot_tbl[(u8) Guide_check(pEm->M.t.x, pEm->M.t.z)];
        pEm->Timer0 = 45;
    case 3:
        Spd_get(pEm, Kan, Seq, 0);
        if (Die_move_rot(pEm, 0x10) || --pEm->Timer0 == 0) {
            pEm->Routine_2 = 1;
            pEm->Free.em33.Stay = 0;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    if (Mv_atck_ck(pEm) == -1) {
        Snd_se_enem(10, pEm);
    }
    Mv_turn_ck(pEm);
    Mv_jump_ck(pEm);
}

s32 Mv_atck_ck(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    EM33_FREE *pFp = &pEm->Free.em33;
    s16 dir = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x300);
    s16 range;
    s16 cnt;

    if (pTg->Life >= 0) {
        if (pTg->Life < 20 && !Cdir_ck(pEm, pTg)) {
            if (pFp->No_atck[0] == 0 && dir == 0) {
                if (pEm->L_pl < 3500) {
                    pEm->Routine_1 = 6;
                    *(s16 *)&pEm->Routine_2 = 0;
                    return 1;
                }
            }
        } else if (pFp->Status == 0) {
            if (pFp->No_atck[0] != 0 && pFp->No_atck[1] != 0) {
                pFp->No_atck[Rnd() & 1] = 0;
                return -1;
            }
            if (Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 1) >= 0) {
                range = 4000;
                cnt = pFp->No_atck[0];
            } else {
                range = 3000;
                cnt = pFp->No_atck[1];
            }
            if (cnt == 0 && dir == 0) {
                if (pEm->L_pl < range) {
                    pEm->Routine_1 = 4;
                    *(s16 *)&pEm->Routine_2 = 0;
                    return 1;
                }
            }
        } else {
            if (pFp->No_atck[0] == 0 && dir == 0) {
                if (pEm->L_pl < 3000) {
                    pEm->Routine_1 = 5;
                    *(s16 *)&pEm->Routine_2 = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Turns to the player at twice the animation's pace, 32 frames at most, then walks on. After turning the same way
   three times it goes the other way round. */
void Em33_Mv_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    EM33_FREE *pFp = &pEm->Free.em33;
    s16 dir;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = ((pEm->Free.em33.Status + 1) << 24) + 0xF00;
        pFp->Em_keep = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x40);
        dir = (pFp->Em_keep > 0) ? 1 : -1;
        if (pFp->Turn_keep == dir) {
            if (++pFp->Turn_rev >= 3) {
                pFp->Turn_rev = 0;
                pFp->Em_keep = -pFp->Em_keep;
            }
        }
        pFp->Turn_keep = dir;
        pEm->Timer0 = 32;
        pFp->Turn_on = 0;
        pEm->Neck_flg &= ~NECK_OFF;
    }
    pEm->Cdir.y += pFp->Em_keep;
    dir = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x40);
    if (--pEm->Timer0 == 0 || dir == 0 || pEm->Free.em33.Em_keep == 0) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        Mv_atck_ck(pEm);
        Mv_jump_ck(pEm);
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

/* Changes to the turn (Routine_1 3) when the player is within 4500 but not ahead: at random, or always when Turn_on
   is set. */
void Mv_turn_ck(ENEMY_WORK *pEm) {
    if (pEm->L_pl < 0x1194 && G.Player.Life >= 0 && Goto00_ck(pEm, G.Player.M.t.x,
                             G.Player.M.t.z, 0x400)) {
        if (((0x1558 >> (Rnd() & 0xF)) & 1) || pEm->Free.em33.Turn_on) {
            pEm->Routine_1 = 3;
            *(s16 *)&pEm->Routine_2 = 0;
        }
    }
}

/* Runs the step's routine, then, while Timer3 counts down,
   Set_blood_em33 on the second and fourth part of the arm that strikes. */
void Em33_Mv_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 d0;

    Mv_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);
    d0 = touch_tbl[pEm->Free.em33.Em_keep * 2] + 1;
    if (pEm->Timer3 != 0) {
        Set_blood_em33(pEm, d0, 1);
        Set_blood_em33(pEm, d0 + 2, 1);
        pEm->Timer3--;
    }
}

/* Picks the arm on the player's side (Em_keep) and, one time in four, a second blow to follow (Timer1); with
   Routine_3 set both are kept as they are. Starts the blow's animation. */
void Em33_Mv_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;

    pEm->Routine_2 = 1;
    if (pEm->Routine_3 == 0) {
        if (Goto00_ck(pEm, G.Player.M.t.x,
                                 G.Player.M.t.z, 1) >= 0) {
            pFp->Em_keep = 0;
        } else {
            pFp->Em_keep = 1;
        }
        pEm->Timer1 = (1 << (Rnd() & 0xF)) & 0x5A0;
    }
    pEm->anim.w = ((pFp->Em_keep + 7) << 24) + 0xF00;
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Timer2 = 0;
    pEm->Timer3 = 0;
    pEm->Neck_flg |= NECK_OFF;
    pFp->Turn_rev = 0;
}

/* The attack step: the animation's end picks the next step; SEQ_MARK_2 may turn or strike with the other arm,
   SEQ_MARK_1 hurts the player once. */
void Em33_Mv_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    u32 chr_type;
    u32 d0;

    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x100)) {
        chr_type = *pEm->pNow_seq;
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        if (pFp->Turn_on == 0) {
            pFp->No_atck[pFp->Em_keep] = pEm->Timer2 + 10 + (Rnd() & 7);
        }
        Mv_turn_ck(pEm);
        Mv_kill_ck(pEm);
        pFp->Turn_on = 0;
        pFp->No_jump = (u8)pEm->Timer2 * 4 + 0x3C;
    } else {
        chr_type = *pEm->pNow_seq;
        if (pEm->Routine_3 == 0 && pEm->Timer1 != 0 && (chr_type & SEQ_MARK_2)) {
            if (Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x440) && !((0x5A0 >> (Rnd() & 0xF)) & 1)) {
                pEm->Routine_3 = 1;
                pFp->Turn_on = 1;
            } else {
                Goto00(pEm, pTg->M.t.x, pTg->M.t.z, 0x40);
                *(s16 *)&pEm->Routine_2 = 1;
                pFp->Em_keep ^= 1;
            }
        }
    }
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    if ((chr_type & SEQ_MARK_1) && pEm->Timer2 == 0) {
        if (Arm_atck_ck(pEm, pFp->Em_keep)) {
            Snd_se_enem(3, pEm);
            pEm->Timer2 = 0xF;
            pEm->Timer3 = 3;
            Set_blood_em33((ENEMY_WORK *)&G.Player, 8, 0);
        }
    }
    d0 = touch_tbl[pFp->Em_keep * 2];
    Arm_spark_ck(pEm, d0 + 1);
}

s32 Arm_spark_ck(ENEMY_WORK *pEm, u8 no) {
    PARTS_W *pP_ptr;
    s16 x;
    s16 z;

    if (*pEm->pNow_seq & EM33_SEQ_SPARK) {
        if (Ck_schit(pEm, no, 100)) {
            pP_ptr = &pEm->pSin_parts_ptr[no];
            x = pP_ptr->Workm.t.x;
            z = pP_ptr->Workm.t.z;
            if (x > -3700 && x < 15400 && z > -22000 && z < -11000) {
                Snd_se_enem(5, pEm);
                Set_blood_em33(pEm, no - 1, 6);
                Set_blood_em33(pEm, no, 6);
                Set_blood_em33(pEm, no + 1, 6);
                return 1;
            }
        }
    }
    return 0;
}

void Em33_Mv_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;
    s32 k;
    u32 d0;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        k = pFp->Em_keep;
        pEm->anim.w = (k == 0) ? 0x72E0F00 : 0x8260F00;
        d0 = touch_tbl[k * 2];
        Set_blood_em33(pEm, d0 + 1, 6);
        Set_blood_em33(pEm, d0 + 2, 6);
        Set_blood_em33(pEm, d0 + 3, 6);
    }
    if (Joint_move(pEm, Kan, Seq, 0x100)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pFp->No_atck[pFp->Em_keep] = 30;
        Mv_turn_ck(pEm);
        pFp->Turn_on = 0;
    }
}

/* When the player is dead, goes to the wait (Routine_1 1). */
void Mv_kill_ck(ENEMY_WORK *pEm) {
    if (G.Player.Life < 0) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS;
    }
}

/* Routine_1 5: runs Mv_combo_tbl by Routine_2. */
void Em33_Mv_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Mv_combo_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* Runs at the player, turning to them. The first touch leads to the blows of Em33_Mv_combo10; without one it stops,
   loses its anger (Status 0) and walks. */
void Em33_Mv_combo00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x9000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            pEm->Free.em33.Em_keep = Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            pEm->Free.em33.Turn_rev = 0;
            pEm->Neck_flg |= NECK_OFF;
            break;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            pEm->Cdir.y += pEm->Free.em33.Em_keep;
            if ((*pEm->pNow_seq & EM33_SEQ_BLOW_MASK) && Combo_atck_ck(pEm, 3)) {
                Snd_se_enem(13, pEm);
                *(s16 *)&pEm->Routine_2 = 0x100;
            } else if (*pEm->pNow_seq & SEQ_MARK_4) {
                pEm->Routine_3 = 2;
                pEm->anim.w = 0xC000F00;
                Spd_get(pEm, Kan, Seq, 0);
                Joint_move(pEm, Kan, Seq, 0x100);
            }
            break;
        case 2:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_1 = 2;
                *(s16 *)&pEm->Routine_2 = 0;
                pEm->Free.em33.Status = 0;
                pEm->Free.em33.No_atck[0] = 30;
                Snd_se_enem(10, pEm);
            }
            Add_speedXZ(pEm, 0);
            break;
    }
    Em_seq_sound(pEm);
}

/* The blows after the first: each frame's animation flags name the blow, and Combo_atck_ck hurts the player once
   for each. At the end of the animation on to Em33_Mv_combo20. */
void Em33_Mv_combo10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 d0;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Timer2 = 4;
        pEm->Timer3 = 4;
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x100)) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    d0 = (*pEm->pNow_seq >> 16) & 7;
    if (d0 != 0 && pEm->Timer2 != d0 && Combo_atck_ck(pEm, d0 - 1)) {
        Snd_se_enem(d0 < 3 ? 3 : 13, pEm);
        pEm->Timer2 = d0;
        pEm->Timer3 = 4;
    }
    if (pEm->Timer3 != 0) {
        d0 = touch_tbl[(pEm->Timer2 - 1) * 2];
        if (pEm->Timer2 < 3) {
            Set_blood_em33(pEm, d0 + 1, 1);
            Set_blood_em33(pEm, d0 + 3, 1);
        } else {
            Set_blood_em33(pEm, d0, 1);
        }
        pEm->Timer3--;
    }
    Arm_spark_ck(pEm, touch_tbl[pEm->Timer2 * 2] + 1);
}

void Em33_Mv_combo20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x6000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Snd_se_enem(11, pEm);
            break;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_3 = 2;
                pEm->Timer0 = 31;
                pEm->anim.w = 0x3F00;
                Joint_move(pEm, Kan, Seq, 0x40);
            }
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            Joint_move(pEm, Kan, Seq, 0x40);
            if (--pEm->Timer0 == 0) {
                pEm->Routine_1 = 2;
                *(s16 *)&pEm->Routine_2 = 0;
                pEm->Free.em33.Status = 0;
                pEm->Free.em33.No_atck[0] = 60;
                Mv_kill_ck(pEm);
            }
            break;
    }
}

/* Routine_1 6, against a player with little life left: runs Mv_critical_tbl by Routine_2. */
void Em33_Mv_critical(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Mv_critical_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em33_Mv_critical00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;

    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x6000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            pEm->Neck_flg |= NECK_OFF;
            break;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            if (*pEm->pNow_seq & SEQ_MARK_1) {
                pEm->Routine_3 = 2;
                pEm->Free.em33.Em_keep = 0;
                if (Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x40)) {
                    pEm->Free.em33.Em_keep = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x10);
                }
            }
            break;
        case 2:
            pEm->Routine_3 = 3;
            pEm->anim.w = 0xB000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 3:
            pEm->Cdir.y += pEm->Free.em33.Em_keep;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Add_speedXZ(pEm, 0);
            if ((*pEm->pNow_seq & SEQ_MARK_1) && Arm_touch_ck(pEm, 4)) {
                if (pTg->Life < 20 && !Cdir_ck(pEm, pTg)) {
                    *(s16 *)&pEm->Routine_2 = 0x100;
                    Snd_se_enem(4, pEm);
                    break;
                }
                if (Pl_life_down(10, 0) != PL_LIFE_DEAD) {
                    Em33_Pl_to_dmg(Cdir_ck(pEm, (ENEMY_WORK *)&G.Player));
                } else {
                    Em33_Pl_to_die();
                }
                Snd_se_enem(13, pEm);
                Set_blood_em33(pEm, 6, 1);
            }
            if (*pEm->pNow_seq & SEQ_MARK_2) {
                pEm->Routine_3 = 4;
            }
            break;
        case 4:
            pEm->Routine_3 = 5;
            pEm->anim.w = 0xC000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            break;
        case 5:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_1 = 2;
                *(s16 *)&pEm->Routine_2 = 0;
                pEm->Free.em33.Status = 0;
                pEm->Free.em33.No_atck[0] = 60;
                Snd_se_enem(10, pEm);
                Mv_kill_ck(pEm);
            }
            Add_speedXZ(pEm, 0);
            break;
    }
}

/* Kills the player with an animation the two share (the player's Routine_0 6), its hand and claws turning red as
   the animation's flags say. */
void Em33_Mv_critical10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    PARTS_W *pP_ptr;
    u32 chr_type;
    u32 i;

    if (pEm->Routine_3 == 0) {
        pTg = (ENEMY_WORK *)&G.Player;
        pEm->Routine_3 = 1;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pTg->pEnemy_ptr = pEm;
        pTg->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        *(s32 *)&pTg->Routine_0 = 0x6000000;
        pTg->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pTg->Damage_cnt |= DAMAGE_NO_HIT;
        Set_base_pos(pTg, Kan, Seq, 0);
        pTg->Cdir.y = pEm->Cdir.y + 0x800;
        pTg->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS;
        pEm->Free.em33.Core_rno0 = 1;
        pEm->Free.em33.Core_rno1 = 1;
        pEm->pSin_parts_ptr[6].Poly_rgb.w = 0xF0F3F;
        G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    chr_type = *pEm->pNow_seq;
    if (chr_type & EM33_SEQ_BLOOD_BODY) {
        if ((0x5FFA >> (Rnd() & 0xF)) & 1) {
            Set_blood_em33(pEm, 6, Rnd() & 1);
        }
        if ((0x17E4 >> (Rnd() & 0xF)) & 1) {
            Set_blood_em33(pEm, 6, 9);
        }
    }
    if (chr_type & EM33_SEQ_CLAWS_RED) {
        for (i = 14; i < 17; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0xF0F3F;
        }
        for (i = 20; i < 23; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0xF0F3F;
        }
    }
    if (chr_type & EM33_SEQ_BLOOD_CLAWS) {
        Set_blood_em33(pEm, 0xF, 1);
        Set_blood_em33(pEm, 0x15, 1);
        if ((0x17E4 >> (Rnd() & 0xF)) & 1) {
            Set_blood_em33(pEm, 0xE, 0);
            Set_blood_em33(pEm, 0x10, 0);
            Set_blood_em33(pEm, 0x14, 0);
            Set_blood_em33(pEm, 0x16, 0);
        }
    }
}

void Em33_Mv_critical20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x6000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Snd_se_enem(10, pEm);
            break;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_3 = 2;
                pEm->anim.w = 0xFF00;
            }
            Add_speedXZ(pEm, 0);
            break;
        case 2:
            Joint_move(pEm, Kan, Seq, 15);
            break;
    }
}

/* Routine_1 7: runs Mv_jump_tbl by Routine_2. */
void Em33_Mv_jump(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Mv_jump_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* Turns to the high place at 5000, -16600 and jumps onto it, landing at height -6000 with a shake of the screen. It
   takes no hits from the jump on. */
void Em33_Mv_jump00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0xD000F00;
        pEm->Spd.v.x = SquareRoot0((5000 - pEm->M.t.x) * (5000 - pEm->M.t.x) +
                                                (-16600 - pEm->M.t.z) * (-16600 - pEm->M.t.z)) /
                           17;
        pEm->Spd.v.y = -0x54A;
        pEm->Spd.v.z = 0;
        pEm->Free.em33.Em_keep = Direction_ck(pEm->M.t.x, pEm->M.t.z, 5000, -16600);
        pEm->Free.em33.Turn_rev = 0;
        pEm->Neck_flg |= NECK_OFF;
        /* fallthrough */
    case 1:
        Die_move_rot(pEm, 0x80);
        Joint_move(pEm, Kan, Seq, 0x100);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_3 = 2;
            pEm->Free.em33.Jump_flg = 1;
            pEm->Timer3 = 0;
            pEm->Be_flg |= EM_BE_THROUGH_WALLS;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            Snd_se_enem(6, pEm);
            rumble_add_motor1(8, 100, 0);
        }
        break;
    case 2:
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer3 == 0 && Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Timer3 = 1;
            pEm->Be_flg |= EM_BE_NO_SHADOW;
        }
        pEm->Spd.v.y += 0x50;
        if (pEm->Spd.v.y >= 0 && pEm->M.t.y >= -6000) {
            *(s16 *)&pEm->Routine_2 = 0x100;
            pEm->M.t.x = 5000;
            pEm->M.t.y = -6000;
            pEm->M.t.z = -16600;
            Snd_se_enem(7, pEm);
            pEm->Free.em33.Yure_type = 0x1C;
            pEm->Free.em33.Yure_time = 7;
            rumble_add_motor1(8, 100, 0);
        }
        break;
    }
    pEm->nFloor = pEm->M.t.y / 1800;
}

/* Walks on the spot up there, longer the farther the player is from that place, then jumps down. */
void Em33_Mv_jump10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x1000F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Timer0 = SquareRoot0((5000 - G.Player.M.t.x) *
                                                 (5000 - G.Player.M.t.x) +
                                             (-16600 - G.Player.M.t.z) *
                                                 (-16600 - G.Player.M.t.z)) >>
                       4;
        pEm->Type |= EM_TYPE_DIE_HIDDEN | EM_TYPE_NO_TARGET;
    }
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Timer0 -= abs_s32(pEm->Spd.v.x);
    if (pEm->Timer0 < 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
}

/* Jump down: lands on the area down_dest_tbl picks for where the player stands, then back to the walk. */
void Em33_Mv_jump20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    RoomArea *area;
    s32 i;
    s32 dx;
    s32 dz;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x0D000F00;
        i = down_dest_tbl[(u8) Guide_check(pTg->M.t.x, pTg->M.t.z)];
        area = ROOM_AREA(G.pRoom->pBlock, i);
        pEm->Dest_x = ((s16)area->x0 + (s16)area->x1) >> 1;
        pEm->Dest_z = ((s16)area->z0 + (s16)area->z1) >> 1;
        dx = pEm->Dest_x - pEm->M.t.x;
        dz = pEm->Dest_z - pEm->M.t.z;
        pEm->Spd.v.x = SquareRoot0(dx * dx + dz * dz) / 22;
        pEm->Spd.v.y = -0x354;
        pEm->Spd.v.z = 0;
        pEm->Cdir.y = pEm->Free.em33.Em_keep =
            Direction_ck(pEm->M.t.x, pEm->M.t.z, pEm->Dest_x, pEm->Dest_z);
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
    case 1:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_3 = 2;
            pEm->Timer3 = 0;
            Snd_se_enem(6, pEm);
        }
        break;
    case 2:
        Add_speedXYZ(pEm, pEm->Free.em33.Em_keep - pEm->Cdir.y, 0);
        if (pEm->Timer3 == 0) {
            if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
                pEm->Timer3 = 1;
            }
        }
        pEm->nFloor = pEm->M.t.y / 1800;
        if ((pEm->Spd.v.y += 0x50) >= 0x354 && pEm->Spd.v.x != 0) {
            pEm->Spd.v.x = 0;
            pEm->Be_flg &= ~(EM_BE_NOT_PUSHED | EM_BE_THROUGH_WALLS | EM_BE_NO_SHADOW);
            pEm->Cdir.y = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
            pEm->Type &= ~(EM_TYPE_DIE_HIDDEN | EM_TYPE_NO_TARGET);
        }
        if (pEm->M.t.y + 200 >= pEm->Ground) {
            pEm->Routine_3 = 3;
            pEm->anim.w = 0x0E000300;
            pEm->Timer2 = 1;
            pEm->Free.em33.Jump_flg = 0;
            Joint_move(pEm, Kan, Seq, 0x400);
            pEm->M.t.x = pEm->Dest_x;
            pEm->M.t.y = pEm->Ground;
            pEm->nFloor = 0;
            pEm->Timer3 = 0;
            pEm->M.t.z = pEm->Dest_z;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Type &= ~(EM_TYPE_DIE_HIDDEN | EM_TYPE_NO_TARGET);
            rumble_add_motor1(8, 0x8C, 0);
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x400) != 0) {
            pEm->Free.em33.Jump_flg = 0;
            pEm->Routine_1 = 2;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em33.No_jump = 60;
            if ((0x57EA >> (Rnd() & 0xF)) & 1) {
                pEm->Free.em33.No_jump += 60;
            }
            Mv_kill_ck(pEm);
        }
        Em_seq_sound(pEm);
        if ((*pEm->pNow_seq & SEQ_MARK_1) && pEm->Timer2 == 0 && Arm_atck_ck(pEm, 0) != 0) {
            pEm->Timer2 = 1;
            pEm->Timer3 = 3;
            Snd_se_enem(3, pEm);
            Set_blood_em33((ENEMY_WORK *)&G.Player, 8, 0);
        }
        if (*pEm->pNow_seq & SEQ_SE) {
            pEm->Free.em33.Yure_type = 29;
            pEm->Free.em33.Yure_time = 7;
        }
        Arm_spark_ck(pEm, 14);
        if (pEm->Timer3 != 0) {
            Set_blood_em33(pEm, 14, 1);
            Set_blood_em33(pEm, 16, 1);
            pEm->Timer3--;
        }
        break;
    }
}

/* Returns jump_dest_tbl's entry for the area pEm stands in and the area the player stands in, 0 when it has to jump
   to get there. Type 1 is the second table. */
s32 jump_ck_main(ENEMY_WORK *pEm, s32 Type) {
    s8 (*pTbl)[11];
    u32 Pa = (u8) Guide_check(G.Player.M.t.x, G.Player.M.t.z);
    u32 Ea = (u8) Guide_check(pEm->M.t.x, pEm->M.t.z);

    if (Type == 0) {
        pTbl = jump_dest_tbl[0];
    } else {
        pTbl = jump_dest_tbl[1];
    }
    return pTbl[Ea][Pa];
}

/* When jump_ck_main says 0 and No_jump is out, jumps (Routine_1 7) three times in 16. Under half its life it goes
   by the second table. */
void Mv_jump_ck(ENEMY_WORK *pEm) {
    u32 lim;

    if (G.Player.Life >= 0) {
        lim = (G.System_flg & SYS_EASY) ? 0x177 : 0x1C2;
        if (pEm->Free.em33.No_jump == 0 && jump_ck_main(pEm, pEm->Life < lim) == 0) {
            if ((0x1A0 >> (Rnd() & 0xF)) & 1) {
                pEm->Routine_1 = 7;
                *(s16 *)&pEm->Routine_2 = 0;
            }
        }
    }
}

void Em33_Mv_yoro(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x4000F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        Snd_se_enem(10, pEm);
        return;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            if (jump_ck_main(pEm, 1) == 0) {
                pFp->No_yoro = 0;
                *(s32 *)&pEm->Routine_0 = 0x1070000;
            } else {
                *(s16 *)&pEm->Routine_2 = 0x200;
            }
        }
        break;
    case 2:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1020000;
            pFp->No_yoro = 0;
        }
        break;
    default:
        return;
    }
    Add_speedXZ(pEm, 0);
}

/* Threatens the player and grows angry: Status 2 gives it another walk and the combo for an attack, until the combo
   ends. */
void Em33_Mv_ikaku(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em33.Status = 2;
        pEm->anim.w = 0x6000F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        Snd_se_enem(11, pEm);
    } else {
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1020000;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pFp->No_yoro = 0;
        }
        Add_speedXZ(pEm, 0);
    }
}

void Em33_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em33_dmg_nml00(pEm, Kan, Seq);
    } else {
        Em33_dmg_nml10(pEm, Kan, Seq);
    }
    em33_update_camera_shake(pEm);
}

/* Takes the step the hit broke into (Rno1_stk to Rno3_stk) up again. */
static inline void Em33_step_resume(ENEMY_WORK *pEm, EM33_FREE *pFp, u32 Kan, u32 Seq) {
    *(s32 *)&pEm->Routine_0 = (pFp->Rno1_stk << 16) + (pFp->Rno2_stk << 8) + pFp->Rno3_stk + 0x1000000;
    Em33_Move(pEm, Kan, Seq);
}

/* Damage: hit. Each exit has its own call of Em33_step_resume (one at the end for all: 16 instructions differ). */
void Em33_dmg_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;
    SVECTOR ofs;
    u8 parts;
    u8 type;
    s32 limit;

    em33_dmg_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
    pFp->Core_rno0 = 2;
    pFp->Core_rno1 = 0;
    if (pEm->Routine_1 != 0x10) {
        Snd_se_enem(2, pEm);
    }
    if (pEm->Routine_1 != 1) {
        parts = blood_pos_tbl[pEm->Damage_no % 3];
        type = dieblood_type_tbl_em33[pEm->Routine_1 - 1];
        ofs.x = 300;
        ofs.y = 0;
        ofs.z = 0;
        enemy_spawn_blood_offset(pEm, parts, type, &ofs);
        ofs.x = -100;
        enemy_spawn_blood_offset(pEm, parts, type, &ofs);
    }
    if (G.Player.Life >= 20 && pFp->Jump_flg == 0 && pFp->No_yoro == 0) {
        limit = (G.System_flg & SYS_EASY) ? 500 : 600;
        if (pEm->Life >= limit) {
            pFp->Dmg_stk -= yoro_tbl00[pEm->Routine_1 - 1];
            if (pFp->Dmg_stk <= 0) {
                pEm->Free.em33.Turn_on = 0;
                pFp->Dmg_stk = 0x28;
                pFp->No_yoro = 1;
                *(s32 *)&pEm->Routine_0 = 0x1080000;
                pEm->Spd.v.x = pFp->Spdx_stk;
                pEm->Spd.v.y = pFp->Spdy_stk;
                pEm->Spd.v.z = pFp->Spdz_stk;
                pFp->Rno1_stk = pEm->Routine_1;
                pFp->Rno2_stk = pEm->Routine_2;
                pFp->Rno3_stk = pEm->Routine_3;
                return;
            }
            Em33_step_resume(pEm, pFp, Kan, Seq);
            return;
        } else {
            pFp->Dmg_stk -= yoro_tbl01[pEm->Routine_1 - 1];
            if (pFp->Dmg_stk <= 0) {
                pEm->Free.em33.Turn_on = 0;
                pFp->Dmg_stk = 0x28;
                if (pEm->Free.em33.Status == 0) {
                    pFp->No_yoro = 1;
                    *(s32 *)&pEm->Routine_0 = 0x1090000;
                    pEm->Spd.v.x = pFp->Spdx_stk;
                    pEm->Spd.v.y = pFp->Spdy_stk;
                    pEm->Spd.v.z = pFp->Spdz_stk;
                    pFp->Rno1_stk = pEm->Routine_1;
                    pFp->Rno2_stk = pEm->Routine_2;
                    pFp->Rno3_stk = pEm->Routine_3;
                    return;
                }
                Em33_step_resume(pEm, pFp, Kan, Seq);
                return;
            }
            Em33_step_resume(pEm, pFp, Kan, Seq);
            return;
        }
    }
    Em33_step_resume(pEm, pFp, Kan, Seq);
}

/* Plays the animation out, then walks on (Routine_1 2) and can be hit again. */
void Em33_dmg_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM33_FREE *pFp = &pEm->Free.em33;

    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x100)) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pFp->Rno1_stk = pEm->Routine_1;
        pFp->Rno2_stk = pEm->Routine_2;
        pFp->Rno3_stk = pEm->Routine_3;
    }
    Add_speedXZ(pEm, 0);
}

/* em33_dmg_init's entry for the weapons that add no effect of their own. */
void Em33_dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* The two magnums' entry of em33_dmg_init: starts the spray of Em33_magdmg. */
void Em33_dmg_mag(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em33.Mg_r0 = 1;
}

void Em33_dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Set_blood_em33(pEm, blood_rnd[(pEm->Damage_no % 3) * 4 + (Rnd() & 3)],
                         dieblood_type_tbl_em33[pEm->Routine_1 - 1]);
}

void Em33_dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u8 state = pEm->Routine_1;
    u32 i;
    u32 max;
    u32 add;

    if (state == 16) {
        if (pEm->Free.em33.No_fire != 0) {
            return;
        }
        pEm->Free.em33.No_fire = 30;
    }
    add = (pEm->Damage_no % 3 != 0) * 4;
    max = (state == 10 || state == 16) ? 6 : 3;
    for (i = 0; i < max; i++) {
        Set_blood_em33(pEm, blood_rnd[(add + Rnd()) & 7], 2);
    }
}

void Em33_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 add = (pEm->Damage_no % 3 != 0) * 4;
    u32 i;

    if (pEm->Routine_0 == 2) {
        for (i = 0; i < 3; i++) {
            Set_blood_em33(pEm, blood_rnd[add + (Rnd() & 7)], 4);
        }
    } else {
        for (i = 0; i < 4; i++) {
            Set_blood_em33(pEm, blood_rnd[add + (Rnd() & 7)], 5);
        }
    }
}

void Em33_dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_0 == 2) {
        pEm->Free.em33.Biri_cnt = 15;
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
    } else {
        pEm->Free.em33.Biri_cnt = 45;
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
        Set_blood_em33(pEm, blood_rnd[(Rnd() & 3) + 8], 8);
    }
}

/* The spray of a magnum's hit (Mg_r0): for three frames effect 0 at eight points a frame, on a line from the body
   away from the player. */
void Em33_magdmg(ENEMY_WORK *pEm) {
    SVECTOR Sv0;
    SVECTOR Sv1;
    SVECTOR Sv2;
    MATRIX M;
    u16 ang;
    PARTS_W *parts;

    switch (pEm->Free.em33.Mg_r0) {
    case 0:
        break;
    case 1:
        pEm->Free.em33.Mg_r0 = 2;
        pEm->Free.em33.Mg_t0 = 0;
        pEm->Free.em33.Mg_dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, G.Player.M.t.x,
                                                  G.Player.M.t.z);
    case 2:
        Sv0.x = 0;
        ang = pEm->Free.em33.Mg_dir;
        Sv0.y = ang;
        Sv0.z = 0;
        RotMatrix(&Sv0, &M);
        Sv0.x = -(pEm->Free.em33.Mg_t0 * 100);
        Sv0.y = 200;
        ApplyMatrixSV(&M, &Sv0, &Sv1);
        Sv0.x = -100;
        Sv0.y = -500;
        Sv0.z = 0;
        if (pEm->Damage_no % 3 == 0) {
            Sv0.y = 500;
        }
        ApplyMatrixSV(&M, &Sv0, &Sv2);
        parts = &pEm->pSin_parts_ptr[9];
        Sv0.x = pEm->M.t.x + Sv1.x;
        Sv0.y = parts->Workm.t.y + Sv1.y;
        Sv0.z = pEm->M.t.z + Sv1.z;
        Esp_call((0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()) | 0x10000, ang,
                 &gIdentityMatrix, &Sv0);
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) |
                     (0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()),
                 ang, &gIdentityMatrix, &Sv0);
        if (pEm->Free.em33.Mg_t0 == 1) {
            Esp_call(0x217D0, ang + 0x800, &gIdentityMatrix, &Sv0);
            Esp_call(0x20C18, ang + 0x800, &gIdentityMatrix, &Sv0);
        }
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 1);
        Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 1);
        Esp_call((0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()) | 0x10000, ang,
                 &gIdentityMatrix, &Sv0);
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 3 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 3 - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) |
                     (0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()),
                 ang, &gIdentityMatrix, &Sv0);
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + (Sv2.x << 2);
        Sv0.z = pEm->M.t.z + Sv1.z + (Sv2.z << 2);
        Esp_call((0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()) | 0x10000, ang,
                 &gIdentityMatrix, &Sv0);
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 5 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 5 - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) |
                     (0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()),
                 ang, &gIdentityMatrix, &Sv0);
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 6;
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 6;
        Esp_call((0x65C - pEm->Free.em33.Mg_t0 * 36 - Rnd()) | 0x10000, ang,
                 &gIdentityMatrix, &Sv0);
        pEm->Free.em33.Mg_t0++;
        Sv0.x = pEm->M.t.x + Sv1.x + Sv2.x * 7 - (Rnd() - 0x80);
        Sv0.z = pEm->M.t.z + Sv1.z + Sv2.z * 7 - (Rnd() - 0x80);
        Esp_call(((1 - (Rnd() & 1)) << 16) |
                     (0x65C - pEm->Free.em33.Mg_t0 * 30 - Rnd()),
                 ang, &gIdentityMatrix, &Sv0);
        if (pEm->Free.em33.Mg_t0++ >= 17) {
            pEm->Free.em33.Mg_r0 = 0;
        }
        break;
    }
}

/* Turns Cdir.y toward Em_keep by rot, the shorter way round; returns 1 once it is within rot. */
s32 Die_move_rot(ENEMY_WORK *pEm, s16 rot) {
    s16 d0 = pEm->Free.em33.Em_keep - (pEm->Cdir.y & 0xFFF);

    if (abs_s32(d0) >= rot) {
        if (abs_s32(d0) >= 0x800) {
            d0 = -d0;
        }
        pEm->Cdir.y += (d0 > 0) ? rot : -rot;
        return 0;
    }
    return 1;
}

// The death, one step per Routine_2 value: it staggers, walks to a wall, leaps up and rises out of
// sight. d0 is the way it turns, how far it still has to turn, and then the height it lands on.
void Em33_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 d0;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x4000F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        d0 = pEm->Free.em33.Em_keep = esc_rot_tbl[(u8) Guide_check(pEm->M.t.x, pEm->M.t.z)];
        pEm->Timer0 = 0x2D;
        pEm->Timer3 = 2;
        pEm->Timer2 = (d0 & 0x3FF) != 0;
        em33_dmg_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
        pEm->Free.em33.Jump_flg = 0;
        Snd_se_enem(10, pEm);
        pEm->Neck_flg |= NECK_OFF;
        break;
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x2000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            pEm->Be_flg |= EM_BE_NOT_PUSHED;
            break;
        }
        Add_speedXZ(pEm, 0);
        break;
    case 2:
        Die_move_rot(pEm, 0x10);
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        d0 = pEm->Free.em33.Em_keep - (pEm->Cdir.y & 0xFFF);
        if ((pEm->Sca_info.w & SCA_HIT_WALL) && abs_s32(d0) < 0x400) {
            pEm->Routine_2 = 3;
            pEm->anim.w = 0x11000F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            Snd_se_enem(12, pEm);
            break;
        }
        Em_seq_sound(pEm);
        Add_speedXZ(pEm, 0);
        break;
    case 3:
        Die_move_rot(pEm, 0x18);
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        Add_speedXZ(pEm, 0);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_2 = 4;
            pEm->anim.w = 0x12000F00;
        }
        break;
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->anim.b[2] = 15;
        }
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            if (--pEm->Timer3 == 0) {
                pEm->Routine_2 = 5;
                pEm->anim.w = 0x13000F00;
                pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS;
            }
        }
        break;
    case 5:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_2 = 6;
            pEm->Spd.v.x = 0xDC;
            pEm->Spd.v.y = -1000;
            pEm->Timer3 = 0;
            pEm->Free.em33.Jump_flg = 1;
            pEm->Be_flg |= EM_BE_NO_SHADOW;
        }
        break;
    case 6:
        if (pEm->Timer3 == 0) {
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Timer3 = 1;
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd.v.y += 0xA0;
        d0 = pEm->Timer2 ? -1500 : -1600;
        if (pEm->Spd.v.y > 0 && d0 < pEm->M.t.y) {
            pEm->Routine_2 = 7;
            pEm->M.t.y = d0;
            pEm->anim.w = 0xF000100;
            Snd_se_enem(pEm->Timer2 ? 9 : 8, pEm);
        }
        break;
    case 7:
        if (Joint_move(pEm, Kan, Seq, 0x800)) {
            pEm->Routine_2 = 8;
            pEm->Spd.v.y = -900;
            pEm->anim.w = 0x14000300;
            Snd_se_enem(6, pEm);
            Em_dead_flg_on(pEm);
        }
        break;
    case 8:
        Joint_move(pEm, Kan, Seq, 0x400);
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd.v.y += 0xA0;
        if (pEm->Spd.v.y >= 0) {
            pEm->Routine_2 = 9;
            Snd_se_enem(14, pEm);
        }
        break;
    case 9:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->Routine_2 = 10;
        }
        break;
    case 10:
        pEm->M.t.y -= 0xB4;
        if (pEm->M.t.y < -13000) {
            pEm->Routine_2 = 11;
        }
        break;
    case 11:
        pEm->Routine_2 = 12;
        break;
    }
    if (pEm->Routine_2 < 12) {
        if (pEm->Free.em33.Jump_flg == 0) {
            if ((0x8000 >> (Rnd() & 0xF)) & 1) {
                Set_blood_em33(pEm, blood_pos_tbl[pEm->Damage_no % 3], 0);
            }
        } else if (pEm->M.t.y > -10000) {
            if ((0x17E4 >> (Rnd() & 0xF)) & 1) {
                Set_blood_em33(pEm, 1, 9);
                if ((0x17E4 >> (Rnd() & 0xF)) & 1) {
                    Set_blood_em33(pEm, 2, 9);
                }
            }
        }
    }
    em33_update_camera_shake(pEm);
}

/* Routine_0 4: runs Em33_sce_tbl by Routine_1. */
void Em33_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em33_sce_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Waits in animation 0x10 until Sce_free0 is 1. */
void Em33_sce00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em33.Core_rno0 = 1;
        pEm->Free.em33.Core_rno1 = 1;
        pEm->anim.w = 0x10130F00;
        pEm->Sce_free1 = 0;
        pEm->Be_flg |= EM_BE_NO_SHADOW;
        pEm->Neck_flg |= NECK_OFF;
    }
    if (pEm->Sce_free0 == 1) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

/* Falls into the room, lands with a shake of the screen and stands there until Sce_free0 is 2. */
void Em33_sce10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Spd.v.y = 750;
        pEm->Routine_2 = 1;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.x = 0;
        pEm->Timer3 = 0;
        pEm->Be_flg &= ~EM_BE_NO_SHADOW;
    case 1:
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->M.t.y + 950 >= pEm->Ground && pEm->Timer3 == 0) {
            Snd_se_enem(8, pEm);
            pEm->Timer3 = 1;
            pEm->Free.em33.Yure_type = 29;
            pEm->Free.em33.Yure_time = 10;
        }
        if (pEm->M.t.y + 200 >= pEm->Ground) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0xE000000;
            pEm->M.t.y = pEm->Ground;
            Joint_move(pEm, Kan, Seq, 0x100);
        }
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->Routine_2 = 3;
            pEm->anim.w = 0xF00;
        }
        break;
    case 3:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (pEm->Sce_free0 == 2) {
            pEm->Routine_1 = 2;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        break;
    }
    em33_update_camera_shake(pEm);
}

/* Step 0 starts the scene and returns; later steps run it, and SEQ_MARK_1 starts the sound once. */
void Em33_sce20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 d0;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x7000F00;
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Timer3 = 0;
        return;
    }
    Spd_get(pEm, Kan, Seq, 0);
    if (Joint_move(pEm, Kan, Seq, 0x100)) {
        pEm->Routine_1 = 3;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    if ((*pEm->pNow_seq & SEQ_MARK_1) && pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        Snd_se_enem(3, pEm);
        pEm->Timer3 = 0xF;
    }
    d0 = touch_tbl[0] + 1;
    if (pEm->Timer3 != 0) {
        Set_blood_em33(pEm, d0, 1);
        Set_blood_em33(pEm, d0 + 2, 1);
        pEm->Timer3--;
    }
    em33_update_camera_shake(pEm);
}

void Em33_sce30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0xF00;
        pEm->Routine_2 = 1;
        pEm->Spd.v.y = -750;
    case 1:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (pEm->Sce_free0 == 3) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0xD000F00;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_2 = 3;
            pEm->Timer3 = 0;
            pEm->Free.em33.Jump_flg = 1;
            Snd_se_enem(6, pEm);
        }
        break;
    case 3:
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer3 == 0 && Joint_move(pEm, Kan, Seq, 0x100)) {
            pEm->Timer3 = 1;
            pEm->Be_flg |= EM_BE_NO_SHADOW;
        }
        if (pEm->M.t.y < -9000) {
            pEm->Routine_1 = 4;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        break;
    }
    em33_update_camera_shake(pEm);
}

/* Stands, and tells the script with Sce_free1 that the scene is over. */
void Em33_sce40(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0xF00;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Sce_free1 = EM33_SCE1_DONE;
}

/* Routine_0 5 of a player this enemy hits: runs pldamage_tbl by Routine_1. */
void Pldamage_Em233(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    /* sic: Seq and Kan the other way round; neither routine reads them */
    pldamage_tbl[pEm->Routine_1](pEm, Seq, Kan);
}

/* The player thrown away by a blow of an arm, forward or backward by Routine_1, sliding to a stop. */
void Em33_pldmg_push(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 pKan = pEm->pKan_t_ptr;
    s32 pSeq = pEm->pSeq_t_ptr;
    u32 dir;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Spd.v.x = 600;
            pEm->Spd.v.y = pEm->Spd.v.z = 0;
            dir = pEm->Routine_1;
            pEm->Neck_flg |= NECK_OFF;
            pEm->anim.w = ((dir + 3) << 24) + 0xF00;
            pEm->Timer0 = (dir == 0) ? 0x800 : 0;
            Snd_se_stad((((dir & 1) + 1) << 16) | 0x4000001, &pEm->M.t);
        case 1:
            if (Joint_move(pEm, pKan, pSeq, 0x100)) {
                *(s32 *)&pEm->Routine_0 = 0x1000000;
                pEm->Neck_flg &= ~NECK_OFF;
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            }
            Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir.y);
            pEm->Spd.v.x -= 90;
            if (pEm->Spd.v.x < 0) {
                pEm->Spd.v.x = 0;
            }
            break;
    }
}

/* The player hit by a blow of the combo: moved along with the part of the enemy that catch_parts_tbl gives, while
   its animation says so. */
void Em33_pldmg_combo1(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pG3;
    u32 d0;
    PARTS_W *pP_ptr;
    s32 pKan = pEm->pKan_t_ptr;
    s32 pSeq = pEm->pSeq_t_ptr;

    if (pEm->Routine_2 != 0) {
        if (Joint_move(pEm, pKan, pSeq, 0x100)) {
            *(s32 *)&pEm->Routine_0 = 0x1000000;
            pEm->Neck_flg &= ~NECK_OFF;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            return;
        }
    } else {
        pEm->Routine_2 = 1;
        pEm->Neck_flg |= NECK_OFF;
        pEm->anim.w = ((pEm->Routine_1 + 1) << 24) + 0xF00;
        Joint_move(pEm, pKan, pSeq, 0x100);
        Snd_se_stad(((pEm->Timer0 + 1) << 16) | 0x4000001, &pEm->M.t);
    }
    pG3 = pEm->pEnemy_ptr;
    d0 = (*pG3->pNow_seq >> 20) & 0xF;
    if (d0 != 0) {
        pP_ptr = &pG3->pSin_parts_ptr[catch_parts_tbl[d0 - 1]];
        pEm->M.t.x = pP_ptr->Workm.t.x;
        pEm->M.t.z = pP_ptr->Workm.t.z;
    }
}

/* The player's death in its hands: the first pass queues the rumble and starts animation 6 at the enemy's frame;
   SEQ_MARK_1 then hides part 8 (and 15-18 when Id is odd) and sets PARTS_BE_COLOR_CH on parts 0, 9 and 13. */
void Pldie_Em233(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = pEm->pEnemy_ptr;
    u32 i;
    PARTS_W *pP_ptr;

    switch (pEm->Routine_1) {
    case 0:
        pEm->Routine_1 = 1;
        pEm->Life = -1;
        pEm->Neck_flg |= NECK_OFF;
        pEm->anim.w = ((pTg->anim.b[1] - 1) << 16) + 0x6000F00;
        rumble_add_motor0(8, 0);
        rumble_add_motor1(0x14, 0xFA, 4);
        rumble_add_motor1_ramp(0x23, 0xFA, 0x3C, 0x18);
        rumble_add_motor0(3, 0x1E);
        rumble_add_motor0(2, 0x28);
        rumble_add_motor0(3, 0x3C);
        rumble_add_motor1(8, 0xFA, 0x3C);
        rumble_add_motor1(0x23, 0x50, 0x44);
        rumble_add_motor0(2, 0x44);
        rumble_add_motor0(2, 0x4B);
        rumble_add_motor0(3, 0x50);
        rumble_add_motor0(3, 0x64);
        rumble_add_motor1(6, 0xFA, 0x64);
        rumble_add_motor0(2, 0x6A);
        rumble_add_motor1(8, 0xFA, 0x6E);
        rumble_add_motor1_ramp(0x3C, 0xFA, 0, 0x76);
        /* fallthrough */
    case 1:
        pEm->Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        pEm->Cdir.y -= 0x800;
        pEm->Routine_1 += Joint_move(pEm, Kan, Seq, 0x100);
        break;
    }
    if (*pEm->pNow_seq & SEQ_MARK_1) {
        Set_blood_em33(pEm, 8, 0);
        pEm->pSin_parts_ptr[8].Be_flg &= ~PARTS_BE_ACTIVE;
        if (pEm->Id & PL_ID_CLAIRE) {
            for (i = 15; i < 19; i++) {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Be_flg &= ~PARTS_BE_ACTIVE;
            }
        }
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
        pP_ptr->Free.color.Color1 = 0x40;
        pP_ptr->Free.color.Color2 = 0x101020;
        pP_ptr = &pEm->pSin_parts_ptr[9];
        pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
        pP_ptr->Free.color.Color1 = 0x40;
        pP_ptr->Free.color.Color2 = 0x101020;
        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
        pP_ptr->Free.color.Color1 = 0x40;
        pP_ptr->Free.color.Color2 = 0x101020;
    }
}

void Em33_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Runs the eye's routine, Core_rno0 in Mv_core_tbl. */
void Em33_Mv_core(ENEMY_WORK *pEm, EM33_FREE *pFp) {
    Mv_core_tbl[pFp->Core_rno0](pEm, pFp);
}

void Em33_Mv_core00(ENEMY_WORK *pEm, EM33_FREE *pFp) {
    switch (pFp->Core_rno1) {
        case 0:
            pFp->Core_rno1 = 1;
            Em33_me_tate_d = -7;
        case 1:
            if (Ck_core_tate(Rnd() & 3) > 0) {
                pFp->Core_rno1 = 2;
            }
            break;
        case 2:
            if (Ck_core_tate(-(Rnd() & 3)) < 0) {
                pFp->Core_rno1 = 3;
                pFp->Core_free = (Rnd() & 3) * 30 + 1;
            }
            break;
        case 3:
            if (--pFp->Core_free == 0) {
                pFp->Core_rno1 = 1;
            }
            break;
    }
    Ck_core_yoko(Goto00_ck(pEm, G.Player.M.t.x,
                                              G.Player.M.t.z, 1) > 0 ? 2 : -2);
}

// The eye darts about at random, with 0 to 7 times Core_rno1 frames between moves.
void Em33_Mv_core10(ENEMY_WORK *pEm, EM33_FREE *pFp) {
    s16 d;
    s16 which;

    if (pFp->Core_free == 0) {
        d = (Rnd() & 7) - 3;
        which = Rnd() & 3;
        if (which & 1) {
            Ck_core_tate(d);
        }
        if (which & 2) {
            Ck_core_yoko(d);
        }
        pFp->Core_free = pFp->Core_rno1 * (Rnd() & 7);
    } else {
        pFp->Core_free--;
    }
}

void Em33_Mv_core20(ENEMY_WORK *pEm, EM33_FREE *pFp) {
    PARTS_W *pP_ptr;

    switch (pFp->Core_rno1) {
        case 0:
            pFp->Core_rno1 = 1;
            pFp->Core_free = 0;
        case 1:
            if (++pFp->Core_free >= 9) {
                pFp->Core_rno1 = 2;
                pFp->Core_free = 8;
            }
            break;
        case 2:
            if (--pFp->Core_free == 0) {
                pFp->Core_rno0 = 0;
                pFp->Core_rno1 = 0;
                pFp->Core_free = 0;
            }
            break;
    }
    pP_ptr = &pEm->pSin_parts_ptr[11];
    pP_ptr->pSa_dat_head[3].weight = pFp->Core_free << 9;
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Moves the eye's target up or down by Add, kept within -8 to 8; returns 1 or -1 at an end, else 0. */
s32 Ck_core_tate(s16 Add) {
    Em33_me_tate_d += Add;
    if (Em33_me_tate_d > 8) {
        Em33_me_tate_d = 8;
        return 1;
    }
    if (Em33_me_tate_d < -8) {
        Em33_me_tate_d = -8;
        return -1;
    }
    return 0;
}

/* Moves the eye's target across by Add, kept within -8 to 8; returns 1 or -1 at an end, else 0. */
s32 Ck_core_yoko(s16 Add) {
    Em33_me_yoko_d += Add;
    if (Em33_me_yoko_d > 8) {
        Em33_me_yoko_d = 8;
        return 1;
    }
    if (Em33_me_yoko_d < -8) {
        Em33_me_yoko_d = -8;
        return -1;
    }
    return 0;
}

void Em33_Mv_heart(ENEMY_WORK *pEm, EM33_FREE *pFp) {
    PARTS_W *pP_ptr;

    if (pFp->Heart_stop != 0) {
        return;
    }
    switch (pFp->Heart_rno0) {
        case 0:
            pFp->Heart_rno0 = 1;
            pFp->Heart_size = 0;
            break;
        case 1:
            pFp->Heart_size += 0x200;
            if (pFp->Heart_size > 0x2800) {
                pFp->Heart_size = 0x2800;
                pFp->Heart_rno0 = 2;
            }
            break;
        case 2:
            pFp->Heart_size -= 0x800;
            if (pFp->Heart_size < 0) {
                pFp->Heart_size = 0;
                pFp->Heart_rno0 = 1;
            }
            break;
    }
    pP_ptr = &pEm->pSin_parts_ptr[2];
    if (pFp->Heart_size < 0x1000) {
        pP_ptr->pSa_dat_head[4].weight = 0;
        pP_ptr->pSa_dat_head[5].weight = 0x1000 - pFp->Heart_size;
    } else {
        pP_ptr->pSa_dat_head[4].weight = pFp->Heart_size - 0x1000;
        pP_ptr->pSa_dat_head[5].weight = 0;
    }
    Sa_parts_allmv(pEm, pP_ptr);
}

/* Starts row type of blood_id_tbl_em33 at the part, thrown toward the player: left where it starts, or, with
   BLOOD_ON_PART in the row's Id, kept on the part. */
void Set_blood_em33(ENEMY_WORK *pEm, u8 parts, u8 type) {
    EM33_BLOOD_TBL *tbl = &blood_id_tbl_em33[type];
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    SVECTOR Sv;
    s32 dir;
    PARTS_W *pP_ptr;
    s32 Id;

    dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
    pP_ptr = &pEm->pSin_parts_ptr[parts];
    Id = tbl->Id & BLOOD_ESP_NO_MASK;
    if (!(tbl->Id & BLOOD_ON_PART)) {
        Sv.x = pP_ptr->Workm.t.x;
        Sv.y = pP_ptr->Workm.t.y;
        Sv.z = pP_ptr->Workm.t.z;
        Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir, &gIdentityMatrix, &Sv);
    } else {
        Sv.z = 0;
        Sv.y = 0;
        Sv.x = 300;
        Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
    }
}

void enemy_spawn_blood_offset(ENEMY_WORK *pEm, u8 part_no, u8 blood_no, SVECTOR *pOf) {
    EM33_BLOOD_TBL *tbl = &blood_id_tbl_em33[blood_no];
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    SVECTOR Sv;
    s32 dir;
    PARTS_W *pP_ptr;
    s32 Id;

    dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
    pP_ptr = &pEm->pSin_parts_ptr[part_no];
    Id = tbl->Id & BLOOD_ESP_NO_MASK;
    if (!(tbl->Id & BLOOD_ON_PART)) {
        Sv.x = pP_ptr->Workm.t.x + pOf->x;
        Sv.y = pP_ptr->Workm.t.y + pOf->y;
        Sv.z = pP_ptr->Workm.t.z + pOf->z;
        Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir, &gIdentityMatrix, &Sv);
    } else {
        Esp_call((Id << 24) | ((tbl->Type + tbl->Pal) << 16) | tbl->Zoom, dir, &pP_ptr->Workm, pOf);
    }
}

/* Sends the player to routine 2, Routine_1 dir + 2. */
void Em33_Pl_to_dmg(u8 dir) {
    ENEMY_WORK *p = (ENEMY_WORK *)&G.Player;

    p->Routine_0 = 2;
    p->Routine_1 = dir + 2;
    p->Routine_2 = 0;
    p->Routine_3 = 0;
}

/* Sends the player to routine 5 with pEm's animations for it: entry Type + Dir of pldamage_tbl. */
void Em33_Pl_to_dmg2(ENEMY_WORK *pEm, u8 Type, u8 Dir) {
    ENEMY_WORK *p = (ENEMY_WORK *)&G.Player;

    p->pEnemy_ptr = pEm;
    p->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    *(s32 *)&p->Routine_0 = 0x5000000;
    p->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    p->Routine_1 = Type + Dir;
}

/* Sends the player to routine 3. */
void Em33_Pl_to_die(void) {
    ENEMY_WORK *p = (ENEMY_WORK *)&G.Player;

    p->Routine_0 = 3;
    p->Routine_1 = 0;
    p->Routine_2 = 0;
    p->Routine_3 = 0;
}

/* Returns 1 when the part of touch_tbl's row Type is within that row's distance of a living player who can be hit,
   and less than 0xCE4 from pEm's own height. */
s32 Arm_touch_ck(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    s32 i = Type * 2;
    PARTS_W *pPt = &pEm->pSin_parts_ptr[touch_tbl[i]];

    if (!(pTg->Damage_cnt & DAMAGE_NO_HIT) && pTg->Life >= 0 && L_pos_ckXZ(&pTg->M.t, &pPt->Workm.t,
        touch_tbl[i + 1])) {
        if (abs_s32(pEm->M.t.y - pPt->Workm.t.y) < 0xCE4) { /* sic: its own height, not pTg's */
            return 1;
        }
    }
    return 0;
}

/* When the arm touches the player (Arm_touch_ck), hurts the player (Pl_life_down 20) and sends the player to be
   thrown back; returns 1, -1 when the hit kills, 0 when nothing is touched. */
s32 Arm_atck_ck(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pPl;
    PARTS_W *pP_ptr;

    if (Arm_touch_ck(pEm, Type)) {
        if (Pl_life_down(20, 0) != PL_LIFE_DEAD) {
            pPl = (ENEMY_WORK *)&G.Player;
            pP_ptr = &pEm->pSin_parts_ptr[3];
            pPl->Timer0 = Direction_ck(pP_ptr->Workm.t.x, pP_ptr->Workm.t.z, pPl->M.t.x,
                                                  pPl->M.t.z);
            if (pEm->Free.em33.Jump_flg == 0) {
                Em33_Pl_to_dmg2(pEm, 0, Cdir_ck(pEm, pPl));
            } else {
                Em33_Pl_to_dmg(Cdir_ck(pEm, pPl));
            }
            rumble_add_motor0(8, 0);
            rumble_add_motor1(8, 250, 4);
            return 1;
        } else {
            Em33_Pl_to_die();
            return -1;
        }
    }
    return 0;
}

/* Arm_atck_ck for the blows of the combo: Types 2 and 3 hurt half as much (Pl_life_down 10, not 20); the player's
   Timer0 keeps bit 0 of Type. */
s32 Combo_atck_ck(ENEMY_WORK *pEm, u32 Type) {
    ENEMY_WORK *pPl;

    if (Arm_touch_ck(pEm, Type)) {
        if (Pl_life_down((Type & 2) ? 10 : 20, 0) != PL_LIFE_DEAD) {
            pPl = (ENEMY_WORK *)&G.Player;
            if (Type) {
                Em33_Pl_to_dmg2(pEm, 2, Cdir_ck(pEm, pPl));
            } else {
                Em33_Pl_to_dmg(Cdir_ck(pEm, pPl) + 2);
            }
            rumble_add_motor0(8, 0);
            rumble_add_motor1(8, 250, 4);
            pPl->Timer0 = Type & 1;
            return 1;
        } else {
            Em33_Pl_to_die();
            return -1;
        }
    }
    return 0;
}

/* Returns the walls that touch a circle of radius r around part no (Sca_ck_hit), 0 for none. */
s32 Ck_schit(ENEMY_WORK *pEm, u32 no, s32 r) {
    return Sca_ck_hit(&pEm->pSin_parts_ptr[no].Workm.t, r, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES);
}

/* Eases Em33_me_tate and Em33_me_yoko toward their targets (the _d words) with speeds _mv and steps
   _a, the speed cut by a third when the step turns round, and scrolls the eye's texture by what they
   changed. The two tables are never read. */
void Em33_core_me_mv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    u8 Me3[] = { 2, 0x2E, 0x36 };
    u8 Me4[] = { 0xE, 0x1A, 0x1D, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x34 };
    s16 Tmp_t = Em33_me_tate_a;
    s16 Tmp_y = Em33_me_yoko_a;

    if (Em33_me_tate > Em33_me_tate_d) {
        Em33_me_tate_a = -1;
    }
    if (Em33_me_tate < Em33_me_tate_d) {
        Em33_me_tate_a = 1;
    }
    if (Em33_me_yoko > Em33_me_yoko_d) {
        Em33_me_yoko_a = -1;
    }
    if (Em33_me_yoko < Em33_me_yoko_d) {
        Em33_me_yoko_a = 1;
    }
    if (-Em33_me_tate_a == Tmp_t) {
        Em33_me_tate_mv = Em33_me_tate_mv * 2 / 3;
    }
    if (-Em33_me_yoko_a == Tmp_y) {
        Em33_me_yoko_mv = Em33_me_yoko_mv * 2 / 3;
    }
    if (Em33_me_tate == Em33_me_tate_d && abs_s32(Em33_me_tate_mv) < 3) {
        Em33_me_tate = Em33_me_tate_d;
        Em33_me_tate_a = 0;
        Em33_me_tate_mv = 0;
    }
    if (Em33_me_yoko == Em33_me_yoko_d && abs_s32(Em33_me_yoko_mv) < 3) {
        Em33_me_yoko = Em33_me_yoko_d;
        Em33_me_yoko_a = 0;
        Em33_me_yoko_mv = 0;
    }
    Tmp_t = Em33_me_tate;
    Tmp_y = Em33_me_yoko;
    Em33_me_tate_mv += Em33_me_tate_a;
    Em33_me_yoko_mv += Em33_me_yoko_a;
    Em33_me_tate += Em33_me_tate_mv;
    Em33_me_yoko += Em33_me_yoko_mv;
    if (Em33_me_tate > 8) {
        Em33_me_tate = 8;
    }
    if (Em33_me_tate < -8) {
        Em33_me_tate = -8;
    }
    if (Em33_me_yoko > 8) {
        Em33_me_yoko = 8;
    }
    if (Em33_me_yoko < -8) {
        Em33_me_yoko = -8;
    }
    Tmp_t = Em33_me_tate - Tmp_t;
    Tmp_y = Em33_me_yoko - Tmp_y;
    part_scroll_texcoords(pP_ptr, Tmp_y, Tmp_t, gEyeTexColumn);
}
/* Sets the weight of key Ofs of the part's pose and moves its vertices to match. */
void Set_sabun(ENEMY_WORK *pEm, u32 Parts, u32 Ofs, s16 Rate) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[Parts];

    pP_ptr->pSa_dat_head[Ofs + 3].weight = Rate;
    Sa_parts_allmv(pEm, pP_ptr);
}

void em33_update_camera_shake(ENEMY_WORK *pEm) {
    EM33_FREE *pFp = &pEm->Free.em33;

    if (pFp->Yure_time != 0) {
        G.Status_flg |= STATUS_CLAIRE >> pFp->Yure_type;
        if (--pFp->Yure_time == 0) {
            G.Status_flg &= ~STATUS_QUAKE_SMALL;
            G.Status_flg &= ~STATUS_QUAKE_BIG;
        }
    }
}
