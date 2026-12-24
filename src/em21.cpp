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
#include "em21.h"
#include "em_life.h"

void Em21_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_wait_i(ENEMY_WORK *pEm);
void Em21_br_go_wait_i(ENEMY_WORK *pEm);
void Em21_mv_go_wait_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_take_off_i(ENEMY_WORK *pEm);
void Em21_mv_take_off_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_glide_i(ENEMY_WORK *pEm);
void Em21_mv_glide_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_flight_i(ENEMY_WORK *pEm);
void Em21_mv_flight_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_up_i(ENEMY_WORK *pEm);
void Em21_mv_up_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_down_i(ENEMY_WORK *pEm);
void Em21_mv_down_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_landing_i(ENEMY_WORK *pEm);
void Em21_mv_landing_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_quick_turn_i(ENEMY_WORK *pEm);
void Em21_br_jump_i(ENEMY_WORK *pEm);
void Em21_mv_jump_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_fall_i(ENEMY_WORK *pEm);
void Em21_mv_fall_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_crash_f_i(ENEMY_WORK *pEm);
void Em21_mv_crash_f_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_crash_i(ENEMY_WORK *pEm);
void Em21_mv_crash_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_peck_f_i(ENEMY_WORK *pEm);
void Em21_mv_peck_f_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_br_peck_i(ENEMY_WORK *pEm);
void Em21_mv_peck_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dm03(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_sce_wait(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_sce_rush(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_sce_crash(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dead_normal(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dead_bomb(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dead_bow(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_dead_instant(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em21_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

ObjMoveFunc Em21_routine_0[] = {
    Em21_Init,
    Em21_Move,
    Em21_Damage,
    Em21_Damage,
    Em21_Scenario,
    NULL,
    NULL,
    Em21_Dead,
};

ObjFunc Em21_indoor_br[] = {
    Em21_br_wait_i,
    Em21_br_go_wait_i,
    Em21_br_take_off_i,
    Em21_br_glide_i,
    Em21_br_flight_i,
    Em21_br_up_i,
    Em21_br_down_i,
    Em21_br_landing_i,
    Em21_br_quick_turn_i,
    Em21_br_jump_i,
    Em21_br_fall_i,
    Em21_br_crash_f_i,
    Em21_br_crash_i,
    Em21_br_peck_f_i,
    Em21_br_peck_i,
};

ObjMoveFunc Em21_indoor_mv[] = {
    Em21_mv_wait_i,
    Em21_mv_go_wait_i,
    Em21_mv_take_off_i,
    Em21_mv_glide_i,
    Em21_mv_flight_i,
    Em21_mv_up_i,
    Em21_mv_down_i,
    Em21_mv_landing_i,
    Em21_mv_quick_turn_i,
    Em21_mv_jump_i,
    Em21_mv_fall_i,
    Em21_mv_crash_f_i,
    Em21_mv_crash_i,
    Em21_mv_peck_f_i,
    Em21_mv_peck_i,
};

ObjFunc Em21_outdoor_br[] = {
    Em21_br_wait_i,
    Em21_br_go_wait_i,
    Em21_br_take_off_i,
    Em21_br_glide_i,
    Em21_br_flight_i,
    Em21_br_up_i,
    Em21_br_down_i,
    Em21_br_landing_i,
    Em21_br_quick_turn_i,
    Em21_br_jump_i,
    Em21_br_fall_i,
    Em21_br_crash_f_i,
    Em21_br_crash_i,
    Em21_br_peck_f_i,
    Em21_br_peck_i,
};

ObjMoveFunc Em21_outdoor_mv[] = {
    Em21_mv_wait_i,
    Em21_mv_go_wait_i,
    Em21_mv_take_off_i,
    Em21_mv_glide_i,
    Em21_mv_flight_i,
    Em21_mv_up_i,
    Em21_mv_down_i,
    Em21_mv_landing_i,
    Em21_mv_quick_turn_i,
    Em21_mv_jump_i,
    Em21_mv_fall_i,
    Em21_mv_crash_f_i,
    Em21_mv_crash_i,
    Em21_mv_peck_f_i,
    Em21_mv_peck_i,
};

ObjMoveFunc Em21_dm[] = {
    Em21_dm00,
    Em21_dm00,
    Em21_dm00,
    Em21_dm00,
    Em21_dm00,
    Em21_dm01,
    Em21_dm01,
    Em21_dm03,
    Em21_dm03,
    Em21_dm01,
    Em21_dm01,
    Em21_dm01,
    Em21_dm02,
    Em21_dm00,
    Em21_dm00,
    Em21_dm00,
    Em21_dm00,
    Em21_dm01,
    Em21_dm00,
};

ObjMoveFunc Em21_sce_mv[] = {
    Em21_sce_wait,
    Em21_sce_rush,
    Em21_sce_crash,
};

ObjMoveFunc Em21_dead_mv[] = {
    Em21_dead_normal,
    Em21_dead_bomb,
    Em21_dead_bow,
    Em21_dead_instant,
};

ObjMoveFunc Pldamage_Em21_tbl[] = {
    Em21_pldm00,
};

/* Each frame unless G.Stop_flg halts it: EM21_ST_SEES_PLAYER says whether the line to the player is clear of walls,
   the hit box is raised by 350 within 900 of the player, then the routine, the shadow, the flags, objects and
   walls. */
void Em121(ENEMY_WORK *pEm) {
    static s32 D0; // never used
    Vec3i Vec0;
    Vec3i Vec1;

    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        Vec0.x = pEm->M.t.x;
        Vec0.y = pEm->M.t.y;
        Vec0.z = pEm->M.t.z;
        Vec1.x = G.Player.M.t.x;
        Vec1.y = G.Player.M.t.y;
        Vec1.z = G.Player.M.t.z;
        if (Sca_ck_line(&Vec0, &Vec1, SCA_ID_STOPS_ENEMIES | SCA_ID_STOPS_PLAYER, 0)) {
            pEm->Free.em21.flags.h.lo &= ~EM21_ST_SEES_PLAYER;
        } else {
            pEm->Free.em21.flags.h.lo |= EM21_ST_SEES_PLAYER;
        }
        if (pEm->L_pl < 900) {
            pEm->Atd[0].Ofs_y = -350;
        } else {
            pEm->Atd[0].Ofs_y = 0;
        }
        Em21_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Em21_kage_set(pEm);
        Em21_lock_off_ck(pEm);
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
    }
}

/* The shadow's size by the height over the ground: 400 up to 250 above it, smaller from there. Not once dead. */
void Em21_kage_set(ENEMY_WORK *pEm) {
    s32 D0;

    if (pEm->Routine_0 != 7) {
        D0 = pEm->Ground - pEm->M.t.y;
        if (D0 - 250 > 0) {
            D0 = 360000 / ((D0 + 1550) >> 1);
            *(s32 *)&pEm->pKage_work->Half_x = D0 | (D0 << 16);
            return;
        }
        *(s32 *)&pEm->pKage_work->Half_x = 0x01900190;
    }
}

void Em21_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *part;

    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    pEm->Life = 10;
    pEm->Free.w[0] = 0;
    pEm->Free.w[1] = 0;
    pEm->Free.w[2] = 0;
    pEm->Free.w[3] = 0;
    pEm->Free.w[4] = 0;
    pEm->Free.w[5] = 0;
    pEm->Free.w[6] = 0;
    pEm->Free.w[7] = 0;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->anim.w = 0;
    Joint_move(pEm, Kan, Seq, 0x200);
    pEm->Neck_no = 8;
    pEm->Neck_flg = 0;
    part = &pEm->pSin_parts_ptr[2];
    part->Free.neck.Add_dir_y = 0x60;
    part->Free.neck.Add_dir_z = 0x60;
    part->Free.neck.L_rot_y = 0x200;
    part->Free.neck.N_rot_y = 0;
    part->Free.neck.N_rot_z = 0;
    part->Free.neck.L_rot_z = 0x138;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -350;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_h = 530;
    Em21_atd_set(pEm, 350);
    pEm->Eff_at_r = 300;
    pEm->Ground = Sca_get_ground(&pEm->M.t, 250, SCA_ID_STOPS_ENEMIES, 0);
    Kage_work_set(&pEm->pKage_work, 0, 0xC800C8, 0, &pEm->M.t);
    pEm->Be_flg |= EM_BE_HITTABLE_MIDDLE;
    if (pEm->Type & EM_TYPE_NO_TARGET) {
        pEm->Routine_0 = 4;
        pEm->Type &= ~EM_TYPE_NO_TARGET;
        pEm->Routine_1 = pEm->Type & EM21_TYPE_SCENE_MASK;
        pEm->Free.em21.flags.h.lo |= EM21_ST_WAIT_TIMED;
        Em21_routine_0[pEm->Routine_0](pEm, Kan, Seq);
    }
    if (pEm->Type & EM21_TYPE_FLIES_IN) {
        pEm->Damage_cnt = DAMAGE_NO_HIT;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    }
    G.pPldamage_Em[0x11] = Pldamege_Em121;
}

void Em21_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Flg = 0;

    if (pEm->Free.em21.Idly_cnt == 0 && !(Rnd() & 0x1F)) {
        pEm->Free.em21.Idly_cnt = Rnd() & 0x7F;
        pEm->Free.em21.Idly_flg = Rnd_area();
    }
    if (G.Player.Life < 0) {
        if (pEm->Free.em21.Pl_dead_cnt != 0) {
            if (pEm->Free.em21.Idly_cnt != 0) {
                Flg = 1;
            }
            pEm->Free.em21.Pl_dead_cnt--;
        }
    } else if (!(pEm->Free.em21.flags.h.lo & EM21_ST_NO_WANDER) && pEm->Free.em21.Idly_cnt != 0) {
        Flg = 1;
    }
    if (Flg) {
        Root_ck(pEm, &G.Player.M.t, pEm->Free.em21.Idly_flg, 1);
        if (--pEm->Free.em21.Idly_cnt == 0xFF) {
            pEm->Free.em21.Idly_flg = 0;
        }
    } else {
        Root_ck(pEm, &G.Player.M.t, 0, 0);
    }
    if (pEm->Type & EM21_TYPE_OUTDOOR) {
        Em21_outdoor_br[pEm->Routine_1](pEm);
        Em21_outdoor_mv[pEm->Routine_1](pEm, Kan, Seq);
    } else {
        Em21_indoor_br[pEm->Routine_1](pEm);
        Em21_indoor_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
}

/* Gets ready to fly (routine 1) when the player is within 1800, runs within 5400 or shoots, or, with
   EM21_ST_WAIT_TIMED, when Timer0 is out. Beside the dead player (1800) it stays, once Pl_dead_cnt is out. */
void Em21_br_wait_i(ENEMY_WORK *pEm) {
    s32 D0 = 0;

    if (G.Player.Life < 0 && pEm->Free.em21.Pl_dead_cnt <= 0 && pEm->L_pl < 1800) {
        return;
    }
    if (pEm->L_pl <= 1800) {
        D0 = 1;
    }
    if ((G.Room_player_flg & ROOM_PL_LOUD_STEP) && pEm->L_pl <= 5400) {
        D0 = 1;
    }
    if (G.Room_player_flg & ROOM_PL_SHOT) {
        D0 = 1;
    }
    if ((pEm->Free.em21.flags.h.lo & EM21_ST_WAIT_TIMED) && --pEm->Timer0 == -1) {
        D0 = 1;
    }
    if (D0) {
        Em21_r1_set(pEm, 1);
    }
}

/* The idle routine: picks a wait or an animation by chance, plays it, and comes back to step 0. */
void Em21_mv_wait_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Free.em21.Cnt = Rnd() % 100;
        pEm->Routine_2 = 7;
        break;
    case 1:
        pEm->anim.w = ((Rnd() % 5) << 16) + 0x700;
        pEm->Free.em21.Cnt = 5;
        pEm->Routine_2 = 10;
        break;
    case 2:
        pEm->anim.w = 0x01000700;
        pEm->Routine_2 = 8;
        break;
    case 3:
        pEm->anim.w = 0x01000700;
        pEm->Routine_2 = 9;
        break;
    case 4:
        pEm->anim.w = 0x01000700;
        pEm->Routine_2 = 11;
        break;
    case 5:
        pEm->anim.w = ((Rnd() % 7) << 16) + 0x02000700;
        pEm->Routine_2 = 8;
        break;
    case 6:
        pEm->anim.w = 0x0A000700;
        pEm->Free.em21.Cnt = Rnd() % 5 + 15;
        pEm->Routine_2 = 13;
        pEm->Free.em21.Tmp_0 = pEm->M.t.x;
        pEm->Free.em21.Tmp_1 = pEm->M.t.z;
        break;
    case 7:
        if (pEm->Free.em21.Cnt == 0) {
            pEm->Free.em21.Tmp = Rnd() % 7;
            if (pEm->Free.em21.Tmp == 6) {
                if (!(Rnd() & 0xF)) {
                    pEm->Routine_2 = 6;
                } else {
                    pEm->Routine_2 = 0;
                }
            } else {
                pEm->Routine_2 = pEm->Free.em21.Tmp;
            }
        }
        pEm->Free.em21.Cnt--;
        break;
    case 9:
        if (Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD)) {
            pEm->Routine_2 = 0;
        }
        break;
    case 10:
        if (--pEm->Free.em21.Cnt == 0xFF && !(pEm->Free.em21.flags.h.lo & EM21_ST_QUIET)) {
            if (Rnd() & 1) {
                Snd_se_enem(6, pEm);
            }
        }
        /* fallthrough */
    case 8:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_2 = 0;
        }
        break;
    case 11:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_2 = 12;
            pEm->Free.em21.Cnt = Rnd() % 100;
        }
        break;
    case 12:
        if (pEm->Free.em21.Cnt == 0) {
            pEm->Routine_2 = 3;
        }
        pEm->Free.em21.Cnt--;
        break;
    case 13:
        Joint_move(pEm, Kan, Seq, 0x200 | LATE_BACKWARD);
        Em21_foot_set(pEm);
        if (pEm->anim.b[1] == pEm->Free.em21.Cnt) {
            pEm->Routine_2 = 14;
            pEm->anim.w = ((39 - pEm->Free.em21.Cnt) << 16) + 0x0A000700;
        }
        break;
    case 14:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_2 = 0;
            pEm->M.t.x = pEm->Free.em21.Tmp_0;
            pEm->M.t.z = pEm->Free.em21.Tmp_1;
        } else {
            Em21_foot_set(pEm);
        }
        break;
    }
}

