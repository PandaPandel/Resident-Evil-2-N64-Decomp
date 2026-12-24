#include "common.h"
#include "em2b.h"
#include "game.h"
#include "boot_api.h"
#include "collision.h"
#include "dm_esp.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "ovl_entries.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "em_life.h"
#include "status.h"

static s16 Bak_pos_x;
static s16 Bak_pos_z;
static s16 Bak_dir_y;
static s16 Bak_cut_no;

void Em2b_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_taiki_br(ENEMY_WORK *pEm);
void Em2b_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_walk_br(ENEMY_WORK *pEm);
void Em2b_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_t_br_em2b(ENEMY_WORK *pEm);
void Em2a_att_t_em2b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_w_br_em2b(ENEMY_WORK *pEm);
void Em2a_att_w_em2b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_dash_br(ENEMY_WORK *pEm);
void Em2b_dash(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_att_t2_br(ENEMY_WORK *pEm);
void Em2a_att_t2(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_where_br(ENEMY_WORK *pEm);
void Em2a_where(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_critical_br(ENEMY_WORK *pEm);
void Em2a_critical(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2a_opening_br(ENEMY_WORK *pEm);
void Em2a_opening(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_dm_no(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_pl_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_pl_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq);
void Em2b_pl_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq);

DM_ESP Blood_tbl_em2b[] = {
    { { 200, 600, 100 }, 0, 1 },
    { { 100, 400, 0 }, 300, 2 },
    { { 200, 600, 200 }, -100, 18 },
    { { 200, 200, 0 }, 400, 19 },
    { { 100, 700, 100 }, -100, 19 },
    { { 100, 700, 100 }, -100, 2 },
    { { 200, 0, 300 }, -200, 0 },
    { { 200, 100, 0 }, 200, 18 },
    { { 400, -200, 100 }, 0, 4 },
    { { 500, -400, -100 }, 200, 4 },
    { { 300, 600, 100 }, -400, 1 },
    { { 300, 400, 200 }, 100, 18 },
    { { 500, -100, 300 }, 0, 1 },
    { { 100, 0, 100 }, -400, 7 },
    { { 300, -200, 50 }, 400, 13 },
    { { 300, -300, 150 }, -200, 4 },
    { { 500, -200, -250 }, 300, 5 },
    { { 200, 100, 0 }, -400, 6 },
    { { -200, 500, -150 }, 1901, 2 },
    { { -200, 100, 50 }, 2601, 2 },
    { { -200, 500, -200 }, 2000, 1 },
    { { -300, 300, 0 }, 1601, 18 },
    { { -200, 100, -100 }, 1601, 18 },
    { { -200, 600, 0 }, 2301, 19 },
    { { -300, 400, -300 }, 2001, 1 },
    { { -400, 100, -400 }, 1901, 0 },
    { { -300, -200, 200 }, 2501, 4 },
    { { -300, 100, -300 }, 1701, 5 },
    { { -200, 400, 100 }, -1499, 7 },
    { { -200, 500, -200 }, -2099, 13 },
    { { -200, 100, -100 }, -2299, 5 },
    { { -200, -100, 100 }, -1799, 5 },
    { { -300, -400, -400 }, -2399, 5 },
    { { -300, -400, 400 }, -1699, 5 },
    { { -200, -200, -100 }, -1999, 7 },
    { { -100, -200, -100 }, -2199, 13 },
};

PARTS_FLY Parts_fly[] = {
    { 1, 90, 200, 0, -200, 0, 0, 0, 0, 1 },
    { 2, 90, 200, 0, -200, 0, 0, 0, 0, 1 },
    { 4, 90, 200, 0, -200, 0, 0, 0, 0, 1 },
    { 6, 90, 200, 0, -200, 0, 0, 0, 0, 1 },
    { 8, 90, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 9, 90, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0xA, 90, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0xB, 90, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0xC, 90, 200, 0, -200, 0, 0, 0, 0, 1 },
    { 0xE, 80, 200, 0, -200, 0, 0, 0, 0, 1 },
    { 0xF, 80, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0x10, 80, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0x11, 80, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0x12, 80, 200, 0, -200, 0, 0, 0, 0, 0 },
    { 0x13, 80, 200, 0, -200, 0, 0, 0, 0, 0 },
};

DM_ESP2 Spark_tbl_em2b[] = {
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 600, -500, -400 }, 0, 5, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 100, -200, 0 }, 0, 0xD, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 100, -300, 0 }, 0, 2, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -400, 0, -200 }, 0, 5, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 500, 0 }, 0, 0x13, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 300 }, 0, 6, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -100, -100, -200 }, 0, 0xE, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { 300, -300, 200 }, 0, 4, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
    { { -400, -200, 100 }, 0, 8, 0 },
    { { 0, 0, 0 }, 0, 0, 2 },
};

DM_ESP Flame_tbl_em2b[] = {
    { { 0, -100, 0 }, 12288, 5 },
    { { -350, -300, 0 }, 7297, 4 },
    { { 390, -200, 400 }, 5097, 5 },
    { { 300, -100, -70 }, 7197, 4 },
    { { 100, 0, 0 }, 5545, 13 },
    { { 600, -200, -250 }, 9661, 5 },
    { { -300, -200, -200 }, 7515, 5 },
    { { -300, -100, 330 }, 5346, 5 },
    { { -150, 300, 280 }, 5946, 6 },
    { { 0, 300, -300 }, 5946, 12 },
    { { 300, 600, 0 }, 6246, 13 },
    { { -70, 800, -200 }, 6346, 13 },
    { { 0, 0, 0 }, 6137, 8 },
    { { -400, -300, 0 }, 6137, 8 },
};

ObjMoveFunc Em2b_routine_0[] = {
    Em2b_Init,
    Em2b_Move,
    Em2b_Damage,
    Em2b_Die,
};

ObjFunc Em2b_mv_br[] = {
    Em2b_taiki_br,
    Em2b_walk_br,
    Em2a_att_t_br_em2b,
    Em2a_att_w_br_em2b,
    Em2b_dash_br,
    Em2a_att_t2_br,
    Em2a_where_br,
    Em2a_critical_br,
    Em2a_opening_br,
};

ObjMoveFunc Em2b_mv[] = {
    Em2b_taiki,
    Em2b_walk,
    Em2a_att_t_em2b,
    Em2a_att_w_em2b,
    Em2b_dash,
    Em2a_att_t2,
    Em2a_where,
    Em2a_critical,
    Em2a_opening,
};

ObjMoveFunc Em2b_damage[] = {
    Em2b_dm_no,
    Em2b_dm_f,
    Em2b_dm_b,
};

ObjMoveFunc Em2b_die = Em2b_dead;

ObjMoveFunc Em2b_pldm_tbl[] = {
    Em2b_pl_die,
    Em2b_pl_dm_f,
    Em2b_pl_dm_b,
    NULL,
    NULL,
};

/* Readies the 15 pieces of Parts_fly for the blast: each gets a random direction, speed and spin, from a fixed seed
   (G.Random). */
void Em2b_parts_fly_init(ENEMY_WORK *pEm) {
    PARTS_FLY *pP_fly;
    u32 i;
    PARTS_W *pParts;
    SVECTOR Svec;

    G.Random.w = 0x2DE4;
    for (i = 0; i < 15; i++) {
        pP_fly = &Parts_fly[i];
        pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
        pParts->Be_flg |= PARTS_BE_OWN_WORKM;
        pP_fly->Dir_y = Rnd() << 4;
        pP_fly->Spd += (s8)Rnd() / 2;
        pP_fly->Spd_y += (s8)Rnd();
        pP_fly->Cdirspd = (s8)Rnd() * 2;
        pP_fly->Cdiradd = 0;
        Svec.z = 0;
        Svec.y = 0;
        Svec.x = 0;
        Rot_add_matrix(&pParts->M.t, &pParts->Cdir, &pParts->Workm, &Svec);
        pParts->Cdir.z &= 0xFFF;
        pP_fly->Cflg = (pParts->Cdir.z >= 0x400 && pParts->Cdir.z < 0xC00);
        pP_fly->Timer = 0;
    }
}

