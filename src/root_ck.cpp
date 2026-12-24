#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "enemy.h"
#include "gmath.h"

void kara_rootck2(u8 hontai_area, u8 target_area, s16 target_x, s16 target_z);

/* Sets Dest_x, Dest_z to the next point on the way to Dest, or in Mode 1 to the middle of area Dest_area, by the
   room's areas; it looks for the path every seventh call. Returns 0 with an end in no area, 1 when set, else 2. */
u8 Root_ck(ENEMY_WORK *pEm, Vec3i *Dest, u8 Dest_area, u8 Mode) {
    u32 P_area_no;
    u32 T_area_no;
    s32 T_x;
    s32 T_z;

    if (!(pEm->Root_ck_cnt & ROOT_CK_COUNT_MASK)) {
        pEm->Root_ck_cnt |= 7;
    }
    pEm->Root_ck_cnt--;
    if (!(pEm->Root_ck_cnt & ROOT_CK_OFF)) {
        pEm->Status_flg &= ~EM_ST_SEES_PLAYER;
        if (Sca_ck_line(&pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t,
                        &G.Player.pSin_parts_ptr[G.Player.Neck_no].Workm.t, SCA_ID_STOPS_EFFECTS, 1) == 0) {
            pEm->Status_flg |= EM_ST_SEES_PLAYER;
        }
    }
    if (pEm->Type & EM_TYPE_GOES_STRAIGHT) {
        pEm->Dest_x = Dest->x;
        pEm->Dest_z = Dest->z;
        return 2;
    }
    if (!(pEm->Type & EM_TYPE_NO_TARGET) && !(pEm->Root_ck_cnt & ROOT_CK_OFF)) {
        P_area_no = (u8) Guide_check(pEm->M.t.x, pEm->M.t.z);
        if (Dest != NULL) {
            T_x = Dest->x;
            T_z = Dest->z;
        }
        T_area_no = (u8) Guide_check(T_x, T_z);
        if ((P_area_no == 0xFF || T_area_no == 0xFF) && !Mode) {
            return 0;
        }
        if (Mode) {
            RoomArea *a;

            T_area_no = Dest_area;
            a = ROOM_AREA(G.pRoom->pBlock, T_area_no);
            T_x = ((s16)a->x0 + (s16)a->x1) >> 1;
            T_z = ((s16)a->z0 + (s16)a->z1) >> 1;
        }
        if (P_area_no == T_area_no) {
            pEm->Dest_x = T_x;
            pEm->Dest_z = T_z;
            return 1;
        }
        if (G.pEm->Root_ck_cnt == 0) {
            kara_rootck2(P_area_no, T_area_no, T_x, T_z);
            return 1;
        }
    }
    return 2;
}

u8 Rnd_area(void) {
    u32 atari_ctr = G.pRoom->pBlock[0];

    if (atari_ctr == 0) {
        return 0xFF;
    }
    return Rnd() % atari_ctr;
}

/* The last area of the room's pBlock list holding (target_x, target_z): its index, else 0xFF. An
   empty list isn't tested for. Callers take the low byte. */
u16 Guide_check(s16 target_x, s16 target_z) {
    u16 atari_ctr = G.pRoom->pBlock[0];
    RoomArea *atari_ptr = ROOM_AREA(G.pRoom->pBlock, atari_ctr);

    do {
        u16 atari_size;

        atari_ptr--;
        atari_ctr--;
        atari_size = atari_ptr->x1 - atari_ptr->x0;
        if ((u16)(target_x - atari_ptr->x0) < atari_size) {
            atari_size = atari_ptr->z1 - atari_ptr->z0;
            if ((u16)(target_z - atari_ptr->z0) < atari_size) {
                return atari_ctr;
            }
        }
    } while (atari_ctr != 0);
    return 0xFF;
}

typedef struct GuidePoint {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 z;
} GuidePoint;

typedef struct GuideRect {
    /* 0x0 */ s16 x0;
    /* 0x2 */ s16 z0;
    /* 0x4 */ s16 x1;
    /* 0x6 */ s16 z1;
} GuideRect;

/* The rectangle two touching areas share (Min_x, Min_z to Max_x, Max_z), its middle (mx, mz) and in flg 0 if it
   runs along x, 1 along z. */