/* No checks: Em21_mv_go_wait_i ends the routine itself. */
void Em21_br_go_wait_i(ENEMY_WORK *pEm) {

}

/* Waits 0 to 7 frames, then takes off (routine 2) or, with EM21_TYPE_FLIES_IN, flies in (3). */
void Em21_mv_go_wait_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Free.em21.Cnt = Rnd() & 7;
    case 1:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            if (pEm->Type & EM21_TYPE_FLIES_IN) {
                Em21_r1_set(pEm, 3);
            } else {
                Em21_r1_set(pEm, 2);
            }
        }
        break;
    }
}

/* No checks: Em21_mv_take_off_i ends the routine itself. */
void Em21_br_take_off_i(ENEMY_WORK *pEm) {

}

void Em21_mv_take_off_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec; // never used
    s32 D0;

    switch (pEm->Routine_2) {
    case 0:
        D0 = Rnd() & 7;
        if (Rnd() & 1) {
            Snd_se_enem(1, pEm);
        }
        if (!(Rnd() & 7)) {
            Em_21_feather_call(pEm, 1);
        }
        pEm->anim.w = (D0 << 16) + 0x07000700;
        pEm->Free.em21.Sca_cnt = 0;
        pEm->Spd.v.x = (Rnd() & 0x1F) + 100;
        pEm->Spd.v.y = -10;
        pEm->Free.em21.Cnt = 9 - D0;
        pEm->Free.em21.Tmp = 1;
        pEm->Routine_2 = 5;
        pEm->Free.em21.flags.h.lo |= EM21_ST_WAIT_TIMED;
        goto step;
    case 1:
        pEm->Spd.v.y = -80;
        pEm->Free.em21.Cnt = 6;
        pEm->Free.em21.Tmp = 2;
        pEm->Routine_2 = 5;
        goto step;
    case 2:
        if (Rnd() & 1) {
            Snd_se_enem(1, pEm);
        }
        pEm->Spd.v.y = -60;
        pEm->Free.em21.Cnt = 4;
        pEm->Free.em21.Tmp = 3;
        pEm->Routine_2 = 5;
        goto step;
    case 3:
        pEm->Spd.v.y = -100;
        pEm->Free.em21.Cnt = 9;
        pEm->Free.em21.Tmp = 4;
        pEm->Routine_2 = 5;
        goto step;
    case 4:
        if (!(Rnd() & 7)) {
            Em_21_feather_call(pEm, 1);
        }
        pEm->Spd.v.y = -80;
        pEm->Free.em21.Cnt = 0xFF;
        pEm->Routine_2 = 5;
    case 5:
    step:
        if (--pEm->Free.em21.Cnt == 0) {
            pEm->Routine_2 = pEm->Free.em21.Tmp;
        }
        if (Rnd() & 1) {
            Goto00(pEm, -pEm->M.t.x + G.Player.M.t.x, -pEm->M.t.z + G.Player.M.t.z, 0x20);
        } else {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
        }
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd.v.x < 300) {
            pEm->Spd.v.x++;
        }
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            Em21_r1_set(pEm, 4);
        }
        break;
    }
}

/* No checks: Em21_mv_glide_i ends the routine itself. */
void Em21_br_glide_i(ENEMY_WORK *pEm) {

}

/* Flies in: 12 frames straight on, then it can be hit, sinks by 80 a frame and turns to the player. With animation
   6 at its end it flies on (routine 4). */
