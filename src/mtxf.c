#include "common.h"
#include "game.h"
#include "gmath.h"

/* a = a * b: a's rows turned by b's rotation, then b's t added to the last row. Each row's z is stored after
   the next row's first product. */
void mtxf_mul_in_place(MtxF34 *a, MtxF34 *b) {
    f32 ox, oy, oz;

    ox = a->m[0][0] * b->m[0][0];
    oy = a->m[0][0] * b->m[0][1];
    oz = a->m[0][0] * b->m[0][2];
    ox += a->m[0][1] * b->m[1][0];
    oy += a->m[0][1] * b->m[1][1];
    oz += a->m[0][1] * b->m[1][2];
    ox += a->m[0][2] * b->m[2][0];
    oy += a->m[0][2] * b->m[2][1];
    oz += a->m[0][2] * b->m[2][2];
    a->m[0][0] = ox;
    a->m[0][1] = oy;
    ox = a->m[1][0] * b->m[0][0];
    a->m[0][2] = oz;
    oy = a->m[1][0] * b->m[0][1];
    oz = a->m[1][0] * b->m[0][2];
    ox += a->m[1][1] * b->m[1][0];
    oy += a->m[1][1] * b->m[1][1];
    oz += a->m[1][1] * b->m[1][2];
    ox += a->m[1][2] * b->m[2][0];
    oy += a->m[1][2] * b->m[2][1];
    oz += a->m[1][2] * b->m[2][2];
    a->m[1][0] = ox;
    a->m[1][1] = oy;
    ox = a->m[2][0] * b->m[0][0];
    a->m[1][2] = oz;
    oy = a->m[2][0] * b->m[0][1];
    oz = a->m[2][0] * b->m[0][2];
    ox += a->m[2][1] * b->m[1][0];
    oy += a->m[2][1] * b->m[1][1];
    oz += a->m[2][1] * b->m[1][2];
    ox += a->m[2][2] * b->m[2][0];
    oy += a->m[2][2] * b->m[2][1];
    oz += a->m[2][2] * b->m[2][2];
    a->m[2][0] = ox;
    a->m[2][1] = oy;
    ox = a->t.x * b->m[0][0];
    a->m[2][2] = oz;
    oy = a->t.x * b->m[0][1];
    oz = a->t.x * b->m[0][2];
    ox += a->t.y * b->m[1][0];
    oy += a->t.y * b->m[1][1];
    oz += a->t.y * b->m[1][2];
    ox += a->t.z * b->m[2][0];
    oy += a->t.z * b->m[2][1];
    oz += a->t.z * b->m[2][2];
    ox += b->t.x;
    oy += b->t.y;
    a->t.x = ox;
    oz += b->t.z;
    a->t.y = oy;
    a->t.z = oz;
}

/* dst = a * b: mtxf_mul_in_place into a third matrix. */
void mtxf_mul(MtxF34 *a, MtxF34 *b, MtxF34 *dst) {
    f32 ox, oy, oz;

    ox = a->m[0][0] * b->m[0][0];
    oy = a->m[0][0] * b->m[0][1];
    oz = a->m[0][0] * b->m[0][2];
    ox += a->m[0][1] * b->m[1][0];
    oy += a->m[0][1] * b->m[1][1];
    oz += a->m[0][1] * b->m[1][2];
    ox += a->m[0][2] * b->m[2][0];
    oy += a->m[0][2] * b->m[2][1];
    oz += a->m[0][2] * b->m[2][2];
    dst->m[0][0] = ox;
    dst->m[0][1] = oy;
    ox = a->m[1][0] * b->m[0][0];
    dst->m[0][2] = oz;
    oy = a->m[1][0] * b->m[0][1];
    oz = a->m[1][0] * b->m[0][2];
    ox += a->m[1][1] * b->m[1][0];
    oy += a->m[1][1] * b->m[1][1];
    oz += a->m[1][1] * b->m[1][2];
    ox += a->m[1][2] * b->m[2][0];
    oy += a->m[1][2] * b->m[2][1];
    oz += a->m[1][2] * b->m[2][2];
    dst->m[1][0] = ox;
    dst->m[1][1] = oy;
    ox = a->m[2][0] * b->m[0][0];
    dst->m[1][2] = oz;
    oy = a->m[2][0] * b->m[0][1];
    oz = a->m[2][0] * b->m[0][2];
    ox += a->m[2][1] * b->m[1][0];
    oy += a->m[2][1] * b->m[1][1];
    oz += a->m[2][1] * b->m[1][2];
    ox += a->m[2][2] * b->m[2][0];
    oy += a->m[2][2] * b->m[2][1];
    oz += a->m[2][2] * b->m[2][2];
    dst->m[2][0] = ox;
    dst->m[2][1] = oy;
    ox = a->t.x * b->m[0][0];
    dst->m[2][2] = oz;
    oy = a->t.x * b->m[0][1];
    oz = a->t.x * b->m[0][2];
    ox += a->t.y * b->m[1][0];
    oy += a->t.y * b->m[1][1];
    oz += a->t.y * b->m[1][2];
    ox += a->t.z * b->m[2][0];
    oy += a->t.z * b->m[2][1];
    oz += a->t.z * b->m[2][2];
    ox += b->t.x;
    oy += b->t.y;
    dst->t.x = ox;
    oz += b->t.z;
    dst->t.y = oy;
    dst->t.z = oz;
}

