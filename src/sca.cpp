#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "gmath.h"
#include "player.h"
#include "room.h"

s32 Sca_hit_box(ENEMY_WORK *pEm, s32 R, SCA_DATA *pScd);
s32 Sca_hosei_box(ENEMY_WORK *pEm, s16 *pOld, s32 X, s32 Z);
s32 Sca_hit_circle(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);

static SCA_DATA gScaCapsuleEndCircle;

typedef s32 (*WallHit)(ENEMY_WORK *obj, s32 r, SCA_DATA *w);

s32 Sca_hit_naname_a(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_naname_b(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_naname_c(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_naname_d(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_hishi(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_koban_x(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_koban_z(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_slope(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);
s32 Sca_hit_curve(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz);

#include "subpl_tbl.h"

WallHit Sca_rtn_tbl[] = {
    Sca_hit_box,
    Sca_hit_naname_a,
    Sca_hit_naname_b,
    Sca_hit_naname_c,
    Sca_hit_naname_d,
    Sca_hit_hishi,
    Sca_hit_circle,
    Sca_hit_koban_x,
    Sca_hit_koban_z,
    Sca_hit_box,
    Sca_hit_box,
    Sca_hit_slope,
    Sca_hit_box,
    Sca_hit_curve,
};

u8 Sca_no_ck_tbl[] = {
    0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
};

s32 Ceiling;
s32 Ground_in_flg;
s32 Ground_in_pos;
s32 Ceiling_in_pos;
SCA_DATA *pStairs;

/* The bit (1, 2, 4 or 8) of the quarter around (Sx, Sz) that (X, Z) is in; a wall's Type has its quarters' bits. */
s32 Sca_get_area(s32 X, s32 Z, s32 Sx, s32 Sz) {
    return (1 << ((u32) (X - Sx) >> 0x1F)) << (((u32) (Z - Sz) >> 0x1E) & 2);
}

s32 Sca_ck_naname_a(Vec3i *pPos, s32 R, SCA_DATA *pT_xz);
s32 Sca_ck_naname_b(Vec3i *pPos, s32 R, SCA_DATA *pT_xz);
s32 Sca_ck_naname_c(Vec3i *pPos, s32 R, SCA_DATA *pT_xz);
s32 Sca_ck_naname_d(Vec3i *pPos, s32 R, SCA_DATA *pT_xz);
s32 Sca_ck_hishi(Vec3i *pPos, s32 R, SCA_DATA *pT_xz);
s32 Sca_ck_circle(Vec3i *pPos, s32 R, SCA_DATA *pT_xz);

/* Lists in pSca_hit_data the room's walls within R of pPos whose Id has a bit of Flg's low half and none of its high
   half, on a floor of Floor. An odd R is worked out again for each wall from pEm's own box and the angle to the wall.
   With a high half in Flg each wall's Sca_rtn_tbl function moves pEm; without one its kind adds to the result. */
s32 Sca_ck_hit(Vec3i *pPos, s32 R, u32 Floor, u32 Flg) {
    static s16 Hit_flg[2];
    static SCA_DATA **pSca_data;
    static s32 Old_x;
    static s32 Old_z;
    Global *pG = &G;
    SCA_DATA *pT_xz;
    SCA_DATA *pT_xz_end;
    s32 Att;
    s32 Pos_x;
    s32 Pos_z;
    ENEMY_WORK *pEm;
    s32 Area;
    s32 dx;
    s32 dz;
    s32 Dif;

    Pos_x = pPos->x;
    Pos_z = pPos->z;
    pSca_data = pG->pSca_hit_data;
    *pSca_data = NULL;
    pT_xz = pG->pRoom->pSca;
    pT_xz_end = pT_xz + ((SCA_HEAD *) pT_xz)->Num;
    pEm = pG->pEm;
    Att = Flg & 0xFFFF;
    Flg = Flg >> 16;
    Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
    Pos_x += R;
    Pos_z += R;
    Hit_flg[0] = 0;
    goto next;
top:
    if (!(pT_xz->Type & Area)) {
        goto next;
    }
    if (R & 1) {
        s16 sc_dirY;
        s32 ang;
        u16 rz;
        u16 rx;

        dz = pT_xz->Z + (pT_xz->D >> 1) - Pos_z;
        dx = pT_xz->X + (pT_xz->W >> 1) - Pos_x;
        ang = ratan2(dz, dx) - (u16) pEm->Cdir.y;
        sc_dirY = ang & 0xFFF;
        if ((ang & 0xC00) == 0xC00) {
            sc_dirY = 0x1000 - sc_dirY;
        } else if (ang & 0x800) {
            sc_dirY = sc_dirY - 0x800;
        } else if (ang & 0x400) {
            sc_dirY = 0x800 - sc_dirY;
        }
        rz = pEm->Atd[0].D;
        rx = pEm->Atd[0].W;
        if (rz < rx) {
            R = rz + (((rx - rz) * rcos(sc_dirY)) >> 12);
        } else {
            R = rx + (((rz - rx) * rsin(sc_dirY)) >> 12);
        }
        Pos_x = pPos->x + R;
        Pos_z = pPos->z + R;
    }
    if ((u32) (Pos_x - pT_xz->X) >= (pT_xz->W + R * 2)) {
        goto next;
    }
    if ((u32) (Pos_z - pT_xz->Z) >= (pT_xz->D + R * 2)) {
        goto next;
    }
    if (!(pT_xz->Id & Att) || (pT_xz->Id & Flg) || !(pT_xz->Floor & Floor)) {
        goto next;
    }
    *pSca_data = pT_xz;
    pSca_data++;
    *pSca_data = NULL;
    if (Flg != 0) {
        Old_x = pEm->Atd[0].X;
        Old_z = pEm->Atd[0].Z;
        if (Sca_rtn_tbl[pT_xz->Id & SCA_ID_KIND_MASK](pEm, R, pT_xz) != 0) {
            Dif = pEm->Atd[0].X - Old_x;
            Pos_x += Dif;
            dx = pEm->M.t.x; /* dx and dz a second time (Dif added straight on: 10 instructions differ) */
            pEm->M.t.x = dx + Dif;
            dz = (u16) pEm->Base_pos_x;
            pEm->Base_pos_x = dz + Dif;
            Dif = pEm->Atd[0].Z - Old_z;
            Pos_z += Dif;
            Hit_flg[0] |= SCA_HIT_WALL;
            pEm->M.t.z += Dif;
            pEm->Base_pos_z += Dif;
            if (Dif != 0) {
                pEm->Be_flg |= EM_BE_WALL_PUSHED_Z;
            }
        }
    } else {
        switch (pT_xz->Id & SCA_ID_KIND_MASK) {
        case SCA_ID_BOX:
        case SCA_ID_CAPSULE_X:
        case SCA_ID_CAPSULE_Z:
            Hit_flg[0] |= SCA_HIT_WALL;
            break;
        case SCA_ID_CORNER_A:
            Hit_flg[0] |= Sca_ck_naname_a((Vec3i *)pEm->Atd, R, pT_xz);
            break;
        case SCA_ID_CORNER_B:
            Hit_flg[0] |= Sca_ck_naname_b((Vec3i *)pEm->Atd, R, pT_xz);
            break;
        case SCA_ID_CORNER_C:
            Hit_flg[0] |= Sca_ck_naname_c((Vec3i *)pEm->Atd, R, pT_xz);
            break;
        case SCA_ID_CORNER_D:
            Hit_flg[0] |= Sca_ck_naname_d((Vec3i *)pEm->Atd, R, pT_xz);
            break;
        case SCA_ID_DIAMOND:
            Hit_flg[0] |= Sca_ck_hishi((Vec3i *)pEm->Atd, R, pT_xz);
            break;
        case SCA_ID_CIRCLE:
            Hit_flg[0] |= Sca_ck_circle((Vec3i *)pEm->Atd, R, pT_xz);
            break;
        case SCA_ID_CLIMB_UP:
            Hit_flg[0] |= SCA_HIT_WALL | SCA_HIT_CLIMB_UP;
            break;
        case SCA_ID_CLIMB_DOWN:
            Hit_flg[0] |= SCA_HIT_CLIMB_DOWN;
            break;
        case SCA_ID_SLOPE:
            Hit_flg[0] |= SCA_HIT_SLOPE;
            break;
        case SCA_ID_STAIRS:
            pStairs = pT_xz;
            Hit_flg[0] |= SCA_HIT_STAIRS;
            break;
        }
    }
    /* FAKE: never true (Att is 16 bits) and no code is left of it: a stand-in, the original's words are unknown.
       Two things need it (without it 18 instructions differ). The shared |= stays in case 1 only if the switch's end
       meets a test that the compiler folds late, and Area must be set a second time or its copy sinks below the store.
       pT_xz->Id & 0x10000 does the same. Att < 0, Att > 0xFFFF and tests of Flg: 52 to 59 differ; the loop's step
       written out here as well: 112; while, for and do loops: 51 to 226. */
    if (Att & 0x10000) {
        Area = 0;
    }
next:
    if (++pT_xz != pT_xz_end) {
        goto top;
    }
    return Hit_flg[0];
}

/* The room's walls with SCA_ID_STOPS_OBJECTS that pOm's box touches, those with a flag in Flg left out. With Flg set,
   each pushes pOm out (Sca_hit_box), but for SCA_ID_CLIMB_DOWN. The result has SCA_HIT_CLIMB_DOWN for one of that
   kind, SCA_HIT_WALL for any other. */
s32 Sca_ck_hit_om(ENEMY_WORK *pOm, u32 Att, u32 Flg) {
    static s16 Hit_flg;
    SCA_DATA *pT_xz;
    SCA_DATA *pT_xz_end;
    s32 Rx;
    s32 Rz;
    s32 Floor;
    s32 Area;
    s32 Pos_x;
    s32 Pos_z;
    s32 level;
    u16 Id;

    if (pOm->Be_flg & EM_BE_THROUGH_WALLS) {
        return 0;
    }
    Pos_x = pOm->M.t.x + pOm->Atd[0].Atw_x;
    Pos_z = pOm->M.t.z + pOm->Atd[0].Atw_z;
    pT_xz = G.pRoom->pSca;
    pT_xz_end = pT_xz + ((SCA_HEAD *) pT_xz)->Num;
    Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
    level = pOm->nFloor;
    Hit_flg = 0;
    Rx = pOm->Atd[0].W;
    Rz = pOm->Atd[0].D;
    Pos_x += Rx;
    Pos_z += Rz;
    Rx *= 2;
    Rz *= 2;
    Floor = 1 << level;
    /* FAKE: never true (level is a byte) and no code is left of it: a stand-in, the original's words are unknown.
       Two things need it (without it 13 instructions differ). pT_xz_end must be used a third time to get its register
       before Floor and Area do (Area = 0 alone: 4 differ), and Area must be set a second time or its copy sinks below
       the loads (pT_xz_end++ alone: 9 differ). The loop's step written out a second time at the end of the body is that
       third use too (the same 9 differ); while, for and do loops: 58 to 99. */
    if (level & 0x100) {
        Area = 0;
        pT_xz_end++;
        Floor = 0;
    }
    goto next;
top:
    if (!(pT_xz->Type & Area)) {
        goto next;
    }
    if ((u32) (Pos_x - pT_xz->X) >= (pT_xz->W + Rx)) {
        goto next;
    }
    if ((u32) (Pos_z - pT_xz->Z) >= (pT_xz->D + Rz)) {
        goto next;
    }
    Id = pT_xz->Id;
    if (!(Id & SCA_ID_STOPS_OBJECTS) || (Id & Flg) || !(pT_xz->Floor & Floor)) {
        goto next;
    }
    if ((Id & SCA_ID_KIND_MASK) != SCA_ID_CLIMB_DOWN) {
        if (Flg != 0) {
            Sca_hit_box(pOm, Rz >> 1, pT_xz);
            Pos_x = pOm->M.t.x + pOm->Atd[0].Atw_x + (Rx >> 1);
            Pos_z = pOm->M.t.z + pOm->Atd[0].Atw_z + (Rz >> 1);
        }
        Hit_flg |= SCA_HIT_WALL;
    } else {
        Hit_flg |= SCA_HIT_CLIMB_DOWN;
    }
next:
    if (++pT_xz != pT_xz_end) {
        goto top;
    }
    return Hit_flg;
}

/* Pushes pEm out of wall pT_xz by its nearest side on each axis, one unit clear; Sca_hosei_box picks the axis. */
s32 Sca_hit_box2(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s32 Tmp_x;
    s32 Tmp_z;
    s32 Tmp;

    Tmp_x = pT_xz->W + pT_xz->X + pEm->Atd[0].W - pEm->Atd[0].X + 1;
    Tmp = pT_xz->X - pEm->Atd[0].W - pEm->Atd[0].X - 1;
    if (-Tmp < Tmp_x) {
        Tmp_x = Tmp;
    }
    Tmp_z = pT_xz->D + pT_xz->Z + R - pEm->Atd[0].Z + 1;
    Tmp = pT_xz->Z - R - pEm->Atd[0].Z - 1;
    if (-Tmp < Tmp_z) {
        Tmp_z = Tmp;
    }
    return Sca_hosei_box(pEm, &pEm->Sca_old_x, Tmp_x, Tmp_z);
}

/* Sca_hit_box's Old_flg: along which axis the box was clear of the wall in the last frame */
#define OLD_CLEAR_Z 1
#define OLD_CLEAR_X 2

/* Pushes pEm's box out of wall pScd along the axis on which it was clear of it in the last frame (Sca_old_x,
   Sca_old_z), toward the side it came from; clear on neither, Sca_hit_box2 does it. */
s32 Sca_hit_box(ENEMY_WORK *pEm, s32 R, SCA_DATA *pScd) {
    u32 Wx = pEm->Atd[0].W * 2 + pScd->W;
    u32 Wz = pEm->Atd[0].D * 2 + pScd->D;
    s32 Dx = pEm->Sca_old_x + pEm->Atd[0].W - pScd->X;
    s32 Dz = pEm->Sca_old_z + pEm->Atd[0].D - pScd->Z;
    u32 Old_flg = (Dx >= Wx) << 1; /* OLD_CLEAR_X; OLD_CLEAR_Z is or'ed in below */
    s32 Dold;
    s32 Cx;
    s32 Cz;

    Old_flg |= Dz >= Wz;
    if (Dx == -1 || Dx == Wx + 1) {
        Old_flg = OLD_CLEAR_X;
    }
    if (Dz == -1 || Dz == pScd->D + pEm->Atd[0].D * 2 + 1) {
        Old_flg = OLD_CLEAR_Z;
    }
    if (Old_flg == 0) {
        return Sca_hit_box2(pEm, R, pScd);
    }
    if (Old_flg & OLD_CLEAR_X) {
        Dold = pEm->Atd[0].X - pEm->Sca_old_x;
        Cx = pScd->X + (pScd->W >> 1);
        Wx = pEm->Atd[0].W + (pScd->W >> 1) + 1;
        if (Dold >= 0) {
            pEm->Atd[0].X = Cx - Wx;
        } else {
            pEm->Atd[0].X = Cx + Wx;
        }
    }
    if (Old_flg & OLD_CLEAR_Z) {
        Dold = pEm->Atd[0].Z - pEm->Sca_old_z;
        Cz = pScd->Z + (pScd->D >> 1);
        Wz = pEm->Atd[0].D + (pScd->D >> 1) + 1;
        if (Dold >= 0) {
            pEm->Atd[0].Z = Cz - Wz;
        } else {
            pEm->Atd[0].Z = Cz + Wz;
        }
    }
    return 1;
}

/* Moves pEm by X or Z, chosen by their signs against its move from Sca_old_x, Sca_old_z; back there
   when the chosen one is too large. */
s32 Sca_hosei_box(ENEMY_WORK *pEm, s16 *pOld, s32 X, s32 Z) {
    u32 Pm;

    Pm = (u32) (X ^ (pEm->Atd[0].X - pEm->Sca_old_x)) >> 31;
    Pm |= ((u32) (Z ^ (pEm->Atd[0].Z - pEm->Sca_old_z)) >> 30) & 2;
    switch (Pm) {
    case 1:
        if (abs_s32(X) < 0x191) {
            pEm->Atd[0].X += X;
            return 1;
        }
        goto far;
    case 2:
        if (abs_s32(Z) < 0x191) {
            pEm->Atd[0].Z += Z;
            return 1;
        }
    case 3:
    far:
        if (abs_s32(X) < abs_s32(Z)) {
            if (abs_s32(X) >= 0x321) {
                break;
            }
            pEm->Atd[0].X += X;
        } else {
            if (abs_s32(Z) >= 0x321) {
                break;
            }
            pEm->Atd[0].Z += Z;
        }
        return 1;
    default:
        if (abs_s32(X) < abs_s32(Z)) {
            pEm->Atd[0].X += X;
        } else {
            pEm->Atd[0].Z += Z;
        }
        return 1;
    }
    pEm->Atd[0].X = pEm->Sca_old_x;
    pEm->Atd[0].Z = pEm->Sca_old_z;
    return 1;
}

/* The four sloped corners, Sca_hit_naname_a, Sca_hit_naname_b, Sca_hit_naname_c and
   Sca_hit_naname_d: pEm against the line across pT_xz grown by R. Over it, it is pushed back at right angles to the
   line. When Sca_old_x, Sca_old_z were over it too, the wall is a plain box. The side tests are in units of 18. */
s32 Sca_hit_naname_a(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s32 Pos_x = pEm->Atd[0].X;
    s32 ZZ = (-(R * 2) - pT_xz->D) * (Pos_x - (pT_xz->X - R));
    s32 lineZ = ZZ / (pT_xz->W + R * 2);
    s32 Pos_z = pEm->Atd[0].Z;
    s32 relZ = Pos_z - (pT_xz->D + pT_xz->Z);

    if (lineZ < relZ) {
        s32 X0 = pT_xz->X / 18;
        s32 Y0 = (pT_xz->D + pT_xz->Z) / 18;
        s32 X1 = (pT_xz->W + pT_xz->X) / 18;
        s32 Y1 = pT_xz->Z / 18;

        if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 < 0) {
            if ((u32) (Pos_x - pT_xz->X) < (pT_xz->W + R) && (u32) (Pos_z - pT_xz->Z) < (pT_xz->D + R)) {
                return Sca_hit_box(pEm, R, pT_xz);
            }
            return 1;
        } else {
            s32 Tmp;
            s32 mx;
            s32 mz;

            ZZ = relZ - lineZ;
            Tmp = (pT_xz->W + R) * ZZ / (pT_xz->D + R);
            mx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
            mz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
            if (abs_s32(mx) < 0x191) {
                if (abs_s32(mz) < 0x191) {
                    pEm->Atd[0].X = Pos_x - mx;
                    pEm->Atd[0].Z -= mz;
                    if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) >= 0) {
                        return 1;
                    }
                }
            }
            pEm->Atd[0].X = pEm->Sca_old_x;
            pEm->Atd[0].Z = pEm->Sca_old_z;
            return 1;
        }
    }
    return 0;
}

/* The same four corners for a point: 1 when pPos is over the line. */
s32 Sca_ck_naname_a(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    return (pPos->x - (pT_xz->X - R)) * (-pT_xz->D - R * 2) / (pT_xz->W + R * 2)
        < pPos->z - (pT_xz->Z + pT_xz->D + R);
}

s32 Sca_hit_naname_b(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s16 x0 = pT_xz->X;
    s16 z1 = pT_xz->D + pT_xz->Z;
    s16 z0 = pT_xz->Z;
    s16 x1 = pT_xz->W + pT_xz->X;
    s32 Pos_x = pEm->Atd[0].X;
    s32 ZZ = (z1 - (z0 - R)) * (Pos_x - x0);
    s32 lineZ = ZZ / (x1 + R - x0);
    s32 Pos_z = pEm->Atd[0].Z;
    s32 relZ = Pos_z - (z0 - R);

    if (lineZ < relZ) {
        s32 X0 = x0 / 18;
        s32 Y0 = z0 / 18;
        s32 X1 = x1 / 18;
        s32 Y1 = z1 / 18;

        if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 < 0) {
            if ((u32) (Pos_x - (x0 - R)) < (pT_xz->W + R) && (u32) (Pos_z - z0) < (pT_xz->D + R)) {
                return Sca_hit_box(pEm, R, pT_xz);
            }
            return 1;
        } else {
            s32 Tmp;
            s32 mx;
            s32 mz;

            ZZ = relZ - lineZ;
            Tmp = (x1 + R - x0) * ZZ / (z1 - (z0 - R));
            mx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
            mz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
            if (abs_s32(mx) < 0x191) {
                if (abs_s32(mz) < 0x191) {
                    pEm->Atd[0].X = Pos_x + mx;
                    pEm->Atd[0].Z -= mz;
                    if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) >= 0) {
                        return 1;
                    }
                }
            }
            pEm->Atd[0].X = pEm->Sca_old_x;
            pEm->Atd[0].Z = pEm->Sca_old_z;
            return 1;
        }
    }
    return 0;
}

s32 Sca_ck_naname_b(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    return (pPos->x - (pT_xz->X + pT_xz->W + R)) * -(pT_xz->D + R * 2) / -(pT_xz->W + R * 2)
        < pPos->z - (pT_xz->Z + pT_xz->D + R);
}

s32 Sca_hit_naname_c(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s16 x0 = pT_xz->X;
    s16 z1 = pT_xz->D + pT_xz->Z;
    s16 z0 = pT_xz->Z;
    s16 x1 = pT_xz->W + pT_xz->X;
    s32 Pos_x = pEm->Atd[0].X;
    s32 ZZ = (z1 + R - z0) * (Pos_x - (x0 - R));
    s32 lineZ = ZZ / (x1 - (x0 - R));
    s32 Pos_z = pEm->Atd[0].Z;

    if ((Pos_z - z0) < lineZ) {
        s32 X0 = x0 / 18;
        s32 Y0 = z0 / 18;
        s32 X1 = x1 / 18;
        s32 Y1 = z1 / 18;

        if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 > 0) {
            if ((u32) (Pos_x - x0) < (pT_xz->W + R) && (u32) (Pos_z - (z0 - R)) < (pT_xz->D + R)) {
                return Sca_hit_box(pEm, R, pT_xz);
            }
            return 1;
        } else {
            s32 Tmp;
            s32 mx;
            s32 mz;

            ZZ = (Pos_z - z0) - lineZ;
            Tmp = (x1 - (x0 - R)) * ZZ / (z1 + R - z0);
            mx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
            mz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
            if (abs_s32(mx) < 0x191) {
                if (abs_s32(mz) < 0x191) {
                    pEm->Atd[0].X = Pos_x + mx;
                    pEm->Atd[0].Z -= mz;
                    if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) <= 0) {
                        return 1;
                    }
                }
            }
            pEm->Atd[0].X = pEm->Sca_old_x;
            pEm->Atd[0].Z = pEm->Sca_old_z;
            return 1;
        }
    }
    return 0;
}

