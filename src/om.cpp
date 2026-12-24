#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "collision.h"
#include "draw.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "player.h"
#include "room.h"
#include "sce.h"
#include "tm_rt.h"

/* A room object's only part. It stands at 0x1E8, where an ENEMY_WORK has anim. */
#define OB_PARTS(o) ((PARTS_W *) &(o)->anim)

RoomTexScroll gRoomTexScrolls[] = {
    { 12320, 0, { 0, 0, 0, 0 } },
    { 12320, 1, { 0, 0, 0, 0 } },
    { 12320, 2, { 0, 0, 0, 0 } },
    { 12352, 0, { 0, 0xC, 0, 1 } },
    { 12384, 3, { 0, 0, 0, 0 } },
    { 12384, 4, { 0, 0, 0, 0 } },
    { 12384, 5, { 0, 0, 0, 0 } },
    { 12448, 0, { 0, 0xC, 0, 1 } },
    { 12448, 1, { 0, 0xC, 0, 1 } },
    { 16384, 0, { 0, 0xC, 0, 1 } },
    { 16384, 1, { 0, 0xC, 0, 1 } },
    { 16416, 0, { 0, 0xC, 0, 1 } },
    { 16464, 1, { 0, 0xC, 0, 1 } },
    { 16464, 0, { 0, 0xC, 0, 3 } },
    { 16496, 0, { 0, 0xC, 0, 3 } },
    { 16512, 0, { 0, 0, 0, 0 } },
    { 16528, 0, { 0, 0, 0, 0 } },
    { 16528, 1, { 0, 0, 0, 0 } },
    { 16544, 0, { 0, 0, 0, 0 } },
    { 16576, 21, { 0, 0, 0, 0 } },
    { 16640, 0, { 0, 0, 0, 0 } },
    { 24736, 0, { 7, 0xE8, 0, 7 } },
    { 24736, 1, { 7, 0xE8, 0, 7 } },
    { 24736, 2, { 7, 0xE8, 0, 7 } },
    { 24736, 3, { 7, 0xE8, 0, 7 } },
    { 24864, 0, { 0, 0x96, 0, 3 } },
    { 24864, 1, { 0, 0x46, 0, 3 } },
    { 24864, 2, { 0, 0x3C, 0, 3 } },
    { 24864, 3, { 0, 0x78, 0, 3 } },
    { 24864, 4, { 0, 0x5A, 0, 3 } },
    { 24864, 5, { 0, 0xC8, 0, 3 } },
    { 24864, 6, { 0x20, 0, 0, 0 } },
    { 24864, 7, { 0x20, 0, 0, 0 } },
    { 24864, 8, { 0x20, 0, 0, 0 } },
    { 24864, 9, { 0x20, 0, 0, 0 } },
    { 24864, 10, { 0x20, 0, 0, 0 } },
    { -1, 0, { 0, 0, 0, 0 } },
};

u32 gRoom507TexAnimFrame;
s32 gRoomObj1DrawCount;
s32 gList5Count;
TexAnimList gTexAnims;

/* Sets up object Om_no's draw block and its part's from pTmd_adr, finds its gRoomTexScrolls entry for the room, and
   if it has one turns its vertex colours white. The table is read as s16s (as its struct: 8 instructions differ). */