void Em21_mv_glide_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Type &= ~EM21_TYPE_FLIES_IN;
        if (Rnd() & 1) {
            Snd_se_enem(1, pEm);
        }
        pEm->anim.w = ((Rnd() & 7) << 16) + 0x06000700;
        pEm->Free.em21.Sca_cnt = 0;
        pEm->Spd.v.x = (Rnd() & 7) + 60;
        pEm->Free.em21.Cnt = 12;
        pEm->Spd.v.y = 0;
        pEm->Free.em21.Cnt2 = 0;
        pEm->Free.em21.Tmp = 1;
        pEm->Routine_2 = 2;
        pEm->Free.em21.flags.h.lo |= EM21_ST_WAIT_TIMED;
        goto step;
    case 1:
        pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        pEm->Spd.v.x = (Rnd() & 7) | 0x50;
        pEm->Spd.v.y = 0x50;
        pEm->Free.em21.Cnt = 0xFF;
        pEm->Free.em21.Cnt2 = 0x20;
        pEm->Routine_2 = 2;
    case 2:
    step:
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, pEm->Free.em21.Cnt2);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd.v.x < 300) {
            pEm->Spd.v.x++;
        }
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_2 = 3;
        }
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Routine_2 = pEm->Free.em21.Tmp;
        }
        break;
    case 3:
        Em21_r1_set(pEm, 4);
        break;
    }
}

/* In flight: over 7200 from the player it lands (7) or turns back (8); once in 16 frames it goes up (5) or, from
   3600 above the floor, down (6) for a while. Also the wall, attack and flight checks. */
void Em21_br_flight_i(ENEMY_WORK *pEm) {
    if (pEm->L_pl > 7200) {
        if (Rnd() & 1) {
            Em21_r1_set(pEm, 7);
        } else {
            Em21_r1_set(pEm, 8);
        }
    }
    if (!(Rnd() & 0xF)) {
        pEm->Timer0 = Rnd() & 0x3F;
        if (G.Player.Ground - 3600 < pEm->M.t.y) {
            Em21_r1_set(pEm, 5);
        } else {
            Em21_r1_set(pEm, 6);
        }
    }
    Em21_sca_avoid_ck(pEm);
    if (G.Player.Life < 0 && pEm->Free.em21.Pl_dead_cnt <= 0) {
        Em21_pl_dead_ck(pEm);
    } else {
        Em21_attack_ck(pEm);
        Em21_run_away_ck(pEm);
    }
}

/* Flies toward Dest_x, Dest_z, gaining 2 or 3 of speed a frame to 300, with animation 3 or 4, picked anew after 1
   to 32 frames. */
void Em21_mv_flight_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec; // never used

    switch (pEm->Routine_2) {
    case 0:
        if (Rnd() & 1) {
            pEm->anim.w =0x03000700;
            pEm->Free.em21.Tmp = 2;
        } else {
            pEm->anim.w =0x04000700;
            if (!(Rnd() & 7)) {
                Em_21_feather_call(pEm, 1);
            }
            pEm->Free.em21.Tmp = 3;
        }
        pEm->Free.em21.Cnt = Rnd() & 0x1F;
        pEm->Spd.v.y = 0;
        pEm->Routine_2 = 1;
    case 1:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd.v.x < 300) {
            pEm->Spd.v.x += pEm->Free.em21.Tmp;
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Routine_2 = 0;
        }
        break;
    }
}

/* Flies level again (routine 4) from 4800 above the player's floor or when Timer0 is out. Also the wall, attack and
   flight checks. */
void Em21_br_up_i(ENEMY_WORK *pEm) {
    if (pEm->M.t.y < G.Player.Ground - 4800) {
        Em21_r1_set(pEm, 4);
    }
    if (--pEm->Timer0 == -1) {
        Em21_r1_set(pEm, 4);
    }
    Em21_sca_avoid_ck(pEm);
    if (G.Player.Life < 0 && pEm->Free.em21.Pl_dead_cnt <= 0) {
        Em21_pl_dead_ck(pEm);
    } else {
        Em21_attack_ck(pEm);
        Em21_run_away_ck(pEm);
    }
}

/* Flies toward Dest_x, Dest_z, rising by 40 a frame. */
void Em21_mv_up_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w =0x04000700;
        pEm->Spd.v.y = -40;
        pEm->Free.em21.Cnt = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Free.em21.Cnt = 9;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd.v.x < 300) {
            pEm->Spd.v.x += 2;
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        break;
    }
}

/* Flies level again (routine 4) under 1800 above the player's floor or when Timer0 is out. Also the wall, attack
   and flight checks. */
void Em21_br_down_i(ENEMY_WORK *pEm) {
    if (G.Player.Ground - 1800 < pEm->M.t.y) {
        Em21_r1_set(pEm, 4);
    }
    if (--pEm->Timer0 == -1) {
        Em21_r1_set(pEm, 4);
    }
    Em21_sca_avoid_ck(pEm);
    if (G.Player.Life < 0 && pEm->Free.em21.Pl_dead_cnt <= 0) {
        Em21_pl_dead_ck(pEm);
    } else {
        Em21_attack_ck(pEm);
        Em21_run_away_ck(pEm);
    }
}

/* Flies toward Dest_x, Dest_z, sinking by 40 a frame. */
void Em21_mv_down_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w =0x03000700;
        pEm->Spd.v.y = 40;
        pEm->Free.em21.Cnt = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Free.em21.Cnt = 15;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd.v.x < 300) {
            pEm->Spd.v.x++;
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        break;
    }
}

/* No checks: Em21_mv_landing_i ends the routine itself. */
void Em21_br_landing_i(ENEMY_WORK *pEm) {

}

/* `Svec` is stored and never read here: the game does the same. */
void Em21_mv_landing_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;
    s32 D0;

    switch (pEm->Routine_2) {
        case 0:
            pEm->anim.w = 0x03000700;
            pEm->Spd.v.x = 50;
            pEm->Spd.v.y = 120;
            pEm->Free.em21.Sca_cnt = 0;
            pEm->Free.em21.Cnt = 0;
            pEm->Routine_2 = 1;
        case 1:
            if (--pEm->Free.em21.Cnt == 0xFF) {
                if (Rnd() & 1) {
                    Snd_se_enem(1, pEm);
                }
                pEm->Free.em21.Cnt = 15;
            }
            Svec.x = pEm->M.t.x;
            Svec.y = pEm->M.t.y;
            Svec.z = pEm->M.t.z;
            Add_speedXYZ(pEm, 0, 0);
            D0 = pEm->Ground - 250;
            if (pEm->M.t.y - D0 > -300) {
                pEm->Routine_2 = 2;
            }
            Joint_move(pEm, Kan, Seq, 0x200);
            break;
        case 2:
            pEm->anim.w = 0x0A000700;
            if (Rnd() & 1) {
                Snd_se_enem(1, pEm);
            }
            pEm->Spd.v.x = 50;
            pEm->Spd.v.y = 15;
            pEm->Free.em21.Cnt = 15;
            pEm->Free.em21.Tmp = 3;
            pEm->Routine_2 = 5;
            goto wait;
        case 3:
            if (Rnd() & 1) {
                Snd_se_enem(1, pEm);
            }
            pEm->Free.em21.Cnt = 5;
            pEm->Free.em21.Tmp = 4;
            pEm->Routine_2 = 5;
            goto wait;
        case 4:
            pEm->Spd.v.x = 10;
            pEm->Free.em21.Cnt = 0xFF;
            pEm->Spd.v.y = 0;
            pEm->Routine_2 = 5;
            pEm->M.t.y = pEm->Ground - 250;
        case 5:
        wait:
            if (--pEm->Free.em21.Cnt == 0) {
                pEm->Routine_2 = pEm->Free.em21.Tmp;
            }
            Svec.x = pEm->M.t.x;
            Svec.y = pEm->M.t.y;
            Svec.z = pEm->M.t.z;
            Add_speedXYZ(pEm, 0, 0);
            D0 = pEm->Ground - 250;
            if (D0 < pEm->M.t.y) {
                pEm->M.t.y = D0;
            }
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Spd.v.x = 10;
                pEm->Routine_2 = 6;
                pEm->anim.w = 0x08000700;
            }
            break;
        case 6:
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
            Add_speedXYZ(pEm, 0, 0);
            pEm->M.t.y = pEm->Ground - 250;
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                if (G.Player.Life < 0 && pEm->Free.em21.Pl_dead_cnt <= 0) {
                    Em21_r1_set(pEm, 0);
                } else {
                    pEm->Timer0 = Rnd() * 2;
                    Em21_r1_set(pEm, 2);
                }
            }
            break;
    }
}

void Em21_br_quick_turn_i(ENEMY_WORK *pEm) {
    Em21_run_away_ck(pEm);
}

void Em21_mv_quick_turn_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec; // never used

    switch (pEm->Routine_2) {
    case 0:
        if (!(Rnd() & 7)) {
            Em_21_feather_call(pEm, 1);
        }
        pEm->anim.w = 0x04000700;
        pEm->Free.em21.Cnt = Rnd() & 0x3F;
        pEm->Free.em21.Cnt2 = 0;
        pEm->Free.em21.Sca_cnt = 0;
        pEm->Spd.v.y = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (((EM21F *)&pEm->Free)->Cnt2-- == 0) {
            pEm->Free.em21.Cnt2 = 14;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
        pEm->Cdir.y += (s8)pEm->Free.em21.Tmp;
        Add_speedXYZ(pEm, 0, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        if (!Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x60) || ((EM21F *)&pEm->Free)->Cnt-- == 0) {
            Em21_r1_set(pEm, 4);
        }
        break;
    }
}

