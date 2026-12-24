#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "tm_rt.h"

s32 gEmSubUnused[16]; /* not read anywhere */
TexImageHeader gShadowTexture; /* the shadow's image (Kage_work_init) */
static N64Mtx gShadowMatrices[50]; /* the shadows' matrices (Kage_work_sort) */
static ShadowVtx gShadowQuads[50][4];
static u8 gShadowUnused[0x10]; /* not read anywhere */
static u8 gShadowTexFile[0x13B0];

/* A segment of the hair hair_segment_swing swings: gHairSegments holds four. */
typedef struct HairSegment {
    /* 0x0 */ u16 end_x;
    /* 0x2 */ u16 end_y;
    /* 0x4 */ s16 angle_ofs; /* added to the angle */
    /* 0x6 */ s16 angle_max; /* the angle's upper limit */
    /* 0x8 */ s16 angle_min; /* its lower limit */
    /* 0xA */ u8 padA[2];
    /* 0xC */ s16 from_prev; /* 0: hangs from part 8, else from the part before it */
} HairSegment;

s32 gEyeTexColumn = -2;

s32 gShadowRotX = 0;

s32 gShadowRotY = 0;

s32 gShadowRotZ = 0;

HairSegment gHairSegment0 = { 0xFFD0, 0xFFE0, 2431, 0, 0, { 0, 0 }, 0 };

HairSegment gHairSegment1 = { 0xFFA5, 0x61, 1515, 0, -128, { 0, 0 }, 1 };

HairSegment gHairSegment2 = { 0xFFFF, 0x7F, 1024, 128, -256, { 0, 0 }, 2 };

HairSegment gHairSegment3 = { 0xFFFF, 0x7F, 1024, 288, -256, { 0, 0 }, 3 };

HairSegment *gHairSegments[] = {
    &gHairSegment0,
    &gHairSegment1,
    &gHairSegment2,
    &gHairSegment3,
};

JH_TBL Aida_jh0_tbl[] = {
    { 0x19, 0x1000 },
    { 0x1A, 0x1000 },
    { 0x11, 0x1000 },
    { 0x1C, 0x1000 },
    { 0x25, 0x1000 },
    { 0x24, 0x1000 },
    { 0x26, 0x1000 },
    { 3, 0x1000 },
    { 8, 0x1000 },
    { 9, 0x1000 },
    { 6, 0x1000 },
    { 7, 0x1000 },
    { 0x16, 0x1000 },
    { 0xA, 0x1000 },
    { 0x22, 0x1000 },
    { 0x67, 0x1000 },
    { 0x23, 0x1000 },
    { 0xD, 0x1000 },
    { 4, 0x1000 },
    { 0x1D, 0x1000 },
    { 0x21, 0x1000 },
    { 0x12, 0x1000 },
    { 0x1F, 0x1000 },
    { 0, 0x1000 },
    { 0xE, 0x1000 },
    { 5, 0x1000 },
    { 1, 0x1000 },
    { 0x1B, 0x1000 },
    { 0xC, 0x1000 },
    { 0x1E, 0x1000 },
    { 0x18, 0x1000 },
    { 0x14, 0x1000 },
    { 0x17, 0x1000 },
    { 0x68, 0x1000 },
    { 0x28, 0x1000 },
    { 0x29, 0x1000 },
    { 0xB, 0x1000 },
    { 0x13, 0x1000 },
    { 0x27, 0x1000 },
    { 0xF, 0x1000 },
    { 0x2F, 0xC00 },
    { 0x36, 0xC00 },
    { 0x31, 0xC00 },
    { 0x69, 0xC00 },
    { 0x37, 0xC00 },
    { 0x35, 0xC00 },
    { 0x30, 0xC00 },
    { 0x41, 0x800 },
    { 0x44, 0x800 },
    { 0x45, 0x800 },
    { 0x6A, 0x800 },
    { 0x46, 0x800 },
    { 0x42, 0x800 },
    { 0x43, 0x800 },
    { 0x4D, 0x400 },
    { 0x4F, 0x400 },
    { 0x40, 0x400 },
    { 0x3B, 0x400 },
    { 0x4B, 0x400 },
    { 0x4C, 0x400 },
    { 0x4E, 0x400 },
    { 0x4A, 0x400 },
    { 0x3F, 0x400 },
    { 0x3A, 0 },
    { 0x53, 0 },
    { 0x52, 0 },
    { 0x3E, 0 },
    { 0x6E, 0 },
    { 0x75, 0 },
    { 0x57, 0 },
    { 0x3D, 0 },
    { 0x55, 0 },
    { 0x56, 0 },
};

JH_HEAD Aida_jh0_head[] = {
    { 0, 1, 0x49, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
     Aida_jh0_tbl },
};

JH_TBL Aida_jh1_tbl[] = {
    { 0x61, 0 },
    { 0x64, 0 },
    { 0x49, 0 },
    { 0x63, 0 },
    { 0x78, 0 },
    { 0x6D, 0 },
    { 0x76, 0 },
    { 0x7A, 0 },
    { 0x6C, 0 },
    { 0x70, 0 },
    { 0x5B, 0 },
    { 0x5A, 0 },
    { 0x58, 0 },
    { 0x5C, 0 },
    { 0x5E, 0 },
    { 0x54, 0 },
    { 0x62, 0 },
    { 0x60, 0 },
    { 0x5D, 0 },
    { 0x5F, 0 },
    { 0x51, 0 },
    { 0x66, 0 },
    { 0x65, 0 },
};

JH_HEAD Aida_jh1_head[] = {
    { 1, 2, 0x17, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 25, -199, 140, 0 },
     Aida_jh1_tbl },
};

JH_TBL Aida_jh2_tbl[] = {
    { 0x34, 0 },
    { 0x32, 0 },
    { 0x20, 0 },
    { 0x10, 0 },
    { 0x79, 0 },
    { 0x73, 0 },
    { 0x77, 0 },
    { 0x7B, 0 },
    { 0x6B, 0 },
    { 0x6F, 0 },
    { 0x48, 0 },
    { 0x50, 0 },
    { 0x47, 0 },
    { 0x59, 0 },
    { 0x2A, 0 },
    { 2, 0 },
    { 0x39, 0 },
    { 0x2C, 0 },
    { 0x15, 0 },
    { 0x2E, 0 },
    { 0x2B, 0 },
    { 0x33, 0 },
    { 0x2D, 0 },
};

JH_HEAD Aida_jh2_head[] = {
    { 1, 5, 0x17, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 25, -199, -139, 0 },
     Aida_jh2_tbl },
};

JH_TBL Aida_jh3_tbl[4] = {
    { 0x3C, 0x800 },
    { 0x75, 0x800 },
    { 0x3C, 0x800 },
    { 0x75, 0x800 },
};

JH_HEAD Aida_jh3_head = { 2, 5, 2, NULL, NULL, NULL, NULL, { 25, -199, 140, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 },
                         { 25, -199, -139, 0 }, Aida_jh3_tbl };

JH_TBL Aida_jh4_tbl[] = {
    { 9, 0xDF4 },
    { 8, 0xDF4 },
    { 0x8C, 0x800 },
    { 0x86, 0x800 },
    { 0x7D, 0x800 },
    { 0x7C, 0x800 },
    { 0x8B, 0 },
    { 0x85, 0 },
    { 0x94, 0 },
    { 0x93, 0 },
    { 0x84, 0 },
    { 0x8D, 0 },
    { 0x87, 0 },
    { 0x8A, 0 },
    { 0x81, 0 },
    { 0x80, 0 },
    { 0x82, 0 },
    { 0x83, 0 },
};

JH_HEAD Aida_jh4_head[] = {
    { 0, 9, 0x12, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 40, 571, 285, 0 },
     Aida_jh4_tbl },
};

JH_TBL Aida_jh5_tbl[] = {
    { 6, 0xDF4 },
    { 7, 0xDF4 },
    { 0x38, 0x800 },
    { 0x92, 0x800 },
    { 0x7E, 0x800 },
    { 0x7F, 0x800 },
    { 0x88, 0 },
    { 0x74, 0 },
    { 0x95, 0 },
    { 0x96, 0 },
    { 0x71, 0 },
    { 0x72, 0 },
    { 0x89, 0 },
    { 0x3C, 0 },
    { 0x90, 0 },
    { 0x91, 0 },
    { 0x8F, 0 },
    { 0x8E, 0 },
};

JH_HEAD Aida_jh5_head[] = {
    { 0, 0xC, 0x12, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 40, 571, -285, 0 },
     Aida_jh5_tbl },
};

JH_TBL Kg_jh0_tbl[] = {
    { 2, 0x1000 },
    { 4, 0x1000 },
    { 5, 0x1000 },
    { 0xC, 0x1000 },
    { 0xF, 0x1000 },
    { 0, 0xC00 },
    { 1, 0xC00 },
    { 3, 0xC00 },
    { 6, 0xC00 },
    { 7, 0xC00 },
    { 0xD, 0xC00 },
    { 0x1A, 0xC00 },
    { 0x16, 0x800 },
    { 0x1F, 0x800 },
    { 0x17, 0x800 },
    { 8, 0x800 },
    { 0x18, 0x800 },
    { 0x1B, 0x800 },
    { 0x19, 0x800 },
    { 0x20, 0x400 },
    { 0x21, 0x400 },
    { 0x1E, 0x400 },
    { 9, 0x400 },
    { 0x1C, 0x400 },
    { 0x1D, 0x400 },
    { 0xB, 0x400 },
    { 0x13, 0 },
    { 0x15, 0 },
    { 0x12, 0 },
    { 0xE, 0 },
    { 0x10, 0 },
    { 0x11, 0 },
    { 0xA, 0 },
    { 0x14, 0 },
    { 0x2B, 0xE00 },
    { 0x2E, 0xE00 },
    { 0x28, 0xE00 },
    { 0x31, 0xE00 },
    { 0x25, 0xE00 },
    { 0x22, 0xE00 },
    { 0x2C, 0x800 },
    { 0x2F, 0x800 },
    { 0x29, 0x800 },
    { 0x32, 0x800 },
    { 0x26, 0x800 },
    { 0x23, 0x800 },
    { 0x2D, 0 },
    { 0x30, 0 },
    { 0x2A, 0 },
    { 0x33, 0 },
    { 0x27, 0 },
    { 0x24, 0 },
};