s32 Sca_ck_naname_c(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    return pPos->z - (pT_xz->Z - R) < (pPos->x - (pT_xz->X - R)) * (pT_xz->D + R * 2) / (pT_xz->W + R * 2);
}

s32 Sca_hit_naname_d(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s16 x0 = pT_xz->X;
    s16 z1 = pT_xz->D + pT_xz->Z;
    s16 z0 = pT_xz->Z;
    s16 x1 = pT_xz->W + pT_xz->X;
    s32 Pos_x = pEm->Atd[0].X;
    s32 ZZ = (z0 - (z1 + R)) * (Pos_x - x0);
    s32 lineZ = ZZ / (x1 + R - x0);
    s32 Pos_z = pEm->Atd[0].Z;
    s32 relZ = Pos_z - (z1 + R);

    if (relZ < lineZ) {
        s32 X0 = x0 / 18;
        s32 Y0 = z1 / 18;
        s32 X1 = x1 / 18;
        s32 Y1 = z0 / 18;

        if ((Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0 > 0) {
            if ((u32) (Pos_x - (x0 - R)) < (pT_xz->W + R) && (u32) (Pos_z - (z0 - R)) < (pT_xz->D + R)) {
                return Sca_hit_box(pEm, R, pT_xz);
            }
            return 1;
        } else {
            s32 Tmp;
            s32 mx;
            s32 mz;

            ZZ = relZ - lineZ;
            Tmp = (x1 + R - x0) * ZZ / (z1 + R - z0);
            mx = Tmp * ZZ * ZZ / (Tmp * Tmp + ZZ * ZZ);
            mz = Tmp * Tmp * ZZ / (Tmp * Tmp + ZZ * ZZ);
            if (abs_s32(mx) < 0x191) {
                if (abs_s32(mz) < 0x191) {
                    pEm->Atd[0].X = Pos_x - mx;
                    pEm->Atd[0].Z -= mz;
                    if ((Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0) <= 0) {
                        return 1;
                    }
                }
            }
            pEm->Atd[0].X = pEm->Sca_old_x;
            pEm->Atd[0].Z = pEm->Sca_old_z;
            return 1;
        }
    }
    return 0;
}

s32 Sca_ck_naname_d(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    return pPos->z - (pT_xz->Z - R)
        < (pPos->x - (pT_xz->X + pT_xz->W + R)) * (-pT_xz->D - R * 2) / (pT_xz->W + R * 2);
}

/* pEm against the diamond inside wall pT_xz, grown by R, by the quarter it is in: pushed back along the
   edge when it crossed, back to Sca_old_x, Sca_old_z when the push is too large or crosses the far side;
   0 when it is clear of the edge. */
s32 Sca_hit_hishi(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    u16 width = pT_xz->W;
    s16 x0 = pT_xz->X;
    u16 depth = pT_xz->D;
    s16 z0 = pT_xz->Z;
    s32 Pos_x = pEm->Atd[0].X;
    s32 Pos_z = pEm->Atd[0].Z;
    s16 x1 = width + x0;
    s16 z1 = depth + z0;
    s16 cx = x0 + (width >> 1);
    s16 cz = z0 + (depth >> 1);
    s32 side = (((u32)(Pos_z - cz) >> 30) & 2) | ((u32) (Pos_x - cx) >> 31);
    s32 ZZ;
    s32 XX;
    s32 Tmp_x;
    s32 Tmp_z;
    s32 X0;
    s32 Y0;
    s32 X1;
    s32 Y1;

    switch (side) {
    case 0:
        ZZ = (cz - (z1 + R)) * (Pos_x + pEm->Atd[0].Atw_x - cx);
        ZZ /= x1 + R - cx;
        if (Pos_z + pEm->Atd[0].Atw_z - (z1 + R) >= ZZ) {
            goto none;
        }
        ZZ = Pos_z + pEm->Atd[0].Atw_z - (z1 + R) - ZZ;
        XX = (x1 + R - cx) * ZZ / (z1 + R - cz);
        Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
        Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
        if (abs_s32(Tmp_x) < 0x191) {
            if (abs_s32(Tmp_z) < 0x191) {
                pEm->Atd[0].X = Pos_x - Tmp_x;
                pEm->Atd[0].Z -= Tmp_z;
                X0 = cx / 18;
                Y0 = z1 / 18;
                X1 = x1 / 18;
                Y1 = cz / 18;
                if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0)
                    - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) <= 0) {
                    return 1;
                }
            }
        }
        break;
    case 1:
        ZZ = (z1 + R - cz) * (Pos_x + pEm->Atd[0].Atw_x - (x0 - R));
        ZZ /= cx - (x0 - R);
        if (Pos_z + pEm->Atd[0].Atw_z - cz >= ZZ) {
            goto none;
        }
        ZZ = Pos_z + pEm->Atd[0].Atw_z - cz - ZZ;
        XX = (cx - (x0 - R)) * ZZ / (z1 + R - cz);
        Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
        Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
        if (abs_s32(Tmp_x) < 0x191) {
            if (abs_s32(Tmp_z) < 0x191) {
                pEm->Atd[0].X = Pos_x + Tmp_x;
                pEm->Atd[0].Z -= Tmp_z;
                X0 = pT_xz->X / 18;
                Y0 = cz / 18;
                X1 = cx / 18;
                Y1 = z1 / 18;
                if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0)
                    - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) <= 0) {
                    return 1;
                }
            }
        }
        break;
    case 2:
        ZZ = (cz - (z0 - R)) * (Pos_x + pEm->Atd[0].Atw_x - cx);
        ZZ /= x1 + R - cx;
        if (ZZ >= Pos_z + pEm->Atd[0].Atw_z - (z0 - R)) {
            goto none;
        }
        ZZ = Pos_z + pEm->Atd[0].Atw_z - (z0 - R) - ZZ;
        XX = (x1 + R - cx) * ZZ / (cz - (z0 - R));
        Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
        Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
        if (abs_s32(Tmp_x) < 0x191) {
            if (abs_s32(Tmp_z) < 0x191) {
                pEm->Atd[0].X = Pos_x + Tmp_x;
                pEm->Atd[0].Z -= Tmp_z;
                X0 = cx / 18;
                Y0 = pT_xz->Z / 18;
                X1 = x1 / 18;
                Y1 = cz / 18;
                if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0)
                    - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) >= 0) {
                    return 1;
                }
            }
        }
        break;
    case 3:
        ZZ = (z0 - R - cz) * (Pos_x + pEm->Atd[0].Atw_x - (x0 - R));
        ZZ /= cx - (x0 - R);
        if (ZZ >= Pos_z + pEm->Atd[0].Atw_z - cz) {
            goto none;
        }
        ZZ = Pos_z + pEm->Atd[0].Atw_z - cz - ZZ;
        XX = (cx - (x0 - R)) * ZZ / (cz - (z0 - R));
        Tmp_x = XX * ZZ * ZZ / (XX * XX + ZZ * ZZ);
        Tmp_z = XX * XX * ZZ / (XX * XX + ZZ * ZZ);
        if (abs_s32(Tmp_x) < 0x191) {
            if (abs_s32(Tmp_z) < 0x191) {
                pEm->Atd[0].X = Pos_x - Tmp_x;
                pEm->Atd[0].Z -= Tmp_z;
                X0 = pT_xz->X / 18;
                Y0 = cz / 18;
                X1 = cx / 18;
                Y1 = pT_xz->Z / 18;
                if (((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0)
                    - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0) >= 0) {
                    return 1;
                }
            }
        }
        break;
    }
    pEm->Atd[0].X = pEm->Sca_old_x;
    pEm->Atd[0].Z = pEm->Sca_old_z;
    return 1;