/* dst = the inverse of the rotation + translation src: the transposed rotation, and -(R^T t). */
void mtxf_invert_rigid(MtxF34 *dst, MtxF34 *src) {
    f32 tx = src->t.x;
    f32 ty = src->t.y;
    f32 tz = src->t.z;
    f32 v;
    f32 s;

    v = src->m[0][0];
    s = v * tx;
    dst->m[0][0] = v;
    v = src->m[0][1];
    s += v * ty;
    dst->m[1][0] = v;
    v = src->m[0][2];
    s += v * tz;
    dst->m[2][0] = v;
    dst->t.x = -s;
    v = src->m[1][0];
    s = v * tx;
    dst->m[0][1] = v;
    v = src->m[1][1];
    s += v * ty;
    dst->m[1][1] = v;
    v = src->m[1][2];
    s += v * tz;
    dst->m[2][1] = v;
    dst->t.y = -s;
    v = src->m[2][0];
    s = v * tx;
    dst->m[0][2] = v;
    v = src->m[2][1];
    s += v * ty;
    dst->m[1][2] = v;
    v = src->m[2][2];
    s += v * tz;
    dst->m[2][2] = v;
    dst->t.z = -s;
}

/* a->m = a->m * b->m (MtxF34 rotations): mtxf_mul_in_place without the translation row. */
void mtxf_mul_rot_in_place(MtxF34 *a, MtxF34 *b) {
    f32 ox, oy, oz;

    ox = a->m[0][0] * b->m[0][0];
    oy = a->m[0][0] * b->m[0][1];
    oz = a->m[0][0] * b->m[0][2];
    ox += a->m[0][1] * b->m[1][0];
    oy += a->m[0][1] * b->m[1][1];
    oz += a->m[0][1] * b->m[1][2];
    ox += a->m[0][2] * b->m[2][0];
    oy += a->m[0][2] * b->m[2][1];
    oz += a->m[0][2] * b->m[2][2];
    a->m[0][0] = ox;
    a->m[0][1] = oy;
    ox = a->m[1][0] * b->m[0][0];
    a->m[0][2] = oz;
    oy = a->m[1][0] * b->m[0][1];
    oz = a->m[1][0] * b->m[0][2];
    ox += a->m[1][1] * b->m[1][0];
    oy += a->m[1][1] * b->m[1][1];
    oz += a->m[1][1] * b->m[1][2];
    ox += a->m[1][2] * b->m[2][0];
    oy += a->m[1][2] * b->m[2][1];
    oz += a->m[1][2] * b->m[2][2];
    a->m[1][0] = ox;
    a->m[1][1] = oy;
    ox = a->m[2][0] * b->m[0][0];
    a->m[1][2] = oz;
    oy = a->m[2][0] * b->m[0][1];
    oz = a->m[2][0] * b->m[0][2];
    ox += a->m[2][1] * b->m[1][0];
    oy += a->m[2][1] * b->m[1][1];
    oz += a->m[2][1] * b->m[1][2];
    ox += a->m[2][2] * b->m[2][0];
    oy += a->m[2][2] * b->m[2][1];
    oz += a->m[2][2] * b->m[2][2];
    a->m[2][0] = ox;
    a->m[2][1] = oy;
    a->m[2][2] = oz;
}

/* mtxf_invert_rigid for a rotation that may be scaled: its rows are divided by the square of the scale
   first. t.z is set in both arms (once after them: 6 instructions differ). */
