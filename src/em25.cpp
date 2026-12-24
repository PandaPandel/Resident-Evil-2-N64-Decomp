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
#include "sce.h"
#include "snd.h"
#include "spl.h"
#include "em25.h"

#define EM_LIFE_TYPE 0x25
#include "em_life.h"

/* Set_poison's Type */
#define POISON_IN_WORLD  0x80 /* it starts in the world, else it hangs from part 0 */
#define POISON_KIND_MASK 0x7F /* a number: the effect's kind */

void Em25_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Move_floor(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv000(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Move_ceiling(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv001(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv011(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv071(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em25_ceiling_avoid_other(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Move_walldown(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall200(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall30(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall40(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall50(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall60(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall70(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Move_wallset(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall001(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Mv_wall201(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl111(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl112(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl210(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_ftl211(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_dm_fire2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml100(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml101(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml102(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml200(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_nml201(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_ftl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_ftl10(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_ftl20(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_ftl200(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void em25_die_burn(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em25_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

/* X Y Z, W D, Ofs_x Ofs_z Ofs_y, At_w At_d At_h, Atw_x Atw_z */
AT_DATA Em25_hit_tbl[] = {
    { 0, 0, 0, 800, 800, 0, 0, -1400, 1000, 1000, 1400, 0, 0 },
    { 0, 0, 0, 30, 30, 0, 0, -100, 1000, 1000, 1400, 0, 0 },
    { 0, 0, 0, 30, 30, 0, 0, 0, 1000, 1000, 1400, 0, 0 },
    { 0, 0, 0, 5, 5, 0, 0, -1, 5, 5, 1, 0, 0 },
};

ObjMoveFunc Em25_routine_0[] = {
    Em25_Init,
    Em25_Move,
    Em25_Damage,
    Em25_Die,
    Em25_Scenario,
    NULL,
    NULL,
    Em25_Dead,
};

ObjMoveFunc Em25_move_tbl[] = {
    Em25_Move_floor,
    Em25_Move_ceiling,
    Em25_Move_walldown,
    Em25_Move_wallset,
};

ObjMoveFunc Em25_floor_tbl[] = {
    Em25_mv000,
    Em25_mv01,
    Em25_mv01,
    Em25_mv01,
    Em25_mv04,
    Em25_mv05,
    Em25_mv05,
    Em25_mv07,
    Em25_mv08,
    Em25_mv09,
};

Em25WalkStep Em25_mv01_tbl[3] = {
    { 2, 48, 100 },
    { 3, 16, 60 },
    { 3, 16, 20 },
};

ObjMoveFunc Em25_ceiling_tbl[] = {
    Em25_mv001,
    Em25_mv011,
    Em25_mv011,
    Em25_mv011,
    Em25_mv04,
    Em25_mv05,
    Em25_mv05,
    Em25_mv071,
    Em25_mv08,
    Em25_mv09,
    Em25_mv0a,
    em25_ceiling_avoid_other,
};

ObjMoveFunc move_wall_tbl[] = {
    Em25_Mv_wall000,
    Em25_Mv_wall10,
    Em25_Mv_wall200,
    Em25_Mv_wall30,
    Em25_Mv_wall40,
    Em25_Mv_wall50,
    Em25_Mv_wall60,
    Em25_Mv_wall70,
};

s16 ceil_turn_tbl[] = {
    64, -64, 64, -64, 32, -64, 64, -32,
};

ObjMoveFunc move_wallset_tbl[] = {
    Em25_Mv_wall001,
    Em25_Mv_wall10,
    Em25_Mv_wall201,
    Em25_Mv_wall30,
    Em25_Mv_wall40,
    Em25_Mv_wall50,
    Em25_Mv_wall60,
    Em25_Mv_wall70,
};

ObjMoveFunc Em25_dm[] = {
    Em25_dm_nml,
    Em25_dm_nml,
    Em25_dm_nml,
    Em25_dm_combo,
    Em25_dm_ftl,
    Em25_dm_ftl,
    Em25_dm_ftl,
    Em25_dm_ftl,
    Em25_dm_gnml,
    Em25_dm_fire,
    Em25_dm_H2SO4,
    Em25_dm_nml,
    Em25_dm_nml,
    Em25_dm_spark,
    Em25_dm_combo,
    Em25_dm_fire2,
    Em25_dm_ftl,
    Em25_dm_combo,
    Em25_dm_nml,
};

ObjMoveFunc dmg_nml_tbl_em25[] = {
    Em25_dm_nml00,
    Em25_dm_nml10,
    Em25_dm_nml20,
    Em25_dm_nml20,
};

u8 next_rtn_tbl[] = {
    1, 9, 1, 9, 1, 5, 1, 5,
};

ObjMoveFunc dmg_ftl_tbl[] = {
    Em25_dm_ftl00,
    Em25_dm_ftl10,
    Em25_dm_ftl20,
    Em25_dm_ftl20,
};

ObjMoveFunc dm_ftl11_tbl[] = {
    Em25_dm_ftl110,
    Em25_dm_ftl111,
    Em25_dm_ftl112,
};

ObjMoveFunc dm_ftl21_tbl[] = {
    Em25_dm_ftl210,
    Em25_dm_ftl211,
    Em25_dm_ftl112,
};

u8 hitmark_tbl00[] = {
    0, 1, 2, 0x13,
};

ObjMoveFunc em25_die_tbl[] = {
    Em25_Die_nml,
    Em25_Die_nml,
    Em25_Die_nml,
    Em25_Die_nml,
    Em25_Die_ftl,
    Em25_Die_ftl,
    Em25_Die_ftl,
    Em25_Die_ftl,
    Em25_Die_fire,
    em25_die_burn,
    Em25_Die_H2SO4,
    Em25_Die_nml,
    Em25_Die_nml,
    Em25_Die_spark,
    Em25_Die_nml,
    em25_die_burn,
    Em25_Die_ftl,
    Em25_Die_nml,
    Em25_Die_nml,
};

ObjMoveFunc die_nml_tbl_em25[] = {
    Em25_Die_nml00,
    Em25_Die_nml10,
    Em25_Die_nml20,
    Em25_Die_nml20,
};

ObjMoveFunc die_nml10_tbl[] = {
    Em25_Die_nml100,
    Em25_Die_nml101,
    Em25_Die_nml102,
};

SVECTOR shibuki_tbl[] = {
    { 0, 0, 0, 0 },
    { 250, 0, 500, 0 },
    { 250, 0, -500, 0 },
    { 500, 0, 1000, 0 },
    { 500, 0, -1000, 0 },
    { 750, 0, 500, 0 },
    { 750, 0, -500, 0 },
    { 1000, 0, 0, 0 },
};

ObjMoveFunc die_nml20_tbl[] = {
    Em25_Die_nml200,
    Em25_Die_nml201,
    Em25_Die_nml102,
};

ObjMoveFunc die_ftl_tbl[] = {
    Em25_Die_ftl00,
    Em25_Die_ftl10,
    Em25_Die_ftl20,
    Em25_Die_ftl20,
};

ObjMoveFunc die_ftl20_tbl[] = {
    Em25_Die_ftl200,
    Em25_Die_nml201,
    Em25_Die_nml102,
};

u8 float_fy[] = {
    0, 8, 0x10, 0x20, 0x20, 0x10, 8, 0,
};

EM25_BLOOD_TBL blood_id_tbl_em25[] = {
    { 0, 0x19, 0, 0, 0x2000 },
    { 0, 0x19, 0, 0, 0x2800 },
    { 9, 0xA, 2, 0, 0x800 },
    { 0, 9, 0, 0, 0x1000 },
    { 0x85, 3, 0, 0, 0x1400 },
    { 0x85, 4, 0, 0, 0x1000 },
    { 0x84, 0xF, 0, 0, 0xC00 },
    { 0x84, 0xF, 0, 0, 0x1400 },
    { 0x1A, 0, 0, 0, 0x1800 },
    { 0x86, 0, 0, 0, 0x1000 },
    { 0x84, 0xC, 0, 0, 0x1000 },
};

u8 foot_se_tbl[] = {
    0, 8, 9, 8,
};

u8 biripos_tbl[] = {
    0, 3, 6, 9, 0xB, 0, 0x10, 0x13, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

/* Each frame: the timers, the routine for Routine_0, the floor number from its height, then objects, walls, shadow
   and sparks. While G.Stop_flg halts it, a body on the water still follows the water's height. */
void Em125(ENEMY_WORK *pEm) {
    s32 y;

    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (pEm->Free.em25.No_fire != 0) {
            pEm->Free.em25.No_fire--;
        }
        Em25_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        pEm->nFloor = -pEm->M.t.y / 1800;
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_CRAWLABLE | SCA_ID_STOPS_ENEMIES);
        Em25_kage_move(pEm);
        Em25_spark_move(pEm);
    } else if (pEm->Free.em25.on_water != 0) {
        y = Water_ck(pEm->M.t.x, pEm->M.t.z) + 70;
        if (y < pEm->Ground) {
            pEm->M.t.y = y;
        } else {
            pEm->M.t.y = pEm->Ground;
        }
    }
}

void Em25_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 r;
    u32 i;
    PARTS_W *part;
    EM25_FREE *pFp;
    *(s32 *)&pEm->Routine_0 = 0x01000000;
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_3;
    r = Rnd() & 3;
    pEm->Life = ((G.System_flg & SYS_EASY) ? Em25_life_easy[Rnd() & 0xF]
                                                         : Em25_life[Rnd() & 0xF]) + r;
    pEm->D_life_u = 6;
    pEm->D_life_c = 6;
    pEm->D_life_d = 6;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) {
        ((u32 *)&pEm->Free)[i] = 0;
    }
    pEm->anim.w = 0x01000000;
    Joint_move(pEm, Kan, Seq, 0x100);
    pEm->Neck_flg = 0;
    pEm->Neck_no = 8;
    part = &pEm->pSin_parts_ptr[8];
    part->Free.neck.Add_dir_y = 0x60;
    part->Free.neck.Add_dir_z = 0x60;
    part->Free.neck.L_rot_y = 0x200;
    part->Free.neck.N_rot_y = 0;
    part->Free.neck.N_rot_z = 0;
    part->Free.neck.L_rot_z = 0x138;
    Kage_work_set(&pEm->pKage_work, 0, 0x03200320, 0, &pEm->M.t);
    pFp = &pEm->Free.em25;
    pFp->Foot_cnt = 8;
    pEm->nOba = 1;
    pEm->Atd[0] = Em25_hit_tbl[0];
    pEm->Eff_at_r = 800;
    if (Ck_em_id(pEm, &pFp->other, 0x25, 1) == 0) {
        pFp->other = NULL;
    }
    switch (pEm->Type & EM25_TYPE_PLACE_MASK) {
    case EM25_TYPE_FLOOR:
        pFp->Place = 0;
        pFp->Flip = 0;
        pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
        break;
    case 1:
        break;
    case EM25_TYPE_CEILING:
    case 3:
        pFp->Place = 1;
        pFp->Flip = 0x800;
        pEm->Cdir.z = 0x800;
        pEm->Atd[0].Ofs_y = 0;
        pEm->Be_flg |= EM_BE_HITTABLE_HIGH;
        pFp->Down_point = pEm->M.t.y + 1250;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        pFp->Place = 3;
        pFp->Flip = 0x800;
        pFp->Wall_pos = ((u8)pEm->Type - 4) >> 1;
        pEm->Cdir.y = pFp->Wall_pos << 10;
        pEm->Atd[0] = Em25_hit_tbl[2];
        Sca_ck_hit(&pEm->M.t, 800, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES);
        Ck_lock_wall(pEm);
        if ((pEm->Type & EM25_TYPE_CLIMB_MASK) == 0) {
            pFp->Down_point = -3960;
        } else {
            pFp->Down_point = ((pEm->Type & EM25_TYPE_CLIMB_MASK) >> 4) * -1800 + 1250;
        }
        pFp->Kage_routine = 1;
        break;
    }
}

/* Moving: picks the target, runs the routines of the surface it is on (Place: floor, ceiling, wall, or the wall it
   was set on), and keeps the routine it is in so that a hit can put it back (Rno1_bak to Rno3_bak). */
void Em25_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    Get_target_pl_em25(pEm);
    Em25_move_tbl[pEm->Free.em25.Place](pEm, Kan, Seq);
    Set_gunrange(pEm);
    if (pEm->Free.em25.at_cnt != 0) {
        pEm->Free.em25.at_cnt--;
    }
    if (pFp->Nowall_cnt != 0) {
        pFp->Nowall_cnt--;
    }
    if (pFp->sch_flg != 0) {
        pFp->sc_timer++;
    } else {
        pFp->sc_timer = 0;
        pFp->Rno1_bak = pEm->Routine_1;
        pFp->Rno2_bak = pEm->Routine_2;
        pFp->Rno3_bak = pEm->Routine_3;
    }
}

void Em25_Move_floor(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em25_floor_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Waits for a random time of up to 31 frames, then walks (routine 1) or turns (4). */
void Em25_mv_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x300;
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() + 10) & 0x1F;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x400);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            if (Rnd() & 1) {
                *(s32 *)&pEm->Routine_0 = 0x01040000;
            }
        }
        break;
    }
}

void Em25_mv000(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u16 LL;
    s16 Dir0;

    Em25_mv_taiki(pEm, Kan, Seq);
    if (pEm->Free.em25.Target_pl != 0) {
        LL = pEm->L_spl;
    } else {
        LL = pEm->L_pl;
    }
    Dir0 = Em25_goto00(pEm, 0x80);
    Em25_goto00(pEm, 0x100);
    if ((s16)Em25_goto00(pEm, 0x400) != 0 && LL < 8000) {
        *(s32 *)&pEm->Routine_0 = 0x01050000;
    }
    if (G.Room_player_flg & ROOM_PL_SHOT) {
        *(s32 *)&pEm->Routine_0 = 0x01090000;
        if (Rnd() & 1) {
            *(s32 *)&pEm->Routine_0 = 0x01050000;
        }
    }
    if (pEm->Free.em25.at_cnt == 0) {
        if (LL < 7500 && Dir0 == 0 && LL > 3000) {
            *(s32 *)&pEm->Routine_0 = 0x01070000;
        }
        if (LL < 6000 && Dir0 == 0 && LL > 1000) {
            if ((0x340 >> (Rnd() & 0xF)) & 1) {
                *(s32 *)&pEm->Routine_0 = 0x01080000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
            }
        }
    }
}

/* Walks for a random time of up to 46 frames, turning to the target; Routine_1, 1 to 3, picks the animation, the
   turn and the speed. On the floor it stops within 1500 of the target. */
void Em25_mv01(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (Em25_mv01_tbl[pEm->Routine_1 - 1].state << 24) + 0x300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.z = 0;
        pEm->Timer0 = Rnd() & 0x2E;
        /* fallthrough */
    case 1:
        pEm->Cdir.y += Em25_goto00(pEm, Em25_mv01_tbl[pEm->Routine_1 - 1].mask);
        Joint_move(pEm, Kan, Seq, 0x400);
        Set_foot_se(pEm);
        Em25_foot_set(pEm, 1);
        pEm->Timer1 = pEm->Spd.v.x;
        pEm->Spd.v.x += Em25_mv01_tbl[pEm->Routine_1 - 1].speed;
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        } else if (pEm->Free.em25.Place == 0) {
            if (((pEm->Free.em25.Target_pl != 0) ? (pEm->L_spl & L_SPL_DIST_MASK) : pEm->L_pl) < 1500) {
                *(s32 *)&pEm->Routine_0 = 0x01000000;
            }
        }
        break;
    }
    Add_speedXZ(pEm, pEm->Free.em25.Flip);
}

/* Turns to one side or the other, at random, for a random time of up to 63 frames. */
void Em25_mv04(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x03000300;
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() + 10) & 0x3F;
        pEm->Timer1 = 24;
        if (Rnd() & 1) {
            pEm->Timer1 = -24;
        }
        if (pEm->Free.em25.Place != 0) {
            pEm->Timer1 = -pEm->Timer1;
        }
        /* fallthrough */
    case 1:
        pEm->Cdir.y += pEm->Timer1;
        Joint_move(pEm, Kan, Seq, 0x400);
        Set_foot_se(pEm);
        if (--pEm->Timer0 == -1) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
        }
        break;
    }
}

void Em25_mv05(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em25TurnStep Em25_mv03_tbl[2] = { { 2, 0x80 }, { 3, 0x20 } };
    s16 Add_dir;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = (Em25_mv03_tbl[pEm->Routine_1 - 5].state << 24) + 0x300;
        pEm->Routine_2 = 1;
        pEm->Timer1 = (Rnd() & 0x1F) + 60;
        /* fallthrough */
    case 1:
        Add_dir = Em25_goto00(pEm, Em25_mv03_tbl[pEm->Routine_1 - 5].mask);
        pEm->Cdir.y += Add_dir;
        if (--pEm->Timer1 == -1 || Add_dir == 0) {
            pEm->Routine_2 = 2;
        }
        Joint_move(pEm, Kan, Seq, 0x400);
        Set_foot_se(pEm);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        break;
    }
}

/* The lunge on the floor: turns to the target, then runs at it at 300 a frame until it strikes, touches something,
   has the target out of its front or runs out of time. No attack for 15 frames after. */
void Em25_mv07(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s16 turn;

    if (pEm->Free.em25.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.z = 0;
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Spd.v.x = 100;
        Add_speedXZ(pEm, 0);
        break;
    case 2:
        pEm->anim.w = 0x05000300;
        pEm->Timer0 = (Rnd() & 0x1F) + 20;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        turn = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x40);
        pEm->Cdir.y += turn;
        Joint_move(pEm, Kan, Seq, 0x400);
        if (turn == 0) {
            pEm->Routine_2 = 4;
        }
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 6;
        }
        break;
    case 4:
        pEm->anim.w = 0x05000300;
        pEm->Routine_2 = 5;
        pEm->Timer0 = (Rnd() & 0x1F) + 10;
        pEm->Spd.v.x = 300;
        /* fallthrough */
    case 5:
        Goto00(pEm, pTg->M.t.x, pTg->M.t.z, 0x10);
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
        Joint_move(pEm, Kan, Seq, 0x400);
        if (--pEm->Timer0 == -1 || pEm->At_em_no != 0xFF || (pEm->Sca_info.w & SCA_HIT_WALL) ||
                Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x200) != 0) {
            pEm->Routine_2 = 6;
        }
        if (Em25_atck_ck(pEm, 1500, 0x10CC)) {
            pEm->Routine_2 = 6;
        }
        break;
    case 6:
        pEm->anim.w = 0x07000300;
        pEm->Spd.v.x = 100;
        pEm->Routine_2 = 7;
        /* fallthrough */
    case 7:
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 8:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Free.em25.at_cnt = 15;
        break;
    }
    Set_foot_se(pEm);
}

void Em25_mv08(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Off_sv; // never used

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x0B000300;
        Set_poison(pEm, pEm->Free.em25.Place + 8, pEm->Cdir.y + pEm->Free.em25.Flip);
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 3:
        if (!Em25_mv08sp(pEm, Kan, Seq)) {
            break;
        }
        /* fallthrough */
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Free.em25.at_cnt = 15;
        break;
    }
    Set_foot_se(pEm);
    Em_seq_sound(pEm);
}

s32 Em25_mv08sp(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 type;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->anim.w = 0x0A000300;
        /* fallthrough */
    case 1:
        Joint_move(pEm, Kan, Seq, 0x400);
        if (*pEm->pNow_seq & SEQ_MARK_1) {
            pEm->Routine_3 = 2;
            Snd_se_enem(3, pEm);
            if (pEm->Free.em25.Place < 2) {
                Set_poison(pEm, pEm->Free.em25.Place + 8, pEm->Cdir.y + pEm->Free.em25.Flip);
                return 0;
            }
            if (((pEm->Free.em25.Target_pl != 0) ? (pEm->L_spl & L_SPL_DIST_MASK) : pEm->L_pl) < 3000) {
                type = POISON_IN_WORLD | 9;
            } else {
                type = POISON_IN_WORLD | 8;
            }
            Set_poison(pEm, type, Get_wallshot(pEm));
            return 0;
        }
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->Routine_3 = 3;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

/* side step: turns to the target while it moves in a random direction, to either side of it */
void Em25_mv09(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    MATRIX Tm;
    SVECTOR Tsv;
    ENEMY_WORK *pTg;

    if (pEm->Free.em25.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x08000300;
        pEm->Routine_2 = 1;
        Tsv.y = Direction_ck(pEm->M.t.x, pEm->M.t.z, pTg->M.t.x, pTg->M.t.z);
        Tsv.x = 0;
        Tsv.y += 0x380 + Rnd() + (Rnd() & 1) * 0x800;
        Tsv.z = 0;
        pEm->Timer0 = Tsv.y;
        RotMatrix(&Tsv, &Tm);
        Tsv.x = (Rnd() & 0x3F) + 400;
        Tsv.y = 0;
        Tsv.z = 0;
        ApplyMatrixSV(&Tm, &Tsv, &pEm->Spd.v);
        /* fallthrough */
    case 1:
        pEm->Cdir.y += Em25_goto00(pEm, 0x60);
        Add_speedXZ(pEm, pEm->Free.em25.Flip + pEm->Timer0);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Free.em25.sc_timer = 0;
        break;
    }
}

void Em25_Move_ceiling(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em25_ceiling_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Waits on the ceiling. A shot moves it (routine 5 or 9). Free to attack (at_cnt 0): within 7500 it walks (1), or
   at times charges a target ahead (7); within 3000 with the target ahead it charges or starts routine 8. */
void Em25_mv001(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u16 LL;
    s16 Dir0;
    Em25_mv_taiki(pEm, Kan, Seq);
    if (pEm->Free.em25.Target_pl != 0) {
        LL = pEm->L_spl;
    } else {
        LL = pEm->L_pl;
    }
    Dir0 = Em25_goto00(pEm, 0x80);
    Em25_goto00(pEm, 0x100);
    Em25_goto00(pEm, 0x400);
    if (G.Room_player_flg & ROOM_PL_SHOT) {
        *(s32 *)&pEm->Routine_0 = 0x01090000;
        if (Rnd() & 1) {
            *(s32 *)&pEm->Routine_0 = 0x01050000;
        }
    }
    if (pEm->Free.em25.at_cnt == 0) {
        if (LL > 3000 && LL < 7500) {
            if (Dir0 == 0 && ((0x340 >> (Rnd() & 0xF)) & 1)) {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
            }
        }
        if (LL < 3000 && Dir0 == 0) {
            if ((0x340 >> (Rnd() & 0xF)) & 1) {
                *(s32 *)&pEm->Routine_0 = 0x01080000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01070000;
            }
        }
    }
}

/* ceiling walk: at a wall it turns from the other one (Free.other) when that is near, else starts down the wall
   unless one is already on its way (EM25_ROOM_WAY_TAKEN) */
void Em25_mv011(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *other;
    s32 dist;
    s32 wall;
    EM25_FREE *pFp;

    Em25_mv01(pEm, Kan, Seq);
    other = pEm->Free.em25.other;
    dist = 9999;
    if (other != NULL && other->Routine_0 != 7) {
        dist = SquareRoot0((pEm->M.t.x - other->M.t.x) * (pEm->M.t.x - other->M.t.x) +
                           (pEm->M.t.z - other->M.t.z) * (pEm->M.t.z - other->M.t.z));
        if (other->Free.em25.Place < 2) {
            dist = 9999;
        }
    }
    if (Sca_ck_hit(&pEm->M.t, 800, 1 << pEm->nFloor, SCA_ID_CRAWLABLE) == 0) {
        if (Sca_ck_hit(&pEm->M.t, 800, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES) != 0) {
            if (dist < 2500) {
                pEm->Routine_1 = (other != NULL) ? 0xB : 4;
                *(s16 *)&pEm->Routine_2 = 0;
            } else if (pEm->Free.em25.Nowall_cnt == 0 && !(G.Room_enemy_flg & EM25_ROOM_WAY_TAKEN)) {
                wall = Ck_lock_wall(pEm);
                pFp = &pEm->Free.em25;
                pFp->Wall_pos = wall;
                if (pFp->Wall_pos != 0) {
                    pEm->Free.em25.Wall_pos--;
                    if (Ck_wall_edge(pEm, 0x400) == 0 && Ck_wall_edge(pEm, -0x400) == 0) {
                        if (Ck_near_wall(pEm, pEm->Free.em25.pWall, pEm->Free.em25.Wall_pos)) {
                            pEm->Routine_1 = 10;
                            *(s16 *)&pEm->Routine_2 = 0;
                            pEm->Free.em25.Cont_flg = 1;
                            G.Room_enemy_flg |= EM25_ROOM_WAY_TAKEN;
                        }
                    }
                }
            } else {
                pEm->Routine_1 = 4;
                *(s16 *)&pEm->Routine_2 = 0;
            }
        }
    }
}

/* The charge on the ceiling: Em25_mv07's steps, but it spits every 12 frames of the run instead of striking. No
   attack for 60 frames after. */
void Em25_mv071(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Add_dir;
    s32 done;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x04000300;
        pEm->Routine_2 = 1;
        pEm->Spd.v.z = 0;
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Spd.v.x = 100;
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
        break;
    case 2:
        pEm->anim.w = 0x05000300;
        pEm->Timer0 = (Rnd() & 0x1F) + 45;
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        Add_dir = Em25_goto00(pEm, 0x40);
        pEm->Cdir.y += Add_dir;
        Joint_move(pEm, Kan, Seq, 0x400);
        if (Add_dir == 0) {
            pEm->Routine_2 = 4;
        }
        if (--pEm->Timer0 == -1) {
            pEm->Routine_2 = 6;
        }
        break;
    case 4:
        pEm->anim.w = 0x05000300;
        pEm->Routine_2 = 5;
        pEm->Timer0 = (Rnd() & 0x1F) + 10;
        pEm->Timer2 = 1;
        pEm->Spd.v.x = 300;
        /* fallthrough */
    case 5:
        pEm->Cdir.y += Em25_goto00(pEm, 0x10);
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
        Joint_move(pEm, Kan, Seq, 0x400);
        if (--pEm->Timer2 == 0) {
            Snd_se_enem(3, pEm);
            Set_poison(pEm, POISON_IN_WORLD | 10, pEm->Cdir.y);
            pEm->Timer2 = 12;
        }
        done = (--pEm->Timer0 == -1 || (Add_dir = Em25_goto00(pEm, 0x200)) != 0);
        if (done || (pEm->Sca_info.w & SCA_HIT_WALL) || pEm->At_em_no != 0xFF) {
            pEm->Routine_2 = 6;
        }
        break;
    case 6:
        pEm->anim.w = 0x07000300;
        pEm->Spd.v.x = 100;
        pEm->Routine_2 = 7;
        /* fallthrough */
    case 7:
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 8:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Free.em25.at_cnt = 60;
        break;
    }
    Set_foot_se(pEm);
}

/* From the ceiling to the wall: turns to face the wall (Sc_dir), crawls over the corner, and starts down
   (Em25_Mv_wall000). The next one may take the way then (EM25_ROOM_WAY_TAKEN). */
void Em25_mv0a(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Cdir.y &= 0xFFF;
        pEm->Timer0 = (pEm->Free.em25.Sc_dir - pEm->Cdir.y) & 0xFFF;
        pEm->Timer1 = 24;
        if (pEm->Timer0 & 0x800) {
            pEm->Timer0 = (pEm->Cdir.y - pEm->Free.em25.Sc_dir) & 0xFFF;
            pEm->Timer1 = -pEm->Timer1;
        }
        pEm->anim.w = 0x03000300;
        /* fallthrough */
    case 1:
        if (pEm->Timer0 > 0) {
            pEm->Cdir.y += pEm->Timer1;
            pEm->Timer0 -= 24;
        } else {
            pEm->Routine_2 = 2;
            pEm->Cdir.y = pEm->Free.em25.Sc_dir;
        }
        Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        pEm->Routine_2 = 3;
        pEm->Spd.v.x = 25;
        pEm->Spd.v.z = 0;
        pEm->Atd[0] = Em25_hit_tbl[1];
        pEm->anim.w = 0x0E000300;
        /* fallthrough */
    case 3:
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Free.em25.Place = 2;
            pEm->Spd.v.x = 450;
            Add_speedXZ(pEm, pEm->Free.em25.Flip);
            pEm->Free.em25.Cont_flg = 0;
            pEm->M.t.y += 1250;
            pEm->Free.em25.Down_point = pEm->M.t.y;
            G.Room_enemy_flg &= ~EM25_ROOM_WAY_TAKEN;
            Em25_Mv_wall000(pEm, Kan, Seq);
        }
        break;
    }
    Set_foot_se(pEm);
}

void em25_ceiling_avoid_other(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *target = pEm->Free.em25.other;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x02000300;
        pEm->Timer0 = 60;
        pEm->Timer1 = Goto00_ck(pEm, target->M.t.x, target->M.t.z, 0x40);
    }
    pEm->Cdir.y += pEm->Timer1;
    Joint_move(pEm, Kan, Seq, 0x400);
    Set_foot_se(pEm);
    Em25_foot_set(pEm, 1);
    pEm->Spd.v.x += Em25_mv01_tbl[0].speed;
    if (--pEm->Timer0 == 0) {
        *(s32 *)&pEm->Routine_0 = 0x01000000;
    }
    if (!(pEm->Sca_info.w & SCA_HIT_WALL)) {
        Add_speedXZ(pEm, pEm->Free.em25.Flip);
    }
}

void Em25_Move_walldown(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_wall_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em25_wall_init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em25.Wall_pos & 1) {
        pEm->Cdir.z = 0;
        pEm->Cdir.x = pEm->Cdir.y;
    } else {
        pEm->Cdir.x = 0;
        pEm->Cdir.z = 0x400;
    }
    pEm->Atd[0] = Em25_hit_tbl[2];
    pEm->Free.em25.Kage_routine = 1;
    pEm->Free.em25.Sc_dir = 0;
    pEm->anim.w = 0x300;
    Joint_move(pEm, Kan, Seq, 0x400);
}

/* Starts on the wall: more than 3500 above the target it first crawls down to that height, or where there is water
   to 2200 above the surface (routine 1), then waits (routine 2). */
void Em25_Mv_wall000(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s32 dist;
    s32 water;
    s32 top;

    Em25_wall_init(pEm, Kan, Seq);
    if (pEm->Free.em25.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    dist = pTg->M.t.y - pEm->M.t.y;
    if (dist > 3500) {
        water = Water_ck(pEm->M.t.x, pEm->M.t.z);
        if (water >= pEm->Ground) {
            pEm->Timer0 = (dist - 3500) / 100;
        } else {
            top = pEm->M.t.y + 2200;
            pEm->Timer0 = (water - top) / 100;
            if (pEm->Timer0 < 0) {
                pEm->Timer0 = 0;
            }
        }
        if (pEm->Timer0 != 0) {
            pEm->Timer0 += Rnd() & 3;
            pEm->Routine_1 = 1;
            pEm->Free.em25.Em_next = 2;
            *(s16 *)&pEm->Routine_2 = 0;
            return;
        }
    }
    pEm->Routine_1 = 2;
    *(s16 *)&pEm->Routine_2 = 0x100;
    pEm->Timer0 = (Rnd() & 0xF) + 30;
}

/* Crawls along the wall for Timer0 frames, then goes to routine Em_next. */
void Em25_Mv_wall10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = 100;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->anim.w = 0x02000300;
    }
    if (pEm->Timer0 != 0) {
        Em25_add_speed(pEm, 0, 0, 0);
        pEm->Timer0--;
    }
    Joint_move(pEm, Kan, Seq, 0x400);
    Set_foot_se(pEm);
    if (pEm->Timer0 == 0) {
        *(s16 *)&pEm->Routine_2 = 0;
        pEm->Routine_1 = pEm->Free.em25.Em_next;
        pEm->Timer0 = (Rnd() & 0xF) + 15;
    }
}

void Em25_Mv_wall200(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x300;
    }
    Joint_move(pEm, Kan, Seq, 0x400);
    if (--pEm->Timer0 == 0) {
        if (((pEm->Free.em25.Target_pl != 0) ? (pEm->L_spl & L_SPL_DIST_MASK) : pEm->L_pl) < 3000 &&
            ((0x340 >> (Rnd() & 0xF)) & 1)) {
            pEm->Routine_1 = 7;
        } else {
            pEm->Routine_1 = 3;
        }
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

void Em25_Mv_wall30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer1 = Ck_wall_to_pl(pEm, 0x20);
        if (pEm->Timer1 == 0) {
            pEm->Routine_1 = 7;
            *(s16 *)&pEm->Routine_2 = 0;
            break;
        }
        pEm->Timer0 = (pEm->Timer1 > 0) ? 0x400 : -0x400;
        if (pEm->Free.em25.Wall_pos == 0) {
            pEm->Timer0 = -pEm->Timer0;
        }
        /* fallthrough */
    case 1:
        pEm->Routine_2 = 2;
        pEm->Timer2 = (Rnd() & 0xF) + 15;
        pEm->anim.w = 0x02000300;
        /* fallthrough */
    case 2:
        Em25_wall_rot(pEm, pEm->Timer1);
        if ((pEm->Free.em25.Sc_dir & 0xFFF) == (pEm->Timer0 & 0xFFF)) {
            pEm->Routine_1 = 6;
            *(s16 *)&pEm->Routine_2 = 0;
        } else if (--pEm->Timer2 == 0) {
            pEm->Routine_2 = 3;
            pEm->Timer2 = (Rnd() & 0xF) + 1;
            pEm->anim.w = 0x300;
        }
        break;
    case 3:
        if (--pEm->Timer2 == 0) {
            pEm->Routine_2 = 1;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x400);
    Set_foot_se(pEm);
}

/* wall turn until it faces up, then the climb to Down_point, one at a time (EM25_ROOM_WAY_TAKEN) */
void Em25_Mv_wall40(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 turn;
    u16 dd;
    s32 back;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        if (pEm->Free.em25.Em_next == 0) {
            s16 *turns = ceil_turn_tbl;

            pEm->Timer1 = turns[Rnd() & 7];
        } else {
            pEm->Timer1 = 0x40;
        }
        pEm->Free.em25.Cont_flg = 1;
        /* fallthrough */
    case 1:
        pEm->Routine_2 = 2;
        if (pEm->Free.em25.Em_next == 0) {
            pEm->Timer2 = (Rnd() & 0xF) + 0xF;
        } else {
            pEm->Timer2 = -1;
        }
        if (abs_s32(pEm->Timer1) == 0x20) {
            pEm->anim.w = 0x02000300;
        } else {
            pEm->anim.w = 0x01000300;
        }
        /* fallthrough */
    case 2:
        Em25_wall_rot(pEm, pEm->Timer1);
        turn = abs_s32(pEm->Timer1);
        dd = pEm->Free.em25.Sc_dir;
        back = ((u16)turn) - 0x800;
        if (((u16)turn) * 2 >= (((dd & 0xFFF) + back) & 0xFFF)) {
            if (G.Room_enemy_flg & EM25_ROOM_WAY_TAKEN) {
                pEm->Routine_2 = 4;
                pEm->anim.w = 0x300;
            } else {
                pEm->Routine_2 = 5;
            }
        }
        if (--pEm->Timer2 == 0) {
            pEm->Routine_2 = 3;
            pEm->Timer2 = (Rnd() & 0xF) + 0xF;
            pEm->anim.w = 0x300;
        }
        break;
    case 3:
        if (--pEm->Timer2 == 0) {
            pEm->Routine_2 = 1;
        }
        break;
    case 4:
        if (G.Room_enemy_flg & EM25_ROOM_WAY_TAKEN) {
            break;
        }
        /* fallthrough */
    case 5:
        pEm->Routine_2 = 6;
        pEm->Free.em25.Sc_dir = 0x800;
        pEm->Free.em25.Cont_flg = 1;
        G.Room_enemy_flg |= EM25_ROOM_WAY_TAKEN;
        pEm->Spd.v.x = 100;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->anim.w = 0x02000300;
        break;
    case 6:
        Em25_add_speed(pEm, 0, 0, 0);
        if (pEm->M.t.y <= pEm->Free.em25.Down_point) {
            pEm->M.t.y = pEm->Free.em25.Down_point;
            pEm->Routine_1 = 5;
            *(s16 *)&pEm->Routine_2 = 0;
        }
        break;
    }
    Joint_move(pEm, Kan, Seq, 0x400);
    Set_foot_se(pEm);
}

/* From the wall to the ceiling: waits until the other one (Free.other), if on the ceiling, is 2500 off, then crawls
   over the corner. No wall for 150 frames after, and the way is free for the next (EM25_ROOM_WAY_TAKEN). */
void Em25_Mv_wall50(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *other;
    s32 dist = 9999;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        if (pEm->Free.em25.Wall_pos & 1) {
            pEm->Spd.v.x = 0;
            pEm->Spd.v.y = 25;
        } else {
            pEm->Spd.v.x = 25;
            pEm->Spd.v.y = 0;
        }
        pEm->Spd.v.z = 0;
        pEm->Atd[0] = Em25_hit_tbl[1];
        pEm->anim.w = 0x300;
        /* fallthrough */
    case 1:
        other = pEm->Free.em25.other;
        if (other != NULL && other->Routine_0 != 7) {
            dist = SquareRoot0((pEm->M.t.x - other->M.t.x) * (pEm->M.t.x - other->M.t.x) +
                               (pEm->M.t.z - other->M.t.z) * (pEm->M.t.z - other->M.t.z));
            if (other->Free.em25.Place != 1) {
                dist = 9999;
            }
        }
        if (dist > 2500) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x0E000300;
        }
        Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        Add_speedXYZ(pEm, 0, pEm->Free.em25.Sc_dir);
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->Free.em25.Place = 1;
            pEm->Free.em25.Flip = 0x800;
            if (pEm->Free.em25.Wall_pos & 1) {
                pEm->Cdir.y = pEm->Cdir.x + 0x800;
            } else {
                pEm->Cdir.y += 0x800;
            }
            pEm->Cdir.z = 0x800;
            pEm->Free.em25.Nowall_cnt = 150;
            pEm->Cdir.x = 0;
            pEm->Spd.v.x = 1225;
            pEm->M.t.y -= 475;
            Add_speedXZ(pEm, pEm->Free.em25.Flip);
            pEm->Atd[0] = Em25_hit_tbl[0];
            pEm->Atd[0].Ofs_y = 0;
            *(s32 *)&pEm->Routine_0 = 0x01000000;
            pEm->Free.em25.Cont_flg = 0;
            G.Room_enemy_flg &= ~EM25_ROOM_WAY_TAKEN;
            pEm->Free.em25.Kage_routine = 0;
        }
        break;
    }
    Set_foot_se(pEm);
}

void Em25_Mv_wall60(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() & 0xF) + 30;
        pEm->Spd.v.x = 300;
        pEm->Spd.v.y = 0;
        pEm->Spd.v.z = 0;
        pEm->anim.w = 0x04000300;
        /* fallthrough */
    case 1:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x05000300;
        }
        break;
    case 2:
        Em25_add_speed(pEm, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, 0x400);
        if (Ck_wall_edge(pEm, pEm->Free.em25.Sc_dir) || pEm->At_em_no != 0xFF || (pEm->Sca_info.w & SCA_HIT_WALL)) {
            pEm->Routine_2 = 3;
            pEm->anim.w = 0x07000300;
        }
        if (Em25_atck_ck(pEm, 2000, 0x10CC)) {
            pEm->Routine_2 = 3;
            pEm->anim.w = 0x07000300;
        }
        break;
    case 3:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->Routine_1 = 4;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em25.Em_next = 0;
        }
        break;
    }
    Set_foot_se(pEm);
}