JH_HEAD Kg_jh0_head[] = {
    { 2, 3, 0x34, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { -504, 0, 0, 0 },
     Kg_jh0_tbl },
};

JH_TBL gKind5aJointVerts[] = {
    { 5, 0x1000 },
    { 7, 0x1000 },
    { 9, 0x1000 },
    { 6, 0x1000 },
    { 4, 0x1000 },
    { 8, 0x1000 },
    { 0xB, 0x1000 },
    { 0xE, 0x1000 },
    { 0xD, 0x1000 },
    { 0x1C, 0x1000 },
    { 0x15, 0x1000 },
    { 0x16, 0x1000 },
    { 0x17, 0x1000 },
    { 0x14, 0x1000 },
    { 0x27, 0x1000 },
    { 0x26, 0x1000 },
    { 0x22, 0x1000 },
    { 0x2B, 0x1000 },
    { 0x2C, 0x1000 },
    { 0x2E, 0x1000 },
    { 0x2A, 0x1000 },
    { 0x29, 0x1000 },
    { 0x2D, 0x1000 },
    { 0x28, 0x1000 },
    { 0x41, 0x1000 },
    { 0x45, 0x1000 },
    { 0x42, 0x1000 },
    { 0x43, 0x1000 },
    { 0x44, 0x1000 },
    { 0x46, 0x1000 },
    { 0x47, 0x1000 },
    { 0x48, 0x1000 },
    { 0x10, 0xE00 },
    { 0xA, 0xE00 },
    { 0x11, 0xE00 },
    { 3, 0xC00 },
    { 0x24, 0xC00 },
    { 0x21, 0xC00 },
    { 0x18, 0xC00 },
    { 0x1A, 0xC00 },
    { 0x20, 0xC00 },
    { 0x23, 0xC00 },
    { 0x1F, 0x800 },
    { 0xC, 0x800 },
    { 0x1E, 0x800 },
    { 0x12, 0x800 },
    { 0x25, 0x800 },
    { 0xF, 0x800 },
    { 0x13, 0x800 },
    { 0, 0x400 },
    { 1, 0x400 },
    { 0x19, 0x400 },
    { 2, 0x400 },
    { 0x1B, 0x400 },
    { 0x1D, 0x400 },
    { 0x38, 0x400 },
    { 0x31, 0x400 },
    { 0x30, 0x400 },
    { 0x32, 0x400 },
    { 0x39, 0x400 },
    { 0x2F, 0x400 },
    { 0x33, 0x200 },
    { 0x3A, 0x200 },
    { 0x35, 0 },
    { 0x3D, 0 },
    { 0x3E, 0 },
    { 0x36, 0 },
    { 0x37, 0 },
    { 0x3C, 0 },
    { 0x3B, 0 },
    { 0x34, 0 },
    { 0x40, 0 },
    { 0x3F, 0 },
};

JH_HEAD gKind5aJoint[] = {
    { 0, 1, 0x49, NULL, NULL, NULL, NULL, { 0, 0, 0, 0 }, NULL, NULL, NULL, { 0, 0, 0, 0 }, { 29, 19, 0, 0 },
     gKind5aJointVerts },
};

/* is the position inside the rectangle (x, z, width, depth)? */
s32 Hani_ck(Vec3i *pV, s16 *pPxzhw) {
    if ((u32) pPxzhw[2] < pV->x - pPxzhw[0] || (u32) pPxzhw[3] < pV->z - pPxzhw[1]) {
        return 0;
    }
    return 1;
}

/* Moves the model by its velocity, turned by its heading plus muki (on the ground plane). */
void Add_speedXZ(ENEMY_WORK *pEm, s32 muki) {
    SVECTOR Sv;
    MATRIX M;

    Sv.x = 0;
    Sv.y = pEm->Cdir.y + muki;
    Sv.z = 0;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, &pEm->Spd.v, &Sv);
    pEm->M.t.x += Sv.x;
    pEm->M.t.z += Sv.z;
}

/* Moves the model by its velocity, turned by its heading plus muki_y and its pitch plus muki_z. */
void Add_speedXYZ(ENEMY_WORK *pEm, s32 muki_y, s32 muki_z) {
    SVECTOR Sv;
    MATRIX M;

    Sv.x = 0;
    Sv.y = pEm->Cdir.y + muki_y;
    Sv.z = pEm->Cdir.z + muki_z;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, &pEm->Spd.v, &Sv);
    pEm->M.t.x += Sv.x;
    pEm->M.t.y += Sv.y;
    pEm->M.t.z += Sv.z;
}

/* Moves the object by its velocity (Spd, in its own frame) turned by its y and z angles plus (muki_y, muki_z)
   and by its parent's matrix, pSuper. */
void Add_speedXYZsuper(ENEMY_WORK *pEm, s32 muki_y, s32 muki_z) {
    SVECTOR Sv;
    MATRIX M;
    MATRIX Tm;

    Sv.x = 0;
    Sv.y = pEm->Cdir.y + muki_y;
    Sv.z = pEm->Cdir.z + muki_z;
    RotMatrix(&Sv, &M);
    CompM(pEm->pSuper, &M, &Tm);
    ApplyMatrixSV(&Tm, &pEm->Spd.v, &Sv);
    pEm->M.t.x += Sv.x;
    pEm->M.t.y += Sv.y;
    pEm->M.t.z += Sv.z;
}

s16 Direction_ck(s16 Hontai_x, s16 Hontai_z, s16 Target_x, s16 Target_z) {
    s32 Kakudo;
    s32 XX;
    s32 ZZ;

    Kakudo = 0x400;
    XX = Target_x - Hontai_x;
    ZZ = Target_z - Hontai_z;
    if (ZZ > 0) {
        Kakudo = 0xC00;
    }
    if (XX != 0) {
        Kakudo = ((XX < 0 ? 0x800 : 0x1000) - (s16) catan((ZZ << 12) / XX)) & 0xFFF;
    }
    return Kakudo;
}

/* Turns the model's heading toward (Vec_x, Vec_z) by Add_dir (a negative one turns away). */
void Goto00(ENEMY_WORK *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir) {
    s16 Dir;
    s32 t;
    u16 diff;

    Dir = Direction_ck(pEm->M.t.x, pEm->M.t.z, Vec_x, Vec_z);
    t = Add_dir;
    if (t & 0x8000) {
        Add_dir = -t;
        Dir = (Dir + 0x800) & 0xFFF;
    }
    diff = (Add_dir + (Dir - pEm->Cdir.y)) & 0xFFF;
    if (diff < (Add_dir << 1)) {
        pEm->Cdir.y = Dir;
        return;
    }
    pEm->Cdir.y -= Add_dir;
    if (diff <= 0x800) {
        pEm->Cdir.y += Add_dir + Add_dir;
    }
}

/* Which way (+Add_dir, -Add_dir or 0) the model should turn to face (Vec_x, Vec_z). */
s32 Goto00_ck(ENEMY_WORK *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir) {
    u16 diff = (Direction_ck(pEm->M.t.x, pEm->M.t.z, Vec_x, Vec_z) - pEm->Cdir.y + Add_dir) & 0xFFF;

    if (diff < Add_dir * 2) {
        return 0;
    }
    if (diff <= 0x800) {
        return Add_dir;
    }
    return -Add_dir;
}

/* Turns the model's heading toward Dir by Add_dir (a negative one turns toward its opposite). */
void Goto01(ENEMY_WORK *pEm, s16 Dir, s16 Add_dir) {
    s32 t;
    u16 diff;

    t = Add_dir;
    if (t & 0x8000) {
        Add_dir = -t;
        Dir = (Dir + 0x800) & 0xFFF;
    }
    diff = (Add_dir + (Dir - pEm->Cdir.y)) & 0xFFF;
    if (diff < (Add_dir << 1)) {
        pEm->Cdir.y = Dir;
        return;
    }
    pEm->Cdir.y -= Add_dir;
    if (diff <= 0x800) {
        pEm->Cdir.y += Add_dir + Add_dir;
    }
}

s32 Goto01_ck(ENEMY_WORK *pEm, s16 Dir, s16 Add_dir) {
    u16 diff = (Dir - pEm->Cdir.y + Add_dir) & 0xFFF;

    if (diff < Add_dir * 2) {
        return 0;
    }
    if (diff <= 0x800) {
        return Add_dir;
    }
    return -Add_dir;
}

/* Is the direction from one point to the other outside dir, give or take Hani_dir? */
s32 Dir_pos_ck(Vec3i *pV, Vec3i *pP, s16 Hed_dir, s16 Hani_dir) {
    Vec3i *a = pV;
    Vec3i *b = pP;

    return (u32) (((Direction_ck(a->x, a->z, b->x, b->z) - Hed_dir) + Hani_dir) & 0xFFF) >= (Hani_dir * 2);
}

s32 L_pos_ckXZ(Vec3i *pV, Vec3i *pP, u32 Ll) {
    return SquareRoot0((pV->x - pP->x) * (pV->x - pP->x) + (pV->z - pP->z) * (pV->z - pP->z)) < Ll;
}

/* a vector whose first two halves are moved as one word */
typedef struct SVecW {
    /* 0x0 */ s32 xy;
    /* 0x4 */ s16 z;
} SVecW;

/* Is the point pSv (NULL: the origin), put through the matrix and its position, nearer to pP than
   Ll on the ground plane? */
s32 L_pos_ckXZM(MATRIX *pM, Vec3i *pP, u32 Ll, SVECTOR *pSv) {
    SVecW Sv;
    Vec3i V;

    if (pSv == NULL) {
        Sv.xy = 0;
        Sv.z = 0;
    } else {
        s16 z = ((SVecW *) pSv)->z;

        Sv.xy = ((SVecW *) pSv)->xy;
        Sv.z = z;
    }
    ApplyMatrix(pM, (SVECTOR *) &Sv, &V);
    V.x += pM->t.x;
    V.y += pM->t.y;
    V.z += pM->t.z;
    return SquareRoot0((V.x - pP->x) * (V.x - pP->x) + (V.z - pP->z) * (V.z - pP->z)) < Ll;
}

/* 1 when the two face the same way, within a quarter of a turn. */
u8 Cdir_ck(ENEMY_WORK *pEm, ENEMY_WORK *pT) {
    ENEMY_WORK *a = pEm;
    ENEMY_WORK *b = pT;

    return (((b->Cdir.y - a->Cdir.y) + 0x400) & 0xFFF) < 0x800;
}

