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
#include "em3a.h"
#include "em_life.h"

void Em3a_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_select(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_fly(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_fly00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_fly20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_fly30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_escturn(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_wall(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_wall00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_wall10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_ikaku(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_walk2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_wallset(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_wallset00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_wallset10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Move_newfly(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_newfly10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Mv_newfly30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em3a_move_walk_to_player(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_dmg_fire200(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_fire00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em3a_Wing_dmg(ENEMY_WORK *pEm, EM3A_FREE *pFp);
void Em3a_Wing_cont(ENEMY_WORK *pEm, EM3A_FREE *pFp);
void Em3a_Wing_right_em3a(ENEMY_WORK *pEm, EM3A_FREE *pFp);

ObjMoveFunc Em3a_routine_0[] = {
    Em3a_Init,
    Em3a_Move,
    Em3a_Damage,
    Em3a_Die,
    Em3a_Scenario,
    NULL,
    NULL,
    Em3a_Dead,
};

ObjMoveFunc Em3a_move_tbl[] = {
    Em3a_Move_taiki,
    Em3a_Move_select,
    Em3a_Move_fly,
    Em3a_Move_atck,
    Em3a_Move_turn,
    Em3a_Move_walk,
    Em3a_Move_escturn,
    Em3a_Move_wall,
    Em3a_Move_ikaku,
    Em3a_Move_walk2,
    Em3a_Move_wallset,
    Em3a_Move_newfly,
    em3a_move_walk_to_player,
};

u8 atck_rnd00[] = {
    5, 4, 5, 4, 5, 4, 5, 4,
};

u8 atck_rnd01[] = {
    8, 4, 4, 4, 4, 4, 4, 4,
};

ObjMoveFunc move_fly_tbl[] = {
    Em3a_Mv_fly00,
    Em3a_Mv_fly10,
    Em3a_Mv_fly20,
    Em3a_Mv_fly30,
};

s16 fly_spd_tbl[] = {
    500, -140, 10, 0, 360, -340, 30, 0, 180, -320, 40, 0,
    10, -200, 40, 0,
};

s16 body_rot_tbl[] = {
    0, 0xC, 0x18, 0xC, 0, 0xFFF4, 0xFFE8, 0xFFF4,
};

ObjMoveFunc move_atck_tbl_em3a[] = {
    Em3a_Mv_atck00,
    Em3a_Mv_atck10,
    Em3a_Mv_atck20,
};

u8 atck_mset_tbl[] = {
    0xC, 9, 9, 0xC,
};

ObjMoveFunc move_wall_tbl_em3a[] = {
    Em3a_Mv_wall00,
    Em3a_Mv_wall10,
    Em3a_Mv_wall20,
};

s8 wall_time_tbl[] = {
    0, 15, 0, -15, 0, 15, 0, -15,
};

ObjMoveFunc move_wallset_tbl_em3a[] = {
    Em3a_Mv_wallset00,
    Em3a_Mv_wallset10,
    Em3a_Mv_wall20,
};

ObjMoveFunc move_newfly_tbl[] = {
    Em3a_Mv_fly00,
    Em3a_Mv_newfly10,
    Em3a_Mv_fly20,
    Em3a_Mv_newfly30,
};

ObjMoveFunc em3a_dmg_tbl[] = {
    Em3a_dmg_nml,
    Em3a_dmg_nml,
    Em3a_dmg_nml,
    Em3a_dmg_nml,
    Em3a_dmg_ftl,
    Em3a_dmg_ftl,
    Em3a_dmg_ftl,
    Em3a_dmg_ftl,
    Em3a_dmg_gnml,
    Em3a_dmg_fire,
    Em3a_dmg_H2SO4,
    Em3a_dmg_ftl,
    Em3a_dmg_nml,
    Em3a_dmg_spark,
    Em3a_dmg_combo,
    Em3a_dmg_fire2,
    Em3a_dmg_gnml,
    Em3a_dmg_combo,
    Em3a_dmg_gnml,
};

u8 dieblood_type_tbl_em3a[] = {
    0, 0, 0, 0, 1, 1, 1, 1, 3, 3, 9, 1, 1, 0xB, 0, 3,
    3, 0, 3, 0,
};

u8 dieblood_ofs_tbl[] = {
    0, 0xC, 0xC, 0xC, 0xC, 0xC, 0xC, 0xC, 0xC, 0, 0, 0, 0xC, 0, 0xC, 0,
    0xC, 0, 0, 0,
};

ObjMoveFunc dmg_ftl_tbl_em3a[] = {
    Em3a_dmg_ftl00,
    Em3a_Mv_fly10,
    Em3a_Mv_fly20,
    Em3a_Mv_fly30,
};

ObjMoveFunc dmg_fire_tbl[] = {
    Em3a_dmg_fire00,
    Em3a_dmg_fire10,
    Em3a_dmg_fire20,
    Em3a_dmg_fire30,
};

u32 wing_rgb_tbl[] = {
    0x1F1F1F, 0x2F2F2F, 0x3F3F3F,
};

ObjMoveFunc dmg_fire2_tbl[] = {
    Em3a_dmg_fire200,
    Em3a_dmg_fire10,
    Em3a_dmg_fire20,
    Em3a_dmg_fire30,
};

ObjMoveFunc em3a_die_tbl[] = {
    Em3a_Die_nml,
    Em3a_Die_nml,
    Em3a_Die_nml,
    Em3a_Die_nml,
    Em3a_Die_gnml,
    Em3a_Die_gnml,
    Em3a_Die_gnml,
    Em3a_Die_gnml,
    Em3a_Die_gnml,
    Em3a_Die_fire,
    Em3a_Die_H2SO4,
    Em3a_Die_nml,
    Em3a_Die_nml,
    Em3a_Die_spark,
    Em3a_Die_nml,
    Em3a_Die_fire,
    Em3a_Die_gnml,
    Em3a_Die_nml,
    Em3a_Die_gnml,
};

ObjMoveFunc die_nml_tbl_em3a[] = {
    Em3a_Die_nml00,
    Em3a_Die_nml10,
    Em3a_Die_nml20,
};

ObjMoveFunc die_fire_tbl[] = {
    Em3a_Die_fire00,
    Em3a_Die_nml10,
    Em3a_Die_nml20,
};

u8 dmg_parts_rnd[] = {
    8, 9, 8, 0xC,
};

void (*wing_move_tbl[])(ENEMY_WORK *, EM3A_FREE *) = {
    Em3a_Wing_dmg,
    Em3a_Wing_cont,
    Em3a_Wing_right_em3a,
};

EM3A_BLOOD_TBL blood_id_tbl_em3a[] = {
    { 0, 1, 0x18, 0x2000 },
    { 0, 1, 0x18, 0x2800 },
    { 0, 1, 0, 0x1800 },
    { 0x85, 4, 0, 0x1000 },
    { 0x85, 1, 0, 0x1000 },
    { 0x20, 0, 0, 0x2800 },
    { 0x21, 0, 0, 0x2000 },
    { 0x85, 4, 0, 0x1800 },
    { 0x84, 7, 8, 0x1000 },
    { 0x84, 7, 8, 0x1800 },
    { 0x86, 0, 0, 0x1000 },
    { 0x84, 4, 8, 0x2000 },
    { 0, 1, 8, 0x2800 },
    { 0x85, 1, 0, 0x1800 },
};

s16 fire_ofs_tbl[][4] = {
    { 3, 0, 0, 0 },
    { 3, -200, 0, -1400 },
    { 3, 400, 0, -800 },
    { 4, 0, 0, -500 },
    { 5, 0, 0, 0 },
    { 5, 200, 0, 1300 },
    { 5, -300, 0, 900 },
    { 6, 0, 0, 400 },
    { 3, -600, -200, -1300 },
    { 3, 500, -100, -1400 },
    { 5, 700, -300, 1500 },
    { 5, -400, -200, 1600 },
    { 0, 0, -300, 0 },
    { 0, 0, -290, 0 },
    { 0, -500, -300, 600 },
    { 0, -750, 50, -450 },
    { 0, -900, -50, 200 },
    { 0, -1000, 300, -700 },
};

/* The object's frame: its timers, its routine, the wings (Em3a_Wing), sparks (effect 6) from its parts while
   Biri_cnt runs after a spark hit, then its collision. */
void Em13a(ENEMY_WORK *pEm) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    u32 d0;

    if (G.Stop_flg & STOP_ENEMIES) {
        return;
    }
    if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
        pEm->Damage_cnt--;
    } else {
        pFp->Old_dmg = 0;
    }
    if (pFp->No_fire != 0) {
        pFp->No_fire--;
    }
    Em3a_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
    Em3a_Wing(pEm);
    if (pFp->Biri_cnt != 0) {
        d0 = Rnd() & 3;
        if (d0 != 0) {
            Set_blood_em3a(pEm, d0 - 1, 10);
        } else {
            Set_fire(pEm, 10, Rnd() & 3);
            Set_fire(pEm, 10, (Rnd() & 3) | 4);
        }
        pFp->Biri_cnt--;
    }
    pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
    pEm->Be_flg |= (pFp->Jump_flg != 0 || pFp->On_wall != 0) ? (EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH)
                                                             : (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE);
    Oba_ck_em(pEm);
    Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
}

void Em3a_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    s16 hp;
    PARTS_W *pP_ptr;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_3;
    for (i = 0; i < 12; i++) {
        pEm->Free.w[i] = 0;
    }
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    hp = (G.System_flg & SYS_EASY) ? 200 : 250;
    pEm->Life = hp;
    pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    pEm->D_life_u = pEm->D_life_c = pEm->D_life_d = hp / 3;
    Kage_work_set(&pEm->pKage_work, 0, 0x057807D0, 0, &pEm->M.t);
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->Neck_flg = NECK_OFF;
    pP_ptr = pEm->pSin_parts_ptr;
    pEm->Neck_no = 0;
    pP_ptr->Free.neck.Add_dir_y = 8;
    pP_ptr->Free.neck.L_rot_y = 0x100;
    pP_ptr->Free.neck.N_rot_y = 0;
    pP_ptr->Free.neck.N_rot_z = 0;
    pP_ptr->Free.neck.Add_dir_z = 0;
    pP_ptr->Free.neck.L_rot_z = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x320;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -0x320;
    pEm->Atd[0].At_d = 0x578;
    pEm->Atd[0].At_h = 0x3E8;
    pEm->Atd[0].W = 0x320;
    pEm->Atd[0].D = 0x578;
    pEm->Eff_at_r = 0x384;
    Set_schit(pEm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[13];
    for (i = 0; i < 4; i++) {
        pP_ptr->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
        pP_ptr++;
    }
    pEm->Free.em3a.Wing_flg = EM3A_WING_ON;
    pEm->Free.em3a.Esc_limit = 2;
    pEm->Free.em3a.Burn_cnt = 0x1E;
    if (pEm->Type & EM3A_TYPE_ON_WALL) {
        pEm->Routine_1 = 0xA;
        pEm->anim.w = 0x08000000;
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Free.em3a.On_wall = 1;
        pEm->Free.em3a.Jump_flg = 1;
        pEm->Sce_free0 = 0;
    } else {
        pEm->anim.w = 0;
        Joint_move(pEm, Kan, Seq, 0x100);
    }
    G.pPldamage_Em[0x2A] = Pldamage_Em23a;
}

void Em3a_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;

    Get_target_pl_em3a(pEm);
    if (pFp->No_catch != 0) {
        pFp->No_catch--;
    }
    Em3a_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
    pFp->Spdx_stk = pEm->Spd.v.x;
    pFp->Spdy_stk = pEm->Spd.v.y;
    pFp->Spdz_stk = pEm->Spd.v.z;
    if (G.Room_enemy_flg & EM3A_ROOM_HOLDING) {
        pFp->No_catch = 60;
    }
}

/* Waits 30 to 61 frames, or 20 after a hit on the floor (short_wait), then picks its next move (Em3a_Move_select). */
void Em3a_Move_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        if (pEm->Free.em3a.short_wait == 0) {
            pEm->Timer0 = (Rnd() & 0x1F) + 30;
        } else {
            pEm->Timer0 = 20;
        }
        pEm->Free.em3a.short_wait = 0;
        pEm->anim.w = 0xF00;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    if (--pEm->Timer0 == 0) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

void Em3a_Move_select(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    s32 dist;

    if (pEm->Free.em3a.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    if (dist > 10000) {
        pFp->Fly_type = 0;
        pEm->Routine_1 = atck_rnd00[Rnd() & 7];
        if (!(pFp->Wing_flg & EM3A_WING_ON)) {
            pEm->Routine_1 = 9;
        }
        pFp->Atck_ok = 1;
        pFp->Catch_ok = 0;
    } else if (dist > 6000 || pFp->No_catch != 0) {
        pFp->Fly_type = 1;
        pEm->Routine_1 = atck_rnd00[Rnd() & 7];
        if (!(pFp->Wing_flg & EM3A_WING_ON)) {
            pEm->Routine_1 = 9;
        }
        pFp->Atck_ok = 1;
        pFp->Catch_ok = 0;
    } else {
        pEm->Free.em3a.Fly_type = 2;
        pEm->Routine_1 = 4;
        if (pFp->Wing_flg & EM3A_WING_ON) {
            pEm->Routine_1 = atck_rnd01[Rnd() & 7];
        }
        pFp->Atck_ok = 0;
        pFp->Catch_ok = 1;
    }
    *(s16 *)&pEm->Routine_2 = 0;
    pEm->Cdir.x = 0;
    Ck_esc_set(pEm);
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* Sends an enemy that Esc_dmg_ck has marked (Dmg_set) away from its target (Em3a_Move_escturn), while it still has
   wings. One with EM3A_TYPE_STAYS_WHEN_HURT stays. */
void Ck_esc_set(ENEMY_WORK *pEm) {
    if (!(pEm->Type & EM3A_TYPE_STAYS_WHEN_HURT) && pEm->Free.em3a.Dmg_set != 0 &&
        (pEm->Free.em3a.Wing_flg & EM3A_WING_ON)) {
        *(s32 *)&pEm->Routine_0 = 0x1060000;
    }
}

void Em3a_Move_fly(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_fly_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

/* Takes off: notes where it starts, rises until it is as fast as Fly_type's row of fly_spd_tbl asks, then goes
   forward at that row's speed. */
void Em3a_Mv_fly00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 i;
    u8 n;

    n = pEm->Free.em3a.Fly_type;
    i = n << 2;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Spd.v.y = -20;
        pEm->Spd.v.x = 0;
        pEm->Spd.v.z = 0;
        pEm->Timer0 = fly_spd_tbl[i + 2];
        pEm->Free.em3a.takeoff_x = pEm->M.t.x;
        pEm->Free.em3a.takeoff_z = pEm->M.t.z;
        pEm->anim.w = 0x1000700;
        pEm->Cdir.x = 0;
        pEm->Free.em3a.Jump_flg = 1;
        pEm->Timer3 = 0;
        Set_under_smoke(pEm);
    }
    pEm->Spd.v.y -= 20;
    pEm->M.t.y += -54 + (pEm->Spd.v.y >> 4);
    if (pEm->Spd.v.y < fly_spd_tbl[i + 1]) {
        pEm->Spd.v.x = fly_spd_tbl[n * 4];
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->anim.w = 0x4000700;
    }
}

void Set_under_smoke(ENEMY_WORK *pEm) {
    Set_fire(pEm, 0x86, 1);
    Set_fire(pEm, 0x86, 8);
    Set_fire(pEm, 0x86, 3);
    Set_fire(pEm, 0x86, 10);
    Set_fire(pEm, 0x86, 6);
    Set_fire(pEm, 0x86, 7);
}

void Em3a_Mv_fly10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;

    if (pEm->Free.em3a.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Timer3 == 0 && pEm->Free.em3a.Atck_ok != 0) {
        pEm->Cdir.y += Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 4);
        if ((pEm->Timer3 = Bodyatck_ck(pEm)) != 0) {
            pEm->Cdir.y += (Rnd() & 1) ? 0x80 : -0x80;
        }
    }
    pEm->Spd.v.y += pEm->Timer0;
    Add_speedXYZ(pEm, 0, 0);
    if (pEm->Spd.v.y >= 0 && pEm->M.t.y + 0x30F >= pEm->Ground) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        return;
    }
    if (abs_s32(pEm->Spd.v.y) < pEm->Timer0 * 2) {
        if (pEm->Free.em3a.Wall_ok != 0 && (pEm->Sca_info.w & SCA_HIT_WALL)) {
            pEm->Routine_1 = 7;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        if (pEm->Free.em3a.Catch_ok != 0 && Touch_ck_main(pEm, 0, 0x73A, 0x180) != 0) {
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pTg->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Routine_1 = 3;
            *(s16 *)&pEm->Routine_2 = 0;
        }
    }
}

/* Touches down with one short bounce, slowing, then stands (Em3a_Mv_fly30). */
void Em3a_Mv_fly20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x700;
        pEm->M.t.y = pEm->Ground;
        Set_under_smoke(pEm);
        pEm->Spd.v.y = -80;
        Snd_se_enem(7, pEm);
    }
    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd.v.x -= 10;
    if (pEm->Spd.v.x <= 10) {
        pEm->Spd.v.x = 5;
    }
    pEm->Spd.v.y += 30;
    if (pEm->Spd.v.y > 0) {
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
            *(s16 *)&pEm->Routine_2 = 0x300;
            pEm->Free.em3a.Jump_flg = 0;
            Snd_se_enem(7, pEm);
        }
    }
}

/* Stands 15 to 30 frames after landing, then picks its next move (1), or crawls (9) when the player is dead. */
void Em3a_Mv_fly30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Timer0 = (Rnd() & 0xF) + 15;
    }
    if (--pEm->Timer0 == 0) {
        *(s32 *)&pEm->Routine_0 = 0x1010000;
        if (G.Player.Life < 0) {
            *(s32 *)&pEm->Routine_0 = 0x1090000;
        }
    }
    Ck_esc_set(pEm);
}

