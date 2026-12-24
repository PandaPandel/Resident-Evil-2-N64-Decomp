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
#include "em20.h"

u8 em20_time_tbl00[] = {
    7, 0x1F, 0xF, 0xF, 0xF, 0xF, 7, 0x1F,
};

u8 em20_time_tbl01[] = {
    0xA, 0x14, 0x1E, 0x14, 0x1E, 0x14, 0xA, 0x14,
};

u8 em20_time_tbl02[] = {
    0xF, 0x1E, 0x2D, 0x3C, 0x3C, 0x2D, 0x1E, 0xF,
};

#define EM_LIFE_TYPE 0x20
#include "em_life.h"

void Em20_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em20_routine_0[] = {
    Em20_Init,
    Em20_Move,
    Em20_Damage,
    Em20_Die,
    Em20_Scenario,
    NULL,
    NULL,
    Em20_Dead,
};

u8 em20_routine_tbl[] = {
    0, 1, 2, 4, 0xA, 0xC, 0xE, 0xD, 0xF, 0, 0, 0,
};

ObjMoveFunc em20_move_tbl[] = {
    Em20_Move_walk,
    Em20_Move_yori,
    Em20_Move_run,
    Em20_Move_atck,
    Em20_Move_sleep,
    Em20_Move_ikaku,
    Em20_Move_back,
    Em20_Move_critical,
    Em20_Move_escape,
    Em20_Move_floorout,
    Em20_Move_walk2,
    Em20_Move_died,
    Em20_Move_eat,
    Em20_Move_house,
    Em20_Move_rush,
    Em20_Move_bodyatck,
    Em20_Move_jumpin,
};

s32 yori_ofs[] = { 1024, 0, -512, 0, -1024, 0, 512, 0 };

ObjMoveFunc move_run_tbl[] = {
    Em20_Mv_run00,
    Em20_Mv_run10,
    Em20_Mv_run20,
    Em20_Mv_run30,
};

u16 dash_turn_rnd[] = {
    0x20, 0x40, 0x30, 0x40, 0x20, 0x40, 0x30, 0x40,
};

ObjMoveFunc move_atck_tbl[] = {
    Em20_Mv_atck00,
    Em20_Mv_atck10,
    Em20_Mv_atck20,
    Em20_Mv_atck30,
};

ObjMoveFunc move_sleep_tbl[] = {
    Em20_Mv_sleep00,
    Em20_Mv_sleep10,
    Em20_Mv_sleep20,
    Em20_Mv_sleep30,
};

u8 pl_chi_parts[4] = {
    8, 0, 9, 0xC,
};

u8 house_mot_rnd[] = {
    0xB, 0x1A, 0xB, 0x1A, 0x1A, 0x1A, 0xB, 0x1A,
};

ObjMoveFunc move_rush_tbl[] = {
    Em20_Mv_rush00,
    Em20_Mv_rush10,
    Em20_Mv_rush20,
};

ObjMoveFunc move_bodyatck_tbl[] = {
    Em20_Mv_rush00,
    Em20_Mv_bodyatck10,
    Em20_Mv_bodyatck20,
    Em20_Mv_bodyatck30,
};

ObjMoveFunc move_jumpin_tbl[] = {
    Em20_Mv_jumpin00,
    Em20_Mv_rush10,
    Em20_Mv_jumpin20,
};

ObjMoveFunc em20_dmg_tbl[] = {
    Em20_Dmg_nml,
    Em20_Dmg_nml,
    Em20_Dmg_nml,
    em20_damage_launch,
    Em20_Dmg_nml,
    Em20_Dmg_nml,
    Em20_Dmg_nml,
    Em20_Dmg_nml,
    Em20_Dmg_gnml,
    Em20_Dmg_fire,
    Em20_Dmg_H2SO4,
    Em20_Dmg_nml,
    Em20_Dmg_nml,
    Em20_Dmg_spark,
    em20_damage_launch,
    Em20_Dmg_fire,
    Em20_Dmg_gnml,
    em20_damage_launch,
    Em20_Dmg_gnml,
};

ObjMoveFunc dmg_nml_tbl[] = {
    Em20_Dmg_nml00,
    Em20_Dmg_nml10,
    Em20_Dmg_nml20,
    Em20_Dmg_nml30,
    Em20_Dmg_nml40,
};

s16 dir_hosei[] = {
    0x80, 0xFF40, 0xFF80, 0xC0, 0xFF00, 0x100, 0x100, 0xFF00,
};

ObjMoveFunc dmg_combo_tbl[] = {
    Em20_Dmg_combo00,
    Em20_Dmg_combo10,
    Em20_Dmg_combo20,
    Em20_Dmg_combo30,
};

ObjMoveFunc gEm20DamageLaunchTbl[] = {
    em20_damage_launch_start,
    Em20_Dmg_nml10,
    Em20_Dmg_nml20,
    Em20_Dmg_nml30,
    Em20_Dmg_nml40,
};

ObjMoveFunc em20_die_tbl[] = {
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_gnml,
    Em20_Die_gnml,
    Em20_Die_bang,
    Em20_Die_bang,
    Em20_Die_gnml,
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_spark,
    Em20_Die_nml,
    Em20_Die_nml,
    Em20_Die_gnml,
    Em20_Die_nml,
    Em20_Die_gnml,
};

ObjMoveFunc die_nml_init[] = {
    Em20_Die_nml00,
    Em20_Die_nml00,
    Em20_Die_nml00,
    Em20_Die_nml00,
    Em20_Die_gnml,
    Em20_Die_gnml,
    Em20_Die_bang,
    Em20_Die_bang,
    Em20_Die_gnml,
    Em20_Die_fire,
    Em20_Die_H2SO4,
    Em20_Die_nml00,
    Em20_Die_nml00,
    Em20_Die_nml00,
    Em20_Die_nml00,
    Em20_Die_fire,
    Em20_Die_gnml,
    Em20_Die_nml00,
    Em20_Die_gnml,
};

ObjMoveFunc die_nml_tbl[] = {
    Em20_Die_nml00,
    Em20_Dmg_nml10,
    Em20_Die_nml20,
    Em20_Dmg_nml40,
};

ObjMoveFunc die_bang_tbl[] = {
    Em20_Die_bang00,
    Em20_Die_bang10,
};

u8 bang_parts_no[] = {
    2, 3, 4, 7, 8, 9, 0xA, 0,
};

ObjMoveFunc die_gnml_tbl[] = {
    Em20_Die_gnml00,
    Em20_Dmg_nml10,
    Em20_Die_nml20,
    Em20_Dmg_nml40,
};

ObjMoveFunc die_spark_tbl[] = {
    Em20_Die_spark00,
    Em20_Dmg_nml10,
    Em20_Die_nml20,
    Em20_Dmg_nml40,
};

u8 mot_tbl[] = {
    0xD, 2, 0xC, 0,
};

EM20_BLOOD_TBL blood_id_tbl[] = {
    { 0, 1, 0, 0x1000 },
    { 9, 0, 0x200, 0x800 },
    { 9, 1, 0x200, 0x800 },
    { 9, 2, 0x200, 0x800 },
    { 0, 1, 0x400, 0x1000 },
    { 0, 1, 0x200, 0x1000 },
    { 0, 0x15, 0, 0x400 },
    { 0x85, 3, 0, 0x1000 },
    { 0x85, 4, 0, 0x1000 },
    { 0x84, 0xF, 0, 0x1400 },
    { 0x84, 0xF, 0, 0xC00 },
    { 0x86, 0, 0, 0x1000 },
    { 0x84, 0xC, 0, 0x1000 },
    { 0, 0, 0, 0 },
};

/* Each frame unless G.Stop_flg halts it: the timers, the routine for Routine_0, then objects and walls. Stay counts
   the frames in which it has not moved or touches another object. */
void Em120(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em20.No_fire != 0) {
            pEm->Free.em20.No_fire--;
        }
        Em20_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
        if ((pEm->M.t.x == pEm->Old_x && pEm->M.t.z == pEm->Old_z) || pEm->At_em_no != 0xFF) {
            pEm->Free.em20.Stay++;
        } else {
            pEm->Free.em20.Stay = 0;
        }
    }
}