/* No checks: Em21_mv_jump_i ends the routine itself. */
void Em21_br_jump_i(ENEMY_WORK *pEm) {

}

/* Hops round toward Dest_x, Dest_z (animation 8), then idles (routine 0). */
void Em21_mv_jump_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w =0x08000700;
        pEm->Routine_2 = 1;
    case 1:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Timer0 = Rnd() & 0xF;
            Em21_r1_set(pEm, 0);
        }
        break;
    }
}

/* No checks: Em21_mv_fall_i ends the routine itself. */
void Em21_br_fall_i(ENEMY_WORK *pEm) {

}

void Em21_mv_fall_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;
    s32 D0;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_enem(3, pEm);
        pEm->anim.w = 0x09000700;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.x = 0;
        pEm->Free.em21.Tmp_0 = 0;
        pEm->Free.em21.Sca_cnt = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_2 = 2;
        }
    case 2:
        pEm->Free.em21.Tmp_0 += 20;
        pEm->M.t.y += pEm->Free.em21.Tmp_0;
        Svec.x = pEm->M.t.x;
        Svec.y = pEm->M.t.y;
        Svec.z = pEm->M.t.z;
        D0 = pEm->Ground - 250;
        if (D0 < pEm->M.t.y) {
            Snd_se_enem(5, pEm);
            pEm->M.t.y = D0;
            pEm->anim.w = 0x0B000700;
            pEm->Free.em21.Cnt = Rnd() & 0xF;
            pEm->Cdir.z = 0;
            pEm->Routine_2 = 3;
        }
        break;
    case 3:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Routine_2 = 4;
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        pEm->anim.b[1]--;
        break;
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            Em21_r0_set(pEm, 1, 9);
        }
        break;
    }
}

/* Gives the ram up (routine 4) when the player is not ahead or behind a wall (EM21_ST_SEES_PLAYER clear). */
void Em21_br_crash_f_i(ENEMY_WORK *pEm) {
    if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x60) || !(pEm->Free.em21.flags.h.lo & EM21_ST_SEES_PLAYER)) {
        Em21_r1_set(pEm, 4);
    }
    Em21_run_away_ck(pEm);
}

/* Flies at the player, 2700 above its floor, gaining speed. On touching it, it rams (routine 12) if faster than
   230, else turns away (8) toward a random area with no attack for a while (Idly_cnt). */
void Em21_mv_crash_f_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 D0;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000700;
        pEm->Free.em21.Tmp_0 = G.Player.Ground - 2700;
        D0 = pEm->Free.em21.Tmp_0 - pEm->M.t.y;
        if (D0 < 0) {
            pEm->Free.em21.Tmp = 0;
        } else {
            pEm->Free.em21.Tmp = 1;
        }
        pEm->Spd.v.y = 0;
        pEm->Free.em21.Cnt = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            Snd_se_enem(1, pEm);
            pEm->Free.em21.Cnt2 = 14;
        }
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x60);
        if (pEm->Spd.v.x < 300) {
            pEm->Spd.v.x += 5;
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        if (pEm->Free.em21.Tmp == 0) {
            if (pEm->Free.em21.Tmp_0 < pEm->M.t.y) {
                pEm->M.t.y -= 40;
            }
        } else {
            if (pEm->M.t.y < pEm->Free.em21.Tmp_0) {
                pEm->M.t.y += 40;
            }
        }
        if (pEm->At_em_no == 0) {
            D0 = pEm->Free.em21.Tmp_0 - pEm->M.t.y;
            if (D0 > -360 && D0 < 360) {
                if (pEm->Spd.v.x > 230) {
                    Em21_r1_set(pEm, 12);
                    return;
                }
                pEm->Free.em21.Idly_cnt = Rnd() & 0x7F;
                pEm->Free.em21.Idly_flg = Rnd_area();
                Em21_r1_set(pEm, 8);
                return;
            }
        } else {
            Add_speedXYZ(pEm, 0, 0);
            return;
        }
        break;
    }
}

void Em21_br_crash_i(ENEMY_WORK *pEm) {
    Em21_run_away_ck(pEm);
}

/* Rams the player, falls to the floor, lands, and hands over to the next routine; Svec is written and never
   read. */
void Em21_mv_crash_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;
    s32 D0;

    switch (pEm->Routine_2) {
        case 0:
            if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
                Em21_r0_set((ENEMY_WORK *)&G.Player, 2, 1);
            } else {
                Em21_r0_set((ENEMY_WORK *)&G.Player, 2, 0);
            }
            rumble_add_motor0(4, 0);
            rumble_add_motor1(10, 150, 0);
            Snd_se_enem(4, pEm);
            pEm->anim.w = 0x9000700;
            pEm->Spd.v.x = pEm->Spd.v.y = 0;
            pEm->Free.em21.Obj_cnt = 0;
            pEm->Free.em21.Tmp_0 = 0;
            pEm->Routine_2 = 1;
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                pEm->Routine_2 = 2;
            }
        case 2:
            pEm->Free.em21.Tmp_0 += 20;
            pEm->M.t.y += pEm->Free.em21.Tmp_0;
            Svec.x = pEm->M.t.x;
            Svec.y = pEm->M.t.y;
            Svec.z = pEm->M.t.z;
            D0 = pEm->Ground - 250;
            if (D0 < pEm->M.t.y) {
                Snd_se_enem(5, pEm);
                pEm->M.t.y = D0;
                pEm->anim.w = 0xB000700;
                pEm->Free.em21.Cnt = Rnd() & 0xF;
                pEm->Routine_2 = 3;
            }
            break;
        case 3:
            if (--pEm->Free.em21.Cnt == 0xFF) {
                pEm->Routine_2 = 4;
            }
            Joint_move(pEm, Kan, Seq, 0x200);
            pEm->anim.b[1]--;
            break;
        case 4:
            if (Joint_move(pEm, Kan, Seq, 0x200)) {
                if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x400) == 0) {
                    Em21_r1_set(pEm, 9);
                } else {
                    pEm->Timer0 = Rnd() & 0xF;
                    Em21_r1_set(pEm, 0);
                }
            }
            break;
    }
}

/* Gives the peck up (routine 4, the hit box at 350 again) when the player is not ahead or behind a wall
   (EM21_ST_SEES_PLAYER clear). */
void Em21_br_peck_f_i(ENEMY_WORK *pEm) {
    if (Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0xC0) || !(pEm->Free.em21.flags.h.lo & EM21_ST_SEES_PLAYER)) {
        Em21_atd_set(pEm, 350);
        Em21_r1_set(pEm, 4);
    }
    Em21_run_away_ck(pEm);
}

/* Flies at the player's head: 2880 above its floor, 2700 in Claire's game (STATUS_CLAIRE). At that height within
   650 it pecks (routine 14); within 900 its hit box shrinks to 100. */
void Em21_mv_peck_f_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 D1;
    s32 D0;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000700;
        D0 = G.Player.Ground;
        if (!(G.Status_flg & STATUS_CLAIRE)) {
            D0 -= 2880;
        } else {
            D0 -= 2700;
        }
        pEm->Free.em21.Tmp_0 = D0;
        if (pEm->Free.em21.Tmp_0 - pEm->M.t.y < 0) {
            pEm->Free.em21.Tmp = 0;
        } else {
            pEm->Free.em21.Tmp = 1;
        }
        pEm->Spd.v.x = 0;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->Cdir.x = 0;
        pEm->Cdir.z = 0;
        pEm->Free.em21.Cnt = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            Snd_se_enem(1, pEm);
            pEm->Free.em21.Cnt2 = 14;
        }
        if (pEm->Free.em21.flags.h.lo & EM21_ST_HAS_TURN) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x60);
            if (pEm->Spd.v.x < 300) {
                pEm->Spd.v.x += 4;
            }
        } else {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x180);
            if (pEm->Spd.v.x < 300) {
                pEm->Spd.v.x += 12;
            }
        }
        Joint_move(pEm, Kan, Seq, 0x200);
        D1 = pEm->Free.em21.Tmp_0 - pEm->M.t.y;
        if (D1 < -60 || D1 > 60) {
            if (D1 < -60) {
                pEm->M.t.y -= 60;
            } else if (D1 > 60) {
                pEm->M.t.y += 60;
            }
        }
        if (pEm->L_pl < 900) {
            Em21_atd_set(pEm, 100);
        }
        if (pEm->L_pl < 650) {
            D0 = pEm->Free.em21.Tmp_0 - pEm->M.t.y;
            if (D0 > -100 && D0 < 100) {
                Em21_r1_set(pEm, 14);
            }
        } else {
            Add_speedXYZ(pEm, 0, 0);
        }
        break;
    }
}

void Em21_br_peck_i(ENEMY_WORK *pEm) {
    Em21_run_away_ck(pEm);
}