/* Moves the flying parts: they fall, bounce on the floor and turn until they lie flat. */
void Em2b_parts_fly_move(ENEMY_WORK *pEm) {
    PARTS_FLY *pP_fly;
    u32 i;
    PARTS_W *pParts;
    s16 side;
    SVECTOR Svec;

    for (i = 0; i < 15; i++) {
        pP_fly = &Parts_fly[i];
        pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
        pP_fly->Timer++;
        pP_fly->Spd_y += pP_fly->Timer * 98 * pP_fly->Timer / 20 - (pP_fly->Timer - 1) * 98 * (pP_fly->Timer - 1) / 20;
        if (pParts->Workm.t.y >= 0) {
            pP_fly->Spd /= 20;
            pP_fly->Spd_y /= -28;
            pParts->Workm.t.y = 0;
            pP_fly->Timer = 0;
            pParts->Cdir.z &= 0xFFF;
            if (pParts->Cdir.z < 0x400 || pParts->Cdir.z >= 0xC00) {
                if (pParts->Cdir.z < 0x400) {
                    pP_fly->Cdiradd = 10;
                } else {
                    pP_fly->Cdiradd = -10;
                }
            } else if (pParts->Cdir.z > 0x800) {
                pP_fly->Cdiradd = 10;
            } else {
                pP_fly->Cdiradd = -10;
            }
        }
        pParts->Cdir.z += pP_fly->Cdirspd;
        pP_fly->Cdirspd += pP_fly->Cdiradd;
        pParts->Cdir.z &= 0xFFF;
        side = (pParts->Cdir.z >= 0x400 && pParts->Cdir.z < 0xC00);
        if (pP_fly->Cdiradd != 0) {
            if (side != pP_fly->Cflg) {
                pP_fly->Cdirspd /= -20;
            }
        } else {
            pP_fly->Cflg = side;
        }
        if (pP_fly->Cdirspd < 10) {
            if (pParts->Cdir.z >= 0x3F7) {
                if (pParts->Cdir.z < 0x40A) {
                    pP_fly->Cdirspd = 0;
                    pP_fly->Cdiradd = 0;
                }
            }
            if (pP_fly->Cdirspd < 10) {
                if (pParts->Cdir.z >= 0xBF7) {
                    if (pParts->Cdir.z < 0xC0A) {
                        pP_fly->Cdirspd = 0;
                        pP_fly->Cdiradd = 0;
                    }
                }
            }
        }
        Svec.x = pP_fly->Spd;
        Svec.z = 0;
        Rot_vector(pEm->Cdir.y + pP_fly->Dir_y, (SVECTOR *)&Svec, (SVECTOR *)&Svec);
        pParts->Workm.t.x += Svec.x;
        pParts->Workm.t.y += pP_fly->Spd_y;
        pParts->Workm.t.z += Svec.z;
        RotMatrix(&pParts->Cdir, &pParts->Workm);
        pP_fly->Spd += pP_fly->Add;
    }
}

void Em2b_parts_smoke(ENEMY_WORK *pEm) {
    u32 i = 0;
    PARTS_FLY *pP_fly = Parts_fly;
    PARTS_W *pParts;
    SVECTOR Svec;

    do {
        pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
        if (pP_fly->Smoke_flg != 0) {
            Svec.z = 0;
            Svec.y = 0;
            Svec.x = 0;
            Esp_call(0x040E2000, Rnd() << 4, &pParts->Workm, &Svec);
        }
        i++;
        pP_fly++;
    } while (i < 15);
}

/* Moves every piece from the cutscene's spot by (x, z), hides the ones that end up in a wall and
   darkens them all. */
void Em2b_parts_fly_end(ENEMY_WORK *pEm, s16 x, s16 z) {
    SVECTOR Svec; // never used
    Vec3i Vec;
    u32 i;
    PARTS_FLY *pP_fly;
    PARTS_W *pParts;
    s32 dx;
    s32 dz;

    for (i = 0; i < 15; i++) {
        pP_fly = &Parts_fly[i];
        pParts = &pEm->pSin_parts_ptr[pP_fly->Parts_no];
        dx = x + 14547;
        dz = z + 14636;
        pParts->Workm.t.x = dx + pParts->Workm.t.x;
        pParts->Workm.t.z = dz + pParts->Workm.t.z;
        Vec.x = pParts->Workm.t.x;
        Vec.y = 0;
        Vec.z = pParts->Workm.t.z;
        if (Sca_ck_hit(&Vec, 0, 1 << pEm->nFloor, SCA_ID_STOPS_ENEMIES) != 0) {
            pParts->Be_flg = 0;
        }
        Color_chg_em2b(pEm, pP_fly->Parts_no, 0x40, 0x40, 0x40);
    }
}

/* Between frames Start and End of the animation, tests whether the player stands in the arc swept by
   part `Parts_no` since last frame; if so, sets off the hit (Esp_call) and returns 1.
   (e beside Dis: 4 instructions differ with one variable) */
s32 Em2b_att_ck2(ENEMY_WORK *pEm, u32 Parts_no, u16 Start, u16 End, u32 At_dis, u32 At_w) {
    ENEMY_WORK *player;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    s16 Old_x = pEm->Free.em2b.Pold_x;
    s16 Old_z = pEm->Free.em2b.Pold_z;
    SVECTOR Svec;
    u32 Dis;
    u32 e;
    s32 Dir0;
    s32 Dir1;
    s32 Dir2;

    pEm->Free.em2b.Pold_x = pParts[Parts_no].Workm.t.x;
    pEm->Free.em2b.Pold_z = pParts[Parts_no].Workm.t.z;
    player = (ENEMY_WORK *)&G.Player;
    if (pEm->anim.b[1] < Start || pEm->anim.b[1] > End) {
        return 0;
    }
    Dis = SquareRoot0((pEm->M.t.x - pParts[Parts_no].Workm.t.x) * (pEm->M.t.x - pParts[Parts_no].Workm.t.x) +
                    (pEm->M.t.z - pParts[Parts_no].Workm.t.z) * (pEm->M.t.z - pParts[Parts_no].Workm.t.z));
    Dis += SquareRoot0((pEm->M.t.x - Old_x) * (pEm->M.t.x - Old_x) + (pEm->M.t.z - Old_z) * (pEm->M.t.z - Old_z));
    e = Dis + 500;
    Dis = e + At_w;
    e = Dis >> 1;
    if (pEm->Timer0 != 0) {
        return 0;
    }
    if (pEm->L_pl >= e) {
        return 0;
    }
    Dir0 = Direction_ck(pEm->M.t.x, pEm->M.t.z, Old_x, Old_z);
    Dir1 = Direction_ck(pEm->M.t.x, pEm->M.t.z, pParts[Parts_no].Workm.t.x, pParts[Parts_no].Workm.t.z);
    if (Dir1 < Dir0) {
        Dir2 = Dir0;
        Dir0 = Dir1;
        Dir1 = Dir2;
    }
    Dir1 = (Dir1 - Dir0) & 0xFFF;
    if (Dir1 >= 0x800) {
        Dir0 = Dir1 + Dir0 - 0x1000;
        Dir1 = 0x1000 - Dir1;
    }
    Dir0 -= At_dis;
    Dir1 += At_dis << 1;
    Dir2 = (Direction_ck(pEm->M.t.x, pEm->M.t.z, player->M.t.x, player->M.t.z) - Dir0) & 0xFFF;
    if (Dir2 > 0 && Dir2 < Dir1) {
        Svec.x = G.Player.M.t.x;
        Svec.y = pParts[Parts_no].Workm.t.y;
        Svec.z = G.Player.M.t.z;
        Esp_call(0x62800, pEm->Cdir.y, &gIdentityMatrix, &Svec);
        pEm->Timer0 = 1;
        return 1;
    }

    return 0;
}

/* The angle from pEm to the player, less its own heading, as -0x800..0x7FF. */
s32 Get_dir_pl_em2b(ENEMY_WORK *pEm) {
    s16 Dir;

    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, ((ENEMY_WORK *)&G.Player)->M.t.x, ((ENEMY_WORK *)&G.Player)->M.t.z);
    Dir = (Dir - pEm->Cdir.y) & 0xFFF;
    if (Dir > 0x800) {
        Dir |= 0xF000;
    }
    return Dir;
}

void Set_tri(void) {

}

/* Moves the object along the ground so that a foot, part 3 or for Foot_no 1 part 20, stays where it was in the last
   frame. */
void Foot_set(ENEMY_WORK *pEm, u32 Foot_no) {
    MATRIX M;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr->M, &M);
    pP_ptr = &pP_ptr[Foot_no * 17 + 3];
    CompM(&M, &pP_ptr[-2].M, &M);
    CompM(&M, &pP_ptr[-1].M, &M);
    CompM(&M, &pP_ptr->M, &M);
    pEm->M.t.x -= M.t.x - pP_ptr->Workm.t.x;
    pEm->M.t.z -= M.t.z - pP_ptr->Workm.t.z;
}

/* Hurts the player by Att, and starts the death routine when that kills. */
void Em2b_add_dm(u32 Att) {
    if (Pl_life_down(Att, 0) & PL_LIFE_DEAD) {
        *(s32 *)&G.Player.Routine_0 = 0x3000000;
    }
}

/* Part 5's pSa_dat_head[3].weight follows the count squared (count^2 * 0x800 / 100, up to 0x1000 and
   back). */