void Em25_Mv_wall70(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 turn;
    s16 type;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = 16;
        pEm->anim.w = 0x01000300;
        /* fallthrough */
    case 1:
        turn = Ck_wall_to_pl(pEm, 0x40);
        Em25_wall_rot(pEm, turn);
        if (turn == 0 || --pEm->Timer0 == 0) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x0B000300;
            if (((pEm->Free.em25.Target_pl != 0) ? (pEm->L_spl & L_SPL_DIST_MASK) : pEm->L_pl) < 3000) {
                type = POISON_IN_WORLD | 9;
            } else {
                type = POISON_IN_WORLD | 8;
            }
            Set_poison(pEm, type, Get_wallshot(pEm));
        }
        Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        if (Joint_move(pEm, Kan, Seq, 0x400)) {
            pEm->Routine_1 = 4;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em25.Em_next = 0;
        }
        break;
    case 3:
        if (Em25_mv08sp(pEm, Kan, Seq)) {
            pEm->Routine_1 = 4;
            *(s16 *)&pEm->Routine_2 = 0;
            pEm->Free.em25.Em_next = 0;
        }
        break;
    }
    Em_seq_sound(pEm);
}

/* The heading it spits along from the wall: straight out from it, plus three quarters of how far it is turned on it
   (Sc_dir). */