/* Sets the dog up: life, shadow, hit box, neck, then the first routine and animation by Type. */
void Em20_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;
    EM20_FREE *pFp = &pEm->Free.em20;
    u32 i;

    *(s32 *)&pEm->Routine_0 = 0x1000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) {
        pEm->Free.w[i] = 0;
    }
    pEm->Life = ((G.System_flg & SYS_EASY) ? Em20_life_easy[Rnd() & 0xF]
                                                     : Em20_life[Rnd() & 0xF]) + (Rnd() & 3);
    pEm->D_life_d = 13;
    pEm->D_life_c = 13;
    pEm->D_life_u = 13;
    Kage_work_set(&pEm->pKage_work, 0, 0x025804B0, 0, &pEm->M.t);
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].Ofs_y = -1000;
    pEm->Atd[1].At_w = 600;
    pEm->Atd[0].At_h = 1000;
    pEm->pEnemy_ptr = (ENEMY_WORK *)&G.Player;
    pEm->Atd[0].At_d = 600;
    pEm->Atd[0].W = 600;
    pEm->Atd[0].D = 600;
    pEm->Eff_at_r = 600;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 2;
    for (i = 2; i < 4; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.Add_dir_y = 0x20;
        pP_ptr->Free.neck.Add_dir_z = 0;
        pP_ptr->Free.neck.L_rot_y = 0x180;
        pP_ptr->Free.neck.L_rot_z = 0x80;
    }
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    pEm->Routine_1 = em20_routine_tbl[pEm->Type & EM20_TYPE_KIND_MASK];
    switch (pEm->Type) {
        case 0:
        case 1:
        case 4:
            pEm->anim.w = ((Rnd() & 0x3F) << 16) + 0x1000F00;
            pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            break;
        case 2:
        case 6:
            pEm->anim.w = ((Rnd() & 0xF) << 16) + 0x2000F00;
            pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            break;
        case 0x2003:
            pEm->anim.w = 0x6000F00;
            pEm->Be_flg |= EM_BE_HITTABLE_LOW;
            break;
        case 7:
            pEm->anim.w = ((Rnd() & 0x1F) << 16) + 0xB000F00;
            pEm->Timer2 = (Rnd() & 3) + 1;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
            pFp->House_flg = 1;
            pEm->Routine_3 = 1;
        case 8:
            pEm->anim.w = 0xF00;
            pFp->House_flg = 1;
            pEm->Be_flg |= EM_BE_HITTABLE_MIDDLE;
            break;
        case 9:
            pEm->anim.w = ((Rnd() & 0x3F) << 16) + 0x1000F00;
            pFp->Outside = 1;
            pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            break;
        default:
            pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
            break;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    G.pPldie_Em[0x10] = Pldie_Em120;
}

void Em20_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    em20_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    if (*pEm->pNow_seq & SEQ_MARK_3) {
        Snd_se_enem(8, pEm);
    }
}

s32 Em20_rndwalk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;
    u32 ck = 0;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Spd.v.x = 30;
            pEm->Routine_2 = 1;
            pEm->Spd.v.z = 0;
            pEm->Neck_flg |= NECK_AHEAD_Y;
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | EM_BE_HITTABLE_LOW;
            pFp->Jump_flg = 0;
            pFp->House_flg = 0;
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
            break;
        case 1:
            Add_speedXZ(pEm, 0);
            if (pEm->Sca_info.w & SCA_HIT_WALL) {
                pEm->Routine_2 = !(Rnd() & 0x1F) ? 2 : 3;
                pEm->Free.em20.Area_keep = Rnd_area();
                if (pEm->Routine_2 == 2) {
                    pEm->Timer1 = 90;
                    pEm->anim.w = 0xF00;
                }
            }
            break;
        case 2:
            if (--pEm->Timer1 == 0) {
                pEm->Routine_2 = 3;
                pEm->anim.w = 0x1000F00;
            }
            break;
        case 3:
            ck = Root_ck(pEm, 0, pEm->Free.em20.Area_keep, 1);
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            Add_speedXZ(pEm, 0);
            if (!(pEm->Sca_info.w & SCA_HIT_WALL)) {
                pEm->Routine_2 = 1;
            }
            break;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Dog_rot_neck(pEm);
    if (pFp->Blood == 0 && !(Rnd() & 0x3F)) {
        pFp->Blood = em20_time_tbl00[Rnd() & 7];
    }
    Set_blood_em20(pEm, 4, 6);
    return ck;
}

/* Routine 0: wanders. On the player's floor it approaches (routine 1) within 4000, on finding a new way off a wall,
   or once a dog attacks (EM20_ROOM_ATTACK), and runs (routine 2) at a shot. */
void Em20_Move_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 ck = Em20_rndwalk(pEm, Kan, Seq);

    if (G.Player.nFloor == pEm->nFloor) {
        if (pEm->L_pl < 4000 || ck == 1 || (G.Room_enemy_flg & EM20_ROOM_ATTACK)) {
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
        } else if (G.Room_player_flg & ROOM_PL_SHOT) {
            pEm->Routine_1 = 2;
            *(s16 *)&pEm->Routine_2 = 0;
        }
    }
    Ck_Died(pEm);
}

/* Routine 1: walks to a point beside the target, up to 1024 off. Within 3000 and facing it, it attacks (routine 3).
   Timer2 counts up near the player, faster while it runs: at 65, a shot or another dog's attack it runs too
   (routine 2). */
void Em20_Move_yori(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 pos[3];
    ENEMY_WORK *pTg;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 30;
        pEm->Spd.v.z = 0;
        pEm->Timer2 = 0;
        pEm->Free.em20.Jump_flg = 0;
        pEm->Free.em20.House_flg = 0;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | EM_BE_HITTABLE_LOW;
        pEm->Free.em20.Yori_fx = yori_ofs[Rnd() & 7];
        pEm->Free.em20.Yori_fz = yori_ofs[Rnd() & 7];
    }
    pTg = Get_target_pl_em20(pEm);
    pos[0] = pTg->M.t.x + pEm->Free.em20.Yori_fx;
    pos[1] = pTg->M.t.y;
    pos[2] = pTg->M.t.z + pEm->Free.em20.Yori_fz;
    Root_ck(pEm, (Vec3i *)pos, 0, 0);
    pEm->Cdir.y += Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
    Add_speedXZ(pEm, 0);
    if (pEm->L_pl < 3000) {
        pEm->Timer2++;
        if (G.Room_player_flg & ROOM_PL_LOUD_STEP) {
            pEm->Timer2 += 20;
        }
        if (!Dir_pos_ck(&pEm->M.t, &pTg->M.t, pEm->Cdir.y, 0x80) && pEm->L_pl > 600) {
            pEm->Routine_1 = 3;
            *(s16 *)&pEm->Routine_2 = 0;
        }
    } else {
        if (pEm->Timer2 != 0) {
            pEm->Timer2--;
        }
        if (!Dir_pos_ck(&pEm->M.t, &pTg->M.t, pEm->Cdir.y, 0x80) && (G.Room_player_flg & ROOM_PL_LOUD_STEP)) {
            pEm->Timer2 += 20;
        }
    }
    if (pEm->Timer2 >= 65 || (G.Room_player_flg & ROOM_PL_SHOT) || (G.Room_enemy_flg & EM20_ROOM_ATTACK)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Timer2 = 0;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Dog_rot_neck(pEm);
    if (pEm->Free.em20.Blood == 0 && !(Rnd() & 0x3F)) {
        pEm->Free.em20.Blood = em20_time_tbl00[Rnd() & 7];
    }
    Set_blood_em20(pEm, 4, 6);
    Ck_Floor(pEm);
    Ck_Died(pEm);
}

void Em20_Move_run(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_run_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x100);
    Dog_rot_neck(pEm);
    Ck_Floor(pEm);
    Ck_Died(pEm);
}

/* Starts the run: Dash_turn is how far it turns a frame, 0x60, or 0x20 to 0x40 at random with other dogs about. A
   dog outside (Outside) runs from area to area (step 3) and cannot bite. */
void Em20_Mv_run00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    pEm->Routine_2 = 1;
    pEm->anim.w = 0x2000F00;
    pFp->No_hit = 0;
    pFp->Jump_flg = 0;
    pFp->House_flg = 0;
    pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    pEm->Neck_flg &= ~NECK_AHEAD_Y;
    pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE);
    pFp->Dash_turn = 0x60;
    if (Ck_em_id(pEm, 0, 0x20, 0)) {
        pFp->Dash_turn = dash_turn_rnd[Rnd() & 7];
    }
    if (pFp->Outside != 0) {
        *(s16 *)&pEm->Routine_2 = 0x300;
        pEm->Free.em20.Area_keep = Rnd_area();
        pFp->No_hit = 1;
        pFp->Stay = 0;
        pEm->Timer1 = 0;
    }
}

void Em20_Mv_run10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;
    ENEMY_WORK *pTg; /* only set when Fix_cnt is 0; the game reads it below either way */
    s32 d_tmp = 0;
    s32 ck;

    Rate_speed_up(pEm, 0x28, 0xF0);
    if (pFp->Fix_cnt == 0) {
        pTg = Get_target_pl_em20(pEm);
        Root_ck(pEm, &pTg->M.t, 0, 0);
        d_tmp = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, pFp->Dash_turn);
        if (pFp->Stay >= 16 && d_tmp == 0) {
            d_tmp = pFp->Dash_turn;
        }
        pEm->Cdir.y += d_tmp;
    } else if (--pFp->Fix_cnt == 0 || (pEm->Sca_info.w & SCA_HIT_WALL)) {
        pFp->Fix_cnt = 0;
        pFp->Em_next = 0;
    }
    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, d_tmp);
    ck = Atck_range_ck(pEm);
    if (ck != 0) {
        if (ck < 0) {
            pFp->Stress += 10;
            if (ck == -2) {
                pEm->Routine_1 = 8;
                *(s16 *)&pEm->Routine_2 = 0;
                return;
            }
            if (ck == -4) {
                pFp->Spin_flg = 1;
            }
        } else {
            pEm->Routine_1 = 3;
            *(s16 *)&pEm->Routine_2 = 0;
            return;
        }
    }
    if (pFp->Stress > 450) {
        if (pTg->Life > 20) {
            pFp->Stress = 0;
        }
        pFp->Spin_flg = 1;
    }
    if (pFp->Spin_flg != 0) {
        pFp->Spin_flg = 0;
        *(s16 *)&pEm->Routine_2 = 0x200;
    }
}