void Om_init(u32 Om_no, DrawBlock *pTmd_adr) {
    ENEMY_WORK *pOm = &G.Ob_model[Om_no];
    SubMesh *s;
    MeshVtx *v;
    s16 *e;
    s16 key;
    s32 n;

    pOm->block.tex_files = pTmd_adr->tex_files;
    pOm->block.tex_handles = pTmd_adr->tex_handles;
    pOm->block.vtx_buf = pTmd_adr->vtx_buf;
    pOm->block.model = pTmd_adr->model;
    pOm->block.tex_cols = pTmd_adr->tex_cols;
    pOm->block.tex_rows = pTmd_adr->tex_rows;
    pOm->block.prim_color = pTmd_adr->prim_color;
    pOm->block.mesh = pTmd_adr->mesh;
    OB_PARTS(pOm)->block.tex_files = pTmd_adr->tex_files;
    OB_PARTS(pOm)->block.tex_handles = pTmd_adr->tex_handles;
    OB_PARTS(pOm)->block.vtx_buf = pTmd_adr->vtx_buf;
    OB_PARTS(pOm)->block.model = pTmd_adr->model;
    OB_PARTS(pOm)->block.tex_cols = pTmd_adr->tex_cols;
    OB_PARTS(pOm)->block.tex_rows = pTmd_adr->tex_rows;
    OB_PARTS(pOm)->block.prim_color = pTmd_adr->prim_color;
    OB_PARTS(pOm)->block.mesh = pTmd_adr->mesh;
    if (pOm->block.model != NULL) {
        OB_PARTS(pOm)->block.mesh = pOm->block.model->parts;
        G.pFree_work = obj_alloc_part_records(&pOm->block, G.pFree_work);
    } else {
        OB_PARTS(pOm)->block.mesh = NULL;
    }
    OB_PARTS(pOm)->block.tex_files = pTmd_adr->tex_files;
    OB_PARTS(pOm)->block.tex_handles = pTmd_adr->tex_handles;
    *(s32 *)&pOm->Routine_0 = 0; // all four routine bytes
    pOm->Poly_rgb = 0x808080;
    pOm->block.prim_color = -1;
    key = ((G.Stage_no + 1) << 12) + (G.Room_no << 4);
    pOm->Free.spl.tex_scroll = NULL;
    for (e = (s16 *)gRoomTexScrolls; *e != -1; e += 4) {
        if (*e == key && Om_no == e[1]) {
            pOm->Free.spl.tex_scroll = (u8 *) (e + 2);
            pOm->Id = 1;
            break;
        }
    }
    if (pOm->Id == 1) {
        s = pOm->block.model->parts->items = pOm->block.model->parts->buf_items;
        if (pOm->block.vtx_buf != 0) {
            memcpy(pOm->block.vtx_buf, s->vertices, s->num_vertices * 16);
        }
        n = s->num_vertices;
        v = s->vertices;
        while (n--) {
            v->cn.u[0] = 0xFF;
            v->cn.u[1] = 0xFF;
            v->cn.u[2] = 0xFF;
            v->cn.u[3] = 0xFF;
            v++;
        }
    }
}

/* Empty; Sce_col_chg_init calls it for each record with CC_CTR_COL_CHG. */
void Col_chg_init(u32 Col_wk_no, CC_PARTS_WORK *pCcp) {
}

/* Empty; Sce_col_chg_init calls it for each record with CC_CTR_TEX_CHG and without CC_CTR_COL_CHG. */
void Tex_chg_init(u32 Col_wk_no, CC_PARTS_WORK *pCcp) {
}

/* runs each gTexAnims record's handler (CC_CTR_COL_CHG: Col_chg, CC_CTR_TEX_CHG: Tex_chg, which is empty) on the
   record's slot of G.Cbuf_id */
void Tex_ctr(void) {
    u32 n = gTexAnims.count;
    u32 i;
    u32 D0;
    CC_PARTS_WORK *pCcp;

    if (n == 0) {
        return;
    }
    D0 = G.Cbuf_id;
    pCcp = gTexAnims.entries;
    i = 0;
    do {
        RECT *pRect = &pCcp->Cc_dr_rect[D0];

        if (pCcp->Cc_ctr & CC_CTR_COL_CHG) {
            Col_chg(pCcp, pRect, pCcp->Cc_ctr & ~CC_CTR_COL_CHG);
        } else if (pCcp->Cc_ctr & CC_CTR_TEX_CHG) {
            Tex_chg(pCcp, pRect, pCcp->Cc_ctr & ~CC_CTR_TEX_CHG);
        }
        pCcp++;
    } while (++i < n);
}

