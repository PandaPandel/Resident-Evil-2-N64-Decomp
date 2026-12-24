#include "common.h"
#include "game.h"
#include "model.h"

s32 gSabunNoSharedVerts;

/* Writes a new position to every shared vertex: pos holds one x, y, z per group; shared_verts of the
   part's mesh is a count of groups, each group's vertex count, then each vertex's (sub, index). */
void sabun_set_shared_verts(PARTS_W *part, s16 *pos) {
    MeshVtx *vtx[10];
    PartMesh *mesh = part->block.mesh;
    u16 *hdr = (u16 *) mesh->shared_verts;
    u16 *list;
    u16 *groups;
    SubMesh *sub;
    s32 i;

    if (hdr != NULL) {
        list = hdr;
        groups = list;
        sub = mesh->items;
        for (i = 0; i < mesh->num_items; i++) {
            vtx[i] = sub->vertices;
            sub++;
        }
        for (; i < 10; i++) {
            vtx[i] = NULL;
        }
        i = *(s32 *) groups;
        groups += 2;
        list += i * 2 + 2;
        do {
            s32 x = *pos++;
            s32 y = *pos++;
            s32 z = *pos++;
            u16 n = *groups;

            groups += 2;
            while (n != 0) {
                MeshVtx *v;
                u16 g;
                u16 k;

                n--;
                g = *list++;
                k = *list++;
                v = &vtx[g][k];
                v->x = x;
                v->y = y;
                v->z = z;
            }
            i--;
        } while (i != 0);
    }
}

/* sabun_set_shared_verts with a blend: each group's position, weighted by w1, is added to the first
   vertex weighted by w0 (0x1000 is all of it), and the group's other vertices copy that result. */
void sabun_blend_shared_verts(PARTS_W *part, s16 *pos, s32 w0, s32 w1) {
    MeshVtx *vtx[10];
    PartMesh *mesh = part->block.mesh;
    u16 *hdr = (u16 *) mesh->shared_verts;
    u16 *list;
    u16 *groups;
    SubMesh *sub;
    s32 i;

    if (hdr != NULL) {
        list = hdr;
        groups = list;
        sub = mesh->items;
        for (i = 0; i < mesh->num_items; i++) {
            vtx[i] = sub->vertices;
            sub++;
        }
        for (; i < 10; i++) {
            vtx[i] = NULL;
        }
        i = *(s32 *) groups;
        groups += 2;
        list += i * 2 + 2;
        do {
            s32 x = *pos++ * w1;
            s32 y = *pos++ * w1;
            s32 z = *pos++ * w1;
            u16 n = *groups;
            MeshVtx *first;

            groups += 2;
            if (n != 0) {
                u16 g = *list++;
                u16 k = *list++;

                first = &vtx[g][k];
                first->x = (first->x * w0 + x) >> 12;
                first->y = (first->y * w0 + y) >> 12;
                first->z = (first->z * w0 + z) >> 12;
                n--;
            }
            while (n != 0) {
                MeshVtx *v;
                u16 g;
                u16 k;

                g = *list++;
                k = *list++;
                v = &vtx[g][k];
                v->x = first->x;
                v->y = first->y;
                v->z = first->z;
                n--;
            }
            i--;
        } while (i != 0);
    }
}

/* Keeps the SABUN pSa's address and gives each part the next record whose bit is set in the
   pSa's first word (else NULL), swapping every record's halfword pairs on the way. */
void Sa_dat_set(ENEMY_WORK *pEm, u8 *pSa) {
    u32 *pBit;
    u32 i;
    PARTS_W *pP_ptr;
    u32 j;

    pEm->pSa_dat = (s32) pSa;
    pBit = (u32 *) pSa;
    if (pSa != NULL && *pBit != 0) {
        i = 0;
        pSa += 0xC;
        pP_ptr = pEm->pSin_parts_ptr;
        j = pEm->block.model->num_parts.w;
        do {
            pP_ptr->pSa_dat_head = NULL;
            if (*pBit & (1 << i)) {
                PoseHeader *rec = (PoseHeader *) pSa;
                PoseKey *key = rec->keys;
                u32 k;
                s32 left;

                pP_ptr->pSa_dat_head = (PoseKey *) pSa;
                k = rec->num_keys;
                left = k;
                while (left-- != 0) {
                    u16 t = key->weight;

                    key->weight = key->frame;
                    key->frame = t;
                    key++;
                }
                pSa += k * 4 + 0xC;
            }
            pP_ptr++;
            i++;
        } while (--j != 0);
    }
}