#define GUIDE_PORTAL(from, to, clear)                                                               \
    {                                                                                               \
        s32 az1;                                                                                    \
        s32 bz0;                                                                                    \
        s32 az0;                                                                                    \
        s32 bz1;                                                                                    \
        u32 uz1;                                                                                    \
        s32 gap;                                                                                    \
        u32 uz0;                                                                                    \
                                                                                                    \
        a = ROOM_AREA(pBlock, from);                                                                \
        b = ROOM_AREA(pBlock, to);                                                                  \
        clear;                                                                                      \
        uz0 = a->z0;                                                                                \
        uz1 = a->z1;                                                                                \
        az1 = (s16) a->z1;                                                                          \
        bz0 = (s16) b->z0;                                                                          \
        gap = az1 - bz0;                                                                            \
        az0 = (s16) a->z0;                                                                          \
        bz1 = (s16) b->z1;                                                                          \
        if (az0 == bz1 || gap == 0) {                                                               \
            s32 t;                                                                                  \
                                                                                                    \
            mz = uz0;                                                                               \
            if (gap == 0) {                                                                         \
                mz = uz1;                                                                           \
            }                                                                                       \
            Max_z = (s16) mz;                                                                       \
            Min_x = (s16) a->x0;                                                                    \
            t = (s16) b->x0;                                                                        \
            Min_z = Max_z;                                                                          \
            if (Min_x < t) {                                                                        \
                Min_x = t;                                                                          \
            }                                                                                       \
            Max_x = (s16) a->x1;                                                                    \
            t = (s16) b->x1;                                                                        \
            if (t < Max_x) {                                                                        \
                Max_x = t;                                                                          \
            }                                                                                       \
            mx = (u32) (Min_x + Max_x) >> 1;                                                        \
            flg = 0;                                                                                \
        } else {                                                                                    \
            u32 ux = b->x0;                                                                         \
                                                                                                    \
            mx = a->x0;                                                                             \
            if ((s16) a->x1 == (s16) b->x0) {                                                       \
                mx = ux;                                                                            \
            }                                                                                       \
            Max_x = (s16) mx;                                                                       \
            Min_x = Max_x;                                                                          \
            Min_z = az0;                                                                            \
            if (Min_z < bz0) {                                                                      \
                Min_z = bz0;                                                                        \
            }                                                                                       \
            Max_z = az1;                                                                            \
            if (bz1 < Max_z) {                                                                      \
                Max_z = bz1;                                                                        \
            }                                                                                       \
            mz = (u32) (Min_z + Max_z) >> 1;                                                        \
            flg = 1;                                                                                \
        }                                                                                           \
    }

/* Searches the areas' links from hontai_area to target_area, depth first, for the path shortest through the
   middles of the shared edges, then to (target_x, target_z), and aims G.pEm at its first step. When the second step
   is seen between the two ends of the first shared edge, it aims straight at the second. */