/* Steps a gTexAnims record's frame counter (Cc_num cels of Cc_wait frames each) and
   writes the cel's offset (cel * 16) to pRect. Ctr is the record's mode: CC_CTR_STILL shows cel Cc_num,
   CC_CTR_ONCE runs once, CC_CTR_LOOP loops, CC_CTR_FORTH runs once and switches to CC_CTR_BACK, which runs
   backwards and switches back to it. */
void Col_chg(CC_PARTS_WORK *pCcp, RECT *pRect, u32 Ctr) {
    switch (Ctr) {
        case CC_CTR_STILL:
            pRect->x = pCcp->Cc_num << 4;
            break;
        case CC_CTR_ONCE:
            pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
            if (pCcp->Cc_cnt != pCcp->Cc_num * pCcp->Cc_wait - 1) {
                pCcp->Cc_cnt++;
            }
            break;
        case CC_CTR_LOOP:
            pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
            pCcp->Cc_cnt++;
            if (pCcp->Cc_cnt == pCcp->Cc_num * pCcp->Cc_wait) {
                pCcp->Cc_cnt = 0;
            }
            break;
        case CC_CTR_FORTH:
            pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
            pCcp->Cc_cnt++;
            if (pCcp->Cc_cnt == pCcp->Cc_num * pCcp->Cc_wait) {
                pCcp->Cc_cnt -= pCcp->Cc_wait;
                pCcp->Cc_ctr = CC_CTR_BACK | CC_CTR_COL_CHG;
            }
            break;
        case CC_CTR_BACK:
            pCcp->Cc_cnt--;
            pRect->x = (pCcp->Cc_cnt / pCcp->Cc_wait) << 4;
            if (pCcp->Cc_cnt == 0) {
                pCcp->Cc_cnt += pCcp->Cc_wait;
                pCcp->Cc_ctr = CC_CTR_FORTH | CC_CTR_COL_CHG;
            }
            break;
    }
}

/* Empty; Tex_ctr calls it for each record with CC_CTR_TEX_CHG and without CC_CTR_COL_CHG. */
void Tex_chg(CC_PARTS_WORK *pCcp, RECT *pRect, u32 Ctr) {
}

void Om_move_box(ENEMY_WORK *pOm);
void Om_set_fall_dir(ENEMY_WORK *pOm);

/* Runs the object list against the actors and the player. When the player touches one object with
   EM_BE_PUSHABLE and is pushing it (Oma_ck_front), the object's Spd.b[0] counts up; from six it
   takes the player's push unless something stops it, else it goes back to where it was. */