/* Turns back at a run: brakes and then speeds up again while it turns to the target. */
void Em20_Mv_run20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u16 dir;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Timer0 = 0;
    }
    Root_ck(pEm, &Get_target_pl_em20(pEm)->M.t, 0, 0);
    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
    Add_speedXZ(pEm, -pEm->Timer0);
    Set_run_motion(pEm, dir);
    if (pEm->Routine_3 == 1) {
        Rate_speed_down(pEm, 6, 10);
        if (pEm->Spd.v.x <= 10) {
            pEm->Routine_3++;
        }
    } else {
        Rate_speed_up(pEm, 6, 0xF0);
    }
    pEm->Cdir.y += dir;
    pEm->Timer0 += dir;
    if (abs_s32(pEm->Timer0) >= 0x800 || dir == 0) {
        pEm->Routine_2 = 1;
    }
}

/* The run of a dog outside, from the middle of one random area (Area_keep) to the next. Stuck for 16 frames, it
   turns another way for 30. Now and then (No_atck), with the target in range, it leaps (routine 3). */
void Em20_Mv_run30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;
    ENEMY_WORK *pTg;
    s32 d0;
    s32 d1;
    s32 ck;

    if (pEm->Free.em20.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pFp->No_atck != 0) {
        pFp->No_atck--;
    }
    Rate_speed_up(pEm, 0x28, 0xF0);
    ck = Root_ck(pEm, 0, pFp->Area_keep, 1);
    d0 = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x40);
    /* sic: the target's height where its z belongs */
    d1 = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.y, 0x80);
    if (pEm->Timer1 != 0) {
        d0 = pEm->Timer2;
        pEm->Timer1--;
    } else if (pEm->Free.em20.Stay >= 16) {
        pEm->Timer1 = 30;
        if (d0 != 0) {
            pEm->Timer2 = -d0;
        } else {
            pEm->Timer2 = -(d1 >> 1);
        }
    }
    pEm->Cdir.y += d0;
    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, d0);
    if (pEm->Routine_3 == 0 ||
        (ck == 1 && SquareRoot0((pEm->M.t.x - pEm->Dest_x) * (pEm->M.t.x - pEm->Dest_x) +
                                          (pEm->M.t.z - pEm->Dest_z) * (pEm->M.t.z - pEm->Dest_z)) < 1000)) {
        pEm->Routine_3 = 1;
        ck = pFp->Area_keep;
        pFp->Area_keep = Rnd_area();
        if (ck == pFp->Area_keep) {
            pFp->Area_keep = ck + 1;
        }
        pFp->Area_keep = pFp->Area_keep % (s16)G.pRoom->pBlock[0];
    }
    if (pFp->No_atck == 0 && (Atck_range_ck(pEm) || d1 == 0)) {
        pEm->Routine_1 = 3;
        *(s16 *)&pEm->Routine_2 = 0;
        pFp->No_atck = em20_time_tbl02[Rnd() & 7] + 30;
    }
}

void Em20_Move_atck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Dog_rot_neck(pEm);
    Set_blood_em20(pEm, 4, 0);
}

/* The eight frames before the leap: turns a little to the side it was running to, then is off at speed 280, may
   burst in the air (Bang_ok), and sets EM20_ROOM_ATTACK for the other dogs. */
void Em20_Mv_atck00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        Jump_set(pEm, 0x41, -0x118);
        pEm->Neck_flg |= NECK_AHEAD_Y;
        if (pEm->anim.b[0] == 12) {
            pEm->Cdir.y -= 0x20;
        } else if (pEm->anim.b[0] == 13) {
            pEm->Cdir.y += 0x20;
        }
    }
    Add_speedXZ(pEm, 0);
    Joint_move(pEm, Kan, Seq, 0x200);
    if (--pEm->Timer0 == 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Spd.v.x = 0x118;
        pEm->Free.em20.Jump_flg = 1;
        pEm->Free.em20.Bang_ok = 1;
        pEm->Be_flg = (pEm->Be_flg | EM_BE_HITTABLE_HIGH) & ~EM_BE_HITTABLE_LOW;
        Snd_se_enem(3, pEm);
        G.Room_enemy_flg |= EM20_ROOM_ATTACK;
    }
}

/* Readies a leap: animation 0x14, eight frames (Timer0) to go, no hit made yet. */
void Jump_set(ENEMY_WORK *pEm, s32 spd_x, s32 spd_y) {
    pEm->Timer0 = 8;
    pEm->Spd.v.x = spd_x;
    pEm->Spd.v.y = spd_y;
    pEm->anim.w = 0x14000700;
    pEm->Free.em20.Hit_type = 0;
    pEm->Free.em20.Blood = 0;
    pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | EM_BE_HITTABLE_LOW;
}

/* The leap at the target: a bite (Hit_type 1) rumbles the pad. Past the top, a killing bite (Hit_type 2) goes to
   the hold (routine 7), a miss to the landing (step 2) with 20 more Stress. */
void Em20_Mv_atck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;
    s32 ck = Em20_Mv_jump10(pEm, Kan, Seq);

    if (ck > 0) {
        rumble_add_motor0(5, 0);
        rumble_add_motor1(5, 200, 0);
        return;
    }
    if (ck < 0) {
        if (pFp->Hit_type == 2) {
            pEm->Routine_1 = 7;
            *(s16 *)&pEm->Routine_2 = 0;
            return;
        }
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->anim.w = 0x15000F00;
        Joint_move(pEm, Kan, Seq, 0x100);
        pFp->Bang_ok = 0;
        pFp->Stress += 20;
    }
}

/* One frame of a leap, falling by 40 a frame. Returns 1 on a bite (Hit_type 1), -1 without one past the top, else
   0. */
s32 Em20_Mv_jump10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 d0;

    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd.v.y += 40;
    d0 = Atck_hit_ck_em20(pEm) == 1;
    if (pEm->Spd.v.y >= 0 && !d0) {
        d0 = -1;
    } else if (pEm->anim.b[1] != 0) {
        Joint_move(pEm, Kan, Seq, 0x200);
    }
    return d0;
}

void Em20_Mv_atck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Em20_Mv_jump20(pEm, Kan, Seq)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Free.em20.Fix_cnt = 0;
        pEm->Free.em20.Hit_type = 0;
    }
}

s32 Em20_Mv_jump20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd.v.y += 40;
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->Routine_3 = 1;
            pEm->Free.em20.Jump_flg = 0;
            pEm->M.t.y = pEm->Ground;
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | EM_BE_HITTABLE_LOW;
            Snd_se_enem(10, pEm);
        }
        if (pEm->anim.b[1] != 8) {
            Joint_move(pEm, Kan, Seq, 0x100);
            return 0;
        }
    } else {
        Add_speedXZ(pEm, 0);
        Rate_speed_down(pEm, 0x40, 0xF0);
        if (Joint_move(pEm, Kan, Seq, 0x100)) {
            return 1;
        }
    }
    return 0;
}

/* After the bite: drops back from the target at a quarter of the speed, turning half round, then runs (routine 2),
   straight on for the first Fix_cnt frames. */
void Em20_Mv_atck30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->anim.w = 0x16000F00;
            pEm->Timer0 = 0;
            pEm->Spd.v.x >>= 2;
            pFp->Hit_type = 0;
            pFp->Blood = 4;
        case 1:
            Add_speedXYZ(pEm, 0x800, 0);
            pEm->Spd.v.y += 40;
            if (pEm->M.t.y >= pEm->Ground) {
                pEm->Routine_3 = 2;
                pEm->Free.em20.Jump_flg = 0;
                pEm->M.t.y = pEm->Ground;
                pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | EM_BE_HITTABLE_LOW;
                Snd_se_enem(10, pEm);
            }
            if (pEm->anim.b[1] < 17) {
                Joint_move(pEm, Kan, Seq, 0x100);
            } else {
                pEm->Spd.v.x = 0;
            }
            break;
        case 2:
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                pEm->Routine_1 = 2;
                *(s16 *)&pEm->Routine_2 = 0;
                pFp->Fix_cnt = em20_time_tbl00[Rnd() & 7];
            }
            break;
    }
    if (pEm->Timer0 < 0x800) {
        pEm->Cdir.y += 0x80;
        pEm->Timer0 += 0x80;
    }
}

void Em20_Move_sleep(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_sleep_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* Asleep: gets up (step 2) with the target's distance under 3500, 5000 while it runs. At a shot or a dog's attack
   the first dog gets up at once (EM20_ROOM_FIRST_UP), the others after a random wait (step 1). */
void Em20_Mv_sleep00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl;
    u32 range;

    if (pEm->Free.em20.Target_pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    range = 3500;
    if ((*(s32 *)&pPl->Routine_0 & 0xFFFF0000) == 0x1020000) {
        range = 5000;
    }
    if (pEm->L_pl <= range) {
        pEm->Routine_2 = 2;
        pEm->anim.w = 0x8000F00;
    } else if ((G.Room_player_flg & ROOM_PL_SHOT) || (G.Room_enemy_flg & EM20_ROOM_ATTACK)) {
        if (!(G.Room_enemy_flg & EM20_ROOM_FIRST_UP)) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x8000F00;
            G.Room_enemy_flg |= EM20_ROOM_FIRST_UP;
        } else {
            pEm->Timer0 = em20_time_tbl02[Rnd() & 7];
            pEm->Routine_2 = 1;
        }
    }
    Joint_move(pEm, Kan, Seq, 0x100);
}

/* Sleeps on for Timer0 frames, then gets up (step 2). */
void Em20_Mv_sleep10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (--pEm->Timer0 == 0) {
        pEm->Routine_2 = 2;
        pEm->anim.w = 0x8000F00;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
}