/* Routine_1 3, the player seized: runs move_atck_tbl_em3a by Routine_2. */
void Em3a_Move_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_atck_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
}

/* Seizes the player: puts them into routine 5 with this enemy's animations, and sets the speed that brings it to
   them in 26 frames. */
void Em3a_Mv_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    s32 dist;
    s32 limit;

    *(s16 *)&pEm->Routine_2 = 0x100;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    pPl->pEnemy_ptr = pEm;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    *(s32 *)&pPl->Routine_0 = 0x05000000;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pPl->Damage_cnt |= DAMAGE_NO_HIT;
    pEm->anim.w = 0x09000F00;
    if (pEm->Free.em3a.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    limit = Cdir_ck(pEm, (ENEMY_WORK *)&G.Player) ? 500 : 1000;
    pEm->Cdir.x = 0;
    pEm->Free.em3a.near_hops = 0;
    pEm->Spd.v.x = (dist - limit) / 26;
}

/* Holds the player and hurts them (Pl_life_down 3) every fourth frame, seven times at most. 20 presses of the
   buttons or the stick free them sooner. */
void Em3a_Mv_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    if (pEm->Routine_3 == 0) {
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Routine_3 = 1;
            pEm->Timer0 = 0x14;
            pEm->Timer3 = 0x14;
            pEm->Timer2 = 0;
            pEm->anim.w = 0x0A000000;
            Joint_move(pEm, Kan, Seq, 0x100);
            G.Player.Routine_2 = 1;
        }
        Add_speedXZ(pEm, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x18);
        if (!(pEm->Free.em3a.Wing_flg & EM3A_WING_ON)) {
            pEm->M.t.y -= 0x37;
        }
    } else {
        pEm->Timer0 -= Gacha_ch();
        if (pEm->Timer0 <= 0 || pEm->Timer3 <= 0) {
            *(s16 *)&pEm->Routine_2 = 0x200;
            G.Player.Routine_1 = 3;
            return;
        }
        if (!(Rnd() & 7)) {
            Set_blood_em3a(pEm, atck_mset_tbl[Rnd() & 3], 2);
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        Em_seq_sound(pEm);
        pEm->M.t.y += (pEm->Timer2++ & 2) ? 0x20 : -0x20;
        if (!(pEm->Timer2 & 3)) {
            pEm->Timer3 -= 3;
            if (Pl_life_down(3, 0) == PL_LIFE_DEAD) {
                Em3a_Pl_to_die(0);
                *(s16 *)&pEm->Routine_2 = 0x200;
            }
        }
    }
}