void Om_move(void) {
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pOm;
    ENEMY_WORK *pHit_om;
    u32 Hit_cnt;
    s16 Bak_pos_x;
    s16 Bak_pos_z;
    Global *pG = &G;

    if (pG->Stop_flg & STOP_OBJECTS) {
        return;
    }
    Hit_cnt = 0;
    pHit_om = NULL;
    pG->Status_flg &= ~STATUS_PL_PUSHING;
    Tex_ctr();
    Om_Jump_ck((ENEMY_WORK *)&G.Player);
    for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++) {
        if (pOm->Be_flg & EM_BE_ACTIVE) {
            if (pOm->Id == 2) {
                Om_move_box(pOm);
            }
            Oma_set_ofs(pOm);
            pOm->nFloor = pOm->M.t.y / -1800;
            if (pG->Player.Routine_1 != 1 && pG->Player.Routine_1 != 0xA && pG->Player.Routine_1 != 2) {
                pOm->Spd.b[0] = 0;
            }
            for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
                if ((*ppEm)->Be_flg & EM_BE_ACTIVE) {
                    Oma_ck_oba(*ppEm, pOm, 0);
                }
            }
            if (pOm->Be_flg & EM_BE_GIVES_WAY) {
                Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 1);
            } else if (pOm != pG->Player.pOn_om) {
                if (Oma_ck_oba((ENEMY_WORK *)&G.Player, pOm, 2) != 0) {
                    Hit_cnt++;
                    if (pG->Player.nFloor == pOm->nFloor && Oma_ck_front((ENEMY_WORK *)&G.Player, pOm) != 0) {
                        pHit_om = pOm;
                    }
                }
            } else {
                Oma_pull((ENEMY_WORK *)&pG->Player, pOm);
            }
            if (pOm->Id == 2 && pOm->Routine_0 == 0 &&
                (Sca_ck_hit_om(pOm, SCA_ID_STOPS_OBJECTS, SCA_ID_NO_PUSH) & SCA_HIT_CLIMB_DOWN)) {
                Om_set_fall_dir(pOm);
                pOm->Routine_0 = 1;
            }
        }
        pOm->Water = 0;
    }
    if (Hit_cnt == 1 && pHit_om != NULL) {
        pOm = pHit_om;
        if (!(pOm->Be_flg & EM_BE_THROUGH_CHARACTERS)) {
            if (pOm->Be_flg & EM_BE_PUSHABLE) {
                Bak_pos_x = pOm->M.t.x;
                Bak_pos_z = pOm->M.t.z;
                if (++pOm->Spd.b[0] >= 6) {
                    Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 1);
                    if (Sca_ck_hit_om(pOm, SCA_ID_STOPS_OBJECTS, 0) & SCA_HIT_WALL) {
                        pOm->Spd.b[0] = 0;
                    } else {
                        ENEMY_WORK *pOm2;

                        Hit_cnt = 0;
                        for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
                            if ((*ppEm)->Be_flg & EM_BE_ACTIVE) {
                                Hit_cnt += Oma_ck_oba(*ppEm, pOm, 1);
                            }
                        }
                        for (pOm2 = pG->Ob_model; pOm2 != pG->pObj_work_end; pOm2++) {
                            if (pOm != pOm2 && (pOm2->Be_flg & EM_BE_ACTIVE)) {
                                Hit_cnt += Oma_ck_om(pOm2, pOm);
                            }
                        }
                        if (Hit_cnt != 0) {
                            pOm->Spd.b[0] = 0;
                        } else {
                            G.Status_flg |= STATUS_PL_PUSHING;
                            if (pOm->Spd.b[0] != 6) {
                                pOm->Spd.b[0] = 7;
                                goto moved;
                            }
                        }
                    }
                }
                pOm->M.t.x = Bak_pos_x;
                pOm->M.t.z = Bak_pos_z;
                Oma_set_ofs(pOm);
                Sca_ck_hit_om(pOm, SCA_ID_STOPS_OBJECTS, 0);
            }
        }
    }
moved:
    for (pOm = pG->Ob_model; pOm != pG->pObj_work_end; pOm++) {
        if (pOm->Be_flg & EM_BE_ACTIVE) {
            Oma_ck_oba((ENEMY_WORK *)&pG->Player, pOm, 0);
        }
        pOm->Sca_old_x = pOm->Atd[0].X;
        pOm->Sca_old_z = pOm->Atd[0].Z;
    }
    if (pG->Player.pOn_om == NULL) {
        pG->Player.Status_flg &= 0xF9FF;
    }
}

/* Draws the room's objects: their matrices and lights, the texture scroll of those with Id 1, then the draw
   calls. room 0x615C fades a palette of object 6, and room 0x5076 changes the texture rows of 3 to 5. */