void Breast_move(ENEMY_WORK *pEm) {
    static u32 Time;
    PARTS_W *pParts = &pEm->pSin_parts_ptr[5];

    switch ((s8) pEm->Free.em2b.Breast_Rno) {
    case 0:
        Time = 0;
        pEm->Free.em2b.Breast_Rno++;
        /* fallthrough */
    case 1:
        pParts->pSa_dat_head[3].weight = (Time * (Time << 11)) / 100U;
        Sa_parts_allmv(pEm, pParts);
        if (++Time == 10) {
            pEm->Free.em2b.Breast_Rno++;
        }
        break;
    case 2:
        if (--Time == 0) {
            pEm->Free.em2b.Breast_Rno++;
        }
        pParts->pSa_dat_head[3].weight = 0x1000 - (Time * (Time << 11)) / 100U;
        Sa_parts_allmv(pEm, pParts);
        break;
    case 3:
        pParts->pSa_dat_head[3].weight = 0x1000 - (Time * (Time << 11)) / 100U;
        Sa_parts_allmv(pEm, pParts);
        if (++Time == 10) {
            pEm->Free.em2b.Breast_Rno++;
        }
        break;
    case 4:
        if (--Time == 0) {
            pEm->Free.em2b.Breast_Rno = 1;
        }
        pParts->pSa_dat_head[3].weight = (Time * (Time << 11)) / 100U;
        Sa_parts_allmv(pEm, pParts);
        break;
    }
}

u32 S_rnd_em2b(u8 N, u32 *pBuf, u32 *pBuf2) {
    u32 b;

    if (*pBuf > 32 || --*pBuf == 0) {
        *pBuf = N;
        *pBuf2 = 0x80000000 >> (Rnd() % N);
    }
    b = *pBuf2;
    *pBuf2 = b << 1;
    return b >> 31;
}

/* Raises an effect at pSvec on a part, in world space (Set_esp_s: on the part's own matrix). */
void Set_esp_w_em2b(ENEMY_WORK *pEm, s32 Id, s32 Type, s32 Zoom, s32 Cdir_y, s32 Parts_no, SVECTOR *pSvec) {
    SVECTOR Svec;
    PARTS_W *pParts = &pEm->pSin_parts_ptr[Parts_no];

    ApplyMatrixSV(&pParts->Workm, pSvec, &Svec);
    Svec.x += pParts->Workm.t.x;
    Svec.y += pParts->Workm.t.y;
    Svec.z += pParts->Workm.t.z;
    Esp_call((Id << 24) | (Type << 16) | Zoom, Cdir_y, &gIdentityMatrix, &Svec);
}

/* Starts an effect on a part's own matrix, at pSvec in its frame; it follows the part. */
void Set_esp_s(ENEMY_WORK *pEm, u32 Id, u32 Type, u32 Zoom, u32 Cdir_y, u32 Parts_no, SVECTOR *pSvec) {
    Esp_call((Id << 24) | (Type << 16) | Zoom, Cdir_y, &pEm->pSin_parts_ptr[Parts_no].Workm, pSvec);
}

/* Dm_eff_blood_em2a's twin, through the two helpers above: Set_esp_s with DM_BLOOD_ON_PART. */
void Dm_eff_blood_em2b(ENEMY_WORK *pEm, u32 No, s32 Id, s32 Type, s32 Zoom, s32 Flg) {
    u32 base = 0;
    u32 range = 36;
    DM_ESP *pEsp;

    if (Flg & DM_BLOOD_BY_SIDE) {
        if (Cdir_ck(pEm, (ENEMY_WORK *)&G.Player)) {
            base = 18;
        }
        range = 18;
    }
    if (Flg & DM_BLOOD_BY_DAMAGE) {
        range = 6;
        base += (pEm->Damage_no % 3) * 6;
    }
    while (No-- > 0) {
        pEsp = &Blood_tbl_em2b[base + Rnd() % range];
        if (Flg & DM_BLOOD_ON_PART) {
            Set_esp_s(pEm, Id, Type, Zoom, pEm->Cdir.y + pEsp->Dir_y, pEsp->Parts, (SVECTOR *)&pEsp->pos);
        } else {
            Set_esp_w_em2b(pEm, Id, Type, Zoom, pEm->Cdir.y + pEsp->Dir_y, pEsp->Parts, (SVECTOR *)&pEsp->pos);
        }
    }
}

/* Blood at a hit of kind 15 or 18, then again at steps 4, 7 and 10 while KEY_FIRE is held; it runs as Dm_eff_func,
   with the Damage_no of the first hit. */
void Dm_eff_0f_em2b(ENEMY_WORK *pEm) {
    static s32 Damage_no;
    static s32 Damage_old;

    switch (pEm->Free.em2b.Dm_eff_rtn) {
    case 0:
        Damage_no = pEm->Damage_no;
        Dm_eff_blood_em2b(pEm, 1, 0, 6, 0x2000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        pEm->Free.em2b.Dm_eff_func = Dm_eff_0f_em2b;
        pEm->Free.em2b.Dm_eff_rtn++;
        return;
    case 4:
    case 7:
    case 10:
        Damage_old = pEm->Damage_no;
        pEm->Damage_no = Damage_no;
        if (G.Key & KEY_FIRE) {
            Dm_eff_blood_em2b(pEm, 1, 0, 6, 0x1800, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        }
        pEm->Damage_no = Damage_old;
        if (pEm->Free.em2b.Dm_eff_rtn == 10) {
            pEm->Free.em2b.Dm_eff_func = NULL;
        }
        break;
    }
    pEm->Free.em2b.Dm_eff_rtn++;
}

/* Puts the player in its damage routine, number 1 when it faces the same way as pEm and 0 when not, with pEm as the
   one that hit. */
void Pl_dm_set_em2b(ENEMY_WORK *pEm) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    pPl->pEnemy_ptr = pEm;
    *(s32 *)&pPl->Routine_0 = 0x2000000;
    pPl->Routine_1 += Cdir_ck(pEm, pPl);
}

void Pl_dm_set_push(ENEMY_WORK *pEm, s16 Old_x, s16 Old_z, u32 Parts_no) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;

    *(s32 *)&pPl->Routine_0 = 0x05010000;
    if (Cdir_ck(pEm, pPl)) {
        Goto01(pPl, pEm->Cdir.y, 0x200);
        pPl->Routine_1++;
    } else {
        Goto01(pPl, pEm->Cdir.y - 0x800, 0x200);
    }
    pPl->pEnemy_ptr = pEm;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
}

/* Works down Spark_tbl_em2b for 21 frames, a group of entries a frame: a spark at each entry's part, except where
   Next_flg has SPARK_NONE. */
void Dm_eff_spark_em2b(ENEMY_WORK *pEm) {
    static DM_ESP2 *pEsp2;
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    MATRIX *pMat;

    if (pEm->Free.em2b.Dm_eff_rtn == 0) {
        pEsp2 = Spark_tbl_em2b;
        pEm->Free.em2b.Dm_eff_func = Dm_eff_spark_em2b;
        pEm->Free.em2b.Dm_eff_rtn++;
        return;
    }
    do {
        if (!(pEsp2->Next_flg & SPARK_NONE)) {
            pMat = &pParts[pEsp2->Parts].Workm;
            Esp_call((Rnd() * 2 + 0x1400) | 0x06000000, 0,
                                 pMat, (SVECTOR *)&pEsp2->pos);
        }
    } while (pEsp2++->Next_flg & SPARK_MORE);
    if (pEm->Free.em2b.Dm_eff_rtn == 21) {
        pEm->Free.em2b.Dm_eff_func = NULL;
    }
    pEm->Free.em2b.Dm_eff_rtn++;
}

/* Hangs the 14 flames of Flame_tbl_em2b on the parts; their Id2, 0x90 on, is what Esp_kill2 puts them out by. */
void Set_flame(ENEMY_WORK *pEm) {
    u32 i;
    PARTS_W *pParts = pEm->pSin_parts_ptr;

    for (i = 0; i < 14; i++) {
        Esp_call2(Flame_tbl_em2b[i].Dir_y | 0x05030000, (pEm->Cdir.y << 16) | (i + 0x90),
                             &pParts[Flame_tbl_em2b[i].Parts].Workm, (SVECTOR *)&Flame_tbl_em2b[i].pos);
    }
}

/* Darkens part part_no and throws it: Parts_bomb moves it up by 10 a frame. */
void Em_explosion_set_em2b(ENEMY_WORK *pEm, s32 part_no) {
    PARTS_W *part = &pEm->pSin_parts_ptr[part_no];

    part->Be_flg |= PARTS_BE_THROWN;
    part->Free.bomb.V0_x = pEm->Cdir.y + 0x800;
    part->Free.bomb.Cnt0 = 0x8000;
    part->Free.bomb.V0_z = 0;
    part->Free.bomb.V0_y = -10;
    part->Free.bomb.G = 0;
    part->Free.bomb.Gxz = 0;
    part->Poly_rgb.w = 0x202038;
}

/* Makes Bomb_tbl's 30 values six times larger. Nothing calls it. */
void Bomb_tbl_set(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        Bomb_tbl[0][i] *= 6;
    }
}

/* Undoes Bomb_tbl_set. Nothing calls it. */
void Bomb_tbl_reset(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        Bomb_tbl[0][i] /= 6;
    }
}

