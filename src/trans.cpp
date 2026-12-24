#include "common.h"
#include "game.h"
#include "draw.h"
#include "effect.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "player.h"

u16 gEspBlendModes[][2] = {
    { 0, 0 },
    { 0, 2 },
    { 0, 0 },
    { 0, 2 },
    { 0, 1 },
    { 0, 2 },
    { 0, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 2 },
    { 0, 2 },
    { 0, 0 },
    { 0, 2 },
    { 0, 2 },
    { 0, 2 },
    { 0, 2 },
    { 0, 2 },
    { 0, 2 },
    { 0, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 2 },
    { 0, 0 },
    { 0, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 2 },
    { 0, 2 },
    { 0, 0 },
    { 0, 2 },
    { 0, 0 },
    { 0, 2 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

TRANS Trans;
TexImageHeader gEspTextures[64];

/* Draws the effects, except while the player is hidden (EM_BE_HIDDEN) and dead (SYS_PL_DEAD) with no close scene
   (SYS_CRITICAL_DEATH). */
void Prim_trans(void) {
    SVECTOR Svec; // never used

    if (!(G.Player.Be_flg & EM_BE_HIDDEN) || (G.System_flg & (SYS_CRITICAL_DEATH | SYS_PL_DEAD)) != SYS_PL_DEAD) {
        Eff_sprt_trans();
    }
}

/* Marks the effects' sprite buffer empty: its end is its start. */
void Trans_pointer_set(void) {
    Trans.pPoly_ft4_keep = Trans.Prim_poly_ft4[0];
}

u16 Esp_trans_main(POLY_FT4 *pP, ESP_WORK *pEff, u32 Def_size, u32 nSpr, s32 Projection, u32 *pOt, u32 H_clarity,
                   u32 pG_offset);
void Esp_trans_3d(ESP_WORK *pEff, u32 Def_size, u32 nSpr, s32 Projection, u32 *pOt, u32 H_clarity, u32 pG_offset);

/* Draws every effect sprite, last slot first: each through its own matrix (ESP_BE_3D) or the camera's, and once more
   through the mirror's when that is in view. One that no longer fits in the buffer is dropped.
   (a do-while for the label: 215 instructions differ) */
void Eff_sprt_trans(void) {
    MATRIX m;
    MATRIX workm;
    MATRIX workm2;
    Vec3i Vec;
    Global *pG = &G;
    MATRIX *cam = &GsWSMATRIX;
    MATRIX *mirror = &GsMWSMATRIX;
    POLY_FT4 *pP_limit;
    VCUT *pCcut;
    u32 *pOt; /* the PlayStation's ordering table: never set here */
    s32 Proj;
    u32 Flg;
    POLY_FT4 *pP;
    POLY_FT4 *next;
    ESP_WORK *pEff;
    SSEQUENCE *pAseq;
    u32 Be_flg;
    u32 nSpr;
    u32 D0;
    u32 D1;
    u32 D2;

    prim_reset_state_cache();
    pP = Trans.Prim_poly_ft4[0];
    pP_limit = Trans.Prim_poly_ft4[1];
    Proj = pG->pRoom->Cut[pG->Cut_no].ViewR >> 7;
    pEff = &gEffectSlots[0x60];
    pCcut = pG->Cccut;
    gte_set_rot_matrix((u16 (*)[3])cam);
    gte_set_trans_matrix(cam);
next_effect:
    pEff--;
    D0 = pEff->Pos[0];
    D1 = pEff->Pos[1];
    D2 = pEff->Pos[2];
    workm.t.x = D0;
    workm.t.y = D1;
    workm.t.z = D2;
    Be_flg = pEff->Be_flg;
    if (Be_flg != 0) {
        pAseq = &pEff->pAnmseq[pEff->Anm_cnt];
        nSpr = pAseq->nSpr;
        if ((Be_flg & (ESP_BE_DRAW | ESP_BE_ACTIVE)) == (ESP_BE_DRAW | ESP_BE_ACTIVE) &&
            Hit_ck_point4(&workm.t, pCcut) != 0 && nSpr != 0) {
            D0 = 0x2C;
            if (Be_flg & ESP_BE_SEMITRANS) {
                D0 = 0x2E;
            }
            D1 = pAseq->Twh;
            D2 = pAseq->pGp;
            if (Be_flg & ESP_BE_3D) {
                workm.t.x = pEff->Hot_x + pEff->Mov_x;
                workm.t.y = pEff->Hot_y + pEff->Mov_y;
                workm.t.z = pEff->Hot_z + pEff->Mov_z;
                RotMatrix((SVECTOR *)&pEff->Cdir_x, &workm);
                CompM((MATRIX *) pEff->m, &workm, &workm2);
                CompM(cam, &workm2, &m);
                gte_set_rot_matrix((u16 (*)[3])&m);
                gte_set_trans_matrix(&m);
                if (G.Status_flg & STATUS_MIRROR) {
                    if (&pP[nSpr] + nSpr >= pP_limit) {
                        pEff->Be_flg = 0;
                        goto end;
                    }
                    Esp_trans_3d(pEff, D1, nSpr, Proj, pOt, D0, D2);
                    Vec.x = pEff->Pos[0];
                    Vec.y = pEff->Pos[1];
                    Vec.z = pEff->Pos[2];
                    if (Mirror_in_view(&pG->pRoom->pRcut[G.Cut_no], pG->Mirror_flg, &Vec)) {
                        CompM(mirror, &workm2, &m);
                        gte_set_rot_matrix((u16 (*)[3])&m);
                        gte_set_trans_matrix(&m);
                        Esp_trans_3d(pEff, D1, nSpr, Proj, pOt, D0, D2);
                    }
                } else {
                    if (&pP[nSpr] >= pP_limit) {
                        pEff->Be_flg = 0;
                        goto end;
                    }
                    Esp_trans_3d(pEff, D1, nSpr, Proj, pOt, D0, D2);
                }
                Flg = 1;
            } else {
                if (Flg) {
                    gte_set_rot_matrix((u16 (*)[3])cam);
                    gte_set_trans_matrix(cam);
                    Flg = 0;
                }
                if (G.Status_flg & STATUS_MIRROR) {
                    next = pP + nSpr;
                    if (next + nSpr >= pP_limit) {
                        pEff->Be_flg = 0;
                        goto end;
                    }
                    if (Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2)) {
                        pP = next;
                    }
                    Vec.x = pEff->Pos[0];
                    Vec.y = pEff->Pos[1];
                    Vec.z = pEff->Pos[2];
                    if (Mirror_in_view(&pG->pRoom->pRcut[G.Cut_no], pG->Mirror_flg, &Vec)) {
                        gte_set_rot_matrix((u16 (*)[3])mirror);
                        gte_set_trans_matrix(mirror);
                        if (Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2)) {
                            pP += nSpr;
                        }
                        Flg = 1;
                    }
                } else {
                    next = &pP[nSpr];
                    if (next >= pP_limit) {
                        pEff->Be_flg = 0;
                        goto end;
                    }
                    if (Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2)) {
                        pP = next;
                    }
                }
            }
        }
    }