/* Lets go: falls back, turning, and lands. It cannot seize again (No_catch) for 120 frames, or for 60 without its
   wings. */
void Em3a_Mv_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Spd.v.x = -100;
        pEm->Spd.v.y = 40;
        pEm->Routine_3 = 1;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Timer0 = pEm->Cdir.y;
        Rnd();
        pEm->Timer2 = -0x80;
        pEm->anim.w = 0x04000F00;
        /* fallthrough */
    case 1:
        if (pEm->Spd.v.y < 500) {
            pEm->Spd.v.y += 40;
        }
        pEm->Cdir.y += pEm->Timer2;
        Add_speedXYZ(pEm, pEm->Timer0 - pEm->Cdir.y, 0);
        if (pEm->Spd.v.y >= 0 && pEm->M.t.y + 0x30F >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
            pEm->Free.em3a.Jump_flg = 0;
            pEm->Be_flg &= ~EM_BE_THROUGH_CHARACTERS;
            Snd_se_enem(7, pEm);
            G.Room_enemy_flg &= ~EM3A_ROOM_HOLDING;
            if (pEm->Free.em3a.Wing_flg & EM3A_WING_ON) {
                pEm->Routine_1 = 1;
                pEm->Free.em3a.No_catch = 120;
                *(s16 *)&pEm->Routine_2 = 0;
                pEm->anim.w = 0x04000000;
            } else {
                pEm->Routine_3 = 2;
                pEm->Timer0 = 30;
                pEm->anim.w = 0;
            }
        }
        break;
    case 2:
        if (--pEm->Timer0 == 0) {
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em3a.No_catch = 60;
        }
        break;
    default:
        return;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
}

void Em3a_Move_turn(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s16 dir;

    if (pEm->Free.em3a.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    dir = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x30);
    if (pTg->Life < 0) {
        dir = -dir;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Free.em3a.Turn_rate = dir;
        pEm->Timer1 = 0x3C;
        pEm->Cdir.x = 0;
        /* fallthrough */
    case 1:
        pEm->Routine_2 = 2;
        pEm->Timer0 = (Rnd() & 0xF) + 0xF;
        pEm->anim.w = 0x03000F00;
        /* fallthrough */
    case 2:
        pEm->Cdir.y += pEm->Free.em3a.Turn_rate;
        pEm->Cdir.x = body_rot_tbl[pEm->Timer0 & 7];
        pEm->Timer0--;
        if (pEm->Timer0 == 0) {
            pEm->Routine_2 = 3;
        }
        break;
    case 3:
        pEm->Routine_2 = 4;
        pEm->anim.w = 0xF00;
        pEm->Timer0 = (Rnd() & 0xF) + 0xF;
        pEm->Cdir.x = 0;
        /* fallthrough */
    case 4:
        pEm->Timer0--;
        if (pEm->Timer0 == 0) {
            pEm->Routine_2 = 1;
        }
        break;
    }
    pEm->Timer1--;
    if (pEm->Timer1 == 0 || dir == 0) {
        pEm->Routine_1 = (!(pEm->Free.em3a.Wing_flg & EM3A_WING_ON) || G.Player.Life < 0) ? 9 : 11;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    if (!(pEm->Free.em3a.Wing_flg & EM3A_WING_ON) && pEm->Free.em3a.No_catch == 0
        && Touch_ck_main(pEm, 0, 0x73A, 0x180) != 0) {
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pTg->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Routine_1 = 3;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Ck_esc_set(pEm);
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

void em3a_walk_step(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *player = (ENEMY_WORK *)&G.Player;
    EM3A_FREE *pFp = &pEm->Free.em3a;
    s16 turn;
    s32 y;
    s32 sum;
    u32 speed;

    Root_ck(pEm, &player->M.t, 0, 0);
    turn = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, pFp->Turn_rate);
    y = pEm->Cdir.y;
    if (player->Life >= 0) {
        sum = y + turn;
    } else {
        sum = y - turn;
    }
    pEm->Cdir.y = sum;
    pEm->Cdir.x = body_rot_tbl[(pEm->Timer0 & 0xE) / 2];
    speed = 0x4B;
    if (pFp->Wing_flg & EM3A_WING_ON) {
        speed = 0x32;
    }
    pEm->Spd.v.x = speed;
    if (!(*pEm->pNow_seq & EM3A_SEQ_FULL_SPEED)) {
        pEm->Spd.v.x = speed >> 1;
    }
    Add_speedXZ(pEm, 0);
}

void Em3a_Move_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    s32 dist;
    // never set: the game tests it all the same
    s16 dir;

    if (pEm->Free.em3a.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x2000F00;
        pEm->Spd.v.x = 50;
        pEm->Timer0 = (dist >> 1) / 50;
        pFp->Turn_rate = 16;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        pEm->Cdir.x = 0;
    }
    em3a_walk_step(pEm, Kan, Seq);
    if (--pEm->Timer0 == 0 || dir == 0) {
        pEm->Routine_1 = 11;
        switch (pFp->Fly_type) {
        case 0:
            if (dist > 10000) {
                pEm->Routine_1 = 1;
            }
            break;
        case 1:
            if (dist > 6000) {
                pEm->Routine_1 = 1;
            } else {
                pFp->Atck_ok = 0;
                pFp->Catch_ok = 1;
            }
            break;
        }
        pFp->Fly_type++;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Ck_esc_set(pEm);
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

/* Move: turn away: to the quarter turn nearest the way from the target, 48 a frame, then a flight that may
   end on a wall (Wall_ok) */
void Em3a_Move_escturn(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s16 a;

    if (pEm->Free.em3a.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Cdir.y &= 0xFFF;
        a = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z) + 0x800;
        pEm->Timer0 = (a & 0xC00) + ((a & 0x200) << 1);
        pEm->Timer1 = abs_s32(pEm->Cdir.y - pEm->Timer0);
        pEm->Timer2 = pEm->Cdir.y < pEm->Timer0 ? 0x30 : -0x30;
        if (pEm->Timer1 & 0x800) {
            pEm->Timer1 = 0xFFF - pEm->Timer1;
            pEm->Timer2 = -pEm->Timer2;
        }
        pEm->Timer3 = 0;
        pEm->anim.w = 0x3000F00;
    }
    pEm->Cdir.y += pEm->Timer2;
    pEm->Cdir.x = body_rot_tbl[pEm->Timer3++ & 7];
    if ((pEm->Timer1 -= 0x30) <= 0) {
        pEm->Free.em3a.Wall_ok = 1;
        pEm->Routine_1 = 11;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Free.em3a.Fly_type = 1;
        pEm->Cdir.y = pEm->Timer0;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
}

void Em3a_Move_wall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_wall_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
}

/* Climbs onto the wall it flew against: plays animation 5 out, then lies flat on it with the hit box for walls. */
void Em3a_Mv_wall00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x5000F00;
        Set_schit(pEm, 1);
        pEm->Free.em3a.On_wall = 1;
        pEm->Cdir.x = 0;
    }
    if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Be_flg |= EM_BE_NOT_PUSHED;
        Set_schit(pEm, 1);
        pEm->Spd.v.x = 0x30F;
        Add_speedXZ(pEm, 0);
        pEm->anim.w = 0x8000000;
        pEm->Cdir.z -= 0x400;
        Joint_move(pEm, Kan, Seq, 0x100);
    }
}