/* The peck: takes 5 from the player's life at each pass, until the count Cnt, which Gacha_ch brings down
   faster, runs out. (Without the (u8) on `Cnt - 1`: 21 instructions differ.) */
void Em21_mv_peck_i(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;
    s32 D0;

    if (G.Player.Life <= 0) {
        pEm->Free.em21.Tmp = 0;
    } else {
        pEm->Free.em21.Tmp = 1;
    }
    switch (pEm->Routine_2) {
        case 0:
            if (G.Player.Life < 0) {
                goto dead;
            }
            pEm->Spd.v.x = 0;
            pEm->Spd.v.y = 0;
            pEm->Spd.v.z = 0;
            pEm->Cdir.x = 0;
            pEm->Cdir.z = 0;
            if (pEm->Free.em21.flags.h.lo & EM21_ST_HAS_TURN) {
                Em21_set_flg_all(EM21_ST_JOIN_PECK);
                Em21_set_flg_all(EM21_ST_NO_WANDER);
                Em21_r0_set((ENEMY_WORK *)&G.Player, 5, 0);
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            }
            pEm->M.t.y = pEm->Free.em21.Tmp_0;
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x800);
            pEm->anim.w = 0x05000700;
            pEm->Free.em21.Cnt = 100;
            pEm->Spd.v.x = 300;
            pEm->Free.em21.Cnt2 = 0;
            pEm->Routine_2 = 1;
        case 1:
            if (pEm->Free.em21.flags.h.lo & EM21_ST_HAS_TURN) {
                rumble_add_motor0(6, 0);
                rumble_add_motor1(4, 150, 1);
                Svec.x = pEm->M.t.x;
                Svec.y = pEm->M.t.y + 500;
                Svec.z = pEm->M.t.z;
                Esp_call(0x11000, pEm->Cdir.y, &gIdentityMatrix, &Svec);
                if (!(Rnd() & 3)) {
                    Em_21_feather_call(pEm, 1);
                }
                Snd_se_enem(2, pEm);
                D0 = Pl_life_down(5, pEm->Free.em21.Tmp);
                if (D0 == PL_LIFE_SPARED) {
                    goto dead;
                }
                if (D0 == PL_LIFE_DEAD) {
                    Em21_set_flg_all(EM21_ST_PL_PECKED_DEAD);
                    goto dead;
                }
            } else {
                if (!(Rnd() & 7)) {
                    Em_21_feather_call(pEm, 1);
                }
            }
            pEm->Free.em21.Cnt3 = 4;
            pEm->Routine_2 = 2;
        case 2:
            Joint_move(pEm, Kan, Seq, 0x200);
            pEm->Free.em21.Cnt = (u8) (pEm->Free.em21.Cnt - 1) - Gacha_ch() * 3;
            if (pEm->Free.em21.Cnt > 0x7F) {
                goto dead;
            }
            if (((EM21F *)&pEm->Free)->Cnt3-- == 0) {
                pEm->Free.em21.Tmp_0 = 150;
                pEm->Free.em21.Cnt3 = ((EM21F *)&pEm->Free)->Cnt2 = (Rnd() & 7) + 2;
                pEm->Routine_2 = 3;
            }
            break;
        case 3:
            Joint_move(pEm, Kan, Seq, 0x200);
            pEm->Free.em21.Cnt = (u8) (pEm->Free.em21.Cnt - 1) - Gacha_ch() * 3;
            if (pEm->Free.em21.Cnt > 0x7F) {
                goto dead;
            }
            pEm->M.t.y -= pEm->Free.em21.Tmp_0;
            pEm->Free.em21.Tmp_0 -= 15;
            if (--pEm->Free.em21.Cnt2 == 0xFF) {
                pEm->Routine_2 = 4;
            }
            break;
        case 4:
            Joint_move(pEm, Kan, Seq, 0x200);
            pEm->Free.em21.Cnt = (u8) (pEm->Free.em21.Cnt - 1) - Gacha_ch() * 3;
            if (pEm->Free.em21.Cnt > 0x7F) {
                goto dead;
            }
            pEm->M.t.y += pEm->Free.em21.Tmp_0 += 15;
            if (--pEm->Free.em21.Cnt3 == 0xFF) {
                pEm->anim.w = 0x05000700;
                pEm->Routine_2 = 1;
                pEm->Free.em21.Cnt2 = 7;
            }
            break;
        case 5:
        dead:
            pEm->Free.em21.Idly_cnt = Rnd() & 0x7F;
            pEm->Free.em21.Idly_flg = Rnd_area();
            Em21_r1_set(pEm, 4);
            if (pEm->Free.em21.flags.h.lo & EM21_ST_HAS_TURN) {
                Em21_atd_set(pEm, 350);
                Em21_set_flg_all(EM21_ST_PECK_OVER);
                G.Player.Routine_2 = 3;
            }
            break;
    }
}

void Em21_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Root_ck(pEm, &G.Player.M.t, 0, 0);
    Em21_dm[pEm->Routine_1](pEm, Kan, Seq);
}

/* `Svec` is stored and never read here: the game does the same. */
void Em21_dm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;
    s32 D0;

    switch (pEm->Routine_2) {
        case 0:
            Snd_se_enem(3, pEm);
            pEm->anim.w = 0x09000700;
            pEm->Spd.v.y = 0;
            pEm->Spd.v.x = 0;
            pEm->Free.em21.Sca_cnt = 0;
            pEm->Free.em21.Tmp_0 = 0;
            D0 = Direction_ck(G.Player.M.t.x, G.Player.M.t.z, pEm->M.t.x,
                                       pEm->M.t.z);
            pEm->Free.em21.Tmp_1 = D0 - pEm->Cdir.y;
            G.pEm->Spd.v.x = 100;
            if (!(Rnd() & 1)) {
                pEm->Free.em21.flags.h.hi = -200;
            } else {
                pEm->Free.em21.flags.h.hi = 200;
            }
            Em_21_blood_call(pEm);
            Em_21_feather_call(pEm, (Rnd() & 1) | 2);
            pEm->Free.em21.Cnt = 3;
            pEm->Free.em21.Cnt2 = 3;
            pEm->Routine_2 = 1;
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 2;
            }
        case 2:
            if (((EM21F *)&pEm->Free)->Cnt-- == 0) {
                Em_21_feather_call(pEm, 1);
            }
            if (((EM21F *)&pEm->Free)->Cnt2-- == 0) {
                Em_21_feather_call(pEm, 1);
            }
            pEm->M.t.y += pEm->Free.em21.Tmp_0 += 20;
            Add_speedXZ(G.pEm, pEm->Free.em21.Tmp_1);
            if (pEm->Free.em21.flags.h.hi < 0) {
                if (pEm->Cdir.z >= -0x7FF) {
                    pEm->Cdir.z += pEm->Free.em21.flags.h.hi;
                }
            } else if (pEm->Cdir.z < 0x800) {
                pEm->Cdir.z += pEm->Free.em21.flags.h.hi;
            }
            Svec.x = pEm->M.t.x;
            Svec.y = pEm->M.t.y;
            Svec.z = pEm->M.t.z;
            D0 = pEm->Ground - 250;
            if (D0 < pEm->M.t.y) {
                Snd_se_enem(5, pEm);
                pEm->M.t.y = D0;
                pEm->anim.w = 0x0B000700;
                pEm->Free.em21.Cnt = Rnd() & 0xF;
                pEm->Cdir.z = 0;
                if (pEm->Life < 0) {
                    pEm->Free.em21.Cnt = 11;
                    Em_dead_flg_on(pEm);
                    pEm->Routine_2 = 5;
                } else {
                    pEm->Routine_2 = 3;
                }
            }
            break;
        case 3:
            if (--pEm->Free.em21.Cnt == 0xFF) {
                pEm->Routine_2 = 4;
            }
            Joint_move(pEm, Kan, Seq, 0x200);
            pEm->anim.b[1]--;
            break;
        case 4:
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x400) != 0) {
                    Em21_r0_set(pEm, 1, 9);
                } else {
                    pEm->Timer0 = Rnd() & 0xF;
                    Em21_r0_set(pEm, 1, 0);
                }
            }
            break;
        case 5:
            Joint_move(pEm, Kan, Seq, 0x200);
            if (--pEm->Free.em21.Cnt == 0xFF) {
                Em21_r0_set(pEm, 7, 0);
            }
            break;
    }
}

void Em21_parts_bobm_set(PARTS_W *pP_ptr, s32 B_y);
void Em21_parts_fall_set(PARTS_W *pP_ptr, s32 D_y);

/* Breaks the parts apart: thirteen parts, each burst (Em21_parts_bobm_set) or dropped (Em21_parts_fall_set)
   by random bits. */