end:
    if (pEff != gEffectSlots) {
        goto next_effect;
    }
    Trans.pPoly_ft4_keep = pP;
    G.task2_gdl = prim_draw_rects_by_texture(G.task2_gdl, Trans.Prim_poly_ft4[0], pP);
}

/* esp build sprite quads (a do-while for the label: 157 instructions differ) */
u16 Esp_trans_main(POLY_FT4 *pP, ESP_WORK *pEff, u32 Def_size, u32 nSpr, s32 Projection, u32 *pOt, u32 H_clarity,
                   u32 pG_offset) {
    s32 D0;
    s32 D1;
    s32 Ysize;
    s32 Xsize;
    s32 Def_size_s;
    s32 Hot_x;
    s32 Hot_y;
    u32 Mag_x;
    u32 Mag_y;
    s32 kind = pEff->Id;
    SPRITEGp *pSpGp;
    u32 Clut;
    s32 D2;
    s32 n;
    s32 t;
    u16 tp;
    u8 c;
    u32 D3;

    gte_rot_trans_pers((SVECTOR *)pEff->Pos);
    D3 = pEff->Mag;
    D2 = Def_size * D3 * Projection;
    Def_size_s = Def_size << 8;
    D1 = nSpr;
    pSpGp = &pEff->pSprg[pG_offset];
    Clut = pEff->Clut >> 1;
    Clut -= 0x20;
    Clut &= 0x60;
    if (gte_get_depth_cue() < 0) {
        return 0;
    }
    gte_get_dist_to_view_point(&D0);
    if ((D0 >> 9) == 0) {
        return 0;
    }
    if ((u32)D0 > 0x7FFF) {
        D0 = 0x7FFF;
    }
    gte_store_sxy(&D1);
    n = D2 / (D0 * 16);
    Xsize = n * pEff->Transx;
    Mag_x = Xsize / Def_size;
    t = D1;
    Ysize = n * pEff->Transy;
    D1 = n;
    Hot_x = t & 0xFFFF0000;
    Hot_y = t << 16;
    Mag_y = Ysize / Def_size;
    if (Mag_x > 0x1FFFF) {
        Def_size--;
    }
    if (Mag_y > 0x1FFFF) {
        Def_size_s -= 0x100;
    }
    c = pEff->Type;
    if (kind == 3 || kind == 4) {
        if (c & 1) {
            tp = 2;
            if (c == 0x1D) {
                tp = 0x10;
            }
        } else {
            tp = 0x21;
            if (c != 0x12) {
                tp = 0x22;
                Clut = 0;
            }
        }
    } else if (kind == 2 && c == 0xD) {
        tp = 2;
    } else if (kind == 0x1A && c == 9) {
        tp = 0x10;
    } else {
        tp = gEspBlendModes[kind][1];
    }
next:
    pP->col.c.code = tp;
    D2 = pSpGp->Ofsx;
    D3 = pSpGp->Ofsy;
    D1 = Hot_x + D2 * Mag_x;
    D0 = Hot_y + D3 * Mag_y;
    D2 = D1 + Xsize;
    D2 &= 0xFFFF0000;
    D1 &= 0xFFFF0000;
    D3 = D0 + Ysize;
    D3 >>= 16;
    D0 = (u32)D0 >> 16;
    *(s32 *)&pP->x0 = D1 | D0;
    *(s32 *)&pP->x1 = D2 | D0;
    *(s32 *)&pP->x2 = D1 | D3;
    *(s32 *)&pP->x3 = D2 | D3;
    D1 = pSpGp->U << 24;
    D2 = D1 + (Def_size << 24);
    D0 = pSpGp->V << 16;
    pSpGp++;
    pP->tex = &gEspTextures[kind];
    D3 = D0 + (Def_size_s << 8);
    *(s32 *)&pP->u0 = D1 | D0 | Clut;
    *(s32 *)&pP->u1 = D1 | D3;
    *(s32 *)&pP->u2 = D2 | D0;
    *(s32 *)&pP->u3 = D2 | D3;
    pP->in_use = 1;
    pP->depth = gte_get_depth_cue();
    pP++;
    if (--nSpr != 0) {
        goto next;
    }
    return 1;
}