/* Clings to the wall for 135 to 165 frames or until it is hit, then drops (Em3a_Mv_wall20). */
void Em3a_Mv_wall10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Timer0 = wall_time_tbl[Rnd() & 7] + 150;
        pEm->Free.em3a.Dmg_set = 0;
    }
    if (--pEm->Timer0 == 0 || pEm->Free.em3a.Dmg_set != 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* Drops off the wall, turning upright as it falls. On the floor it waits (Em3a_Move_taiki), or for a damage goes on
   to step 2. */
void Em3a_Mv_wall20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 d0;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Spd.v.x = -70;
        pEm->Spd.v.y = 0;
        pEm->Timer0 = pEm->Cdir.y;
        pEm->Timer2 = (Rnd() & 1) ? 0x40 : -0x40;
        pEm->anim.w = 0x4000F00;
    }
    if (pEm->Cdir.z < 0) {
        pEm->Cdir.z += 0x80;
    } else {
        pEm->Cdir.z = 0;
        pEm->Free.em3a.On_wall = 0;
    }
    pEm->Cdir.y += pEm->Timer2;
    if (pEm->Spd.v.y < 500) {
        pEm->Spd.v.y += 10;
    }
    d0 = pEm->Cdir.z;
    pEm->Cdir.z = 0;
    Add_speedXYZ(pEm, pEm->Timer0 - pEm->Cdir.y, 0);
    pEm->Cdir.z = d0;
    if (pEm->M.t.y + 783 >= pEm->Ground) {
        pEm->M.t.y = pEm->Ground - 783;
        pEm->Free.em3a.Jump_flg = 0;
        Snd_se_enem(7, pEm);
        if (pEm->Cdir.z >= 0) {
            if (pEm->Routine_0 == 1) {
                pEm->Routine_1 = 0;
                *(s16 *)&pEm->Routine_2 = 0;
            } else {
                *(s16 *)&pEm->Routine_2 = 0x200;
            }
            pEm->Be_flg &= ~EM_BE_NOT_PUSHED;
            Set_schit(pEm, 0);
            pEm->Free.em3a.Wall_ok = 0;
            pEm->Free.em3a.Dmg_set = 0;
            pEm->anim.w = 0xF00;
            pEm->M.t.y = pEm->Ground;
        }
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

/* Rises 783 above the floor and bobs up and down there for 90 frames, stirring up smoke, then comes down and picks
   its next move (1). */
void Em3a_Move_ikaku(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Sv;
    SVECTOR Sv2;
    MATRIX M; // never used

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer1 = 6;
        pEm->Timer2 = 0xF;
        pEm->Routine_2 = 1;
        pEm->Spd.v.y = 0;
        pEm->Free.em3a.Jump_flg = 1;
        pEm->Timer3 = -8;
        pEm->anim.w = 0x04000F00;
        pEm->Cdir.x = 0;
        Set_under_smoke(pEm);
        /* fallthrough */
    case 1:
        if (pEm->Routine_3 == 0) {
            pEm->M.t.y -= 0x6F;
            if (pEm->M.t.y <= pEm->Ground - 0x30F) {
                pEm->Routine_3 = 1;
            }
        } else {
            pEm->M.t.y += pEm->Timer3;
            if (pEm->Timer2 == 0xF || pEm->Timer2 == 7) {
                Snd_se_enem(5, pEm);
            }
            pEm->Timer2--;
            if (pEm->Timer2 == 0) {
                pEm->Timer2 = 0xF;
                pEm->Timer3 *= -1;
                if (--pEm->Timer1 == 0) {
                    pEm->Routine_2 = 2;
                    pEm->anim.w = 0xF00;
                }
            }
        }
        Joint_move(pEm, Kan, Seq, 0x100);
        if (pEm->Timer1 < 6) {
            Sv.x = pEm->M.t.x;
            Sv.y = pEm->M.t.y;
            Sv.z = pEm->M.t.z;
            Sv2.x = 0x400 - Rnd() * 0x10;
            Sv2.y = pEm->Ground - 50 - (Rnd() & 0x1F) * 8;
            Sv2.z = Rnd() * 0x10 - 0x600;
            Set_smoke(pEm, 5, &Sv, &Sv2);
        }
        return;
    case 2:
        if (pEm->M.t.y < pEm->Ground) {
            pEm->M.t.y += 0x6F;
        }
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Free.em3a.Jump_flg = 0;
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->M.t.y = pEm->Ground;
        }
        break;
    }
}

/* Crawls to the player with short stops and seizes them when it touches them, if no other holds them
   (EM3A_ROOM_HOLDING). In the end it turns (4). */
void Em3a_Move_walk2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    s32 dist;
    s16 dir;

    if (pFp->Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, pFp->Turn_rate);
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x03000F00;
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 0x4B;
        pEm->Timer0 = dist / 75;
        pEm->Timer1 = (Rnd() & 0xF) + 0x1F;
        pFp->Turn_rate = 0x18;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        pEm->Cdir.x = 0;
        /* fallthrough */
    case 1:
        Root_ck(pEm, &pTg->M.t, 0, 0);
        pEm->Cdir.y += dir;
        pEm->Cdir.x = body_rot_tbl[(pEm->Timer0 & 0xE) / 2];
        pEm->Spd.v.x = 0x4B;
        if (!(*pEm->pNow_seq & EM3A_SEQ_FULL_SPEED)) {
            pEm->Spd.v.x = 0x25;
        }
        Add_speedXZ(pEm, 0);
        pEm->Timer1--;
        if (pEm->Timer1 == 0) {
            *(s16 *)&pEm->Routine_2 = 0x200;
            pEm->Timer1 = (Rnd() & 0x1F) + 0xF;
            pEm->Cdir.x = 0;
            pEm->anim.w = 0xF00;
        }
        pEm->Timer0--;
        if (pEm->Timer0 == 0) {
            pEm->Routine_1 = 4;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        break;
    case 2:
        pEm->Timer1--;
        if (pEm->Timer1 == 0 || dist < 0xBB8) {
            *(s16 *)&pEm->Routine_2 = 0x100;
            pEm->Timer1 = (Rnd() & 0x1F) + 0xF;
            pEm->anim.w = 0x03000F00;
        }
        break;
    }
    if (pFp->No_catch == 0) {
        if (!(G.Room_enemy_flg & EM3A_ROOM_HOLDING)) {
            if (Touch_ck_main(pEm, 0, 0x73A, 0x180) != 0) {
                pEm->Damage_cnt |= DAMAGE_NO_HIT;
                pTg->Damage_cnt |= DAMAGE_NO_HIT;
                pEm->Routine_1 = 3;
                *(s16 *)&pEm->Routine_2 = 0;
                G.Room_enemy_flg |= EM3A_ROOM_HOLDING;
            }
        }
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

/* Routine_1 0xA, for one that starts on a wall (EM3A_TYPE_ON_WALL): runs move_wallset_tbl_em3a by Routine_2. */
void Em3a_Move_wallset(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_wallset_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
}

void Em3a_Mv_wallset00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s16 *)&pEm->Routine_2 = 0x100;
    pEm->Cdir.x = 0;
    pEm->Be_flg |= EM_BE_NOT_PUSHED;
    Set_schit(pEm, 1);
    pEm->Spd.v.x = 0x30F;
    pEm->Spd.v.z = 0;
    Add_speedXZ(pEm, 0);
    pEm->Cdir.z = -0x400;
    pEm->anim.w = 0x8000000;
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* Clings to the wall until the script sets Sce_free0 or it is hit, then drops (Em3a_Mv_wall20). */
void Em3a_Mv_wallset10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Free.em3a.Dmg_set = 0;
    }
    if (pEm->Sce_free0 != 0 || pEm->Free.em3a.Dmg_set != 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* Routine_1 0xB, the hop: runs move_newfly_tbl by Routine_2. */
void Em3a_Move_newfly(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_newfly_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x200);
    Em_seq_sound(pEm);
}