s32 Get_wallshot(ENEMY_WORK *pEm) {
    s16 dir = pEm->Free.em25.Sc_dir;

    if (pEm->Free.em25.Wall_pos == 0) {
        dir = -dir;
    }
    return ((pEm->Free.em25.Wall_pos << 10) + (dir - (dir >> 2))) & 0xFFF;
}

void Em25_Move_wallset(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    move_wallset_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* Starts on the wall it was set on, and waits there (routine 2). */
void Em25_Mv_wall001(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em25_wall_init(pEm, Kan, Seq);
    pEm->Routine_1 = 2;
    *(s16 *)&pEm->Routine_2 = 0;
}

void Em25_Mv_wall201(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 dist;

    Joint_move(pEm, Kan, Seq, 0x400);
    if (pEm->Free.em25.Target_pl != 0) {
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        dist = pEm->L_pl;
    }
    if (dist < 7200 || Ck_near_wall(pEm, pEm->Free.em25.pWall, pEm->Free.em25.Wall_pos)) {
        if (pEm->Free.em25.Target_pl != 0) {
            if ((u32)(pEm->L_spl & L_SPL_DIST_MASK) >= 3000) {
                pEm->Routine_1 = 3;
            } else {
                pEm->Routine_1 = 7;
            }
        } else if (pEm->L_pl >= 3000) {
            pEm->Routine_1 = 3;
        } else {
            pEm->Routine_1 = 7;
        }
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

/* A hit: keeps its kind (Dmg_type), looks up the water under it once, and runs Em25_dm's entry for the kind. */
void Em25_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Free.em25.Dmg_type = pEm->Routine_1;
    }
    if ((s16)pEm->Water == 0) {
        pEm->Water = Water_ck(pEm->M.t.x, pEm->M.t.z);
    }
    Em25_dm[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

/* A plain hit: the routine of the surface it is on (Place). */
void Em25_dm_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    dmg_nml_tbl_em25[pEm->Free.em25.Place](pEm, Kan, Seq);
}

void Em25_dm_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x01000300;
        if (pEm->Free.em25.Dmg_type != 1) {
            Set_blood_em25(pEm, 0, 0);
        }
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        if (pEm->Routine_1 == 1 || (pEm->Damage_no / 3) == 0) {
            *(s32 *)&pEm->Routine_0 = 0x01090000;
        } else {
            *(s32 *)&pEm->Routine_0 = (next_rtn_tbl[Rnd() & 7] << 16) + 0x01000000;
        }
        break;
    }
}