/* 1 when pT has its back to pEm, within a quarter of a turn. */
u8 Cdir_ck2(ENEMY_WORK *pEm, ENEMY_WORK *pT) {
    ENEMY_WORK *a = pEm;
    ENEMY_WORK *b = pT;

    return (((b->Cdir.y - Direction_ck(a->M.t.x, a->M.t.z, b->M.t.x, b->M.t.z)) + 0x400) & 0xFFF) < 0x800;
}

/* 1 in a frame in which one of KEY_STRUGGLE's buttons or a stick direction is newly pressed: the struggle out of
   a hold. */
s32 Gacha_ch(void) {
    if ((G.Key_trg & KEY_STRUGGLE) || (gStickDirsTrg & 0xF000)) {
        return 1;
    }
    return 0;
}

void get_null_pos(SVECTOR *pSv, u32 R_flg, u32 Kan, u32 Seq);

/* The updated object's offset from its animation frame: the frame's three halfwords turned by its
   heading, taken from its position, kept in the object and in pEm. */
void Set_base_pos(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    MATRIX m;
    SVECTOR sv;
    ENEMY_WORK *pPm = G.pEm;

    get_null_pos(&sv, R_flg, Kan, Seq);
    m = gIdentityMatrix;
    RotMatrixY(pPm->Cdir.y, &m);
    ApplyMatrixSV(&m, &sv, &sv);
    pPm->Base_pos_x = pPm->M.t.x - sv.x;
    pPm->Base_pos_y = pPm->M.t.y - sv.y;
    pPm->Base_pos_z = pPm->M.t.z - sv.z;
    pEm->Base_pos_x = pPm->Base_pos_x;
    pEm->Base_pos_y = pPm->Base_pos_y;
    pEm->Base_pos_z = pPm->Base_pos_z;
}

/* The object's position from its offset and the animation frame's three halfwords, turned by its
   heading. */
void Null_pos_set(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    MATRIX m;
    SVECTOR sv;

    get_null_pos(&sv, R_flg, Kan, Seq);
    m = gIdentityMatrix;
    RotMatrixY(pEm->Cdir.y, &m);
    ApplyMatrixSV(&m, &sv, &sv);
    pEm->M.t.x = pEm->Base_pos_x + sv.x;
    pEm->M.t.y = pEm->Base_pos_y + sv.y;
    pEm->M.t.z = pEm->Base_pos_z + sv.z;
}

/* Three halfwords of the updated object's current animation frame. Seq's word for the animation holds the
   frame list's offset (high half) and length (low); R_flg counts the frame from the end. Frame words with
   bit 15 set are skipped; the SEQ_FRAME_MASK bits pick a record, counted from the offset in Kan's first halfword,
   each as many words long as Kan's third halfword / 4. */
void get_null_pos(SVECTOR *pSv, u32 R_flg, u32 Kan, u32 Seq) {
    u32 *pData_ptr;
    u32 *pSeq_ptr;
    u32 no;
    u32 f_num;
    ENEMY_WORK *pEm;

    pEm = G.pEm;
    pSeq_ptr = (u32 *)(Seq + pEm->anim.b[0] * 4);
    f_num = *pSeq_ptr & 0xFFFF;
    if (R_flg) {
        pSeq_ptr = (u32 *)(Seq + (*pSeq_ptr >> 16) + (f_num - pEm->anim.b[1] - 1) * 4);
    } else {
        pSeq_ptr = (u32 *)(Seq + (*pSeq_ptr >> 16) + pEm->anim.b[1] * 4);
    }
    pData_ptr = (u32 *)(Kan + (*(u32 *)Kan >> 16));
    no = *(u16 *)(Kan + 4);
    while (*pSeq_ptr & 0x8000) {
        pSeq_ptr++;
    }
    pData_ptr += (no >> 2) * (*pSeq_ptr & SEQ_FRAME_MASK);
    pSv->x = pData_ptr[1] >> 16;
    pSv->y = pData_ptr[2];
    pSv->z = pData_ptr[2] >> 16;
}

/* The object's velocity from its animation: how far the current frame's three halfwords moved
   from the last frame's (kept in Spd_base_x, y and z). The first frame starts from zero, or, played in reverse,
   from the frame plus the animation's first frame. */
void Spd_get(ENEMY_WORK *pEm, u32 Kan, u32 Seq, u32 R_flg) {
    u32 *pData_ptr;
    u32 *pSeq_ptr;
    u32 *pSeq_t_ptr;
    u32 f_num;
    u32 no;
    s16 Spd_x;
    s16 Spd_y;
    s16 Spd_z;

    pSeq_t_ptr = (u32 *)(Seq + pEm->anim.b[0] * 4);
    f_num = *pSeq_t_ptr & 0xFFFF;
    if (R_flg) {
        pSeq_ptr = (u32 *)(Seq + (*pSeq_t_ptr >> 16) + (f_num - pEm->anim.b[1] - 1) * 4);
    } else {
        pSeq_ptr = (u32 *)(Seq + (*pSeq_t_ptr >> 16) + pEm->anim.b[1] * 4);
    }
    no = *(u32 *)(Kan + 4) >> 18;
    pData_ptr = (u32 *)(Kan + (*(u32 *)Kan >> 16));
    pData_ptr += no * (*pSeq_ptr & SEQ_FRAME_MASK);
    Spd_x = pData_ptr[1] >> 16;
    Spd_y = pData_ptr[2];
    Spd_z = pData_ptr[2] >> 16;
    if (pEm->anim.b[1] == 0) {
        *(s32 *)&pEm->Spd_base_x = 0;
        pEm->Spd_base_z = 0;
        if (R_flg) {
            pEm->Spd_base_x = Spd_x;
            pEm->Spd_base_y = Spd_y;
            pEm->Spd_base_z = Spd_z;
            pSeq_t_ptr = (u32 *)(Seq + pEm->anim.b[0] * 4);
            pSeq_t_ptr = (u32 *)(Seq + (*pSeq_t_ptr >> 16));
            pData_ptr = (u32 *)(Kan + (*(u32 *)Kan >> 16));
            pData_ptr += no * (*pSeq_t_ptr & SEQ_FRAME_MASK);
            pEm->Spd_base_x += pData_ptr[1] >> 16;
            pEm->Spd_base_y += pData_ptr[2];
            pEm->Spd_base_z += pData_ptr[2] >> 16;
        }
    }
    pEm->Spd.v.x = Spd_x - pEm->Spd_base_x;
    pEm->Spd.v.y = Spd_y - pEm->Spd_base_y;
    pEm->Spd.v.z = Spd_z - pEm->Spd_base_z;
    pEm->Spd_base_x = Spd_x;
    pEm->Spd_base_y = Spd_y;
    pEm->Spd_base_z = Spd_z;
}

u8 Rnd(void) {
    u8 Work0[2]; // never used
    u16 seed = G.Random.h.lo;
    s32 hi = (seed >> 7) & 0xFF;
    s32 r = ((seed + hi) & 0xFF) | (hi << 8);

    G.Random.w = r;
    return (u8) r;
}

/* Plays the sound of the current animation frame, if its word has SEQ_SE; SEQ_SE_NO_MASK is its number. */
void Em_seq_sound(ENEMY_WORK *pEm) {
    ENEMY_WORK *obj = pEm;
    u32 Seq;

    Seq = *obj->pNow_seq;
    if (Seq & SEQ_SE) {
        Snd_se_enem(Seq >> 0x1C, pEm);
    }
}

/* Builds the matrix down parts 0, 1 and the three of leg (4 + 3 * leg, its last). Mode 0: moves the
   object by how far that part's end is from where it was on the ground plane; else Spd.v.x gets the
   distance. */
void Foot_set_pl(ENEMY_WORK *pEm, u32 Mode, u32 Foot_no) {
    MATRIX M;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    s32 x;
    s32 z;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, &M);
    CompM(&M, &pP_ptr[1].M, &M);
    pP_ptr += Foot_no * 3 + 4;
    CompM(&M, &pP_ptr[-2].M, &M);
    CompM(&M, &pP_ptr[-1].M, &M);
    CompM(&M, &pP_ptr[0].M, &M);
    if (Mode == 0) {
        pEm->M.t.x -= M.t.x - pP_ptr->Workm.t.x;
        pEm->M.t.z -= M.t.z - pP_ptr->Workm.t.z;
        return;
    }
    x = M.t.x - pP_ptr->Workm.t.x;
    z = M.t.z - pP_ptr->Workm.t.z;
    pEm->Spd.v.x = SquareRoot0(x * x + z * z);
}

/* Loads the shadows' texture file and moves its texels and palette up to 8-byte boundaries, then
   clears the 50 shadows and sets their quads' texture coordinates. */
void Kage_work_init(void) {
    KAGE_WORK *pK;
    ShadowVtx *v;
    u8 *src;
    u8 *dst;
    u32 texels;
    s32 palette;
    u8 *pal;
    s32 j;
    u32 i;

    Cd_read(0x1EC2, gShadowTexFile, 1, "E64");
    gShadowTexture = *(TexImageHeader *) gShadowTexFile;
    texels = (gShadowTexture.width * gShadowTexture.height) >> 1;
    src = gShadowTexFile + 0x14;
    palette = gShadowTexture.num_colors * gShadowTexture.num_palettes * 2;
    dst = (u8 *) (((s32) gShadowTexFile + 0x1B) & ~7);
    gShadowTexture.texels = dst;
    if (dst != src) {
        j = texels + palette;
        while (--j != -1) {
            *(dst + j - 1) = *(src + j - 1);
        }
    }
    pal = gShadowTexture.texels + texels;
    dst = (u8 *) (((s32) pal + 7) & ~7);
    gShadowTexture.palettes = dst;
    if (pal != dst) {
        j = palette;
        while (--j != -1) {
            *(dst + j - 1) = *(pal + j - 1);
        }
    }
    pK = G.Kage;
    v = gShadowQuads[0];
    for (i = 50; i != 0; i--) {
        pK->Be_flg = 0;
        pK->Prim[0].col.w = 0x80808000;
        v[0].tc[0] = (gShadowTexture.width - 1) << 6;
        v[0].tc[1] = (gShadowTexture.height - 1) << 6;
        v[1].tc[0] = 0;
        v[1].tc[1] = (gShadowTexture.height - 1) << 6;
        v[2].tc[0] = 0;
        v[2].tc[1] = 0;
        v[3].tc[0] = (gShadowTexture.width - 1) << 6;
        v[3].tc[1] = 0;
        v[0].ob[1] = 0;
        v[1].ob[1] = 0;
        v[2].ob[1] = 0;
        v[3].ob[1] = 0;
        Memcpy((u8 *) &pK->Prim[1], (u8 *) &pK->Prim[0], sizeof(POLY_FT4));
        v += 4;
        pK++;
    }
}