/* The hop's flight: Em3a_Mv_fly10, but from half its height down it brakes and sinks slowly to the floor. */
void Em3a_Mv_newfly10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;

    if (pEm->Free.em3a.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Timer3 == 0 && pEm->Free.em3a.Atck_ok != 0) {
        pEm->Cdir.y += Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 4);
        if ((pEm->Timer3 = Bodyatck_ck(pEm)) != 0) {
            pEm->Cdir.y += (Rnd() & 1) ? 0x80 : -0x80;
        }
    }
    pEm->Spd.v.y += pEm->Timer0;
    Add_speedXYZ(pEm, 0, 0);
    switch (pEm->Routine_3) {
    case 0:
        if (pEm->Spd.v.y >= 0) {
            pEm->Routine_3 = 1;
            pEm->Free.em3a.Em_keep = (pEm->M.t.y - pEm->Ground) >> 1;
        }
        break;
    case 1:
        if (pEm->M.t.y >= pEm->Free.em3a.Em_keep) {
            pEm->Routine_3 = 2;
            pEm->Timer0 = -pEm->Timer0;
        }
        break;
    case 2:
        if (pEm->M.t.y + 0xC3 < pEm->Ground) {
            if (pEm->Spd.v.y <= pEm->Timer0) {
                pEm->Routine_3 = 3;
                pEm->Spd.v.y = abs_s32(pEm->Timer0);
                pEm->Timer0 = 0;
            }
            break;
        }
        *(s16 *)&pEm->Routine_2 = 0x200;
        return;
    case 3:
        if (pEm->M.t.y + 0xC3 >= pEm->Ground) {
            *(s16 *)&pEm->Routine_2 = 0x200;
            return;
        }
        break;
    }
    if (abs_s32(pEm->Spd.v.y) < pEm->Timer0 * 2 && pEm->Routine_3 < 2) {
        if (pEm->Free.em3a.Wall_ok != 0 && (pEm->Sca_info.w & SCA_HIT_WALL)) {
            pEm->Routine_1 = 7;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        if (pEm->Free.em3a.Catch_ok != 0 && Touch_ck_main(pEm, 0, 0x73A, 0x180) != 0) {
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pTg->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Routine_1 = 3;
            *(s16 *)&pEm->Routine_2 = 0;
        }
    }
}

/* Hop skitter: runs on for up to 15 frames after landing, then waits; the third landing in a row within
   800 of where it took off sends it walking to the player instead (move 12) */
void Em3a_Mv_newfly30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = 15;
        pEm->anim.w = 0x3000700;
        pEm->Spd.v.z = 0;
        if (abs_s32(pEm->M.t.x - pEm->Free.em3a.takeoff_x) < 800 &&
            abs_s32(pEm->M.t.z - pEm->Free.em3a.takeoff_z) < 800) {
            if ((u8)++pEm->Free.em3a.near_hops >= 3) {
                *(s32 *)&pEm->Routine_0 = 0x10C0000;
                return;
            }
        } else {
            pEm->Free.em3a.near_hops = 0;
        }
    case 1:
        pEm->Spd.v.x = 75;
        if (!(*pEm->pNow_seq & EM3A_SEQ_FULL_SPEED)) {
            pEm->Spd.v.x = 37;
        }
        Add_speedXZ(pEm, 0);
        if (--pEm->Timer0 == 0 || (pEm->Sca_info.w & SCA_HIT_WALL)) {
            pEm->Routine_3 = 2;
            pEm->anim.w = 0x700;
            pEm->Timer0 = (Rnd() & 0xF) + 15;
        }
        Em_seq_sound(pEm);
        break;
    case 2:
        if (--pEm->Timer0 == 0) {
            *(s32 *)&pEm->Routine_0 = 0x1010000;
            if (G.Player.Life < 0) {
                *(s32 *)&pEm->Routine_0 = 0x1090000;
            }
        }
        break;
    }
    Ck_esc_set(pEm);
}

void em3a_move_walk_to_player(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    s32 dist;

    if (pEm->Free.em3a.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 50;
        pEm->Timer0 = 450;
        pEm->anim.w = 0x2000F00;
        pFp->Turn_rate = 16;
        pEm->Spd.v.z = 0;
        pEm->Spd.v.y = 0;
        pEm->Cdir.x = 0;
        pFp->near_hops = 0;
    }
    em3a_walk_step(pEm, Kan, Seq);
    if (--pEm->Timer0 == 0 || dist < 1700) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Ck_esc_set(pEm);
    Joint_move(pEm, Kan, Seq, 0x100);
    Em_seq_sound(pEm);
}

void Em3a_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Cdir.x = 0;
    em3a_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

/* A hit that does not stop it: blood or an effect by weapon, a cry, then the move it was in goes on with the speed
   it had. */
void Em3a_dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    u8 kind = dieblood_ofs_tbl[pEm->Routine_1 - 1];

    if (kind != 0 && pFp->On_wall == 0) {
        Set_fire(pEm, dieblood_type_tbl_em3a[pEm->Routine_1 - 1], kind);
    } else {
        Set_blood_em3a(pEm, 0, dieblood_type_tbl_em3a[pEm->Routine_1 - 1]);
    }
    if (pFp->No_snd == 0) {
        Snd_se_enem(3, pEm);
    }
    pFp->No_snd = 0;
    Esc_dmg_ck(pEm);
    pEm->Free.em3a.Old_dmg = pEm->Routine_1;
    *(s32 *)&pEm->Routine_0 = (pFp->Rno1_stk << 16) + (pFp->Rno2_stk << 8) + pFp->Rno3_stk + 0x1000000;
    pEm->Spd.v.x = pFp->Spdx_stk;
    pEm->Spd.v.y = pFp->Spdy_stk;
    pEm->Spd.v.z = pFp->Spdz_stk;
    Em3a_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
    pFp->Spdx_stk = pEm->Spd.v.x;
    pFp->Spdy_stk = pEm->Spd.v.y;
    pFp->Spdz_stk = pEm->Spd.v.z;
}

/* Marks it to flee (Dmg_set): at any hit on a wall, else once when its life falls under two thirds and once under
   one third. */
void Esc_dmg_ck(ENEMY_WORK *pEm) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    u32 max;

    if (pFp->On_wall != 0) {
        pFp->Dmg_set = 1;
    }
    max = (G.System_flg & SYS_EASY) ? 200 : 250;
    if (pFp->Esc_limit != 0 && pFp->Dmg_set == 0 && (pFp->Wing_flg & EM3A_WING_ON) &&
        pEm->Life < pFp->Esc_limit * max / 3) {
        pFp->Dmg_set = 1;
        pFp->Esc_limit--;
    }
}

/* A hit that knocks it down, by the magnums, the shotguns and the bow gun: runs dmg_ftl_tbl_em3a by Routine_2. */
void Em3a_dmg_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;

    dmg_ftl_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
    if (pEm->Routine_2 != 0) {
        Joint_move(pEm, Kan, Seq, 0x100);
    }
    pFp->Spdx_stk = pEm->Spd.v.x;
    pFp->Spdy_stk = pEm->Spd.v.y;
    pFp->Spdz_stk = pEm->Spd.v.z;
}

/* On the floor it flutters and waits, on a wall it takes the hit as Em3a_dmg_nml, in the air it is knocked down
   (Dmg_ftl00_0). */
void Em3a_dmg_ftl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;

    Snd_se_enem(3, pEm);
    pFp->near_hops = 0;
    if (pEm->Free.em3a.Jump_flg == 0) {
        pEm->Free.em3a.Wroutine_0 = 0;
        pEm->Free.em3a.Wroutine_1 = 0;
        pEm->anim.w = 0x3000000;
        pEm->Free.em3a.Wing_flg |= EM3A_WING_MOVING;
        Joint_move(pEm, Kan, Seq, 0x100);
        *(s32 *)&pEm->Routine_0 = 0x1000000;
        pFp->short_wait = 1;
        pFp->No_catch = 0;
        pFp->Rno1_stk = pEm->Routine_1;
        pFp->Rno2_stk = pEm->Routine_2;
        pFp->Rno3_stk = pEm->Routine_3;
        return;
    }
    if (pEm->Free.em3a.On_wall != 0) {
        Em3a_dmg_nml(pEm, Kan, Seq);
        return;
    }
    pEm->Routine_2 = 1;
    if (pEm->Free.em3a.No_snd == 0) {
        Snd_se_enem(3, pEm);
    }
    pEm->Free.em3a.No_snd = 0;
    Set_blood_em3a(pEm, 0, dieblood_type_tbl_em3a[pEm->Routine_1 - 1]);
    Dmg_ftl00_0(pEm, Kan, Seq);
}

/* Knocked out of the air: loses its forward speed and starts to fall, turned a little away from its target, and can
   neither seize nor cling. */
void Dmg_ftl00_0(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    EM3A_FREE *pFp;

    if (pEm->Free.em3a.Target_pl != 0) {
        pTg = G.pEnemy[1];
        pFp = &pEm->Free.em3a;
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
        pFp = &pEm->Free.em3a;
    }
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = pFp->Spdy_stk;
    pEm->Spd.v.z = pFp->Spdz_stk;
    if (pEm->Spd.v.y < 0) {
        pEm->Spd.v.y = 40;
    }
    pEm->Timer0 = 40;
    Goto00(pEm, pTg->M.t.x, pTg->M.t.z, -0x100);
    pFp->Atck_ok = 0;
    pFp->Catch_ok = 0;
    pFp->Wall_ok = 0;
    Esc_dmg_ck(pEm);
    pEm->Free.em3a.Old_dmg = pEm->Routine_1;
    if ((u8)(pEm->anim.w >> 24) != 4) {
        pEm->anim.w = 0x4000F00;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Free.em3a.No_snd = 0;
}

/* A hit of the sub machine gun or the Gatling gun: one more spray of blood, then Em3a_dmg_nml. */
void Em3a_dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Set_blood_em3a(pEm, (Rnd() + 1) & 1, 0);
    Em3a_dmg_nml(pEm, Kan, Seq);
}

