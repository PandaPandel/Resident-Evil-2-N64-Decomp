#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "gmath.h"

static s32 gObjPushUnused; /* not read anywhere */
static s32 gCylinderCheckBlocksLeft; /* is_cylinder_touching_obj's block counter */

/* Pushes pEm2's blocks out of pEm1's: for each pair of blocks whose cylinders meet, moves pEm2 (and the
   block) by the overlap along the line between them. Returns 1 when anything moved.
   Both loops are labels and gotos (as while or for loops 79 to 223 instructions differ). */
s32 Oba_ck_hit(ENEMY_WORK *pEm1, ENEMY_WORK *pEm2) {
    static s32 Hit_flg; /* set when a block was pushed */
    static s32 nOb1; /* a's block counter */
    static s32 nOb2; /* b's block counter */
    AT_DATA *pAtd1;
    AT_DATA *pAtd2;
    s32 x;
    s32 z;
    s32 r;
    s32 r2;
    s32 h;
    s32 y;
    s32 hosei_x;
    s32 hosei_z;
    s32 At1_r;

    if ((pEm1->Be_flg | pEm2->Be_flg) & EM_BE_THROUGH_CHARACTERS) {
        return 0;
    }
    if ((pEm1->Be_flg & pEm2->Be_flg) & EM_BE_PASS_EACH_OTHER) {
        return 0;
    }
    if (pEm2->Be_flg & EM_BE_NOT_PUSHED) {
        return 0;
    }
    pAtd1 = pEm1->Atd;
    Hit_flg = 0;
    nOb1 = pEm1->nOba;
nexta:
    if (--nOb1 >= 0) {
        pAtd2 = pEm2->Atd;
        At1_r = pAtd1->At_w;
        nOb2 = pEm2->nOba;
    nextb:
        if (--nOb2 >= 0) {
            r = At1_r + pAtd2->At_w;
            x = pAtd2->X - pAtd1->X;
            if ((u32) (x + r) <= (r << 1)) {
                z = pAtd2->Z - pAtd1->Z;
                if ((u32) (z + r) <= (r << 1)) {
                    r2 = SquareRoot0(x * x + z * z);
                    r -= r2;
                    if (r > 0) {
                        h = pAtd2->At_h + pAtd1->At_h;
                        y = pAtd2->Y - pAtd1->Y;
                        if (-h < y && y < h) {
                            r2++;
                            hosei_x = x * r / r2;
                            hosei_z = z * r / r2;
                            y = pEm2->Old_y + pAtd2->Ofs_y - pAtd1->Y;
                            if (!(-h < y && y < h)) {
                                if ((pEm2->Old_x < pEm1->M.t.x && pEm1->M.t.x < pEm2->M.t.x)
                                    || (pEm1->M.t.x < pEm2->Old_x && pEm2->M.t.x < pEm1->M.t.x)) {
                                    hosei_x = -(x * r) / r2;
                                    if (hosei_x > 0) {
                                        hosei_x = -hosei_x;
                                        hosei_x += At1_r * 2;
                                    } else {
                                        hosei_x = -(At1_r * 2) - hosei_x;
                                    }
                                }
                                if ((pEm2->Old_z < pEm1->M.t.z && pEm1->M.t.z < pEm2->M.t.z)
                                    || (pEm1->M.t.z < pEm2->Old_z && pEm2->M.t.z < pEm1->M.t.z)) {
                                    hosei_z = -(z * r) / r2;
                                    if (hosei_z > 0) {
                                        hosei_z = -hosei_z;
                                        hosei_z += At1_r * 2;
                                    } else {
                                        hosei_z = -(At1_r * 2) - hosei_z;
                                    }
                                }
                            }
                            if (pEm1->Be_flg & EM_BE_SOFT_PUSH) {
                                if (abs(hosei_x) > 100) {
                                    if (hosei_x < 0) {
                                        hosei_x = -100;
                                    } else {
                                        hosei_z = 100; /* sic: the game sets z here */
                                    }
                                }
                                if (abs(hosei_z) > 100) {
                                    if (hosei_z < 0) {
                                        hosei_z = -100;
                                    } else {
                                        hosei_z = 100;
                                    }
                                }
                            }
                            Hit_flg = 1;
                            pEm2->M.t.x += hosei_x;
                            pEm2->M.t.z += hosei_z;
                            pAtd2->X += hosei_x;
                            pAtd2->Z += hosei_z;
                            pEm2->At_em_no = pEm1->Work_no;
                        }
                    }
                }
            }
            pAtd2++;
            goto nextb;
        }
        pAtd1++;
        goto nexta;
    }
    return Hit_flg;
}

/* 1 when the cylinder at pos (radius r, half-height h) meets a block of an active object.
   The block loop is a label and a goto (as a while 37 instructions differ). */
s32 is_cylinder_touching_obj(SVECTOR *pos, s32 r, s32 h) {
    s32 w;
    s32 hy;
    s32 dy;
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pEm;
    AT_DATA *pAtd;
    Global *g = &G;

    for (ppEm = g->pEnemy; ppEm != g->ppEnemy_end; ppEm++) {
        pEm = *ppEm;
        if (!(pEm->Be_flg & EM_BE_ACTIVE)) {
            continue;
        }
        if (pEm->Be_flg & EM_BE_THROUGH_CHARACTERS) {
            continue;
        }
        pAtd = pEm->Atd;
        gCylinderCheckBlocksLeft = pEm->nOba;
    next:
        if (--gCylinderCheckBlocksLeft >= 0) {
            w = r + pAtd->At_w;
            if ((u32) ((pAtd->X - pos->x) + w) <= (w << 1)) {
                if ((u32) ((pAtd->Z - pos->z) + w) <= (w << 1)) {
                    w -= SquareRoot0((pAtd->X - pos->x) * (pAtd->X - pos->x) + (pAtd->Z - pos->z) * (pAtd->Z - pos->z));
                    if (w > 0) {
                        hy = pAtd->At_h + h;
                        dy = pAtd->Y - pos->y;
                        if (-hy < dy && dy < hy) {
                            return 1;
                        }
                    }
                }
            }
            pAtd++;
            goto next;
        }
    }
    return 0;
}