void Om_trans(void) {
    MATRIX M;
    u32 n = G.pRoom->nOmodel;
    u32 i;
    s32 room = ((G.Stage_no + 1) << 12) | (G.Room_no << 4) | G.Cut_no;

    if (room == 0x5076) {
        gRoom507TexAnimFrame = gRoom507TexAnimFrame < 5 ? gRoom507TexAnimFrame + 1 : 0;
    }
    i = 0;
    while (i < n) {
        ENEMY_WORK *pOm = &G.Ob_model[i++];
        PARTS_W *pP_ptr;

        if (!(pOm->Be_flg & EM_BE_ACTIVE)) {
            continue;
        }
        if (pOm->Be_flg & EM_BE_HIDDEN) {
            continue;
        }
        if (room == 0x615C && gTexColourChangeFrame != 0 && i == 7) {
            u16 *dst;
            u16 *to;
            u16 *from;
            u32 t;
            u32 t2;
            s32 k;

            dst = (u16 *) *pOm->block.tex_files;
            dst += 8;
            to = dst + 8;
            from = dst + 0xF8;
            if (gTexColourChangeFrame == 1) {
                k = 8;
                while (k--) {
                    *from++ = *dst++;
                }
                dst -= 8;
                from -= 8;
            }
            t = gTexColourChangeFrame++ << 5;
            if (t > 0x1000) {
                t = 0x1000;
            }
            t2 = 0x1000 - t;
            k = 0;
            while (k < 8) {
                u16 a = *from++;
                u16 b = *to++;
                u8 r;
                u8 g;
                u8 bl;

                k++;
                r = ((a >> 11) * t2 + (b >> 11) * t) >> 12;
                g = (((a >> 6) & 0x1F) * t2 + ((b >> 6) & 0x1F) * t) >> 12;
                bl = (((a >> 1) & 0x1F) * t2 + ((b >> 1) & 0x1F) * t) >> 12;
                *dst++ = (r << 11) | (g << 6) | (bl << 1) | 1;
            }
        }
        RotMatrix(&pOm->Cdir, &pOm->M);
        CompM(pOm->pSuper, &pOm->M, &pOm->Workm);
        if (pOm->Id == 2) {
            pOm->Workm.t.y -= 900;
        }
        light_build_room_lights(&pOm->block.lights, &pOm->Workm.t);
        MulMatrix0(&LIGHTMATRIX, &pOm->Workm, &M);
        if (i == 2) {
            gRoomObj1DrawCount++;
        }
        if (pOm->Id == 1) {
            gDrawQueueFlags |= NODE_WRAP;
            if (pOm->block.model != NULL) {
                s16 *ofs = (s16 *) pOm->Free.spl.tex_scroll;
                s32 flags = ofs[1];
                s32 d = ofs[0];
                s32 draw;

                if ((flags & TEX_SCROLL_HIDE_REST) && i >= 2) {
                    pOm->Be_flg |= EM_BE_HIDDEN;
                    continue;
                }
                if (flags & TEX_SCROLL_BACK) {
                    d = -d;
                }
                if (pOm->Free.spl.tex_anim != NULL) {
                    s32 tc;
                    s16 *p0;
                    s32 cnt;

                    flags &= TEX_SCROLL_V;
                    tc = flags * 2 + 8;
                    p0 = (s16 *) (pOm->block.vtx_buf + tc);
                    cnt = pOm->block.model->parts->buf_items->num_vertices;

                    while (cnt != 0) {
                        s32 v0 = p0[0];
                        s32 v1 = p0[8];
                        s32 v2 = p0[16];

                        v0 += d;
                        v1 += d;
                        v2 += d;
                        if (v0 > 0x7FFF || v1 > 0x7FFF || v2 > 0x7FFF) {
                            v0 -= 0x4000;
                            v1 -= 0x4000;
                            v2 -= 0x4000;
                        } else if (v0 < -0x7FFF || v1 < -0x7FFF || v2 < -0x7FFF) {
                            v0 += 0x4000;
                            v1 += 0x4000;
                            v2 += 0x4000;
                        }
                        p0[0] = v0;
                        p0[8] = v1;
                        p0[16] = v2;
                        p0 += 24;
                        cnt -= 3;
                    }
                }
                draw = 0;
                if ((u32) (room - 0x40A0) >= 3
                    && ((room & 0xFFF0) == 0x4080 || room == 0x4052 || room == 0x4000 || room == 0x400A
                        || room == 0x4091 || room == 0x40AC
                        || Hit_ck_point4(&pOm->Workm.t, G.Cccut)
                        || (pOm->Be_flg & EM_BE_ALWAYS_DRAWN))) {
                    draw = 1;
                }
                if (draw) {
                    pP_ptr = OB_PARTS(pOm);
                    matrix_to_n64_mtx(&pOm->Workm, &pP_ptr->block.mtx);
                    pOm->anim.w |= PARTS_BE_BLAST;
                    draw_queue_part(pP_ptr, &pOm->block, 0);
                    pOm->anim.w &= ~PARTS_BE_BLAST;
                }
            }
            gDrawQueueFlags &= ~NODE_WRAP;
        } else if (pOm->block.model != NULL
                   && (Hit_ck_point4(&pOm->Workm.t, G.Cccut)
                       || (pOm->Be_flg & EM_BE_ALWAYS_DRAWN))) {
            pP_ptr = OB_PARTS(pOm);
            if (room == 0x5076 && i >= 4 && i < 7) {
                gDrawQueueFlags |= NODE_POINT_FILTER;
                part_select_block_tex_row(&pOm->block, pP_ptr,
                    (gRoom507TexAnimFrame & 1) ? 3 : gRoom507TexAnimFrame >> 1);
            }
            if (pOm->Attribute & EM_ATTR_OM_UNLIT) {
                gDrawQueueFlags |= NODE_UNLIT;
            }
            if (pP_ptr->Be_flg & PARTS_BE_BLAST) {
                part_push_vertices_along_normals(&pOm->block, pP_ptr);
                if (++pP_ptr->Free.bomb.Cnt0 == 0x1E) {
                    pOm->Be_flg = 0;
                }
            }
            matrix_to_n64_mtx(&pOm->Workm, &pP_ptr->block.mtx);
            draw_queue_part(pP_ptr, &pOm->block, 0);
            gDrawQueueFlags &= ~(NODE_UNLIT | NODE_POINT_FILTER);
        }
        pOm->Old_x = pOm->M.t.x;
        pOm->Old_y = pOm->M.t.y;
        pOm->Old_z = pOm->M.t.z;
        pOm->Old_x2 = pOm->Atd[0].X;
        pOm->Old_y2 = pOm->Atd[0].Y;
        pOm->Old_z2 = pOm->Atd[0].Z;
    }
}

