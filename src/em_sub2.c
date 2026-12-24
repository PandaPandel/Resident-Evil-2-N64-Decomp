#include "common.h"
#include "game.h"
#include "main.h"
#include "collision.h"
#include "enemy.h"
#include "gmath.h"
#include "model.h"
#include "player.h"

s32 Approach(Vec3i *pPos, Vec3i *pDest, s16 Spd) {
    SVECTOR Add;
    u32 Pos_info;

    Add.x = Spd;
    Add.z = 0;
    Add.y = 0;
    Pos_info = ((pPos->x - pDest->x) & 0x80000000) | (((pPos->z - pDest->z) & 0x80000000) >> 1);
    Rot_vector(Direction_ck(pPos->x, pPos->z, pDest->x, pDest->z), &Add, &Add);
    pPos->x += Add.x;
    pPos->z += Add.z;
    // past pDest: the x or the z difference has changed sign
    if ((Pos_info ^ ((pPos->x - pDest->x) & 0x80000000)) != (((pPos->z - pDest->z) & 0x80000000) >> 1)) {
        pPos->x = pDest->x;
        pPos->z = pDest->z;
        return 1;
    }
    return 0;
}

/* Moves *pX toward Dx by Spd; 1 when it has got there. */
s32 Approach_one(s32 *pX, s32 Dx, s16 Spd) {
    u32 Pos_info = (*pX - Dx) & 0x80000000;

    if (Pos_info != 0) {
        *pX += Spd;
    } else {
        *pX -= Spd;
    }
    if (Pos_info != ((*pX - Dx) & 0x80000000)) {
        *pX = Dx;
        return 1;
    }
    return 0;
}

/* Plays animation No, blended in over Hokan frames when it is a new one, backward with Flg set; 1 when it has come
   to its end. */
s32 Mot_play(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg) {
    if (pEm->anim.b[0] != No) {
        pEm->anim.b[0] = No;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = Hokan;
    }
    return Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, (0x1000 / (Hokan + 1)) | (Flg << 16)) != 0;
}

/* Mot_play for rotations kept as matrices (Joint_move2). */
s32 Mot_play2(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg) {
    if (pEm->anim.b[0] != No) {
        pEm->anim.b[0] = No;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = Hokan;
    }
    return Joint_move2(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, (0x1000 / (Hokan + 1)) | (Flg << 16)) != 0;
}

/* Makes the next Mot_play start afresh when Routine_0, 1 or 2 has changed since Routine_bak. */
void Mot_play_init(ENEMY_WORK *pEm, u32 Routine_bak) {
    if ((*(s32 *)&pEm->Routine_0 & ~0xFF) != (Routine_bak & ~0xFF)) {
        pEm->anim.b[0] = 0xFF;
    }
}

/* Mot_play that also moves the object along the ground as the animation does (Spd_get), except at its end. */
s32 Mot_play_sp(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg) {
    if (pEm->anim.b[0] != No) {
        pEm->anim.b[0] = No;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = Hokan;
    }
    Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
    if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, (0x1000 / (Hokan + 1)) | (Flg << 16)) != 0) {
        return 1;
    }
    Add_speedXZ(pEm, 0);
    return 0;
}

/* Mot_play2 that also moves the object as the animation does, in its parent's frame (pSuper), except at its end. */
s32 Mot_play2_sp(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg) {
    if (pEm->anim.b[0] != No) {
        pEm->anim.b[0] = No;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = Hokan;
    }
    Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
    if (Joint_move2(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, (0x1000 / (Hokan + 1)) | (Flg << 16)) != 0) {
        return 1;
    }
    Add_speedXYZsuper(pEm, 0, 0);
    return 0;
}

/* Mot_play2 that also moves the object along the ground as the animation does, except at its end. */
s32 Mot_play2_spxz(ENEMY_WORK *pEm, u32 No, u32 Hokan, u32 Flg) {
    if (pEm->anim.b[0] != No) {
        pEm->anim.b[0] = No;
        pEm->anim.b[1] = 0;
        pEm->anim.b[2] = Hokan;
    }
    Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0);
    if (Joint_move2(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, (0x1000 / (Hokan + 1)) | (Flg << 16)) != 0) {
        return 1;
    }
    Add_speedXZ(pEm, 0);
    return 0;
}

/* Clears Super_vector and builds Super_matrix from it. */
void Em_init_super(ENEMY_WORK *pEm) {
    pEm->Super_vector.x = 0;
    pEm->Super_vector.y = 0;
    pEm->Super_vector.z = 0;
    RotMatrix(&pEm->Super_vector, &pEm->Super_matrix);
}

/* Which of the four ranges split at A, B and C holds N: 0 below A, 3 from C on. */
s32 Branch(u32 N, u32 A, u32 B, u32 C) {
    if (N < A) {
        return 0;
    }
    if (N < B) {
        return 1;
    }
    if (N < C) {
        return 2;
    }
    return 3;
}

