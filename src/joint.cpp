#include "common.h"
#include "game.h"
#include "collision.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "player.h"

void ko_joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u32 be_flg, MATRIX *wm);
void ko_joint_trans3(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u32 be_flg, MATRIX *wm);
void Parts_down(PARTS_W *pP_ptr, MATRIX *wm);

Vec3i gAnimBlendFromPos;

/* Hangs the first part on the object, and the object on its own Super_matrix, which starts as no turn and no move. */
static inline void link_root(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    pP_ptr->pSuper = &pEm->M;
    pP_ptr->pOya_parts = (PARTS_W *)pEm;
    *(s32 *)&pEm->Super_vector = 0;
    pEm->Super_vector.z = 0;
    pEm->Super_matrix = gIdentityMatrix;
    pEm->pSuper = &pEm->Super_matrix;
}

/* The object's root matrix from its rotation (over its parent's, pSuper, under EM_BE_TURN_BY_SUPER, scaled
   by Size under EM_BE_SCALED), then each live part's: on screen by ko_joint_trans2, off it (or under
   EM_BE_HIDDEN) by ko_joint_trans3 unless the part has PARTS_BE_OWN_AREA or PARTS_BE_OWN_VIEW. */
void Joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, s32 flags, Vec3i *pos) {
    Vec3i v;
    MATRIX M;
    u8 i;

    if (flags & EM_BE_TURN_BY_SUPER) {
        RotMatrix(&pEm->Cdir, &M);
        if (flags & EM_BE_PLACE_BY_SUPER) {
            M.t.x = pEm->M.t.x;
            M.t.y = pEm->M.t.y;
            M.t.z = pEm->M.t.z;
            CompM(pEm->pSuper, &M, &pEm->M);
        } else {
            MulMatrix0(pEm->pSuper, &M, &pEm->M);
        }
    } else {
        RotMatrix(&pEm->Cdir, &pEm->M);
    }
    if (flags & EM_BE_SCALED) {
        v.x = pEm->Size;
        v.y = pEm->Size;
        v.z = pEm->Size;
        ScaleMatrix(&pEm->M, &v);
    }
    light_build_room_lights(&pEm->block.lights, &pP_ptr->Workm.t);
    i = pEm->Parts_num;
    if (Hit_ck_point4(pos, G.Cccut) != 0 && !(flags & EM_BE_HIDDEN)) {
    next: // FAKE: as a do-while i counts more than pEm for a register, s2 and s3 swap (28 instructions differ)
        // (i then has 9 uses over 44 instructions, pEm 23 over 188, a parameter's life counting twice; here i has 7.
        // A do-while with pEm copied to a local first: 4 differ, the order in which the parameters are saved)
        if (pP_ptr->Be_flg & PARTS_BE_ACTIVE) {
            ko_joint_trans2(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
        }
        pP_ptr++;
        if (--i != 0) {
            goto next;
        }
    } else {
        do {
            if (pP_ptr->Be_flg & (PARTS_BE_OWN_AREA | PARTS_BE_OWN_VIEW)) {
                if (pP_ptr->Be_flg & PARTS_BE_ACTIVE) {
                    ko_joint_trans2(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
                }
            } else if (pP_ptr->Be_flg & PARTS_BE_ACTIVE) {
                ko_joint_trans3(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
            }
            pP_ptr++;
        } while (--i != 0);
    }
}

/* One part's world matrix, wm, then its draw, as the PARTS_BE_ bits of be_flg ask: its place scaled by the parent's
   Size, a fall, its own Size along its own axes or the world's, blown off, melted, or not drawn. */
void ko_joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u32 be_flg, MATRIX *wm) {
    MATRIX m;
    Vec3i v;
    PARTS_W *pO = pP_ptr->pOya_parts;
    MATRIX *owm = pP_ptr->pSuper;
    MATRIX *pm = &pP_ptr->M;

    if (pO != NULL && !(pO->Be_flg & PARTS_BE_ACTIVE) && (pO->Be_flg & PARTS_BE_FALL)) {
        pP_ptr->Be_flg = PARTS_BE_FALL;
        return;
    }
    if (!(be_flg & PARTS_BE_OWN_WORKM)) {
        CompM(owm, pm, wm);
    }
    if (be_flg & PARTS_BE_SCALE_POS) {
        s32 *src = (s32 *)&pP_ptr->M; // the rotation, copied as five words
        s32 *dst = (s32 *)&m;

        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        m.t.x = (pP_ptr->M.t.x * pP_ptr->pOya_parts->Size.x) >> 12;
        m.t.y = (pP_ptr->M.t.y * pP_ptr->pOya_parts->Size.y) >> 12;
        m.t.z = (pP_ptr->M.t.z * pP_ptr->pOya_parts->Size.z) >> 12;
        CompM(owm, &m, wm);
    }
    if (be_flg & PARTS_BE_FALL) {
        Parts_down(pP_ptr, wm);
    }
    matrix_copy(wm, &m);
    if (be_flg & PARTS_BE_SCALE) {
        v.x = pP_ptr->Size.x;
        v.y = pP_ptr->Size.y;
        v.z = pP_ptr->Size.z;
        ScaleMatrix(&m, &v);
    }
    if (be_flg & PARTS_BE_SCALE_WORLD) {
        v.x = pP_ptr->Size.x;
        v.y = pP_ptr->Size.y;
        v.z = pP_ptr->Size.z;
        m.m = gIdentityRotation;
        ScaleMatrix(&m, &v);
        MulMatrix0(&m, wm, &m);
        *(VECTOR *)&m.t = *(VECTOR *)&wm->t; // as a VECTOR: the word after it too
    }
    if (Hit_ck_point4(&pP_ptr->Workm.t, G.Cccut) == 0) {
        be_flg |= PARTS_BE_NO_JOINT_DRAW;
    }
    if (!(be_flg & PARTS_BE_NO_JOINT_DRAW)) {
        if (!(be_flg & (PARTS_BE_BLAST | PARTS_BE_MELT))) {
            matrix_to_n64_mtx(&m, &pP_ptr->block.mtx);
            draw_queue_part(pP_ptr, &pEm->block, (s32)pEm);
            return;
        }
        if (be_flg & PARTS_BE_BLAST) {
            part_push_vertices_along_normals(&pEm->block, pP_ptr);
        }
        matrix_to_n64_mtx(&m, &pP_ptr->block.mtx);
        draw_queue_part(pP_ptr, &pEm->block, (s32)pEm);
    }
    if (be_flg & PARTS_BE_BLAST) {
        Parts_bomb(pP_ptr);
    } else if (be_flg & PARTS_BE_MELT) {
        Parts_ryu(pP_ptr);
    }
}

/* One part's world matrix only, for an object off screen; a part blown off or melted still moves. */
void ko_joint_trans3(ENEMY_WORK *pEm, PARTS_W *pP_ptr, u32 be_flg, MATRIX *wm) {
    MATRIX m;
    VECTOR v; // never used
    PARTS_W *pO = pP_ptr->pOya_parts;
    MATRIX *owm = pP_ptr->pSuper;
    MATRIX *pm = &pP_ptr->M;

    if (pO != NULL && !(pO->Be_flg & PARTS_BE_ACTIVE) && (pO->Be_flg & PARTS_BE_FALL)) {
        pP_ptr->Be_flg = PARTS_BE_FALL;
        return;
    }
    if (!(be_flg & PARTS_BE_OWN_WORKM)) {
        CompM(owm, pm, wm);
    }
    matrix_copy(wm, &m);
    if (be_flg & PARTS_BE_BLAST) {
        Parts_bomb(pP_ptr);
    } else if (be_flg & PARTS_BE_MELT) {
        Parts_ryu(pP_ptr);
    }
}

/* Gives the object its array of parts, one for each part of its model, at work_top; returns where the array ends. */
PARTS_W *PartsWork_set(ENEMY_WORK *pEm, PARTS_W *work_top) {
    s32 n = pEm->block.model->num_parts.b[3];

    pEm->pSin_parts_ptr = work_top;
    pEm->Parts_num = n;
    return &work_top[pEm->Parts_num];
}

/* obj_link_parts with the object's tables copied into each part. */
s32 PartsWork_link(ENEMY_WORK *pEm, PARTS_W *Packet_top, s32 pKan_t_ptr, u32 Flg) {
    u8 *kodata;
    s32 n;
    u8 *b;
    MODEL_WORK mw; // never used
    AnimHdr *kan = (AnimHdr *)pKan_t_ptr;
    u32 parts_no = 0;
    u32 i = 0;
    u32 parts_num = pEm->Parts_num;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    u32 joi_num = kan->layout.h.num_parts;
    u32 *link_ptr = (u32 *)((u8 *)kan + (kan->links_off & 0xFFFC));
    PARTS_W *parts_top = pP_ptr;
    s16 *data_ptr = kan->positions;
    PartMesh *mesh = pEm->block.model->parts;
    u8 *link_top = (u8 *)link_ptr;

    link_root(pEm, pP_ptr);
    while (--parts_num != -1) {
        pP_ptr->Workm = gIdentityMatrix;
        pP_ptr->M.m = gIdentityRotation;
        pP_ptr->Poly_rgb.w = 0x808080;
        pP_ptr->Attribute = 0;
        *(s32 *)&pP_ptr->Cdir = 0;
        pP_ptr->Cdir.z = 0;
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.Add_dir_y = 0;
        pP_ptr->Free.neck.Add_dir_z = 0;
        pP_ptr->Free.neck.L_rot_y = 0;
        pP_ptr->Free.neck.L_rot_z = 0;
        pP_ptr->Be_flg = PARTS_BE_ACTIVE;
        pP_ptr->Workm.m[3][1] = 0; /* a halfword store at Workm + 0x14 */
        pP_ptr->Parts_no = parts_no;
        pP_ptr->block.tex_files = pEm->block.tex_files;
        pP_ptr->block.tex_handles = pEm->block.tex_handles;
        pP_ptr->block.vtx_buf = pEm->block.vtx_buf;
        pP_ptr->block.model = pEm->block.model;
        pP_ptr->block.tex_cols = pEm->block.tex_cols;
        pP_ptr->block.tex_rows = pEm->block.tex_rows;
        pP_ptr->block.prim_color = pEm->block.prim_color;
        pP_ptr->block.mesh = mesh++;
        pP_ptr->block.model = NULL;
        pP_ptr->block.pTmd2 = NULL;
        pP_ptr->Old.x = pP_ptr->M.t.x = data_ptr[i ^ 1];
        pP_ptr->Old.y = pP_ptr->M.t.y = data_ptr[(i + 1) ^ 1];
        pP_ptr->Old.z = pP_ptr->M.t.z = data_ptr[(i + 2) ^ 1];
        i += 3;
        if (joi_num != 0) {
            kodata = link_top + (*link_ptr >> 16);
            n = *link_ptr & 0xFFFF;

            while (--n != -1) {
                b = (u8 *)((s32)kodata ^ 3);

                kodata++;
                parts_top[*b].pSuper = &pP_ptr->Workm;
                parts_top[*b].pOya_parts = pP_ptr;
            }
            link_ptr++;
            joi_num--;
        } else {
            pP_ptr->pSuper = &gIdentityMatrix;
            pP_ptr->pOya_parts = NULL;
        }
        pP_ptr++;
        parts_no++;
    }
    return (s32)Packet_top;
}

/* Resets the object's parts: identity matrices, no rotation, and each one's position from the table
   at pKan_t_ptr + 8 (halves swapped pair by pair). */
void Init_Parts_work(ENEMY_WORK *pEm) {
    MODEL_WORK mw; // never used
    s32 cnt = 0;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    u32 parts_num = pEm->Parts_num;
    AnimHdr *file = (AnimHdr *)pEm->pKan_t_ptr;
    s16 *data_ptr;

    link_root(pEm, pP_ptr);
    data_ptr = file->positions;
    while (--parts_num != -1) {
        pP_ptr->Workm = gIdentityMatrix;
        pP_ptr->M.m = gIdentityRotation;
        pP_ptr->Poly_rgb.w = 0x808080;
        pP_ptr->Attribute = 0;
        *(s32 *)&pP_ptr->Cdir = 0;
        pP_ptr->Cdir.z = 0;
        pP_ptr->Be_flg = PARTS_BE_ACTIVE;
        pP_ptr->Workm.m[3][1] = 0; /* a halfword store at Workm + 0x14 */
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.Add_dir_y = 0;
        pP_ptr->Free.neck.Add_dir_z = 0;
        pP_ptr->Free.neck.L_rot_y = 0;
        pP_ptr->Free.neck.L_rot_z = 0;
        pP_ptr->Old.x = pP_ptr->M.t.x = data_ptr[cnt ^ 1];
        pP_ptr->Old.y = pP_ptr->M.t.y = data_ptr[(cnt + 1) ^ 1];
        pP_ptr->Old.z = pP_ptr->M.t.z = data_ptr[(cnt + 2) ^ 1];
        cnt += 3;
        pP_ptr++;
    }
}

/* Init_Parts_work with the file's parent links: part n's children (their indexes at the link's
   high half, count in its low half, bytes swapped in words) get it for parent. */
void obj_link_parts(ENEMY_WORK *pEm, s32 file) {
    u8 *kodata;
    s32 n;
    u8 *b;
    MODEL_WORK mw; // never used
    AnimHdr *kan = (AnimHdr *)file;
    s32 parts_no = 0;
    s32 i = 0;
    s32 parts_num = pEm->Parts_num;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    s32 joi_num = kan->layout.h.num_parts;
    u32 *link_ptr = (u32 *)((u8 *)kan + (kan->links_off & 0xFFFC));
    PARTS_W *parts_top = pP_ptr;
    s16 *data_ptr = kan->positions;
    u8 *link_top = (u8 *)link_ptr;

    link_root(pEm, pP_ptr);
    while (--parts_num != -1) {
        pP_ptr->Workm = gIdentityMatrix;
        pP_ptr->M.m = gIdentityRotation;
        pP_ptr->Poly_rgb.w = 0x808080;
        pP_ptr->Attribute = 0;
        *(s32 *)&pP_ptr->Cdir = 0;
        pP_ptr->Cdir.z = 0;
        pP_ptr->Free.neck.N_rot_y = 0;
        pP_ptr->Free.neck.N_rot_z = 0;
        pP_ptr->Free.neck.Add_dir_y = 0;
        pP_ptr->Free.neck.Add_dir_z = 0;
        pP_ptr->Free.neck.L_rot_y = 0;
        pP_ptr->Free.neck.L_rot_z = 0;
        pP_ptr->Be_flg = PARTS_BE_ACTIVE;
        pP_ptr->Workm.m[3][1] = 0; /* a halfword store at Workm + 0x14 */
        pP_ptr->Parts_no = parts_no;
        pP_ptr->Old.x = pP_ptr->M.t.x = data_ptr[i ^ 1];
        pP_ptr->Old.y = pP_ptr->M.t.y = data_ptr[(i + 1) ^ 1];
        pP_ptr->Old.z = pP_ptr->M.t.z = data_ptr[(i + 2) ^ 1];
        i += 3;
        if (joi_num != 0) {
            kodata = link_top + (*link_ptr >> 16);
            n = *link_ptr & 0xFFFF;

            while (--n != -1) {
                b = (u8 *)((s32)kodata ^ 3);

                kodata++;
                parts_top[*b].pSuper = &pP_ptr->Workm;
                parts_top[*b].pOya_parts = pP_ptr;
            }
            link_ptr++;
            joi_num--;
        } else {
            pP_ptr->pSuper = &gIdentityMatrix;
            pP_ptr->pOya_parts = NULL;
        }
        pP_ptr++;
        parts_no++;
    }
}

/* The bytes the object's parts need: 12 each, 20 per polygon of block.model and 26 per polygon of block.pTmd2. */
s32 Mem_ck_Parts_work(ENEMY_WORK *pEm) {
    u32 parts_num = pEm->Parts_num;
    u32 Mem = 0;
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;

    for (; --parts_num != -1; pP_ptr++) {
        Mem += 12;
        Mem += ((TMD_MEM *) pP_ptr->block.model)->n_poly * 20;
        Mem += pP_ptr->block.pTmd2->n_poly * 26;
    }
    return Mem;
}

/* the root's matrix from its rotation (scaled by Size under EM_BE_SCALED), then each part's */
void Joint_pos_trans(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    Vec3i v;
    u8 i;

    RotMatrix(&pEm->Cdir, &pEm->M);
    if (pEm->Be_flg & EM_BE_SCALED) {
        v.x = pEm->Size;
        v.y = pEm->Size;
        v.z = pEm->Size;
        ScaleMatrix(&pEm->M, &v);
    }
    i = pEm->Parts_num;
    do {
        ko_joint_trans3(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
        pP_ptr++;
    } while (--i != 0);
}

/* A part falling loose: moves it by Old, bounces it off floor and walls until Timer3 is 1 and it is no longer
   drawn, and turns it to the angles in Old2. */
void Parts_down(PARTS_W *pP_ptr, MATRIX *wm) {
    MATRIX M;
    SVECTOR Sv;
    MATRIX M0;
    MATRIX M1; // never used
    MATRIX M2;
    ENEMY_WORK *pEm = G.pEm;
    s32 Ground;

    if (pP_ptr->Timer3 == 0) {
        Sv.y = pP_ptr->Old.x;
        Sv.x = Sv.z = 0;
        RotMatrix(&Sv, &M);
        Sv.x = pP_ptr->Old.z;
        Sv.y = pP_ptr->Old.y;
        ApplyMatrixSV(&M, &Sv, (SVECTOR *)&pP_ptr->Old);
        pP_ptr->Timer3 = 3;
        pP_ptr->Timer2 = 0xF;
    }
    if (pP_ptr->Timer3 >= 2) {
        Ground = Sca_get_ground(&pP_ptr->Workm.t, 100, SCA_ID_STOPS_EFFECTS, 1);
        wm->t.x += pP_ptr->Old.x;
        wm->t.y += pP_ptr->Old.y += pP_ptr->Timer1;
        wm->t.z += pP_ptr->Old.z;
        if (Ground < wm->t.y) {
            pP_ptr->Timer3--;
            wm->t.y = Ground;
            pP_ptr->Old.y *= -1;
            pP_ptr->Old.y >>= 2;
            pP_ptr->Old.x >>= 2;
            pP_ptr->Old.z >>= 2;
            Esp_call((((u32)pEm->Be_flg >> 19 & 0x18) << 16) | 0x7D0,
                     Rnd() * 16, &pP_ptr->Workm, NULL);
            if (pP_ptr->Be_flg & PARTS_BE_MELT) {
                pP_ptr->Be_flg |= PARTS_BE_SCALE_WORLD;
                pP_ptr->Size.x = 7000;
                pP_ptr->Size.z = 7000;
                pP_ptr->Size.y = 0;
                pP_ptr->Timer3 = 1;
            }
            if (pP_ptr->Timer3 == 1) {
                wm->t.y = Ground;
                pP_ptr->Be_flg &= ~PARTS_BE_ACTIVE;
            }
        }
        if (Sca_ck_hit(&pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t.y / -1800), SCA_ID_STOPS_EFFECTS) != 0) {
            pP_ptr->Old.x >>= 2;
            pP_ptr->Old.z >>= 2;
            pP_ptr->Old.x *= -1;
            pP_ptr->Old.z *= -1;
        }
    }
    if (pP_ptr->Timer2 >= 0) {
        Sv.x = pP_ptr->Old2.x;
        Sv.y = pP_ptr->Old2.y;
        Sv.z = pP_ptr->Old2.z;
        RotMatrix(&Sv, &M0);
        HMatrix(&pP_ptr->Workm, &M0, &pP_ptr->Workm, 0x1000 - (pP_ptr->Timer2 << 8));
        pP_ptr->Timer2--;
    }
}

/* Moves a part thrown by a blast: up or down by V0_y, which G changes every frame, and along the ground in the
   direction V0_x by V0_z (never below 0), which Gxz changes. It is gone after 29 frames. */
void Parts_bomb(PARTS_W *pP_ptr) {
    MATRIX M;
    SVECTOR Sv;
    SVECTOR Sv1;

    if ((pP_ptr->Free.bomb.Cnt0 & 0x7FFF) >= 29) {
        pP_ptr->Be_flg = 0;
    } else {
        pP_ptr->Free.bomb.Cnt0++;
    }
    pP_ptr->Free.bomb.V0_y += pP_ptr->Free.bomb.G;
    pP_ptr->Workm.t.y += pP_ptr->Free.bomb.V0_y;
    Sv.y = pP_ptr->Free.bomb.V0_x;
    Sv.x = Sv.z = 0;
    RotMatrix(&Sv, &M);
    pP_ptr->Free.bomb.V0_z += pP_ptr->Free.bomb.Gxz;
    if (pP_ptr->Free.bomb.V0_z < 0) {
        pP_ptr->Free.bomb.V0_z = 0;
    }
    Sv.x = pP_ptr->Free.bomb.V0_z;
    Sv.y = 0;
    ApplyMatrixSV(&M, &Sv, &Sv1);
    pP_ptr->Workm.t.x += Sv1.x;
    pP_ptr->Workm.t.z += Sv1.z;
}

/* Counts R_timer down, stepping Gt3_y and Gt4_y by Gt3_gy and Gt4_gy; when the count is over, the part is
   set to fall (Parts_down) if RYU_DROPS is on. */
void Parts_ryu(PARTS_W *pP_ptr) {
    if (pP_ptr->Free.ryu.R_timer & RYU_COUNT_MASK) {
        pP_ptr->Free.ryu.R_timer--;
        pP_ptr->Free.ryu.Gt3_y += pP_ptr->Free.ryu.Gt3_gy;
        pP_ptr->Free.ryu.Gt4_y += pP_ptr->Free.ryu.Gt4_gy;
        if ((u16)pP_ptr->Free.ryu.R_timer == RYU_DROPS) {
            pP_ptr->Be_flg |= (G.options & OPTION_VIOLENCE_HIGH) ? PARTS_BE_DROPPED : 0;
            pP_ptr->Old.x = 0;
            pP_ptr->Timer3 = 0;
            pP_ptr->Old.z = 0;
            pP_ptr->Old.y = 0;
            pP_ptr->Timer1 = 30;
            pP_ptr->Old2.x = 0;
            pP_ptr->Old2.y = G.pEm->Cdir.y;
            pP_ptr->Old2.z = 0x400;
        }
    }
}

/* Blends the first two rows, (pM0 * (0x1000 - Late) + pM1 * Late) >> 12, into pM2;
   MatrixNormal_0 then rebuilds all three rows from them. */
void HMatrix(MATRIX *pM0, MATRIX *pM1, MATRIX *pM2, u32 Late) {
    u32 inv = 0x1000 - Late;

    pM2->m[0][0] = (pM0->m[0][0] * inv + pM1->m[0][0] * Late) >> 12;
    pM2->m[0][1] = (pM0->m[0][1] * inv + pM1->m[0][1] * Late) >> 12;
    pM2->m[0][2] = (pM0->m[0][2] * inv + pM1->m[0][2] * Late) >> 12;
    pM2->m[1][0] = (pM0->m[1][0] * inv + pM1->m[1][0] * Late) >> 12;
    pM2->m[1][1] = (pM0->m[1][1] * inv + pM1->m[1][1] * Late) >> 12;
    pM2->m[1][2] = (pM0->m[1][2] * inv + pM1->m[1][2] * Late) >> 12;
    MatrixNormal_0(pM2, pM2);
}

s32 J_seq(AnimHdr *Kan_t_ptr, u32 *Seq_t_ptr, u32 *pSeq_ptr, u32 Late_flg);
s32 J_seq2(AnimHdr *Kan_t_ptr, u32 *Seq_t_ptr, u32 *pSeq_ptr, u32 Late_flg);

/* Plays pEm's animation forward or (a high half in Late_flg) backward: the frame anim.b[1] of entry
   anim.b[0] in the table Seq_t_ptr (offset << 16 | count) goes to pNow_seq and to J_seq. */
s32 Joint_move(ENEMY_WORK *pEm, u32 Kan_t_ptr, u32 Seq_t_ptr, u32 Late_flg) {
    u32 *seq_ptr = (u32 *)Seq_t_ptr + pEm->anim.b[0];
    u32 f_num = *seq_ptr & 0xFFFF;

    if (Late_flg & LATE_BACKWARD_MASK) {
        seq_ptr = (u32 *)(Seq_t_ptr + (*seq_ptr >> 16)) + (s32)(f_num - pEm->anim.b[1] - 1);
    } else {
        seq_ptr = (u32 *)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->anim.b[1];
    }
    pEm->pNow_seq = seq_ptr;
    return J_seq((AnimHdr *)Kan_t_ptr, (u32 *)Seq_t_ptr, seq_ptr, Late_flg);
}

/* Turns *rot by a whole turn when that is the short way from the angle it is mixed with: ck is the
   difference of the two plus half a turn. */
static inline void turn_short_way(s16 *rot, u32 ck) {
    if (ck > 0x1000) {
        s32 r = *rot;

        *rot = (ck & 0x8000) ? r + 0x1000 : r - 0x1000;
    }
}

/* J_seq2 for rotations kept in Cdir: the frame's are decoded to Rot, then copied, or under a blend (hokan
   counts it down, Pos_y is its weight then) turned the short way round and mixed in. The first three loops
   are gotos: the game's code shows no loop there (as loops 143, 6 and 63 instructions differ). */
s32 J_seq(AnimHdr *Kan_t_ptr, u32 *Seq_t_ptr, u32 *pSeq_ptr, u32 Late_flg) {
    u32 *data_ptr;
    PARTS_W *pP_ptr;
    PARTS_W *pP_ptr1;
    u32 i;
    u32 j;
    u32 hokan;
    s32 Pos_y;
    u32 f_num;
    ENEMY_WORK *pEm = G.pEm;
    MATRIX M0; // never used, nor M1
    MATRIX M1;
    u32 v;
    u32 x;
    u16 z;

    f_num = Seq_t_ptr[pEm->anim.b[0]] & 0xFFFF;
    data_ptr = (u32 *)((u8 *)Kan_t_ptr + Kan_t_ptr->frames_off);
    data_ptr += (Kan_t_ptr->layout.w >> 18) * (*pSeq_ptr & SEQ_FRAME_MASK);
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->M.t.x = (s16)data_ptr[0];
    Pos_y = (s32)data_ptr[0] >> 16;
    Pos_y *= pEm->Parts0_pos_y;
    pP_ptr->M.t.y = Pos_y >> 12;
    pP_ptr->M.t.z = (s16)data_ptr[1];
    pP_ptr1 = pP_ptr;
    i = Kan_t_ptr->layout.w & 0xFFFF;
    hokan = pEm->anim.b[2];
    j = i;
    if (hokan != 0) {
        gAnimBlendFromPos.x = pP_ptr->Old.x;
        gAnimBlendFromPos.y = pP_ptr->Old.y;
        gAnimBlendFromPos.z = pP_ptr->Old.z;
        Pos_y = (Late_flg & LATE_STEP_MASK) * hokan;
        pP_ptr->M.t.x = (pP_ptr->M.t.x * (0x1000 - Pos_y) + gAnimBlendFromPos.x * Pos_y) >> 12;
        pP_ptr->M.t.y = (pP_ptr->M.t.y * (0x1000 - Pos_y) + gAnimBlendFromPos.y * Pos_y) >> 12;
        pP_ptr->M.t.z = (pP_ptr->M.t.z * (0x1000 - Pos_y) + gAnimBlendFromPos.z * Pos_y) >> 12;
    }
    data_ptr += 3;
    pP_ptr->Old.x = pP_ptr->M.t.x;
    pP_ptr->Old.y = pP_ptr->M.t.y;
    pP_ptr->Old.z = pP_ptr->M.t.z;
top:
    pP_ptr->Rot.xy = ((*data_ptr & 0xFFF) << 16) | ((*data_ptr & 0xFFF000) >> 12);
    z = *data_ptr++ >> 24;
    z |= ((*data_ptr & 0xF) << 8);
    pP_ptr->Rot.v.z = z;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    pP_ptr->Rot.xy = ((*data_ptr & 0xFFF0) << 12) | ((*data_ptr & 0xFFF0000) >> 16);
    v = *data_ptr++ >> 28;
    v |= ((*data_ptr & 0xFF) << 4);
    pP_ptr->Rot.v.z = v;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    pP_ptr->Rot.xy = ((*data_ptr & 0xFFF00) << 8) | (*data_ptr >> 20);
    data_ptr++;
    pP_ptr->Rot.v.z = *data_ptr & 0xFFF;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    v = *data_ptr++;
    pP_ptr->Rot.xy = ((v & 0xFFF000) << 4) | ((v >> 24) | ((*data_ptr & 0xF) << 8));
    pP_ptr->Rot.v.z = (*data_ptr & 0xFFF0) >> 4;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    v = *data_ptr++;
    pP_ptr->Rot.xy = (v & 0xFFF0000) | ((v >> 28) | ((*data_ptr & 0xFF) << 4));
    pP_ptr->Rot.v.z = (*data_ptr & 0xFFF00) >> 8;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    x = *data_ptr++;
    pP_ptr->Rot.xy = ((x >> 4) & 0xFFF0000) | (*data_ptr & 0xFFF);
    pP_ptr->Rot.v.z = (*data_ptr & 0xFFF000) >> 12;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    v = *data_ptr++;
    pP_ptr->Rot.xy = ((v >> 8) & 0xFFF0000) | ((*data_ptr & 0xF) << 24) | ((*data_ptr & 0xFFF0) >> 4);
    pP_ptr->Rot.v.z = (*data_ptr & 0xFFF0000) >> 16;
    pP_ptr++;
    if (--i == 0) {
        goto done;
    }
    v = *data_ptr++;
    pP_ptr->Rot.xy = ((v >> 12) & 0xFFF0000) | ((*data_ptr & 0xFF) << 20) | ((*data_ptr & 0xFFF00) >> 8);
    pP_ptr->Rot.v.z = *data_ptr++ >> 20;
    pP_ptr++;
    if (--i != 0) {
        goto top;
    }
done:
    i = j;
    pP_ptr = pP_ptr1;
    if (hokan == 0) {
    copy:
        *(s32 *)&pP_ptr1->Cdir = pP_ptr1->Rot.xy;
        pP_ptr1->Cdir.z = pP_ptr1->Rot.v.z;
        pP_ptr1++;
        if (--j != 0) {
            goto copy;
        }
    } else {
        u32 ck;
        u32 ck1;
        u32 ck2;

        pEm->anim.b[2]--;
    mix:
        *(s32 *)&pP_ptr1->Cdir &= 0xFFF0FFF;
        pP_ptr1->Cdir.z &= 0xFFF;
        ck = pP_ptr1->Rot.v.x - pP_ptr1->Cdir.x + 0x800;
        ck1 = pP_ptr1->Rot.v.y - pP_ptr1->Cdir.y + 0x800;
        ck2 = pP_ptr1->Rot.v.z - pP_ptr1->Cdir.z + 0x800;
        turn_short_way(&pP_ptr1->Rot.v.x, ck);
        turn_short_way(&pP_ptr1->Rot.v.y, ck1);
        turn_short_way(&pP_ptr1->Rot.v.z, ck2);
        pP_ptr1->Cdir.x = (pP_ptr1->Cdir.x * Pos_y + pP_ptr1->Rot.v.x * (0x1000 - Pos_y)) >> 12;
        pP_ptr1->Cdir.y = (pP_ptr1->Cdir.y * Pos_y + pP_ptr1->Rot.v.y * (0x1000 - Pos_y)) >> 12;
        pP_ptr1->Cdir.z = (pP_ptr1->Cdir.z * Pos_y + pP_ptr1->Rot.v.z * (0x1000 - Pos_y)) >> 12;
        pP_ptr1++;
        if (--j != 0) {
            goto mix;
        }
    }
    do {
        if (!(pP_ptr->Be_flg & PARTS_BE_OWN_M)) {
            RotMatrix(&pP_ptr->Cdir, &pP_ptr->M);
        }
        pP_ptr++;
    } while (--i != 0);
    if (++pEm->anim.b[1] >= f_num) {
        pEm->anim.b[1] = 0;
        return 1;
    }
    return 0;
}

/* J_seq for the parts whose bits are set in On_parts_flg only; part 0's rotation goes to the record's
   own matrix, P0_m, when P0_parts_no is 0. */
s32 Joint_move_p(JOINT_P *pJp, u32 Kan_t_ptr, u32 Seq_t_ptr, u32 Late_flg) {
    u32 *data_ptr;
    PARTS_W *pP_ptr;
    PARTS_W *pP_ptr1;
    u32 i;
    u32 j;
    u32 hokan;
    s32 Pos_y;
    u32 *pSeq_ptr = (u32 *)Seq_t_ptr + pJp->Move_no;
    u32 f_num = *pSeq_ptr & 0xFFFF;
    u32 k;
    u32 Jp_flg;

    if (Late_flg & LATE_BACKWARD_MASK) {
        pSeq_ptr = (u32 *)(Seq_t_ptr + (*pSeq_ptr >> 16)) + (s32)(f_num - pJp->Move_cnt - 1);
    } else {
        pSeq_ptr = (u32 *)(Seq_t_ptr + (*pSeq_ptr >> 16)) + pJp->Move_cnt;
    }
    pP_ptr1 = G.pEm->pSin_parts_ptr;
    hokan = pJp->Hokan_flg;
    k = pJp->P0_parts_no;
    Jp_flg = pJp->On_parts_flg;
    pP_ptr = pP_ptr1;
    data_ptr = (u32 *)(Kan_t_ptr + ((AnimHdr *)Kan_t_ptr)->frames_off);
    data_ptr += (((AnimHdr *)Kan_t_ptr)->layout.w >> 18) * (*pSeq_ptr & SEQ_FRAME_MASK);
    Pos_y = (s32)data_ptr[0] >> 16;
    data_ptr += 3;
    f_num = ((u32 *)Seq_t_ptr)[pJp->Move_no] & 0xFFFF;
    Pos_y *= G.pEm->Parts0_pos_y;
    pJp->P0_m.t.y = Pos_y >> 12;
    j = ((AnimHdr *)Kan_t_ptr)->layout.w & 0xFFFF;
    Pos_y = Late_flg & LATE_STEP_MASK;
    i = j;
    for (;;) {
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[0] & 0xFFF) << 16) | ((data_ptr[0] & 0xFFF000) >> 12);
            pP_ptr->Rot.v.z = (data_ptr[0] >> 24) | ((data_ptr[1] & 0xF) << 8);
        }
        if (k == 0) {
            k = -1;
            *(s32 *)&pJp->P0_sv = ((data_ptr[0] & 0xFFF) << 16) | ((data_ptr[0] & 0xFFF000) >> 12);
            pJp->P0_sv.z = (data_ptr[0] >> 24) | ((data_ptr[1] & 0xF) << 8);
            RotMatrix(&pJp->P0_sv, &pJp->P0_m);
        }
        Jp_flg >>= 1;
        pP_ptr++;
        data_ptr++;
        if (--i == 0) {
            break;
        }
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[0] & 0xFFF0) << 12) | ((data_ptr[0] & 0xFFF0000) >> 16);
            pP_ptr->Rot.v.z = (data_ptr[0] >> 28) | ((data_ptr[1] & 0xFF) << 4);
        }
        Jp_flg >>= 1;
        data_ptr++;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[0] & 0xFFF00) << 8) | (data_ptr[0] >> 20);
            pP_ptr->Rot.v.z = data_ptr[1] & 0xFFF;
        }
        Jp_flg >>= 1;
        data_ptr++;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[0] & 0xFFF000) << 4) | ((data_ptr[0] >> 24) | ((data_ptr[1] & 0xF) << 8));
            pP_ptr->Rot.v.z = (data_ptr[1] & 0xFFF0) >> 4;
        }
        Jp_flg >>= 1;
        data_ptr++;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = (data_ptr[0] & 0xFFF0000) | ((data_ptr[0] >> 28) | ((data_ptr[1] & 0xFF) << 4));
            pP_ptr->Rot.v.z = (data_ptr[1] & 0xFFF00) >> 8;
        }
        Jp_flg >>= 1;
        data_ptr++;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[0] >> 4) & 0xFFF0000) | (data_ptr[1] & 0xFFF);
            pP_ptr->Rot.v.z = (data_ptr[1] & 0xFFF000) >> 12;
        }
        Jp_flg >>= 1;
        data_ptr++;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        data_ptr++;
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[-1] >> 8) & 0xFFF0000) | ((data_ptr[0] & 0xF) << 24)
                | ((data_ptr[0] & 0xFFF0) >> 4);
            pP_ptr->Rot.v.z = (data_ptr[0] & 0xFFF0000) >> 16;
        }
        Jp_flg >>= 1;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        data_ptr++;
        if (Jp_flg & 1) {
            pP_ptr->Rot.xy = ((data_ptr[-1] >> 12) & 0xF0000) | ((data_ptr[0] & 0xFF) << 20)
                | ((data_ptr[0] & 0xFFF00) >> 8);
            pP_ptr->Rot.v.z = data_ptr[0] >> 20;
        }
        Jp_flg >>= 1;
        data_ptr++;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
    }
    Jp_flg = pJp->On_parts_flg;
    if (hokan == 0) {
        do {
            if (Jp_flg & 1) {
                *(s32 *)&pP_ptr1->Cdir = pP_ptr1->Rot.xy;
                pP_ptr1->Cdir.z = pP_ptr1->Rot.v.z;
                RotMatrix(&pP_ptr1->Rot.v, &pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;
        } while (--j != 0);
    } else {
        do {
            if (Jp_flg & 1) {
                u32 ck;
                u32 ck1;
                u32 ck2;

                *(s32 *)&pP_ptr1->Cdir &= 0xFFF0FFF;
                pP_ptr1->Cdir.z &= 0xFFF;
                ck = pP_ptr1->Rot.v.x - pP_ptr1->Cdir.x + 0x800;
                ck1 = pP_ptr1->Rot.v.y - pP_ptr1->Cdir.y + 0x800;
                ck2 = pP_ptr1->Rot.v.z - pP_ptr1->Cdir.z + 0x800;
                turn_short_way(&pP_ptr1->Rot.v.x, ck);
                turn_short_way(&pP_ptr1->Rot.v.y, ck1);
                turn_short_way(&pP_ptr1->Rot.v.z, ck2);
                pP_ptr1->Cdir.x = (pP_ptr1->Cdir.x * Pos_y + pP_ptr1->Rot.v.x * (0x1000 - Pos_y)) >> 12;
                pP_ptr1->Cdir.y = (pP_ptr1->Cdir.y * Pos_y + pP_ptr1->Rot.v.y * (0x1000 - Pos_y)) >> 12;
                pP_ptr1->Cdir.z = (pP_ptr1->Cdir.z * Pos_y + pP_ptr1->Rot.v.z * (0x1000 - Pos_y)) >> 12;
                RotMatrix(&pP_ptr1->Cdir, &pP_ptr1->M);
            }
            Jp_flg >>= 1;
            pP_ptr1++;
            pJp->Hokan_flg--;
        } while (--j != 0);
    }
    if (++pJp->Move_cnt >= f_num) {
        pJp->Move_cnt = 0;
        return 1;
    }
    return 0;
}

/* Joint_move's twin, for J_seq2. */
s32 Joint_move2(ENEMY_WORK *pEm, u32 Kan_t_ptr, u32 Seq_t_ptr, u32 Late_flg) {
    u32 *seq_ptr = (u32 *)Seq_t_ptr + pEm->anim.b[0];
    u32 f_num = *seq_ptr & 0xFFFF;

    if (Late_flg & LATE_BACKWARD_MASK) {
        seq_ptr = (u32 *)(Seq_t_ptr + (*seq_ptr >> 16)) + (s32)(f_num - pEm->anim.b[1] - 1);
    } else {
        seq_ptr = (u32 *)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->anim.b[1];
    }
    pEm->pNow_seq = seq_ptr;
    return J_seq2((AnimHdr *)Kan_t_ptr, (u32 *)Seq_t_ptr, seq_ptr, Late_flg);
}

/* Decodes animation frame *pSeq_ptr & SEQ_FRAME_MASK of Kan_t_ptr into the parts of G.pEm: the
   root position (blended toward the last one while anim.b[2] counts down), then 3 x 12 bits of
   rotation per part, 8 parts per 9 words. Steps the frame counter anim.b[1], wrapping (TRUE)
   at Seq_t_ptr[anim.b[0]]'s low half. */
s32 J_seq2(AnimHdr *Kan_t_ptr, u32 *Seq_t_ptr, u32 *pSeq_ptr, u32 Late_flg) {
    u32 *data_ptr;
    PARTS_W *pP_ptr;
    PARTS_W *pP_ptr1;
    u32 i;
    u32 j;
    u32 hokan;
    s32 Pos_y;
    u32 f_num;
    ENEMY_WORK *pEm = G.pEm;
    MATRIX M0;
    MATRIX M1;
    u8 unused[0x80]; // the game's frame has 0x80 more bytes after M1; what they were is not known
    u32 v;
    u32 x;
    u16 z;

    f_num = Seq_t_ptr[pEm->anim.b[0]] & 0xFFFF;
    data_ptr = (u32 *)((u8 *)Kan_t_ptr + Kan_t_ptr->frames_off);
    data_ptr += (Kan_t_ptr->layout.w >> 18) * (*pSeq_ptr & SEQ_FRAME_MASK);
    pP_ptr1 = pEm->pSin_parts_ptr;
    Pos_y = (s32)data_ptr[0] >> 16;
    Pos_y *= pEm->Parts0_pos_y;
    pP_ptr1->M.t.x = (s16)data_ptr[0];
    pP_ptr1->M.t.y = Pos_y >> 12;
    pP_ptr1->M.t.z = (s16)data_ptr[1];
    hokan = pEm->anim.b[2];
    j = Kan_t_ptr->layout.w & 0xFFFF;
    if (hokan != 0) {
        gAnimBlendFromPos.x = pP_ptr1->Old.x;
        gAnimBlendFromPos.y = pP_ptr1->Old.y;
        gAnimBlendFromPos.z = pP_ptr1->Old.z;
        Pos_y = (Late_flg & LATE_STEP_MASK) * hokan;
        pP_ptr1->M.t.x = (pP_ptr1->M.t.x * (0x1000 - Pos_y) + gAnimBlendFromPos.x * Pos_y) >> 12;
        pP_ptr1->M.t.y = (pP_ptr1->M.t.y * (0x1000 - Pos_y) + gAnimBlendFromPos.y * Pos_y) >> 12;
        pP_ptr1->M.t.z = (pP_ptr1->M.t.z * (0x1000 - Pos_y) + gAnimBlendFromPos.z * Pos_y) >> 12;
    }
    data_ptr += 3;
    pP_ptr1->Old.x = pP_ptr1->M.t.x;
    pP_ptr1->Old.y = pP_ptr1->M.t.y;
    pP_ptr1->Old.z = pP_ptr1->M.t.z;
    pP_ptr = pP_ptr1;
    i = j;
    for (;;) {
        pP_ptr->Rot.xy = ((*data_ptr & 0xFFF) << 16) | ((*data_ptr & 0xFFF000) >> 12);
        z = *data_ptr++ >> 24;
        z |= ((*data_ptr & 0xF) << 8);
        pP_ptr->Rot.v.z = z;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        pP_ptr->Rot.xy = ((*data_ptr & 0xFFF0) << 12) | ((*data_ptr & 0xFFF0000) >> 16);
        v = *data_ptr++ >> 28;
        v |= ((*data_ptr & 0xFF) << 4);
        pP_ptr->Rot.v.z = v;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        pP_ptr->Rot.xy = ((*data_ptr & 0xFFF00) << 8) | (*data_ptr >> 20);
        data_ptr++;
        pP_ptr->Rot.v.z = *data_ptr & 0xFFF;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        v = *data_ptr++;
        pP_ptr->Rot.xy = ((v & 0xFFF000) << 4) | ((v >> 24) | ((*data_ptr & 0xF) << 8));
        pP_ptr->Rot.v.z = (*data_ptr & 0xFFF0) >> 4;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        v = *data_ptr++;
        pP_ptr->Rot.xy = (v & 0xFFF0000) | ((v >> 28) | ((*data_ptr & 0xFF) << 4));
        pP_ptr->Rot.v.z = (*data_ptr & 0xFFF00) >> 8;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        x = *data_ptr++;
        pP_ptr->Rot.xy = ((x >> 4) & 0xFFF0000) | (*data_ptr & 0xFFF);
        pP_ptr->Rot.v.z = (*data_ptr & 0xFFF000) >> 12;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        v = *data_ptr++;
        pP_ptr->Rot.xy = ((v >> 8) & 0xFFF0000) | ((*data_ptr & 0xF) << 24) | ((*data_ptr & 0xFFF0) >> 4);
        pP_ptr->Rot.v.z = (*data_ptr & 0xFFF0000) >> 16;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
        v = *data_ptr++;
        pP_ptr->Rot.xy = ((v >> 12) & 0xFFF0000) | ((*data_ptr & 0xFF) << 20) | ((*data_ptr & 0xFFF00) >> 8);
        pP_ptr->Rot.v.z = *data_ptr++ >> 20;
        pP_ptr++;
        if (--i == 0) {
            break;
        }
    }
    if (hokan == 0) {
        do {
            RotMatrix(&pP_ptr1->Rot.v, &pP_ptr1->M);
            matrix_normalize_rows02(&pP_ptr1->M, &pP_ptr1->M);
            pP_ptr1++;
        } while (--j != 0);
    } else {
        pEm->anim.b[2]--;
        do {
            ((s32 *)&M0)[0] = ((s32 *)&pP_ptr1->M)[0];
            ((s32 *)&M0)[1] = ((s32 *)&pP_ptr1->M)[1];
            ((s32 *)&M0)[2] = ((s32 *)&pP_ptr1->M)[2];
            ((s32 *)&M0)[3] = ((s32 *)&pP_ptr1->M)[3];
            ((s32 *)&M0)[4] = ((s32 *)&pP_ptr1->M)[4];
            RotMatrix(&pP_ptr1->Rot.v, &M1);
            HMatrix(&M0, &M1, &pP_ptr1->M, 0xFFF - Pos_y);
            pP_ptr1++;
        } while (--j != 0);
    }
    if (++pEm->anim.b[1] >= f_num) {
        pEm->anim.b[1] = 0;
        return 1;
    }
    return 0;
}

/* Steps the frame, anim.b[1], of animation anim.b[0] in table Seq_t_ptr (offset << 16 | count),
   points pNow_seq at it and wraps at the count (TRUE). */
s32 obj_step_anim_frame(ENEMY_WORK *pEm, u32 Seq_t_ptr) {
    u32 *seq_ptr = (u32 *)Seq_t_ptr + pEm->anim.b[0];
    u32 f_num = *seq_ptr & 0xFFFF;

    seq_ptr = (u32 *)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->anim.b[1];
    pEm->pNow_seq = seq_ptr;
    if (++pEm->anim.b[1] >= f_num) {
        pEm->anim.b[1] = 0;
        return 1;
    }
    return 0;
}