void Em3a_dmg_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Set_blood_em3a(pEm, 0, 7);
        Em3a_dmg_ftl00(pEm, Kan, Seq);
        return;
    }
    dmg_ftl_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* A hit of the flame rounds (0xA): runs dmg_fire_tbl by Routine_2. */
void Em3a_dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    dmg_fire_tbl[pEm->Routine_2](pEm, Kan, Seq);
    if (pEm->Routine_2 != 3) {
        Joint_move(pEm, Kan, Seq, 0x100);
    }
    pEm->Free.em3a.Spdx_stk = pEm->Spd.v.x;
    pEm->Free.em3a.Spdy_stk = pEm->Spd.v.y;
    pEm->Free.em3a.Spdz_stk = pEm->Spd.v.z;
}

/* Takes 15 of the 30 in Burn_cnt, what its wings can stand, then burns by where it is: in the air, on the floor or
   on a wall. Without wings it goes on as Em3a_dmg_ftl. */
void Em3a_dmg_fire00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    Snd_se_enem(3, pEm);
    pEm->Free.em3a.Old_dmg = pEm->Routine_1;
    if (!(pEm->Free.em3a.Wing_flg & EM3A_WING_ON)) {
        pEm->Routine_1 = 7;
        Set_blood_em3a(pEm, 0, 3);
        return;
    }
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    if ((pEm->Free.em3a.Burn_cnt -= 15) < 0) {
        pEm->Free.em3a.Burn_cnt = 0;
    }
    if (pEm->Free.em3a.Burn_cnt == 0) {
        for (i = 3; i < 7; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = wing_rgb_tbl[(pEm->Free.em3a.Burn_cnt / 10)];
        }
    }
    if (pEm->Free.em3a.Jump_flg == 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    } else if (pEm->Free.em3a.On_wall != 0) {
        *(s16 *)&pEm->Routine_2 = 0x300;
    } else {
        *(s16 *)&pEm->Routine_2 = 0x100;
        Dmg_ftl00_0(pEm, Kan, Seq);
    }
}

/* Em3a_Mv_fly10 with fire on it. */
void Em3a_dmg_fire10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em3a_Mv_fly10(pEm, Kan, Seq);
    Set_fire(pEm, 3, Rnd() & 7);
}

/* Burn wings off: with Burn_cnt out, the wings (parts 3-6) shrink from 0xFFF to 0x400 and take the models
   and the color of parts 13-16. */
void Em3a_dmg_fire20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM3A_FREE *pFp = &pEm->Free.em3a;
    PARTS_W *pP_ptr;
    PARTS_W *pQ_ptr;
    u32 i;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0;
        pEm->M.t.y = pEm->Ground;
        pFp->Wroutine_0 = 1;
        pFp->Wroutine_1 = 0;
        pFp->Wing_flg |= EM3A_WING_MOVING;
        if (pFp->Burn_cnt == 0) {
            for (i = 3; i < 7; i++) {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Size.x = pP_ptr->Size.y = pP_ptr->Size.z = 0xFFF;
                pP_ptr->Be_flg |= PARTS_BE_SCALE;
            }
            pFp->Fire_cnt = 0x20;
        }
    case 1:
        for (i = 3; i < 7; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Size.x -= 0x80;
            pP_ptr->Size.y -= 0x80;
            pP_ptr->Size.z -= 0x80;
        }
        if (pP_ptr->Size.x <= 0x400) {
            pEm->Routine_3 = 2;
        }
        break;
    case 2:
        if (pEm->Free.em3a.Burn_cnt == 0) {
            pQ_ptr = &pEm->pSin_parts_ptr[3];
            pP_ptr = &pEm->pSin_parts_ptr[13];
            for (i = 0; i < 4; i++, pP_ptr++, pQ_ptr++) {
                pQ_ptr->Be_flg &= ~PARTS_BE_SCALE;
                pQ_ptr->block.model = pP_ptr->block.model;
                pQ_ptr->block.pTmd2 = pP_ptr->block.pTmd2;
                pQ_ptr->block.pPacket = pP_ptr->block.pPacket;
                pQ_ptr->block.pPacket2 = pP_ptr->block.pPacket2;
                pQ_ptr->Poly_rgb.w = pP_ptr->Poly_rgb.w;
            }
            pEm->Free.em3a.Wing_flg = 0;
        } else {
            pEm->Free.em3a.Fire_cnt = 0x10;
        }
        *(s32 *)&pEm->Routine_0 = 0x1010000;
        pEm->Free.em3a.Wing_flg &= ~EM3A_WING_MOVING;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pFp->Rno1_stk = pEm->Routine_1;
        pFp->Rno2_stk = pEm->Routine_2;
        pFp->Rno3_stk = pEm->Routine_3;
        break;
    }
}

/* Em3a_Mv_wall20 with fire on it. */
void Em3a_dmg_fire30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em3a_Mv_wall20(pEm, Kan, Seq);
    Set_fire(pEm, 3, Rnd() & 7);
}

void Em3a_dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Set_fire(pEm, 8, Rnd() & 3);
        Set_fire(pEm, 8, (Rnd() & 3) | 4);
        Em3a_dmg_ftl00(pEm, Kan, Seq);
        return;
    }
    dmg_ftl_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* A hit of the Spark Shot (0xE): Em3a_dmg_ftl, with sparks from its parts for 20 frames (Biri_cnt). */
void Em3a_dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em3a_dmg_ftl00(pEm, Kan, Seq);
        pEm->Free.em3a.Biri_cnt = 20;
        return;
    }
    dmg_ftl_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* A hit of the flamethrower (0x10): runs dmg_fire2_tbl by Routine_2. */
void Em3a_dmg_fire2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    dmg_fire2_tbl[pEm->Routine_2](pEm, Kan, Seq);
    if (pEm->Routine_2 != 3) {
        Joint_move(pEm, Kan, Seq, 0x100);
    }
    pEm->Free.em3a.Spdx_stk = pEm->Spd.v.x;
    pEm->Free.em3a.Spdy_stk = pEm->Spd.v.y;
    pEm->Free.em3a.Spdz_stk = pEm->Spd.v.z;
}

/* Takes 6 off Burn_cnt. Until that is out, or once the wings are gone, it only burns a little and goes on,
   otherwise the wings burn as in Em3a_dmg_fire00. */
void Em3a_dmg_fire200(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_1 == pEm->Free.em3a.Old_dmg) {
        pEm->Free.em3a.No_snd = 1;
    }
    if ((pEm->Free.em3a.Burn_cnt -= 6) < 0) {
        pEm->Free.em3a.Burn_cnt = 0;
    }
    if (!(pEm->Free.em3a.Wing_flg & EM3A_WING_ON) || pEm->Free.em3a.Burn_cnt != 0) {
        if (pEm->Free.em3a.No_fire == 0) {
            Set_fire(pEm, 3, Rnd() & 7);
            pEm->Free.em3a.No_fire = 15;
        }
        Em3a_dmg_nml(pEm, Kan, Seq);
        return;
    }
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    pEm->Free.em3a.Old_dmg = pEm->Routine_1;
    if (pEm->Free.em3a.Burn_cnt == 0) {
        for (i = 3; i < 7; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = wing_rgb_tbl[(pEm->Free.em3a.Burn_cnt / 10)];
        }
    }
    if (pEm->Free.em3a.No_snd == 0) {
        Snd_se_enem(3, pEm);
    }
    pEm->Free.em3a.No_snd = 0;
    if (pEm->Free.em3a.Jump_flg == 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
    } else if (pEm->Free.em3a.On_wall != 0) {
        *(s16 *)&pEm->Routine_2 = 0x300;
    } else {
        *(s16 *)&pEm->Routine_2 = 0x100;
        Dmg_ftl00_0(pEm, Kan, Seq);
    }
}

void Em3a_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Cdir.x = 0;
    em3a_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    Em_dead_flg_on(pEm);
}

/* Death by a weapon that adds no effect of its own: runs die_nml_tbl_em3a by Routine_2. */
void Em3a_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_nml_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
}

/* Bleeds and cries out, then collapses where it is on the floor, or falls out of the air or off its wall. */
void Em3a_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Set_blood_em3a(pEm, 0, dieblood_type_tbl_em3a[pEm->Routine_1 - 1]);
    Snd_se_enem(6, pEm);
    if (pEm->Free.em3a.Jump_flg == 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        Em3a_Die_nml20(pEm, Kan, Seq);
        return;
    }
    if (pEm->Free.em3a.On_wall != 0) {
        pEm->Cdir.z = 0;
        Set_schit(pEm, 0);
    }
    *(s16 *)&pEm->Routine_2 = 0x100;
    Dmg_ftl00_0(pEm, Kan, Seq);
}