/* How many other live objects of kind Id there are; the first Max of them go to ppWk, if given. */
s32 Ck_em_id(ENEMY_WORK *pEm, ENEMY_WORK **ppWk, u32 Id, u32 Max) {
    ENEMY_WORK **ppEm;
    u32 total;

    total = 0;
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
        if (((*ppEm)->Be_flg & EM_BE_ACTIVE) && (*ppEm)->Id == Id && *ppEm != pEm) {
            total++;
            if (ppWk != NULL && Max != 0) {
                *ppWk++ = *ppEm;
                Max--;
            }
        }
    }
    return total;
}


/* Goto01_super with the angle measured to a point: turns the object's heading by step toward
   target, in the plane of pSuper's main axis. */
void Goto00_super(ENEMY_WORK *pEm, Vec3i *pVec, s16 Add_dir) {
    SVECTOR Svec = { 32767, 0, 0 }; /* {0x7FFF, 0, 0}: forward */
    s32 Dir;
    s32 Rot;

    Rot_vector_super(pEm->Cdir.y, pEm->pSuper, &Svec, &Svec);
    switch (Get_axis2(pEm->pSuper)) {
    case 0:
        Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, pVec->x, pVec->z);
        Dir -= Direction_ck(0, 0, Svec.x, Svec.z);
        break;
    case 1:
        Dir = -Direction_ck(pEm->M.t.x, pEm->M.t.z, pVec->x, pVec->z);
        Dir += Direction_ck(0, 0, Svec.x, Svec.z);
        break;
    case 2:
        Dir = Direction_ck(pEm->M.t.z, pEm->M.t.y, pVec->z, pVec->y);
        Dir -= Direction_ck(0, 0, Svec.z, Svec.y);
        break;
    case 3:
        Dir = -Direction_ck(pEm->M.t.z, pEm->M.t.y, pVec->z, pVec->y);
        Dir += Direction_ck(0, 0, Svec.z, Svec.y);
        break;
    case 4:
        Dir = Direction_ck(pEm->M.t.y, pEm->M.t.x, pVec->y, pVec->x);
        Dir -= Direction_ck(0, 0, Svec.y, Svec.x);
        break;
    case 5:
        Dir = -Direction_ck(pEm->M.t.y, pEm->M.t.x, pVec->y, pVec->x);
        Dir += Direction_ck(0, 0, Svec.y, Svec.x);
        break;
    }
    Rot = (Dir + Add_dir) & 0xFFF;
    if (Rot >= Add_dir * 2) {
        if (Rot < 0x801) {
            pEm->Cdir.y += Add_dir;
        } else {
            pEm->Cdir.y -= Add_dir;
        }
    }
}

/* Turns the object's heading by Add_dir toward Dir: the facing comes from pSuper by its main axis
   (Get_axis2), measured in the plane of that axis and signed by its direction. */
void Goto01_super(ENEMY_WORK *pEm, s32 Dir, s16 Add_dir) {
    SVECTOR Svec = { 32767, 0, 0 }; /* {0x7FFF, 0, 0}: forward */
    s32 Rot;

    Rot_vector_super(pEm->Cdir.y, pEm->pSuper, &Svec, &Svec);
    switch (Get_axis2(pEm->pSuper)) {
    case 0:
        Dir -= Direction_ck(0, 0, Svec.x, Svec.z);
        break;
    case 1:
        Dir = Direction_ck(0, 0, Svec.x, Svec.z) - Dir;
        break;
    case 2:
        Dir -= Direction_ck(0, 0, Svec.z, Svec.y);
        break;
    case 3:
        Dir = Direction_ck(0, 0, Svec.z, Svec.y) - Dir;
        break;
    case 4:
        Dir -= Direction_ck(0, 0, Svec.y, Svec.x);
        break;
    case 5:
        Dir = Direction_ck(0, 0, Svec.y, Svec.x) - Dir;
        break;
    }
    Rot = (Dir + Add_dir) & 0xFFF;
    if (Rot >= Add_dir * 2) {
        if (Rot < 0x801) {
            pEm->Cdir.y += Add_dir;
        } else {
            pEm->Cdir.y -= Add_dir;
        }
    }
}

/* a part's whole rotation: the object's root rotation plus each part's up to the root part. Nothing calls it. */
void Get_parts_world_dir(ENEMY_WORK *pEm, PARTS_W *pParts, SVECTOR *pVec) {
    pVec->x = pEm->Cdir.x;
    pVec->y = pEm->Cdir.y;
    pVec->z = pEm->Cdir.z;
    for (;;) {
        pVec->x += pParts->Cdir.x;
        pVec->y += pParts->Cdir.y;
        pVec->z += pParts->Cdir.z;
        if (pParts == pEm->pSin_parts_ptr) {
            break;
        }
        pParts = pParts->pOya_parts;
    }
}
