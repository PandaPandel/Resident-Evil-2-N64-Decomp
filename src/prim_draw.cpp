#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gmath.h"
#include "main.h"
#include "player.h"
#include "sched.h"

static MATRIX gGteMatrix;
static SVECTOR gGteVertex; /* the last point transformed; gte_get_dist_to_view_point measures from it */
static s16 gGteDepthCue;
/* the last three points' screen x, y and depth; gte_store_sxy and gte_store_sxy3 pack x and y in a word */
static SVECTOR gGteScreen0;
static SVECTOR gGteScreen1;
static SVECTOR gGteScreen2;
static Mtx gPrimIdentityMtx;
static Mtx gPrimUnusedMtx; /* not read anywhere: 0x40 bytes, of this file or of one of the four linked after it */

Gfx gFrameSetupDl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_1PRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx gFrameSetupPerspDl[] = {
    gsDPPipeSync(),
    gsDPPipelineMode(G_PM_1PRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineMode(G_CC_SHADE, G_CC_SHADE),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx gBgSetupDl[] = {
    gsDPPipeSync(),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_NONE),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0x00, 0x00, 0x00, 0x01),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetCycleType(G_CYC_FILL),
    gsDPSetRenderMode(G_RM_OPA_SURF, G_RM_OPA_SURF2),
    gsSPEndDisplayList(),
    gsDPNoOp(),
};

u16 gIsPrimPipeSynced = 0;

s32 gPrimLastColor = -1;

s32 gPrimLastTexFormat = -1;

s32 gPrimLoadedTexKey = 0;

s32 gPrimLoadedPalette = 0;

s32 gPrimTextureMode = 0;