void Em20_Mv_sleep20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Joint_move(pEm, Kan, Seq, 0x100)) {
        *(s16 *)&pEm->Routine_2 = 0x300;
        pEm->Be_flg |= EM_BE_HITTABLE_MIDDLE;
        pEm->Type &= ~EM_TYPE_AIM_LAST;
    }
}

/* Awake: stands for 10 to 30 frames, then approaches (routine 1). */
void Em20_Mv_sleep30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7];
        pEm->anim.w = 0x1F00;
    }
    if (--pEm->Timer0 == 0) {
        pEm->anim.w = 0x1000F00;
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Joint_move(pEm, Kan, Seq, 0x80);
    Dog_rot_neck(pEm);
}

/* Routine 5: threatens the target, animations 3 and 4 with sound 4 at the second, and blood from part 4; then runs
   (routine 2). */
void Em20_Move_ikaku(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x3000300;
        pEm->Free.em20.Blood = 0x20;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
    }
    if (Joint_move(pEm, Kan, Seq, 0x400)) {
        if (pEm->anim.b[0] != 4) {
            pEm->anim.w = ((pEm->anim.b[0] + 1) << 24) + 0x300;
            if (pEm->anim.b[0] == 4) {
                Snd_se_enem(4, pEm);
            }
        } else {
            *(s32 *)&pEm->Routine_0 = 0x1020000;
        }
    }
    Dog_rot_neck(pEm);
    Set_blood_em20(pEm, 4, 6);
}

/* Routine 6: steps back from the target for 15 frames, facing it and slowing from the eighth on, then runs (routine
   2). */
void Em20_Move_back(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;

    if (pEm->Free.em20.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 50;
        pEm->anim.w = 0x9000300;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
    }
    if (pEm->anim.b[1] < 15) {
        if (pEm->anim.b[1] >= 8) {
            Rate_speed_down(pEm, 0x20, 0x1E);
        }
        Add_speedXZ(pEm, 0x800);
        Goto00(pEm, pTg->M.t.x, pTg->M.t.z, 0x40);
    }
    if (Joint_move(pEm, Kan, Seq, 0x400)) {
        *(s32 *)&pEm->Routine_0 = 0x1020000;
    }
    Dog_rot_neck(pEm);
}

void Em20_Move_critical(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em20_Mv_critical00(pEm, Kan, Seq);
    } else {
        Em20_Mv_critical10(pEm, Kan, Seq);
    }
}

void Em20_Mv_critical00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    EM20_FREE *pFp = &pEm->Free.em20;
    PARTS_W *pP_ptr;
    u32 i;

    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pFp->Em_next = 0;
        pEm->Spd.v.x = 0;
        pEm->Timer2 = 12;
        pEm->anim.w = 0x17001F00;
        Joint_move(pEm, Kan, Seq, 0x80);
        pFp->Blood = 0;
        pPl->pEnemy_ptr = pEm;
        Set_base_pos(pPl, Kan, Seq, 0);
        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pPl->Damage_cnt |= DAMAGE_NO_HIT;
        pPl->Cdir.y = pEm->Cdir.y + 0x800;
        *(s32 *)&pPl->Routine_0 = 0x6000000;
        rumble_add_motor1_ramp(30, 50, 150, 0);
        rumble_add_motor1(8, 250, 30);
        rumble_add_motor0(5, 50);
        rumble_add_motor1(60, 120, 50);
        rumble_add_motor0(5, 70);
        rumble_add_motor0(5, 85);
        rumble_add_motor0(20, 100);
        rumble_add_motor1_ramp(8, 100, 250, 113);
        rumble_add_motor1_ramp(60, 250, 0, 121);
    } else {
        Set_base_pos(pPl, Kan, Seq, 0);
        Null_pos_set(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x80) != 0) {
            *(s16 *)&pEm->Routine_2 = 0x100;
            pEm->anim.w = 0x18001F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x80);
            pEm->Free.em20.Blood = 0;
            return;
        }
        if (pEm->anim.b[1] == 98) {
            pFp->Blood = 18;
            pP_ptr = &pEm->pSin_parts_ptr[4];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            pP_ptr->Free.color.Color1 = 0x60;
            pP_ptr->Free.color.Color2 = 0x101010;
        }
        if (pEm->anim.b[1] == 102) {
            for (i = 0; i < 4; i++) {
                pP_ptr = &G.Player.pSin_parts_ptr[pl_chi_parts[i]];
                pP_ptr->Free.color.Color1 = 0x60;
                pP_ptr->Free.color.Color2 = 0x101010;
                pP_ptr->Be_flg |= PARTS_BE_COLOR_CH;
            }
        }
    }
    if (pEm->Timer2 == 0 || (pPl->Id & PL_ID_CLAIRE)) {
        if (pFp->Em_next == 0) {
            pFp->Em_next = 1;
            G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
            G.Room_enemy_flg |= EM20_ROOM_PL_DIED;
        }
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd.v.y += 40;
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
            pEm->Spd.v.y = 0;
            pEm->Free.em20.Jump_flg = 0;
        }
        if (pPl->Id & PL_ID_CLAIRE) {
            pEm->Timer2--;
        }
    } else {
        pEm->Timer2--;
    }
    Set_blood_em20(pEm, 4, 0);
    Set_blood_em20(pEm, 8, 4);
    Set_blood_em20(pEm, 8, 4);
    Em_seq_sound(pEm);
}

void Em20_Mv_critical10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 eos;

    if (pEm->Routine_3 == 0) {
        Spd_get(pEm, Kan, Seq, 0);
        eos = Joint_move(pEm, Kan, Seq, 0x80);
        Add_speedXZ(pEm, 0);
        if (eos) {
            pEm->Routine_3 = 1;
            pEm->Timer0 = 2;
            pEm->anim.w = 0x19001F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x80);
        }
    } else {
        Spd_get(pEm, Kan, Seq, 0);
        if (Joint_move(pEm, Kan, Seq, 0x80)) {
            if (--pEm->Timer0 == 0) {
                pEm->Routine_1 = 12;
                *(s16 *)&pEm->Routine_2 = 0;
            }
        }
    }
    Em_seq_sound(pEm);
}

void Em20_Move_escape(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;
    s32 d_tmp;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pFp->Area_keep = Rnd_area();
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7] + 30;
        pFp->Stress += 300;
    }
    Get_target_pl_em20(pEm);
    Root_ck(pEm, 0, pFp->Area_keep, 1);
    d_tmp = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, pFp->Dash_turn);
    pEm->Cdir.y += d_tmp;
    Add_speedXZ(pEm, 0);
    if (--pEm->Timer0 == 0) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pFp->Fix_cnt = 0;
    }
    Set_run_motion(pEm, d_tmp);
    Joint_move(pEm, Kan, Seq, 0x100);
    Dog_rot_neck(pEm);
    Ck_Floor(pEm);
}

/* Routine 9, the player on another floor: stands for 60 frames, then wanders (routine 0). */
void Em20_Move_floorout(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Timer0 = 60;
        pEm->anim.w = 0xF00;
    }
    if (--pEm->Timer0 == 0) {
        pEm->Routine_1 = 0;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->anim.w = 0x1000F00;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Dog_rot_neck(pEm);
}

void Em20_Move_walk2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em20_rndwalk(pEm, Kan, Seq);
    if (G.Player.nFloor == pEm->nFloor &&
        (pEm->L_pl < 4000 || (G.Room_enemy_flg & EM20_ROOM_ATTACK) || (G.Room_player_flg & ROOM_PL_SHOT))) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

/* Routine 11, after a killing hold: walks to the player, or to the partner if that one has no life left, and stands
   once it faces it within 2500 or touches another object. */
void Em20_Move_died(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = G.pEnemy[1];

    if (!(G.Status_flg & STATUS_PARTNER) || pTg->Life != 0) {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    switch (pEm->Routine_2) {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Spd.v.x = 30;
            pEm->Spd.v.z = 0;
            pEm->Free.em20.Jump_flg = 0;
            pEm->Free.em20.House_flg = 0;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
            pEm->anim.w = ((Rnd() & 0x3F) << 16) + 0x1000F00;
        case 1:
            Root_ck(pEm, &pTg->M.t, 0, 0);
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            Add_speedXZ(pEm, 0);
            if ((!Dir_pos_ck(&pEm->M.t, &pTg->M.t, pEm->Cdir.y, 0x100) && pEm->L_pl < 2500) ||
                pEm->At_em_no != 0xFF) {
                pEm->Routine_2 = 2;
                pEm->anim.w = 0xF00;
            }
            break;
        case 2:
            break;
    }
    Joint_move(pEm, Kan, Seq, 0x100);
    Dog_rot_neck(pEm);
}

void Em20_Move_eat(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em20_mv_eat00(pEm, Kan, Seq);
    } else {
        Em20_Mv_sleep30(pEm, Kan, Seq);
    }
}