/* A plain hit on the ceiling: goes on with what it was doing if it is changing surfaces (Cont_flg), else flinches
   as on the floor. */
void Em25_dm_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    if (pFp->Cont_flg != 0) {
        *(s32 *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x01000000;
        if (pEm->Free.em25.Dmg_type != 1) {
            Set_blood_em25(pEm, 0, 0);
        }
        Em25_Move(pEm, Kan, Seq);
        return;
    }
    Em25_dm_nml00(pEm, Kan, Seq);
}

/* A plain hit on a wall: goes on with what it was doing if it is changing surfaces (Cont_flg), else turns and flees
   upward (wall routine 4). */
void Em25_dm_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    if (pEm->Free.em25.Dmg_type != 1) {
        Set_blood_em25(pEm, 1, 0);
    }
    if (pFp->Cont_flg != 0) {
        *(s32 *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x01000000;
        Em25_Move(pEm, Kan, Seq);
    } else {
        pFp->Em_next = 1;
        *(s32 *)&pEm->Routine_0 = 0x01040000;
    }
}

/* A hit that breaks a leg off: the routine of the surface it is on (Place). */
void Em25_dm_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    dmg_ftl_tbl[pEm->Free.em25.Place](pEm, Kan, Seq);
}

/* A leg broken off on the floor: flinches, then steps aside (routine 9). */
void Em25_dm_ftl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x01000300;
        Foot_break_set(pEm);
        /* fallthrough */
    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, 0x400);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01090000;
        break;
    }
}

/* A leg broken off on the ceiling: goes on if it is changing surfaces (Cont_flg), else falls, or with
   EM25_TYPE_STAYS_UP only flinches and drops small ones. */
void Em25_dm_ftl10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    if (pFp->Cont_flg != 0) {
        Foot_break_set(pEm);
        *(s32 *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x01000000;
        Em25_Move(pEm, Kan, Seq);
    } else if (!(pEm->Type & EM25_TYPE_STAYS_UP)) {
        dm_ftl11_tbl[pEm->Routine_2](pEm, Kan, Seq);
    } else {
        Em25_dm_ftl12(pEm, Kan, Seq);
    }
}