/* Takes a free shadow from the pool for pos: sizes packed in Off/Half, colour (0: grey). *pK is NULL
   when none is free. */
void Kage_work_set(KAGE_WORK **pK, u32 Off, u32 Half, u32 Color, Vec3i *pPos) {
    KAGE_WORK *pKw = G.Kage;
    u32 i;

    i = 50;
    while (pKw->Be_flg != 0) {
        i--;
        if (i == 0) {
            break;
        }
        pKw++;
    }
    if (i == 0) {
        *pK = NULL;
        return;
    }
    *pK = pKw;
    pKw->Be_flg = KAGE_BE_USED | KAGE_BE_DRAW;
    pKw->pPos = pPos;
    if (Color != 0) {
        pKw->Prim[0].col.w = pKw->Prim[0].col.c.code | Color;
    } else {
        pKw->Prim[0].col.w = 0x80808000;
    }
    pKw->Off_x = Off;
    pKw->Off_z = Off >> 16;
    pKw->Half_x = Half;
    pKw->Half_z = Half >> 16;
}

/* Places the shadow: its offset turned by the heading, added to the position it follows, at height
   Grand. Flg set: it is not drawn. */
void MulKage(KAGE_WORK *pKw, s16 Grand, s16 Dir_y, u32 Flg) {
    MATRIX Tm;
    SVecW P0;
    SVECTOR P1;
    s32 xy;
    s16 z;

    if (pKw != NULL && pKw->Be_flg != 0) {
        Tm = gIdentityMatrix;
        RotMatrixY(Dir_y, &Tm);
        xy = (s16) pKw->Off_x;
        z = pKw->Off_z;
        /* sic: Off_x alone in the word lands in y; it was the PlayStation's x. The shadow is never moved sideways */
        P0.xy = xy;
        P0.z = z;
        ApplyMatrixSV(&Tm, (SVECTOR *)&P0, &P1);
        pKw->Dir_y = Dir_y;
        pKw->Pos_x = P1.x + pKw->pPos->x;
        pKw->Pos_y = Grand;
        pKw->Pos_z = P1.z + pKw->pPos->z;
        pKw->Be_flg |= KAGE_BE_DRAW;
        if (Flg != 0) {
            pKw->Be_flg &= ~KAGE_BE_DRAW;
        }
    }
}

/* Draws the shadows: a textured quad for each of the 50 with KAGE_BE_DRAW and without KAGE_BE_HIDDEN, its colour
   taken away from full, if it stands inside the current cut's area. Each way round the loop steps the three pointers
   itself (a for loop that steps them: 59 instructions differ). */