/* Sets the colour of part Num. */
void Color_chg_em2b(ENEMY_WORK *pEm, s32 Num, s32 r, s32 g, s32 b) {
    pEm->pSin_parts_ptr[Num].Poly_rgb.w = (pEm->pSin_parts_ptr[Num].Poly_rgb.w & 0xFF000000) | ((b << 16) | (g << 8) | r);
}

/* Stands the player Dis in front of the object, facing it but for an angle of 50. */
void Pl_launcher_set(ENEMY_WORK *pEm, u32 Dis) {
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR Svec;

    Svec.x = Dis;
    Svec.y = 0;
    Svec.z = 0;
    Rot_vector(pEm->Cdir.y, &Svec, &Svec);
    Svec.x += pEm->M.t.x;
    Svec.z += pEm->M.t.z;
    pPl->M.t.x = Svec.x;
    pPl->M.t.z = Svec.z;
    pPl->Cdir.y = Direction_ck(pPl->M.t.x, pPl->M.t.z, pEm->M.t.x, pEm->M.t.z) - 50;
}

/* Moves the object along the ground by its velocity turned by Dir alone (Add_speedXZ adds the heading). */
void Add_spdXZ(ENEMY_WORK *pEm, s32 Dir) {
    SVECTOR Sv;
    MATRIX M;

    Sv.y = Dir;
    Sv.x = 0;
    Sv.z = 0;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, &pEm->Spd.v, &Sv);
    pEm->M.t.x += Sv.x;
    pEm->M.t.z += Sv.z;
}

void em2b_update_glow_light(ENEMY_WORK *pEm) {
    LIGHT_CUT_DATA *light = &G.pRoom->pLight[G.Cut_no];

    if (G.Cbuf_id != 0) {
        light->Col[2][0] = 200;
        light->Col[2][1] = 95;
        light->Col[2][2] = 0;
        light->L[2] = 10000;
    } else {
        light->Col[2][0] = 170;
        light->Col[2][1] = 70;
        light->Col[2][2] = 0;
        light->L[2] = 7000;
    }
    light->Mode[2] = 0;
    light->Pos[2][0] = pEm->M.t.x;
    light->Pos[2][1] = pEm->M.t.y - 4500;
    light->Pos[2][2] = pEm->M.t.z;
}

/* Each frame: nothing hurts it while the player holds ITEM_R_LAUNCHER. The fire button, with a loaded gun held within
   300 of it, starts Routine_0 3. Then the routine, the chest, the glow, the effects, objects and walls. Its life
   never goes under 10000; under 20000 it sets Sce_free2. */
void Em12b(ENEMY_WORK *pEm) {
    s16 Dir;

    Root_ck(pEm, &G.Player.M.t, 0, 0);
    if (!(G.Stop_flg & STOP_ENEMIES)) {
        if (pEm->Damage_cnt & DAMAGE_TIMER_MASK) {
            pEm->Damage_cnt--;
        }
        if (G.Player.Type == ITEM_R_LAUNCHER) {
            pEm->Damage_cnt |= DAMAGE_NO_HIT;
        } else {
            pEm->Damage_cnt &= ~DAMAGE_NO_HIT;
        }
        if ((pEm->Free.em2b.Attribute & EM2B_ATTR_ROCKET_KILLS) && (G.Status_flg & STATUS_ROCKET_READY) &&
            Tama_ck_i(G.Player.Type & EM_TYPE_NUMBER_MASK)) {
            G.Status_flg &= ~STATUS_ROCKET_READY;
            if (!(pEm->Type & EM_TYPE_NO_TARGET)) {
                Dir = Direction_ck(G.Player.M.t.x, G.Player.M.t.z, pEm->M.t.x, pEm->M.t.z);
                Dir = (Dir - G.Player.Cdir.y) & 0xFFF;
                if (Dir > 0x800) {
                    Dir |= 0xF000;
                }
                if (G.Key & KEY_FIRE) {
                    if ((Dir < 0 ? -Dir : Dir) < 300) {
                        *(s32 *)&pEm->Routine_0 = 0x03000000;
                        G.Key &= ~KEY_FIRE;
                    }
                }
            }
        }
        pEm->Sce_free3 = 0;
        Em2b_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        if (!(pEm->Free.em2b.Attribute & EM2B_ATTR_CHEST_STILL)) {
            Breast_move(pEm);
        }
        if (pEm->Free.em2b.glow_on != 0) {
            em2b_update_glow_light(pEm);
        }
        Em_seq_sound(pEm);
        if (pEm->Free.em2b.Dm_eff_func != NULL) {
            pEm->Free.em2b.Dm_eff_func(pEm);
        }
        if (pEm->Free.em2b.At_eff_func != NULL) {
            pEm->Free.em2b.At_eff_func(pEm);
        }
        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_ID_STOPS_ENEMIES);
        if (pEm->Life < 20000) {
            pEm->Sce_free2 = 1;
        }
        if (pEm->Life < 10000) {
            pEm->Life = 10000;
        }
        if (pEm->Free.em2b.At_wait > 0) {
            pEm->Free.em2b.At_wait--;
        }
        pEm->Free.em2b.Escape_cnt++;
    }
}

void Em2b_Init(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    G.pPldamage_Em[0x1B] = Em22b_Pldm;
    *(s32 *)&pEm->Routine_0 = 0x01080000;
    pEm->anim.w = 0;
    Joint_move(pEm, Kan, Seq, 0x1000);
    pEm->Neck_no = 5;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Be_flg |= EM_BE_HITTABLE_ALL;
    if (G.System_flg & SYS_EASY) {
        pEm->Life = Em2b_life + 20000;
    } else {
        pEm->Life = Em2b_life_easy + 20000;
    }
    pEm->Free.em2b.Attribute = EM2B_ATTR_ROCKET_KILLS;
    pEm->nOba = 1;
    pEm->Free.em2b.Breast_Rno = 0;
    pEm->Free.em2b.Dm_eff_rtn = 0;
    pEm->Free.em2b.At_eff_rtn = 0;
    pEm->Free.em2b.Dm_eff_func = NULL;
    pEm->Free.em2b.At_eff_func = NULL;
    pEm->Free.em2b.At_wait = 0;
    pEm->Free.em2b.Escape_cnt = 0;
    pEm->Free.em2b.glow_on = 0;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].Ofs_y = -1800;
    pEm->Atd[0].W = 1000;
    pEm->Atd[0].At_h = 1800;
    pEm->Atd[0].At_w = 1000;
    pEm->Atd[0].D = 1000;
    pEm->Atd[0].At_d = 1000;
    pEm->Eff_at_r = 800;
    Set_flame(pEm);
    Kage_work_set(&pEm->pKage_work, 0, 0x02EE0226, 0, &pEm->M.t);
}

void Em2b_Move(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2b_mv_br[pEm->Routine_1](pEm);
    Em2b_mv[pEm->Routine_1](pEm, Kan, Seq);
    Mot_play_init(pEm, pEm->Free.em2b.Rno_bak);
    pEm->Free.em2b.Rno_bak = *(s32 *)&pEm->Routine_0;
}

/* Empty: in routine 0 nothing is checked. */
void Em2b_taiki_br(ENEMY_WORK *pEm) {

}

/* Routine 0: held on frame 10 of animation 5. */
void Em2b_taiki(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_2 == 0) {
        pEm->anim.w = 0x50A0000;
        Joint_move(pEm, Kan, Seq, 0x1000);
    }
}

/* No checks: Em2b_walk makes them itself. */
void Em2b_walk_br(ENEMY_WORK *pEm) {

}

/* Walks toward the player and picks the next attack by the distance, the angle and the player's Life. */
void Em2b_walk(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Dir = Get_dir_pl_em2b(pEm);
    s16 Check_dis;

    if (pEm->L_pl > 2800) {
        pEm->Sce_free3 = 1;
    }
    if (G.Player.Life < 0) {
        *(s32 *)&pEm->Routine_0 = 0x01060000;
        return;
    }
    if (pEm->Free.em2b.Escape_cnt >= 0xDD && abs_s32(Dir) < 300 && pEm->L_pl > 3500) {
        *(s32 *)&pEm->Routine_0 = 0x01040000;
        pEm->Free.em2b.Escape_cnt = 0;
    } else if (G.Player.Life >= 0 && pEm->Free.em2b.At_wait == 0) {
        Check_dis = 2300;
        if ((Rnd() & 0x3F) == 1) {
            Check_dis = 2600;
        }
        if (G.Player.Life <= 80) {
            Check_dis = 1900;
        }
        if (pEm->L_pl < Check_dis && G.Player.Life <= 40) {
            *(s32 *)&pEm->Routine_0 = 0x01030000;
        } else if (pEm->L_pl < Check_dis && abs_s32(Dir) < 400) {
            if (pEm->Free.em2b.Old_dir < Dir && (Rnd() & 3) < 3) {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
            } else if (Dir < 140 && (Rnd() & 3) < 3) {
                *(s32 *)&pEm->Routine_0 = 0x01020000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01030000;
            }
        } else {
            Check_dis = 6500;
            if ((Rnd() & 0x3F) == 0x17) {
                Check_dis = 5500;
            }
            if (pEm->L_pl > Check_dis && pEm->L_pl < 7500 && abs_s32(Dir) < 300 && pEm->Free.em2b.At_wait == 0) {
                *(s32 *)&pEm->Routine_0 = 0x01040000;
            } else {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            }
        }
    }

    if (pEm->Routine_2 == 0) {
        Mot_play_sp(pEm, 1, 15, 0);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
    }
    pEm->Free.em2b.Old_dir = Dir;
}