/* The start of a fall: loses a leg and one or two small ones, and cannot be shot at until it lands. */
void Em25_dm_ftl110(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp;

    pEm->Routine_2 = 1;
    pEm->Spd.v.y = 40;
    pEm->Timer0 = 0x800;
    pFp = &pEm->Free.em25;
    pEm->Spd.v.x = 0;
    pEm->Spd.v.z = 0;
    pEm->anim.w = 0x01000300;
    pFp->Jump_flg = 1;
    pFp->Flip = 0;
    pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
    pEm->Damage_cnt |= DAMAGE_NO_HIT;
    Foot_break_set(pEm);
    Em25_Set_child(pEm, 0x2004, (Rnd() & 1) + 1);
}

/* Falls from the ceiling, faster by 40 a frame, turning over on the way, until it lands. */
void Em25_dm_ftl111(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Add_speedXYZ(pEm, 0, pEm->Timer0);
    pEm->Spd.v.y += 40;
    if (pEm->Timer0 != 0) {
        pEm->Cdir.z += 0x200;
        pEm->Timer0 -= 0x200;
    }
    if (pEm->M.t.y >= pEm->Ground) {
        pEm->M.t.y = pEm->Ground;
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_HIGH) | (EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE);
        if (pEm->Timer0 == 0) {
            pEm->Routine_2 = 2;
            pEm->anim.w = 0x09000300;
        }
        Snd_se_enem(pEm->Free.em25.Hitline < 0 ? 6 : 5, pEm);
    }
    Joint_move(pEm, Kan, Seq, 0x400);
}

/* The end of a fall: once the landing animation is over it is on the floor and can be hurt again. */
void Em25_dm_ftl112(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    if (Joint_move(pEm, Kan, Seq, 0x400)) {
        pFp->Jump_flg = 0;
        pFp->Place = 0;
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
        pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
    }
}

/* Em25_dm_ftl00 with one or two small ones dropped at the start. */
void Em25_dm_ftl12(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Em25_Set_child(pEm, 0x2004, (Rnd() & 1) + 1);
    }
    Em25_dm_ftl00(pEm, Kan, Seq);
}

/* A leg broken off on a wall: goes on if it is changing surfaces (Cont_flg), else falls, or with EM25_TYPE_STAYS_UP
   drops small ones and flees upward (wall routine 4). */
void Em25_dm_ftl20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    if (pFp->Cont_flg != 0) {
        Foot_break_set(pEm);
        *(s32 *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x01000000;
        Em25_Move(pEm, Kan, Seq);
    } else if (!(pEm->Type & EM25_TYPE_STAYS_UP)) {
        dm_ftl21_tbl[pEm->Routine_2](pEm, Kan, Seq);
    } else {
        Foot_break_set(pEm);
        Em25_Set_child(pEm, 0x2004, (Rnd() & 1) + 1);
        pFp->Em_next = 1;
        *(s32 *)&pEm->Routine_0 = 0x01040000;
    }
}

/* The start of a fall from a wall: as from the ceiling, but Timer0 and Timer1 hold the turn that makes its forward
   speed point down. */
void Em25_dm_ftl210(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em25_dm_ftl110(pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, 0x400);
    pEm->Spd.v.x = 0x1E0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    if (pEm->Free.em25.Wall_pos & 1) {
        pEm->Timer0 = 0;
        pEm->Timer1 = (pEm->Free.em25.Wall_pos << 10) - pEm->Cdir.y;
    } else {
        pEm->Timer1 = 0;
        pEm->Timer0 = -pEm->Cdir.x;
    }
    pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
}

/* Falls from the wall, faster by 40 a frame, until it lands and lies level on the floor. */
void Em25_dm_ftl211(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em25_add_speed(pEm, pEm->Timer0, pEm->Timer1, 0);
    pEm->Spd.v.x += 40;
    if (pEm->M.t.y + 400 >= pEm->Ground) {
        pEm->Cdir.y = -(pEm->Free.em25.Sc_dir + (pEm->Free.em25.Wall_pos << 10) * (pEm->Free.em25.Wall_pos & 1));
        pEm->M.t.y = pEm->Ground;
        pEm->Cdir.x = 0;
        pEm->Cdir.z = 0;
        pEm->Routine_2 = 2;
        pEm->Be_flg &= ~EM_BE_HITTABLE_HIGH;
        pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
        pEm->anim.w = 0x09000300;
        Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Atd[0] = Em25_hit_tbl[0];
        pEm->Free.em25.Kage_routine = 0;
        Snd_se_enem(pEm->Free.em25.Hitline < 0 ? 6 : 5, pEm);
    }
}

/* A hit of kind 4, 15 or 18: effects on the body and at a leg; with one of D_life_u, D_life_c, D_life_d below 0 a
   leg breaks off and the three go back to 6. */
void Em25_dm_combo(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 no;

    if (pEm->Routine_2 == 0) {
        Set_blood_em25(pEm, hitmark_tbl00[Rnd() & 3], 3);
        no = Rnd() & 7;
        if (!((pEm->Free.em25.Foot_flg >> no) & 1)) {
            Set_blood_em25(pEm, no * 2 + 3, 3);
        }
        if (pEm->D_life_u < 0 || pEm->D_life_c < 0 || pEm->D_life_d < 0) {
            Foot_break_set(pEm);
            pEm->D_life_u = 6;
            pEm->D_life_c = 6;
            pEm->D_life_d = 6;
        }
    }
    Em25_dm_nml(pEm, Kan, Seq);
}

void Em25_dm_gnml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    u32 d0;
    PARTS_W *pP_ptr;

    pEm->Routine_1 = 7;
    Em25_dm_ftl(pEm, Kan, Seq);
    for (i = 0; i < (2 - (pEm->Damage_no / 3)); i++) {
        d0 = (Rnd() & 0xF) + 3;
        pP_ptr = &pEm->pSin_parts_ptr[d0];
        if ((pP_ptr->Be_flg & (PARTS_BE_THROWN | PARTS_BE_ACTIVE)) == PARTS_BE_ACTIVE) {
            Set_blood_em25(pEm, d0, 5);
        }
    }
}

void Em25_dm_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    u32 d0;
    PARTS_W *pP_ptr;

    for (i = 0; i < 5; i++) {
        d0 = (Rnd() & 0xF) + 3;
        pP_ptr = &pEm->pSin_parts_ptr[d0];
        if ((pP_ptr->Be_flg & (PARTS_BE_THROWN | PARTS_BE_ACTIVE)) == PARTS_BE_ACTIVE) {
            Set_blood_em25(pEm, d0, 5);
        }
    }
    pEm->Routine_1 = 2;
    Em25_dm_nml(pEm, Kan, Seq);
}

/* A hit by acid: one leg, picked at random, is burnt; if it is still there and more than two are left, it counts as
   broken and its lower half comes off (with OPTION_VIOLENCE_HIGH). */
void Em25_dm_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;
    u32 no;
    u32 base;
    PARTS_W *pP_ptr;

    no = Rnd() & 7;
    base = no * 2 + 3;
    if (pFp->Foot_cnt >= 3 && !((pFp->Foot_flg >> no) & 1)) {
        pFp->Foot_flg |= 1 << no;
        pFp->Foot_cnt--;
        pP_ptr = &pEm->pSin_parts_ptr[base] + 1;
        pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_DROPPED : 0;
        pP_ptr->Poly_rgb.w = 0x101F3F;
        pP_ptr->Old.x = pEm->Cdir.y + 0x800;
        pP_ptr->Old.z = 100;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old.y = 0;
        pP_ptr->Timer1 = 30;
        pP_ptr->Old2.x = 0;
        pP_ptr->Old2.y = pEm->Cdir.y;
        pP_ptr->Old2.z = 0x400;
    }
    Set_blood_em25(pEm, base, 7);
    pP_ptr = &pEm->pSin_parts_ptr[base];
    pP_ptr->Poly_rgb.w = 0x102F4F;
    pEm->Routine_1 = 2;
    Em25_dm_nml(pEm, Kan, Seq);
}

void Em25_dm_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Free.em25.Spark_cnt = 20;
    Set_blood_em25(pEm, 0, 10);
    pEm->Routine_1 = 7;
    Em25_dm_ftl(pEm, Kan, Seq);
}

void Em25_dm_fire2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;
    u32 i;
    u32 d0;
    PARTS_W *pP_ptr;

    if (pFp->No_fire == 0) {
        for (i = 0; i < 5; i++) {
            d0 = (Rnd() & 0xF) + 3;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if ((pP_ptr->Be_flg & (PARTS_BE_THROWN | PARTS_BE_ACTIVE)) == PARTS_BE_ACTIVE) {
                Set_blood_em25(pEm, d0, 5);
            }
        }
        pFp->No_fire = 30;
    }
    *(s32 *)&pEm->Routine_0 = (pFp->Rno1_bak << 16) + (pFp->Rno2_bak << 8) + pFp->Rno3_bak + 0x01000000;
    Em25_Move(pEm, Kan, Seq);
}

/* Killed: keeps the hit's kind (Dmg_type), looks up the water under it once, runs em25_die_tbl's entry for the
   kind, and marks it dead for good. */
void Em25_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->Free.em25.Dmg_type = pEm->Routine_1;
    }
    if ((s16)pEm->Water == 0) {
        pEm->Water = Water_ck(pEm->M.t.x, pEm->M.t.z);
    }
    em25_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    Em25_float_move(pEm);
    Em_dead_flg_on(pEm);
}

/* A plain death: the routine of the surface it is on (Place). Hit once it lies dead (Die_weak), Em25_Die_nml30. */
void Em25_Die_nml(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em25.Die_weak == 0) {
        die_nml_tbl_em25[pEm->Free.em25.Place](pEm, Kan, Seq);
    } else {
        Em25_Die_nml30(pEm, Kan, Seq);
    }
}

void Em25_Die_nml00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x0C000700;
        if (pEm->Free.em25.Dmg_type != 1) {
            Set_blood_em25(pEm, 0, 0);
        }
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    if (*pEm->pNow_seq & SEQ_MARK_4) {
        pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
        if ((s16)pEm->Water != 0) {
            switch (pEm->Free.em25.Dmg_type) {
            case 9:
            case 10:
            case 16:
                Set_blood_em25(pEm, 0, 7);
                break;
            }
            pEm->Free.em25.Hitline = -1;
            if (pEm->Free.em25.Water_rno == 0) {
                pEm->Free.em25.Water_rno = 3;
                pEm->Free.em25.on_water = 1;
            }
        }
        *(s32 *)&pEm->Routine_0 = 0x07000000;
        if (pFp->No_redie == 0) {
            pEm->Life = 1;
            pFp->Die_weak = 1;
        }
    }
}

/* Killed on the ceiling: the step for Routine_2 (fall, land, lie). */
void Em25_Die_nml10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_nml10_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* The start of the fall from the ceiling: set upright 800 lower, with its speed at 40 down. */
void Em25_Die_nml100(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Routine_2 = 1;
    pEm->Spd.v.y = 40;
    pEm->Spd.v.x = 0;
    pEm->Spd.v.z = 0;
    pEm->Cdir.z = 0;
    pEm->M.t.y += 800;
    pEm->anim.w = 0x0C090000;
    if (pEm->Free.em25.Dmg_type != 1) {
        Set_blood_em25(pEm, 0, 0);
    }
}