none:
    return 0;
}

/* 1 when pPos is inside the diamond in wall pT_xz, grown by R, by the quarter pPos is in. */
s32 Sca_ck_hishi(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    u16 width = pT_xz->W;
    s16 x0 = pT_xz->X;
    u16 depth = pT_xz->D;
    s16 z0 = pT_xz->Z;
    s16 x1 = width + x0;
    s16 z1 = depth + z0;
    s16 cx = x0 + (width >> 1);
    s16 cz = z0 + (depth >> 1);
    s32 side = (((u32)(pPos->z - cz) >> 30) & 2) | ((u32) (pPos->x - cx) >> 31);
    s32 ZZ;

    switch (side) {
    case 0:
        ZZ = (cz - (z1 + R)) * (pPos->x - cx);
        ZZ /= x1 + R - cx;
        if (pPos->z - (z1 + R) < ZZ) {
            return 1;
        }
        break;
    case 1:
        ZZ = (z1 + R - cz) * (pPos->x - (x0 - R));
        ZZ /= cx - (x0 - R);
        if (pPos->z - cz < ZZ) {
            return 1;
        }
        break;
    case 2:
        ZZ = (cz - (z0 - R)) * (pPos->x - cx);
        ZZ /= x1 + R - cx;
        if (ZZ < pPos->z - (z0 - R)) {
            return 1;
        }
        break;
    case 3:
        ZZ = (z0 - R - cz) * (pPos->x - (x0 - R));
        ZZ /= cx - (x0 - R);
        if (ZZ < pPos->z - cz) {
            return 1;
        }
        break;
    }
    return 0;
}