void Em21_dm01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 D0;
    u32 R0;
    SVECTOR Svec; // never used

    pEm->Spd.v.y = 0;
    D0 = Direction_ck(G.Player.M.t.x, G.Player.M.t.z, pEm->M.t.x, pEm->M.t.z);
    R0 = Rnd();
    Em21_parts_bobm_set(pEm->pSin_parts_ptr, D0);
    if (R0 & 1) {
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[1], D0);
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[2], D0);
    } else {
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[1], D0);
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[2], D0);
    }
    if (R0 & 2) {
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[3], D0);
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[4], D0);
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[5], D0);
    } else {
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[3], D0);
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[4], D0);
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[5], D0);
    }
    if (R0 & 4) {
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[6], D0);
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[7], D0);
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[8], D0);
    } else {
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[6], D0);
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[7], D0);
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[8], D0);
    }
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[9], D0);
    Em21_parts_bobm_set(&pEm->pSin_parts_ptr[10], D0);
    if (R0 & 8) {
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[11], D0);
    } else {
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[11], D0);
    }
    if (R0 & 0x10) {
        Em21_parts_bobm_set(&pEm->pSin_parts_ptr[12], D0);
    } else {
        Em21_parts_fall_set(&pEm->pSin_parts_ptr[12], D0);
    }
    Em_21_blood_call(pEm);
    Em_21_blood_call(pEm);
    Em_21_blood_call(pEm);
    Em_21_feather_call(pEm, (Rnd() & 3) | 8);
    Em_dead_flg_on(pEm);
    Em21_r0_set(pEm, 7, 1);
}

/* Throws one part off along heading B_y (Free.bomb) with OPTION_VIOLENCE_HIGH, else hides it. */
void Em21_parts_bobm_set(PARTS_W *pP_ptr, s32 B_y) {
    if (G.options & OPTION_VIOLENCE_HIGH) {
        pP_ptr->Be_flg |= PARTS_BE_THROWN;
    } else {
        pP_ptr->Be_flg = 0;
    }
    pP_ptr->Free.bomb.V0_z = 800;
    pP_ptr->Free.bomb.G = 10;
    pP_ptr->Free.bomb.V0_x = B_y;
    pP_ptr->Free.bomb.Cnt0 = 0;
    pP_ptr->Free.bomb.V0_y = 0;
    pP_ptr->Free.bomb.Gxz = -100;
    pP_ptr->Poly_rgb.w = 0x101040;
}

/* sets up one part (of pSin_parts_ptr) at random */
void Em21_parts_fall_set(PARTS_W *pP_ptr, s32 D_y) {
    if (G.options & OPTION_VIOLENCE_HIGH) {
        pP_ptr->Be_flg |= PARTS_BE_DROPPED;
    } else {
        pP_ptr->Be_flg = 0;
    }
    pP_ptr->Old.x = D_y + Rnd() * 4;
    pP_ptr->Timer3 = 0;
    pP_ptr->Old.z = (Rnd() & 0x7F) + 100;
    pP_ptr->Old.y = 0;
    pP_ptr->Timer1 = 20;
    pP_ptr->Old2.x = 0;
    pP_ptr->Old2.y = Rnd() * 16;
    pP_ptr->Old2.z = 0;
}

/* Killed: falls at half its speed with blood and feathers, slides, lies and is dead (Em21_dead_normal). Against a
   wall it stays there, flat to it (Em21_dead_bow). */
void Em21_dm02(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec; // never used
    s32 D0;

    switch (pEm->Routine_2) {
        case 0:
            Em_dead_flg_on(pEm);
            Snd_se_enem(3, pEm);
            Em21_atd_set(pEm, 100);
            pEm->Life = -1;
            Em_21_blood_call(pEm);
            Em_21_feather_call(pEm, (Rnd() & 3) + 3);
            pEm->anim.w = 0x09000700;
            pEm->Routine_2 = 1;
            pEm->Spd.v.x >>= 1;
            pEm->Spd.v.z >>= 1;
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 2;
            }
        case 2:
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->M.t.z += pEm->Spd.v.z;
            pEm->Spd.v.y += 20;
            D0 = pEm->Ground - 250;
            if (D0 < pEm->M.t.y) {
                pEm->Free.em21.Cnt = 8;
                pEm->M.t.y = D0;
                pEm->Cdir.z = 0;
                pEm->Routine_2 = 3;
            }
            if (pEm->Sca_info.w & SCA_HIT_WALL) {
                if (pEm->Be_flg & EM_BE_WALL_PUSHED_Z) {
                    pEm->Cdir.x = ((Rnd() & 1) << 11) + 0x400;
                    pEm->Cdir.y = Rnd() * 16;
                    pEm->Cdir.z = 0;
                } else {
                    pEm->Cdir.z = ((Rnd() & 1) << 11) + 0x400;
                    pEm->Cdir.x = Rnd() * 16;
                    pEm->Cdir.y = 0;
                }
                pEm->anim.w = 0x04000000;
                pEm->anim.b[1] = 3;
                Joint_move(pEm, Kan, Seq, 0x200);
                Em21_r0_set(pEm, 7, 2);
            }
            break;
        case 3:
            pEm->M.t.x += pEm->Spd.v.x;
            pEm->M.t.z += pEm->Spd.v.z;
            pEm->Spd.v.x >>= 1;
            pEm->Spd.v.z >>= 1;
            if (--pEm->Free.em21.Cnt == 0xFF) {
                pEm->anim.w = 0x0B000700;
                pEm->Free.em21.Cnt = 11;
                pEm->Routine_2 = 4;
            }
            break;
        case 4:
            Joint_move(pEm, Kan, Seq, 0x200);
            if (--pEm->Free.em21.Cnt == 0xFF) {
                Em21_r0_set(pEm, 7, 0);
            }
            break;
        case 5:
            break;
    }
}

/* Killed by a hard hit: thrown the way the player faces at 600, with blood and feathers. A wall turns it round and
   drops it. On the floor it is dead (Em21_dead_instant). */
void Em21_dm03(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec; // never used
    s32 D0;

    switch (pEm->Routine_2) {
        case 0:
            Em_dead_flg_on(pEm);
            Snd_se_enem(3, pEm);
            Em21_atd_set(pEm, 10);
            pEm->Life = -1;
            Em_21_blood_call(pEm);
            Em_21_feather_call(pEm, (Rnd() & 3) + 5);
            pEm->Cdir.y = G.Player.Cdir.y;
            pEm->Spd.v.x = 600;
            pEm->anim.w = 0x09000700;
            pEm->Routine_2 = 1;
        case 1:
            if (Joint_move(pEm, Kan, Seq, 0x200) != 0) {
                pEm->Routine_2 = 2;
            }
        case 2:
            Add_speedXZ(pEm, 0);
            pEm->M.t.y += pEm->Spd.v.y;
            D0 = pEm->Ground - 250;
            pEm->Spd.v.y += 20;
            if (D0 < pEm->M.t.y) {
                Snd_se_enem(5, pEm);
                pEm->Free.em21.Cnt = 16;
                pEm->M.t.y = D0;
                pEm->Spd.v.y = 0;
                pEm->Routine_2 = 3;
            }
            if (pEm->Sca_info.w & SCA_HIT_WALL) {
                Snd_se_enem(3, pEm);
                Em_21_blood_call(pEm);
                pEm->Spd.v.x = 20;
                pEm->Spd.v.y = 0;
                pEm->Routine_2 = 4;
                pEm->Cdir.y += 0x800;
            }
            break;
        case 3:
            Add_speedXZ(pEm, 0);
            pEm->Spd.v.x >>= 1;
            if (--pEm->Free.em21.Cnt == 0xFF) {
                Em21_r0_set(pEm, 7, 3);
            }
            break;
        case 4:
            pEm->M.t.y += pEm->Spd.v.y;
            pEm->Spd.v.y += 20;
            Add_speedXZ(pEm, 0);
            D0 = pEm->Ground - 250;
            if (D0 < pEm->M.t.y) {
                Em21_atd_set(pEm, 350);
                Snd_se_enem(5, pEm);
                pEm->M.t.y = D0;
                pEm->Spd.v.y = 0;
                Em21_r0_set(pEm, 7, 3);
            }
            break;
    }
}

void Em21_Die(void) {

}

void Em21_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Root_ck(pEm, &G.Player.M.t, 0, 0);
    Em21_sce_mv[pEm->Routine_1](pEm, Kan, Seq);
}

void Em21_sce_wait(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em21_mv_wait_i(pEm, Kan, Seq);
    switch (pEm->Routine_3) {
    case 0:
        pEm->Free.em21.flags.h.lo |= EM21_ST_QUIET;
        pEm->Routine_3++;
    case 1:
        if (pEm->Sce_free0 & EM21_SCE_TAKE_OFF) {
            pEm->Sce_free0 = 0;
            Em21_r0_set(pEm, 1, 1);
        }
        break;
    case 2:
        pEm->Free.em21.flags.h.lo &= ~EM21_ST_QUIET;
        pEm->Routine_3++;
    case 3:
        if ((pEm->Sce_free0 & EM21_SCE_TAKE_OFF) || (G.Room_player_flg & ROOM_PL_SHOT)) {
            pEm->Sce_free0 = 0;
            Em21_r0_set(pEm, 1, 1);
        }
        break;
    }
}