void Em25_Die_nml101(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    Joint_move(pEm, Kan, Seq, 0x200);
    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd.v.y += 40;
    if (Ck_land(pEm, 0, 0, 0)) {
        pEm->Routine_2 = 2;
        pEm->Be_flg = (pEm->Be_flg & ~(EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH)) | EM_BE_HITTABLE_LOW;
        pFp->Place = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
        Snd_se_enem(pEm->Free.em25.Hitline < 0 ? 6 : 5, pEm);
        Em25_Die_nml1010(pEm);
        if (pFp->Hitline < 0) {
            switch (pFp->Dmg_type) {
            case 9:
            case 10:
            case 16:
                Set_blood_em25(pEm, 0, 7);
                break;
            }
        }
    }
}

/* die landing: gives up its turn on the wall and, in water, splashes along the body */
void Em25_Die_nml1010(ENEMY_WORK *pEm) {
    SVECTOR Sv;
    u32 i;
    PARTS_W *pP_ptr;

    if (pEm->Free.em25.Cont_flg != 0) {
        G.Room_enemy_flg &= ~EM25_ROOM_WAY_TAKEN;
    }
    if (pEm->Free.em25.Hitline <= 0) {
        pP_ptr = pEm->pSin_parts_ptr;
        for (i = 0; i < 8; i++) {
            Sv.x = pP_ptr->Workm.t.x + shibuki_tbl[i].x;
            Sv.y = pEm->Water;
            Sv.z = pP_ptr->Workm.t.z + shibuki_tbl[i].z;
            Esp_call(0x1A002000, pEm->Cdir.y, &gIdentityMatrix, &Sv);
        }
        pEm->Free.em25.Water_rno = 1;
        pEm->Free.em25.on_water = 1;
    }
}

void Em25_Die_nml102(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Joint_move(pEm, Kan, Seq, 0x400);
    if (*pEm->pNow_seq & SEQ_MARK_4) {
        *(s32 *)&pEm->Routine_0 = 0x07000000;
        pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
        if (pEm->Free.em25.No_redie == 0) {
            pEm->Life = 1;
            pEm->Free.em25.Die_weak = 1;
        }
    }
}

/* Killed on a wall: the step for Routine_2 (fall, land, lie). */
void Em25_Die_nml20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_nml20_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* The start of the dead fall from a wall: Timer0 and Timer1 hold the turn that makes its forward speed point down. */
void Em25_Die_nml200(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Routine_2 = 1;
    pEm->Timer0 = 0x800;
    pEm->anim.w = 0x01090000;
    Joint_move(pEm, Kan, Seq, 0x400);
    pEm->Free.em25.Jump_flg = 1;
    pEm->Free.em25.Flip = 0;
    pEm->Spd.v.x = 0x1E0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    if (pEm->Free.em25.Wall_pos & 1) {
        pEm->Timer0 = 0;
        pEm->Timer1 = (pEm->Free.em25.Wall_pos << 10) - pEm->Cdir.y;
    } else {
        pEm->Timer1 = 0;
        pEm->Timer0 = -pEm->Cdir.x;
    }
    if (pEm->Free.em25.Dmg_type != 1) {
        Set_blood_em25(pEm, 0, 0);
    }
}

/* The dead fall from a wall, faster by 40 a frame, until it lands on the floor or the water (Ck_land). One killed
   by a hit of kind 9, 10 or 16 starts effect 7 on the water. */
void Em25_Die_nml201(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM25_FREE *pFp = &pEm->Free.em25;

    Em25_add_speed(pEm, pEm->Timer0, pEm->Timer1, 0);
    pEm->Spd.v.x += 40;
    if (Ck_land(pEm, 400, 0, 0)) {
        pEm->Cdir.x = 0;
        pEm->Cdir.z = 0;
        pEm->Routine_2 = 2;
        pEm->Cdir.y = -(pEm->Free.em25.Sc_dir + (pEm->Free.em25.Wall_pos << 10) * (pEm->Free.em25.Wall_pos & 1));
        pFp->Place = 0;
        pEm->anim.w = 0x0C090000;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
        Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Atd[0] = Em25_hit_tbl[0];
        pFp->Kage_routine = 0;
        Snd_se_enem(pEm->Free.em25.Hitline < 0 ? 6 : 5, pEm);
        Em25_Die_nml1010(pEm);
        if (pFp->Hitline < 0) {
            switch (pFp->Dmg_type) {
            case 9:
            case 10:
            case 16:
                Set_blood_em25(pEm, 0, 7);
                break;
            }
        }
    }
}

/* The body hit again: one to four small ones come out of it. */
void Em25_Die_nml30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->anim.w = 0x0D000700;
    Joint_move(pEm, Kan, Seq, 0x200);
    Em25_Set_child(pEm, 0x2002, (Rnd() & 3) + 1);
    Set_blood_em25(pEm, 0, 0);
    *(s32 *)&pEm->Routine_0 = 0x07000000;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
    if (pEm->Free.em25.Hitline < 0) {
        pEm->M.t.y = (s16)pEm->Water + 70;
    }
}

/* A death that breaks part 19 off: the routine of the surface it is on (Place). Hit once it lies dead (Die_weak),
   Em25_Die_ftl30. */
void Em25_Die_ftl(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em25.Die_weak == 0) {
        die_ftl_tbl[pEm->Free.em25.Place](pEm, Kan, Seq);
    } else {
        Em25_Die_ftl30(pEm, Kan, Seq);
    }
}

void Em25_Die_ftl00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em25.Hitline = 1;
        pEm->anim.w = 0x0C000700;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
        Set_blood_em25(pEm, 19, 1);
        Die_break_set(pEm);
        Em25_Set_child(pEm, 0x2002, (Rnd() & 3) + 6);
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    if (*pEm->pNow_seq & SEQ_MARK_3) {
        if ((s16)pEm->Water != 0) {
            switch (pEm->Free.em25.Dmg_type) {
            case 9:
            case 10:
            case 16:
                Set_blood_em25(pEm, 0, 7);
                break;
            }
            pEm->Free.em25.Hitline = -1;
            if (pEm->Free.em25.Water_rno == 0) {
                pEm->Free.em25.Water_rno = 3;
                pEm->Free.em25.on_water = 1;
            }
        }
        *(s32 *)&pEm->Routine_0 = 0x07000000;
    }
}

void Em25_Die_ftl10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        Set_blood_em25(pEm, 19, 1);
        Die_break_set(pEm);
        Em25_Set_child(pEm, 0x2004, (Rnd() & 3) + 6);
    }
    Em25_Die_nml10(pEm, Kan, Seq);
}

/* Killed on a wall with part 19 broken off: the step for Routine_2 (fall, land, lie). */
void Em25_Die_ftl20(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    die_ftl20_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

/* Em25_Die_nml200 with part 19 broken off and six to nine small ones dropped. */
void Em25_Die_ftl200(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Routine_2 = 1;
    pEm->Timer0 = 0x800;
    pEm->anim.w = 0x01090000;
    Joint_move(pEm, Kan, Seq, 0x400);
    pEm->Free.em25.Jump_flg = 1;
    pEm->Free.em25.Flip = 0;
    pEm->Spd.v.x = 0x1E0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    if (pEm->Free.em25.Wall_pos & 1) {
        pEm->Timer0 = 0;
        pEm->Timer1 = (pEm->Free.em25.Wall_pos << 10) - pEm->Cdir.y;
    } else {
        pEm->Timer1 = 0;
        pEm->Timer0 = -pEm->Cdir.x;
    }
    Die_break_set(pEm);
    Set_blood_em25(pEm, 19, 1);
    Em25_Set_child(pEm, 0x2004, (Rnd() & 3) + 6);
}

void Em25_Die_ftl30(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->anim.w = 0x0D000700;
    Joint_move(pEm, Kan, Seq, 0x200);
    Em25_Set_child(pEm, 0x2002, (Rnd() & 3) + 6);
    Set_blood_em25(pEm, 19, 1);
    Die_break_set(pEm);
    *(s32 *)&pEm->Routine_0 = 0x07000000;
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_OBJECTS;
    if (pEm->Free.em25.Hitline < 0) {
        pEm->M.t.y = (s16)pEm->Water + 70;
    }
}

/* Breaks part 19 off, darkened: with OPTION_VIOLENCE_HIGH it flies up and falls (Parts_bomb). Blood all the same. */
void Die_break_set(ENEMY_WORK *pEm) {
    PARTS_W *part = &pEm->pSin_parts_ptr[19];
    u32 i;

    pEm->Neck_flg |= NECK_OFF;
    part->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
    part->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
    part->Free.bomb.V0_y = -240;
    part->Free.bomb.Cnt0 = 0;
    part->Free.bomb.V0_z = 0;
    part->Free.bomb.G = 15;
    part->Free.bomb.Gxz = 0;
    part->Poly_rgb.w = 0x2F2F2F;
    Set_blood_em25(pEm, 19, 1);
    for (i = 0; i < 4; i++) {
        Set_blood_em25(pEm, 19, 2);
    }
}

void Em25_Die_fire(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    u32 d0;
    u32 d1;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0 && pEm->Free.em25.Die_weak == 0) {
        d1 = 4;
        if ((s16)pEm->Water != 0) {
            d1 = 5;
        }
        Set_blood_em25(pEm, 0, d1);
        for (i = 0; i < 3; i++) {
            d0 = (Rnd() & 0xF) + 3;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if ((pP_ptr->Be_flg & (PARTS_BE_THROWN | PARTS_BE_ACTIVE)) == PARTS_BE_ACTIVE) {
                Set_blood_em25(pEm, d0, d1);
                Set_blood_em25(pEm, d0, 5);
            }
        }
    }
    Em25_Die_ftl(pEm, Kan, Seq);
}

void em25_die_burn(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;
    u32 d0;
    u32 d1;
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0 && pEm->Free.em25.Die_weak == 0) {
        d1 = 4;
        if ((s16)pEm->Water != 0) {
            d1 = 5;
        }
        Set_blood_em25(pEm, 0, d1);
        for (i = 0; i < 4; i++) {
            d0 = (Rnd() & 0xF) + 3;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if (!(pP_ptr->Be_flg & PARTS_BE_ACTIVE)) {
                continue;
            }
            if ((G.options & OPTION_VIOLENCE_HIGH) && (pP_ptr->Be_flg & PARTS_BE_THROWN)) {
                continue;
            }
            Set_blood_em25(pEm, d0, d1);
            Set_blood_em25(pEm, d0, 5);
        }
        Chg_modelcol(pEm, 0x202F2F);
    }
    Em25_Die_nml(pEm, Kan, Seq);
}

/* Killed by acid: part 19 melts and runs down (Parts_ryu), the parts take the acid's colour, and the body cannot be
   hit again (No_redie). */
void Em25_Die_H2SO4(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pP_ptr;

    if (pEm->Routine_2 == 0 && pEm->Free.em25.Die_weak == 0) {
        pP_ptr = &pEm->pSin_parts_ptr[19];
        pP_ptr->Be_flg |= PARTS_BE_MELT;
        pP_ptr->Free.ryu.R_timer = 90;
        pP_ptr->Free.ryu.Gt3_y = 0;
        pP_ptr->Free.ryu.Gt4_y = 0;
        pP_ptr->Free.ryu.Gt3_gy = 100;
        pP_ptr->Free.ryu.Gt4_gy = 100;
        Chg_modelcol(pEm, 0x101F3F);
        Set_blood_em25(pEm, 19, 7);
        Set_blood_em25(pEm, 0, 6);
        Set_blood_em25(pEm, 1, 6);
        pEm->Free.em25.No_redie = 1;
    }
    Em25_Die_nml(pEm, Kan, Seq);
}

