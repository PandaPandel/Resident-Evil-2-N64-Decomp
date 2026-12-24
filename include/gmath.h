#ifndef GMATH_H
#define GMATH_H

/* The maths: the PlayStation's matrix and vector calls (fixed point), the N64's float matrices, the tables, and the
   camera. */

#include "common.h"
#include "game.h"

/* The camera and its projection. */
typedef struct {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ Mtx view_mtx; /* multiplied onto the projection (cam_write_view_dl) */
    /* 0x080 */ s32 eye[3]; /* where it stands: x, y, z */
    /* 0x08C */ s32 at[3]; /* where it looks */
    /* 0x098 */ s32 proj_dist; /* the projection distance, SetGeomScreen's argument << 7 */
    /* 0x09C */ u8 pad9C[0xA0 - 0x9C];
    /* 0x0A0 */ s16 vscale_x;
    /* 0x0A2 */ s16 vscale_y;
    /* 0x0A4 */ s16 vscale_z;
    /* 0x0A6 */ s16 vscale_w;
    /* 0x0A8 */ u16 vtrans_x; /* ST_Om_trans computes vtrans_y in u16 */
    /* 0x0AA */ u16 vtrans_y;
    /* 0x0AC */ s16 vtrans_z;
    /* 0x0AE */ s16 vtrans_w;
    /* 0x0B0 */ Mtx proj_mtx; /* the projection (guPerspective) */
    /* 0x0F0 */ Mtx modelview_mtx; /* the view, loaded as the modelview; cam_reset_view sets it to the identity */
    /* 0x130 */ u8 pad130[0x1B0 - 0x130];
    /* 0x1B0 */ f32 fovy; /* guPerspective's fovy */
    /* 0x1B4 */ f32 near;
    /* 0x1B8 */ f32 far;
    /* 0x1BC */ f32 aspect;
    /* 0x1C0 */ u16 persp_norm;
    /* 0x1C2 */ u8 pad1C2[0x1C4 - 0x1C2];
    /* 0x1C4 */ s32 view_rot0;
    /* 0x1C8 */ s32 view_rot1;
    /* 0x1CC */ s32 view_rot2;
    /* 0x1D0 */ f32 view_rot3;
    /* 0x1D4 */ s32 view_trans_x;
    /* 0x1D8 */ s32 view_trans_y;
    /* 0x1DC */ f32 view_trans_z;
    /* 0x1E0 */ s32 zbuffer;
    /* 0x1E4 */ s32 jh_move_count;
    /* 0x1E8 */ Mtx turned_mtx; /* Set_view with one axis turned over */
    /* 0x228 */ s32 shade_only;
} Camera;

/* fixed_math.c */
s32 catan(s32 ratio);
s32 ratan2(s32 y, s32 x);
s32 SquareRoot0(s32 n);
s32 SquareRoot12(s32 n);
void OuterProduct0(Vec3i *a, Vec3i *b, Vec3i *out);
MATRIX *MulMatrix2(MATRIX *lhs, MATRIX *dst);
int RotMatrix(SVECTOR *r, MATRIX *m);
void ScaleMatrix(MATRIX *m, Vec3i *v); /* scales m by v */
void TransposeMatrix(MATRIX *src, MATRIX *dst); /* the inverse (transpose) */
s32 rcos(s32 a); /* cosine, 0x1000 a turn */
s32 rsin(s32 a); /* sine */
void RotMatrixYXZ(SVECTOR *r, MATRIX *m);
void matrix_to_n64_mtx(MATRIX *src, N64Mtx *dst);
void VectorNormal(Vec3i *v0, Vec3i *v1);
void matrix_normalize_rows02(MATRIX *src, MATRIX *dst);
void RotMatrixX(s32 angle, MATRIX *m); /* turns m by an angle (Kage_work_sort) */
void RotMatrixY(s32 angle, MATRIX *m);
void RotMatrixZ(s32 angle, MATRIX *m);
void MatrixNormal(MATRIX *src, MATRIX *dst); /* reads the first's two rows, writes the second's three */
extern s32 gFixedCosTable[]; /* a quarter turn of cosines, 4096 = 1 (rcos) */
void MatrixNormal_0(MATRIX *src, MATRIX *dst);