/* A circle pT_xz->W across, its box at (pT_xz->X, pT_xz->Z). Pushes pEm out along the line from the centre,
   with 8 added to each part of it; 1 when it did. */
s32 Sca_hit_circle(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s32 x = pEm->Atd[0].X - (pT_xz->X + (pT_xz->W >> 1));
    s32 z = pEm->Atd[0].Z - (pT_xz->Z + (pT_xz->W >> 1));
    s32 r = (pT_xz->W >> 1) + R;
    s32 r2 = SquareRoot0(x * x + z * z);

    r -= r2;
    if (r <= 0) {
        return 0;
    }
    pEm->Atd[0].X += (x + 8) * r / r2;
    pEm->Atd[0].Z += (z + 8) * r / r2;
    return 1;
}

/* 1 when pPos is within R of the circle pT_xz. */
s32 Sca_ck_circle(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    s32 r = pT_xz->W >> 1;
    s32 x = pPos->x - (pT_xz->X + r);
    s32 z = pPos->z - (pT_xz->Z + r);

    r += R;
    return r - SquareRoot0(x * x + z * z) > 0;
}

/* The four functions below: a capsule, a box with a half circle at each end, along x or z. Id says where the point is:
   past the far end's centre (0), between the centres (2) or before the near one's (3). At an end they fill
   gScaCapsuleEndCircle with the circle there. */