void mtxf_invert_rigid_rescaled(MtxF34 *dst, MtxF34 *src) {
    f32 s = src->m[0][0] * src->m[0][0] + src->m[0][1] * src->m[0][1]
            + src->m[0][2] * src->m[0][2];

    if (s > 1.001 || s < 0.999f) {
        f32 k = 1.0f / s;
        f32 v;
        f32 w;

        v = src->m[0][0] * k;
        w = src->m[0][1] * k;
        s = v * src->t.x;
        dst->m[0][0] = v;
        v = src->m[0][2] * k;
        s += w * src->t.y;
        dst->m[1][0] = w;
        w = src->m[1][0] * k;
        s += v * src->t.z;
        dst->m[2][0] = v;
        dst->t.x = -s;
        v = src->m[1][1] * k;
        s = w * src->t.x;
        dst->m[0][1] = w;
        w = src->m[1][2] * k;
        s += v * src->t.y;
        dst->m[1][1] = v;
        v = src->m[2][0] * k;
        s += w * src->t.z;
        dst->m[2][1] = w;
        dst->t.y = -s;
        w = src->m[2][1] * k;
        s = v * src->t.x;
        dst->m[0][2] = v;
        v = src->m[2][2] * k;
        s += w * src->t.y;
        dst->m[1][2] = w;
        s += v * src->t.z;
        dst->m[2][2] = v;
        dst->t.z = -s;
    } else {
        f32 tx = src->t.x;
        f32 ty = src->t.y;
        f32 tz = src->t.z;
        f32 v;

        v = src->m[0][0];
        s = v * tx;
        dst->m[0][0] = v;
        v = src->m[0][1];
        s += v * ty;
        dst->m[1][0] = v;
        v = src->m[0][2];
        s += v * tz;
        dst->m[2][0] = v;
        dst->t.x = -s;
        v = src->m[1][0];
        s = v * tx;
        dst->m[0][1] = v;
        v = src->m[1][1];
        s += v * ty;
        dst->m[1][1] = v;
        v = src->m[1][2];
        s += v * tz;
        dst->m[2][1] = v;
        dst->t.y = -s;
        v = src->m[2][0];
        s = v * tx;
        dst->m[0][2] = v;
        v = src->m[2][1];
        s += v * ty;
        dst->m[1][2] = v;
        v = src->m[2][2];
        s += v * tz;
        dst->m[2][2] = v;
        dst->t.z = -s;
    }
}

/* The square of v's length. */
static inline f32 vec_length_sq(f32 *v) {
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

/* The rotation of angle radians about axis, normalized when its length is off 1; a zero axis gives
   the identity. */
void mtxf_from_axis_angle(MtxF34 *m, f32 *axis, f32 angle) {
    f32 len = vec_length_sq(axis);
    f32 x;
    f32 y;
    f32 z;
    f32 c;
    f32 t;

    if (len < 1e-11f) {
        f32 *r0 = m->m[0];
        f32 *r1 = m->m[1];
        f32 *r2 = m->m[2];

        r0[0] = 1.0f;
        r0[1] = 0.0f;
        r0[2] = 0.0f;
        r1[0] = 0.0f;
        r1[1] = 1.0f;
        r1[2] = 0.0f;
        r2[0] = 0.0f;
        r2[1] = 0.0f;
        r2[2] = 1.0f;
        return;
    }
    x = axis[0];
    y = axis[1];
    z = axis[2];
    if (len > 1.000001f || len < 0.99999f) {
        f32 k = math_inv_sqrtf(len);

        x *= k;
        y *= k;
        z *= k;
    }
    c = cosf(angle);
    t = 1.0f - c;
    if (x == 0.0f) {
        f32 s;

        m->m[0][0] = c;
        m->m[1][1] = t * y * y + c;
        m->m[2][2] = t * z * z + c;
        s = sinf(angle);
        m->m[0][1] = s * z;
        m->m[1][0] = -s * z;
        m->m[0][2] = -s * y;
        m->m[2][0] = s * y;
        m->m[1][2] = t * y * z;
        m->m[2][1] = t * y * z;
    } else if (y == 0.0f) {
        f32 s;

        m->m[1][1] = c;
        m->m[0][0] = t * x * x + c;
        m->m[2][2] = t * z * z + c;
        s = sinf(angle);
        m->m[0][1] = s * z;
        m->m[1][0] = -s * z;
        m->m[0][2] = t * x * z;
        m->m[2][0] = t * x * z;
        m->m[1][2] = s * x;
        m->m[2][1] = -s * x;
    } else if (z == 0.0f) {
        f32 s;

        m->m[2][2] = c;
        m->m[0][0] = t * x * x + c;
        m->m[1][1] = t * y * y + c;
        s = sinf(angle);
        m->m[0][1] = t * x * y;
        m->m[1][0] = t * x * y;
        m->m[0][2] = -s * y;
        m->m[2][0] = s * y;
        m->m[1][2] = s * x;
        m->m[2][1] = -s * x;
    } else {
        f32 s;

        m->m[0][0] = t * x * x + c;
        m->m[1][1] = t * y * y + c;
        m->m[2][2] = t * z * z + c;
        s = sinf(angle);
        m->m[0][1] = t * x * y + s * z;
        m->m[1][0] = t * x * y - s * z;
        m->m[0][2] = t * x * z - s * y;
        m->m[2][0] = t * x * z + s * y;
        m->m[1][2] = t * y * z + s * x;
        m->m[2][1] = t * y * z - s * x;
    }
}

/* Turns the rotation part of m about x by angle (radians): each row's y and z mixed by cos/sin. */
void mtxf_rot_x_rot_only(MtxF34 *m, f32 angle) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 t;

    t = m->m[0][1];
    m->m[0][1] = t * c - m->m[0][2] * s;
    m->m[0][2] = t * s + m->m[0][2] * c;
    t = m->m[1][1];
    m->m[1][1] = t * c - m->m[1][2] * s;
    m->m[1][2] = t * s + m->m[1][2] * c;
    t = m->m[2][1];
    m->m[2][1] = t * c - m->m[2][2] * s;
    m->m[2][2] = t * s + m->m[2][2] * c;
}