/* Draws an effect's sprite in the scene: nSpr cells of its pattern from pG_offset on, flat in the
   effect's own plane (z is 0), at its own scale. H_clarity is the colour word.
   (a do-while for the label: 99 instructions differ) */
void Esp_trans_3d(ESP_WORK *pEff, u32 Def_size, u32 nSpr, s32 Projection, u32 *pOt, u32 H_clarity, u32 pG_offset) {
    POLY_FT4 prim;
    POLY_FT4 *p = &prim;
    SVECTOR Svec[4];
    s32 Mag_x;
    s32 Mag_y;
    s32 Size_x;
    s32 Size_y;
    u16 tp;
    SPRITEGp *pSpGp;
    u32 Clut;
    s32 D1;
    s32 D0;
    s32 D3;
    s32 D2;
    u32 Otz;
    s32 kind;
    s32 n;

    Projection >>= 4;
    D1 = pEff->Mag * Projection;
    pSpGp = &pEff->pSprg[pG_offset];
    tp = gEspBlendModes[pEff->Id][1];
    Mag_x = (D1 * pEff->Transx) >> 12;
    Clut = pEff->Clut >> 1;
    Clut -= 0x20;
    Mag_y = (D1 * pEff->Transy) >> 12;
    Clut &= 0x60;
    Svec[0].z = 0;
    Svec[1].z = 0;
    Svec[2].z = 0;
    Svec[3].z = 0;
    Size_x = (Def_size * Mag_x) >> 12;
    Size_y = (Def_size * Mag_y) >> 12;
    Def_size--;
next:
    D0 = (pSpGp->Ofsx * Mag_x) >> 12;
    D2 = D0 + Size_x;
    n = pSpGp->Ofsy * Mag_y;
    D1 = n >> 12;
    Svec[0].x = D0;
    Svec[2].x = D0;
    Svec[1].x = D2;
    Svec[3].x = D2;
    D3 = D1 + Size_y;
    Svec[0].y = D1;
    Svec[1].y = D1;
    Svec[2].y = D3;
    Svec[3].y = D3;
    D0 = pSpGp->U << 24;
    D1 = pSpGp->V << 16;
    D2 = D0 + (Def_size << 24);
    D3 = D1 + (Def_size << 16);
    gte_rot_trans_pers(&Svec[0]);
    gte_store_sxy((s32 *)&p->x0);
    Otz = gte_get_depth_cue();
    if (gte_get_depth_cue() < 0) {
        return;
    }
    gte_rot_trans_pers_tri(&Svec[1], &Svec[2], &Svec[3]);
    if (Otz >> 9 == 0 || Otz > 0x7FFF) {
        return;
    }
    *(s32 *)&p->u0 = D0 | D1 | Clut;
    *(s32 *)&p->u1 = D2 | D1;
    *(s32 *)&p->u2 = D0 | D3;
    *(s32 *)&p->u3 = D2 | D3;
    p->col.w = H_clarity | ~0xFF;
    p->depth = Otz;
    gte_store_sxy3((s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3);
    kind = pEff->Id;
    p->in_use = 1;
    p->col.c.code = tp;
    p->tex = &gEspTextures[kind];
    G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, p, 0);
    pSpGp++;
    if (--nSpr != 0) {
        goto next;
    }
}

/* Frees the 0x300 sprites of the effects' buffer (in_use 0) and marks it empty. */
void Trans_work_init(void) {
    POLY_FT4 *p = Trans.Prim_poly_ft4[0];
    u32 D2;

    for (D2 = 0x300; D2 != 0; D2--) {
        p->in_use = 0;
        p++;
    }
    Trans_pointer_set();
}