s16 Om_fall_dir_x;
s16 Om_fall_dir_y; /* nothing uses y and dir */
s16 Om_fall_dir_z;
s16 Om_fall_dir;
s16 Om_fall_old_dir_x;
s16 Om_fall_old_dir_y;
s16 Om_fall_old_dir_z;

/* An Id 2 object pushed over an edge: slides on the way of Om_fall_dir_x and _z, tipping a quarter turn, falls from
   the 13th frame to the ground there and rocks once. In_water_flg only marks that it passed Water. */
void Om_move_box(ENEMY_WORK *pOm) {
    static s16 Pos_spd;
    static s16 Pos_spd_add;
    static s16 Dir_spd;
    static s16 Dir_spd_add;
    static s16 Fall_spd;
    static s16 Dir_sum;
    static s16 Ground;
    static SVECTOR Add_dir;
    static u8 In_water_flg;
    s16 h;
    Vec3i Water_pos;

    switch (pOm->Routine_0) {
    case 1:
        Dir_sum = 0;
        Pos_spd = Pos_spd_add = 13;
        Dir_spd = 0;
        Dir_spd_add = 8;
        Add_dir.x = 0;
        Add_dir.y = 0;
        Add_dir.z = 0;
        Fall_spd = 0;
        In_water_flg = 0;
        pOm->Routine_0 = 2;
        pOm->Routine_1 = 0;
        /* fallthrough */
    case 2:
        pOm->M.t.x += Pos_spd * Om_fall_dir_x;
        pOm->M.t.z += Pos_spd * Om_fall_dir_z;
        if (Dir_sum < 0x400) {
            Dir_sum += Dir_spd;
            if (Dir_sum > 0x400) {
                Dir_spd += 0x400 - Dir_sum;
            }
            Add_dir.x = Dir_spd * -Om_fall_dir_z;
            Add_dir.z = Dir_spd * Om_fall_dir_x;
        } else {
            Add_dir.z = 0;
            Add_dir.x = 0;
        }
        Dir_spd += Dir_spd_add;
        Pos_spd += Pos_spd_add;
        if (++pOm->Routine_1 >= 13) {
            pOm->M.t.y += Fall_spd;
            Pos_spd_add = 0;
            Fall_spd += 0xA0;
            if (pOm->Routine_1 == 13) {
                Ground = Sca_get_ground((Vec3i *)pOm->Atd, 0x1C2, SCA_ID_STOPS_OBJECTS, 0);
                pOm->Old_x = pOm->M.t.x;
                pOm->Old_z = pOm->M.t.z;
                pOm->nFloor = Ground / -1800;
            }
            if (In_water_flg == 0) {
                h = pOm->Water;
                if (h != 0 && h < pOm->M.t.y) {
                    In_water_flg = 1;
                    Water_pos.y = pOm->M.t.y;
                    Water_pos.x = pOm->M.t.x + 900;
                    Water_pos.z = pOm->M.t.z + 900;
                    Water_pos.z = pOm->M.t.z + 225;
                    Water_pos.z = pOm->M.t.z - 225;
                    Water_pos.z = pOm->M.t.z - 900;
                    Water_pos.x = pOm->M.t.x + 225;
                    Water_pos.z = pOm->M.t.z + 900;
                    Water_pos.z = pOm->M.t.z - 900;
                    Water_pos.x = pOm->M.t.x - 225;
                    Water_pos.z = pOm->M.t.z + 900;
                    Water_pos.z = pOm->M.t.z - 900;
                    Water_pos.x = pOm->M.t.x - 900;
                    Water_pos.z = pOm->M.t.z + 900;
                    Water_pos.z = pOm->M.t.z + 225;
                    Water_pos.z = pOm->M.t.z - 225;
                    Water_pos.z = pOm->M.t.z - 900;
                }
            }
            if (Ground < pOm->M.t.y) {
                pOm->M.t.y = Ground;
                pOm->Routine_0 = 3;
            }
        } else {
            pOm->M.t.y += Pos_spd / 3;
        }
        break;
    case 3:
        pOm->M.t.y -= 30;
        pOm->M.t.x += Om_fall_dir_x * 20;
        pOm->M.t.z += Om_fall_dir_z * 20;
        Add_dir.x = -(Om_fall_dir_z * 30);
        Add_dir.z = Om_fall_dir_x * 30;
        pOm->Routine_0++;
        break;
    case 4:
        pOm->M.t.y += 30;
        pOm->M.t.x += Om_fall_dir_x * 20;
        pOm->M.t.z += Om_fall_dir_z * 20;
        Add_dir.x = Om_fall_dir_z * 30;
        Add_dir.z = -(Om_fall_dir_x * 30);
        pOm->Routine_0 = 0;
        break;
    case 0:
        return;
    }
    Rot_add_matrix(&pOm->M.t, &pOm->Cdir, &pOm->M, &Add_dir);
}