/* Turns the rotation part of m about y by angle (radians): each row's x and z mixed by cos/sin. */
void mtxf_rot_y_rot_only(MtxF34 *m, f32 angle) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 t;

    t = m->m[0][0];
    m->m[0][0] = t * c + m->m[0][2] * s;
    m->m[0][2] = -t * s + m->m[0][2] * c;
    t = m->m[1][0];
    m->m[1][0] = t * c + m->m[1][2] * s;
    m->m[1][2] = -t * s + m->m[1][2] * c;
    t = m->m[2][0];
    m->m[2][0] = t * c + m->m[2][2] * s;
    m->m[2][2] = -t * s + m->m[2][2] * c;
}

/* Turns the rotation part of m about z by angle (radians): each row's x and y mixed by cos/sin. */
void mtxf_rot_z_rot_only(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 t;

    t = m->m[0][0];
    m->m[0][0] = t * c - m->m[0][1] * s;
    m->m[0][1] = t * s + m->m[0][1] * c;
    t = m->m[1][0];
    m->m[1][0] = t * c - m->m[1][1] * s;
    m->m[1][1] = t * s + m->m[1][1] * c;
    t = m->m[2][0];
    m->m[2][0] = t * c - m->m[2][1] * s;
    m->m[2][1] = t * s + m->m[2][1] * c;
}

void mtxf_rotate_axis_angle(MtxF34 *mtx, f32 *axis, f32 angle) {
    MtxF34 rot;
    MtxF34 *m = &rot;

    mtxf_from_axis_angle(m, axis, angle);
    mtxf_mul_rot_in_place(mtx, m);
}

/* The rotation about x, each row written through a pointer of its own. */
void mtxf_set_rot_x(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 *r0 = m->m[0];
    f32 *r1 = m->m[1];
    f32 *r2 = m->m[2];

    r0[0] = 1.0f;
    r0[1] = 0.0f;
    r0[2] = 0.0f;
    r1[0] = 0.0f;
    r1[1] = c;
    r1[2] = s;
    r2[0] = 0.0f;
    r2[1] = -s;
    r2[2] = c;
}

/* The rotation about y. */
void mtxf_set_rot_y(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 *r0 = m->m[0];
    f32 *r1 = m->m[1];
    f32 *r2 = m->m[2];

    r0[0] = c;
    r0[1] = 0.0f;
    r0[2] = -s;
    r1[0] = 0.0f;
    r1[1] = 1.0f;
    r1[2] = 0.0f;
    r2[0] = s;
    r2[1] = 0.0f;
    r2[2] = c;
}

/* The rotation about z. */
void mtxf_set_rot_z(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 *r0 = m->m[0];
    f32 *r1 = m->m[1];
    f32 *r2 = m->m[2];

    r0[0] = c;
    r0[1] = s;
    r0[2] = 0.0f;
    r1[0] = -s;
    r1[1] = c;
    r1[2] = 0.0f;
    r2[0] = 0.0f;
    r2[1] = 0.0f;
    r2[2] = 1.0f;
}