void Em21_sce_rush(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        if (pEm->Sce_free0 & EM21_SCE_RUSH) {
            pEm->Sce_free0 = 0;
            Em21_atd_set(pEm, 50);
            pEm->anim.w =0x04000700;
            pEm->Spd.v.x = 300;
            pEm->Spd.v.y = -20;
            pEm->Free.em21.Cnt = 3;
            pEm->Routine_2 = 1;
            Snd_se_enem(1, pEm);
        }
        break;
    case 1:
        Goto00(pEm, -0x30D4, -0x3234, 0x60);
        Add_speedXYZ(pEm, 0, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        if (--pEm->Free.em21.Cnt == 0xFF) {
            Snd_se_enem(1, pEm);
            pEm->Free.em21.Cnt = 60;
            pEm->Free.em21.Cnt2 = 5;
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        Goto00(pEm, -0xF4F, -0x3000, 0x60);
        Add_speedXYZ(pEm, 0, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Free.em21.Idly_cnt = 0xFF;
            pEm->Free.em21.Idly_flg = 0;
            Em21_atd_set(pEm, 350);
            Em21_r0_set(pEm, 1, 4);
        }
        break;
    }
}

void Em21_sce_crash(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Be_flg |= EM_BE_THROUGH_WALLS | EM_BE_HIDDEN;
        pEm->Type |= EM_TYPE_NO_TARGET;
    case 1:
        if (pEm->Sce_free0 & EM21_SCE_CRASH) {
            pEm->anim.w =0x04000700;
            pEm->Spd.v.x = 300;
            pEm->Free.em21.Cnt = 6;
            pEm->Routine_2 = 2;
            pEm->Sce_free0 = 0;
            pEm->Spd.v.y = 0;
            pEm->Be_flg &= ~EM_BE_HIDDEN;
            pEm->Type &= ~EM_TYPE_NO_TARGET;
        }
        break;
    case 2:
        Add_speedXYZ(pEm, 0, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Spd.v.x -= 10;
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Be_flg &= ~EM_BE_THROUGH_WALLS;
            Em21_r0_set(pEm, 1, 4);
        }
        break;
    }
}

void Em21_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em21_dead_mv[pEm->Routine_1](pEm, Kan, Seq);
}

/* Dead: twitches now and then until Timer0 is past 150. */
void Em21_dead_normal(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 D0;

    switch (pEm->Routine_2) {
        case 0:
            pEm->Damage_cnt = DAMAGE_NO_HIT;
            pEm->anim.w = 0xB000700;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
            pEm->Free.em21.Cnt = (Rnd() & 0x1F) + 25;
            pEm->Timer0 = pEm->Free.em21.Cnt;
            Kage_work_color_set(pEm->pKage_work, G.blood_color);
            pEm->pKage_work->Half_x = 400;
            pEm->pKage_work->Half_z = 400;
            pEm->Timer1 = 60;
            pEm->Routine_2 = 1;
        case 1:
            if (--pEm->Free.em21.Cnt == 0xFF) {
                if (pEm->Timer0 > 90) {
                    pEm->anim.b[1] = 11;
                    pEm->Free.em21.Cnt = 6;
                } else if (Rnd() & 1) {
                    pEm->anim.b[1] = 0;
                    pEm->Free.em21.Cnt = 12;
                } else {
                    pEm->anim.b[1] = 11;
                    pEm->Free.em21.Cnt = 7;
                }
                pEm->Routine_2 = 2;
            }
            if (pEm->Timer1 != 0) {
                pEm->Timer1--;
                pEm->pKage_work->Half_x += 10;
                pEm->pKage_work->Half_z += 10;
            }
            break;
        case 2:
            D0 = 1;
            if (pEm->Timer0 > 90) {
                D0 = ++pEm->Free.em21.Cnt2 % 2 == 0;
            }
            if (D0) {
                if (pEm->anim.b[1] == 0 && (Rnd() & 1)) {
                    if (pEm->Timer0 < 90) {
                        Snd_se_enem(3, pEm);
                    }
                }
                Joint_move(pEm, Kan, Seq, 0x200);
                pEm->Free.em21.Cnt--;
            }
            if (pEm->Free.em21.Cnt == 0) {
                pEm->Timer0 += (Rnd() & 0xF) + 10;
                if (pEm->Timer0 > 150) {
                    pEm->Routine_2 = 3;
                } else {
                    pEm->Routine_2 = 1;
                    pEm->Free.em21.Cnt = pEm->Timer0;
                }
            }
            break;
    }
}

/* Dead in pieces: once, safe from hits and its shadow off. */
void Em21_dead_bomb(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Damage_cnt = DAMAGE_NO_HIT;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->pKage_work->Be_flg = 0;
        pEm->Routine_2 = 1;
    }
}

/* Dead at a wall: twitches (animation 4) with waits between until Timer0 is past 150, then drops to the floor and
   lies. */
void Em21_dead_bow(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 D0; /* also the floor height in case 3 */

    switch (pEm->Routine_2) {
    case 0:
        pEm->Damage_cnt = DAMAGE_NO_HIT;
        pEm->Routine_2 = 1;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        pEm->Free.em21.Cnt = (Rnd() & 0x1F) + 25;
        pEm->Timer0 = pEm->Free.em21.Cnt;
        pEm->pKage_work->Be_flg = 0;
        pEm->Timer1 = 60;
        pEm->Routine_2 = 1;
    case 1:
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->anim.w = 0x04000700;
            if (pEm->Timer0 > 120) {
                pEm->Free.em21.Cnt = (Rnd() & 1) * 5 + 10;
            } else {
                pEm->Free.em21.Cnt = (Rnd() & 7) * 5 + 5;
            }
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        D0 = 1;
        if (pEm->Timer0 > 100) {
            if (++pEm->Free.em21.Cnt2 & 1) {
                D0 = 0;
            }
        }
        if (D0) {
            Joint_move(pEm, Kan, Seq, 0x200);
            if (pEm->Timer0 < 100) {
                pEm->anim.b[1]++;
            }
            pEm->Free.em21.Cnt--;
        }
        if (pEm->Free.em21.Cnt == 0) {
            pEm->Timer0 += (Rnd() & 0xF) + 10;
            if (pEm->Timer0 > 150) {
                pEm->Spd.v.y = 0;
                pEm->Routine_2 = 3;
            } else {
                pEm->Routine_2 = 1;
                pEm->Free.em21.Cnt = pEm->Timer0;
            }
        }
        break;
    case 3:
        pEm->M.t.y += pEm->Spd.v.y;
        D0 = pEm->Ground - 250;
        pEm->Spd.v.y += 20;
        if (pEm->M.t.y > D0) {
            Em21_atd_set(pEm, 350);
            Snd_se_enem(5, pEm);
            pEm->anim.w = 0x0B000700;
            pEm->Free.em21.Cnt = 11;
            pEm->Cdir.z = 0;
            pEm->Cdir.x = 0;
            pEm->M.t.y = D0;
            pEm->Routine_2 = 4;
        }
        break;
    case 4:
        Joint_move(pEm, Kan, Seq, 0x200);
        if (--pEm->Free.em21.Cnt == 0xFF) {
            pEm->Routine_2 = 5;
        }
        break;
    case 5:
        break;
    }
}

/* Dead on the floor (animation 0x0B): its shadow takes the blood's colour and grows for 60 frames. */
void Em21_dead_instant(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Damage_cnt = DAMAGE_NO_HIT;
        pEm->anim.w =0x0B000700;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        Kage_work_color_set(pEm->pKage_work, G.blood_color);
        pEm->pKage_work->Half_x = 400;
        pEm->pKage_work->Half_z = 400;
        pEm->Timer1 = 60;
        pEm->Free.em21.Cnt = 11;
        pEm->Routine_2 = 1;
    case 1:
        if (pEm->Free.em21.Cnt != 0) {
            pEm->Free.em21.Cnt--;
            Joint_move(pEm, Kan, Seq, 0x200);
        }
        if (pEm->Timer1 != 0) {
            pEm->Timer1--;
            pEm->pKage_work->Half_x += 10;
            pEm->pKage_work->Half_z += 10;
        } else {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        break;
    }
}

/* Moves the object along the ground so that part 11 stays where it was in the last frame. */
void Em21_foot_set(ENEMY_WORK *pEm) {
    MATRIX M;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr->M, &M);
    CompM(&M, &pP_ptr[11].M, &M);
    pEm->M.t.x -= M.t.x - pP_ptr[11].Workm.t.x;
    pEm->M.t.z -= M.t.z - pP_ptr[11].Workm.t.z;
}

void Em21_r0_set(ENEMY_WORK *pEm, u32 Rno0, u32 Rno1) {
    pEm->Routine_0 = Rno0;
    pEm->Routine_1 = Rno1;
    *(s16 *)&pEm->Routine_2 = 0; /* Routine_2 and Routine_3 in one store (sh) */
}

void Em21_r1_set(ENEMY_WORK *pEm, u32 Rno1) {
    pEm->Routine_1 = Rno1;
    *(s16 *)&pEm->Routine_2 = 0;
}

/* At a wall: flying faster than 230 straight at it, it falls (routine 10); after 10 frames at it, it turns (8), or
   once in 128 lands (7). It loses 4 of its speed a frame, down to 100. */