Vtx gPrimQuadVtx[] = {
    { { { 0, 0, 0 }, 0, { 0, 0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
    { { { 0, 0, 0 }, 0, { 0, 0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
    { { { 0, 0, 0 }, 0, { 0, 0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
    { { { 0, 0, 0 }, 0, { 0, 0 }, { 0xFF, 0xFF, 0xFF, 0xFF } } },
};

Gfx gPrimEmptyDl[] = {
    gsSPEndDisplayList(),
};

Gfx gPrimSetupDl[] = {
    gsSPClearGeometryMode(G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetDepthSource(G_ZS_PRIM),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx gPrimSetupShortDl[] = {
    gsSPSetGeometryMode(G_ZBUFFER),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetDepthSource(G_ZS_PRIM),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx gPrimPointSetupDl[] = {
    gsSPClearGeometryMode(G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetDepthSource(G_ZS_PRIM),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetCombineKey(G_CK_NONE),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

Gfx gPrimPointSetupShortDl[] = {
    gsSPSetGeometryMode(G_ZBUFFER),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPPipelineMode(G_PM_NPRIMITIVE),
    gsDPSetTextureLOD(G_TL_TILE),
    gsDPSetTextureLUT(G_TT_RGBA16),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetDepthSource(G_ZS_PRIM),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_POINT),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetColorDither(G_CD_DISABLE),
    gsSPEndDisplayList(),
};

s16 gPrimUnusedPassValue = 1;

Vec3i gPrimUnusedVecNegZ = { 0, 0, -1000 };

Vec3i gPrimUnusedVecPosZ = { 0, 0, 1000 };

s32 gPrimUnusedWord = 0;

Vtx gPrimUnusedQuadVtx[4] = {
    { { { -100, -100, 0 }, 0, { 8171, 943 }, { 0xBB, 0xCA, 0xA6, 0xFF } } },
    { { { -100, 100, 0 }, 0, { 6099, 476 }, { 0xA5, 0xAB, 0xF2, 0xFF } } },
    { { { 100, 100, 0 }, 0, { 6362, 2377 }, { 0x87, 0xE8, 0xEA, 0xFF } } },
    { { { 100, -100, 0 }, 0, { 1511, 943 }, { 0xBB, 0xCA, 0x5B, 0xFF } } },
};

void gte_set_rot_matrix(u16 (*m)[3]) {
    u16 *dst = (u16 *) gGteMatrix.m;
    s32 i = 2;

    do {
        u16 *d = dst;
        s32 j = 2;
        u16 *s = *m;

        do {
            *d++ = *s++;
        } while (--j != -1);
        dst += 3;
        m++;
    } while (--i != -1);
}

void gte_set_trans_matrix(MATRIX *mtx) {
    s32 *dst = (s32 *) &gGteMatrix.t;
    s32 i = 2;
    s32 *src = &mtx->t.x;

    do {
        *dst++ = *src++;
    } while (--i != -1);
}

void gte_rot_trans_pers(SVECTOR *vec) {
    MATRIX *m = &gGteMatrix;
    SVECTOR v;
    f32 z;
    f32 q;

    gGteVertex = *(SVECTOR *)vec;
    ApplyMatrixSV(m, &gGteVertex, &v);
    v.x += m->t.x;
    v.y += m->t.y;
    v.z += m->t.z;
    if (v.z == 0) {
        v.z++;
    }
    gGteScreen0.x = v.x * gProjDistX / v.z + 0xA0;
    gGteScreen0.y = v.y * gProjDistY / v.z + 0x78;
    gGteScreen0.z = v.z;
    z = -v.z;
    q = (z * gProjDepthScale + gProjDepthOffset) / -z;
    gGteDepthCue = (z < -250.0f) ? (q * 16352.0f + 16352.0f) : -1;
}

/* gte_rot_trans_pers's transform for three points, into gGteScreen2, gGteScreen1 and gGteScreen0. */
void gte_rot_trans_pers_tri(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2) {
    MATRIX *m = &gGteMatrix;
    SVECTOR v;
    s16 x;
    s16 y;

    gGteVertex = *(SVECTOR *)v2;
    ApplyMatrixSV(m, &gGteVertex, &v);
    v.x += m->t.x;
    v.y += m->t.y;
    v.z += m->t.z;
    if (v.z == 0) {
        v.z++;
    }
    x = v.x * gProjDistX / v.z;
    y = v.y * gProjDistY / v.z;
    gGteScreen2.z = v.z;
    gGteScreen2.x = x + 0xA0;
    gGteScreen2.y = y + 0x78;
    gGteVertex = *(SVECTOR *)v1;
    ApplyMatrixSV(m, &gGteVertex, &v);
    v.x += m->t.x;
    v.y += m->t.y;
    v.z += m->t.z;
    if (v.z == 0) {
        v.z++;
    }
    x = v.x * gProjDistX / v.z;
    y = v.y * gProjDistY / v.z;
    gGteScreen1.z = v.z;
    gGteScreen1.x = x + 0xA0;
    gGteScreen1.y = y + 0x78;
    gGteVertex = *(SVECTOR *)v0;
    ApplyMatrixSV(m, &gGteVertex, &v);
    v.x += m->t.x;
    v.y += m->t.y;
    v.z += m->t.z;
    if (v.z == 0) {
        v.z++;
    }
    x = v.x * gProjDistX / v.z;
    y = v.y * gProjDistY / v.z;
    gGteScreen0.z = v.z;
    gGteScreen0.x = x + 0xA0;
    gGteScreen0.y = y + 0x78;
}

void gte_get_screen_xyz(SVECTOR *out) {
    out->x = gGteScreen0.x;
    out->y = gGteScreen0.y;
    out->z = gGteScreen0.z;
}

/* *out = the distance from gGteVertex to gCamera.eye */
void gte_get_dist_to_view_point(s32 *out) {
    s32 dx = gGteVertex.x - gCamera.eye[0];
    s32 dy = gGteVertex.y - gCamera.eye[1];
    s32 dz = gGteVertex.z - gCamera.eye[2];

    *out = SquareRoot0(dx * dx + dy * dy + dz * dz);
}

void gte_store_sxy(s32 *sxy) {
    *sxy = (gGteScreen0.x << 0x10) | (u16) gGteScreen0.y;
}

void gte_store_sxyz(Vec3i *out) {
    out->x = gGteScreen0.x;
    out->y = gGteScreen0.y;
    out->z = gGteScreen0.z;
}

void gte_store_sxy3(s32 *sxy0, s32 *sxy1, s32 *sxy2) {
    *sxy0 = (gGteScreen0.x << 0x10) | (u16) gGteScreen0.y;
    *sxy1 = (gGteScreen1.x << 0x10) | (u16) gGteScreen1.y;
    *sxy2 = (gGteScreen2.x << 0x10) | (u16) gGteScreen2.y;
}

s16 gte_get_depth_cue(void) {
    return gGteDepthCue;
}

/* three points through gte_rot_trans_pers, each one's screen xy stored (the PlayStation's
   RotTransPers3); *p and the result are the last depth, gGteDepthCue */
s32 gte_rot_trans_pers3(void *v0, void *v1, void *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p) {
    gte_rot_trans_pers(v0);
    gte_store_sxy(sxy0);
    gte_rot_trans_pers(v1);
    gte_store_sxy(sxy1);
    gte_rot_trans_pers(v2);
    gte_store_sxy(sxy2);
    *p = gGteDepthCue;
    return gGteDepthCue;
}

/* gte_rot_trans_pers3 for four points (the PlayStation's RotTransPers4) */
s32 gte_rot_trans_pers4(void *v0, void *v1, void *v2, void *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2,
                         s32 *sxy3, s32 *p) {
    gte_rot_trans_pers(v0);
    gte_store_sxy(sxy0);
    gte_rot_trans_pers(v1);
    gte_store_sxy(sxy1);
    gte_rot_trans_pers(v2);
    gte_store_sxy(sxy2);
    gte_rot_trans_pers(v3);
    gte_store_sxy(sxy3);
    *p = gGteDepthCue;
    return gGteDepthCue;
}

void prim_reset_state_cache(void) {
    gPrimLastColor = -1;
    gPrimLoadedPalette = 0;
    gPrimLoadedTexKey = 0;
    gPrimTextureMode = -1;
}

Gfx *prim_draw_tex_rect(Gfx *gdl, POLY_FT4 *p);

/* Draws the quads p to end so that all those with the same texture address follow each other and its texels
   load once: first from the quads whose code is not PRIM_BLEND_SEMITRANS, then from those still in use. */
Gfx *prim_draw_rects_by_texture(Gfx *gdl, POLY_FT4 *p, POLY_FT4 *end) {
    POLY_FT4 *q = p;
    POLY_FT4 *start = p;
    u8 *addr;

    gPrimLastColor = -1;
    gPrimLoadedPalette = 0;
    gPrimLoadedTexKey = 0;
    for (; p != end; q = ++p) {
        if (p->tex != NULL && p->in_use != 0 && p->col.c.code != PRIM_BLEND_SEMITRANS) {
            addr = p->tex->texels + (p->u0 >> 1) + (p->tex->width >> 1) * p->v0;
            for (; q != end; q++) {
                if (q->tex != NULL && q->tex->texels + (q->u0 >> 1) + (q->tex->width >> 1) * q->v0 == addr) {
                    gdl = prim_draw_tex_rect(gdl, q);
                }
            }
        }
    }
    gPrimLastColor = -1;
    gPrimLoadedPalette = 0;
    gPrimLoadedTexKey = 0;
    for (q = p = start; p != end; q = ++p) {
        if (p->tex != NULL && p->in_use != 0) {
            addr = p->tex->texels + (p->u0 >> 1) + (p->tex->width >> 1) * p->v0;
            for (; q != end; q++) {
                if (q->tex != NULL && q->tex->texels + (q->u0 >> 1) + (q->tex->width >> 1) * q->v0 == addr) {
                    gdl = prim_draw_tex_rect(gdl, q);
                }
            }
        }
    }
    return gdl;
}

Gfx *prim_draw_sprt_list(Gfx *gdl, SPRT *p, SPRT *end) {
    gPrimLastColor = -1;
    gPrimLoadedPalette = 0;
    gPrimLoadedTexKey = 0;
    for (; p != end; p++) {
        gdl = prim_draw_sprt(gdl, p, 0, 0);
    }
    return gdl;
}

Gfx *prim_draw_sprt8_list(Gfx *gdl, SPRT_8 *p, SPRT_8 *end) {
    gPrimLastColor = -1;
    gPrimLoadedTexKey = 0;
    for (; p != end; p++) {
        gdl = prim_draw_sprt8(gdl, p);
    }
    return gdl;
}

Gfx *prim_draw_sprt8(Gfx *gdl, SPRT_8 *sprite) {
    SPRT sprt = *(SPRT *) sprite;

    sprt.h = 8;
    sprt.w = 8;
    return prim_draw_sprt(gdl, &sprt, 0, 0);
}

/* Draws the sprite p (w x h, or its own size when 0) as textured rectangles: the texels are loaded
   in bands that fit TMEM (2 KB of 8-bit, 4 KB of 4-bit colour-indexed texels) with their palette,
   and each band is drawn scaled from the 320x240 screen. A sprite starting left of the screen is
   clipped at x = 0 (or skipped whole). */
Gfx *prim_draw_sprt(Gfx *gdl, SPRT *p, u16 draw_w, u16 draw_h) {
    u16 x1;
    u16 x;
    u16 s;
    TexImageHeader *tex;
    u16 done = 0;
    u16 w;
    u16 h;
    u8 v;
    u8 u;
    u16 y;
    u16 ye;
    u16 tw;
    u16 rows;
    u16 step;
    f32 sx;
    f32 sy;
    u16 sum;

    w = draw_w;
    gIsPrimPipeSynced = 0;
    v = p->v;
    if (w == 0) {
        w = p->w;
    }
    h = draw_h;
    if (h == 0) {
        h = p->h;
    }
    if (w == 0 || h == 0) {
        return gdl;
    }
    x = p->x;
    y = p->y;
    if (draw_w != 0) {
        sx = (f32)draw_w / p->w;
    } else {
        sx = 1.0f;
    }
    if (draw_h != 0) {
        sy = (f32)draw_h / p->h;
    } else {
        sy = 1.0f;
    }
    tex = p->tex;
    if ((s16)x < 0) {
        if (w <= -(s16)x) {
            return gdl;
        }
        w += x;
        u = p->u - x;
        x = 0;
    } else {
        u = p->u;
    }
    if (tex->format.w == 1) {
        s = u & 7;
        tw = (s + w + 7) & ~7;
        u &= ~7;
        if (tw * h > 0x800) {
            rows = 0x800 / tw;
            step = rows / sy;
        } else {
            rows = step = h;
        }
    } else if (tex->format.w == 0 || (tex->format.w & 0xFF) == 0xFF) {
        s = u & 0xF;
        tw = (s + w + 0xF) & ~0xF;
        u &= ~0xF;
        if (tw * h > 0x1000) {
            rows = (0x1000 / tw) & ~0xF;
            step = rows / sy;
        } else {
            rows = step = h;
        }
    }
    x1 = x + p->w;
    if (gPrimLastColor == -1 || gPrimTextureMode != 1) {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        gSPDisplayList(gdl++, gPrimSetupDl);
        gSPTexture(gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gPrimTextureMode = 1;
    } else {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        gSPDisplayList(gdl++, gPrimSetupShortDl);
    }
    if (gPrimLastColor != p->col.w || gPrimLastTexFormat != tex->format.w) {
        switch (p->col.c.code) {
            case PRIM_BLEND_OPAQUE:
                gDPSetRenderMode(gdl++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, p->col.c.r * 2 - 1, p->col.c.g * 2 - 1, p->col.c.b * 2 - 1, 0);
                gDPSetCombineMode(gdl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
                break;
            case PRIM_BLEND_NONE:
                gDPSetRenderMode(gdl++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, p->col.c.r * 2 - 1, p->col.c.g * 2 - 1, p->col.c.b * 2 - 1, 0);
                gDPSetCombineMode(gdl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
                break;
            case PRIM_BLEND_DARK:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, 0x3E, 0x3E, 0x3E, 0x5C);
                gDPSetCombineLERP(gdl++, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, TEXEL0, PRIMITIVE,
                                  0, TEXEL0, 0, PRIMITIVE, 0);
                break;
            case PRIM_BLEND_SEMITRANS:
            default:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                sum = p->col.c.r + (p->col.c.r >> 1);
                gDPSetPrimColor(gdl++, 0, 0, 0xBC, 0xBC, 0xBC, (sum < 0xFF ? sum : 0xFF));
                gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0,
                                  PRIMITIVE, 0);
                break;
        }
        gPrimLastColor = p->col.w;
        gPrimLastTexFormat = tex->format.w;
    }
    while (done < h) {
        u8 *addr;
        u16 x0;
        u16 xr;
        u16 y0;
        u16 yb;

        if (done + rows < h) {
            done += rows;
        } else {
            rows = h - done;
            step = rows / sy;
            done += rows;
        }
        ye = y + step;
        if (tex->format.w == 1) {
            addr = tex->texels + u + tex->width * v;
            if (gPrimLoadedTexKey != ((s32)addr | (tw << 16))) {
                gDPLoadTextureTile(gdl++, addr, G_IM_FMT_CI, G_IM_SIZ_8b, tex->width, 0, 0, 0, tw - 1, rows - 1, 0,
                                   G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            }
            if (gPrimLoadedPalette != (s32)(tex->palettes + p->clut)) {
                gDPLoadTLUT_pal256(gdl++, tex->palettes + p->clut);
                gPrimLoadedPalette = (s32)(tex->palettes + p->clut);
            }
        } else if (tex->format.w == 0) {
            addr = tex->texels + (u >> 1) + (tex->width >> 1) * v;
            if (gPrimLoadedTexKey != ((s32)addr | (tw << 16))) {
                gDPLoadTextureTile_4b(gdl++, addr, G_IM_FMT_CI, tex->width, 0, 0, 0, tw - 1, rows - 1, 15,
                                      G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            }
            if (gPrimLoadedPalette != (s32)(tex->palettes + p->clut)) {
                gDPLoadTLUT_pal16(gdl++, 15, tex->palettes + p->clut);
                gPrimLoadedPalette = (s32)(tex->palettes + p->clut);
            }
        }
        x0 = x * gScreenScaleX;
        xr = x1 * gScreenScaleX;
        y0 = y * gScreenScaleY;
        yb = ye * gScreenScaleY;
        if (p->w != 0 && p->h != 0 && y0 != yb) {
            gSPTextureRectangle(gdl++, x0 << 2, y0 << 2, xr << 2, yb << 2, G_TX_RENDERTILE, s << 5, 0,
                                sx * 1024.0 / gScreenScaleX, (f32)rows / (yb - y0) * 1024.0);
        }
        v += rows;
        y += step;
    }
    return gdl;
}

/* The blender word for a colour-on-coverage translucent surface: no name in gbi.h. */
#define RM_XLU_CLK(clk) \
    Z_CMP | IM_RD | CVG_DST_CLAMP | CLR_ON_CVG | FORCE_BL | ZMODE_XLU | \
    GBL_c##clk(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)

/* Draws the sprite p between its two corners, scaled from the 320x240 screen, the texels loaded in one
   or two bands. */
Gfx *prim_draw_tex_rect(Gfx *gdl, POLY_FT4 *p) {
    TexImageHeader *tex;
    u16 bands;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    u16 s;
    u16 t;
    u16 w;
    u16 tw;
    u16 th;
    u16 h;
    f32 scale;
    s32 sub;
    s32 size;
    u8 kind;
    u8 *addr;

    if ((u32)gdl > (u32)&G.task2_dl[6300]) {
        return gdl;
    }
    tex = p->tex;
    gIsPrimPipeSynced = 0;
    p->in_use = 0;
    bands = 1;
    if (p->x0 > p->x3) {
        right = p->x0;
        left = p->x3;
    } else {
        left = p->x0;
        right = p->x3;
    }
    if (p->y0 > p->y3) {
        bottom = p->y0;
        top = p->y3;
    } else {
        top = p->y0;
        bottom = p->y3;
    }
    if (right < 0 || bottom < 0 || left >= 320 || top >= 240) {
        return gdl;
    }
    s = p->u0;
    t = p->v0;
    tw = p->u3 - s;
    left = left * gScreenScaleX;
    right = right * gScreenScaleX;
    th = p->v3 - t;
    top = top * gScreenScaleY;
    bottom = bottom * gScreenScaleY;
    w = right - left;
    h = bottom - top;
    scale = (f32)tw / (f32)w;
    if (left < 0) {
        s32 d = left * scale;

        if (-(s16)d >= tw) {
            return gdl;
        }
        s -= d;
        left = 0;
    }
    if (top < 0) {
        s32 d = -(s32)(top * scale);

        if ((s16)d >= th) {
            return gdl;
        }
        t += d;
        top = 0;
    }
    sub = s & 0xF;
    size = tw;
    size = (size + sub + 0xF) & 0xFFF0;
    s &= 0xFFF0;
    if (size * th > 0x1000) {
        th >>= 1;
        h >>= 1;
        bottom = top + h;
        bands = 2;
    }
    if (gPrimLastColor == -1 || gPrimTextureMode != 1) {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        gSPDisplayList(gdl++, gPrimSetupDl);
        gSPTexture(gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gPrimTextureMode = 1;
    } else {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        gSPDisplayList(gdl++, gPrimSetupShortDl);
    }
    if (gPrimLastColor != p->col.w || gPrimLastTexFormat != tex->format.w) {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        kind = p->col.c.code;
        switch (kind & PRIM_BLEND_MASK) {
            case PRIM_BLEND_NONE:
                if ((tex->format.w == 0 || (kind & PRIM_PALETTE)) && !(kind & PRIM_INTENSITY)) {
                    gDPSetRenderMode(gdl++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
                    gDPSetCombineMode(gdl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                } else {
                    u8 *pal;
                    u16 c;
                    u32 alpha;

                    gDPSetRenderMode(gdl++, RM_XLU_CLK(1), RM_XLU_CLK(2));
                    pal = tex->palettes + p->clut;
                    c = ((u16 *)pal)[tex->format.b[0]];
                    alpha = tex->format.b[1];
                    p->col.c.r = (c & 0xF800) >> 8;
                    p->col.c.g = (c & 0x7C0) >> 3;
                    p->col.c.b = (c & 0x3E) << 2;
                    gDPSetPrimColor(gdl++, 0, 0, p->col.c.r, p->col.c.g, p->col.c.b, alpha);
                    gDPSetCombineMode(gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                }
                break;
            case PRIM_BLEND_DARK:
                if ((tex->format.w == 0 || (kind & PRIM_PALETTE)) && !(kind & PRIM_INTENSITY)) {
                    gDPSetRenderMode(gdl++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
                    gDPSetPrimColor(gdl++, 0, 0, 0x3E, 0x3E, 0x3E, 0x5C);
                    gDPSetCombineLERP(gdl++, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, TEXEL0, PRIMITIVE,
                                      0, TEXEL0, 0, PRIMITIVE, 0);
                } else {
                    gDPSetRenderMode(gdl++, RM_XLU_CLK(1), RM_XLU_CLK(2));
                    p->col.c.b = 0;
                    p->col.c.g = 0;
                    p->col.c.r = 0;
                    gDPSetPrimColor(gdl++, 0, 0, p->col.c.r, p->col.c.g, p->col.c.b, 0x9E);
                    gDPSetCombineMode(gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                }
                break;
            case PRIM_BLEND_SEMITRANS:
            default:
                gDPSetRenderMode(gdl++, RM_XLU_CLK(1), RM_XLU_CLK(2));
                if ((tex->format.w == 0 || (p->col.c.code & PRIM_PALETTE)) && !(p->col.c.code & PRIM_INTENSITY)) {
                    gDPSetPrimColor(gdl++, 0, 0, 0x80, 0x80, 0x80, 0x58);
                    gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0,
                                      PRIMITIVE, 0);
                } else {
                    u8 *pal;
                    u16 c;
                    u32 alpha;

                    pal = tex->palettes + p->clut;
                    c = ((u16 *)pal)[tex->format.b[0]];
                    alpha = tex->format.b[1];
                    p->col.c.r = (c & 0xF800) >> 8;
                    p->col.c.g = (c & 0x7C0) >> 3;
                    p->col.c.b = (c & 0x3E) << 2;
                    gDPSetPrimColor(gdl++, 0, 0, p->col.c.r, p->col.c.g, p->col.c.b, alpha);
                    gDPSetCombineMode(gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                }
                break;
        }
        gPrimLastColor = p->col.w;
        gPrimLastTexFormat = tex->format.w;
    }
    if ((tex->format.w == 0 || (p->col.c.code & PRIM_PALETTE)) && !(p->col.c.code & PRIM_INTENSITY)) {
        addr = tex->palettes + p->clut;
        if (gPrimLoadedPalette != (s32)addr) {
            gPrimLoadedPalette = (s32)addr;
            gDPLoadTLUT_pal16(gdl++, 0, addr);
        }
    } else {
        gPrimLoadedPalette = -1;
        gDPSetTextureLUT(gdl++, G_TT_NONE);
    }
    for (;;) {
        u8 *image;

        if (bands == 0) {
            break;
        }
        if ((u32)gdl > (u32)&G.task2_dl[6300]) {
            return gdl;
        }
        image = tex->texels + (s >> 1) + (tex->width >> 1) * t;
        if (tex->format.w == 0 && !(p->col.c.code & PRIM_INTENSITY)) {
            gDPLoadTextureTile_4b(gdl++, image, G_IM_FMT_CI, tex->width, 0, 0, 0, size - 1, th - 1, 0, G_TX_CLAMP,
                                  G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        } else {
            gDPLoadTextureTile_4b(gdl++, image, G_IM_FMT_I, tex->width, 0, 0, 0, size - 1, th - 1, 0, G_TX_CLAMP,
                                  G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        gPrimLoadedTexKey = (s32)image;
        if (w != 0 && h != 0) {
            gDPSetPrimDepth(gdl++, p->depth, 1);
            gSPTextureRectangle(gdl++, left << 2, top << 2, right << 2, bottom << 2, G_TX_RENDERTILE, sub << 5, 0,
                                (s32)(tw * 1024.0 / w), (s32)(th * 1024.0 / h));
        }
        bands--;
        top += h;
        bottom += h;
        t += th;
    }
    return gdl;
}

/* The blender words of a z-buffered translucent surface with z update: no name in gbi.h. */
#define RM_ZB_XLU_UPD_CLK(clk) \
    Z_CMP | Z_UPD | IM_RD | CVG_DST_FULL | FORCE_BL | ZMODE_XLU | \
    GBL_c##clk(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA)

/* Draws the textured quad p through the four-vertex list gPrimQuadVtx, scaled from the 320x240 screen,
   the texels loaded in bands. flag asks for point sampling, and for z update on a translucent quad. */
Gfx *prim_draw_poly_ft4(Gfx *gdl, POLY_FT4 *p, u8 flag) {
    TexImageHeader *tex;
    s16 x0;
    s16 x1;
    s16 x2;
    s16 x3;
    s16 y0;
    s16 y1;
    s16 y2;
    s16 y3;
    s16 u;
    s32 u1;
    s16 v;
    s32 v1;
    s16 du;
    s16 dv;
    s16 d;
    s16 rows;
    s16 done;
    u16 sub;
    u16 tw;
    u16 sx0;
    u16 sx1;
    u16 sx2;
    u16 sx3;
    u16 sy0;
    u16 sy1;
    u16 sy2;
    u16 sy3;
    u16 prev;
    u16 next;
    s32 lim;
    u16 sub2;
    f32 scale;

    if ((u32)gdl > (u32)&G.task2_dl[6300]) {
        return gdl;
    }
    gIsPrimPipeSynced = 0;
    y0 = p->y0;
    x0 = p->x0;
    x1 = p->x1;
    x2 = p->x2;
    x3 = p->x3;
    y1 = p->y1;
    y2 = p->y2;
    y3 = p->y3;
    if (x0 >= 320 && x1 >= 320 && x2 >= 320 && x3 >= 320) {
        return gdl;
    }
    if (y0 >= 240 && y1 >= 240 && y2 >= 240 && y3 >= 240) {
        return gdl;
    }
    if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0) {
        return gdl;
    }
    if (y0 < 0 && y1 < 0 && y2 < 0 && y3 < 0) {
        return gdl;
    }
    u = p->u0;
    u1 = p->u3;
    v = p->v0;
    v1 = p->v3;
    tex = p->tex;
    du = u < u1 ? u1 - u : u - u1;
    if (du == 0) {
        return gdl;
    }
    dv = v < v1 ? v1 - v : v - v1;
    if (dv == 0) {
        return gdl;
    }
    {
        s16 e = x3 > x0 ? x3 - x0 : x0 - x3;

        if (e == 0) {
            x0 = x3 + 1;
        }
    }
    d = y3 > y0 ? y3 - y0 : y0 - y3;
    if (d == 0) {
        d = 1;
        y0 = y3 + 1;
    }
    scale = gScreenScaleY * d / dv;
    if (tex->format.w == 1) {
        u16 low = u & 7;

        sub = low;
        u &= ~7;
        tw = (du + (low + 0xF)) & ~7;
        if (tw * dv > 0x800) {
            rows = 0x800 / tw;
        } else {
            rows = dv;
        }
    } else if (tex->format.w == 0 || (tex->format.w & 0xFF) == 0xFF) {
        u16 low = u & 0xF;

        sub = low;
        u &= ~0xF;
        tw = (du + (low + 0xF)) & ~0xF;
        if (tw * dv > 0x1000) {
            rows = 0x1000 / tw;
        } else {
            rows = dv;
        }
    }
    sy0 = y0 * gScreenScaleY;
    sy1 = y1 * gScreenScaleY;
    sy2 = y2 * gScreenScaleY;
    sy3 = y3 * gScreenScaleY;
    sx0 = x0 * gScreenScaleX;
    sx1 = x1 * gScreenScaleX;
    sx2 = x2 * gScreenScaleX;
    sx3 = x3 * gScreenScaleX;
    done = 0;
    prev = 0;
    next = rows;
    if (gIsPrimPipeSynced == 0) {
        gDPPipeSync(gdl++);
        gIsPrimPipeSynced = 1;
    }
    if (gPrimLastColor == -1 || gPrimTextureMode != 1) {
        if (flag) {
            gSPDisplayList(gdl++, gPrimPointSetupDl);
        } else {
            gSPDisplayList(gdl++, gPrimSetupDl);
        }
        gSPTexture(gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gPrimTextureMode = 1;
    } else {
        if (flag) {
            gSPDisplayList(gdl++, gPrimPointSetupShortDl);
        } else {
            gSPDisplayList(gdl++, gPrimSetupShortDl);
        }
    }
    if (gPrimLastColor != p->col.w || gPrimLastTexFormat != tex->format.w) {
        gDPPipeSync(gdl++);
        switch (p->col.c.code) {
            case PRIM_BLEND_NONE:
                if (p->depth != 0) {
                    if (flag) {
                        gDPSetRenderMode(gdl++, RM_ZB_XLU_UPD_CLK(1), RM_ZB_XLU_UPD_CLK(2));
                    } else {
                        gDPSetRenderMode(gdl++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
                    }
                } else {
                    gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                }
                gDPSetPrimColor(gdl++, 0, 0, p->col.c.r * 2 - 1, p->col.c.g * 2 - 1, p->col.c.b * 2 - 1, 0);
                gDPSetCombineMode(gdl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
                break;
            case PRIM_BLEND_DARK:
                if (p->depth != 0) {
                    gDPSetRenderMode(gdl++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
                } else {
                    gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                }
                gDPSetPrimColor(gdl++, 0, 0, 0xFF, 0xFF, 0xFF, 0x5C);
                gDPSetCombineLERP(gdl++, 1, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 1, TEXEL0, PRIMITIVE, 0,
                                  TEXEL0, 0, PRIMITIVE, 0);
                break;
            case PRIM_BLEND_ALPHA:
                if (p->depth != 0) {
                    gDPSetRenderMode(gdl++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
                } else {
                    gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                }
                gDPSetPrimColor(gdl++, 0, 0, 0, 0, 0, p->col.c.b);
                gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0,
                                  PRIMITIVE, 0);
                break;
            case PRIM_BLEND_SEMITRANS:
            default:
                if (flag) {
                    gDPSetRenderMode(gdl++, RM_ZB_XLU_UPD_CLK(1), RM_ZB_XLU_UPD_CLK(2));
                } else {
                    gDPSetRenderMode(gdl++, RM_XLU_CLK(1), RM_XLU_CLK(2));
                }
                if ((tex->format.w & 0xFF) == 0xFF) {
                    u32 word = tex->format.w;
                    u32 alpha;
                    u16 c;
                    u8 *pal;

                    pal = tex->palettes + p->clut;
                    c = ((u16 *)pal)[word >> 24];
                    alpha = (word >> 16);
                    p->col.c.r = ((c & 0xF800) >> 8) + 1;
                    p->col.c.g = ((c & 0x7C0) >> 3) + 1;
                    p->col.c.b = ((c & 0x3E) << 2) + 1;
                    gDPSetPrimColor(gdl++, 0, 0, p->col.c.r, p->col.c.g, p->col.c.b, alpha);
                } else {
                    gDPSetPrimColor(gdl++, 0, 0, p->col.c.r * 2 - 1, p->col.c.g * 2 - 1, p->col.c.b * 2 - 1, 0x8A);
                }
                gDPSetCombineMode(gdl++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
                break;
        }
        gPrimLastColor = p->col.w;
        gPrimLastTexFormat = tex->format.w;
    }
    lim = dv;
    for (;;) {
        u16 yd;
        u16 ya;
        u16 yb;
        u16 yc;
        u8 *addr;

        if (done >= lim) {
            break;
        }
        if ((u32)gdl > (u32)&G.task2_dl[6300]) {
            return gdl;
        }
        if (prev != 0) {
            ya = yb = sy0 + (u16)(prev * scale);
        } else {
            ya = sy0;
            yb = sy1;
        }
        if (done + rows < lim) {
            done += rows;
            yc = yd = sy0 + (u16)(next * scale);
        } else {
            rows = dv - done;
            yc = sy2;
            yd = sy3;
            done += rows;
        }
        if (tex->format.w == 1) {
            addr = tex->texels + u + tex->width * v;
            sub2 = (sub + (s32)addr) & 7;
            addr = (u8 *)((s32)addr & ~7);
            if (gPrimLoadedTexKey != ((s32)addr | (tw << 16))) {
                gDPLoadTextureTile(gdl++, addr, G_IM_FMT_CI, G_IM_SIZ_8b, tex->width, 0, 0, 0, tw - 1, rows - 1, 0,
                                   G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gPrimLoadedTexKey = (s32)addr | (tw << 16);
            }
            if (gPrimLoadedPalette != (s32)(tex->palettes + p->clut)) {
                gDPLoadTLUT_pal256(gdl++, tex->palettes + p->clut);
                gPrimLoadedPalette = (s32)(tex->palettes + p->clut);
            }
        } else if (tex->format.w == 0) {
            u32 half = tex->width >> 1;

            addr = tex->texels + (u >> 1) + half * v;
            sub2 = (((s32)addr & 7) << 1) + sub;
            addr = (u8 *)((s32)addr & ~7);
            if (gPrimLoadedTexKey != ((s32)addr | (tw << 16))) {
                gDPLoadTextureTile_4b(gdl++, addr, G_IM_FMT_CI, tex->width, 0, 0, 0, tw - 1, rows - 1, 15, G_TX_CLAMP,
                                      G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gPrimLoadedTexKey = (s32)addr | (tw << 16);
            }
            if (gPrimLoadedPalette != (s32)(tex->palettes + p->clut)) {
                gDPLoadTLUT_pal16(gdl++, 15, tex->palettes + p->clut);
                gPrimLoadedPalette = (s32)(tex->palettes + p->clut);
            }
        } else if ((tex->format.w & 0xFF) == 0xFF) {
            addr = tex->texels + (u >> 1) + (tex->width >> 1) * v;
            gDPSetTextureLUT(gdl++, G_TT_NONE);
            gPrimLoadedPalette = -1;
            sub2 = (((s32)addr & 7) << 1) + sub;
            addr = (u8 *)((s32)addr & ~7);
            if (gPrimLoadedTexKey != ((s32)addr | (tw << 16))) {
                gDPLoadTextureTile_4b(gdl++, addr, G_IM_FMT_I, tex->width, 0, 0, 0, tw - 1, rows - 1, 15, G_TX_CLAMP,
                                      G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gPrimLoadedTexKey = (s32)addr | (tw << 16);
            }
        }
        gSPVertex(gdl++, gPrimQuadVtx, 4, 0);
        ya <<= 2;
        yb <<= 2;
        yc <<= 2;
        yd <<= 2;
        gSPModifyVertex(gdl++, 0, G_MWO_POINT_XYSCREEN, (sx0 << 18) | ya);
        gSPModifyVertex(gdl++, 1, G_MWO_POINT_XYSCREEN, (sx1 << 18) | yb);
        gSPModifyVertex(gdl++, 2, G_MWO_POINT_XYSCREEN, (sx2 << 18) | yc);
        gSPModifyVertex(gdl++, 3, G_MWO_POINT_XYSCREEN, (sx3 << 18) | yd);
        gDPSetPrimDepth(gdl++, p->depth, 1);
        gSPModifyVertex(gdl++, 0, G_MWO_POINT_ST, sub2 << 22);
        gSPModifyVertex(gdl++, 1, G_MWO_POINT_ST, (sub2 + du) << 22);
        gSPModifyVertex(gdl++, 2, G_MWO_POINT_ST, (sub2 << 22) | (rows << 6));
        gSPModifyVertex(gdl++, 3, G_MWO_POINT_ST, ((sub2 + du) << 22) | (rows << 6));
        gSP1Quadrangle(gdl++, 0, 2, 3, 1, 0);
        v += rows;
        prev += rows;
        next += rows;
    }
    gDPPipeSync(gdl++);
    if (flag) {
        gDPSetTextureFilter(gdl++, G_TF_BILERP);
        gDPSetColorDither(gdl++, G_CD_DISABLE);
    }
    return gdl;
}

/* Draws the textured four-cornered primitive p through the four-vertex list gPrimQuadVtx, its
   corners scaled from the 320x240 screen. */
Gfx *prim_draw_poly_gt4(Gfx *gdl, POLY_GT4 *p) {
    TexImageHeader *tex;
    u16 w;
    u16 h;
    u16 u;
    u16 tw;
    u16 rows;
    u16 run;
    s32 a;
    s32 b;
    u16 x0;
    u16 x1;
    u16 x2;
    u16 x3;
    u16 y0;
    u16 y2;
    u16 y3;
    u16 y1;
    u16 lw;
    u8 *addr;
    s32 ofs; /* the first texel's column: always 0 here, and the game sets it all the same */

    gIsPrimPipeSynced = 0;
    w = p->u3 - p->u0;
    ofs = 0;
    if (p->v3 > p->v0) {
        h = p->v3 - p->v0;
    } else {
        h = p->v0 - p->v3;
    }
    tex = p->tex;
    if (p->x0 < 0) {
        if (w <= -p->x0) {
            return gdl;
        }
        w += p->x0;
        u = p->u0 - p->x0;
    } else {
        u = p->u0;
    }
    if (((w + 7) & 0xFFF8) * h > 0x800) {
        tw = (0x800 / h) & 0xFF8;
    } else {
        tw = (w + 7) & 0xFFF8;
    }
    x0 = 0;
    rows = h;
    if (p->x0 > 0) {
        x0 = p->x0;
    }
    x0 = x0 * gScreenScaleX;
    x1 = 0;
    if (p->x1 > 0) {
        x1 = p->x1;
    }
    x1 = x1 * gScreenScaleX;
    x2 = 0;
    if (p->x2 > 0) {
        x2 = p->x2;
    }
    x2 = x2 * gScreenScaleX;
    x3 = 0;
    if (p->x3 > 0) {
        x3 = p->x3;
    }
    x3 = x3 * gScreenScaleX;
    y0 = (u16)p->y0 * gScreenScaleY;
    y1 = (u16)p->y1 * gScreenScaleY;
    y2 = (u16)p->y2 * gScreenScaleY;
    y3 = (u16)p->y3 * gScreenScaleY;
    if (x0 == x1 || x0 == x3 || x2 == x1 || x2 == x3) {
        return gdl;
    }
    a = tw;
    b = w;
    if (a >= b) {
        tw = ofs + w + ofs;
    }
    run = (tw + 3) & 0xFFFC;
    if (gPrimLastColor == -1 || gPrimTextureMode != 1) {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        gSPDisplayList(gdl++, gPrimSetupDl);
        gSPTexture(gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gPrimTextureMode = 1;
        gSPClearGeometryMode(gdl++, G_ZBUFFER);
    }
    if (p->col.w != gPrimLastColor) {
        if (gIsPrimPipeSynced == 0) {
            gDPPipeSync(gdl++);
            gIsPrimPipeSynced = 1;
        }
        switch (p->col.c.code) {
            case PRIM_BLEND_NONE:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, p->col.c.r * 2 - 1, p->col.c.g * 2 - 1, p->col.c.b * 2 - 1, 0);
                gDPSetCombineMode(gdl++, G_CC_DECALRGBA, G_CC_DECALRGBA);
                break;
            case PRIM_BLEND_DARK:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, 0x3E, 0x3E, 0x3E, 0x5C);
                gDPSetCombineLERP(gdl++, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0, 0, TEXEL0, PRIMITIVE,
                                  0, TEXEL0, 0, PRIMITIVE, 0);
                break;
            case PRIM_BLEND_SEMITRANS:
            default:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, 0xBC, 0xBC, 0xBC, p->col.c.r);
                gDPSetCombineLERP(gdl++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0,
                                  PRIMITIVE, 0);
                break;
        }
        gPrimLastColor = p->col.w;
    }
    if (tex->format.w == 1) {
        s32 key;

        addr = tex->texels + (u & 0xF8) + tex->width * p->v0;
        lw = (run + (u & 7) + 3) & 0xFFFC;
        if (gPrimLoadedTexKey != (key = (s32)addr | (lw << 16))) {
            if (gIsPrimPipeSynced == 0) {
                gDPPipeSync(gdl++);
                gIsPrimPipeSynced = 1;
            }
            gPrimLoadedTexKey = key;
            gDPLoadTextureTile(gdl++, addr, G_IM_FMT_CI, G_IM_SIZ_8b, tex->width, 0, 0, 0, lw - 1, rows - 1, 0,
                               G_TX_CLAMP, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        if (gPrimLoadedPalette != (s32)(tex->palettes + p->clut)) {
            if (gIsPrimPipeSynced == 0) {
                gDPPipeSync(gdl++);
                gIsPrimPipeSynced = 1;
            }
            gDPLoadTLUT_pal256(gdl++, tex->palettes + p->clut);
            gPrimLoadedPalette = (s32)(tex->palettes + p->clut);
        }
    } else if (tex->format.w == 0) {
        s32 key;

        addr = tex->texels + ((u & 0xF0) >> 1) + (tex->width >> 1) * p->v0;
        lw = (run + (u & 0xF) + 3) & 0xFFFC;
        if (gPrimLoadedTexKey != (key = (s32)addr | (lw << 16))) {
            if (gIsPrimPipeSynced == 0) {
                gDPPipeSync(gdl++);
                gIsPrimPipeSynced = 1;
            }
            gPrimLoadedTexKey = key;
            gDPLoadTextureTile_4b(gdl++, addr, G_IM_FMT_CI, tex->width, 0, 0, 0, lw - 1, rows - 1, 15, G_TX_CLAMP,
                                  G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        }
        if (gPrimLoadedPalette != (s32)(tex->palettes + p->clut)) {
            if (gIsPrimPipeSynced == 0) {
                gDPPipeSync(gdl++);
                gIsPrimPipeSynced = 1;
            }
            gDPLoadTLUT_pal16(gdl++, 15, tex->palettes + p->clut);
            gPrimLoadedPalette = (s32)(tex->palettes + p->clut);
        }
    }
    gSPVertex(gdl++, gPrimQuadVtx, 4, 0);
    gSPModifyVertex(gdl++, 0, G_MWO_POINT_XYSCREEN, (x0 << 18) | (y0 << 2));
    gSPModifyVertex(gdl++, 1, G_MWO_POINT_XYSCREEN, (x1 << 18) | (y1 << 2));
    gSPModifyVertex(gdl++, 2, G_MWO_POINT_XYSCREEN, (x2 << 18) | (y2 << 2));
    gSPModifyVertex(gdl++, 3, G_MWO_POINT_XYSCREEN, (x3 << 18) | (y3 << 2));
    gSPModifyVertex(gdl++, 0, G_MWO_POINT_ST, 0);
    gSPModifyVertex(gdl++, 1, G_MWO_POINT_ST, (p->u3 - p->u0) << 22);
    gSPModifyVertex(gdl++, 2, G_MWO_POINT_ST, (p->v3 - p->v0) << 6);
    gSPModifyVertex(gdl++, 3, G_MWO_POINT_ST, ((p->u3 - p->u0) << 22) | ((p->v3 - p->v0) << 6));
    gSP1Quadrangle(gdl++, 0, 2, 3, 1, 0);
    gDPPipeSync(gdl++);
    return gdl;
}

/* Resets gPrimIdentityMtx to the identity and opens a translucent, primitive-coloured pass: the two
   display lists, the xlu render mode, white primitive colour, and every geometry flag off. */
Gfx *prim_begin_xlu_pass(Gfx *gdl) {
    guMtxIdent(&gPrimIdentityMtx);
    gSPDisplayList(gdl++, gPrimSetupDl);
    gDPSetRenderMode(gdl++, G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2);
    gDPSetPrimColor(gdl++, 0, 0, 255, 255, 255, 0);
    gDPSetCombineMode(gdl++, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
    gSPDisplayList(gdl++, gPrimSetupShortDl);
    gPrimUnusedPassValue = 100;
    gSPClearGeometryMode(gdl++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                    G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
    return gdl;
}

/* Draws the filled rectangle r in its colour (primitive colour, translucent), scaled from the
   320x240 screen; a box starting left of the screen is clipped at x = 0 (or skipped whole). */
Gfx *prim_draw_fill_rect(Gfx *gdl, TILE *r) {
    u16 x = r->box.s.x;
    u16 y = r->box.s.y;
    u16 w = r->box.s.w;
    u16 x1;
    u16 y1;

    if (r->box.s.x < 0) {
        if (-r->box.s.x >= w) {
            return gdl;
        }
        x = 0;
    }
    x1 = r->box.s.x + r->box.s.w;
    y1 = r->box.s.y + r->box.s.h;
    gDPPipeSync(gdl++);
    if (gPrimLastColor == -1 || gPrimTextureMode != 0) {
        gSPDisplayList(gdl++, gPrimSetupDl);
        gSPTexture(gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        gPrimTextureMode = 0;
    } else {
        gSPDisplayList(gdl++, gPrimSetupShortDl);
    }
    gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor(gdl++, 0, 0, r->rgba.c.r, r->rgba.c.g, r->rgba.c.b, r->rgba.c.a);
    gDPSetCombineMode(gdl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    x = x * gScreenScaleX;
    x1 = x1 * gScreenScaleX;
    y = y * gScreenScaleY;
    y1 = y1 * gScreenScaleY;
    if (r->box.s.w != 0 && r->box.s.h != 0) {
        gDPFillRectangle(gdl++, x, y, x1, y1);
    }
    return gdl;
}

/* a coordinate of the 320x240 screen, in pixels of the real one */
static inline u32 prim_scale_x(u16 x) {
    return x * gScreenScaleX;
}

static inline u32 prim_scale_y(u16 y) {
    return y * gScreenScaleY;
}

/* Draws the line from (x0, y0) to (x1, y1), scaled from the 320x240 screen, in one colour: a quad about a pixel
   thick from the four-vertex list gPrimQuadVtx. The colour is set up when it has changed.
   alpha takes a copy of v (one variable for both: 1 instruction differs). */
Gfx *prim_draw_line_f2(Gfx *gdl, LINE_F2 *p) {
    s32 ax;
    s32 ay;
    s32 bx;
    s32 by;
    s32 cx;
    s32 cy;
    s32 dx;
    s32 dy;
    u32 sum;
    u16 v;
    u16 alpha = 0;

    ax = prim_scale_x(p->x0) + 1;
    ay = prim_scale_y(p->y0);
    bx = prim_scale_x(p->x1) + 1;
    by = prim_scale_y(p->y1) + 1;
    cx = prim_scale_x(p->x0);
    cy = prim_scale_y(p->y0) + 1;
    dx = prim_scale_x(p->x1);
    dy = prim_scale_y(p->y1);
    gDPPipeSync(gdl++);
    if (gPrimTextureMode != 0) {
        gSPClearGeometryMode(gdl++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                                        G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH);
        gSPTexture(gdl++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_OFF);
        gPrimTextureMode = 0;
    }
    gSPDisplayList(gdl++, gPrimSetupShortDl);
    if (p->col.w != gPrimLastColor) {
        switch (p->col.c.code) {
            case PRIM_BLEND_NONE:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                gDPSetPrimColor(gdl++, 0, 0, p->col.c.r, p->col.c.g, p->col.c.b, 0xFF);
                gDPSetCombineMode(gdl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                break;
            case PRIM_BLEND_ALPHA:
                gDPSetRenderMode(gdl++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
                sum = p->col.c.b + (p->col.c.r + p->col.c.g);
                if (sum < 0x1FF) {
                    v = sum >> 1;
                } else {
                    v = 0x1FF;
                }
                alpha = v;
                gDPSetPrimColor(gdl++, 0, 0, p->col.c.r, p->col.c.g, p->col.c.b, (alpha >= 0x30 ? alpha : 0));
                gDPSetCombineMode(gdl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                break;
        }
        gPrimLastColor = p->col.w;
    }
    gSPVertex(gdl++, gPrimQuadVtx, 4, 0);
    gSPModifyVertex(gdl++, 0, G_MWO_POINT_XYSCREEN, (ax << 18) | ((ay & 0xFFFF) << 2));
    gSPModifyVertex(gdl++, 1, G_MWO_POINT_XYSCREEN, (bx << 18) | ((by & 0xFFFF) << 2));
    gSPModifyVertex(gdl++, 2, G_MWO_POINT_XYSCREEN, (cx << 18) | ((cy & 0xFFFF) << 2));
    gSPModifyVertex(gdl++, 3, G_MWO_POINT_XYSCREEN, (dx << 18) | ((dy & 0xFFFF) << 2));
    gSP2Triangles(gdl++, 0, 1, 2, 0, 2, 3, 0, 0);
    return gdl;
}

/* a quad's texture rectangle: u, v, width, height (the PlayStation's setUVWH) */
void prim_set_uvwh_ft4(POLY_FT4 *p, u16 u, u16 v, u16 w, u16 h) {
    p->u0 = p->u1 = u;
    p->u2 = p->u3 = u + w;
    p->v0 = p->v2 = v;
    p->v1 = p->v3 = v + h;
}

void prim_set_uv_wh_sprt(SPRT *p, s8 u, s8 v, s16 w, s32 h) {
    p->u = u;
    p->v = v;
    p->w = w;
    p->h = h;
}

void prim_set_rgb_sprt(SPRT *p, s32 r, s32 g, s32 b) {
    p->col.c.r = r;
    p->col.c.g = g;
    p->col.c.b = b;
}

void prim_set_rgb_ft4(POLY_FT4 *p, s32 r, s32 g, s32 b) {
    p->col.c.r = r;
    p->col.c.g = g;
    p->col.c.b = b;
}

void prim_set_rgb_line(LINE_F2 *p, s32 r, s32 g, s32 b) {
    p->col.c.r = r;
    p->col.c.g = g;
    p->col.c.b = b;
}

void prim_set_rgb_rect(TILE *p, s32 r, s32 g, s32 b) {
    p->rgba.c.r = r;
    p->rgba.c.g = g;
    p->rgba.c.b = b;
}

void prim_set_uv_sprt(SPRT *p, u16 u, u16 v) {
    p->u = u;
    p->v = v;
}

void prim_set_xy0(SPRT *p, u16 x, u16 y) {
    p->x = x;
    p->y = y;
}

void prim_set_xy2_line(LINE_F2 *p, s32 x0, s32 y0, s32 x1, s32 y1) {
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
}

void prim_set_xy4_ft4(POLY_FT4 *p, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3) {
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
    p->x2 = x2;
    p->y2 = y2;
    p->x3 = x3;
    p->y3 = y3;
}

void prim_set_uv4_gt4(POLY_GT4 *p, u16 u0, u16 v0, u16 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3) {
    p->u0 = u0;
    p->v0 = v0;
    p->u1 = u1;
    p->v1 = v1;
    p->u2 = u2;
    p->v2 = v2;
    p->u3 = u3;
    p->v3 = v3;
}

void prim_set_uv4_ft4(POLY_FT4 *p, u16 u0, u16 v0, u16 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3) {
    p->u0 = u0;
    p->v0 = v0;
    p->u1 = u1;
    p->v1 = v1;
    p->u2 = u2;
    p->v2 = v2;
    p->u3 = u3;
    p->v3 = v3;
}

void prim_set_uv4_packed(void *prim, s8 u0, s8 v0, s8 u1, u16 v1, u16 u2, u16 v2, u16 u3, u16 v3) {
    PrimPackedUV *p = prim;

    p->u0 = u0;
    p->v0 = v0;
    p->u1 = u1;
    p->v1 = v1;
    p->u2 = u2;
    p->v2 = v2;
    p->u3 = u3;
    p->v3 = v3;
}

void prim_set_wh_sprt(SPRT *p, u16 w, u16 h) {
    p->w = w;
    p->h = h;
}

/* Loads the image file_id at buf, copies its header to *dst, and moves the texels and the palettes up to 8-byte
   boundaries (from the end down, since they overlap), with the header pointing at them. Returns the palettes' end. The
   last parameter is never read. */
s32 tim_load(s32 buf, TexImageHeader *dst, s32 file_id, s32 unused) {
    s32 from;
    s32 to;
    u32 size;
    u32 end;
    s32 palette;
    s32 n;
    s32 i;
    s32 j;

    Cd_read(file_id & 0xFFFF, (void *)buf, 0, "TIM");
    /* FAKE: a stand-in for a test that left no code; the original's words are unknown. Only the registers show it.
       As written, buf lives in one block: it gets s0 first, and from, which starts where buf ends, gets s0 after it. In
       the game a block ends between the read and from, and buf has a fifth use: then from is placed first (a0), buf
       next (priorities 4347 and 3571, dst 3173). A test of buf or of any field of the header gives that, and so does
       the copy below written in both arms of a test. Without one 41 instructions differ. The read written twice, for
       the last parameter 0 and 1, leaves buf at 2500, below dst (35 differ). gcc drops a test with an empty body. */
    if (((TexImageHeader *)buf)->width == 0) {
        size = 0;
    }
    *dst = *(TexImageHeader *)buf;
    size = dst->width * dst->height;
    from = buf + 0x14;
    if (dst->format.w == 0 || (dst->format.w & 0xFF) == 0xFF) { /* 4 bits a texel */
        size >>= 1;
    }
    n = dst->num_colors * dst->num_palettes;
    to = (from + 7) & ~7;
    dst->texels = (u8 *)to;
    palette = n * 2;
    if (from != to) {
        i = size + palette;
        while (i != 0) {
            i--;
            ((u8 *)to)[i] = ((u8 *)from)[i];
        }
    }
    end = (u32)dst->texels + size;
    to = (end + 7) & ~7;
    dst->palettes = (u8 *)to;
    if (end != to) {
        j = palette;
        while (j != 0) {
            j--;
            ((u8 *)to)[j] = ((u8 *)end)[j];
        }
    }
    return (s32)dst->palettes + palette;
}

void prim_set_semitrans_sprt(SPRT *p, s32 on) {
    if (on & 0xFFFF) {
        p->col.c.code = PRIM_BLEND_SEMITRANS;
        return;
    }
    p->col.c.code = 0;
}

void prim_set_semitrans_rect(TILE *p, s32 on) {
    if (on & 0xFFFF) {
        p->rgba.c.a = 2;
        return;
    }
    p->rgba.c.a = 0;
}

void prim_set_semitrans_ft4(POLY_FT4 *p, s32 on) {
    if (on & 0xFFFF) {
        p->col.c.code = PRIM_BLEND_SEMITRANS;
        return;
    }
    p->col.c.code = 0;
}

void prim_set_semitrans_line(LINE_F2 *p, s32 on) {
    if (on & 0xFFFF) {
        p->col.c.code = PRIM_BLEND_SEMITRANS;
        return;
    }
    p->col.c.code = 0;
}

/* copies the 16-bit pixels at pixels into the box r of the image (the PlayStation's LoadImage) */
void image_load_rect(void *image, RECT *r, s32 pixels) {
    TexImageHeader *img = image;
    u16 *src = (u16 *)pixels;
    u8 *dst = img->texels + img->width * r->y + r->x;
    s32 i, j;

    for (i = 0; i < r->h; i++) {
        for (j = 0; j < r->w; j += 2) {
            *(u16 *)dst = *src++;
            dst += 2;
        }
        dst += img->width - r->w;
    }
}

/* image_load_rect into the image's palettes, each pixel through byteswap16 */
void image_load_rect_swap16(TexImageHeader *img, RECT *r, s16 *src) {
    u8 *dst = img->palettes + img->width * r->y * 2 + r->x;
    s32 i, j;

    for (i = 0; i < r->h; i++) {
        for (j = 0; j < r->w; j += 2) {
            *(u16 *)dst = byteswap16(*src++);
            dst += 2;
        }
        dst += img->width - r->w;
    }
}

/* copies the box r of the image to (x, y) in it (the PlayStation's MoveImage) */
void image_move_rect(void *image, RECT *r, u16 x, u16 y) {
    TexImageHeader *img = image;
    u8 *dst = img->texels + img->width * y + x;
    u8 *src = img->texels + img->width * r->y + r->x;
    s32 i, j;

    for (i = 0; i < r->h; i++) {
        for (j = 0; j < r->w; j += 2) {
            *(u16 *)dst = *(u16 *)src;
            src += 2;
            dst += 2;
        }
        dst += img->width - r->w;
        src += img->width - r->w;
    }
}