/* Falls dying (Em3a_Mv_fly10), until it reaches the floor. */
void Em3a_Die_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em3a_Mv_fly10(pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* Collapses on the floor: plays animation 7 out, then lies dead (Routine_0 7). */
void Em3a_Die_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x7000F00;
        pEm->M.t.y = pEm->Ground;
    }
    if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
        *(s32 *)&pEm->Routine_0 = 0x7000000;
    }
}

/* Die: blast: part 2 flies off, and for damages 9, 0x11 and 0x13 the whole body is tinted. */
void Em3a_Die_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;
    u32 Dmg = pEm->Routine_1;

    if (pEm->Routine_2 == 0) {
        if (Dmg == 9) {
            Set_blood_em3a(pEm, 0, 4);
        }
        Set_blood_em3a(pEm, 2, 1);
        if (pEm->Damage_no < 3 || Dmg != 9) {
            if (Dmg == 9 || Dmg == 0x11 || Dmg == 0x13) {
                for (i = 0; i < 13; i++) {
                    pP_ptr = &pEm->pSin_parts_ptr[i];
                    pP_ptr->Poly_rgb.w = 0x502040;
                }
                Set_blood_em3a(pEm, 0, 13);
            }
            pP_ptr = &pEm->pSin_parts_ptr[2];
            if (G.options & OPTION_VIOLENCE_HIGH) {
                pP_ptr->Be_flg |= PARTS_BE_THROWN | PARTS_BE_SCALE;
                pP_ptr->Free.bomb.V0_x = pEm->Cdir.y;
                pP_ptr->Free.bomb.V0_z = -30;
                pP_ptr->Free.bomb.V0_y = -20;
                pP_ptr->Free.bomb.G = 2;
                pP_ptr->Free.bomb.Gxz = -5;
                pP_ptr->Free.bomb.Cnt0 = 0;
                pP_ptr->Poly_rgb.w = 0x101010;
                pP_ptr->Size.x = 0xC00;
                pP_ptr->Size.y = 0xC00;
                pP_ptr->Size.z = 0xC00;
            }
            for (i = 14; i < 18; i++) {
                Set_fire(pEm, 1, i);
                Set_fire(pEm, 12, i);
            }
        }
        Em3a_Die_nml00(pEm, Kan, Seq);
    } else {
        die_nml_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
    }
}

void Em3a_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_fire_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em3a_Die_fire00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Free.em3a.Wing_flg & EM3A_WING_ON) {
        for (i = 0; i < 4; i++) {
            Set_fire(pEm, 4, Rnd() & 7);
            Set_fire(pEm, 3, Rnd() & 7);
        }
    }
    for (i = 0; i < 4; i++) {
        Set_fire(pEm, 4, i + 12);
    }
    for (i = 0; i < 13; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb.w = 0x3F3F3F;
    }
    Em3a_Die_nml00(pEm, Kan, Seq);
}

/* Die: acid: the body is tinted, and wings it still has shrink to 0xC00 */
void Em3a_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    u32 i;

    if (pEm->Routine_2 == 0) {
        Set_fire(pEm, 8, Rnd() & 3);
        Set_fire(pEm, 8, (Rnd() & 3) | 4);
        Set_fire(pEm, 9, Rnd() & 3);
        Set_fire(pEm, 9, (Rnd() & 3) | 4);
        for (i = 0; i < 13; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x301040;
            pP_ptr->Size.x = 0x1000;
            pP_ptr->Size.y = 0x1000;
            pP_ptr->Size.z = 0x1000;
            pP_ptr->Be_flg |= PARTS_BE_SCALE;
        }
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->Be_flg |= PARTS_BE_MELT;
        pP_ptr->Free.ryu.Gt3_y = 0;
        pP_ptr->Free.ryu.Gt4_y = 0;
        pP_ptr->Free.ryu.R_timer = 30;
        pP_ptr->Free.ryu.Gt3_gy = 30;
        pP_ptr->Free.ryu.Gt4_gy = 30;
        Em3a_Die_nml00(pEm, Kan, Seq);
    } else {
        die_nml_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
    }
    if (pEm->Free.em3a.Wing_flg != 0) {
        for (i = 3; i < 7; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            if (pP_ptr->Size.x > 0xC00) {
                pP_ptr->Size.x -= 0x40;
                pP_ptr->Size.y -= 0x40;
                pP_ptr->Size.z -= 0x40;
            }
        }
    }
}

void Em3a_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0) {
        Set_blood_em3a(pEm, 2, 11);
        pEm->Free.em3a.Biri_cnt = 45;
        for (i = 0; i < 13; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x3F3F4F;
        }
        Em3a_Die_nml00(pEm, Kan, Seq);
        return;
    }
    die_nml_tbl_em3a[pEm->Routine_2](pEm, Kan, Seq);
}

void Em3a_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em3a_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 == 0) {
        pEm->Routine_1 = 1;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
        G.Room_enemy_flg &= ~EM3A_ROOM_HOLDING;
    }
    Em3a_kage_move(pEm);
}

/* Gives the shadow under its dead body another colour and makes it grow for 90 frames. */
void Em3a_kage_move(ENEMY_WORK *pEm) {
    KAGE_WORK *pKage = pEm->pKage_work;

    switch (pEm->Free.em3a.Kage_routine) {
        case 0:
            pEm->Free.em3a.Kage_routine = 1;
            Kage_work_color_set(pKage, 0xAF4FAF00);
            pEm->Timer3 = 90;
        case 1:
            pKage->Half_x += 10;
            pKage->Half_z += 14;
            if (--pEm->Timer3 == 0) {
                pEm->Free.em3a.Kage_routine = 2;
            }
            break;
        case 2:
            break;
    }
}

/* The player seized by this enemy: falls into its hold, struggles with blood and rumble until Em3a_Mv_atck10 sets
   Routine_1 to 3, then breaks free. */
void Pldamage_Em23a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 n;

    switch (pEm->Routine_1) {
    case 0:
        pEm->Routine_1 = 1;
        pEm->anim.w = 0x01000F00;
        pEm->Neck_flg |= NECK_OFF;
        rumble_add_motor0(0xA, 0);
        rumble_add_motor1(0x1E, 0x96, 0);
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            pEm->Routine_1 = 2;
            pEm->anim.w = 0x02000F00;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x100);
        if (!(Rnd() & 7)) {
            Set_blood_em3a(pEm, dmg_parts_rnd[Rnd() & 3], 2);
            n = Rnd() & 3;
            n += 3;
            rumble_add_motor0(n, Rnd() & 3);
            n = Rnd() & 3;
            n += 2;
            rumble_add_motor1(n, 0xFA, Rnd() & 3);
            n = Rnd() & 3;
            n += 3;
            rumble_add_motor0(n, (Rnd() & 3) + 3);
            n = Rnd() & 3;
            n += 2;
            rumble_add_motor1(n, 0xFA, (Rnd() & 3) + 3);
        }
        break;
    case 3:
        pEm->Routine_1 = 4;
        pEm->anim.w = 0x03000F00;
        rumble_add_motor1(3, 0x78, 0);
        rumble_add_motor1(0xA, 0x78, 0);
        /* fallthrough */
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x100) != 0) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Neck_flg &= ~NECK_OFF;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            pEm->Be_flg &= ~(EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS);
        }
        break;
    }
    if (pEm->Routine_2 != 0) {
        pEm->Routine_2 = 0;
        Snd_se_stad(0x04020001, &pEm->M.t);
    }
}

/* Wing_set's No */
#define WING_PART_MASK  0x3F /* a number: the wing part; the one across from it is two parts on */
#define WING_NOT_FIRST  0x40 /* leaves that part as it is; no call gives this */
#define WING_NOT_SECOND 0x80 /* leaves the one across from it as it is */

/* Turns the wing part that No gives by -Rx, -Ry and the one across from it by Rx, Ry. */
void Wing_set(ENEMY_WORK *pEm, u32 No, s16 Rx, s16 Ry) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[No & WING_PART_MASK];

    if (!(No & WING_NOT_FIRST)) {
        pP_ptr->Cdir.x = -Rx;
        pP_ptr->Cdir.y = -Ry;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
    }
    pP_ptr += 2;
    if (!(No & WING_NOT_SECOND)) {
        pP_ptr->Cdir.x = Rx;
        pP_ptr->Cdir.y = Ry;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
    }
}

/* Lets the wings burn while Fire_cnt runs, and moves them by wing_move_tbl while EM3A_WING_MOVING is set. */
void Em3a_Wing(ENEMY_WORK *pEm) {
    EM3A_FREE *pFp = &pEm->Free.em3a;

    if (pFp->Fire_cnt != 0) {
        pFp->Fire_cnt--;
        if ((pFp->Wing_flg & EM3A_WING_ON) && (pFp->Fire_cnt & 1)) {
            Set_fire(pEm, 3, Rnd() & 7);
        }
    }
    if (pFp->Wing_flg & EM3A_WING_MOVING) {
        wing_move_tbl[pFp->Wroutine_0](pEm, pFp);
    }
}