/* Em2b_mv_br's check for the swipe: there is none. */
void Em2a_att_t_br_em2b(ENEMY_WORK *pEm) {

}

/* The swipe: in frames 14 to 19 part 10 hits, with damage 15. A player who is hit, alive and still in front within
   1800 at frame 20 gets routine 5 (Em2a_att_t2). With EM2B_ATTR_PL_KILLED the player is drawn into place and
   routine 5 always follows. */
void Em2a_att_t_em2b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec = { 100, 0, 200 };
    s16 angle = Get_dir_pl_em2b(pEm);
    Vec3i pos;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->anim.b[1] = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (Em2b_att_ck2(pEm, 10, 14, 19, 200, G.Player.Atd[0].At_w)) {
            rumble_add_motor0(8, 0);
            rumble_add_motor1_ramp(13, 200, 40, 2);
            Pl_dm_set_em2b(pEm);
            Snd_se_enem(5, pEm);
            pEm->Free.em2b.At_wait = 30;
            if (!(pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED)) {
                pEm->Free.em2b.Escape_cnt = 0;
                Em2b_add_dm(15);
            }
        }
        pEm->Routine_2 += Mot_play_sp(pEm, 2, 15, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        if (pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED) {
            G.Stop_flg |= STOP_CONTROLS;
            if (pEm->Timer0 != 0 && (angle > -150 && angle < 300) && pEm->L_pl < 1800) {
                Goto00((ENEMY_WORK *)&G.Player, pEm->M.t.x, pEm->M.t.z, 0x80);
                Rot_vector(pEm->Cdir.y, &Svec, &Svec);
                pos.x = pEm->M.t.x + Svec.x;
                pos.z = pEm->M.t.z + Svec.z;
                Approach(&G.Player.M.t, &pos, 0x96);
            }
        }
        if (pEm->anim.b[1] == 20) {
            if (pEm->Timer0 != 0 && G.Player.Life >= 0 && (angle > -150 && angle < 300) && pEm->L_pl < 1800) {
                *(s32 *)&pEm->Routine_0 = 0x01050000;
            }
            if (pEm->anim.b[1] == 20 && (pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED)) {
                *(s32 *)&pEm->Routine_0 = 0x01050000;
            }
        }
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

/* Em2b_mv_br's check for the double swipe: there is none. */
void Em2a_att_w_br_em2b(ENEMY_WORK *pEm) {

}

/* The double swipe: in frames 15 to 19 parts 10 and 16 hit, with damage 25, and push the player away; a killing hit
   goes to routine 7. Given up in frames 10 to 12 when the player has over 80 life and is over 2900 off, and at
   frame 30 after a miss. */
void Em2a_att_w_em2b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    static u32 R_old_x;
    static u32 R_old_z;
    static u32 L_old_x;
    static u32 L_old_z;
    static u32 Tmp_x;
    static u32 Tmp_z;
    s32 hit;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->anim.b[1] = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        pEm->Free.em2b.Pold_x = L_old_x;
        pEm->Free.em2b.Pold_z = L_old_z;
        hit = Em2b_att_ck2(pEm, 10, 15, 19, 170, G.Player.Atd[0].At_w * 3);
        Tmp_x = (s16)pEm->Free.em2b.Pold_x;
        Tmp_z = (s16)pEm->Free.em2b.Pold_z;
        pEm->Free.em2b.Pold_x = R_old_x;
        pEm->Free.em2b.Pold_z = R_old_z;
        hit |= Em2b_att_ck2(pEm, 16, 15, 19, 170, G.Player.Atd[0].At_w * 3) << 1;
        if (hit != 0) {
            rumble_add_motor0(5, 0);
            rumble_add_motor1_ramp(0x12, 200, 40, 1);
            Em2b_add_dm(25);
            Snd_se_enem(5, pEm);
            pEm->Free.em2b.Escape_cnt = 0;
            pEm->Free.em2b.At_wait = 0x30;
            if (G.Player.Life < 0) {
                pEm->Free.em2b.Attribute |= EM2B_ATTR_PL_KILLED;
                G.System_flg |= SYS_CRITICAL_DEATH | SYS_PL_DEAD;
                *(s32 *)&pEm->Routine_0 = 0x01070000;
                G.Stop_flg |= STOP_CONTROLS;
                Pl_dm_set_em2b(pEm);
            } else if (hit & 1) {
                Pl_dm_set_push(pEm, L_old_x, L_old_z, 10);
            } else {
                Pl_dm_set_push(pEm, R_old_x, R_old_z, 16);
            }
        }
        L_old_x = Tmp_x;
        L_old_z = Tmp_z;
        R_old_x = (s16) pEm->Free.em2b.Pold_x;
        R_old_z = (s16) pEm->Free.em2b.Pold_z;
        if (G.Player.Life > 80 && (pEm->anim.b[1] >= 10 && pEm->anim.b[1] <= 12) && pEm->L_pl > 2900) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        } else if (pEm->anim.b[1] == 30 && pEm->Timer0 == 0) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x20);
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        } else {
            pEm->Routine_2 += Mot_play_sp(pEm, 4, 15, 0);
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
        }
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

/* No checks: Em2b_dash ends the routine itself. */
void Em2b_dash_br(ENEMY_WORK *pEm) {

}

/* Routine 4, the dash (animation 8), turning to the player: part 10 hits in frames 0x1B to 0x21, once, damage 30,
   and pushes the player away; then it walks (routine 1). It skips to frame 0x1B when the player gets out to its
   side. No hit stops it (Attribute's 1) before that skip, or without one to the end. */
void Em2b_dash(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec;

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->anim.b[1] = 0;
        pEm->Free.em2b.Attribute |= EM2B_ATTR_NO_FLINCH;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (pEm->anim.b[1] < 0x1B &&
            Goto00_ck(pEm, G.Player.M.t.x, G.Player.M.t.z, 700)) {
            pEm->anim.b[1] = 0x1B;
            pEm->anim.b[2] = 0;
            pEm->Free.em2b.Attribute &= ~EM2B_ATTR_NO_FLINCH;
            Spd_get(pEm, Kan, Seq, 0);
        }
        if (pEm->anim.b[1] >= 22 && pEm->anim.b[1] <= 25) {
            Svec.x = 0;
            Svec.y = 0;
            Svec.z = 0;
            Set_esp_w_em2b(pEm, 1, 6, 0x800, pEm->Cdir.y, 9, &Svec);
            Set_esp_w_em2b(pEm, 1, 6, 0x800, pEm->Cdir.y, 10, &Svec);
            Set_esp_w_em2b(pEm, 1, 6, 0x800, pEm->Cdir.y, 11, &Svec);
        }
        if (Mot_play_sp(pEm, 8, 15, 0)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em2b.Attribute &= ~EM2B_ATTR_NO_FLINCH;
        }
        if (Em2b_att_ck2(pEm, 10, 0x1B, 0x21, 400, G.Player.Atd[0].At_w << 1)) {
            Pl_dm_set_push(pEm, pEm->Free.em2b.Pold_x, pEm->Free.em2b.Pold_z, 10);
            Snd_se_enem(5, pEm);
            pEm->Free.em2b.Escape_cnt = 0;
            rumble_add_motor0(4, 0);
            rumble_add_motor1_ramp(0x12, 0xDC, 0x28, 1);
            Em2b_add_dm(30);
        }
        if (pEm->anim.b[1] < 20) {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x40);
        } else {
            Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x10);
        }
        break;
    }
}

/* No checks: Em2a_att_t2 ends the routine itself. */
void Em2a_att_t2_br(ENEMY_WORK *pEm) {

}

/* Routine 5, after a swipe that hit (Em2a_att_t_em2b): part 10 hits again in frames 6 to 10, damage 10, and at
   frame 15 it walks. With EM2B_ATTR_PL_KILLED it goes on instead: the player is drawn to a spot before it and at
   frame 11 of animation 3 starts its death (Em2b_pl_die), then Em2a_where. */