void kara_rootck2(u8 hontai_area, u8 target_area, s16 target_x, s16 target_z) {
    u16 tnari_st[16];
    u16 tuuka_st[16];
    u16 ll_st[16];
    GuidePoint poxz_st[18];
    u8 root[16];
    Vec3i Tv;
    Vec3i Tv0;
    Vec3i Tv1;
    s8 Sflg[16];
    GuideRect MinMax[16];
    u16 *pBlock = G.pRoom->pBlock;
    u16 target_bit = 1 << target_area;
    u16 *tnari_pt = tnari_st;
    u16 *tuuka_pt = tuuka_st;
    u16 *ll_pt = ll_st;
    GuidePoint *poxz_pt = poxz_st;
    GuideRect *pMM = MinMax;
    s8 *pSf = Sflg;
    u16 links = ROOM_AREA(pBlock, hontai_area)->links;
    u8 area_no = hontai_area;
    s32 D6 = 0x7FFFFFFF; /* the shortest so far */
    u8 deep = 0;
    s32 step = 800;
    u8 CkSf;
    s32 dest_x;
    s32 dest_z;
    s32 next_x;
    s32 next_z;
    ENEMY_WORK *pEm = G.pEm;
    s32 Em_r_z; /* the first edge's ends are drawn in by (Em_r_x, Em_r_z) */
    s32 Em_r_x; /* first the way to the first step */
    s32 Ck;
    u32 mx;
    u32 mz;
    s32 Min_z;
    s32 Min_x;
    s32 Max_x;
    s32 Max_z;
    u8 flg;
    s32 D7; /* a whole path's length, or the area left */
    RoomArea *a;
    RoomArea *b;
    s16 D0;
    s16 D1;

    D0 = pEm->M.t.x;
    D1 = pEm->M.t.z;
    tuuka_st[0] = 1 << hontai_area;
    ll_st[0] = 0;
    poxz_pt->x = D0;
    poxz_pt->z = D1;
    root[0] = hontai_area;
    tnari_st[0] = links;

    while (tnari_st[0] != 0 || tnari_pt != tnari_st) {
        if (*tnari_pt == 0) {
            tuuka_pt--;
            tnari_pt--;
            ll_pt--;
            poxz_pt--;
            deep--;
            pMM--;
            area_no = root[deep];
            pSf--;
        } else if (target_bit & *tnari_pt) {
            s32 dx;
            s32 dz;
            s32 legz;
            s32 leg;

            GUIDE_PORTAL(area_no, target_area, *tnari_pt &= ~target_bit);
            pMM[1].x0 = Min_x;
            pMM[1].z0 = Min_z;
            pMM[1].x1 = Max_x;
            pMM[1].z1 = Max_z;
            pSf[1] = flg;
            poxz_pt[1].x = mx;
            poxz_pt[1].z = mz;
            poxz_pt[2].x = target_x;
            poxz_pt[2].z = target_z;
            legz = (poxz_pt->z - (s16) mz) >> 3;
            leg = SquareRoot0(((poxz_pt->x - (s16) mx) >> 3) * ((poxz_pt->x - (s16) mx) >> 3) + legz * legz);
            dx = (target_x - (s16) mx) >> 3;
            dz = (target_z - (s16) mz) >> 3;
            D7 = *ll_pt + leg + SquareRoot0(dx * dx + dz * dz);
            root[deep + 1] = target_area;
            if (D7 < D6) {
                area_no = root[1];
                dest_x = poxz_st[1].x;
                dest_z = poxz_st[1].z;
                CkSf = Sflg[1];
                D6 = D7;
                Tv0.x = MinMax[1].x0;
                Tv0.z = MinMax[1].z0;
                Tv1.x = MinMax[1].x1;
                Tv1.z = MinMax[1].z1;
                next_x = poxz_st[2].x;
                next_z = poxz_st[2].z;
            }
        } else {
            s32 dx;
            s32 dz;

            D7 = area_no;
            for (area_no = 0; !((*tnari_pt >> area_no) & 1); area_no++) {
            }
            ll_pt++;
            poxz_pt++;
            pMM++;
            pSf++;
            GUIDE_PORTAL(D7, area_no, *tnari_pt &= ~(1 << area_no));
            pMM->x0 = Min_x;
            pMM->z0 = Min_z;
            pMM->x1 = Max_x;
            pMM->z1 = Max_z;
            *pSf = flg;
            dx = abs_s32(poxz_pt[-1].x - (s16) mx);
            dz = abs_s32(poxz_pt[-1].z - (s16) mz);
            deep++;
            tnari_pt++;
            tuuka_pt++;
            *ll_pt = ll_pt[-1] + dx + dz;
            poxz_pt->x = mx;
            poxz_pt->z = mz;
            root[deep] = area_no;
            *tuuka_pt = tuuka_pt[-1] | (1 << area_no);
            *tnari_pt = ROOM_AREA(pBlock, area_no)->links & ~*tuuka_pt;
        }
    }
    if (CkSf == 0) {
        Em_r_x = dest_z - pEm->M.t.z;
        if (Em_r_x != 0) {
            Ck = ((dest_x - pEm->M.t.x) << 12) / Em_r_x;
        } else {
            Ck = 0x7FFFFFFF;
        }
        if (Ck < 0) {
            Ck = -Ck;
        }
        if (Ck > 10000) {
            dest_z -= step;
            if (Em_r_x < 0) {
                dest_z += step * 2;
            }
        }
        Em_r_x = step;
        Em_r_z = 0;
    } else {
        Em_r_x = dest_x - pEm->M.t.x;
        if (Em_r_x != 0) {
            Ck = ((dest_z - pEm->M.t.z) << 12) / Em_r_x;
        } else {
            Ck = 0x7FFFFFFF;
        }
        if (Ck < 0) {
            Ck = -Ck;
        }
        if (Ck > 10000) {
            dest_x -= step;
            if (Em_r_x < 0) {
                dest_x += step * 2;
            }
        }
        Em_r_x = 0;
        Em_r_z = step;
    }
    Tv.x = next_x - pEm->M.t.x;
    Tv.y = 0;
    Tv.z = next_z - pEm->M.t.z;
    Tv0.x -= pEm->M.t.x - Em_r_x;
    Tv0.y = 0;
    Tv0.z -= pEm->M.t.z - Em_r_z;
    Tv1.x -= pEm->M.t.x + Em_r_x;
    Tv1.y = 0;
    Tv1.z -= pEm->M.t.z + Em_r_z;
    OuterProduct0(&Tv0, &Tv, &Tv0);
    OuterProduct0(&Tv1, &Tv, &Tv1);
    if ((Tv0.y & 0x80000000) != (Tv1.y & 0x80000000)) {
        dest_x = next_x;
        dest_z = next_z;
    }
    pEm->Dest_x = dest_x;
    pEm->Dest_z = dest_z;
}