/* Which axis (and which way, -1 or 1) the model falls along, away from the player, and its tilt. */
void Om_set_fall_dir(ENEMY_WORK *pOm) {
    s16 dx;
    s16 dz;

    dx = pOm->M.t.x - G.Player.M.t.x;
    dz = pOm->M.t.z - G.Player.M.t.z;
    if (abs_s32(dx) < 900) {
        Om_fall_dir_x = 0;
        Om_fall_dir_z = (dz >> 15) | 1;
    } else {
        Om_fall_dir_z = 0;
        Om_fall_dir_x = (dx >> 15) | 1;
    }
    Om_fall_old_dir_x = pOm->Cdir.x;
    Om_fall_old_dir_z = pOm->Cdir.z;
}

/* Places the object's one box at its position; facing sideways (Cdir.y 0x400) its x and z sides change places. */
void Oma_set_ofs(ENEMY_WORK *pOm) {
    if (pOm->Cdir.y & 0x400) {
        pOm->Atd[0].Atw_x = pOm->Atd[0].Ofs_z;
        pOm->Atd[0].Atw_z = pOm->Atd[0].Ofs_x;
        pOm->Atd[0].W = pOm->Atd[0].At_d;
        pOm->Atd[0].D = pOm->Atd[0].At_w;
    } else {
        pOm->Atd[0].Atw_x = pOm->Atd[0].Ofs_x;
        pOm->Atd[0].Atw_z = pOm->Atd[0].Ofs_z;
        pOm->Atd[0].W = pOm->Atd[0].At_w;
        pOm->Atd[0].D = pOm->Atd[0].At_d;
    }
    pOm->Atd[0].X = pOm->M.t.x + pOm->Atd[0].Atw_x;
    pOm->Atd[0].Y = pOm->M.t.y + pOm->Atd[0].Ofs_y;
    pOm->Atd[0].Z = pOm->M.t.z + pOm->Atd[0].Atw_z;
}