void Em2a_att_t2(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    static VECTOR Vec;
    ENEMY_WORK *pPl = (ENEMY_WORK *)&G.Player;
    SVECTOR Svec = { 900, 0, -180 };

    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        Rot_vector(pEm->Cdir.y, &Svec, &Svec);
        Vec.v.x = pEm->M.t.x + Svec.x;
        Vec.v.z = pEm->M.t.z + Svec.z;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (Em2b_att_ck2(pEm, 10, 6, 10, 200, pPl->Atd[0].At_w)) {
            Pl_dm_set_em2b(pEm);
            rumble_add_motor0(3, 0);
            rumble_add_motor1_ramp(12, 180, 40, 0);
            Snd_se_enem(5, pEm);
            if (!(pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED)) {
                Em2b_add_dm(10);
            }
        }
        if (pEm->anim.b[1] == 15 && !(pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED)) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
            pEm->Free.em2b.At_wait = 30;
        }
        Mot_play_sp(pEm, 9, 3, 0);
        Goto00(pEm, pPl->M.t.x, pPl->M.t.z, 0x20);
        if (pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED) {
            Approach(&pPl->M.t, &Vec.v, 200);
        }
        SquareRoot0((pEm->M.t.x - Vec.v.x) * (pEm->M.t.x - Vec.v.x) + (pEm->M.t.z - Vec.v.z) * (pEm->M.t.z - Vec.v.z));
        if (pEm->anim.b[1] == 41 && (pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED)) {
            pEm->anim.b[1] = 10;
            pEm->Routine_2++;
        }
        break;
    case 2:
        if (pEm->anim.b[1] == 11) {
            rumble_add_motor0(6, 2);
            rumble_add_motor1_ramp(30, 240, 120, 1);
            rumble_add_motor1(50, 120, 30);
            rumble_add_motor1_ramp(20, 255, 100, 0x60);
            rumble_add_motor1_ramp(17, 180, 50, 0x74);
            pPl->pEnemy_ptr = pEm;
            pPl->Cdir.y = pEm->Cdir.y + 0x800;
            pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            *(s32 *)&pPl->Routine_0 = 0x05000000;
            Set_base_pos(pPl, Kan, Seq, 0);
            Color_chg_em2b(pEm, 8, 0xD0, 0x50, 0x50);
            Color_chg_em2b(pEm, 9, 0xD0, 0x50, 0x50);
            Color_chg_em2b(pEm, 10, 0xD0, 0x50, 0x50);
            Color_chg_em2b(pEm, 11, 0xD0, 0x50, 0x50);
        }
        pEm->anim.b[0] = 3;
        if (Mot_play(pEm, 3, 3, 0)) {
            if (!(pEm->Free.em2b.Attribute & EM2B_ATTR_PL_KILLED)) {
                *(s32 *)&pEm->Routine_0 = 0x01010000;
            } else {
                *(s32 *)&pEm->Routine_0 = 0x01060000;
            }
        }
        if (pEm->anim.b[1] >= 12) {
            Null_pos_set(pEm, Kan, Seq, 0);
        } else {
            Foot_set(pEm, 0);
        }
        break;
    }
}

/* No checks: Em2a_where does not end. */
void Em2a_where_br(ENEMY_WORK *pEm) {

}

/* Routine 6, the player dead: walks (animation 1) at half speed, turning its back to the player. */
void Em2a_where(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s16 Dir = Direction_ck(G.Player.M.t.x, G.Player.M.t.z, pEm->M.t.x, pEm->M.t.z);

    if (pEm->Routine_2 == 0) {
        if (G.Cbuf_id != 0) {
            Mot_play_sp(pEm, 1, 3, 0);
        }
        Goto01(pEm, Dir, 8);
    }
}

/* No checks: Em2a_critical ends the routine itself. */
void Em2a_critical_br(ENEMY_WORK *pEm) {

}

/* Holds the player against this object for 7 frames, then waits 15 and moves on (step 0x01020000). */
void Em2a_critical(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    SVECTOR Svec = { 2000, 0, 0 };
    Vec3i pos;

    Rot_vector(pEm->Cdir.y, &Svec, &Svec);
    pos.x = pEm->M.t.x + Svec.x;
    pos.z = pEm->M.t.z + Svec.z;
    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        G.Player.Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (++pEm->Timer0 == 7) {
            pEm->Timer0 = 0;
            pEm->Routine_2++;
        }
        if (pEm->Timer1 == 0) {
            pEm->Timer1 = Approach(&G.Player.M.t, &pos, 0x190);
        }
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 0x100);
        Goto00((ENEMY_WORK *)&G.Player, pEm->M.t.x, pEm->M.t.z, 0x100);
        pEm->anim.b[1] = 0;
        Mot_play(pEm, 2, 15, 0);
        break;
    case 2:
        if (++pEm->Timer0 == 15) {
            *(s32 *)&pEm->Routine_0 = 0x01020000;
        }
        pEm->anim.b[1] = 0;
        Mot_play(pEm, 2, 15, 0);
        break;
    }
}

/* No checks: Em2a_opening ends the routine itself. */
void Em2a_opening_br(ENEMY_WORK *pEm) {

}

/* Routine 8, where it starts, led by the script through Sce_free0: at 1 its glow goes on and animation 10 plays to
   frame 16, at 2 the rest of it, then 6 frames later the same in reverse; at 3 it walks (routine 1). */
void Em2a_opening(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    s32 cue;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.b[1] = 0;
        pEm->Type |= EM_TYPE_NO_TARGET;
        Mot_play_sp(pEm, 10, 0, 0);
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        cue = pEm->Sce_free0;
        if (cue == 1) {
            pEm->anim.b[1] = cue;
            pEm->Free.em2b.glow_on = cue;
            pEm->Type &= ~EM_TYPE_NO_TARGET;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->anim.b[0] = 10;
        if (pEm->anim.b[1] < 0x10) {
            Mot_play_sp(pEm, 10, 0, 0);
        } else if (pEm->Sce_free0 == 2) {
            pEm->Routine_2++;
        }
        break;
    case 3:
        pEm->anim.b[0] = 10;
        pEm->Routine_2 += Mot_play_sp(pEm, 10, 0, 0);
        if (pEm->Sce_free0 == 3) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    case 4:
        if (++pEm->Timer0 >= 6) {
            pEm->Routine_2++;
        }
        if (pEm->Sce_free0 == 3) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    case 5:
        Mot_play(pEm, 10, 3, 1);
        if (pEm->Sce_free0 == 3) {
            *(s32 *)&pEm->Routine_0 = 0x01010000;
        }
        break;
    }
}

/* Raises the weapon's effect (by Dm_wep) and picks the damage reaction (Damage_no). */
void Em2b_damage_ck(ENEMY_WORK *pEm) {
    static u32 Buf0;
    static u32 Buf1;
    static u32 Buf2;
    static u32 Buf3;
    u32 Rnd_adv = 0;

    pEm->Free.em2b.Escape_cnt = 0;
    pEm->Free.em2b.Dm_eff_rtn = 0;
    switch ((s8) pEm->Free.em2b.Dm_wep) {
    case ITEM_KNIFE:
        break;
    case ITEM_HAND_GUN_VP70:
    case ITEM_HAND_GUN_BROWNING:
    case ITEM_C_HAND_GUN:
        Dm_eff_blood_em2b(pEm, 1, 0, 6, 0x2000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        Rnd_adv = 1;
        break;
    case ITEM_BOW_GUN:
        Rnd_adv = 1;
        break;
    case ITEM_SHOTGUN:
        Dm_eff_blood_em2b(pEm, 4, 0, 6, 0x2400, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        Dm_eff_blood_em2b(pEm, 2, 0, 6, 0x2300, DM_BLOOD_BY_SIDE);
        Rnd_adv = 2;
        break;
    case ITEM_C_SHOTGUN:
        Dm_eff_blood_em2b(pEm, 4, 0, 6, 0x2600, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        Dm_eff_blood_em2b(pEm, 4, 0, 6, 0x2500, DM_BLOOD_BY_SIDE);
        Rnd_adv = 2;
        break;
    case ITEM_G_LAUNCHER_GRENADE:
        Dm_eff_blood_em2b(pEm, 3, 4, 6, 0x1100, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE | DM_BLOOD_ON_PART);
        Rnd_adv = 2;
        break;
    case ITEM_G_LAUNCHER_FLAME:
        Dm_eff_blood_em2b(pEm, 5, 4, 6, 0x1100, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE | DM_BLOOD_ON_PART);
        Rnd_adv = 1;
        /* fallthrough */
    case ITEM_FLAMETHROWER:
        pEm->Damage_no = 0;
        break;
    case ITEM_G_LAUNCHER_ACID:
        Dm_eff_blood_em2b(pEm, 3, 4, 9, 0x1100, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE | DM_BLOOD_ON_PART);
        Rnd_adv = 2;
        break;
    case ITEM_MAGNUM:
    case ITEM_C_MAGNUM:
    case ITEM_COLT_SAA:
        Dm_eff_blood_em2b(pEm, 1, 0, 6, 0x2000, DM_BLOOD_BY_DAMAGE | DM_BLOOD_BY_SIDE);
        break;
    case ITEM_SPARK_SHOT:
        Dm_eff_spark_em2b(pEm);
        Rnd_adv = 2;
        break;
    case ITEM_S_MACHINE_GUN:
        Dm_eff_0f_em2b(pEm);
        Rnd_adv = 1;
        break;
    case ITEM_R_LAUNCHER:
        break;
    case ITEM_GATLING_GUN:
        Dm_eff_0f_em2b(pEm);
        break;
    case ITEM_MACHINE_GUN:
        break;
    }
    if (pEm->Free.em2b.Attribute & EM2B_ATTR_NO_FLINCH) {
        pEm->Damage_no = 0;
        return;
    }
    switch (Rnd_adv) {
    case 0:
        if (S_rnd_em2b(4, &Buf0, &Buf1) == 0) {
            pEm->Damage_no = 0;
        } else if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
            pEm->Damage_no = 2;
        } else {
            pEm->Damage_no = 1;
        }
        break;
    case 1:
        pEm->Damage_no = 0;
        break;
    case 2:
        if (S_rnd_em2b(3, &Buf2, &Buf3) == 0) {
            pEm->Damage_no = 0;
        } else if (pEm->Damage_flg & DAMAGE_FLG_BEHIND) {
            pEm->Damage_no = Rnd_adv;
        } else {
            pEm->Damage_no = 1;
        }
        break;
    default:
        pEm->Damage_no = 0;
        break;
    }
}

void Em2b_Damage(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    if (pEm->Routine_1 != 0xFF) {
        pEm->Free.em2b.Dm_wep = pEm->Routine_1;
        pEm->Routine_1 = 0xFF;
        Em2b_damage_ck(pEm);
    }
    Em2b_damage[pEm->Damage_no](pEm, Kan, Seq);
}

void Em2b_dm_no(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    *(s32 *)&pEm->Routine_0 = pEm->Tmp_routine;
    if (pEm->Routine_0 == 1) {
        Em2b_mv[pEm->Routine_1](pEm, Kan, Seq);
    } else {
        *(s32 *)&pEm->Routine_0 = 0x01010000;
    }
}

void Em2b_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = Rnd() & 1;
    case 1:
        pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 6, 3, 0);
        Goto00(pEm, G.Player.M.t.x, G.Player.M.t.z, 8);
        break;
    case 2:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

void Em2b_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 += Mot_play_sp(pEm, 5, 0xF, 0);
        break;
    case 1:
        *(s32 *)&pEm->Routine_0 = 0x01010000;
        break;
    }
}