void Em25_Die_spark(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Free.em25.Die_weak == 0) {
        Chg_modelcol(pEm, 0x3F3F3F);
        pEm->Free.em25.Spark_cnt = 30;
        Set_blood_em25(pEm, 19, 10);
        Set_blood_em25(pEm, 0, 10);
    }
    pEm->Routine_1 = 2;
    Em25_Die_nml(pEm, Kan, Seq);
}

/* Routine_0 4, a script in charge: nothing is done. */
void Em25_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Lies dead: a twitch every 30 to 61 frames, the shadow spreading as a stain (Em25_kage_move), and bobbing if on
   water. */
void Em25_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 flags;

    if (pEm->Routine_1 == 0) {
        if (Joint_move(pEm, Kan, Seq, 0x200)) {
            pEm->Routine_1 = 1;
            pEm->Timer2 = (Rnd() & 0x1F) + 30;
        }
    } else if (--pEm->Timer2 == 0) {
        pEm->anim.w = 0x0D000700;
        pEm->Routine_1 = 0;
    }
    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Free.em25.Kage_routine = 2;
        pEm->Timer1 = 0;
    }
    if (pEm->Free.em25.Hitline < 0) {
        Em25_float_move(pEm);
    }
    flags = pEm->Be_flg | EM_BE_HITTABLE_LOW;
    pEm->Be_flg = flags;
    if (pEm->M.t.y < G.Player.M.t.y) {
        pEm->Be_flg = flags | EM_BE_HITTABLE_MIDDLE;
    }
}

/* The shadow by Kage_routine. 0: hidden over water; 1: always hidden; 2: a dead one's, on dry ground it takes the
   blood's colour, then in 3 grows for 90 frames. */
void Em25_kage_move(ENEMY_WORK *pEm) {
    KAGE_WORK *pKage = pEm->pKage_work;

    switch (pEm->Free.em25.Kage_routine) {
    case 0:
        if (Water_ck(pEm->M.t.x, pEm->M.t.z) == 0) {
            pEm->Be_flg &= ~EM_BE_NO_SHADOW;
            break;
        }
        /* fallthrough */
    case 1:
        pEm->Be_flg |= EM_BE_NO_SHADOW;
        break;
    case 2:
        if (Water_ck(pEm->M.t.x, pEm->M.t.z) != 0) {
            break;
        }
        pEm->Free.em25.Kage_routine = 3;
        Kage_work_color_set(pKage, 0xBF10BF00);
        pEm->Timer3 = 90;
        pEm->Be_flg &= ~EM_BE_NO_SHADOW;
        /* fallthrough */
    case 3:
        pKage->Half_x += 8;
        pKage->Half_z += 8;
        if (--pEm->Timer3 == 0) {
            pEm->Free.em25.Kage_routine = 4;
        }
        break;
    case 4:
        break;
    }
}

/* A body on the water: plunges in at 140 a frame, rises again at up to 70, then bobs on the surface (float_fy).
   With no water under it, it lies on the ground. */
void Em25_float_move(ENEMY_WORK *pEm) {
    EM25_FREE *pFp = &pEm->Free.em25;
    s32 rise;
    s16 base;
    s32 bob;

    if (pFp->Water_rno == 0) {
        return;
    }
    base = pEm->Water;
    if (base == 0) {
        pFp->Hitline = 1;
        pFp->on_water = 0;
        pEm->M.t.y = pEm->Ground;
        return;
    }
    switch (pFp->Water_rno) {
    case 1:
        pFp->Water_rno = 2;
        pEm->Spd.v.y = 140;
        pFp->float_y = 0;
    case 2:
        pFp->float_y += pEm->Spd.v.y;
        rise = pFp->float_y + 70;
        pEm->M.t.y = (s16)pEm->Water + rise;
        pEm->Spd.v.y -= 15;
        if (pEm->Spd.v.y <= 0) {
            if (pEm->Spd.v.y < -70) {
                pEm->Spd.v.y = -70;
            }
            if (pEm->M.t.y <= (s16)pEm->Water) {
                pEm->M.t.y = (s16)pEm->Water;
                pFp->Water_rno = 3;
            }
        } else if (pEm->M.t.y >= pEm->Ground) {
            pEm->M.t.y = pEm->Ground;
            pEm->Spd.v.y = 0;
        }
        break;
    case 3:
        bob = float_fy[(pEm->Timer1++ & 0x3F) >> 3] + 70;
        pEm->M.t.y = base + bob;
        break;
    }
}

/* The walking speed, from leg 0 or 4 (Flg): how far the foot has come since the last frame, 0 once the leg is off. */
void Em25_foot_set(ENEMY_WORK *pEm, u8 Flg) {
    MATRIX Tm;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    u8 no;
    s16 dx;
    s16 dz;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr->M, &Tm);
    no = Flg;
    pP_ptr = &pP_ptr[(no << 3) + 4];
    no <<= 2;
    if ((pEm->Free.em25.Foot_flg >> no) & 1) {
        pEm->Spd.v.x = 0;
    } else {
        CompM(&Tm, &pP_ptr[-1].M, &Tm);
        CompM(&Tm, &pP_ptr->M, &Tm);
        dx = Tm.t.x - pP_ptr->Workm.t.x;
        dz = Tm.t.z - pP_ptr->Workm.t.z;
        pEm->Spd.v.x = SquareRoot0(dx * dx + dz * dz);
    }
}

/* Which way to turn by rr to face the target (Goto00_ck). Off the floor it moves backward (Flip), so the point used
   is the one opposite the target. */
s32 Em25_goto00(ENEMY_WORK *pEm, s16 rr) {
    ENEMY_WORK *pTg;

    if (pEm->Free.em25.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    if (pEm->Free.em25.Place == 0) {
        return Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, rr);
    }
    return Goto00_ck(pEm, pEm->M.t.x - (pTg->M.t.x - pEm->M.t.x),
                                pEm->M.t.z - (pTg->M.t.z - pEm->M.t.z), rr);
}

s32 Ck_lock_wall(ENEMY_WORK *pEm) {
    EM25_FREE *pFp = &pEm->Free.em25;
    SCA_DATA **ppScd = G.pSca_hit_data;
    u16 pos;
    u16 ang;

    while (*ppScd != NULL) {
        pos = Sca_get_dir(&pEm->M.t, *ppScd);
        pFp->pWall = *ppScd;
        pFp->Sc_dir = pos << 10;
        ppScd++;
        ang = pEm->Cdir.y + 0x200;
        if (pFp->Sc_dir == (ang & 0xC00) &&
            pFp->pWall->Floor >= (-pEm->M.t.y / 1800)) {
            return pos + 1;
        }
    }
    return 0;
}

/* Turns it by rot on the wall: about y on the sides 1 and 3, else about x, with side 0 the other way round. Sc_dir
   keeps the sum. */
void Em25_wall_rot(ENEMY_WORK *pEm, s16 rot) {
    EM25_FREE *pFp = &pEm->Free.em25;
    s16 delta = rot;

    if (pFp->Wall_pos & 1) {
        pEm->Cdir.y += rot;
    } else {
        if (!(pFp->Wall_pos & 2)) {
            delta = -rot;
        }
        pEm->Cdir.x += delta;
    }
    pFp->Sc_dir += delta;
}

/* Moves it by its velocity turned by its rotation plus (rx, ry, rz). */
void Em25_add_speed(ENEMY_WORK *pEm, s32 rx, s32 ry, s32 rz) {
    SVECTOR Sv;
    MATRIX M;

    Sv.x = pEm->Cdir.x + rx;
    Sv.y = pEm->Cdir.y + ry;
    Sv.z = pEm->Cdir.z + rz;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, &pEm->Spd.v, &Sv);
    pEm->M.t.x += Sv.x;
    pEm->M.t.y += Sv.y;
    pEm->M.t.z += Sv.z;
}

/* Whether the object is within 2500 of the wall's edge on the side Scdir points to; an odd wall side
   runs along x, an even one along z. */
s32 Ck_wall_edge(ENEMY_WORK *pEm, s16 Scdir) {
    s16 pos = pEm->Free.em25.Wall_pos;
    SCA_DATA *pSc = pEm->Free.em25.pWall;

    if (pos & 1) {
        Scdir += (pos << 10) - 0x400;
        if (Scdir == 0x400) {
            return pEm->M.t.x < Sca_get_pos(2, pSc) + 2500;
        }
        return Sca_get_pos(0, pSc) - 2500 < pEm->M.t.x;
    }
    if (Scdir == 0x400) {
        return Sca_get_pos(3, pSc) - 2500 < pEm->M.t.z;
    }
    return pEm->M.t.z < Sca_get_pos(1, pSc) + 2500;
}