/* Sets up the part at the object's anim and, while the object has a vtx_buf, jitters the normal of the
   first vertex of every triangle in its mesh by -8..7 an axis (clamped to -0x80..0x80); without one the
   mesh's list is dropped. */
void Om_explosion_set(ENEMY_WORK *pOm) {
    PARTS_W *pP_ptr;
    SubMesh *s;
    s32 n;

    pOm->anim.w |= PARTS_BE_THROWN;
    pP_ptr = OB_PARTS(pOm);
    pP_ptr->Free.bomb.V0_x = pOm->Cdir.y + 0x800;
    pP_ptr->Free.bomb.V0_z = 0;
    pP_ptr->Free.bomb.G = 0;
    pP_ptr->Free.bomb.Gxz = 0;
    pP_ptr->Poly_rgb.w = 0x404040;
    pP_ptr->Free.bomb.Cnt0 = 0x8000;
    pP_ptr->Free.bomb.V0_y = -10;
    s = pP_ptr->block.mesh->buf_items;
    if (pOm->block.vtx_buf == 0 || s == NULL) {
        if (s != NULL) {
            pP_ptr->block.mesh->buf_items = NULL;
        }
    } else {
        n = pP_ptr->block.mesh->num_items;
        while (n--) {
            MeshVtx *t = s->vertices;
            s32 k = s->num_vertices;

            while (k != 0) {
                s32 v;

                gRandomSeed = gRandomSeed * 0x41C64E6D + 0x3039;
                v = t->cn.s[0] + ((gRandomSeed >> 16) & 0xF) - 8;
                if (v >= 0x80) {
                    v = 0x80;
                } else if (v < -0x80) {
                    v = -0x80;
                }
                t->cn.s[0] = v;
                gRandomSeed = gRandomSeed * 0x41C64E6D + 0x3039;
                v = t->cn.s[1] + ((gRandomSeed >> 16) & 0xF) - 8;
                if (v >= 0x80) {
                    v = 0x80;
                } else if (v < -0x80) {
                    v = -0x80;
                }
                t->cn.s[1] = v;
                gRandomSeed = gRandomSeed * 0x41C64E6D + 0x3039;
                v = t->cn.s[2] + ((gRandomSeed >> 16) & 0xF) - 8;
                if (v >= 0x80) {
                    v = 0x80;
                } else if (v < -0x80) {
                    v = -0x80;
                }
                t->cn.s[2] = v;
                t += 3;
                k -= 3;
            }
            s++;
        }
    }
}

void list5_clear(void) {
    gList5Count = 0;
}

s32 gList5Entries[4];

void list5_push(s32 entry) {
    if (gList5Count < 5) {
        gList5Entries[gList5Count++] = entry;
    }
}

void list5_walk_stub(void) {
    s32 i;

    for (i = 0; i < gList5Count; i++) {
    }
}

void room_obj_unused_stub(void) {
}