/* m rotated by a about x, in place (its rows and its t). */
void mtxf_rotate_x(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 y;

    y = m->m[0][1];
    m->m[0][1] = y * c - m->m[0][2] * s;
    m->m[0][2] = y * s + m->m[0][2] * c;
    y = m->m[1][1];
    m->m[1][1] = y * c - m->m[1][2] * s;
    m->m[1][2] = y * s + m->m[1][2] * c;
    y = m->m[2][1];
    m->m[2][1] = y * c - m->m[2][2] * s;
    m->m[2][2] = y * s + m->m[2][2] * c;
    y = m->t.y;
    m->t.y = y * c - m->t.z * s;
    m->t.z = y * s + m->t.z * c;
}

/* The same about y. */
void mtxf_rotate_y(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 x;

    x = m->m[0][0];
    m->m[0][0] = x * c + m->m[0][2] * s;
    m->m[0][2] = -x * s + m->m[0][2] * c;
    x = m->m[1][0];
    m->m[1][0] = x * c + m->m[1][2] * s;
    m->m[1][2] = -x * s + m->m[1][2] * c;
    x = m->m[2][0];
    m->m[2][0] = x * c + m->m[2][2] * s;
    m->m[2][2] = -x * s + m->m[2][2] * c;
    x = m->t.x;
    m->t.x = x * c + m->t.z * s;
    m->t.z = -x * s + m->t.z * c;
}

/* The same about z. */
void mtxf_rotate_z(MtxF34 *m, f32 a) {
    f32 s = sinf(a);
    f32 c = cosf(a);
    f32 x;

    x = m->m[0][0];
    m->m[0][0] = x * c - m->m[0][1] * s;
    m->m[0][1] = x * s + m->m[0][1] * c;
    x = m->m[1][0];
    m->m[1][0] = x * c - m->m[1][1] * s;
    m->m[1][1] = x * s + m->m[1][1] * c;
    x = m->m[2][0];
    m->m[2][0] = x * c - m->m[2][1] * s;
    m->m[2][1] = x * s + m->m[2][1] * c;
    x = m->t.x;
    m->t.x = x * c - m->t.y * s;
    m->t.y = x * s + m->t.y * c;
}

void mtxf_rotate_axis_angle_full(MtxF34 *mtx, f32 *axis, f32 angle) {
    MtxF34 rot;
    MtxF34 *m = &rot;

    rot.t.x = 0;
    rot.t.y = 0;
    rot.t.z = 0;
    mtxf_from_axis_angle(m, axis, angle);
    mtxf_mul_in_place(mtx, m);
}

/* m's rotation from the Euler angles a. */
void mtxf_from_euler(MtxF34 *m, Vec3f *a) {
    f32 sx = sinf(a->x);
    f32 cx = cosf(a->x);
    f32 sy = sinf(a->y);
    f32 cy = cosf(a->y);
    f32 sz = sinf(a->z);
    f32 cz = cosf(a->z);
    f32 *r0 = m->m[0];
    f32 *r1 = m->m[1];
    f32 *r2 = m->m[2];

    r0[0] = cy * cz;
    r0[1] = cy * sz;
    r0[2] = -sy;
    r1[0] = sx * sy * cz - cx * sz;
    r1[1] = sx * sy * sz + cx * cz;
    r1[2] = sx * cy;
    r2[0] = cx * sy * cz + sx * sz;
    r2[1] = cx * sy * sz - sx * cz;
    r2[2] = cx * cy;
}

/* v = v * m->m + m->t, in place. */
void mtxf_transform_point(MtxF34 *m, Vec3f *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 ox;
    f32 oy;
    f32 oz;

    ox = x * m->m[0][0];
    oy = x * m->m[0][1];
    oz = x * m->m[0][2];
    ox += y * m->m[1][0];
    oy += y * m->m[1][1];
    oz += y * m->m[1][2];
    ox += z * m->m[2][0];
    oy += z * m->m[2][1];
    oz += z * m->m[2][2];
    ox += m->t.x;
    oy += m->t.y;
    oz += m->t.z;
    v->x = ox;
    v->y = oy;
    v->z = oz;
}