void Kage_work_sort(void) {
    MATRIX Tm;
    MATRIX Tm1; // never used
    VECTOR Tv0;
    N64Mtx *mtx;
    ShadowVtx *v;
    KAGE_WORK *pKw;
    VCUT *Vc;
    u32 i;
    u8 r;
    u8 gr;
    u8 b;
    u16 w;
    u32 col;

    if (!(G.Player.Be_flg & EM_BE_HIDDEN) || (G.System_flg & SYS_CRITICAL_DEATH)) {
        i = 50;
        mtx = gShadowMatrices;
        v = gShadowQuads[0];
        Vc = G.Cccut;
        gDPPipeSync(G.task2_gdl++);
        pKw = G.Kage;
        G.task2_gdl = cam_write_view_dl(G.task2_gdl);
        gSPClearGeometryMode(G.task2_gdl++, G_LIGHTING);
        gDPSetDepthSource(G.task2_gdl++, G_ZS_PIXEL);
        gSPTexture(G.task2_gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPSetRenderMode(G.task2_gdl++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
        gDPSetCombineMode(G.task2_gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetTextureLUT(G.task2_gdl++, G_TT_NONE);
        gDPLoadTextureBlock(G.task2_gdl++, gShadowTexture.texels, G_IM_FMT_I, G_IM_SIZ_8b,
                            gShadowTexture.width, gShadowTexture.height, 0, G_TX_CLAMP, G_TX_CLAMP,
                            G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        do {
            if (!(pKw->Be_flg & KAGE_BE_DRAW)) {
                mtx++;
                v += 4;
                pKw++;
                continue;
            }
            if (pKw->Be_flg & KAGE_BE_HIDDEN) {
                mtx++;
                v += 4;
                pKw++;
                continue;
            }
            Tm = gIdentityMatrix;
            RotMatrixX(gShadowRotX, &Tm);
            RotMatrixY(gShadowRotY, &Tm);
            RotMatrixZ(gShadowRotZ, &Tm);
            RotMatrixY(pKw->Dir_y, &Tm);
            Tm.t.x = pKw->Pos_x;
            Tm.t.y = pKw->Pos_y - 6;
            Tm.t.z = pKw->Pos_z;
            w = pKw->Half_x;
            v[0].ob[0] = -w;
            v[1].ob[0] = w;
            v[2].ob[0] = w;
            v[3].ob[0] = -w;
            v[0].ob[2] = -pKw->Half_z;
            v[1].ob[2] = -pKw->Half_z;
            v[2].ob[2] = pKw->Half_z;
            v[3].ob[2] = pKw->Half_z;
            if (pKw->Prim[0].col.c.code == 0) {
                if (pKw->Prim[0].col.c.r > 0xC0) {
                    r = 0xFF - pKw->Prim[0].col.c.r;
                } else if (pKw->Prim[0].col.c.r > 0x80) {
                    r = 0xC0 - pKw->Prim[0].col.c.r;
                } else {
                    r = 0x80 - pKw->Prim[0].col.c.r;
                }
                if (pKw->Prim[0].col.c.g > 0xC0) {
                    gr = 0xFF - pKw->Prim[0].col.c.g;
                } else if (pKw->Prim[0].col.c.g > 0x80) {
                    gr = 0xC0 - pKw->Prim[0].col.c.g;
                } else {
                    gr = 0x80 - pKw->Prim[0].col.c.g;
                }
                if (pKw->Prim[0].col.c.b > 0xC0) {
                    b = 0xFF - pKw->Prim[0].col.c.b;
                } else if (pKw->Prim[0].col.c.b > 0x80) {
                    b = 0xC0 - pKw->Prim[0].col.c.b;
                } else {
                    b = 0x80 - pKw->Prim[0].col.c.b;
                }
            } else {
                r = 0xC8 - pKw->Prim[0].col.c.r;
                gr = 0xC8 - pKw->Prim[0].col.c.g;
                b = 0xC8 - pKw->Prim[0].col.c.b;
            }
            col = (r << 24) | (gr << 16) | (b << 8) | 0xFF;
            if (pKw->Prim[0].col.c.code == 0) {
                gDPSetPrimColor(G.task2_gdl++, 0, 0, r, gr, b, 0x80);
            } else {
                gDPSetPrimColor(G.task2_gdl++, 0, 0, r, gr, b, pKw->Prim[0].col.c.r);
            }
            v[0].rgba = col;
            v[1].rgba = col;
            v[2].rgba = col;
            v[3].rgba = col;
            Tv0 = *(VECTOR *) &Tm.t;
            if (Hit_ck_point4(&Tv0.v, Vc)) {
                matrix_to_n64_mtx(&Tm, mtx);
                gSPMatrix(G.task2_gdl++, mtx, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPVertex(G.task2_gdl++, v, 4, 0);
                gSP1Quadrangle(G.task2_gdl++, 0, 1, 2, 3, 0);
            }
            pKw++;
            mtx++;
            v += 4;
        } while (--i != 0);
    }
}

/* Sets the shadow's colour; its alpha byte is kept. */
void Kage_work_color_set(KAGE_WORK *pK, u32 Color) {
    KAGE_WORK *light = pK;

    light->Prim[0].col.w = light->Prim[0].col.c.code | Color;
}

void Texture_Move(MODEL_WORK *pMw, u16 tex_page, u32 mvmu, s16 clut_plus) {

}

/* Scrolls the texture of the part's submeshes whose material's tex_index is id: dx << 8 and dy << 8 are
   added to their texture coordinates. A negative id does nothing. */
void part_scroll_texcoords(PARTS_W *part, s32 dx, s32 dy, s32 id) {
    SubMesh *e;
    s32 i;

    if (id < 0) {
        return;
    }
    e = part->block.mesh->items;
    i = part->block.mesh->num_items;
    for (;;) {
        MeshVtx *v;
        s32 j;

        if (--i == -1) {
            break;
        }
        if (e->material->tex_index == id) {
            j = e->num_vertices;
            v = e->vertices;
            while (--j != -1) {
                v->tc_s += dx << 8;
                v->tc_t += dy << 8;
                v++;
            }
        }
        e++;
    }
}

void Neck_Dir_ZY(Vec3i *pSv0, VECTOR *pSv1, SVECTOR *pRot, s16 Front_dir_y);

/* Turns the neck part toward pEnemy_neck's, a step a frame within its limits, about y and z. In Neck_flg, NECK_OFF
   stops it, NECK_AHEAD_Y and NECK_AHEAD_Z turn it back ahead, NECK_TO_POINT turns it to the point Neck_point_x to
   Neck_point_z, NECK_TO_ANGLES to Neck_point_y and z as angles, NECK_SHAKE and NECK_NOD shake and nod it
   Neck_point_x times, NECK_SCRIPT takes the script's speeds. */
void Rot_neck(ENEMY_WORK *pPm, s16 Cdir_y) {
    SVECTOR Rot;
    VECTOR V_point;
    ENEMY_WORK *pEm;
    PARTS_W *pP_ptr;
    PARTS_W *pEm_p_ptr;
    PARTS_W *part;
    u16 Sin_y;
    u16 Add_dir;
    s16 Hani;
    s16 Dir;
    s32 d;
    s32 back;
    s32 ahead;
    s32 idx;
    s16 *pNow_rot;

    if (!(pPm->Neck_flg & NECK_OFF)) {
        pEm = pPm->pEnemy_neck;
        idx = pPm->Neck_no;
        pP_ptr = pPm->pSin_parts_ptr;
        Sin_y = pP_ptr->Cdir.y;
        pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
        part = &pP_ptr[idx];
        V_point = *(VECTOR *) &pEm_p_ptr->Workm.t;
        if (pPm->Neck_flg & NECK_TO_POINT) {
            s16 y = pPm->Neck_point_y;
            s16 x;

            V_point.v.y = y;
            x = pPm->Neck_point_x;
            V_point.v.x = x;
            V_point.v.z = pPm->Neck_point_z;
            if ((y & 0xFFFF) == 0x8000) {
                pEm_p_ptr = &G.pEnemy[x]->pSin_parts_ptr[G.pEnemy[x]->Neck_no];
                if (x == 0x15) {
                    pEm_p_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
                }
                V_point = *(VECTOR *) &pEm_p_ptr->Workm.t;
            }
        }
        Neck_Dir_ZY(&part->Workm.t, &V_point, &Rot, Cdir_y + Sin_y);
        if (pPm->Neck_flg & NECK_TO_ANGLES) {
            Rot.x = 0;
            Rot.y = Sin_y + (pPm->Neck_point_y + Cdir_y);
            Rot.z = pPm->Neck_point_z;
        }
        if (pPm->Neck_flg & NECK_SHAKE) {
            if (pPm->Neck_point_z == 0) {
                pPm->Neck_point_z = 1;
                pPm->Neck_point_y = Sin_y + (part->Free.neck.L_rot_y + (Cdir_y - 0x80));
            }
            Rot.y = pPm->Neck_point_y;
        }
        if (pPm->Neck_flg & NECK_AHEAD_Y) {
            Rot.y = Sin_y + (Cdir_y + part->Cdir.y);
        }
        if (pPm->Neck_flg & NECK_AHEAD_Z) {
            Rot.z = part->Cdir.z;
        }
        if (pPm == pEm && !(pPm->Neck_flg & NECK_SCRIPT)) {
            Rot.y = Sin_y + (Cdir_y + part->Cdir.y);
            Rot.z = part->Cdir.z;
        }
        Add_dir = part->Free.neck.Add_dir_y;
        Hani = part->Free.neck.L_rot_y;
        if (pPm->Neck_flg & NECK_SCRIPT) {
            Add_dir = part->Free.neck.Sce_add_dir_y;
        }
        d = Rot.y - Cdir_y - (s16) Sin_y;
        if (((d + Hani) & 0xFFF) > Hani * 2) {
            Rot.y = (d & 0x800) ? (Cdir_y + Sin_y) - Hani : Hani + (Cdir_y + Sin_y);
        }
        pNow_rot = &part->Free.neck.N_rot_y;
        Dir = (Add_dir + (Rot.y - (part->Free.neck.N_rot_y + (Sin_y + (Cdir_y + part->Cdir.y))))) & 0xFFF;
        part->Free.neck.N_rot_y -= Add_dir;
        if (!(Dir & 0x800)) {
            part->Free.neck.N_rot_y += Add_dir * 2;
        }
        if (Dir < (s16) Add_dir * 2) {
            part->Free.neck.N_rot_y = Rot.y - (Sin_y + (Cdir_y + part->Cdir.y));
            if (pPm->Neck_flg & NECK_SHAKE) {
                pPm->Neck_point_x--;
                if (pPm->Neck_point_x == 0) {
                    pPm->Neck_flg = NECK_AHEAD_Y | NECK_AHEAD_Z;
                }
                back = Cdir_y + 0x80;
                ahead = pPm->Neck_point_y - back;
                back = (s16) Sin_y - ahead;
                pPm->Neck_point_y = Sin_y + (Cdir_y + back);
            }
        }
        part->Cdir.y += *pNow_rot;
        if (pPm->Neck_flg & NECK_NOD) {
            if (pPm->Neck_point_z == 0) {
                pPm->Neck_point_z = 1;
                pPm->Neck_point_y = part->Free.neck.L_rot_z;
            }
            Rot.z = pPm->Neck_point_y;
        }
        Add_dir = part->Free.neck.Add_dir_z;
        Hani = part->Free.neck.L_rot_z;
        if (pPm->Neck_flg & NECK_SCRIPT) {
            Add_dir = part->Free.neck.Sce_add_dir_z;
        }
        if (((Rot.z + Hani) & 0xFFF) > Hani * 2) {
            if (Rot.z & 0x800) {
                Rot.z = -Hani;
            } else {
                Rot.z = Hani;
            }
        }
        pNow_rot = &part->Free.neck.N_rot_z;
        Dir = (Add_dir + (Rot.z - (part->Cdir.z + part->Free.neck.N_rot_z))) & 0xFFF;
        part->Free.neck.N_rot_z -= Add_dir;
        if (!(Dir & 0x800)) {
            part->Free.neck.N_rot_z += Add_dir * 2;
        }
        if (Dir < (s16) Add_dir * 2) {
            part->Free.neck.N_rot_z = Rot.z - part->Cdir.z;
            if (pPm->Neck_flg & NECK_NOD) {
                if (Rot.z != 0) {
                    pPm->Neck_point_x--;
                    if (pPm->Neck_point_x == 0) {
                        pPm->Neck_flg = NECK_AHEAD_Y | NECK_AHEAD_Z;
                    }
                    pPm->Neck_point_y = 0;
                }
                if ((pPm->Neck_flg & NECK_NOD) && Rot.z == 0) {
                    pPm->Neck_point_y = part->Free.neck.L_rot_z;
                }
            }
        }
        part->Cdir.z += *pNow_rot;
        RotMatrix(&part->Cdir, &part->M);
        part->Cdir.y -= part->Free.neck.N_rot_y;
        part->Cdir.z -= *pNow_rot;
    }
}

/* Turns part Neck_no toward pEnemy_ptr's, about y only, by Add_dir_y a frame and at most L_rot_y to each side.
   NECK_OFF stops it, NECK_AHEAD_Y turns it back ahead, NECK_SCRIPT takes the script's speed. */
void Rot_neck_em(ENEMY_WORK *pPm, s16 Cdir_y) {
    SVECTOR Rot;
    VECTOR V_point;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pEm;
    PARTS_W *pEm_p_ptr;
    s16 Sin_y;
    s16 ang;
    s16 Add_dir;
    s16 Hani;
    s32 d;
    s16 v;

    if (!(pPm->Neck_flg & NECK_OFF)) {
        pEm = pPm->pEnemy_ptr;
        pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
        Sin_y = pPm->pSin_parts_ptr->Cdir.y;
        ang = Cdir_y + Sin_y;
        pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
        V_point = *(VECTOR *)&pEm_p_ptr->Workm.t;
        Neck_Dir_ZY(&pP_ptr->Workm.t, &V_point, &Rot, ang);
        if (pPm->Neck_flg & NECK_AHEAD_Y) {
            Rot.y = Sin_y + (Cdir_y + pP_ptr->Cdir.y);
        }
        if (pPm == pEm) {
            Rot.y = Sin_y + (Cdir_y + pP_ptr->Cdir.y);
            Rot.z = 0;
        }
        Add_dir = pP_ptr->Free.neck.Add_dir_y;
        Hani = pP_ptr->Free.neck.L_rot_y;
        if (pPm->Neck_flg & NECK_SCRIPT) {
            Add_dir = pP_ptr->Free.neck.Sce_add_dir_y;
        }
        d = Rot.y - Cdir_y - Sin_y;
        if (((d + Hani) & 0xFFF) > Hani * 2) {
            Rot.y = (d & 0x800) ? ang - Hani : Hani + ang;
        }
        v = (Add_dir + (Rot.y - (pP_ptr->Free.neck.N_rot_y + (Sin_y + (Cdir_y + pP_ptr->Cdir.y))))) & 0xFFF;
        pP_ptr->Free.neck.N_rot_y -= Add_dir;
        if (!(v & 0x800)) {
            pP_ptr->Free.neck.N_rot_y += Add_dir << 1;
        }
        if (v < Add_dir * 2) {
            pP_ptr->Free.neck.N_rot_y = Rot.y - (Sin_y + (Cdir_y + pP_ptr->Cdir.y));
        }
        pP_ptr->Cdir.y += pP_ptr->Free.neck.N_rot_y;
        RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        pP_ptr->Cdir.y -= pP_ptr->Free.neck.N_rot_y;
    }
}

/* Rot_neck_em with the turn handed back in *pDir instead of put into the part's matrix. */
void Rot_neck_em_n(ENEMY_WORK *pPm, s16 Cdir_y, s16 *pDir) {
    SVECTOR Rot;
    VECTOR V_point;
    PARTS_W *pP_ptr;
    ENEMY_WORK *pEm;
    PARTS_W *pEm_p_ptr;
    s16 ang;
    s16 Sin_y;
    s16 Add_dir;
    s16 Hani;
    s32 d;
    s16 v;

    if (!(pPm->Neck_flg & NECK_OFF)) {
        pEm = pPm->pEnemy_ptr;
        pP_ptr = &pPm->pSin_parts_ptr[pPm->Neck_no];
        Sin_y = pPm->pSin_parts_ptr->Cdir.y;
        ang = Cdir_y + Sin_y;
        pEm_p_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
        V_point = *(VECTOR *)&pEm_p_ptr->Workm.t;
        Neck_Dir_ZY(&pP_ptr->Workm.t, &V_point, &Rot, ang);
        if (pPm->Neck_flg & NECK_AHEAD_Y) {
            Rot.y = Sin_y + (Cdir_y + pP_ptr->Cdir.y);
        }
        if (pPm == pEm) {
            Rot.y = Sin_y + (Cdir_y + pP_ptr->Cdir.y);
            Rot.z = 0;
        }
        Add_dir = pP_ptr->Free.neck.Add_dir_y;
        Hani = pP_ptr->Free.neck.L_rot_y;
        if (pPm->Neck_flg & NECK_SCRIPT) {
            Add_dir = pP_ptr->Free.neck.Sce_add_dir_y;
        }
        d = Rot.y - Cdir_y - Sin_y;
        if (((d + Hani) & 0xFFF) > Hani * 2) {
            Rot.y = (d & 0x800) ? ang - Hani : Hani + ang;
        }
        v = (Add_dir + (Rot.y - (pP_ptr->Free.neck.N_rot_y + (Sin_y + (Cdir_y + pP_ptr->Cdir.y))))) & 0xFFF;
        pP_ptr->Free.neck.N_rot_y -= Add_dir;
        if (!(v & 0x800)) {
            pP_ptr->Free.neck.N_rot_y += Add_dir << 1;
        }
        if (v < Add_dir * 2) {
            pP_ptr->Free.neck.N_rot_y = Rot.y - (Sin_y + (Cdir_y + pP_ptr->Cdir.y));
        }
        *pDir = pP_ptr->Free.neck.N_rot_y;
    }
}

/* The two angles from one point to another: pRot->y its heading on the ground plane, pRot->z its
   pitch. With no x difference the heading is straight along z by its sign, with none at all y is left
   as it is; the pitch goes the same way. */
void Neck_Dir_ZY(Vec3i *pSv0, VECTOR *pSv1, SVECTOR *pRot, s16 Front_dir_y) {
    s32 x = pSv1->v.x - pSv0->x;
    s32 z = pSv1->v.z - pSv0->z;
    s32 y = pSv0->y - pSv1->v.y;
    s32 F2 = SquareRoot0(x * x + z * z);
    s32 a;

    if (z != 0) {
        a = !(z & 0x80000000) * 0x800;
        a += 0x400;
        pRot->y = a;
    }
    if (x != 0) {
        pRot->y = (0x1000 - (((u32) x >> 20) & 0x800) - catan((z << 12) / x)) & 0xFFF;
    }
    if (y != 0) {
        a = !(y & 0x80000000) * 0x800;
        a += 0xC00;
        pRot->z = a;
    }
    if (F2 != 0) {
        pRot->z = (0x1000 - catan((y << 12) / F2)) & 0xFFF;
    }
}

/* The object's matrix from its rotation, part 0's world matrix from it, then the hair, part 9, swung
   under it (Kami_rot05). */
void Op_PartsSort00(ENEMY_WORK *pEm) {
    MATRIX m_ls; // never used
    MATRIX m_w;
    MATRIX tmp_m; // never used
    VECTOR s_newpos;
    VECTOR j_newpos;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    PARTS_W *pO_ptr = pP_ptr;
    s16 y;

    RotMatrix(&pEm->Cdir, &pEm->M);
    pP_ptr += 9;
    CompM(&pEm->M, &pO_ptr->M, &m_w);
    y = pEm->Cdir.y + pO_ptr->Cdir.y;
    pO_ptr->Cdir.z &= 0xFFF;
    Kami_rot05(pP_ptr, &m_w, 400, 0, 40, 4, 0, 400, 0, 24, 4, 0, y);
}

/* Swings hair segment no (part 15 + no): hung from its parent's new place, it points at where
   its end was in the last frame, within the segment's limits. */
void hair_segment_swing(ENEMY_WORK *pEm, s32 no, s16 yaw) {
    u8 unused[0x10]; /* the game's frame holds 0x10 bytes below pos, 8 above ofs */
    Vec3i pos;
    SVECTOR ofs;
    SVECTOR unused2;
    MATRIX m;
    SVECTOR rel;
    Vec3i end;
    SVECTOR d;
    Vec3i out;
    HairSegment *limb = gHairSegments[no];
    PARTS_W *part = &pEm->pSin_parts_ptr[no + 15];
    PARTS_W *parent;
    u16 z;
    MATRIX *pm;
    Vec3i *wp;
    s32 a;
    s32 n;

    if (limb->from_prev == 0) {
        parent = &pEm->pSin_parts_ptr[8];
        z = pEm->pSin_parts_ptr->Cdir.z + parent->Cdir.z;
    } else {
        parent = &pEm->pSin_parts_ptr[no + 14];
        z = parent->Cdir.z;
    }
    rel.x = limb->end_x * 0x10;
    rel.y = limb->end_y * 0x10;
    pm = &parent->Workm;
    rel.z = 0;
    ApplyMatrix(&part->Workm, &rel, &end);
    wp = &part->Workm.t;
    end.x = (end.x >> 4) + wp->x;
    end.y = (end.y >> 4) + wp->y;
    end.z = (end.z >> 4) + wp->z;
    ofs.x = part->M.t.x << 4;
    ofs.y = part->M.t.y << 4;
    ofs.z = part->M.t.z << 4;
    ApplyMatrix(pm, &ofs, &pos);
    wp->x = pos.x = (pos.x >> 4) + pm->t.x;
    wp->y = pos.y = (pos.y >> 4) + pm->t.y;
    wp->z = pos.z = (pos.z >> 4) + pm->t.z;
    d.x = (end.x - pos.x) << 4;
    d.y = (end.y - pos.y) << 4;
    d.z = (end.z - pos.z) << 4;
    m = gIdentityMatrix;
    RotMatrixY(-yaw, &m);
    ApplyMatrix(&m, &d, &out);
    n = math_atan2_asin_table(out.y, out.x) * 651.8986206f;
    a = (limb->angle_ofs + (s16) z - n) & 0xFFF;
    if (a > 0x800) {
        a -= 0x1000;
    }
    if (a > limb->angle_max) {
        a = limb->angle_max;
    }
    if (a < limb->angle_min) {
        a = limb->angle_min;
    }
    part->Cdir.z = z - a + (a >> 4);
    part->Cdir.x = 0;
    part->Cdir.y = yaw;
    RotMatrixYXZ(&part->Cdir, &part->Workm);
}

/* Part 8's world matrix, then the four hair segments that hang from it (hair_segment_swing). */
void Op_PartsSort05(ENEMY_WORK *pEm) {
    MATRIX m_ls; // never used
    MATRIX m_w;
    MATRIX tmp_m; // never used
    VECTOR s_newpos;
    VECTOR j_newpos;
    PARTS_W *pP_ptr;
    PARTS_W *o_ptr;
    PARTS_W *pO_ptr;
    s16 rot_y;

    pO_ptr = o_ptr = pP_ptr = pEm->pSin_parts_ptr;
    o_ptr += 8;
    /* The first hair part, then never used (hair_segment_swing finds it itself). */
    pP_ptr += 15;
    if (!(pEm->Be_flg & EM_BE_HAIR_KEEPS_M)) {
        RotMatrix(&pEm->Cdir, &pEm->M);
    }
    CompM(&pEm->M, &pO_ptr->M, &m_w);
    CompM(&m_w, &o_ptr->M, &o_ptr->Workm);
    rot_y = pEm->Cdir.y + pO_ptr->Cdir.y + o_ptr->Cdir.y;
    pO_ptr->Cdir.z &= 0xFFF;
    if (!(pEm->Neck_flg & NECK_OFF)) {
        rot_y += o_ptr->Free.neck.N_rot_y;
    }
    hair_segment_swing(pEm, 0, rot_y);
    hair_segment_swing(pEm, 1, rot_y);
    hair_segment_swing(pEm, 2, rot_y);
    hair_segment_swing(pEm, 3, rot_y);
}

/* Op_PartsSort00 for Sherry's model, whose pendant is part 15. Part 0's world matrix is kept in the part. */
void Op_PartsSort06(ENEMY_WORK *pEm) {
    MATRIX m_ls;
    MATRIX m_w; // never used
    MATRIX tmp_m;
    VECTOR s_newpos;
    VECTOR j_newpos;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    PARTS_W *pO_ptr = pP_ptr;
    s16 y;

    pP_ptr += 15;
    if (!(pEm->Be_flg & EM_BE_HAIR_KEEPS_M)) {
        RotMatrix(&pEm->Cdir, &pEm->M);
    }
    CompM(&pEm->M, &pO_ptr->M, &pO_ptr->Workm);
    y = pEm->Cdir.y + pO_ptr->Cdir.y;
    pO_ptr->Cdir.z &= 0xFFF;
    Kami_rot05(pP_ptr, &pO_ptr->Workm, 400, 100, 48, 4, 0, 50, 0, 48, 6, 0, y);
}

/* Swings the hair part pP_ptr under the matrix opw: the two angles of its swing (Free.hair) are
   pulled back by ow and ow_x and damped by air_u and air_u_x. now_y is the part's new heading.
   The read of work_m.m[2][1] has to stay between the two stores of j_newpos.y. For the second point
   (j_newpos_x) work_sv.x is stored twice and work_sv.y not at all, in the game too. */
void Kami_rot05(PARTS_W *pP_ptr, MATRIX *opw, s16 jyu, s16 mg, s16 ow, s16 air_u, s16 z_under, s16 jyu_x, s16 mg_x,
    s16 ow_x, s16 air_u_x, s16 x_under, s16 now_y) {
    MATRIX work_m;
    SVECTOR work_sv;
    Vec3i j_newpos;
    Vec3i j_newpos_x;
    Vec3i work_v;
    MATRIX M;
    MATRIX M1;
    MATRIX *wm;
    PARTS_W *player;
    s16 len;
    s16 yaw;
    s16 pitch;
    s32 n;
    s32 y;
    s32 k;
    s32 mul;
    s32 mul2;
    s32 z;
    u16 half;

    /* x and y as one word, y 0 */
    *(s32 *) &work_sv = ((u16) pP_ptr->Cdir.x + (u16) pP_ptr->Free.hair.rot_x) << 16;
    work_sv.z = pP_ptr->Cdir.z + pP_ptr->Free.hair.rot_z;
    RotMatrixYXZ(&work_sv, &work_m);
    RotMatrixY(pP_ptr->Cdir.y, &work_m);
    wm = &pP_ptr->Workm;
    half = jyu;
    *(s32 *) &work_sv = half; /* x 0 and y jyu as one word */
    work_sv.z = 0;
    ApplyMatrix(&work_m, &work_sv, &j_newpos);
    len = jyu_x - jyu;
    j_newpos.x += wm->t.x;
    mul = work_m.m[1][1];
    j_newpos_x.x = j_newpos.x + ((len * work_m.m[0][1]) >> 12);
    j_newpos.y += wm->t.y;
    y = j_newpos.y + mg_x;
    y += (len * mul) >> 12;
    mul2 = work_m.m[2][1];
    j_newpos.y += mg;
    j_newpos_x.y = y;
    z = j_newpos.z;
    player = G.Player.pSin_parts_ptr;
    j_newpos.z = z + wm->t.z;
    work_sv.y = jyu_x;
    j_newpos_x.z = j_newpos.z + ((len * mul2) >> 12);
    CompM(&G.Player.M, &player->M, &M);
    CompM(&M, &player[8].M, &player[8].Workm);
    M = gIdentityMatrix;
    M.t.x = j_newpos.x;
    M.t.y = j_newpos.y;
    M.t.z = j_newpos.z;
    MulLMatrix(&player[8].Workm, &M, &M1);
    work_sv.x = (u16) pP_ptr->M.t.x * 0x10;
    work_sv.y = (u16) pP_ptr->M.t.y * 0x10;
    work_sv.z = (u16) pP_ptr->M.t.z * 0x10;
    ApplyMatrix(opw, &work_sv, &work_v);
    wm->t.x = (work_v.x >> 4) + opw->t.x;
    wm->t.y = (work_v.y >> 4) + opw->t.y;
    wm->t.z = (work_v.z >> 4) + opw->t.z;
    work_m = gIdentityMatrix;
    RotMatrixY(-pP_ptr->Cdir.y, &work_m);
    work_sv.x = ((u16) wm->t.x - (u16) j_newpos.x) * 4;
    work_sv.y = ((u16) wm->t.y - (u16) j_newpos.y) * 4;
    work_sv.z = ((u16) wm->t.z - (u16) j_newpos.z) * 4;
    ApplyMatrix(&work_m, &work_sv, &work_v);
    yaw = W_rot(work_v.x, work_v.y);
    work_sv.x = ((u16) wm->t.x - (u16) j_newpos_x.x) * 4;
    work_sv.x = ((u16) wm->t.y - (u16) j_newpos_x.y) * 4;
    work_sv.z = ((u16) wm->t.z - (u16) j_newpos_x.z) * 4;
    RotMatrixZ(-(pP_ptr->Cdir.z + pP_ptr->Free.hair.rot_z), &work_m);
    ApplyMatrix(&work_m, &work_sv, &work_v);
    pitch = W_rot_x(work_v.z * -1, work_v.y);
    k = (ow * rsin(yaw - z_under)) >> 12;
    n = (u16) pP_ptr->Free.hair.rot_z - pP_ptr->Free.hair.rot_z / air_u - k;
    pP_ptr->Free.hair.rot_z = n & 0xFFF;
    if (n & 0x800) {
        pP_ptr->Free.hair.rot_z = (n & 0xFFF) - 0x1000;
    }
    n = (u16) pP_ptr->Free.hair.rot_x - pP_ptr->Free.hair.rot_x / air_u_x
        - ((ow_x * rsin(pitch - x_under)) >> 12);
    pP_ptr->Free.hair.rot_x = n & 0xFFF;
    if (n & 0x800) {
        pP_ptr->Free.hair.rot_x = (n & 0xFFF) - 0x1000;
    }
    pP_ptr->Cdir.z = yaw;
    *(s32 *) &pP_ptr->Cdir = pitch << 16; /* x pitch and y 0 as one word */
    work_m = gIdentityMatrix;
    RotMatrixYXZ(&pP_ptr->Cdir, wm);
    pP_ptr->Cdir.y = now_y;
    RotMatrixY(now_y, wm);
}

/* The angle of (rxz, ry), 0x1000 a turn: 0x1400 or 0xC00 by rxz's sign when ry is 0. (The + 0xC00 in one
   statement with the first: 20 instructions differ.) */
s16 W_rot(s16 rxz, s16 ry) {
    s16 rot = !(rxz & 0x80000000) * 0x800;
    s32 y;

    rot += 0xC00;
    y = -ry;
    if (y != 0) {
        rot = catan((rxz << 12) / y);
        if (y < 0) {
            rot += 0x800;
        }
    }
    return rot;
}

/* The angle of (rxz, ry), 0x1000 a turn: 0xC00 or 0x400 by rxz's sign when ry is 0. */
s16 W_rot_x(s16 rxz, s16 ry) {
    s16 rot;
    s32 x;
    s32 y;

    rot = !(rxz & 0x80000000) * 0x800;
    rot += 0x400;
    y = -ry;
    if (y != 0) {
        x = rxz << 12;
        rot = catan(x / y);
        if (y < 0) {
            rot *= -1;
        }
    }
    return rot;
}

/* loads the current room's file (if it has one) at the free pointer and keeps where */
void room_load_anim_file(void) {
    u16 **t;

    if (G.Status_flg & STATUS_CLAIRE) {
        t = pRoomRbjFilesClaire;
    } else {
        t = pRoomRbjFilesLeon;
    }
    if (t[G.Stage_no][G.Room_no] != 0xFFFF) {
        G.pRoom->pRbj = (u32 *)G.pFree_work;
        G.pFree_work = asset_load_pair_list(
            t[G.Stage_no][G.Room_no], G.pFree_work);
    }
}

/* Hands the room's own animations (ROOM_WORK.pRbj) to the objects that use them. An entry's first word has a
   bit per object: bit 0 the player (bit 31 under STATUS_4TH_SURVIVOR), bit n object n of G.pEnemy.
   (The two stores once, under one condition: 58 instructions differ.) */
void Rbj_set(void) {
    u8 i;
    u8 j;
    u8 *Top_p;
    u32 *Head;
    u32 *H;
    u32 Bit;

    Top_p = (u8 *)G.pRoom->pRbj;
    i = 0;
    if (Top_p != NULL) {
        j = Top_p[7];
        Head = (u32 *)(Top_p + *(u32 *)Top_p);
        do {
            H = (u32 *)(Top_p + Head[0]);
            Bit = *H;
            if (G.Status_flg & STATUS_4TH_SURVIVOR) {
                if (Bit & 0x80000000) {
                    G.Player.pRoom_kan_t_ptr = (s32)(H + 1);
                    G.Player.pRoom_seq_t_ptr = (s32)(Top_p + Head[1]);
                }
            } else if (Bit & 1) {
                G.Player.pRoom_kan_t_ptr = (s32)(H + 1);
                G.Player.pRoom_seq_t_ptr = (s32)(Top_p + Head[1]);
            }
            for (Bit >>= 1; Bit != 0; Bit >>= 1, i++) {
                if ((Bit & 1) && (G.pEnemy[i + 1]->Be_flg & EM_BE_ACTIVE)) {
                    G.pEnemy[i + 1]->pRoom_kan_t_ptr = (s32)(H + 1);
                    G.pEnemy[i + 1]->pRoom_seq_t_ptr = (s32)(Top_p + Head[1]);
                }
            }
            Head += 2;
            i = 0;
        } while (--j);
    }
}

/* Sets the enemy's bit (Em_set_flg) among the killed: in Enemy_flg2 from stage 3 on or with STATUS_4TH_SURVIVOR,
   else in Enemy_flg. */
void Em_dead_flg_on(ENEMY_WORK *pEm) {
    if (G.Stage_no >= 3) {
        Flg_on(G.Enemy_flg2, pEm->Em_set_flg);
    } else if (G.Status_flg & STATUS_4TH_SURVIVOR) {
        Flg_on(G.Enemy_flg2, pEm->Em_set_flg);
    } else {
        Flg_on(G.Enemy_flg, pEm->Em_set_flg);
    }
}

/* Sets up the five joints of the body's skin (Aida_jh0_head, 1, 2, 4 and 5) in the buffer at Mem_top; returns its
   end. */
s32 Aida_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh0_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh1_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh2_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh4_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, Aida_jh5_head, Mem_top);
}

/* Builds the parts' world matrices down the hierarchy 0 -> 1 -> 2, 1 -> 5, 0 -> 9, 0 -> 12. */
void Aida_Jh_move(ENEMY_WORK *pEm) {
    MATRIX M; // never used
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix(&pEm->Cdir, &pEm->M);
    CompM(&pEm->M, &pP_ptr[0].M, &pP_ptr[0].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr[1].Workm, &pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(&pP_ptr[1].Workm, &pP_ptr[5].M, &pP_ptr[5].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[9].M, &pP_ptr[9].Workm);
    CompM(&pP_ptr[0].Workm, &pP_ptr[12].M, &pP_ptr[12].Workm);
    MulJh(pEm, pP_ptr, Aida_jh0_head);
    MulJh(pEm, pP_ptr, Aida_jh1_head);
    MulJh(pEm, pP_ptr, Aida_jh2_head);
    MulJh(pEm, pP_ptr, Aida_jh4_head);
    MulJh(pEm, pP_ptr, Aida_jh5_head);
    Aida_Jh_sort(pEm);
}

/* Sets up the joint at part 2 (Kg_jh0_head) in the buffer at Mem_top; returns its end. */
s32 Kg_Jh_init(ENEMY_WORK *pEm, u32 Mem_top) {
    return Jh_set(pEm, &pEm->pSin_parts_ptr[2], Kg_jh0_head, Mem_top);
}

/* Moves the vertices of part 2's joint (MulJh), then draws the part. */
void Kg_Jh_move(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = &pEm->pSin_parts_ptr[2];

    MulJh(pEm, pP_ptr, Kg_jh0_head);
    Jh_sort(pEm, pP_ptr);
}

s32 obj_heap_load_stub(ENEMY_WORK *pEm, s32 mem_top) {
    return mem_top;
}

/* Runs the object's joints and draws it, then, when the room shows a mirror and the object is in
   it, once more with the mirror's parts (pM_char_ptr) and the mirror's camera. */
void obj_skin_draw_with_mirror(ENEMY_WORK *pEm) {
    MATRIX camera;
    PARTS_W *parts = pEm->pSin_parts_ptr;
    PARTS_W *own;

    MulJh(pEm, parts, gKind5aJoint);
    Jh_sort(pEm, parts);
    if (G.Status_flg & STATUS_MIRROR) {
        if (G.Mirror_flg == 2
            || Mirror_in_view(&G.pRoom->pRcut[G.Cut_no],
                                    G.Mirror_flg, &pEm->M.t)) {
            Parts_work_cp(pEm);
            own = pEm->pSin_parts_ptr;
            pEm->pSin_parts_ptr = pEm->pM_char_ptr;
            MulJh(pEm, parts, gKind5aJoint);
            camera = GsWSMATRIX;
            GsWSMATRIX = GsMWSMATRIX;
            Jh_sort(pEm, pEm->pSin_parts_ptr);
            GsWSMATRIX = camera;
            pEm->pSin_parts_ptr = own;
        }
    }
}

/* Points the table's arrays into the buffer at Mem_top and fills three of them from the part's mesh
   vertices: positions plus Parts0_off, positions plus Parts1_off, and normals scaled up plus Parts1_off.
   Returns the end of the buffer. */
s32 Jh_set(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh, u32 Mem_top) {
    MeshVtx *vtx[8];
    JH_HEAD *pJt = pJhh;
    u32 Num = pJt->Vn_num;
    s32 size = Num * 8;
    PartMesh *mesh;
    s16 *list;
    s16 *groups;
    SubMesh *sub;
    u32 i;
    JH_TBL *e;
    SVECTOR *pSv0;
    SVECTOR *pOff;
    MeshVtx *v;

    pJt->p0Vec = (SVECTOR *) Mem_top;
    Mem_top += size;
    pJt->p0Nor = (SVECTOR *) Mem_top;
    Mem_top += size;
    pJt->p1Vec = (SVECTOR *) Mem_top;
    Mem_top += size;
    pJt->p1Nor = (SVECTOR *) Mem_top;
    mesh = pH_parts->block.mesh;
    Mem_top += size;
    if (mesh->shared_verts != NULL) {
        groups = list = mesh->shared_verts;
        sub = mesh->items;
        for (i = 0; i < mesh->num_items; i++) {
            vtx[i] = sub->vertices;
            sub++;
        }
        for (; i < 8; i++) {
            vtx[i] = NULL;
        }
        i = *(s32 *) groups;
        groups += 2;
        pSv0 = (SVECTOR *) Mem_top;
        pOff = &pJt->Parts0_off;
        e = pJt->pJh;
        pJt->p0Ovec = (SVECTOR *) Mem_top;
        list += i * 2 + 2;
        i = Num;
        Mem_top += i * 8;
        do {
            s16 *ref = (s16 *) (groups[e->Point * 2 + 1] * 4 + (s32) list);
            MeshVtx *v = &vtx[ref[0]][ref[1]];

            e++;
            pSv0->x = v->x + pOff->x;
            pSv0->y = v->y + pOff->y;
            pSv0->z = v->z + pOff->z;
            pSv0++;
        } while (--i != 0);
        i = Num;
        pSv0 = (SVECTOR *) Mem_top;
        pOff = &pJt->Parts1_off;
        pJt->p1Ovec = (SVECTOR *) Mem_top;
        Mem_top += i * 8;
        e = pJt->pJh;
        do {
            s16 *ref = (s16 *) (groups[e->Point * 2 + 1] * 4 + (s32) list);
            MeshVtx *v = &vtx[ref[0]][ref[1]];

            e++;
            pSv0->x = v->x + pOff->x;
            pSv0->y = v->y + pOff->y;
            pSv0->z = v->z + pOff->z;
            pSv0++;
        } while (--i != 0);
        i = Num;
        pSv0 = (SVECTOR *) Mem_top;
        pJt->normals = (SVECTOR *) Mem_top;
        Mem_top += i * 8;
        e = pJt->pJh;
        do {
            s16 *ref = (s16 *) (groups[e->Point * 2 + 1] * 4 + (s32) list);
            MeshVtx *v = &vtx[ref[0]][ref[1]];

            e++;
            pSv0->x = v->cn.s[0] * 256 + pOff->x;
            pSv0->y = v->cn.s[1] * 256 + pOff->y;
            pSv0->z = v->cn.s[2] * 256 + pOff->z;
            pSv0++;
        } while (--i != 0);
    }
    return Mem_top;
}

/* Moves the vertices shared by two parts: each joint vertex is put through the two parts' world
   matrices, blended by its weight, and copied to every mesh vertex of its group.
   The outer loop is a label and a goto (a do-while here: 76 instructions differ). */
void MulJh(ENEMY_WORK *pEm, PARTS_W *pH_parts, JH_HEAD *pJhh) {
    MeshVtx *vtx[8];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    JH_HEAD *pJt = pJhh;
    PartMesh *mesh = pH_parts->block.mesh;
    s16 *list;
    s16 *groups;
    SubMesh *sub;
    u32 i;

    if (mesh->shared_verts != NULL) {
        JH_TBL *e;
        SVECTOR *pSv0;
        SVECTOR *pSv1;
        SVECTOR *nrm;
        MATRIX *m0;
        MATRIX *m1;

        groups = list = mesh->shared_verts;
        sub = mesh->items;
        for (i = 0; i < mesh->num_items; i++) {
            vtx[i] = sub->vertices;
            sub++;
        }
        for (; i < 8; i++) {
            vtx[i] = NULL;
        }
        i = *(s32 *) groups;
        groups += 2;
        e = pJt->pJh;
        pSv0 = pJt->p0Ovec;
        pSv1 = pJt->p1Ovec;
        nrm = pJt->normals;
        list += i * 2 + 2;
        m0 = &pEm->pSin_parts_ptr[pJt->Parts0_no].Workm;
        m1 = &pEm->pSin_parts_ptr[pJt->Parts1_no].Workm;
        i = pJt->Vn_num;
    next:
        {
            u16 Per = e->Per;
            u16 *q;
            u16 n;

            if (Per != 0) {
                ApplyMatrixSV(m0, pSv0, &a);
                ApplyMatrixSV(m0, nrm, &b);
                a.x += m0->t.x;
                a.y += m0->t.y;
                a.z += m0->t.z;
            }
            if (Per == 0) {
                ApplyMatrixSV(m1, pSv1, &a);
                ApplyMatrixSV(m1, nrm, &b);
                a.x += m1->t.x;
                a.y += m1->t.y;
                a.z += m1->t.z;
            } else if (Per < 0x1000) {
                u16 Per2;

                ApplyMatrixSV(m1, pSv1, &c);
                ApplyMatrixSV(m1, nrm, &d);
                Per2 = 0x1000 - Per;
                c.x += m1->t.x;
                c.y += m1->t.y;
                c.z += m1->t.z;
                a.x = (a.x * Per + c.x * Per2) >> 12;
                a.y = (a.y * Per + c.y * Per2) >> 12;
                a.z = (a.z * Per + c.z * Per2) >> 12;
                b.x = (b.x * Per + d.x * Per2) >> 12;
                b.y = (b.y * Per + d.y * Per2) >> 12;
                b.z = (b.z * Per + d.z * Per2) >> 12;
            }
            q = (u16 *) list + groups[e->Point * 2 + 1] * 2;
            n = groups[e->Point * 2];
            for (; n != 0; n--) {
                MeshVtx *v;

                v = vtx[*q++];
                v += *q++;
                v->x = a.x;
                v->y = a.y;
                v->z = a.z;
                v->cn.u[0] = b.x >> 8;
                v->cn.u[1] = b.y >> 8;
                v->cn.u[2] = b.z >> 8;
            }
            nrm++;
            pSv1++;
            i--;
            e++;
            pSv0++;
        }
        if (i != 0) {
            goto next;
        }
    }
}

/* Queues part 0 for drawing, its vertices being in the world already, when the object stands in the current cut's
   area and EM_BE_HIDDEN does not hide it. */
void Aida_Jh_sort(ENEMY_WORK *pEm) {
    MATRIX M;
    MATRIX M1; // never used
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    draw_set_obj_position_stub(&pP_ptr->Workm.t);
    matrix_copy(&gIdentityMatrix, &M);
    if (Hit_ck_point4(&pEm->M.t, G.Cccut) && !(pEm->Be_flg & EM_BE_HIDDEN)) {
        matrix_to_n64_mtx(&gIdentityMatrix, &pP_ptr->block.mtx);
        draw_queue_part(pP_ptr, &pEm->block, 0);
    }
}

/* Queues a part for drawing, its vertices being in the world already, under Aida_Jh_sort's tests. PARTS_BE_SCALE
   scales it by Size along its own axes, PARTS_BE_SCALE_WORLD along the world's, both about its own place. */
void Jh_sort(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    MATRIX M;
    MATRIX M1; // never used
    MATRIX M2;
    MATRIX M3;
    MATRIX M4;
    MATRIX M5; // never used
    MATRIX M6;
    Vec3i V;

    if (pP_ptr->Be_flg & PARTS_BE_ACTIVE) {
        draw_set_obj_position_stub(&pEm->pSin_parts_ptr->Workm.t);
        matrix_copy(&gIdentityMatrix, &M);
        if (pP_ptr->Be_flg & PARTS_BE_SCALE) {
            M2 = pP_ptr->Workm;
            V.x = pP_ptr->Size.x;
            V.y = pP_ptr->Size.y;
            V.z = pP_ptr->Size.z;
            ScaleMatrix(&M2, &V);
            TransposeMatrix(&pP_ptr->Workm, &M3);
            M3.t.x = 0;
            M3.t.y = 0;
            M3.t.z = 0;
            M4 = gIdentityMatrix;
            M4.t.x = -M2.t.x;
            M4.t.y = -M2.t.y;
            M4.t.z = -M2.t.z;
            CompM(&M3, &M4, &M3);
            CompM(&M2, &M3, &M2);
            matrix_copy(&M2, &M);
        }
        if (pP_ptr->Be_flg & PARTS_BE_SCALE_WORLD) {
            M2 = gIdentityMatrix;
            M2.t.x = pP_ptr->Workm.t.x;
            M2.t.y = pP_ptr->Workm.t.y;
            M2.t.z = pP_ptr->Workm.t.z;
            V.x = pP_ptr->Size.x;
            V.y = pP_ptr->Size.y;
            V.z = pP_ptr->Size.z;
            ScaleMatrix(&M2, &V);
            M3 = gIdentityMatrix;
            M3.t.x = -M2.t.x;
            M3.t.y = -M2.t.y;
            M3.t.z = -M2.t.z;
            CompM(&M2, &M3, &M2);
            matrix_copy(&M2, &M);
        }
        if (Hit_ck_point4(&pEm->M.t, G.Cccut) && !(pEm->Be_flg & EM_BE_HIDDEN)) {
            matrix_to_n64_mtx(&M, &pP_ptr->block.mtx);
            draw_queue_part(pP_ptr, &pEm->block, 0);
        }
    }
}