void Em3a_Wing_dmg(ENEMY_WORK *pEm, EM3A_FREE *pFp) {
    if (pFp->Wroutine_1 == 0) {
        pFp->Wing_free = 12;
    }
    Em3a_Wing_right(pEm, pFp);
    if (--pFp->Wing_free == 0) {
        pFp->Wing_flg &= ~EM3A_WING_MOVING;
    }
    Wing_set(pEm, 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, 4, pFp->Bwing_ang, 0);
}

void Em3a_Wing_cont(ENEMY_WORK *pEm, EM3A_FREE *pFp) {
    Em3a_Wing_right(pEm, pFp);
    Wing_set(pEm, 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, 4, pFp->Bwing_ang, 0);
}

/* Entry 2 of wing_move_tbl: flaps the wings of one side (parts 3 and 4) up and down once. */
void Em3a_Wing_right_em3a(ENEMY_WORK *pEm, EM3A_FREE *pFp) {
    if (pFp->Wroutine_1 == 0) {
        pFp->Wing_free = 0;
    }
    Em3a_Wing_right(pEm, pFp);
    if (pFp->Wing_free == 0) {
        if (pFp->Wroutine_1 == 2) {
            pFp->Wing_free = 1;
        }
    } else if (pFp->Wroutine_1 == 1) {
        pFp->Wing_flg &= ~EM3A_WING_MOVING;
    }
    Wing_set(pEm, WING_NOT_SECOND | 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, WING_NOT_SECOND | 4, pFp->Bwing_ang, 0);
}

void Em3a_Wing_right(ENEMY_WORK *pEm, EM3A_FREE *pFp) {
    switch (pFp->Wroutine_1) {
        case 0:
            pFp->Wroutine_1 = 1;
            pFp->Fwing_ang = -0x100;
            pFp->Bwing_ang = -0x100;
        case 1:
            pFp->Fwing_ang += 0x200;
            if (pFp->Fwing_ang >= 0x300) {
                pFp->Wroutine_1 = 2;
                pFp->Fwing_ang = 0x300;
            }
            break;
        case 2:
            pFp->Fwing_ang -= 0x200;
            if (pFp->Fwing_ang < -0xFF) {
                pFp->Wroutine_1 = 1;
                pFp->Fwing_ang = -0x100;
            }
            break;
    }
    pFp->Bwing_ang = pFp->Fwing_ang;
}

/* Returns who it goes for, the player or a nearer partner, and keeps the choice in Target_pl. */
ENEMY_WORK *Get_target_pl_em3a(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;

    pEm->Free.em3a.Target_pl = 0;
    if (G.Status_flg & STATUS_PARTNER) {
        if ((pEm->L_spl & L_SPL_RANK_MASK) == L_SPL_NEAREST && (pEm->L_spl & L_SPL_DIST_MASK) < pEm->L_pl) {
            pTg = G.pEnemy[1];
            pEm->Free.em3a.Target_pl = 1;
        }
    }
    return pTg;
}

/* Returns 1 when the player (Pl 0) or the partner is nearer than Range, within Dir of straight ahead, alive and not
   already being hurt. */
s32 Touch_ck_main(ENEMY_WORK *pEm, u32 Pl, s32 Range, s16 Dir) {
    ENEMY_WORK *pTg;
    s32 dist;
    s32 ck;

    if (Pl != 0) {
        pTg = G.pEnemy[1];
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
        dist = pEm->L_pl;
    }
    ck = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, Dir);
    if (dist < Range && ck == 0 && pTg->Life >= 0) {
        if (!(pTg->Damage_cnt & DAMAGE_NO_HIT)) {
            return 1;
        }
    }
    return 0;
}

/* A hit with the body on whoever is within 0x73A in front: the player is hurt (Pl_life_down 20), the partner loses
   no life (20 is passed as the object). Returns 0 for no hit, 1 for a hit, 2 when it kills. */
s32 Bodyatck_ck(ENEMY_WORK *pEm) {
    if (Touch_ck_main(pEm, 0, 0x73A, 0x180)) {
        Snd_se_enem(4, pEm);
        if (Pl_life_down(20, 0) != PL_LIFE_DEAD) {
            Em3a_Pl_to_dmg(0, Cdir_ck(pEm, (ENEMY_WORK *)&G.Player));
            rumble_add_motor0(3, 0);
            rumble_add_motor1(8, 250, 0);
            return 1;
        }
        Em3a_Pl_to_die(0);
        G.Player.Be_flg |= EM_BE_THROUGH_CHARACTERS;
        return 2;
    }
    if ((G.Status_flg & STATUS_PARTNER) && Touch_ck_main(pEm, 1, 0x73A, 0x180)) {
        Snd_se_enem(4, pEm);
        /* sic: the 20 to take is in the object's place, so nothing is taken */
        if (Spl_life_down((ENEMY_WORK *) 20, 0, 0) != 2) {
            Em3a_Pl_to_dmg(1, Cdir_ck(pEm, G.pEnemy[1]));
            return 1;
        }
        Em3a_Pl_to_die(1);
        return 2;
    }
    return 0;
}

/* Puts the player (pl 0) or the partner into routine 2, entry 2 or 3 by dir (Cdir_ck). */
void Em3a_Pl_to_dmg(u32 pl, u8 dir) {
    ENEMY_WORK *pPl;

    if (pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir + 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
    pPl->Damage_cnt |= DAMAGE_NO_HIT;
}

/* Puts the player (pl 0) or the partner into routine 3, death. */
void Em3a_Pl_to_die(u32 pl) {
    ENEMY_WORK *pPl;

    if (pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

/* Starts effect blood_id_tbl_em3a[type] at a part, facing the target; BLOOD_ON_PART in the table's Id makes it
   follow the part. */
void Set_blood_em3a(ENEMY_WORK *pEm, u8 parts, u8 type) {
    EM3A_BLOOD_TBL *tbl = &blood_id_tbl_em3a[type];
    ENEMY_WORK *obj = pEm; /* a second pointer to the same object */
    ENEMY_WORK *pTg;
    SVECTOR Sv;
    s32 dir;
    PARTS_W *pP_ptr;
    s32 Id;

    if (obj->Free.em3a.Target_pl != 0) {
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

void Set_fire(ENEMY_WORK *pEm, u32 Type, u32 Tbl) {
    s16 *pTbl = fire_ofs_tbl[Tbl];
    PARTS_W *pP_ptr;
    s32 k;
    EM3A_BLOOD_TBL *pTbl2;
    SVECTOR Sv;
    SVECTOR Sv2;

    k = Type & 0x7F;
    pTbl2 = &blood_id_tbl_em3a[k];
    pP_ptr = &pEm->pSin_parts_ptr[*pTbl++];
    if (!(Type & 0x80)) {
        Sv.x = *pTbl++;
        Sv.y = *pTbl++;
        Sv.z = *pTbl++;
        Esp_call(((pTbl2->Id & BLOOD_ESP_NO_MASK) << 24) | ((pTbl2->Type + pTbl2->Pal) << 16) | pTbl2->Zoom,
            pEm->Cdir.y, &pP_ptr->Workm, &Sv);
    } else {
        Sv.x = pP_ptr->Workm.t.x;
        Sv.y = pEm->Ground;
        Sv.z = pP_ptr->Workm.t.z;
        Sv2.x = pTbl[0];
        Sv2.y = 0;
        Sv2.z = pTbl[2];
        Set_smoke(pEm, k, &Sv, &Sv2);
    }
}

/* Starts effect blood_id_tbl_em3a[Type] at pBs plus pOf, pOf turned by the object's own direction. */
void Set_smoke(ENEMY_WORK *pEm, u32 Type, SVECTOR *pBs, SVECTOR *pOf) {
    SVECTOR Sv;
    MATRIX M;
    EM3A_BLOOD_TBL *pTbl = &blood_id_tbl_em3a[Type & 0x7F];

    RotMatrix(&pEm->Cdir, &M);
    ApplyMatrixSV(&M, pOf, &Sv);
    Sv.x += pBs->x;
    Sv.y += pBs->y;
    Sv.z += pBs->z;
    Esp_call(((pTbl->Id & BLOOD_ESP_NO_MASK) << 24) | ((pTbl->Type + pTbl->Pal) << 16) | pTbl->Zoom, pEm->Cdir.y,
                         &gIdentityMatrix, &Sv);
}

/* Sets its hit box: Type 0 the low, wide one for the floor, else one 4 by 4 and 2000 high for the walls. */
void Set_schit(ENEMY_WORK *pEm, u32 Type) {
    if (Type == 0) {
        pEm->Atd[0].Ofs_y = -800;
        pEm->Atd[0].At_h = 1000;
        pEm->Atd[0].W = 800;
        pEm->Atd[0].D = 1400;
        return;
    }
    pEm->Atd[0].At_h = 2000;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].W = 4;
    pEm->Atd[0].D = 4;
}