void Em20_mv_eat00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    u32 range;
    u32 chr_type;

    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->Free.em20.Jump_flg = 0;
            pEm->Free.em20.House_flg = 0;
            pEm->anim.w = ((Rnd() & 0x3F) << 16) + 0xE001F00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x80);
            break;
        case 1:
            if (G.Player.Life >= 0) {
                range = (*(s32 *)&pPl->Routine_0 & 0xFFFF0000) == 0x1020000 ? 5000 : 3500;
                if (pEm->L_pl <= range) {
                    *(s16 *)&pEm->Routine_2 = 0x100;
                } else if (G.Room_player_flg & ROOM_PL_SHOT) {
                    if (!(G.Room_enemy_flg & EM20_ROOM_FIRST_UP)) {
                        *(s16 *)&pEm->Routine_2 = 0x100;
                        G.Room_enemy_flg |= EM20_ROOM_FIRST_UP;
                    } else {
                        pEm->Routine_3 = 2;
                        pEm->Timer0 = em20_time_tbl02[Rnd() & 7];
                    }
                }
            }
            break;
        case 2:
            if (--pEm->Timer0 == 0) {
                *(s16 *)&pEm->Routine_2 = 0x100;
            }
            break;
    }
    chr_type = *pEm->pNow_seq;
    if (chr_type & (SEQ_MARK_1 | SEQ_MARK_2)) {
        pEm->Free.em20.Blood = 1;
        Set_blood_em20(pEm, 4, 0);
        if ((chr_type & SEQ_MARK_2) && !(Rnd() & 3)) {
            pEm->Free.em20.Blood = 1;
            Set_blood_em20(pEm, 4, (Rnd() & 1) + 1);
        }
    }
    Em_seq_sound(pEm);
    Spd_get(pEm, Kan, Seq, 0);
    Joint_move(pEm, Kan, Seq, 0x80);
    Add_speedXZ(pEm, 0);
}

void Em20_Move_house(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em20_mv_house00(pEm, Kan, Seq);
    } else {
        Em20_mv_house10(pEm, Kan, Seq);
    }
    Dog_rot_neck(pEm);
}

/* Step 0 in the house: animations 0x0B (moved by it) and 0x1A at random, one to four of them, then the run (step
   1). */
void Em20_mv_house00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
            pEm->anim.w = (house_mot_rnd[Rnd() & 7] << 24) + 0xF00;
            Spd_get(pEm, Kan, Seq, 0);
            Joint_move(pEm, Kan, Seq, 0x100);
            pEm->Timer2 = (Rnd() & 3) + 1;
        case 1:
            Spd_get(pEm, Kan, Seq, 0);
            if (Joint_move(pEm, Kan, Seq, 0x100)) {
                if (--pEm->Timer2 == 0) {
                    *(s16 *)&pEm->Routine_2 = 0x100;
                } else {
                    pEm->anim.w = (house_mot_rnd[Rnd() & 7] << 24) + 0xF00;
                }
            }
            if (pEm->anim.b[0] == 11) {
                Add_speedXZ(pEm, 0);
            }
            break;
    }
    Em_seq_sound(pEm);
}

void Em20_mv_house10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->Spd.v.x = 0xF0;
            pEm->Timer0 = em20_time_tbl01[Rnd() & 7];
            pEm->Timer1 = (Rnd() & 1) ? 0x7F : -0x7F;
            if (Rnd() & 1) {
                pEm->Timer1 = -pEm->Timer1;
            }
            pEm->anim.w = 0x2000F00;
        case 1:
            pEm->Cdir.y += pEm->Timer1;
            if (--pEm->Timer0 == 0) {
                pEm->Routine_3 = 2;
            }
            break;
        case 2:
            pEm->Cdir.y = (pEm->Cdir.y + pEm->Timer1) & 0xFFF;
            if (pEm->Cdir.y >= 0x780 && pEm->Cdir.y <= 0x880) {
                if ((0x1B68 >> (Rnd() & 0xF)) & 1) {
                    pEm->Routine_1 = 15;
                    *(s16 *)&pEm->Routine_2 = 1;
                } else {
                    pEm->Routine_3 = 3;
                    pEm->Timer1 = 0;
                }
            }
            break;
        case 3:
            if (pEm->Sca_info.w & SCA_HIT_WALL) {
                *(s16 *)&pEm->Routine_2 = 0;
            }
            break;
    }
    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, pEm->Timer1);
    Joint_move(pEm, Kan, Seq, 0x100);
}

void Em20_Move_rush(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_rush_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Dog_rot_neck(pEm);
}

/* Step 0 of the rush and of the leap at a wall: safe from hits, it waits while Routine_3 is 0; from 1 on it readies
   the leap for eight frames and is off at speed 280 (step 1). */
void Em20_Mv_rush00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Free.em20.Jump_flg = 0;
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
            pEm->Neck_flg |= NECK_AHEAD_Y;
            break;
        case 1:
            pEm->Routine_3 = 2;
            Jump_set(pEm, 0x41, -0x140);
            pEm->Neck_flg &= ~NECK_AHEAD_Y;
        case 2:
            Add_speedXZ(pEm, 0);
            Joint_move(pEm, Kan, Seq, 0x200);
            if (--pEm->Timer0 == 0) {
                *(s16 *)&pEm->Routine_2 = 0x100;
                pEm->Spd.v.x = 0x118;
                pEm->Free.em20.Jump_flg = 1;
                Snd_se_enem(3, pEm);
            }
            break;
    }
}

/* The leap itself, for the rush and for Em20_Move_jumpin: it cannot bite. Past the top it lands (step 2). */
void Em20_Mv_rush10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em20.No_hit = 1;
    if (Em20_Mv_jump10(pEm, Kan, Seq) < 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->anim.w = 0x15000F00;
        Joint_move(pEm, Kan, Seq, 0x100);
    }
}

/* Lands, can bite and be hit again, then runs (routine 2). */
void Em20_Mv_rush20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Em20_Mv_jump20(pEm, Kan, Seq)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Free.em20.Fix_cnt = 0;
        pEm->Free.em20.No_hit = 0;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    }
}

/* Routine 15: the leap at a wall, from the run in the house (Em20_mv_house10) or from the start
   (EM20_TYPE_WALL_LEAP). */
void Em20_Move_bodyatck(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_bodyatck_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Dog_rot_neck(pEm);
}

/* The leap at the wall: it cannot bite. Against the wall it sets Sce_free0 and halves its speed (step 3); without
   one, past the top, it lands (step 2). */
void Em20_Mv_bodyatck10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em20.No_hit = 1;
    if (Em20_Mv_jump10(pEm, Kan, Seq) < 0) {
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->anim.w = 0x15000F00;
        Joint_move(pEm, Kan, Seq, 0x100);
    }
    if (pEm->Sca_info.w & SCA_HIT_WALL) {
        *(s16 *)&pEm->Routine_2 = 0x300;
        pEm->anim.w = 0x16000F00;
        Joint_move(pEm, Kan, Seq, 0x100);
        pEm->Timer0 = 0;
        pEm->Sce_free0 = EM20_SCE_HIT_WALL;
        pEm->Spd.v.x = -(pEm->Spd.v.x >> 1);
    }
}

void Em20_Mv_bodyatck20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Em20_Mv_jump20(pEm, Kan, Seq)) {
        pEm->Routine_1 = 13;
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    }
}

/* Off the wall: falls to the ground turning a quarter round, then runs in the house again (routine 13, step 1). */
void Em20_Mv_bodyatck30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        Add_speedXYZ(pEm, 0x800, 0);
        pEm->Spd.v.y += 40;
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->Routine_3 = 1;
            pEm->Free.em20.Jump_flg = 0;
            pEm->M.t.y = pEm->Ground;
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | EM_BE_HITTABLE_LOW;
            Snd_se_enem(10, pEm);
        }
        if (pEm->anim.b[1] < 17) {
            Joint_move(pEm, Kan, Seq, 0x100);
        } else {
            pEm->Spd.v.x = 0;
        }
    } else if (Joint_move(pEm, Kan, Seq, 0x100)) {
        pEm->Routine_1 = 13;
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    }
    if (pEm->Timer0 < 0x400) {
        pEm->Cdir.y += 0x100;
        pEm->Timer0 += 0x100;
    }
}

void Em20_Move_jumpin(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_jumpin_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

void Em20_Mv_jumpin00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (!(pEm->Routine_3 & 0xF)) {
        pEm->Routine_3 = 1;
        Jump_set(pEm, 0x41, -0x140);
        pEm->Free.em20.Outside = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg &= ~NECK_AHEAD_Y;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    }
    Add_speedXZ(pEm, 0);
    Joint_move(pEm, Kan, Seq, 0x200);
    if (--pEm->Timer0 == 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Spd.v.x = 0x118;
        pEm->Free.em20.Jump_flg = 1;
        Snd_se_enem(3, pEm);
    }
}

/* Lands in the room: on the player's floor from now on, can bite and be hit, then runs (routine 2). */
void Em20_Mv_jumpin20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->M.t.y + pEm->Atd[0].Ofs_y <= pEm->M.t.y) { /* always: Ofs_y is -1000 or -500 */
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
    }
    if (Em20_Mv_jump20(pEm, Kan, Seq)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Free.em20.Fix_cnt = 0;
        pEm->Free.em20.No_hit = 0;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->nFloor = G.Player.nFloor;
    }
}

void Em20_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (!(pEm->Free.em20.Combo_flg & EM20_COMBO_AGAIN)) {
        em20_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    } else {
        Em20_Dmg_combo(pEm, Kan, Seq);
    }
}

void Em20_Dmg_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    dmg_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* A hit throws it the way the player faces, give or take dir_hosei: at half its speed in the air (step 1), at 240
   on the ground (step 2). Hit again before it is up (Combo_flg), Em20_Dmg_combo00 takes over. */
