#include "common.h"
#include "game.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "sce.h"
#include "snd.h"
#include "spl.h"
#include "em26.h"

ObjMoveFunc Em26_routine_0[] = {
    Em26_Init,
    Em26_Move,
    Em26_Damage,
    Em26_Die,
    Em26_Scenario,
    NULL,
    NULL,
    Em26_Dead,
};

u8 routine_tbl[] = {
    0, 0, 1, 4, 2, 2, 0, 0,
};

ObjMoveFunc em26_move_tbl[] = {
    Em26_Mv_dummy,
    Em26_Mv_walk,
    Em26_Mv_fall,
    Em26_Mv_jump,
    Em26_Mv_swim,
};

ObjFunc mv_walk_tbl[] = {
    Em26_Mv_walk00,
    Em26_Mv_walk10,
};

u8 dieblood_type_tbl[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 0, 0, 0, 0,
    3, 0, 0, 0, 0, 0, 0, 0,
};

EM26_BLOOD_TBL blood_id_tbl_em26[] = {
    { 0, 0x19, 0, 0x1000 },
    { 0, 1, 0x800, 0x800 },
    { 0x1A, 0, 0, 0x400 },
    { 5, 4, 0, 0x1000 },
    { 4, 0xF, 0, 0xC00 },
    { 0, 0, 0, 0 },
};

/* Each frame unless G.Stop_flg halts it: the routine for Routine_0, the floor number from its height, then objects
   and walls unless the routine has ended it (Be_flg 0). */
void Em126(ENEMY_WORK *pEm) {
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        Em26_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        pEm->nFloor = -pEm->M.t.y / 1800;
        if (pEm->Be_flg != 0) {
            Oba_ck_em(pEm);
            Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
        }
    }
}

void Em26_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 i;

    pEm->Life = 1;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) {
        pEm->Free.w[i] = 0;
    }
    pEm->anim.w = 0xF00;
    pEm->Free.em26.kasakasarot = 120;
    pEm->Be_flg |= EM_BE_BLOOD_CLUT_3 | EM_BE_HITTABLE_LOW;
    pEm->Free.em26.No_catch_cnt = Rnd() & 0x1F;
    pEm->Free.em26.pTarget_pl = (ENEMY_WORK *)&G.Player;
    pEm->nOba = 1;
    pEm->Atd[0].Ofs_y = -10;
    pEm->Atd[0].At_w = 10;
    pEm->Atd[0].At_h = 10;
    pEm->Atd[0].At_d = 10;
    pEm->Atd[0].W = 10;
    pEm->Atd[0].D = 10;
    pEm->Eff_at_r = 20;
    pEm->Damage_cnt = 6;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Spd.v.x = 0;
    pEm->Spd.v.y = 0;
    pEm->Spd.v.z = 0;
    pEm->Cdir.x = 0;
    pEm->Cdir.z = 0;
    pEm->Timer0 = 0;
    *(s32 *)&pEm->Routine_0 = (routine_tbl[(u8)pEm->Type] << 16) + 0x1000000;
    switch ((u8)pEm->Type) {
        case 0:
            pEm->Life = -1;
            pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS | EM_BE_THROUGH_OBJECTS | EM_BE_NO_SHADOW |
                EM_BE_HIDDEN;
            pEm->Type |= EM_TYPE_NO_TARGET;
            break;
        case 1:
        case 2:
        case 3:
            break;
        case 4:
        case 5:
            pEm->Spd.v.x = 200;
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HITTABLE_ALL) | EM_BE_THROUGH_CHARACTERS;
            break;
    }
    Kage_work_set(&pEm->pKage_work, 0, 0xC800C8, 0, &pEm->M.t);
    if (Water_ck(pEm->M.t.x, pEm->M.t.z)) {
        pEm->Be_flg |= EM_BE_NO_SHADOW;
    }
}

void Em26_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    em26_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

void Em26_Mv_dummy(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Joint_move(pEm, Kan, Seq, 0x400);
}