s32 Sca_hit_koban_x(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    u32 Id = ((u32) (pEm->Atd[0].X - (s16) (pT_xz->W + pT_xz->X - (pT_xz->D >> 1))) >> 30) & 2;

    Id |= (u32) (pEm->Atd[0].X - (s16) (pT_xz->X + (pT_xz->D >> 1))) >> 31;
    switch (Id) {
    case 0:
        gScaCapsuleEndCircle.W = pT_xz->D;
        gScaCapsuleEndCircle.X = pT_xz->W + pT_xz->X - pT_xz->D;
        gScaCapsuleEndCircle.D = pT_xz->D;
        gScaCapsuleEndCircle.Z = pT_xz->Z;
        Sca_hit_circle(pEm, R, &gScaCapsuleEndCircle);
        break;
    case 2:
        Sca_hit_box(pEm, R, pT_xz);
        break;
    case 3:
        gScaCapsuleEndCircle.W = pT_xz->D;
        gScaCapsuleEndCircle.X = pT_xz->X;
        gScaCapsuleEndCircle.D = pT_xz->D;
        gScaCapsuleEndCircle.Z = pT_xz->Z;
        Sca_hit_circle(pEm, R, &gScaCapsuleEndCircle);
        break;
    }
}

s32 Sca_ck_koban_x(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    u32 Id = ((u32) (pPos->x - (s16) (pT_xz->W + pT_xz->X - (pT_xz->D >> 1))) >> 30) & 2;

    Id |= (u32) (pPos->x - (s16) (pT_xz->X + (pT_xz->D >> 1))) >> 31;
    switch (Id) {
    case 0:
        gScaCapsuleEndCircle.W = pT_xz->D;
        gScaCapsuleEndCircle.X = pT_xz->W + pT_xz->X - pT_xz->D;
        gScaCapsuleEndCircle.D = pT_xz->D;
        gScaCapsuleEndCircle.Z = pT_xz->Z;
        return Sca_ck_circle(pPos, R, &gScaCapsuleEndCircle);
    case 2:
        return 1;
    case 3:
        gScaCapsuleEndCircle.W = pT_xz->D;
        gScaCapsuleEndCircle.X = pT_xz->X;
        gScaCapsuleEndCircle.D = pT_xz->D;
        gScaCapsuleEndCircle.Z = pT_xz->Z;
        return Sca_ck_circle(pPos, R, &gScaCapsuleEndCircle);
    }
}

s32 Sca_hit_koban_z(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    u32 Id = ((u32) (pEm->Atd[0].Z - (s16) (pT_xz->D + pT_xz->Z - (pT_xz->W >> 1))) >> 30) & 2;

    Id |= (u32) (pEm->Atd[0].Z - (s16) (pT_xz->Z + (pT_xz->W >> 1))) >> 31;
    switch (Id) {
    case 0:
        gScaCapsuleEndCircle.D = pT_xz->W;
        gScaCapsuleEndCircle.Z = pT_xz->D + pT_xz->Z - pT_xz->W;
        gScaCapsuleEndCircle.W = pT_xz->W;
        gScaCapsuleEndCircle.X = pT_xz->X;
        Sca_hit_circle(pEm, R, &gScaCapsuleEndCircle);
        break;
    case 2:
        Sca_hit_box(pEm, R, pT_xz);
        break;
    case 3:
        gScaCapsuleEndCircle.D = pT_xz->W;
        gScaCapsuleEndCircle.Z = pT_xz->Z;
        gScaCapsuleEndCircle.W = pT_xz->W;
        gScaCapsuleEndCircle.X = pT_xz->X;
        Sca_hit_circle(pEm, R, &gScaCapsuleEndCircle);
        break;
    }
}

s32 Sca_ck_koban_z(Vec3i *pPos, s32 R, SCA_DATA *pT_xz) {
    u32 Id = ((u32) (pPos->z - (s16) (pT_xz->D + pT_xz->Z - (pT_xz->W >> 1))) >> 30) & 2;

    Id |= (u32) (pPos->z - (s16) (pT_xz->Z + (pT_xz->W >> 1))) >> 31;
    switch (Id) {
    case 0:
        gScaCapsuleEndCircle.D = pT_xz->W;
        gScaCapsuleEndCircle.Z = pT_xz->D + pT_xz->Z - pT_xz->W;
        gScaCapsuleEndCircle.W = pT_xz->W;
        gScaCapsuleEndCircle.X = pT_xz->X;
        return Sca_ck_circle(pPos, R, &gScaCapsuleEndCircle);
    case 2:
        return 1;
    case 3:
        gScaCapsuleEndCircle.D = pT_xz->W;
        gScaCapsuleEndCircle.Z = pT_xz->Z;
        gScaCapsuleEndCircle.W = pT_xz->W;
        gScaCapsuleEndCircle.X = pT_xz->X;
        return Sca_ck_circle(pPos, R, &gScaCapsuleEndCircle);
    }
}

/* On a slope wall pT_xz: over the wall's box pEm's y comes from Sca_get_slope_high less the wall's base height, and
   its floor from y; past an end of the slope, y snaps to the floor. */
s32 Sca_hit_slope(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s32 y;
    s32 h;

    Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz);
    y = pEm->M.t.y;
    if (pT_xz->Type & SCA_TYPE_RISE_ALONG_Z) {
        if (pEm->Sca_old_x < pT_xz->X - R || pT_xz->X + pT_xz->W + R < pEm->Sca_old_x) {
            return Sca_hit_box(pEm, R, pT_xz);
        }
        if (pT_xz->Z <= pEm->Atd[0].Z && pEm->Atd[0].Z <= pT_xz->Z + pT_xz->D) {
            goto on;
        }
    } else {
        if (pEm->Sca_old_z + pEm->Atd[0].Atw_z < pT_xz->Z - R
            || pT_xz->Z + pT_xz->D + R < pEm->Sca_old_z + pEm->Atd[0].Atw_z) {
            return Sca_hit_box(pEm, R, pT_xz);
        }
        if (pT_xz->X <= pEm->Atd[0].X && pEm->Atd[0].X <= pT_xz->X + pT_xz->W) {
            goto on;
        }
    }
    pEm->nFloor = (y - 900) / -1800;
    pEm->M.t.y = -(pEm->nFloor * 1800);
    return 1;
on:
    h = Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz) - ((pT_xz->Type >> 6) & 0x1F) * 1800;
    pEm->M.t.y = h;
    pEm->nFloor = h / -1800;
    return 1;
}

s32 Sca_get_high(SCA_DATA *pSca_dat);

/* At the foot or the head of stairs pT_xz: starts pEm's stairs routine (Routine_1 7, or 26 when Routine_0 is 4) with
   the way to face in Timer0 and the floors to climb, less one, in Timer1, and stands it at that end. Timer2 is 1 at
   the high end: the one with the smaller x or z when Type has SCA_TYPE_RISE_TO_MINUS (bit 0 of Stairs). */
s32 Sca_hit_stairs(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    u32 Stairs = pT_xz->Type >> 4;
    u32 Diff_floor;

    if (Stairs & 2) {
        if ((u32) (pEm->Atd[0].X - 250 - pT_xz->X) > (pT_xz->W - 500)) {
            return 0;
        }
        if ((u32) (pEm->Atd[0].Z + 650 - pT_xz->Z) > (pT_xz->D + 1300)) {
            return 0;
        }
    } else {
        if ((u32) (pEm->Atd[0].Z - 250 - pT_xz->Z) > (pT_xz->D - 500)) {
            return 0;
        }
        if ((u32) (pEm->Atd[0].X + 650 - pT_xz->X) > (pT_xz->W + 1300)) {
            return 0;
        }
    }
    Diff_floor = (Sca_get_high(pT_xz) - Sca_get_low(pT_xz)) / -1800;
    pEm->Routine_1 = 7;
    if (pEm->Routine_0 == 4) {
        pEm->Routine_1 = 26;
    }
    pEm->Timer1 = Diff_floor - 1;
    pEm->Routine_2 = 0;
    pEm->Timer2 = 0;
    if (Stairs & 2) {
        if (pEm->Atd[0].Z - pT_xz->Z < pT_xz->D >> 1) {
            pEm->Timer0 = 0xC00;
            if (Stairs & 1) {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].Z = pT_xz->Z - R;
        } else {
            pEm->Timer0 = 0x400;
            if (!(Stairs & 1)) {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].Z = pT_xz->Z + pT_xz->D + R;
        }
    } else {
        if (pEm->Atd[0].X - pT_xz->X < pT_xz->W >> 1) {
            pEm->Timer0 = 0;
            if (Stairs & 1) {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].X = pT_xz->X - R;
        } else {
            pEm->Timer0 = 0x800;
            if (!(Stairs & 1)) {
                pEm->Timer2 = 1;
            }
            pEm->Atd[0].X = pT_xz->X + pT_xz->W + R;
        }
    }
    pEm->Be_flg |= EM_BE_THROUGH_WALLS;
    G.Status_flg |= STATUS_NO_MENU;
    return 1;
}