/* A part's position in a frame of the SABUN data. */
typedef struct Vec3h {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} Vec3h;

/* The SABUN data's head. */
typedef struct SabunHead {
    /* 0x0 */ u32 part_mask;
    /* 0x4 */ s32 frames_ofs; /* the frames, from this head */
    /* 0x8 */ s32 frame_size; /* the bytes of one frame */
} SabunHead;

/* Sets the shared vertices and the listed parts to the pose, then blends in each weighted key. */
void Sa_parts_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR SA_sv0; // never used
    s32 j;
    s32 Data_byte1;
    s16 *S_dat_or;
    u8 *pKo;
    PoseHeader *pSa_dat_head;
    u32 Sabun_no = 1;
    SabunHead *pSa_dat;
    AnimHdr *anim;
    u8 P_no;
    u32 *link_ptr;
    u32 *ko_link_ptr;
    u32 Sabun_num;
    u32 Max_parts;
    PARTS_W *pO;
    Vec3h *S_dat2;
    s32 Data_byte;
    u32 i;
    u32 ofs;
    u8 *kodata;
    PARTS_W *pP;
    s16 *S_dat0;
    s32 k;

    if (pP_ptr->block.mesh->shared_verts == NULL) {
        if (gSabunNoSharedVerts == 0) {
            gSabunNoSharedVerts = Sabun_no;
        }
        return;
    }
    pSa_dat_head = (PoseHeader *) pP_ptr->pSa_dat_head;
    pSa_dat = (SabunHead *) pEm->pSa_dat;
    S_dat_or = S_dat0 = (s16 *) (pSa_dat_head->pos_offset + (s32) pSa_dat);
    sabun_set_shared_verts(pP_ptr, S_dat0);
    anim = (AnimHdr *) pEm->pKan_t_ptr;
    link_ptr = (u32 *) ((u8 *) anim + (anim->links_off & 0xFFFC));
    ko_link_ptr = link_ptr + pP_ptr->Parts_no;
    i = *ko_link_ptr;
    Sabun_num = (u16) pSa_dat_head->num_keys;
    Data_byte = pSa_dat_head->key_bytes >> 1;
    pKo = kodata = (u8 *) link_ptr + (i >> 16);
    Max_parts = anim->layout.h.num_parts;
    S_dat2 = (Vec3h *) (pSa_dat->frames_ofs + (s32) pSa_dat);
    pO = pEm->pSin_parts_ptr;
    P_no = pP_ptr->Parts_no;
    if (P_no < Max_parts) {
        i = j = i & 0xFFFF;
        while (i-- != 0) {
            k = *(u8 *) ((u32) kodata++ ^ 3);
            pP = &pO[k];
            pP->M.t.x = S_dat2[k].x;
            pP->M.t.y = S_dat2[k].y;
            pP->M.t.z = S_dat2[k].z;
        }
    }
    Data_byte1 = pSa_dat->frame_size;
    ofs = Sabun_no * Data_byte;
    do {
        PoseKey *key = (PoseKey *) (Sabun_no * 4 + (s32) pSa_dat_head) + 2;
        s32 P1 = key->weight;
        s32 P0 = 0x1000 - P1;
        u8 *S_dat3;

        if (P1 == 0) {
            ofs += Data_byte;
            Sabun_no++;
            continue;
        }
        S_dat0 = S_dat_or + ofs;
        sabun_blend_shared_verts(pP_ptr, S_dat0, P0, P1);
        if (P_no + 1 > Max_parts) {
            ofs += Data_byte;
            Sabun_no++;
            continue;
        }
        S_dat3 = (u8 *) S_dat2 + Data_byte1 * (s16) key->frame;
        kodata = pKo;
        i = j;
        while (i-- != 0) {
            u16 *v;
            u16 hx;
            u16 hy;
            u16 hz;
            s32 x;
            s32 y;
            s32 z;

            k = *(u8 *) ((u32) kodata++ ^ 3);
            pP = &pO[k];
            v = (u16 *) (S_dat3 + k * 6);
            hx = *v++;
            x = pP->M.t.x * P0 + (s16) hx * P1;
            hy = *v++;
            y = pP->M.t.y * P0 + (s16) hy * P1;
            hz = *v;
            pP->M.t.x = x >> 12;
            pP->M.t.y = y >> 12;
            z = pP->M.t.z * P0 + (s16) hz * P1;
            pP->M.t.z = z >> 12;
        }
        ofs += Data_byte;
        Sabun_no++;
    } while (--Sabun_num != 0);
}