/* 1 when the target is within 3000 of wall pSc's edge on side dir. */
s32 Ck_near_wall(ENEMY_WORK *pEm, SCA_DATA *pSc, s16 dir) {
    ENEMY_WORK *pTg;
    s32 edge;

    if (pEm->Free.em25.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    edge = Sca_get_pos(dir, pSc);
    if (dir & 1) {
        if (abs_s32(pTg->M.t.z - edge) < 3000) {
            return 1;
        }
    } else {
        if (abs_s32(pTg->M.t.x - edge) < 3000) {
            return 1;
        }
    }
    return 0;
}

/* 1 when another wall than pWall is within r. Nothing calls it. */
s32 Ck_wall_other(ENEMY_WORK *pEm, s16 r) {
    SCA_DATA **ppScd;

    if (Sca_ck_hit(&pEm->M.t, r, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES)) {
        for (ppScd = G.pSca_hit_data; *ppScd != NULL; ppScd++) {
            if (*ppScd != pEm->Free.em25.pWall && (*ppScd)->Floor >= (-pEm->M.t.y / 1800)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Which way to turn by rot to face the target (Goto00_ck), as if it stood facing out from the wall; 0 when the
   target is straight out. */
s16 Ck_wall_to_pl(ENEMY_WORK *pEm, s16 rot) {
    ENEMY_WORK *pTg;
    s16 xx;
    s16 zz;
    s16 yy;
    s16 result;

    if (pEm->Free.em25.Target_pl != 0) {
        pTg = G.pEnemy[1];
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
    }
    xx = pEm->Cdir.x;
    zz = pEm->Cdir.z;
    yy = pEm->Cdir.y;
    pEm->Cdir.x = 0;
    pEm->Cdir.z = 0;
    pEm->Cdir.y = (pEm->Free.em25.Wall_pos << 10) & 0xFFF;
    result = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, rot);
    pEm->Cdir.x = xx;
    pEm->Cdir.y = yy;
    pEm->Cdir.z = zz;
    return result;
}

/* An effect of blood_id_tbl_em25 at one of the parts; BLOOD_AT_WATER in type puts it at the water's height. */
void Set_blood_em25(ENEMY_WORK *pEm, u8 parts, u8 type) {
    SVECTOR Sv;
    SVECTOR Sv2;
    MATRIX M;
    PARTS_W *pP_ptr;
    EM25_BLOOD_TBL *tbl;
    s32 dir;
    s32 Id;

    tbl = &blood_id_tbl_em25[type & BLOOD_ROW_MASK];
    /* sic: the way from its own place to its own place */
    dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pEm->M.t.x, pEm->M.t.z);
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr += parts;
    Id = tbl->Id & BLOOD_ESP_NO_MASK;
    if (tbl->Id & BLOOD_ON_PART) {
        Sv.x = 0;
        Sv.y = -100;
        Sv.z = 0;
        Esp_call((Id << 24) | (tbl->Type << 16) | tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
    } else {
        Sv.x = 0;
        Sv.y = dir;
        Sv.z = 0;
        RotMatrix((SVECTOR *)&Sv, &M);
        Sv2.z = 0;
        Sv2.y = 0;
        Sv2.x = 0;
        switch (pEm->Free.em25.Place) {
        case 1:
            Sv2.y = 800;
            break;
        case 2:
        case 3:
            Sv2.x = 400;
            break;
        }
        ApplyMatrixSV(&M, &Sv2, &Sv);
        Sv.x += pP_ptr->Workm.t.x;
        Sv.y += pP_ptr->Workm.t.y;
        Sv.z += pP_ptr->Workm.t.z;
        if (type & BLOOD_AT_WATER) {
            Sv.y = pEm->Water;
        }
        Esp_call((Id << 24) | (tbl->Type << 16) | tbl->Zoom, dir, &gIdentityMatrix, &Sv);
    }
}

/* The spit: effect 0x1D of the kind Type gives, 1000 ahead of the body, along Dir. It hangs from part 0, or, with
   POISON_IN_WORLD, starts in the world. */
void Set_poison(ENEMY_WORK *pEm, u32 Type, s16 Dir) {
    SVECTOR sv;
    SVECTOR sv2;
    MATRIX M;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    Sca_get_ground(&pEm->M.t, 100, SCA_ID_STOPS_ENEMIES, 0);
    if (!(Type & POISON_IN_WORLD)) {
        sv.x = 1000;
        sv.y = 0;
        sv.z = -100;
        Esp_call((Type << 16) | 0x1D001000, Dir, &pP_ptr->Workm, &sv);
    } else {
        sv.x = pEm->Cdir.x;
        sv.y = pEm->Cdir.y;
        sv.z = pEm->Cdir.z;
        RotMatrix(&sv, &M);
        sv2.x = 1000;
        sv2.y = 0;
        sv2.z = -100;
        ApplyMatrixSV(&M, &sv2, &sv);
        sv.x += pP_ptr->Workm.t.x;
        sv.y += pP_ptr->Workm.t.y;
        sv.z += pP_ptr->Workm.t.z;
        Esp_call(((Type & POISON_KIND_MASK) << 16) | 0x1D001000, Dir, &gIdentityMatrix, &sv);
    }
}

s32 atck_ck_main(ENEMY_WORK *pEm, u32 pl, s32 R) {
    ENEMY_WORK *pTg;
    s32 dist;
    s32 ck;

    if (pl) {
        pTg = G.pEnemy[1];
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    } else {
        pTg = (ENEMY_WORK *)&G.Player;
        dist = pEm->L_pl;
    }
    if (dist >= R) {
        return 0;
    }
    if (pTg->Damage_cnt & DAMAGE_NO_HIT) {
        return 0;
    }
    if (pl) {
        ck = Spl_life_down(pEm, 20, 0);
    } else {
        ck = Pl_life_down(20, 0);
    }
    if (ck != PL_LIFE_DEAD) {
        Em25_Pl_to_dmg(pl, Cdir_ck(pEm, pTg));
    } else {
        Em25_Pl_to_die(pl);
    }
    return 1;
}

/* 1 when the strike lands on the player or, failing that, the partner: within R (atck_ck_main) and less than H
   above or below. With the sound, and rumble for the player. */
s32 Em25_atck_ck(ENEMY_WORK *pEm, s32 R, s32 H) {
    if (abs_s32(pEm->M.t.y - G.Player.M.t.y) < H) {
        if (atck_ck_main(pEm, 0, R)) {
            Snd_se_enem(1, pEm);
            rumble_add_motor0(2, 0);
            rumble_add_motor1(8, 200, 0);
            return 1;
        }
    }
    if (G.Status_flg & STATUS_PARTNER) {
        if (abs_s32(pEm->M.t.y - G.pEnemy[1]->M.t.y) < H) {
            if (atck_ck_main(pEm, 1, R)) {
                Snd_se_enem(1, pEm);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

/* Breaks off a leg picked at random, thrown behind it (Parts_bomb) with OPTION_VIOLENCE_HIGH. Returns 0; 1 when
   nothing came off: the leg was gone, only two were left, or the hit was of kind 14. */
s32 Foot_break_set(ENEMY_WORK *pEm) {
    EM25_FREE *pFp = &pEm->Free.em25;
    u32 no;
    u32 i;
    u32 base;
    PARTS_W *pP_ptr;

    if (pFp->Dmg_type == 14) {
        return 1;
    }
    no = Rnd() & 7;
    if (pFp->Foot_cnt >= 3 && !((pFp->Foot_flg >> no) & 1)) {
        base = no * 2 + 3;
        pFp->Foot_flg |= 1 << no;
        pFp->Foot_cnt--;
        for (i = base; i <= (no * 2 + 4); i++) {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_THROWN : 0;
            pP_ptr->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
            pP_ptr->Free.bomb.Cnt0 = 0;
            pP_ptr->Free.bomb.V0_z = 600;
            pP_ptr->Free.bomb.V0_y = -120;
            pP_ptr->Free.bomb.G = 10;
            pP_ptr->Free.bomb.Gxz = -100;
            pP_ptr->Poly_rgb.w = 0x2F2F2F;
        }
        Set_blood_em25(pEm, base, 1);
        return 0;
    }
    Set_blood_em25(pEm, 19, 1);
    return 1;
}

/* Starts cnt small ones (em26) of kind type where it stands, heading anywhere, or from a wall within an eighth of a
   turn of straight out. At most 17 are alive at once; none come after a hit of kind 14. */
void Em25_Set_child(ENEMY_WORK *pEm, u16 type, u8 cnt) {
    u32 total;
    ENEMY_WORK *pWk;
    s32 r;
    s32 side;

    if (pEm->Free.em25.Dmg_type == 14) {
        return;
    }
    total = Ck_em_id(pEm, 0, 0x26, 0);
    if (total + cnt >= 18) {
        if ((cnt = 17 - total) == 0) {
            return;
        }
    }
    while (cnt--) {
        pWk = Set_enemy_work(0x26);
        if (pWk == NULL) {
            return;
        }
        pWk->Type = type | ((s16)pEm->Water != 0);
        pWk->M.t.x = pEm->M.t.x;
        pWk->M.t.y = pEm->M.t.y;
        pWk->M.t.z = pEm->M.t.z;
        if (pEm->Free.em25.Place < 2) {
            pWk->Cdir.y = Rnd() << 4;
        } else {
            r = Rnd();
            side = (pEm->Free.em25.Wall_pos << 10) - 0x200;
            pWk->Cdir.y = side + r * 4;
        }
        pWk->nOba = 1;
        pWk->Atd[0] = Em25_hit_tbl[3];
    }
}

/* Puts the player (pl set: the partner) in its damage routine, number 2 or 3 by dir, safe from other hits
   meanwhile. */
void Em25_Pl_to_dmg(u32 pl, u8 dir) {
    ENEMY_WORK *pPl;

    if (pl) {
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
void Em25_Pl_to_die(u32 pl) {
    ENEMY_WORK *pPl;

    if (pl) {
        pPl = G.pEnemy[1];
    } else {
        pPl = (ENEMY_WORK *)&G.Player;
    }
    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

/* The target: the player, or the partner when there is one, this is the enemy nearest to it (L_SPL_NEAREST in L_spl)
   and it is nearer than the player. Target_pl keeps which. */
ENEMY_WORK *Get_target_pl_em25(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;

    pEm->Free.em25.Target_pl = 0;
    if ((G.Status_flg & STATUS_PARTNER) && (pEm->L_spl & L_SPL_RANK_MASK) == L_SPL_NEAREST
        && (pEm->L_spl & L_SPL_DIST_MASK) < pEm->L_pl) {
        pTg = G.pEnemy[1];
        pEm->Free.em25.Target_pl = 1;
    }
    return pTg;
}

/* The step sound of an animation frame with EM25_SEQ_STEP: 10 in water, else the next of three in foot_se_tbl. */
void Set_foot_se(ENEMY_WORK *pEm) {
    s32 sound;

    if (*pEm->pNow_seq & EM25_SEQ_STEP) {
        sound = 10;
        if ((s16)pEm->Water == 0) {
            sound = foot_se_tbl[pEm->Free.em25.Foot_se];
        }
        Snd_se_enem(sound, pEm);
        pEm->Free.em25.Foot_se = (pEm->Free.em25.Foot_se + 1) % 3;
    }
}

/* Sets the colour of all 20 parts. */
void Chg_modelcol(ENEMY_WORK *pEm, u32 Rgb) {
    u32 i;
    PARTS_W *pP_ptr;

    for (i = 0; i < 20; i++) {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb.w = Rgb;
    }
}

/* Ends a fall. Once its y plus Fe has reached the water it is put there plus Fw, returning -1; the same for the
   ground and Fg, returning 1. 0 while in the air. Hitline keeps the result. */
s32 Ck_land(ENEMY_WORK *pEm, s32 Fe, s32 Fg, s32 Fw) {
    if ((s16)pEm->Water < pEm->Ground) {
        if (pEm->M.t.y + Fe < (s16)pEm->Water) {
            return 0;
        }
        pEm->M.t.y = (s16)pEm->Water + Fw;
        pEm->Free.em25.Hitline = -1;
        return -1;
    }
    if (pEm->M.t.y + Fe >= pEm->Ground) {
        pEm->M.t.y = pEm->Ground + Fg;
        pEm->Free.em25.Hitline = 1;
        return 1;
    }
    return 0;
}

/* While Spark_cnt runs, every other frame: sparks at up to three random parts that are still on. */
void Em25_spark_move(ENEMY_WORK *pEm) {
    u32 i;
    u32 d0;
    PARTS_W *pP_ptr;

    if (pEm->Free.em25.Spark_cnt != 0) {
        if (--pEm->Free.em25.Spark_cnt & 1) {
            for (i = 0; i < 3; i++) {
                d0 = biripos_tbl[Rnd() & 7];
                pP_ptr = &pEm->pSin_parts_ptr[d0];
                if ((pP_ptr->Be_flg & (PARTS_BE_THROWN | PARTS_BE_ACTIVE)) == PARTS_BE_ACTIVE) {
                    Set_blood_em25(pEm, d0, 9);
                }
            }
        }
    }
}

/* The heights it can be shot at (EM_BE_HITTABLE_ALL's three) by the surface it is on; on a wall, by how far
   above the player it is. */
void Set_gunrange(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg = (ENEMY_WORK *)&G.Player;
    s32 dh;

    pEm->Be_flg &= ~EM_BE_HITTABLE_ALL;
    switch (pEm->Free.em25.Place) {
    case 0:
        pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
        break;
    case 1:
        pEm->Be_flg |= EM_BE_HITTABLE_HIGH;
        break;
    case 2:
    case 3:
        dh = pTg->M.t.y - pEm->M.t.y;
        if (dh > 4200) {
            pEm->Be_flg |= EM_BE_HITTABLE_HIGH;
        } else {
            pEm->Be_flg |= EM_BE_HITTABLE_MIDDLE | EM_BE_HITTABLE_HIGH;
            if (dh < 2100) {
                pEm->Be_flg |= EM_BE_HITTABLE_LOW;
            }
        }
        break;
    }
}
