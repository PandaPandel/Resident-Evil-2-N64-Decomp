#include "common.h"
#include "game.h"
#include "main.h"
#include "draw.h"
#include "gmath.h"
#include "model.h"
#include "player.h"

s16 Bomb_tbl[2][30] = {
    {
        30, 59, 87, 114, 140, 165, 189, 212, 234, 255, 275, 294, 312, 329, 345,
        360, 374, 387, 399, 410, 420, 429, 437, 444, 450, 455, 459, 462, 464, 465,
    },
    {
        180, 354, 522, 684, 840, 990, 1134, 1272, 1404, 1530, 1650, 1764, 1872, 1974, 2070,
        2160, 2244, 2322, 2394, 2460, 2520, 2574, 2622, 2664, 2700, 2730, 2754, 2772, 2784, 2790,
    },
};

u32 *PresetObjectGT3_neo(MODEL_WORK *pMw, u32 *G_packet) {
    return G_packet;
}

u32 *PresetObjectGT4_neo(MODEL_WORK *pMw, u32 *G_packet) {
    return G_packet;
}

/* Called by nothing: turns the four offsets in each record of a model file into addresses. */
void mapModelingData(TmdHeader *pHead) {
    u32 nPoly = pHead->count;
    TMD_MEM *pT_head = pHead->recs;
    u32 ad_head = (s32) pHead->recs;

    do {
        pT_head->ver_top += ad_head;
        pT_head->nor_top += ad_head;
        pT_head->prim_top += ad_head;
        pT_head->scale += ad_head;
        pT_head++;
    } while (--nPoly != 0);
}

/* nlm = klwm seen from lwm: lwm's inverse times klwm, and klwm's position minus lwm's turned the same way */
void MulLMatrix(MATRIX *lwm, MATRIX *klwm, MATRIX *nlm) {
    MATRIX tmp;
    Vec3i vec;

    TransposeMatrix(lwm, &tmp);
    MulMatrix0(&tmp, klwm, nlm);
    vec.x = klwm->t.x - lwm->t.x;
    vec.y = klwm->t.y - lwm->t.y;
    vec.z = klwm->t.z - lwm->t.z;
    ApplyMatrixLV(&tmp, &vec, &vec);
    nlm->t.x = vec.x;
    nlm->t.y = vec.y;
    nlm->t.z = vec.z;
}

void mirror_weapon_change_stub(ENEMY_WORK *pPl) {

}

/* Copies each of the object's parts (Parts_num of them) from pSin_parts_ptr into pM_char_ptr, the ones
   drawn in the mirror. */
void Parts_work_cp(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr = pEm->pSin_parts_ptr;
    PARTS_W *pM_ptr = pEm->pM_char_ptr;
    u32 p_num = pEm->Parts_num;

    do {
        pM_ptr->Be_flg = pP_ptr->Be_flg;
        pM_ptr->M = pP_ptr->M;
        pM_ptr->Workm = pP_ptr->Workm;
        pM_ptr->pSuper = pP_ptr->pSuper;
        pM_ptr->pOya_parts = pP_ptr->pOya_parts;
        pM_ptr->Timer0 = pP_ptr->Timer0;
        pM_ptr->Timer1 = pP_ptr->Timer1;
        pM_ptr->Timer2 = pP_ptr->Timer2;
        pM_ptr->Timer3 = pP_ptr->Timer3;
        pM_ptr->Size = pP_ptr->Size;
        pM_ptr->Rot.v = pP_ptr->Rot.v;
        pM_ptr->Cdir = pP_ptr->Cdir;
        *(SVECTOR *)&pM_ptr->Old = *(SVECTOR *)&pP_ptr->Old; /* and Old2.x */
        pM_ptr->Free.w[0] = pP_ptr->Free.w[0];
        pM_ptr->Free.w[1] = pP_ptr->Free.w[1];
        pM_ptr->Free.w[2] = pP_ptr->Free.w[2];
        pM_ptr->Free.w[3] = pP_ptr->Free.w[3];
        pM_ptr->Free.w[4] = pP_ptr->Free.w[4];
        pP_ptr++;
        pM_ptr++;
    } while (--p_num != 0);
}

void Mirror_view(RCUT *pV0, RCUT *pV1, u8 flg, s16 mxz) {
    *pV1 = *pV0;
    if (flg == 1) {
        pV1->View_p[0] = pV0->View_p[0] + (mxz - pV0->View_p[0]) * 2;
        pV1->View_r[0] = pV0->View_r[0] + (mxz - pV0->View_r[0]) * 2;
    } else if (flg == 0) {
        pV1->View_p[2] = pV0->View_p[2] + (mxz - pV0->View_p[2]) * 2;
        pV1->View_r[2] = pV0->View_r[2] + (mxz - pV0->View_r[2]) * 2;
    } else {
        pV1->View_p[1] = pV0->View_p[1] + (mxz - pV0->View_p[1]) * 2;
        pV1->View_r[1] = pV0->View_r[1] + (mxz - pV0->View_r[1]) * 2;
    }
}