/* 1 when pEm2's cylinder (radius At_w, half-height At_h) meets pEm1's, pEm1 taken as standing at pV. */
s32 Oba_ck_only(Vec3i *pV, ENEMY_WORK *pEm1, ENEMY_WORK *pEm2) {
    AT_DATA *pAtd1;
    AT_DATA *pAtd2;
    s32 r;
    s32 x;
    s32 z;
    s32 h;
    s32 y;

    if ((pEm1->Be_flg | pEm2->Be_flg) & EM_BE_THROUGH_CHARACTERS) {
        return 0;
    }
    if ((pEm1->Be_flg & pEm2->Be_flg) & EM_BE_PASS_EACH_OTHER) {
        return 0;
    }
    pAtd1 = pEm1->Atd;
    pAtd2 = pEm2->Atd;
    r = pAtd1->At_w + pAtd2->At_w;
    x = pAtd2->X - (pV->x + pAtd1->Atw_x);
    z = pAtd2->Z - (pV->z + pAtd1->Atw_z);
    if ((u32) (x + r) > (r << 1)) {
        return 0;
    }
    if ((u32) (z + r) > (r << 1)) {
        return 0;
    }
    if (r - SquareRoot0(x * x + z * z) <= 0) {
        return 0;
    }
    h = pAtd2->At_h + pAtd1->At_h;
    y = pAtd2->Y - (pV->y + pAtd1->Ofs_y);
    if (-h >= y || y >= h) {
        return 0;
    }
    return 1;
}

/* Places each of the object's nOba boxes (Atd) at pPos plus its offset turned by the
   object's yaw (and by pSuper under EM_BE_TURN_BY_SUPER). */
void Oba_set_ofs(ENEMY_WORK *pEm, Vec3i *pPos) {
    SVECTOR ATsvec;
    Vec3i ATvec;
    MATRIX ATmp_m;
    AT_DATA *pAtd = pEm->Atd;
    s32 n;

    for (n = pEm->nOba; n != 0; n--) {
        ATsvec.y = pEm->Cdir.y;
        ATsvec.x = ATsvec.z = 0;
        RotMatrix(&ATsvec, &ATmp_m);
        if (pEm->Be_flg & EM_BE_TURN_BY_SUPER) {
            MulMatrix2(pEm->pSuper, &ATmp_m);
        }
        ATsvec.x = pAtd->Ofs_x;
        ATsvec.y = pAtd->Ofs_y;
        ATsvec.z = pAtd->Ofs_z;
        ApplyMatrix(&ATmp_m, &ATsvec, &ATvec);
        pAtd->Atw_x = ATvec.x;
        pAtd->Atw_z = ATvec.z;
        pAtd->X = pPos->x + ATvec.x;
        pAtd->Y = pPos->y + ATvec.y;
        pAtd->Z = pPos->z + ATvec.z;
        pAtd++;
    }
}

/* Places the object's boxes, then pushes it out of every other live object's. */
void Oba_ck_em(ENEMY_WORK *pEm) {
    ENEMY_WORK **ppEm;

    Oba_set_ofs(pEm, &pEm->M.t);
    pEm->At_em_no = 0xFF;
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
        if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE)) {
            Oba_ck_hit(*ppEm, pEm);
        }
    }
}

void Oba_ck_em2(ENEMY_WORK *pEm) {
    ENEMY_WORK **ppEm;
    u32 Set_bit;
    u32 Ck_bit;

    Oba_set_ofs(pEm, &pEm->M.t);
    Set_bit = 0x8000;
    pEm->At_em_no = 0xFF;
    Ck_bit = 0;
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
        if (pEm != *ppEm && ((*ppEm)->Be_flg & EM_BE_ACTIVE) && Oba_ck_hit(*ppEm, pEm) != 0) {
            Ck_bit |= Set_bit;
        }
        Set_bit >>= 1;
    }
    pEm->At_em_flg = Ck_bit;
}

/* Pushes the object out of the room's walls whose Id has a bit of Sc_id, unless Be_flg 8 is set or it stands on an
   object; what it hit is kept in Sca_info and pSca_hit_data. */
void Sca_ck_em(ENEMY_WORK *pEm, u32 Sc_id) {
    pEm->Sca_info.w = 0;
    if (!(pEm->Be_flg & EM_BE_THROUGH_WALLS) && pEm->pOn_om == NULL) {
        pEm->Be_flg &= ~EM_BE_WALL_PUSHED_Z;
        pEm->Sca_info.w =
            Sca_ck_hit((Vec3i *)pEm->Atd, pEm->Atd[0].W, 1 << pEm->nFloor, Sc_id | (SCA_ID_NO_PUSH << 16));
        pEm->pSca_hit_data = G.pSca_hit_data[0];
    }
    pEm->Sca_old_x = pEm->Atd[0].X;
    pEm->Sca_old_z = pEm->Atd[0].Z;
}