void Em20_Dmg_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    pEm->Timer0 = (G.Player.Cdir.y & 0xFFF) - (pEm->Cdir.y & 0xFFF);
    pEm->Timer0 += dir_hosei[Rnd() & 7];
    pEm->Neck_flg |= NECK_AHEAD_Y;
    pEm->Type &= ~EM_TYPE_AIM_LAST;
    if (pEm->Routine_0 == 2) {
        Snd_se_enem(1, pEm);
    }
    if (pFp->Combo_flg != 0 && pFp->House_flg == 0) {
        pFp->Combo_flg |= EM20_COMBO_AGAIN;
        Em20_Dmg_combo00(pEm, Kan, Seq);
        return;
    }
    if (pFp->Jump_flg != 0) {
        *(s16 *)&pEm->Routine_2 = 0x100;
        pEm->Spd.v.x >>= 1;
    } else {
        *(s16 *)&pEm->Routine_2 = 0x200;
        pEm->Spd.v.x = 240;
        Set_dmghit(pEm, 0);
    }
    pFp->Em_next = 0;
    pEm->anim.w = 0x11000700;
    pEm->Free.em20.Combo_flg = EM20_COMBO_THROWN;
    pEm->Timer1 = 0x200;
    Joint_move(pEm, Kan, Seq, 0x200);
    pFp->Blood = 1;
    Set_blood_em20(pEm, 0, 0);
}

/* Thrown through the air until it lands: then it lies (step 2), or two times in sixteen is up at once (step 3), if
   alive, hit only once and not in the house. */
void Em20_Dmg_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    Add_speedXYZ(pEm, pEm->Timer0, 0);
    pEm->Spd.v.y += 40;
    if (pEm->M.t.y >= pEm->Ground) {
        pEm->M.t.y = pEm->Ground;
        pEm->Timer1 = 0x200;
        pFp->Jump_flg = 0;
        pFp->Em_next = 1;
        Set_dmghit(pEm, 0);
        if (((0x404 >> (Rnd() & 0xF)) & 1) && !(pFp->Combo_flg & EM20_COMBO_AGAIN) && pEm->Life >= 0 &&
            pFp->House_flg == 0) {
            Snd_se_enem(10, pEm);
            *(s16 *)&pEm->Routine_2 = 0x300;
        } else {
            Snd_se_enem(11, pEm);
            *(s16 *)&pEm->Routine_2 = 0x200;
        }
    }
    if (pEm->anim.b[1] != 3) {
        Joint_move(pEm, Kan, Seq, 0x200);
    }
}

/* Slides to a stop, lies, gets up (animations 0x12 and 7) and stands to be hit again. Then it threatens the target
   if it faces it (routine 5), else steps back (6); in the house it runs again (13). */
void Em20_Dmg_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pPl;

    if (pEm->Free.em20.Target_pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Free.em20.Em_next == 0) {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
    }
    if (Joint_move(pEm, Kan, Seq, pEm->Timer1)) {
        switch (pEm->Routine_3) {
            case 0:
                pEm->Routine_3 = 1;
                pEm->Free.em20.Combo_flg = (pEm->Free.em20.Combo_flg & (EM20_COMBO_HIT_LYING | EM20_COMBO_AGAIN)) |
                    EM20_COMBO_LYING;
                pEm->anim.w = (pEm->anim.b[2] << 8) + 0x12000000;
                break;
            case 1:
                pEm->Routine_3 = 2;
                pEm->anim.w = 0x7000F00;
                pEm->Timer1 = 0x100;
                break;
            case 2:
                Set_dmghit(pEm, 1);
                pEm->Type &= ~EM_TYPE_AIM_LAST;
                pEm->Free.em20.Combo_flg = 0;
                pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
                if (pEm->Free.em20.House_flg != 0) {
                    *(s32 *)&pEm->Routine_0 = 0x10D0100;
                } else if (!Goto00_ck(pEm, pPl->M.t.x, pPl->M.t.z, 0x200)) {
                    *(s32 *)&pEm->Routine_0 = 0x1050000;
                } else {
                    *(s32 *)&pEm->Routine_0 = 0x1060000;
                }
                break;
        }
    }
}

/* Up at once from the landing (animation 0x16 from frame 15), then runs (routine 2). */
void Em20_Dmg_nml30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x160F0300;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    }
    if (Joint_move(pEm, Kan, Seq, 0x400)) {
        Set_dmghit(pEm, 1);
        pEm->Free.em20.Combo_flg = 0;
        *(s32 *)&pEm->Routine_0 = 0x1020000;
    }
}

/* Once: a new Life and D_life_u, _c and _d of 13 as at the start, but it can neither be shot at nor hit. */
void Em20_Dmg_nml40(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        pEm->Life = ((G.System_flg & SYS_EASY) ? Em20_life_easy[Rnd() & 0xF]
                                                          : Em20_life[Rnd() & 0xF]) + (Rnd() & 3);
        pEm->D_life_d = 0xD;
        pEm->D_life_c = 0xD;
        pEm->D_life_u = 0xD;
        pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
    }
}

void Em20_Dmg_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    dmg_combo_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Set_blood_em20(pEm, Rnd() & 0xF, 0);
    Set_blood_em20(pEm, Rnd() & 0xF, 0);
    Set_blood_em20(pEm, Rnd() & 0xF, 5);
}

void Em20_Dmg_combo00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    if (pEm->Routine_1 == 15 || pEm->Routine_1 == 18) {
        pFp->Blood += 3;
        if (!(Rnd() & 3)) {
            pFp->Blood++;
            Set_blood_em20(pEm, Rnd() & 0xF, (Rnd() & 1) | 2);
        }
    } else {
        pFp->Blood = 1;
        Set_blood_em20(pEm, 0, 0);
        Snd_se_enem(1, pEm);
    }
    if ((pFp->Combo_flg & ~EM20_COMBO_AGAIN) == EM20_COMBO_THROWN) {
        if (pFp->Jump_flg != 0) {
            *(s16 *)&pEm->Routine_2 = 0x100;
        } else {
            *(s16 *)&pEm->Routine_2 = 0x200;
        }
    } else {
        *(s16 *)&pEm->Routine_2 = 0x301;
        if (!(pFp->Combo_flg & EM20_COMBO_HIT_LYING)) {
            pEm->anim.w = (pEm->anim.b[2] << 8) + 0x12000000;
            Snd_se_enem(1, pEm);
            pFp->Combo_flg |= EM20_COMBO_HIT_LYING;
        }
        pEm->Timer2 = 0;
        pFp->Em_next = 1;
    }
    pEm->Timer1 = 0;
}

/* Hit again in the air: a push and a turn at random, then falls on (Em20_Dmg_nml10). */
void Em20_Dmg_combo10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_3 == 0) {
        pEm->Routine_3 = 1;
        Add_speedXZ(pEm, pEm->Timer0 + Rnd() * 2 - 0x100);
        pEm->Cdir.y += Rnd() - 0x80;
    }
    Em20_Dmg_nml10(pEm, Kan, Seq);
}

/* Hit again as it slides: a turn at random, slows to a stop, then lies (step 3). */
void Em20_Dmg_combo20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    if (pFp->Em_next == 0) {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
        if (pEm->Routine_3 == 0) {
            pEm->Routine_3 = 1;
            pEm->Cdir.y += Rnd() - 0x80;
        }
    }
    if (Joint_move(pEm, Kan, Seq, pEm->Timer1)) {
        *(s16 *)&pEm->Routine_2 = 0x300;
        pFp->Combo_flg = (pFp->Combo_flg & (EM20_COMBO_HIT_LYING | EM20_COMBO_AGAIN)) | EM20_COMBO_LYING;
        pEm->Timer2 = 0;
        pEm->anim.w = (pEm->anim.b[2] << 8) + 0x12000000;
    }
}

/* Hit again as it lies: a push and a turn at random, but for damage 12, then lies and gets up (Em20_Dmg_nml20). */
void Em20_Dmg_combo30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Timer2 == 0) {
        pEm->Timer2 = 1;
        if (pEm->Routine_1 != 12) {
            pEm->Spd.v.x = 40;
            Add_speedXZ(pEm, pEm->Timer0);
            pEm->Cdir.y += Rnd() - 0x80;
        }
    }
    Em20_Dmg_nml20(pEm, Kan, Seq);
    if (pEm->Routine_3 >= 2) {
        pEm->Free.em20.Combo_flg &= ~EM20_COMBO_HIT_LYING;
    }
}

void Em20_Dmg_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;

    pEm->Free.em20.Blood = 2 - pEm->Damage_no / 3;
    for (i = 0; i < pEm->Free.em20.Blood; i++) {
        Set_blood_em20(pEm, Rnd() & 0xF, 8);
    }
    pEm->Routine_1 = 1;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

void Em20_Dmg_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;

    pEm->Free.em20.Blood = 4 - pEm->Damage_no / 3;
    for (i = 0; i < pEm->Free.em20.Blood; i++) {
        Set_blood_em20(pEm, Rnd() & 0xF, 8);
    }
    pEm->Routine_1 = 1;
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

void Em20_Dmg_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 d0 = Rnd() & 0xF;

    pEm->pSin_parts_ptr[d0].Poly_rgb.w = 0x3F2F;
    pEm->Free.em20.Blood = 1;
    Set_blood_em20(pEm, d0, 9);
    pEm->Routine_1 = 1;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

/* Damage by electricity: the plain damage, with a spark on a random part at the start and two every third frame. */
void Em20_Dmg_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em20_Dmg_nml00(pEm, Kan, Seq);
        pEm->Free.em20.Blood = 8;
        Set_blood_em20(pEm, Rnd() & 0xF, 11);
        pEm->Timer3 = 0;
    }
    Em20_Dmg_nml(pEm, Kan, Seq);
    if (++pEm->Timer3 % 3 == 0) {
        Set_blood_em20(pEm, Rnd() & 0xF, 11);
        Set_blood_em20(pEm, Rnd() & 0xF, 11);
    }
}