/* On the curved floor of wall pT_xz: keeps pEm on the inside of a cylinder along x whose radius is half the wall's
   depth and whose lowest line is the wall's bottom. Past half way out it is pulled down as well. */
s32 Sca_hit_curve(ENEMY_WORK *pEm, s32 R, SCA_DATA *pT_xz) {
    s32 r = pT_xz->D >> 1;
    s32 Z = abs_s32(pT_xz->Z + r - pEm->Atd[0].Z);
    s32 z;
    s32 y;
    s32 r2;

    if (r / 2 < Z) {
        pEm->M.t.y += (Z * 2 - r) * 160 / r;
    }
    z = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z + r);
    y = pEm->M.t.y - (Sca_get_low(pT_xz) - r);
    r2 = SquareRoot0(z * z + y * y);
    r -= r2;
    if (abs_s32(r) > 10) {
        r2++;
        pEm->Atd[0].Z += z * r / r2;
        pEm->M.t.y += y * r / r2;
    }
    return 1;
}

/* How far under its top a slope is at (Pos_x, Pos_z): 1800 across the wall's width or depth, SCA_TYPE_RISE_MASK of
   its Type giving the direction. Kept to 0..1800. */
s32 Sca_get_slope_high(s32 Pos_x, s32 Pos_z, s32 R, SCA_DATA *pT_xz) {
    switch ((pT_xz->Type & SCA_TYPE_RISE_MASK) >> 4) {
    case 0:
        R = (Pos_x - (pT_xz->X + pT_xz->W)) * -1800 / pT_xz->W;
        break;
    case 1:
        R = (pT_xz->X - Pos_x) * -1800 / pT_xz->W;
        break;
    case 2:
        R = (Pos_z - (pT_xz->Z + pT_xz->D)) * -1800 / pT_xz->D;
        break;
    case 3:
        R = (pT_xz->Z - Pos_z) * -1800 / pT_xz->D;
        break;
    }
    if (R > 1800) {
        R = 1800;
    }
    if (R < 0) {
        R = 0;
    }
    return R;
}

/* The height of stairs at pPos: 450 a step, a step every 540; kept to 0..(Low_y - High_y). */
s32 Sca_get_stairs_high(Vec3i *pPos, s32 Low_y, s32 High_y, SCA_DATA *pT_xz) {
    s32 Pos_y;

    switch ((pT_xz->Type & SCA_TYPE_RISE_MASK) >> 4) {
    case 0:
        Pos_y = (pT_xz->X + pT_xz->W - pPos->x) / 540 * 450;
        break;
    case 1:
        Pos_y = (pPos->x - pT_xz->X) / 540 * 450;
        break;
    case 2:
        Pos_y = (pT_xz->Z + pT_xz->D - pPos->z) / 540 * 450;
        break;
    case 3:
        Pos_y = (pPos->z - pT_xz->Z) / 540 * 450;
        break;
    }
    if (Pos_y > (Low_y - High_y)) {
        Pos_y = Low_y - High_y;
    }
    if (Pos_y < 0) {
        Pos_y = 0;
    }
    return Pos_y;
}

s32 Sca_get_curve_high(Vec3i *pPos, s32 Low_y, s32 High_y, SCA_DATA *pT_xz) {
    s32 R = pT_xz->D >> 1;
    s32 Z = pT_xz->Z + R - pPos->z;

    return (Low_y - R) + SquareRoot0(R * R - Z * Z);
}

s32 Sca_get_ground(Vec3i *pPos, s32 R, u32 Att, u32 Flg) {
    static s16 Gnd_y;
    SCA_DATA *pT_xz;
    SCA_DATA *pT_xz_end;
    u32 Area;
    s32 Pos_x = pPos->x;
    s32 Pos_z = pPos->z;
    ENEMY_WORK *pOm;
    s32 Low_y;
    s32 High_y;
    s32 Tmp_floor;

    pT_xz = G.pRoom->pSca;
    pT_xz_end = pT_xz + ((SCA_HEAD *) pT_xz)->Num;
    Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);

    Pos_x += R;
    Pos_z += R;
    Ceiling_in_pos = Ceiling = ((SCA_HEAD *) pT_xz)->Ceiling;
    Ground_in_flg = 0;
    Gnd_y = 0;
    Ground_in_pos = 0;
    if (pPos->y > 0) {
        Ground_in_flg = GROUND_IN_SOLID;
    }
    if (Flg == 0 && (pOm = G.Ob_model) != G.pObj_work_end) {
        do {
            if ((pOm->Be_flg & EM_BE_ACTIVE) && pPos != &pOm->M.t) {
                Oma_set_ofs(pOm);
                if (Omd_in_check(pPos, pOm, R, 0) != 0) {
                    if (pOm->Atd[0].Y - pOm->Atd[0].At_h >= pPos->y) {
                        Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
                    } else if (pOm->Atd[0].Y + pOm->Atd[0].At_h >= pPos->y) {
                        Ground_in_flg |= GROUND_IN_SOLID;
                        Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
                        if (Tmp_floor < Ground_in_pos) {
                            Ground_in_pos = Tmp_floor;
                        }
                        Tmp_floor = pPos->y - 1;
                    } else {
                        continue;
                    }
                    if (Tmp_floor < Gnd_y) {
                        Gnd_y = Tmp_floor;
                    }
                }
            }
        } while (++pOm != G.pObj_work_end);
    }
    /* labels, not a loop (as a while loop 172 instructions differ) */
    goto next;