void Em2b_Die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2b_die(pEm, Kan, Seq);
}

/* The death scene: saves the position, heading and camera cut, runs its steps through cuts 11, 8, 9
   and 10, then puts them back. */
void Em2b_dead(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = G.Player.pSin_parts_ptr;
    PARTS_W *pEm_Parts = pEm->pSin_parts_ptr;
    SVECTOR Rstart;
    s16 x;
    s16 z;
    s16 px;
    s16 pz;

    switch (pEm->Routine_2) {
    case 0:
        x = pEm->M.t.x;
        z = pEm->M.t.z;
        pEm->M.t.x = -0x38D3;
        pEm->M.t.z = -0x392C;
        pEm->Cdir.y = 0x598;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->anim.w = 0x050A0000;
        pEm->Be_flg |= EM_BE_THROUGH_CHARACTERS | EM_BE_THROUGH_WALLS;
        pEm->Free.em2b.Bak_x = x;
        pEm->Free.em2b.Bak_z = z;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Free.em2b.Attribute |= EM2B_ATTR_CHEST_STILL;
        Joint_move(pEm, Kan, Seq, 0x1000);
        px = G.Player.M.t.x;
        pz = G.Player.M.t.z;
        G.Player.M.t.x = -0x4A51;
        G.Player.M.t.y = 200;
        G.Player.M.t.z = -0x517D;
        G.Stop_flg |= STOP_PLAYER;
        G.Stop_flg |= STOP_CONTROLS;
        G.Status_flg |= STATUS_SCENE;
        Bak_pos_x = px;
        Bak_pos_z = pz;
        Bak_dir_y = G.Player.Cdir.y;
        G.Player.Cdir.y = 0x1151;
        Bak_cut_no = G.Cut_no;
        G.Status_flg |= STATUS_SCENE | STATUS_CUT_LOCKED;
        Cut_change(11);
        Main.bg_changed = 1;
        pEm->Sce_free1 = 1;
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        if (pEm->Timer1 != 0) {
            G.Key |= KEY_AIM;
        } else {
            G.Key |= KEY_FIRE | KEY_AIM;
            pEm->Timer2 = 1;
        }
        if (pEm->Timer2 == 8) {
            Esp_kill(2, 13, 0);
        }
        if (pEm->Timer2 > 0) {
            pEm->Timer2++;
        }
        if (pEm->Sce_free1 == 2) {
            pEm->Timer1 = 1;
            G.Stop_flg &= ~STOP_PLAYER;
        }
        if (pEm->Sce_free1 != 3) {
            break;
        }
        G.Stop_flg |= STOP_PLAYER;
        Cut_change(8);
        Main.bg_changed = 1;
        G.Player.Be_flg |= EM_BE_NO_SHADOW | EM_BE_HIDDEN;
        Pl_launcher_set(pEm, 10000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 2:
        Rstart.x = 600;
        Rstart.z = 400;
        Rstart.y = 0;
        if (pEm->Timer0 == 1) {
            Esp_call2(0x020D1000, 0x80, &pParts[11].Workm, &Rstart);
            Snd_se_stad(0x01000001, &G.Player.M.t);
        }
        if (pEm->Timer0 == 15) {
            G.Stop_flg |= STOP_EFFECTS;
        }
        if (++pEm->Timer0 == 40) {
            pEm->Routine_2++;
        }
        break;
    case 3:
        G.Stop_flg &= ~STOP_EFFECTS;
        Esp_kill(3, 10, 0);
        Esp_kill2(0x80);
        Cut_change(9);
        Main.bg_changed = 1;
        Pl_launcher_set(pEm, 5000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 4:
        Rstart.x = 600;
        Rstart.z = 400;
        Rstart.y = 0;
        if (pEm->Timer0 == 1) {
            Esp_call2(0x020D1000, 0x81, &pParts[11].Workm, &Rstart);
            Snd_se_stad(0x01000001, &G.Player.M.t);
        }
        if (pEm->Timer0 == 7) {
            G.Stop_flg |= STOP_EFFECTS;
        }
        if (++pEm->Timer0 == 32) {
            pEm->Routine_2++;
        }
        break;
    case 5:
        G.Stop_flg &= ~STOP_EFFECTS;
        Esp_kill(3, 10, 0);
        Esp_kill2(0x81);
        Cut_change(10);
        Main.bg_changed = 1;
        Pl_launcher_set(pEm, 3000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 6:
        Rstart.x = 600;
        Rstart.z = 400;
        Rstart.y = 0;
        if (pEm->Timer0 == 1) {
            Esp_call2(0x270A1000, 0x82, &pParts[11].Workm, &Rstart);
            Snd_se_stad(0x01000001, &G.Player.M.t);
        }
        if (++pEm->Timer0 == 10) {
            pEm->Routine_2++;
            Esp_kill2(0x82);
            rumble_add_motor0(6, 3);
            rumble_add_motor1_ramp(60, 0xFA, 0, 0);
        }
        break;
    case 7:
        Esp_kill2(0x82);
        Main.vsync_wait = 5;
        G.Status_flg |= STATUS_QUAKE_BIG;
        pEm->Be_flg |= EM_BE_NO_SHADOW;
        Rstart.x = pEm->M.t.x;
        Rstart.y = -1800;
        Rstart.z = pEm->M.t.z;
        Esp_call(0x031F5000, 0, &gIdentityMatrix, &Rstart);
        Snd_se_stad(0x010A0001, &pEm->M.t);
        Snd_se_stad(0x020F0001, &pEm->M.t);
        Esp_kill2(0x90);
        Esp_kill2(0x91);
        Esp_kill2(0x92);
        Esp_kill2(0x93);
        Esp_kill2(0x94);
        Esp_kill2(0x95);
        Esp_kill2(0x96);
        Esp_kill2(0x97);
        Esp_kill2(0x98);
        Esp_kill2(0x99);
        Esp_kill2(0x9A);
        Esp_kill2(0x9B);
        Esp_kill2(0x9C);
        Esp_kill2(0x9D);
        Esp_kill2(0x9E);
        Xa_play(0, 3);
        G.Status_flg |= STATUS_VOICE;
        Em2b_parts_fly_init(pEm);
        Em_explosion_set_em2b(pEm, 0);
        Em_explosion_set_em2b(pEm, 3);
        Em_explosion_set_em2b(pEm, 5);
        Em_explosion_set_em2b(pEm, 7);
        Em_explosion_set_em2b(pEm, 13);
        Em_explosion_set_em2b(pEm, 20);
        pEm->Timer0 = 0;
        pEm->Type |= EM_TYPE_NO_TARGET;
        pEm->Routine_2++;
        /* fallthrough */
    case 8:
        Em2b_parts_fly_move(pEm);
        if (pEm->Timer0++ < 14) {
            Rstart.x = pEm->M.t.x + (s8) Rnd() * 20;
            Rstart.y = (s8) Rnd() * 20 - 2500;
            Rstart.z = pEm->M.t.z + (s8) Rnd() * 20;
            Esp_call(0x031F5000, 0, &gIdentityMatrix, &Rstart);
        }
        if (pEm->Timer0 == 16) {
            G.Status_flg &= ~STATUS_QUAKE_BIG;
            pEm_Parts[0].Be_flg = 0;
            pEm_Parts[3].Be_flg = 0;
            pEm_Parts[5].Be_flg = 0;
            pEm_Parts[7].Be_flg = 0;
            pEm_Parts[13].Be_flg = 0;
            pEm_Parts[20].Be_flg = 0;
            Em2b_parts_smoke(pEm);
        }
        if (!(G.Status_flg & STATUS_VOICE)) {
            Em_dead_flg_on(pEm);
            G.Player.M.t.y = 0;
            G.Player.M.t.x = Bak_pos_x;
            G.Player.M.t.z = Bak_pos_z;
            G.Player.Cdir.y = Bak_dir_y;
            pEm->Free.em2b.glow_on = 0;
            pEm->Routine_2++;
        }
        break;
    case 9:
        if (pEm->Sce_free1 == 4) {
            Main.vsync_wait = 2;
            Em2b_parts_fly_end(pEm, pEm->Free.em2b.Bak_x, pEm->Free.em2b.Bak_z);
            pEm->M.t.x = pEm->Free.em2b.Bak_x;
            pEm->M.t.z = pEm->Free.em2b.Bak_z;
            Cut_change(Bak_cut_no);
            Main.bg_changed = 1;
            G.Stop_flg &= ~STOP_PLAYER;
            G.Stop_flg &= ~STOP_CONTROLS;
            G.Player.Be_flg &= ~(EM_BE_NO_SHADOW | EM_BE_HIDDEN);
            pEm->Routine_2++;
        }
        break;
    }
}

/* The player's routine while held (G.pPldamage_Em): the entry for Routine_1. */
void Em22b_Pldm(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    Em2b_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

/* The player's death at its hands (Em2a_att_t2): animation 0 of pSub1's table, moved by it with the heading turned
   half round, bleeding until frame 0x50; it stays on frame 0x6C. */
void Em2b_pl_die(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    PARTS_W *pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;

    Svec.y = -300;
    Svec.z = 0;
    switch (pEm->Routine_2) {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        Svec.x = 250;
        Esp_call(0x62300, 0, &pParts->Workm, &Svec);
        Esp_call(0x62300, 0, &pParts->Workm, &Svec);
        Svec.x = 250;
        Esp_call(0x62300, 0x800, &pParts->Workm, &Svec);
        Esp_call(0x62300, 0x800, &pParts->Workm, &Svec);
        pEm->Routine_2++;
        /* fallthrough */
    case 1:
        pEm->anim.w = 0;
        Joint_move(pEm, Kan, Seq, 0x1000);
        pEm->Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        pEm->Cdir.y -= 0x800;
        pEm->Routine_2++;
        break;
    case 2:
        Joint_move(pEm, Kan, Seq, 0x1000);
        if (pEm->anim.b[1] == 0x6C) {
            pEm->Routine_2++;
        }
        if (++pEm->Timer1 == 2) {
            if (pEm->Timer0 == 0) {
                Svec.x = -250;
            } else {
                Svec.x = 250;
            }
            pEm->Timer1 = 0;
            pEm->Timer0 ^= 1;
        }
        if (pEm->anim.b[1] < 0x50) {
            /* sic: Svec.x is set only every other frame */
            Esp_call(0x32000, 0, &pParts->Workm, &Svec);
            Esp_call(0x62000, 0, &pParts->Workm, &Svec);
        }
        pEm->Cdir.y += 0x800;
        Null_pos_set(pEm, Kan, Seq, 0);
        pEm->Cdir.y -= 0x800;
        break;
    }
}

/* The player thrown along pEnemy_ptr's heading (x speed 700, slowing); a wall leads to steps 5 to 11,
   the fall and getting up. */
void Em2b_pl_dm_f(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    ENEMY_WORK *pEnemy = pEm->pEnemy_ptr;
    u32 Tmp;
    s16 Dir = pEnemy->Cdir.y;
    s32 drop;
    SVECTOR Svec;

    switch (pEm->Routine_2) {
    case 0:
        pEm->anim.w = 0x03000300;
        Snd_se_stad(0x04010001, &pEm->M.t);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 5;
        pEm->Spd.v.x = 700;
        pEm->Timer2 = 1;
        pEm->Timer1 = 0;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        /* fallthrough */
    case 1:
        Add_spdXZ(pEm, Dir);
        if (pEm->Timer1 == 0) {
            pEm->Timer1 = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
            if (pEm->Timer1 == 0) {
                pEm->Timer1 = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
            }
        }
        if (--pEm->Timer0 == 0) {
            pEm->Routine_2++;
        }
        pEm->Spd.v.x -= 100;
        if (pEm->Sca_info.w & SCA_HIT_WALL) {
            pEm->Routine_2 = 5;
            pEm->Timer2 = 0;
        }
        break;
    case 2:
        pEm->anim.w = 0x04000300;
        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        Snd_se_stad(0x022A0001, &pEm->M.t);
        pEm->Routine_2 = 3;
        /* fallthrough */
    case 3:
        Add_spdXZ(pEm, Dir);
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        pEm->Routine_2 += Tmp;
        Svec.z = 0;
        Svec.x = 0;
        Svec.y = 100;
        pEm->Timer0++;
        if (pEm->Timer0 > 5 && pEm->Timer0 < 14) {
            Set_esp_w_em2b(pEm, 4, 0x55, 0x448, 0, 4, &Svec);
            Set_esp_w_em2b(pEm, 4, 0x55, 0x448, 0, 7, &Svec);
        }
        pEm->Spd.v.x -= 10;
        if (pEm->Spd.v.x < 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 4:
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        break;
    case 5:
        pEm->anim.w = 0x01000300;
        pEm->Routine_2++;
        Snd_se_stad(0x04020001, &pEm->M.t);
        Snd_se_stad(0x02290001, &pEm->M.t);
        /* fallthrough */
    case 6:
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (Tmp != 0) {
            pEm->Routine_2++;
        }
        break;
    case 7:
        pEm->anim.w = 0x05000300;
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 8:
        Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400 | LATE_BACKWARD);
        drop = Gacha_ch() * 5 + 1;
        pEm->Timer0 -= drop;
        if (pEm->Timer0 < 0) {
            pEm->Routine_2 = 9;
        }
        break;
    case 9:
        pEm->anim.w = 0x02000300;
        pEm->Damage_cnt = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 10:
        if (Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400) != 0) {
            pEm->Routine_2 = 11;
            pEm->anim.w = 0x06000300;
        }
        break;
    case 11:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) == 0) {
            if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) == 0) {
                break;
            }
        }
        pEm->Routine_2 = 4;
        break;
    }
    if (pEm->Timer2 != 0) {
        Goto00(pEm, pEnemy->M.t.x, pEnemy->M.t.z, 0x20);
    }
}