void em20_damage_launch(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    gEm20DamageLaunchTbl[pEm->Routine_2](pEm, Kan, Seq);
}

void em20_damage_launch_start(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if ((pEm->Be_flg & (EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH)) && pEm->Free.em20.Jump_flg == 0) {
        pEm->Free.em20.Jump_flg = 1;
        pEm->Spd.v.y = -140;
        pEm->Spd.v.x = 240;
    }
    Em20_Dmg_nml00(pEm, Kan, Seq);
}

/* The hit box and the heights it can be shot at (EM_BE_HITTABLE_ALL's three): 500 for Type 0, a dog knocked
   down, else 1000, standing. */
void Set_dmghit(ENEMY_WORK *pEm, u32 Type) {
    if (Type == 0) {
        pEm->Atd[0].Ofs_y = -500;
        pEm->Atd[0].At_h = 500;
        pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH)) | EM_BE_HITTABLE_LOW;
    } else {
        pEm->Atd[0].Ofs_y = -1000;
        pEm->Atd[0].At_h = 1000;
        pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    }
}

void Em20_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    em20_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

/* Its first frame depends on the damage's number (die_nml_init), the rest is die_nml_tbl's. */
void Em20_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        die_nml_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
    } else {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
}

/* Counts it among the killed and throws it as a hit does (Em20_Dmg_nml00), with sound 7 unless No_voice is set. One
   that lay already is not pushed. */
void Em20_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 tmp;

    Em_dead_flg_on(pEm);
    tmp = pEm->Free.em20.Combo_flg & EM20_COMBO_STATE_MASK;
    pEm->Free.em20.Combo_flg = 0;
    Em20_Dmg_nml00(pEm, Kan, Seq);
    if (pEm->Free.em20.No_voice == 0) {
        Snd_se_enem(7, pEm);
    }
    if (tmp == 2) {
        pEm->Spd.v.x = 0;
    }
}

/* Slides to a stop and lies (animation 0x12), then is dead (Routine_0 7). */
void Em20_Die_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em20.Em_next == 0) {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
    }
    if (Joint_move(pEm, Kan, Seq, pEm->Timer1)) {
        if (pEm->Routine_3 == 0) {
            pEm->Routine_3 = 1;
            pEm->anim.w = (pEm->anim.b[2] << 8) + 0x12000000;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x7000000;
        }
    }
}

void Em20_Die_bang(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_bang_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Set_blood_em20(pEm, 3, 0);
    Set_blood_em20(pEm, 2, 0);
    Set_blood_em20(pEm, 2, (Rnd() & 1) + 1);
}

/* Killed in its leap at the target (Bang_ok), three times in four it bursts: Set_head_bomb, and the player starts
   its damage routine. Else, or with Damage_no 3 or more, it dies as Em20_Die_nml00. */
void Em20_Die_bang00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    if (pFp->Jump_flg == 0 || pFp->Bang_ok == 0 || !(Rnd() & 5) || pEm->Damage_no >= 3) {
        pEm->Routine_1 = 1;
        Em20_Die_nml00(pEm, Kan, Seq);
        return;
    }
    Em_dead_flg_on(pEm);
    *(s16 *)&pEm->Routine_2 = 0x100;
    Set_head_bomb(pEm);
    if (pEm->Free.em20.Target_pl == 0) {
        Em20_Pl_to_dmg(0, Cdir_ck(pEm, (ENEMY_WORK *)&G.Player));
    }
    pEm->Free.em20.Blood = 18;
    pEm->anim.w = 0x11000700;
    Joint_move(pEm, Kan, Seq, 0x200);
}

/* Throws the seven parts of bang_parts_no forward and up (Free.bomb), with OPTION_VIOLENCE_HIGH only, and turns the
   neck off. */
void Set_head_bomb(ENEMY_WORK *pEm) {
    u32 i;
    PARTS_W *pP_ptr;

    pEm->Neck_flg |= NECK_OFF;
    for (i = 0; i < 7; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[bang_parts_no[i]];
        pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
        pP_ptr->Free.bomb.V0_x = pEm->Cdir.y;
        pP_ptr->Free.bomb.Cnt0 = 0;
        pP_ptr->Free.bomb.V0_z = 800;
        pP_ptr->Free.bomb.V0_y = -150;
        pP_ptr->Free.bomb.G = 10;
        pP_ptr->Free.bomb.Gxz = -100;
        pP_ptr->Poly_rgb.w = 0x101040;
    }
}

/* What is left falls, stopped short within 1400 of the player, lies (animation 0x12) and is dead (Routine_0 7). */
void Em20_Die_bang10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM20_FREE *pFp = &pEm->Free.em20;

    Add_speedXYZ(pEm, 0, 0);
    if (pFp->Jump_flg != 0) {
        if (pEm->Routine_3 == 0 && pEm->L_pl < 1400) {
            pEm->Spd.v.x = 0;
            pEm->Routine_3 = 1;
        }
        pEm->Spd.v.y += 40;
        if (pEm->M.t.y >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
            pEm->Spd.v.y = 0;
            pFp->Jump_flg = 0;
            pEm->Routine_3 = 0;
        }
        if (pEm->anim.b[1] != 3) {
            Joint_move(pEm, Kan, Seq, 0x200);
        }
    } else if (Joint_move(pEm, Kan, Seq, 0x200)) {
        if (pEm->Routine_3 == 0) {
            pEm->Routine_3 = 1;
            pEm->anim.w = (pEm->anim.b[2] << 8) + 0x12000000;
        } else {
            *(s32 *)&pEm->Routine_0 = 0x7000000;
        }
    }
}

void Em20_Die_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_gnml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Set_blood_em20(pEm, 3, 0);
    Set_blood_em20(pEm, 2, 0);
    Set_blood_em20(pEm, 2, (Rnd() & 1) + 1);
}

void Em20_Die_gnml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 d0;
    PARTS_W *pP_ptr;

    if (pEm->Routine_1 == 9 && pEm->Damage_no >= 3) {
        Em20_Die_nml00(pEm, Kan, Seq);
        return;
    }
    pEm->Free.em20.No_voice = 1;
    Em20_Die_nml00(pEm, Kan, Seq);
    Set_head_bomb(pEm);
    if (pEm->Routine_1 == 9) {
        pEm->Free.em20.Blood = 1;
        d0 = Rnd() & 0xF;
        pP_ptr = pEm->pSin_parts_ptr + d0;
        if (!(pP_ptr->Be_flg & PARTS_BE_THROWN)) {
            Set_blood_em20(pEm, d0, 7);
        }
    }
    pEm->Free.em20.Blood = 18;
}

void Em20_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    Em20_Die_nml00(pEm, Kan, Seq);
    if (pEm->Damage_no < 3 || pEm->Routine_1 == 0x10) {
        pEm->Free.em20.Blood = 6;
        for (i = 0; i < 6; i++) {
            Set_blood_em20(pEm, Rnd() & 0xF, 7);
        }
        for (i = 0; i < 17; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x202020;
        }
    }
}

void Em20_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    Em20_Die_nml00(pEm, Kan, Seq);
    if (pEm->Damage_no < 3) {
        for (i = 0; i < 17; i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb.w = 0x3F2F;
        }
        pEm->Free.em20.Blood = 2;
        Set_blood_em20(pEm, Rnd() & 7, 9);
        Set_blood_em20(pEm, (Rnd() & 7) | 8, 0xA);
    }
}

void Em20_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_spark_tbl[pEm->Routine_2](pEm, Kan, Seq);
    if (++pEm->Timer3 & 1) {
        Set_blood_em20(pEm, Rnd() & 0xF, 11);
        Set_blood_em20(pEm, Rnd() & 0xF, 11);
    }
}

void Em20_Die_spark00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    PARTS_W *pP_ptr;

    Em20_Die_nml00(pEm, Kan, Seq);
    for (i = 0; i < 17; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb.w = 0x3F203F;
    }
    pEm->Free.em20.Blood = 0x14;
    pEm->Timer3 = 0;
    Set_blood_em20(pEm, Rnd() & 0xF, 0xB);
    Set_blood_em20(pEm, Rnd() & 0xF, 0xC);
    Set_blood_em20(pEm, 1, 0xC);
}

void Em20_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em20_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 == 0) {
        pEm->Routine_1 = 1;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    }
    Em20_Blood_move(pEm);
}

/* The dead dog's shadow plane in the blood's colour: it grows for 90 frames. */
void Em20_Blood_move(ENEMY_WORK *pEm) {
    EM20_FREE *pFp = &pEm->Free.em20;
    KAGE_WORK *pKage = pEm->pKage_work;

    switch (pFp->Kage_routine) {
        case 0:
            pFp->Kage_routine = 1;
            Kage_work_color_set(pKage, G.blood_color);
            pEm->Timer3 = 90;
        case 1:
            pKage->Half_x += 8;
            pKage->Half_z += 8;
            if (--pEm->Timer3 == 0) {
                pFp->Kage_routine = 2;
            }
            break;
        case 2:
            break;
    }
}

/* The player's death in the dog's hold (G.pPldie_Em): plays animation 0 once, placed from it half a turn round, on
   the ground. */