void Em26_Mv_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg;
    s32 Dir0;
    s32 dist;

    mv_walk_tbl[pEm->Routine_2](pEm);
    pTg = pEm->Free.em26.pTarget_pl;
    Dir0 = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x100);
    if (pEm->Free.em26.No_catch_cnt != 0) {
        pEm->Free.em26.No_catch_cnt--;
    }
    if (pTg == (ENEMY_WORK *)&G.Player) {
        dist = pEm->L_pl;
    } else {
        dist = pEm->L_spl;
    }
    if (dist < 2000 && !Dir0 && pEm->Free.em26.No_catch_cnt == 0 && !(pTg->Damage_cnt & DAMAGE_NO_HIT)) {
        pEm->Routine_1 = 3;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    pTg = (ENEMY_WORK *)&G.Player;
    if (pEm->L_pl < 500 && (G.Room_player_flg & (ROOM_PL_QUIET_STEP | ROOM_PL_LOUD_STEP)) &&
        pEm->nFloor == pTg->nFloor) {
        if ((*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1010000 ||
            (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1020000 ||
            (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1030000 ||
            (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1040000) {
            *(s32 *)&pEm->Routine_0 = 0x3000000;
            rumble_add_motor0(1, 0);
            rumble_add_motor1(3, 80, 0);
        }
    }
    if (G.Status_flg & STATUS_PARTNER) {
        pTg = G.pEnemy[1];
        if (pEm->nFloor == pTg->nFloor && (u32)(pEm->L_spl & L_SPL_DIST_MASK) < 500) {
            if ((*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1010000 ||
                (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1020000 ||
                (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1030000 ||
                (*(s32 *)&pTg->Routine_0 & 0xFFFF0000) == 0x1040000) {
                *(s32 *)&pEm->Routine_0 = 0x3000000;
            }
        }
    }
    Joint_move(pEm, Kan, Seq, 0x400);
}

/* Stands for a random time, picks which way to circle (Chase_rot) and the nearer of player and partner as its
   target, then walks (step 1). Off the ground it falls (routine 2). */
void Em26_Mv_walk00(ENEMY_WORK *pEm) {
    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->Timer0 = (Rnd() + 30) & (pEm->Free.em26.Atck_flg * 30 + 63);
            pEm->Free.em26.Atck_flg = 0;
            pEm->Free.em26.Chase_rot = ((0x1111 >> (Rnd() & 0xF)) & 1) ? -64 : 64;
            if (G.Status_flg & STATUS_PARTNER) {
                if (pEm->L_pl < (pEm->L_spl & L_SPL_DIST_MASK)) {
                    pEm->Free.em26.pTarget_pl = (ENEMY_WORK *)&G.Player;
                } else {
                    pEm->Free.em26.pTarget_pl = G.pEnemy[1];
                }
            }
        case 1:
            if (--pEm->Timer0 == -1) {
                *(s16 *)&pEm->Routine_2 = 0x100;
            }
            break;
    }
    if (!Get_sc_hit(pEm)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

/* Scurries toward the target for up to 78 frames at 90 to 153 a frame, shaking its heading (kasakasarot), then
   stands (step 0). Water stops it; off the ground it falls (routine 2). */
void Em26_Mv_walk10(ENEMY_WORK *pEm) {
    ENEMY_WORK *pTg = pEm->Free.em26.pTarget_pl;

    switch (pEm->Routine_3) {
        case 0:
            pEm->Routine_3 = 1;
            pEm->Spd.v.x = (Rnd() & 0x3F) + 90;
            pEm->Spd.v.z = 0;
            pEm->Timer0 = Rnd() & 0x4E;
        case 1:
            Goto00(pEm, pTg->M.t.x, pTg->M.t.z, pEm->Free.em26.Chase_rot);
            pEm->Cdir.y += pEm->Free.em26.kasakasarot;
            pEm->Free.em26.kasakasarot *= -1;
            if (--pEm->Timer0 == -1) {
                *(s16 *)&pEm->Routine_2 = 0;
            }
            break;
    }
    Add_speedXZ(pEm, pEm->Free.em26.kasakasarot);
    if (Water_ck(pEm->M.t.x, pEm->M.t.z)) {
        pEm->M.t.x = pEm->Old_x;
        pEm->M.t.y = pEm->Old_y;
        pEm->M.t.z = pEm->Old_z;
    } else if (!Get_sc_hit(pEm)) {
        pEm->Routine_1 = 2;
        *(s16 *)&pEm->Routine_2 = 0;
    }
}

void Em26_Mv_fall(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 hit;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.y = 40;
        pEm->Free.em26.Jump_flg = 1;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    }
    Add_speedXYZ(pEm, 0, 0);
    if (pEm->Spd.v.y < 800) {
        pEm->Spd.v.y += 40;
    } else {
        pEm->Spd.v.y = 800;
    }
    pEm->Damage_cnt = DAMAGE_NO_HIT | 0x7F;
    hit = Get_sc_hit(pEm);
    if (hit != 0) {
        pEm->Damage_cnt = 0;
        pEm->Free.em26.Jump_flg = 0;
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_THROUGH_CHARACTERS) | EM_BE_HITTABLE_LOW;
        if (hit < 0) {
            pEm->M.t.y = hit + 10;
            pEm->Routine_1 = 4;
            Set_blood_em26(pEm, 0, BLOOD_AT_WATER | 2);
            pEm->Be_flg |= EM_BE_NO_SHADOW;
        } else {
            pEm->Routine_1 = 1;
            pEm->M.t.y = pEm->Ground;
            pEm->Be_flg &= ~EM_BE_NO_SHADOW;
        }
        *(s16 *)&pEm->Routine_2 = 0;
    }
    Joint_move(pEm, Kan, Seq, 0x400);
}

void Em26_Mv_jump(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    EM26_FREE *pFp = &pEm->Free.em26;
    s32 hit;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Spd.v.x = (Rnd() & 0x3F) + 90;
        pEm->Spd.v.y = -300;
        pEm->Be_flg |= EM_BE_HITTABLE_MIDDLE;
        pFp->Atck_flg = 0;
        pFp->Jump_flg = 1;
    }
    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd.v.y += 40;
    if (!Em26_atck_ck(pEm, 0) && (G.Status_flg & STATUS_PARTNER)) {
        Em26_atck_ck(pEm, 1);
    }
    hit = Get_sc_hit(pEm);
    if (hit != 0) {
        pEm->Be_flg &= ~EM_BE_HITTABLE_MIDDLE;
        pFp->Jump_flg = 0;
        if (hit < 0) {
            Set_blood_em26(pEm, 0, BLOOD_AT_WATER | 2);
            pEm->Life = -1;
            pEm->M.t.y = hit + 10;
            *(s32 *)&pEm->Routine_0 = 0x3000000;
            pEm->Be_flg |= EM_BE_NO_SHADOW;
        } else {
            pEm->Routine_1 = 1;
            *(s16 *)&pEm->Routine_2 = 0;
            pFp->No_catch_cnt = (Rnd() & 0x1F) + 30;
            pEm->Be_flg &= ~EM_BE_NO_SHADOW;
            pEm->M.t.y = pEm->Ground;
        }
    }
}

void Em26_Mv_swim(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pTg = pEm->Free.em26.pTarget_pl;
    s32 Dir0;
    s32 dist;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pEm->Timer0 = 450;
        pEm->Timer1 = (Rnd() & 1) ? 32 : -32;
        pEm->Timer2 = Rnd() & 0x1F;
        pEm->Be_flg |= EM_BE_HITTABLE_LOW | EM_BE_HITTABLE_MIDDLE;
    }
    Dir0 = Goto00_ck(pEm, pTg->M.t.x, pTg->M.t.z, 0x100);
    pEm->Cdir.y += pEm->Free.em26.kasakasarot + pEm->Timer1;
    pEm->Free.em26.kasakasarot *= -1;
    Joint_move(pEm, Kan, Seq, 0x400);
    if (!(++pEm->Timer2 & 0xF)) {
        Set_blood_em26(pEm, 0, BLOOD_AT_WATER | 2);
        pEm->Timer2 += Rnd() & 7;
    }
    if (pEm->Free.em26.pTarget_pl == (ENEMY_WORK *)&G.Player) {
        dist = pEm->L_pl;
    } else {
        dist = pEm->L_spl;
    }
    if (dist < 2000 && !Dir0 && !(pTg->Damage_cnt & DAMAGE_NO_HIT)) {
        pEm->Routine_1 = 3;
        *(s16 *)&pEm->Routine_2 = 0;
    }
    pEm->M.t.y = (s16)pEm->Water + 10;
    if (Get_sc_hit(pEm) >= 0) {
        pEm->Routine_1 = 1;
        *(s16 *)&pEm->Routine_2 = 0;
    } else if (--pEm->Timer0 == 0) {
        pEm->Life = -1;
        *(s32 *)&pEm->Routine_0 = 0x3000000;
    }
}

void Em26_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

/* Damage 0: nothing happens. */
void Em26_dm00(ENEMY_WORK *pEm) {
    switch (pEm->Routine_2) {
    case 0:
        pEm->Routine_2 = 1;
        break;
    case 1:
        break;
    case 2:
        return;
    }
}

void Em26_dm01(void) {

}

void Em26_dm02(void) {

}

void Em26_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (Water_ck(pEm->M.t.x, pEm->M.t.z) >= pEm->Ground || pEm->Free.em26.Jump_flg != 0) {
        Em26_Die00(pEm, Kan, Seq);
    } else {
        Em26_Die10(pEm, Kan, Seq);
    }
}

/* Crushed: its shadow coloured as a stain, blood by the damage's number, sound 7; the next frame it is gone. */
void Em26_Die00(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    KAGE_WORK *pKage;

    if (pEm->Routine_2 == 0) {
        pEm->Routine_2 = 1;
        pKage = pEm->pKage_work;
        if (pEm->Free.em26.Jump_flg == 0) {
            Kage_work_color_set(pKage, 0xBF10BF00);
        } else {
            pEm->Be_flg |= EM_BE_NO_SHADOW;
        }
        Snd_se_enem(7, pEm);
        Set_blood_em26(pEm, 0, dieblood_type_tbl[pEm->Routine_1]);
    } else {
        Kill_enemy_work(pEm);
    }
}

/* Killed over water: sinks, rolling, and is gone at the bottom. */
void Em26_Die10(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS;
    pEm->M.t.y += 30;
    pEm->Cdir.y += 0x20;
    pEm->Cdir.z += 0x40;
    Joint_move(pEm, Kan, Seq, 0x400);
    if (pEm->M.t.y >= pEm->Ground || pEm->M.t.y < (s16)pEm->Water) {
        Kill_enemy_work(pEm);
    }
}

void Em26_Scenario(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Em26_Dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {

}

void Pldamage_Em126(void) {

}

/* The leap's bite, once a leap, on the player (pl set: the partner): within its hit box plus 10 and less than 3000
   above its feet, unless it is held. Takes 1 life, never the last, and turns back the way it came. 1 when it hit. */
s32 Em26_atck_ck(ENEMY_WORK *pEm, u32 pl) {
    EM26_FREE *pFp = &pEm->Free.em26;
    ENEMY_WORK *pPl;
    u32 dist;

    if (pl == 0) {
        pPl = (ENEMY_WORK *)&G.Player;
        dist = pEm->L_pl;
    } else {
        pPl = G.pEnemy[1];
        dist = pEm->L_spl & L_SPL_DIST_MASK;
    }
    if (dist < pPl->Atd[0].At_w + 10 && (u32)(pPl->M.t.y - pEm->M.t.y) < 3000 && pFp->Atck_flg == 0 &&
        !(pPl->Damage_cnt & DAMAGE_NO_HIT)) {
        if (pl == 0) {
            Em26_Pl_to_dmg(pPl, Cdir_ck(pEm, pPl));
            Pl_life_down(1, 1);
            rumble_add_motor0(3, 0);
        } else {
            Spl_life_down(pEm, 1, 1);
        }
        Set_blood_em26(pEm, 0, 1);
        pFp->Atck_flg = 1;
        pEm->Spd.v.x = 90;
        pEm->Cdir.y += 0x800;
        return 1;
    }
    return 0;
}

/* Starts the effect of type's row of blood_id_tbl_em26 at the place of a part; with BLOOD_AT_WATER, over water, just
   under the surface. */
void Set_blood_em26(ENEMY_WORK *pEm, u8 parts, u8 type) {
    SVECTOR Sv;
    PARTS_W *pP_ptr;
    EM26_BLOOD_TBL *tbl;
    s32 dir;
    s32 Id;

    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr += parts;
    tbl = &blood_id_tbl_em26[type & BLOOD_ROW_MASK];
    Id = (tbl->Id << 24) | (tbl->Type << 16) | tbl->Zoom;
    dir = pEm->Cdir.y + tbl->Dir;
    Sv.x = pP_ptr->Workm.t.x;
    Sv.y = pP_ptr->Workm.t.y;
    if ((type & BLOOD_AT_WATER) && (s16)pEm->Water < pEm->Ground) {
        Sv.y = pEm->Water + 10;
    }
    Sv.z = pP_ptr->Workm.t.z;
    Id = (tbl->Id << 24) | (tbl->Type << 16) | tbl->Zoom;
    Esp_call(Id, dir, &gIdentityMatrix, &Sv);
}

/* Puts the actor pPl in its damage routine, number 0 or 1 by dir, safe from other hits meanwhile. */
void Em26_Pl_to_dmg(ENEMY_WORK *pPl, u8 dir) {
    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
    pPl->Damage_cnt |= DAMAGE_NO_HIT;
}

// Where the object is against the floor and the water: 1 on the floor, the water's height when it is 10
// or more under it, else 0.
s32 Get_sc_hit(ENEMY_WORK *pEm) {
    s32 wat = Water_ck(pEm->M.t.x, pEm->M.t.z);

    if (pEm->M.t.y >= pEm->Ground) {
        return 1;
    }
    if (pEm->M.t.y - 10 >= wat) {
        return wat;
    }
    return 0;
}