void Em21_sca_avoid_ck(ENEMY_WORK *pEm) {
    SVECTOR Svec;
    u32 Cdir_y = pEm->Cdir.y & 0xFFF;
    u32 D0;

    if (pEm->Sca_info.w & SCA_HIT_WALL) {
        if (pEm->Free.em21.Sca_cnt == 0 && pEm->Spd.v.x > 230) {
            Svec.x = pEm->M.t.x;
            Svec.y = pEm->M.t.y;
            Svec.z = pEm->M.t.z;
            D0 = Sca_get_dir((Vec3i *)&Svec, pEm->pSca_hit_data); /* the game passes its s16 vector */
            if (D0 == 2) {
                if (Cdir_y - 0x80 > 0xF00) {
                    Em21_r1_set(pEm, 10);
                }
            } else if (((D0 << 10) + 0x780 & 0xFFF) < Cdir_y && Cdir_y < ((D0 << 10) + 0x880 & 0xFFF)) {
                Em21_r1_set(pEm, 10);
            }
        }
        if (pEm->Free.em21.Sca_cnt > 10) {
            if (!(Rnd() & 0x7F)) {
                Em21_r1_set(pEm, 7);
            } else {
                Em21_r1_set(pEm, 8);
            }
        }
        if (pEm->Spd.v.x > 100) {
            pEm->Spd.v.x -= 4;
        }
        pEm->Free.em21.Sca_cnt++;
    } else {
        pEm->Free.em21.Sca_cnt = 0;
    }
}

/* Picks the attack while the player lives: 13 when another one is pecking the player in sight; else, one at a time
   (EM21_ROOM_ATTACK_TAKEN), 11 or 13 in range and facing the player, or 12 on touching the player at speed. After 10
   frames against the player it turns away (8) toward a random area. */
void Em21_attack_ck(ENEMY_WORK *pEm) {
    if (G.Player.Life < 0) {
        return;
    }
    if ((pEm->Free.em21.flags.w & (EM21_ST_SEES_PLAYER | EM21_ST_JOIN_PECK)) ==
        (EM21_ST_SEES_PLAYER | EM21_ST_JOIN_PECK)) {
        Em21_r1_set(pEm, 13);
        pEm->Free.em21.Na_cnt = 0;
        pEm->Free.em21.flags.h.lo &= ~(EM21_ST_JOIN_PECK | EM21_ST_NO_WANDER);
    } else if (pEm->Free.em21.Na_cnt != 0) {
        pEm->Free.em21.Na_cnt--;
    } else if (pEm->L_pl - 901 < 6299 && !(G.Room_enemy_flg & EM21_ROOM_ATTACK_TAKEN) &&
        (pEm->Free.em21.flags.h.lo & EM21_ST_SEES_PLAYER) &&
               !Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100)) {
        G.Room_enemy_flg |= EM21_ROOM_ATTACK_TAKEN;
        pEm->Free.em21.flags.h.lo |= EM21_ST_HAS_TURN;
        if (!(Rnd() & 0xF)) {
            Em21_r1_set(pEm, 11);
        } else {
            Em21_r1_set(pEm, 13);
        }
    } else if (pEm->At_em_no == 0) {
        if (pEm->Free.em21.Obj_cnt == 0 && pEm->Spd.v.x > 230 && !(G.Room_enemy_flg & EM21_ROOM_ATTACK_TAKEN) &&
            !Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100)) {
            Em21_r1_set(pEm, 12);
        }
        if (pEm->Free.em21.Obj_cnt > 10) {
            Em21_r1_set(pEm, 8);
            pEm->Free.em21.Idly_cnt = Rnd() & 0x7F;
            pEm->Free.em21.Idly_flg = Rnd_area();
        }
        if (pEm->Spd.v.x > 100) {
            pEm->Spd.v.x -= 4;
        }
        pEm->Free.em21.Obj_cnt++;
    } else {
        pEm->Free.em21.Obj_cnt = 0;
    }
}

/* Once the one pecking has let go (EM21_ST_PECK_OVER): flies off to a random area, with no attack for 30 frames. */
void Em21_run_away_ck(ENEMY_WORK *pEm) {
    if (pEm->Free.em21.flags.h.lo & EM21_ST_PECK_OVER) {
        Em21_atd_set(pEm, 350);
        pEm->Free.em21.Idly_cnt = Rnd() & 0x9D;
        pEm->Free.em21.Idly_flg = Rnd_area();
        pEm->Free.em21.Na_cnt = 30;
        Em21_r1_set(pEm, 4);
        pEm->Free.em21.flags.h.lo &= ~(EM21_ST_JOIN_PECK | EM21_ST_PECK_OVER | EM21_ST_NO_WANDER);
    }
}

/* Lands (routine 7) within 1800 of the player; called once the player is dead. */
void Em21_pl_dead_ck(ENEMY_WORK *pEm) {
    if (pEm->L_pl < 1800) {
        Em21_r1_set(pEm, 7);
    }
}

/* Gives back the room's turn to attack (EM21_ROOM_ATTACK_TAKEN) once its routine is not one of the attacks, 11 to
   14. EM21_ST_PL_PECKED_DEAD sets Pl_dead_cnt to 120. */
void Em21_lock_off_ck(ENEMY_WORK *pEm) {
    if ((pEm->Free.em21.flags.h.lo & EM21_ST_HAS_TURN) && !(pEm->Routine_1 > 10 && pEm->Routine_1 <= 14)) {
        G.Room_enemy_flg &= ~EM21_ROOM_ATTACK_TAKEN;
        pEm->Free.em21.flags.h.lo &= ~EM21_ST_HAS_TURN;
    }
    if (pEm->Free.em21.flags.h.lo & EM21_ST_PL_PECKED_DEAD) {
        pEm->Free.em21.flags.h.lo &= ~EM21_ST_PL_PECKED_DEAD;
        pEm->Free.em21.Pl_dead_cnt = 120;
    }
}

/* Sets Mask in the flags of every object of this kind but the one attacking, and clears their Idly counters. */
void Em21_set_flg_all(u32 Mask) {
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pEm;

    for (ppEm = &G.pEnemy[2]; ppEm != G.ppEnemy_end; ppEm++) {
        pEm = *ppEm;
        if (pEm->Id == 0x21 && !(pEm->Free.em21.flags.h.lo & EM21_ST_HAS_TURN)) {
            pEm->Free.em21.flags.h.lo |= Mask;
            pEm->Free.em21.Idly_cnt = 0;
            pEm->Free.em21.Idly_flg = 0;
        }
    }
}

/* Blood within 128 of the object, in a random direction. */
void Em_21_blood_call(ENEMY_WORK *pEm) {
    SVECTOR Svec;

    Svec.x = pEm->M.t.x + (s8)Rnd();
    Svec.y = pEm->M.t.y + (s8)Rnd();
    Svec.z = pEm->M.t.z + (s8)Rnd();
    Esp_call(0x12800, Rnd() * 16, &gIdentityMatrix, &Svec);
}

/* Blood of type 5 at the object, along its heading. Nothing calls it. */
void Em_21_blood_call2(ENEMY_WORK *pEm) {
    SVECTOR Svec;

    Svec.x = pEm->M.t.x;
    Svec.y = pEm->M.t.y;
    Svec.z = pEm->M.t.z;
    Esp_call(0x50C00, pEm->Cdir.y, &gIdentityMatrix, &Svec);
}

/* Starts Num feathers, each at a random place within 512 of the object. */
void Em_21_feather_call(ENEMY_WORK *pEm, s32 Num) {
    SVECTOR Svec;

    while (--Num != -1) {
        Svec.x = pEm->M.t.x + (s8)Rnd() * 4;
        Svec.y = pEm->M.t.y + (s8)Rnd() * 4;
        Svec.z = pEm->M.t.z + (s8)Rnd() * 4;
        Esp_call(0x0C000800, Rnd() * 16, &gIdentityMatrix, &Svec);
    }
}

/* Sets the width and depth of the hit box. */
void Em21_atd_set(ENEMY_WORK *pEm, s32 Size) {
    pEm->Atd[0].At_w = Size;
    pEm->Atd[0].At_d = Size;
    pEm->Atd[0].W = Size;
    pEm->Atd[0].D = Size;
}

/* The player's routine while pecked (G.pPldamage_Em): the entry for Routine_1. */
void Pldamege_Em121(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Pldamage_Em21_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player pecked: animation 0 once, then 1 over and over until the peck ends and sets step 3; then animation 2
   and back to normal, or to the death routine. */
void Em21_pldm00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w =0x700;
        pEm->Routine_2 = 1;
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->anim.w =0x01000700;
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x200);
        break;
    case 3:
        if (G.Player.Life < 0) {
            G.Player.Routine_0 = 3;
            G.Player.Routine_1 = 0;
            G.Player.Routine_2 = 0;
            G.Player.Routine_3 = 0;
            break;
        }
        pEm->anim.w =0x02000700;
        pEm->Routine_2 = 4;
    case 4:
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->anim.w =0x01000700;
            Em21_r0_set((ENEMY_WORK *)&G.Player, 1, 0);
        }
        break;
    case 5:
        break;
    }
}

void Em21_dummy_br(void) {

}

void Em21_dummy(void) {

}