/* Whether the cut's camera (pV0's View_p) sees point pos in the mirror: both must be on the same side of the
   mirror line Mirror_pos, and the sight line to pos's reflection must cross it between Mirror_min and
   Mirror_max. flg is 0 for a mirror line on z, 1 on x; doubled, it is that axis's index. */
u8 Mirror_in_view(RCUT *pV0, u8 flg, Vec3i *pos) {
    Global *g = &G;
    s32 ck;
    s32 D5;

    flg *= 2;
    ck = *(&pos->z - flg) - g->Mirror_pos;
    D5 = *(&pV0->View_p[2] - flg) - g->Mirror_pos;
    if ((ck ^ D5) < 0) {
        return 0;
    }
    return (u32)((*(&pos->x + flg) - *(pV0->View_p + flg)) * D5 / (ck + D5) + *(pV0->View_p + flg) - g->Mirror_min) <
           (g->Mirror_max - g->Mirror_min);
}

/* draws the object in the mirror when the current cut's camera sees it there (always for Mirror_flg 2) */
void Mirror_trans(ENEMY_WORK *pEm) {
    MATRIX m; // never used
    MATRIX T_Wsmatrix;
    RCUT M_cut;

    if (G.Mirror_flg == 2 ||
        Mirror_in_view(&G.pRoom->pRcut[G.Cut_no],
                             G.Mirror_flg, &pEm->M.t)) {
        mirror_flag_hidden_parts(pEm);
        gDrawQueueFlags |= NODE_MIRROR;
        Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, &pEm->M.t);
        gDrawQueueFlags &= ~NODE_MIRROR;
    }
}

/* each part with PARTS_BE_OWN_VIEW gets PARTS_BE_NO_JOINT_DRAW when the current cut's camera does not see it in the
   mirror */
void mirror_flag_hidden_parts(ENEMY_WORK *pEm) {
    PARTS_W *p = pEm->pSin_parts_ptr;
    s32 n = pEm->Parts_num;
    s32 axis = G.Mirror_flg;
    RCUT *rec = &G.pRoom->pRcut[G.Cut_no];

    do {
        if (p->Be_flg & PARTS_BE_OWN_VIEW) {
            p->Be_flg &= ~PARTS_BE_NO_JOINT_DRAW;
            if (!Mirror_in_view(rec, axis, &p->Workm.t)) {
                p->Be_flg |= PARTS_BE_NO_JOINT_DRAW;
            }
        }
        p++;
    } while (--n != 0);
}

/* Sets the view for the mirror: the current cut's camera turned over in the mirror's plane (Mirror_flg,
   Mirror_pos). */
void Mirror_matrix_set(void) {
    MATRIX m; // never used
    MATRIX T_Wsmatrix;
    RCUT M_cut;

    Mirror_view(&G.pRoom->pRcut[G.Cut_no],
                         &M_cut, G.Mirror_flg, G.Mirror_pos);
    cam_set_mirror_view(M_cut.View_p, M_cut.View_r);
}

void Late_set(MODEL_WORK *pMw, u16 Late) {

}

/* Writes part's vertices into block->vtx_buf, blown outwards: each item copies its num_vertices vertices,
   three at a time, moved along the first one's cn (a normal) scaled by Bomb_tbl's value for
   part->Free.bomb.Cnt0. Without a buffer the part's buf_items are dropped. */
void part_push_vertices_along_normals(DrawBlock *block, PARTS_W *part) {
    PartMesh *mesh = part->block.mesh;
    MeshVtx *base = (MeshVtx *) block->vtx_buf;
    SubMesh *sub = mesh->buf_items;
    s32 cnt;
    u16 step;
    s32 k;

    if (base == NULL || sub == NULL) {
        if (sub != NULL) {
            mesh->buf_items = NULL;
        }
        return;
    }
    step = part->Free.bomb.Cnt0;
    cnt = mesh->num_items;
    k = (&Bomb_tbl[0][step & 0x7FFF])[(step >> 15) * 30];
    while (cnt-- != 0) {
        MeshVtx *s;
        s32 m;
        MeshVtx *d;

        s = sub->vertices;
        m = sub->num_vertices;
        d = &base[sub->first_vertex];
        while (m != 0) {
            s32 n[3];

            m -= 3;
            n[0] = (s->cn.s[0] * k) >> 6;
            n[1] = (s->cn.s[1] * k) >> 6;
            n[2] = (s->cn.s[2] * k) >> 6;
            ((s32 *)d)[1] = ((s32 *)s)[1];
            d->x = s->x + n[0];
            d->y = s->y + n[1];
            d->z = s->z + n[2];
            d->flag = s->flag;
            d++;
            s++;
            ((s32 *)d)[1] = ((s32 *)s)[1];
            d->x = s->x + n[0];
            d->y = s->y + n[1];
            d->z = s->z + n[2];
            d->flag = s->flag;
            s++;
            d++;
            ((s32 *)d)[1] = ((s32 *)s)[1];
            d->x = s->x + n[0];
            d->y = s->y + n[1];
            d->z = s->z + n[2];
            d->flag = s->flag;
            s++;
            d++;
        }
        sub++;
    }
}