/* v = v * m->m, in place (the rotation only). */
void mtxf_rotate_vec(MtxF34 *m, Vec3f *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    f32 ox;
    f32 oy;
    f32 oz;

    ox = x * m->m[0][0];
    oy = x * m->m[0][1];
    oz = x * m->m[0][2];
    ox += y * m->m[1][0];
    oy += y * m->m[1][1];
    oz += y * m->m[1][2];
    ox += z * m->m[2][0];
    oy += z * m->m[2][1];
    oz += z * m->m[2][2];
    v->x = ox;
    v->y = oy;
    v->z = oz;
}

/* Converts src to an N64 Mtx scaled by 1 / (1 << gMtxScaleShift); its last row only when withT is set. */
void mtxf_to_mtx_scaled(MtxF34 *src, Mtx *dst, s32 withT) {
    f32 scale = 1.0f / (f32)(1 << gMtxScaleShift);
    s32 a;
    s32 b;

    a = src->m[0][0] * scale * 65536.0f;
    b = src->m[0][1] * scale * 65536.0f;
    dst->m[0][0] = (a & 0xFFFF0000) | ((u32)b >> 16);
    dst->m[2][0] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
    a = src->m[0][2] * scale * 65536.0f;
    dst->m[0][1] = a & 0xFFFF0000;
    dst->m[2][1] = (a << 16) & 0xFFFF0000;
    a = src->m[1][0] * scale * 65536.0f;
    b = src->m[1][1] * scale * 65536.0f;
    dst->m[0][2] = (a & 0xFFFF0000) | ((u32)b >> 16);
    dst->m[2][2] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
    a = src->m[1][2] * scale * 65536.0f;
    dst->m[0][3] = a & 0xFFFF0000;
    dst->m[2][3] = (a << 16) & 0xFFFF0000;
    a = src->m[2][0] * scale * 65536.0f;
    b = src->m[2][1] * scale * 65536.0f;
    dst->m[1][0] = (a & 0xFFFF0000) | ((u32)b >> 16);
    dst->m[3][0] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
    a = src->m[2][2] * scale * 65536.0f;
    dst->m[1][1] = a & 0xFFFF0000;
    dst->m[3][1] = (a << 16) & 0xFFFF0000;
    if (withT) {
        a = src->t.x * scale * 65536.0f;
        b = src->t.y * scale * 65536.0f;
        dst->m[1][2] = (a & 0xFFFF0000) | ((u32)b >> 16);
        dst->m[3][2] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
        a = src->t.z * scale * 65536.0f;
        dst->m[1][3] = (a & 0xFFFF0000) | 1;
        dst->m[3][3] = (a << 16) & 0xFFFF0000;
    }
}

/* mtxf_to_mtx_scaled with no scale. */
void mtxf_to_mtx(MtxF34 *src, Mtx *dst, s32 withT) {
    s32 a;
    s32 b;

    a = src->m[0][0] * 65536.0f;
    b = src->m[0][1] * 65536.0f;
    dst->m[0][0] = (a & 0xFFFF0000) | ((u32)b >> 16);
    dst->m[2][0] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
    a = src->m[0][2] * 65536.0f;
    dst->m[0][1] = a & 0xFFFF0000;
    dst->m[2][1] = (a << 16) & 0xFFFF0000;
    a = src->m[1][0] * 65536.0f;
    b = src->m[1][1] * 65536.0f;
    dst->m[0][2] = (a & 0xFFFF0000) | ((u32)b >> 16);
    dst->m[2][2] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
    a = src->m[1][2] * 65536.0f;
    dst->m[0][3] = a & 0xFFFF0000;
    dst->m[2][3] = (a << 16) & 0xFFFF0000;
    a = src->m[2][0] * 65536.0f;
    b = src->m[2][1] * 65536.0f;
    dst->m[1][0] = (a & 0xFFFF0000) | ((u32)b >> 16);
    dst->m[3][0] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
    a = src->m[2][2] * 65536.0f;
    dst->m[1][1] = a & 0xFFFF0000;
    dst->m[3][1] = (a << 16) & 0xFFFF0000;
    if (withT) {
        a = src->t.x * 65536.0f;
        b = src->t.y * 65536.0f;
        dst->m[1][2] = (a & 0xFFFF0000) | ((u32)b >> 16);
        dst->m[3][2] = ((a << 16) & 0xFFFF0000) | (b & 0xFFFF);
        a = src->t.z * 65536.0f;
        dst->m[1][3] = (a & 0xFFFF0000) | 1;
        dst->m[3][3] = (a << 16) & 0xFFFF0000;
    }
}

s32 gRandomSeed = 0;