top:
    if (!(pT_xz->Type & Area) || (u32) (Pos_x - pT_xz->X) >= (pT_xz->W + R * 2)
        || (u32) (Pos_z - pT_xz->Z) >= (pT_xz->D + R * 2) || !(pT_xz->Id & Att)
        || (pT_xz->Id & SCA_ID_KIND_MASK) == SCA_ID_CLIMB_DOWN) {
        goto next;
    }
    Tmp_floor = pT_xz->Floor;
    Low_y = 0;
    while (!(Tmp_floor & 1)) {
        Tmp_floor >>= 1;
        Low_y -= 1800;
    }
    High_y = -(((pT_xz->Type >> 6) & 0x1F) * 1800);
    switch (pT_xz->Id & SCA_ID_KIND_MASK) {
    case SCA_ID_CORNER_A:
        if (Sca_ck_naname_a(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CORNER_B:
        if (Sca_ck_naname_b(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CORNER_C:
        if (Sca_ck_naname_c(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CORNER_D:
        if (Sca_ck_naname_d(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_DIAMOND:
        if (Sca_ck_hishi(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CIRCLE:
        if (Sca_ck_circle(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CAPSULE_X:
        if (Sca_ck_koban_x(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CAPSULE_Z:
        if (Sca_ck_koban_z(pPos, R, pT_xz) == 0) {
            goto next;
        }
        break;
    case SCA_ID_CLIMB_DOWN:
        goto next;
    case SCA_ID_SLOPE:
        High_y += Sca_get_slope_high(pPos->x, pPos->z, R, pT_xz);
        goto test;
    case SCA_ID_STAIRS:
        High_y += Sca_get_stairs_high(pPos, Low_y, High_y, pT_xz);
        goto test;
    case SCA_ID_CURVE:
        High_y = Sca_get_curve_high(pPos, Low_y, High_y, pT_xz);
        goto test;
    case SCA_ID_BOX:
    case SCA_ID_CLIMB_UP:
    default:
        break;
    }
    High_y -= (pT_xz->Type >> 11) * 100;
test:
    if (Low_y >= pPos->y) {
        if (High_y < pPos->y) {
            Ground_in_flg |= GROUND_IN_SOLID;
            if (High_y < Ground_in_pos) {
                Ground_in_pos = High_y;
            }
        } else {
            if (High_y < Gnd_y) {
                Gnd_y = High_y;
            }
            if (pPos->y < High_y) {
                goto next;
            }
        }
    }
    if (pPos->y < Low_y) {
        Ground_in_flg |= GROUND_IN_TOUCHES_WALL;
        if (Ceiling_in_pos < Low_y) {
            Ceiling_in_pos = Low_y;
        }
    } else if (Ceiling < Low_y) {
        Ceiling = Low_y;
    }
next:
    if (++pT_xz != pT_xz_end) {
        goto top;
    }
    return Gnd_y;
}

u16 Sca_get_dir(Vec3i *pPos, SCA_DATA *pT_xz) {
    s32 t = (pT_xz->D * (pPos->x - pT_xz->X)) / pT_xz->W;
    u32 Flg = 0;

    if (t < pPos->z - pT_xz->Z) {
        Flg = 2;
        if (-t < pPos->z - (pT_xz->Z + pT_xz->D)) {
            Flg = 3;
        }
    } else if (-t > pPos->z - (pT_xz->Z + pT_xz->D)) {
        Flg = 1;
    }
    return Flg;
}

/* Which side of wall pSca_dat's box pPos is on (Sca_get_dir_super_tmp), in the plane pSuper's axis picks; with
   Flg, Get_axis2's six directions, three of them mirrored. Nothing returned for any other axis. */
s32 Sca_get_dir_super(Vec3i *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, u32 Flg) {
    s32 X = pSca_dat->X;
    s32 Y = Sca_get_high(pSca_dat);
    s32 Z = pSca_dat->Z;
    s32 W = pSca_dat->W;
    s32 H = Sca_get_low(pSca_dat) - Y;
    s32 D = pSca_dat->D;

    if (Flg != 0) {
        switch (Get_axis2(pSuper)) {
        case 0:
            return Sca_get_dir_super_tmp(pPos->x, pPos->z, X, Z, W, D);
        case 1:
            return -Sca_get_dir_super_tmp(pPos->x, pPos->z, X, Z, W, D) & 3;
        case 2:
            return Sca_get_dir_super_tmp(pPos->z, pPos->y, Z, Y, D, H);
        case 3:
            return -Sca_get_dir_super_tmp(pPos->z, pPos->y, Z, Y, D, H) & 3;
        case 4:
            return Sca_get_dir_super_tmp(pPos->y, pPos->x, Y, X, H, W);
        case 5:
            return -Sca_get_dir_super_tmp(pPos->y, pPos->x, Y, X, H, W) & 3;
        }
    } else {
        switch ((u32)Get_axis(pSuper)) {
        case 0:
            return Sca_get_dir_super_tmp(pPos->x, pPos->z, X, Z, W, D);
        case 1:
            return Sca_get_dir_super_tmp(pPos->z, pPos->y, Z, Y, D, H);
        case 2:
            return Sca_get_dir_super_tmp(pPos->y, pPos->x, Y, X, H, W);
        }
    }
}

/* Which side of the box (Sx, Sz) + (Sw, Sd) the point (X, Z) is on, by its two diagonals: 0 +x, 1 -z, 2 -x, 3 +z. */
u16 Sca_get_dir_super_tmp(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd) {
    s32 t = (Sd * (X - Sx)) / Sw;
    s32 Dir = 0;

    if (t < Z - Sz) {
        if (-t < Z - (Sz + Sd)) {
            Dir = 3;
        } else {
            Dir = 2;
        }
    } else if (-t > Z - (Sz + Sd)) {
        Dir = 1;
    }
    return Dir;
}

s32 Get_axis(MATRIX *pM) {
    SVECTOR Sv = { 0, -32767, 0 };
    u32 Axis = 0;

    Rot_vector_super(0, pM, &Sv, &Sv);
    if (abs_s32(Sv.x) > 0x4000) {
        Axis = 1;
    }
    if (abs_s32(Sv.z) > 0x4000) {
        Axis = 2;
    }
    return Axis;
}

s32 Get_axis2(MATRIX *pM) {
    SVECTOR Sv = { 0, 32767, 0 };
    u32 Axis;

    Rot_vector_super(0, pM, &Sv, &Sv);
    Axis = Sv.y < -0x4000;
    if (Sv.x > 0x4000) {
        Axis = 2;
    }
    if (Sv.x < -0x4000) {
        Axis = 3;
    }
    if (Sv.z > 0x4000) {
        Axis = 4;
    }
    if (Sv.z < -0x4000) {
        Axis = 5;
    }
    return Axis;
}

/* The edge of wall pSca_dat on side Dir: 0 and 2 an x, 1 and 3 a z. Any other side returns nothing, as in the game. */
s32 Sca_get_pos(s32 Dir, SCA_DATA *pSca_dat) {
    switch (Dir) {
        case 0:
            return pSca_dat->X + pSca_dat->W;
        case 1:
            return pSca_dat->Z;
        case 2:
            return pSca_dat->X;
        case 3:
            return pSca_dat->Z + pSca_dat->D;
    }
}

/* The edge of wall pSca_dat on pPos's side, in the plane pSuper's axis picks, into that member of *pVec
   (Sca_get_pos_super_tmp). Sv is not used. */
void Sca_get_pos_super(Vec3i *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, Vec3i *pVec) {
    SVECTOR Sv = { 0, -100, 0 };
    s32 X = pSca_dat->X;
    s32 Y = Sca_get_high(pSca_dat);
    s32 Z = pSca_dat->Z;
    s32 W = pSca_dat->W;
    s32 H = Sca_get_low(pSca_dat) - Y;
    s32 D = pSca_dat->D;

    switch ((u32)Get_axis(pSuper)) {
    case 0:
        Sca_get_pos_super_tmp(pPos->x, pPos->z, X, Z, W, D, &pVec->x, &pVec->z);
        break;
    case 1:
        Sca_get_pos_super_tmp(pPos->y, pPos->z, Y, Z, H, D, &pVec->y, &pVec->z);
        break;
    case 2:
        Sca_get_pos_super_tmp(pPos->x, pPos->y, X, Y, W, H, &pVec->x, &pVec->y);
        break;
    }
}

/* Sets *pX or *pZ to an edge of the box (Sx, Sz) + (Sw, Sd), picked by Sd * (X - Sx) / Sw against
   Z - Sz and Z - (Sz + Sd). It is a u16 that returns nothing, as in the game. */
u16 Sca_get_pos_super_tmp(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd, s32 *pX, s32 *pZ) {
    s32 d = Sd * (X - Sx) / Sw;
    s32 Dir = 0;

    if (d < Z - Sz) {
        Dir = 2;
        if (-d < Z - (Sz + Sd)) {
            Dir = 3;
        }
    } else if (-d > Z - (Sz + Sd)) {
        Dir = 1;
    }
    switch (Dir) {
        case 0:
            *pX = Sx + Sw;
            break;
        case 1:
            *pZ = Sz;
            break;
        case 2:
            *pX = Sx;
            break;
        case 3:
            *pZ = Sz + Sd;
            break;
    }
}

/* Does the segment (a0, b0)-(a1, b1) cross a diagonal of the rectangle from (oa, ob) to (ea, eb), wa by
   wb? Each end's side of the other line is the sign of a cross product, and the two cross when both
   pairs of signs differ. da, db is the segment, from its second end to its first.
   p and q hold the differences by turns, then the cross products (the products written straight: 381 instructions
   differ; the last line without p and q: 177). */
#define SEG_DIAGONAL(a0, b0, a1, b1, oa, ob, wa, wb, ea, eb, da, db)                                 \
    p = (b0) - (ob);                                                                                 \
    m0 = (wa) * p;                                                                                   \
    p = (a0) - (oa);                                                                                 \
    m1 = (wb) * p;                                                                                   \
    q = (b1) - (ob);                                                                                 \
    m2 = (wa) * q;                                                                                   \
    q = (a1) - (oa);                                                                                 \
    m3 = (wb) * q;                                                                                   \
    p = (ob) - (b0);                                                                                 \
    m4 = (da) * p;                                                                                   \
    p = (oa) - (a0);                                                                                 \
    m5 = (db) * p;                                                                                   \
    q = (eb) - (b0);                                                                                 \
    m6 = (da) * q;                                                                                   \
    q = (ea) - (a0);                                                                                 \
    m7 = (db) * q
/* the other diagonal, (oa, eb) to (ea, ob) */
#define SEG_ANTIDIAGONAL(a0, b0, a1, b1, oa, ob, wa, wb, ea, eb, da, db)                             \
    p = (eb) - (b0);                                                                                 \
    m0 = (wa) * p;                                                                                   \
    p = (a0) - (oa);                                                                                 \
    m1 = (wb) * p;                                                                                   \
    p = (eb) - (b1);                                                                                 \
    m2 = (wa) * p;                                                                                   \
    q = (a1) - (oa);                                                                                 \
    m3 = (wb) * q;                                                                                   \
    p = (eb) - (b0);                                                                                 \
    m4 = (da) * p;                                                                                   \
    p = (oa) - (a0);                                                                                 \
    m5 = (db) * p;                                                                                   \
    q = (ob) - (b0);                                                                                 \
    m6 = (da) * q;                                                                                   \
    q = (ea) - (a0);                                                                                 \
    m7 = (db) * q
#define SEG_CROSSES() (q = m0 - m1, p = m2 - m3, side = q ^ p, p = m4 - m5, q = m6 - m7, (side &= p ^ q) < 0)

/* Sca_ck_line's In_flg: in which view neither end of the segment is inside the wall */
#define ENDS_OUT_XZ 1 /* from above */
#define ENDS_OUT_YZ 2 /* from the side */

/* 1 when the segment pV1-pV2 meets a wall of the room whose Id has a bit of Att. With Flg set the wall's
   height counts too: the segment is tested from above (x, z), from the side (z, y) and from the front
   (x, y), and In_flg keeps in which of the first two views neither end is inside. */
s32 Sca_ck_line(Vec3i *pV1, Vec3i *pV2, u32 Att, u32 Flg) {
    static u32 In_flg;
    SCA_DATA *pSca_dat = G.pRoom->pSca;
    SCA_DATA *pSca_dat_end = pSca_dat + ((SCA_HEAD *) pSca_dat)->Num;

    /* labels, not a loop (a while: 279 instructions differ) */
top:
    pSca_dat++;
    if (pSca_dat != pSca_dat_end) {
        s32 Tmp_floor;
        s32 Low_y;
        s32 High_y;

        if (!(pSca_dat->Id & Att)) {
            goto top;
        }
        if (Sca_no_ck_tbl[pSca_dat->Id & SCA_ID_KIND_MASK] != 0) {
            goto top;
        }
        In_flg = ENDS_OUT_XZ | ENDS_OUT_YZ;
        if ((u32) (pV1->x - pSca_dat->X) < pSca_dat->W && (u32) (pV1->z - pSca_dat->Z) < pSca_dat->D) {
            In_flg = ENDS_OUT_YZ;
        } else if ((u32) (pV2->x - pSca_dat->X) < pSca_dat->W && (u32) (pV2->z - pSca_dat->Z) < pSca_dat->D) {
            In_flg ^= ENDS_OUT_XZ;
        } else {
            s32 a0, b0, a1, b1, oa, ob, wa, wb, ea, eb, da, db;
            s32 p, q, side;
            s32 m0, m1, m2, m3, m4, m5, m6, m7;

            ob = pSca_dat->Z;
            b0 = pV1->z;
            wa = pSca_dat->W;
            oa = pSca_dat->X;
            a0 = pV1->x;
            wb = pSca_dat->D;
            b1 = pV2->z;
            a1 = pV2->x;
            da = a0 - a1;
            db = b0 - b1;
            eb = ob + wb;
            ea = oa + wa;
            SEG_DIAGONAL(a0, b0, a1, b1, oa, ob, wa, wb, ea, eb, da, db);
            if (!SEG_CROSSES()) {
                s32 m0, m1, m2, m3, m4, m5, m6, m7;

                SEG_ANTIDIAGONAL(a0, b0, a1, b1, oa, ob, wa, wb, ea, eb, da, db);
                if (!SEG_CROSSES()) {
                    goto top;
                }
            }
        }
        if (Flg == 0) {
            return 1;
        }
        Tmp_floor = pSca_dat->Floor;
        Low_y = 0;
        while (!(Tmp_floor & 1)) {
            Tmp_floor >>= 1;
            Low_y -= 1800;
        }
        {
            s32 floors = ((pSca_dat->Type >> 6) & 0x1F) * 1800;
            s32 height = (pSca_dat->Type >> 11) * 100;

            High_y = -height - floors;
        }
        if ((u32) (pV1->y - High_y) < (Low_y - High_y) && (u32) (pV1->z - pSca_dat->Z) < pSca_dat->D) {
            In_flg ^= ENDS_OUT_YZ;
        } else if ((u32) (pV2->y - High_y) < (Low_y - High_y) && (u32) (pV2->z - pSca_dat->Z) < pSca_dat->D) {
            In_flg ^= ENDS_OUT_YZ;
        } else {
            s32 a0, b0, a1, b1, oa, wa, wb, ea, da, db;
            s32 p, q, side;
            s32 m0, m1, m2, m3, m4, m5, m6, m7;

            b0 = pV1->y;
            wa = pSca_dat->D;
            oa = pSca_dat->Z;
            a0 = pV1->z;
            wb = Low_y - High_y;
            b1 = pV2->y;
            a1 = pV2->z;
            da = a0 - a1;
            db = b0 - b1;
            ea = oa + wa;
            SEG_DIAGONAL(a0, b0, a1, b1, oa, High_y, wa, wb, ea, Low_y, da, db);
            if (!SEG_CROSSES()) {
                s32 m0, m1, m2, m3, m4, m5, m6, m7;

                SEG_ANTIDIAGONAL(a0, b0, a1, b1, oa, High_y, wa, wb, ea, Low_y, da, db);
                if (!SEG_CROSSES()) {
                    goto top;
                }
            }
        }
        if ((u32) (pV1->y - High_y) < (Low_y - High_y) && (u32) (pV1->x - pSca_dat->X) < pSca_dat->W) {
            if (In_flg == 0) {
                goto top;
            }
        } else if ((u32) (pV2->y - High_y) < (Low_y - High_y) && (u32) (pV2->x - pSca_dat->X) < pSca_dat->W) {
            if (In_flg == 0) {
                goto top;
            }
        } else {
            s32 a0, b0, a1, b1, oa, wa, wb, ea, da, db;
            s32 p, q, side;
            s32 m0, m1, m2, m3, m4, m5, m6, m7;

            b0 = pV1->y;
            wa = pSca_dat->W;
            oa = pSca_dat->X;
            a0 = pV1->x;
            wb = Low_y - High_y;
            b1 = pV2->y;
            a1 = pV2->x;
            da = a0 - a1;
            db = b0 - b1;
            ea = oa + wa;
            SEG_DIAGONAL(a0, b0, a1, b1, oa, High_y, wa, wb, ea, Low_y, da, db);
            if (!SEG_CROSSES()) {
                s32 m0, m1, m2, m3, m4, m5, m6, m7;

                SEG_ANTIDIAGONAL(a0, b0, a1, b1, oa, High_y, wa, wb, ea, Low_y, da, db);
                if (!SEG_CROSSES()) {
                    goto top;
                }
            }
        }
        return 1;
    }
    return 0;
}

/* The y of wall pSca_dat's top. */
s32 Sca_get_high(SCA_DATA *pSca_dat) {
    s32 floors = ((pSca_dat->Type >> 6) & 0x1F) * 1800;
    s32 height = (pSca_dat->Type >> 11) * 100;

    return -height - floors;
}

/* The y of wall pSca_dat's bottom: the first floor of its Floor bits. */
s32 Sca_get_low(SCA_DATA *pSca_dat) {
    s32 Low = 0;
    s32 Floor = pSca_dat->Floor;

    while (!(Floor & 1)) {
        Floor >>= 1;
        Low -= 1800;
    }
    return Low;
}

/* Lists in G.pSca_hit_data (NULL-ended, at most 32) the room's walls whose Type has a bit of Area, whose Id has one
   of Att and whose Floor has one of Floor. */
void Sca_search(u32 Area, s32 Att, u32 Floor) {
    Global *pG = &G;
    SCA_DATA **pSca_data = pG->pSca_hit_data;
    SCA_DATA *pT_xz;
    SCA_DATA *pT_xz_end;
    u32 Hit_num;

    *pSca_data = NULL;
    pT_xz = pG->pRoom->pSca;
    Hit_num = 0;
    pT_xz_end = pT_xz + ((SCA_HEAD *) pT_xz)->Num;
    goto next;
    do {
        if ((pT_xz->Type & Area) && (pT_xz->Id & Att) && (pT_xz->Floor & Floor)) {
            *pSca_data++ = pT_xz;
            Hit_num++;
            *pSca_data = NULL;
            if (Hit_num == 32) {
                return;
            }
        }
    next:;
    } while (++pT_xz != pT_xz_end);
}