/* Sets the parts' offsets from their parents to frame 0, then blends in each weighted key. */
void Sa_parts_offset_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr) {
    SVECTOR SA_sv0; // never used
    u32 Sabun_no = 1;
    SabunHead *pSa_dat = (SabunHead *) pEm->pSa_dat;
    AnimHdr *anim = (AnimHdr *) pEm->pKan_t_ptr;
    PARTS_W *pO = pEm->pSin_parts_ptr;
    u32 Max_parts = anim->layout.h.num_parts;
    Vec3h *S_dat2 = (Vec3h *) (pSa_dat->frames_ofs + (s32) pSa_dat);
    u32 idx = pP_ptr->Parts_no;
    PoseKey *pSa_dat_head = (PoseKey *) pP_ptr->pSa_dat_head;
    s32 i;
    u32 Sabun_num;
    s32 Data_byte1;

    if (idx + 1 < Max_parts) {
        s32 j = 1;
        PARTS_W *p = &pO[1];

        i = Max_parts - 1;
        while (i-- != 0) {
            p->M.t.x = S_dat2[j].x;
            p->M.t.y = S_dat2[j].y;
            p->M.t.z = S_dat2[j].z;
            p++;
            j++;
        }
    }
    Sabun_num = pSa_dat_head[2].frame;
    Data_byte1 = pSa_dat->frame_size;
    do {
        s32 P1;
        s32 P0;
        s32 at;
        PARTS_W *p;
        u16 *S_dat3;

        i = Max_parts - 1;
        at = 3;
        P1 = pSa_dat_head[Sabun_no + 2].weight;
        p = &pO[1];
        P0 = 0x1000 - P1;
        S_dat3 = (u16 *) ((u8 *) S_dat2 + Data_byte1 * (s16) pSa_dat_head[Sabun_no + 2].frame);
        while (i-- != 0) {
            u16 *v;
            u16 hx;
            u16 hy;
            u16 hz;
            s32 x;
            s32 y;
            s32 z;

            v = S_dat3 + at;
            hx = *v++;
            x = p->M.t.x * P0 + (s16) hx * P1;
            hy = *v++;
            y = p->M.t.y * P0 + (s16) hy * P1;
            hz = *v;
            at += 3;
            p->M.t.x = x >> 12;
            p->M.t.y = y >> 12;
            z = p->M.t.z * P0 + (s16) hz * P1;
            p->M.t.z = z >> 12;
            p++;
        }
        Sabun_no++;
    } while (--Sabun_num != 0);
}

/* Sets the shared vertices to the pose's positions, then blends in each weighted key. */
void sabun_apply_vert_pose(ENEMY_WORK *pEm, PARTS_W *part, ModelHeader *model, PoseHeader *pose) {
    SVECTOR SA_sv0; // never used
    s32 Sabun_no = 1;
    s32 Sabun_num;
    u32 Data_byte;
    u32 ofs;
    s16 *S_dat0 = (s16 *) (pose->pos_offset + pEm->pSa_dat);
    s16 *S_dat_or = S_dat0;

    sabun_set_shared_verts(part, S_dat0);
    Sabun_num = (u16) pose->num_keys;
    Data_byte = pose->key_bytes >> 1;
    ofs = Data_byte;
    do {
        s32 P1 = ((PoseKey *) pose)[Sabun_no + 2].weight;
        s32 P0 = 0x1000 - P1;

        if (P1 == 0) {
            ofs += Data_byte;
            Sabun_no++;
            continue;
        }
        S_dat0 = S_dat_or + ofs;
        sabun_blend_shared_verts(part, S_dat0, P0, P1);
        ofs += Data_byte;
        Sabun_no++;
    } while (--Sabun_num != 0);
}