/* math_tables.c */
f32 math_atan2_asin_table(f32 x, f32 y);
f32 math_inv_sqrtf(f32 x);
extern u8 gSqrtMantissasOdd[256]; /* math_sqrtf_table's square-root mantissas, odd exponent */
extern u8 gSqrtMantissasEven[256]; /* ... and even exponent */
extern u8 gInvSqrtMantissas[256]; /* math_inv_sqrtf's inverse-root mantissas */
extern f32 gExpTable[]; /* e^(k / 10), k = 0..100 (math_expf) */
extern f32 gAtanTable[]; /* atan x for x in [0, 20], 20 steps a unit (math_atanf_coarse) */
extern f32 gLogTable[]; /* ln x for x in [1, 10), 102.4 steps a unit (math_logf) */
float sqrtf(float); /* the builtin; its library fallback is boot's 0x8000DB80 */
float sinf(float); /* gu's __sinf (boot 0x8000D050), by its weak name */
float cosf(float); /* gu's __cosf (boot 0x80006BE0) */
f32 math_atanf(f32 x);
f32 math_atanf_coarse(f32 x);

/* mtxf.c */
MATRIX *CompM(MATRIX *, MATRIX *, MATRIX *);
SVECTOR *ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *); /* vector in, vector out */
extern s32 gRandomSeed; /* of the N64 version's own sequence: seed * 0x41C64E6D + 0x3039 */
Vec3i *ApplyMatrixLV(MATRIX *, Vec3i *, Vec3i *);
Vec3i *ApplyMatrix(MATRIX *, SVECTOR *, Vec3i *);
MATRIX *MulMatrix(MATRIX *, MATRIX *); /* the matrix routines each return their destination */
MATRIX *matrix_copy(MATRIX *, MATRIX *);
MATRIX *MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void mtxf_to_mtx_scaled(MtxF34 *src, Mtx *dst, s32 withT);
void mtxf_to_mtx(MtxF34 *src, Mtx *dst, s32 withT);
/* copies bytes 0-0x13, the rotation (matrix_copy_translation: 0x14-0x1F, the translation) */
MATRIX *matrix_copy_rotation(MATRIX *, MATRIX *);
void mtxf_rotate_x(MtxF34 *m, f32 a);
void mtxf_rotate_y(MtxF34 *m, f32 a);
void mtxf_rotate_z(MtxF34 *m, f32 a);
void mtxf_mul_in_place(MtxF34 *a, MtxF34 *b);
void mtxf_mul(MtxF34 *a, MtxF34 *b, MtxF34 *dst);
void mtxf_mul_rot_in_place(MtxF34 *a, MtxF34 *b);
void mtxf_from_axis_angle(MtxF34 *m, f32 *axis, f32 angle);

/* sin_table.c */
extern f32 gSineTable[];      /* 0x1000 entries, indexed by a 12-bit angle */

/* cam_projection.c */
extern u16 gProjDistX; /* the eye's distance from the screen, in pixels */
extern u16 gProjDistY;
extern s32 gMtxScaleShift;
void SetGeomScreen(s32 proj_dist);
void cam_draw_render_queue(void);
Gfx *cam_write_view_dl(Gfx *gdl); /* NULL: list 0x18200 */
void cam_reset_view(void);
void cam_init_viewport(void);
extern f32 gProjDepthScale;
extern f32 gProjDepthOffset;

/* The C++ compiler does not know abs by its own name (C does). */
#define abs(x) __builtin_abs(x)

/* The size of v (gcc's own abs() makes other code). */
static inline s32 abs_s32(s32 v) {
    return v < 0 ? -v : v;
}

/* Sets the direction of set's light n: (x, y, z) at length 120. */
static inline void light_set_dir(GbiLights *set, s32 n, f32 x, f32 y, f32 z) {
    f32 scale;

    scale = sqrtf(x * x + y * y + z * z);
    if (scale > 1.0f) {
        scale = 120.0f / scale;
    } else {
        scale = 0.0f;
    }
    set->l[n].dir[0] = scale * x;
    set->l[n].dir[1] = scale * y;
    set->l[n].dir[2] = scale * z;
}

/* The next number of the linear congruential sequence at gRandomSeed, 1 to 15, rounded. */
static inline s32 random_1_to_15(void) {
    s32 seed = gRandomSeed * 0x41C64E6D + 0x3039;
    f32 r;
    f32 a;
    f32 frac;

    gRandomSeed = seed;
    r = ((seed >> 16) & 0x7FFF) % 32767 / 32767.0 * 14.0 + 1.0;
    a = r;
    if (r < 0.0f) {
        a = -r;
    }
    frac = a;
    frac -= (s32)frac;
    if (frac > 0.5) {
        if (r > 0.0) {
            r += 1.0 - frac;
        } else {
            r -= frac;
        }
    } else if (r >= 0.0) {
        r -= frac;
    } else {
        r -= 1.0 - frac;
    }
    return r;
}

#endif