void Pldie_Em120(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_1) {
        case 0:
            pEm->Routine_1 = 1;
            pEm->anim.w = 0x1F00;
            pEm->Neck_flg |= NECK_OFF;
            break;
        case 1:
            pEm->Cdir.y += 0x800;
            Null_pos_set(pEm, Kan, Seq, 0);
            pEm->Cdir.y -= 0x800;
            pEm->M.t.y = pEm->Ground;
            if (Joint_move(pEm, Kan, Seq, 0x80)) {
                pEm->Routine_1 = 2;
            }
            break;
    }
}

/* Turns the neck's two parts, 2 and 3, toward pEnemy_ptr. */
void Dog_rot_neck(ENEMY_WORK *pEm) {
    pEm->Neck_no = 2;
    Rot_neck_em(pEm, pEm->Cdir.y);
    pEm->Neck_no = 3;
    Rot_neck_em(pEm, pEm->Cdir.y);
    pEm->Neck_no = 2;
}

/* Adds g to the forward speed, up to limit. */
void Rate_speed_up(ENEMY_WORK *pEm, s32 g, s32 limit) {
    if (pEm->Spd.v.x < limit) {
        pEm->Spd.v.x += g;
        if (pEm->Spd.v.x > limit) {
            pEm->Spd.v.x = limit;
        }
    }
}

/* Takes g from the forward speed, down to limit. */
void Rate_speed_down(ENEMY_WORK *pEm, s32 g, s32 limit) {
    if (pEm->Spd.v.x > limit) {
        pEm->Spd.v.x -= g;
        if (pEm->Spd.v.x < limit) {
            pEm->Spd.v.x = limit;
        }
    }
}

/* Picks the running animation for the turn d_tmp, one for each side and one for straight on (0), blended in over 15
   frames unless a blend of 7 or more is still running. */
void Set_run_motion(ENEMY_WORK *pEm, s16 d_tmp) {
    u8 t_tmp = mot_tbl[d_tmp == 0 ? 1 : (d_tmp > 0) * 2];

    if (pEm->anim.b[0] != t_tmp) {
        pEm->anim.b[0] = t_tmp;
        if (pEm->anim.b[2] < 7) {
            pEm->anim.b[2] = 15;
        }
    }
}

/* Whether to attack the target: 1 yes, 0 it is 4000 off or on another floor, -1 not in front, -4 held already. -2:
   it is dead, or down to 20 life with its back turned while Stress is under 600. */
s32 Atck_range_ck(ENEMY_WORK *pEm) {
    EM20_FREE *pFp = &pEm->Free.em20;
    ENEMY_WORK *pTg;
    s32 dist;

    if (pFp->Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pTg->Life < 0) {
        return -2;
    }
    if (pFp->Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    if (dist >= 4000) {
        return 0;
    }
    if (pTg->nFloor != pEm->nFloor) {
        return 0;
    }
    if (Dir_pos_ck(&pEm->M.t, &pTg->M.t, pEm->Cdir.y, 0x100)) {
        return -1;
    }
    if (pTg->Damage_cnt & DAMAGE_NO_HIT) {
        return -4;
    }
    if (pTg->Life > 20) {
        return 1;
    }
    if (!Cdir_ck(pEm, pTg)) {
        return 1;
    }
    if (pFp->Stress < 600) {
        return -2;
    }
    return 1;
}

/* Tests the leap's bite, once, on the player (pl set: the partner): part 4 within 1000 of it, 700 at 20 life or
   less. Its damage is 20. Returns Hit_type: 0 no hit, 1 a hit, 2 a player bitten to death from the front, whom it
   holds. */
s32 hit_ck_main_em20(ENEMY_WORK *pEm, s32 pl) {
    ENEMY_WORK *pPl;
    s32 range;
    s32 r;
    EM20_FREE *pFp;
    PARTS_W *pPt;

    pPt = pEm->pSin_parts_ptr;
    pPt += 4;
    pFp = &pEm->Free.em20;
    if (pl != 0) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    range = 700;
    if (pPl->Life > 20) {
        range = 1000;
    }
    if (pFp->Hit_type == 0) {
        if (!(pPl->Damage_cnt & DAMAGE_NO_HIT) && L_pos_ckXZ(&pPl->M.t, &pPt->Workm.t, range) != 0
            && pEm->Ground - 1800 < pEm->M.t.y && pPl->nFloor == pEm->nFloor) {
            pFp->Stress = 0;
            if (pl == 0) {
                r = Pl_life_down(0x14, 0);
            } else {
                r = Spl_life_down(pEm, 0x14, 0);
            }
            if (r == PL_LIFE_DEAD && !Cdir_ck(pEm, pPl) && pFp->Target_pl == 0 && pPl->Id != 0xF) {
                pFp->Hit_type = r;
                pEm->Spd.v.x = 0;
                pPl->Damage_cnt = DAMAGE_NO_HIT | 0x7F;
                pPl->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
                pPl->Cdir.y = pEm->Cdir.y + 0x800;
                G.System_flg &= ~SYS_PL_DEAD;
                pEm->Damage_cnt |= DAMAGE_NO_HIT;
            } else {
                *(s16 *)&pEm->Routine_2 = 0x300;
                pFp->Hit_type = 1;
                if (pPl->Life >= 0) {
                    Em20_Pl_to_dmg(pl, Cdir_ck(pEm, pPl));
                } else {
                    Em20_Pl_to_die(pl);
                    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
                }
            }
        }
    }
    return pFp->Hit_type;
}

/* hit_ck_main_em20 on the player, then on the partner if there is one. Always 0 while No_hit is set. */
s32 Atck_hit_ck_em20(ENEMY_WORK *pEm) {
    if (pEm->Free.em20.No_hit != 0) {
        return 0;
    }
    if (hit_ck_main_em20(pEm, 0)) {
        return pEm->Free.em20.Hit_type;
    }
    if ((G.Status_flg & STATUS_PARTNER) && hit_ck_main_em20(pEm, 1)) {
        return pEm->Free.em20.Hit_type;
    }
    return 0;
}

/* Starts effect blood_id_tbl[type] at a part of the dog, or of the player for type 4, while Blood lasts; each takes
   one from Blood. BLOOD_ON_PART in the entry's Id hangs it from the part's matrix, else it starts at the part's
   place. */
void Set_blood_em20(ENEMY_WORK *pEm, u8 parts, u8 type) {
    EM20_FREE *pFp = &pEm->Free.em20;
    EM20_BLOOD_TBL *tbl;
    ENEMY_WORK *pTg;
    PARTS_W *pP_ptr;
    s32 dir;
    s32 r;
    s32 Id;
    SVECTOR Sv;

    if (pFp->Blood != 0) {
        tbl = &blood_id_tbl[type];
        if (type == 4) {
            pTg = (ENEMY_WORK *)&G.Player;
        } else {
            pTg = pEm;
        }
        r = Rnd();
        pP_ptr = pTg->pSin_parts_ptr;
        pP_ptr += parts & 0x7F;
        dir = pTg->Cdir.y + (r & (tbl->Dir * 2 - 1)) - tbl->Dir;
        Id = tbl->Id & BLOOD_ESP_NO_MASK;
        if (tbl->Id & BLOOD_ON_PART) {
            Sv.x = 0;
            Sv.y = 0;
            Sv.z = 0;
            Esp_call((Id << 24) | (tbl->Type << 16) | tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
        } else {
            Sv.x = pP_ptr->Workm.t.x;
            Sv.y = pP_ptr->Workm.t.y;
            Sv.z = pP_ptr->Workm.t.z;
            Esp_call((Id << 24) | (tbl->Type << 16) | tbl->Zoom, dir, &gIdentityMatrix, &Sv);
        }
        pFp->Blood--;
    }
}

/* Puts the player (pl set: the partner) in its damage routine, number 2 or 3 by dir, safe from other hits
   meanwhile. */
void Em20_Pl_to_dmg(u32 pl, u8 dir) {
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

/* Starts the death routine of the player (pl set: the partner). */
void Em20_Pl_to_die(u32 pl) {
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

/* The player went to another floor. */
void Ck_Floor(ENEMY_WORK *pEm) {
    if (G.Player.nFloor != pEm->nFloor) {
        pEm->Routine_1 = 9;
        *(s16 *)&pEm->Routine_2 = 0;
        G.Room_enemy_flg &= ~EM20_ROOM_ATTACK;
    }
}

/* Goes to Em20_Move_died once a dog's killing hold has set EM20_ROOM_PL_DIED. */
void Ck_Died(ENEMY_WORK *pEm) {
    if (G.Room_enemy_flg & EM20_ROOM_PL_DIED) {
        pEm->Routine_1 = 11;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

// returns the object to target: G.Player, or pEnemy[1] when the tests below pass; Target_pl says which
ENEMY_WORK *Get_target_pl_em20(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;

    pEm->Free.em20.Target_pl = 0;
    if (G.Status_flg & STATUS_PARTNER) {
        if ((pEm->L_spl & L_SPL_RANK_MASK) == L_SPL_NEAREST) {
            pTg = G.pEnemy[1];
            pEm->Free.em20.Target_pl = 1;
        }
        if ((pEm->L_spl & L_SPL_RANK_MASK) == L_SPL_SECOND && (pEm->L_spl & L_SPL_DIST_MASK) < pEm->L_pl &&
            G.pEnemy[1]->Life >= 0x15) {
            pTg = G.pEnemy[1];
            pEm->Free.em20.Target_pl = 1;
        }
    }
    return pTg;
}