/* The player pushed along pEnemy_ptr's heading (x speed 300, slowing). */
void Em2b_pl_dm_b(ENEMY_WORK *pEm, u32 Kan, u32 Seq) {
    u32 Tmp;
    s16 Dir = pEm->pEnemy_ptr->Cdir.y;

    switch (pEm->Routine_2) {
    case 0:
        Snd_se_stad(0x04020001, &pEm->M.t);
        pEm->Routine_2 = 1;
        pEm->anim.w = 0x06000300;
        pEm->Timer1 = 10;
        pEm->Spd.v.x = 300;
        pEm->Timer2 = 1;
        pEm->Spd.v.z = 0;
        pEm->Damage_cnt |= DAMAGE_NO_HIT;
        pEm->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        /* fallthrough */
    case 1:
        Add_spdXZ(pEm, Dir);
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (--pEm->Timer1 > 0) {
            pEm->Spd.v.x -= 15;
        } else {
            pEm->Spd.v.x -= 25;
        }
        if (pEm->Spd.v.x < 0) {
            pEm->Spd.v.x = 0;
        }
        break;
    case 2:
        pEm->anim.w = 0x02000300;
        pEm->Timer2 = 0;
        pEm->Damage_cnt = 0;
        pEm->Routine_2++;
        /* fallthrough */
    case 3:
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, 0x400);
        if (Tmp != 0) {
            pEm->anim.w = 0x06000300;
            pEm->Routine_2++;
        }
        break;
    case 4:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) == 0) {
            if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0x400 | LATE_BACKWARD) == 0) {
                break;
            }
        }
        *(s32 *)&pEm->Routine_0 = 0x01000000;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_AHEAD_Y | NECK_AHEAD_Z);
        break;
    }
    if (pEm->Timer2 != 0) {
        Goto01(pEm, Dir, 0x20);
    }
}

void Em2b_Scenario(void) {

}
