#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "enemy.h"
#include "gmath.h"
#include "main.h"
#include "tm_rt.h"

s32 gDrawQueueFlags = 0;

s32 gDrawQueueUnused1 = -1;

s32 gTexBlendLevel = 127;

s32 gDrawQueueUnused2 = 2;

/* A half-grey ambient light and a black one. */
Lights1 gDrawQueueLights = gdSPDefLights1(0x80, 0x80, 0x80, 0, 0, 0, 0, 0, 0);

TexTable gTexTable;
DrawNode gDrawNodes[256];

/* Empties gTexTable: entry 0 is kept in use, the rest chained free. */
void tex_table_init(void) {
    s32 i;

    for (i = 0; i < 128; i++) {
        gTexTable.entries[i].handle = 0;
        gTexTable.entries[i].first_tex = i + 1;
        gTexTable.entries[i].nodes = 0;
    }
    gTexTable.entries[0].first_tex = 0;
    gTexTable.used_bits[0] = 1;
    for (i = 1; i < 4; i++) {
        gTexTable.used_bits[i] = 0;
    }
    gTexTable.used_count = 0;
    gTexTable.entries[127].first_tex = 0;
    gTexTable.serial = 0;
    gTexTable.free_head = 1;
}

/* Takes a free gTexTable entry for tex_file; returns its handle (serial << 8 | index). */
s32 tex_entry_alloc(s32 tex_file) {
    s32 mask = __osDisableInt();
    s32 i = gTexTable.free_head;

    if (i >= 0) {
        gTexTable.free_head = gTexTable.entries[i].first_tex;
    }
    __osRestoreInt(mask);
    gTexTable.used_bits[i >> 5] |= 1 << (i & 0x1F);
    gTexTable.entries[i].first_tex = tex_file;
    gTexTable.entries[i].second_tex = 0;
    gTexTable.entries[i].nodes = 0;
    gTexTable.entries[i].handle = i | (gTexTable.serial++ << 8);
    gTexTable.used_count++;
    return gTexTable.entries[i].handle;
}

/* tex_entry_alloc for two files drawn as one, first_tex blended with second_tex. */
s32 tex_entry_alloc_pair(s32 first_tex, s32 second_tex) {
    s32 mask = __osDisableInt();
    s32 i = gTexTable.free_head;

    if (i >= 0) {
        gTexTable.free_head = gTexTable.entries[i].first_tex;
    }
    __osRestoreInt(mask);
    gTexTable.used_bits[i >> 5] |= 1 << (i & 0x1F);
    gTexTable.entries[i].first_tex = first_tex;
    gTexTable.entries[i].second_tex = second_tex;
    gTexTable.entries[i].nodes = 0;
    gTexTable.entries[i].handle = i | (gTexTable.serial++ << 8);
    gTexTable.used_count++;
    return gTexTable.entries[i].handle;
}

/* Frees the gTexTable entry of this handle. */
void tex_entry_free(s32 handle) {
    u32 i = handle & 0x7F;
    TexTable *s = &gTexTable;
    TexEntry *e = &s->entries[i];
    s32 mask;

    if (e->handle == handle) {
        s->used_bits[i >> 5] &= ~(1 << (e->handle & 0x1F));
        mask = __osDisableInt();
        e->first_tex = s->free_head;
        s->free_head = i;
        s->used_count--;
        __osRestoreInt(mask);
    }
}

/* Frees every entry in use whose first_tex lies in [lo, hi), chaining them and splicing the chain onto
   the free list with interrupts off. (used_count through s: 19 instructions differ.) */
void tex_entries_free_range(u8 *lo, u8 *hi, char *unused) {
    TexTable *s = &gTexTable;
    TexEntry *e = s->entries;
    TexEntry *last = NULL;
    s32 head = -1;
    s32 i;
    s32 mask;

    for (i = 0; i < 128; i++) {
        if (s->used_bits[i >> 5] & (1 << (i & 0x1F))) {
            if (e->first_tex >= (u32) lo && e->first_tex < (u32) hi) {
                e->first_tex = head;
                head = i;
                e->handle |= 0xFF;
                s->used_bits[i >> 5] &= ~(1 << (i & 0x1F));
                if (last == NULL) {
                    last = e;
                }
                gTexTable.used_count--;
            }
        }
        e++;
    }
    if (head >= 0) {
        mask = __osDisableInt();
        last->first_tex = s->free_head;
        s->free_head = head;
        __osRestoreInt(mask);
    }
}

/* gDrawNodes: the nodes hung on the gTexTable entries' lists. */
typedef struct DrawNode {
    /* 0x00 */ SubMesh *item;
    /* 0x04 */ struct DrawNode *next; /* next in the entry's list */
    /* 0x08 */ DrawBlock *light_block;
    /* 0x0C */ DrawBlock *xform_block;
    /* 0x10 */ s32 vtx_buf;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s32 owner;
} DrawNode; /* size = 0x1C */

/* Hangs one node per item of the part's mesh on its gTexTable entry; a stale handle stops
   the game (`break 0`, written as asm: no C gives that word). */
void draw_queue_part(PARTS_W *part, DrawBlock *block, s32 owner) {
    TexTable *s = &gTexTable;
    s32 n = part->block.mesh->num_items;
    SubMesh *item;
    s32 flags;
    s32 colored;

    if ((part->Be_flg & PARTS_BE_BLAST) && part->block.mesh->buf_items != NULL && block->vtx_buf != 0) {
        item = part->block.mesh->buf_items;
    } else {
        item = part->block.mesh->items;
    }
    flags = gDrawQueueFlags;
    colored = flags | NODE_PRIM_COLOR;
    while (n-- != 0) {
        TexEntry *e;
        DrawNode *node;
        s32 idx;
        s32 *tbl;

        idx = item->material->tex_index;
        e = &s->entries[0];
        if (idx >= 0 && (tbl = (s32 *) part->block.tex_handles) != NULL) {
            s32 handle = tbl[idx];

            e = &s->entries[handle & 0x7F];
            if (handle != e->handle) {
                __asm__ volatile("break 0");
            }
        }
        node = &gDrawNodes[s->node_count++];
        node->next = e->nodes;
        e->nodes = node;
        node->item = item;
        node->light_block = block;
        node->xform_block = &part->block;
        if ((part->Be_flg & PARTS_BE_BLAST) && part->block.mesh->buf_items != NULL && block->vtx_buf != 0) {
            node->vtx_buf = block->vtx_buf + item->first_vertex * 16;
        } else {
            node->vtx_buf = 0;
        }
        if (part->block.prim_color - 1 < 0xFFFFFFFE) {
            node->flags = colored;
        } else {
            node->flags = flags;
        }
        node->owner = owner;
        item++;
    }
}

/* draw_queue_part for block's own mesh: light_block and xform_block of each node are both block. */
void draw_queue_block(DrawBlock *block) {
    TexTable *s = &gTexTable;
    s32 flags = gDrawQueueFlags;
    s32 colored = flags | NODE_PRIM_COLOR;
    s32 n = block->mesh->num_items;
    SubMesh *item = block->mesh->items;

    while (n-- != 0) {
        TexEntry *e;
        DrawNode *node;
        s32 idx;
        s32 *tbl;

        idx = item->material->tex_index;
        e = &s->entries[0];
        if (idx >= 0 && (tbl = block->tex_handles) != NULL) {
            e = &s->entries[tbl[idx] & 0x7F];
        }
        node = &gDrawNodes[s->node_count++];
        node->next = e->nodes;
        e->nodes = node;
        node->item = item;
        node->light_block = block;
        node->xform_block = block;
        node->vtx_buf = 0;
        if (block->prim_color - 1 < 0xFFFFFFFE) {
            node->flags = colored;
        } else {
            node->flags = flags;
        }
        item++;
    }
}

void draw_queue_reset(void) {
    TexTable *s = &gTexTable;
    TexEntry *e = s->entries;
    s32 n = 128;

    gDrawQueueUnused2 = 2;
    s->node_count = 0;
    while (n-- != 0) {
        e->nodes = 0;
        e++;
    }
    gDrawQueueFlags = 0;
    gDrawQueueUnused1 = -1;
}

/* A texture file: entries' first_tex and second_tex point at these. */
typedef struct TexFile {
    /* 0x00 */ u16 pad0;
    /* 0x02 */ u16 width; /* width */
    /* 0x04 */ u16 height; /* height */
    /* 0x06 */ u16 pad6;
    /* 0x08 */ u16 format; /* format */
    /* 0x0A */ u8 padA[0x10 - 0xA];
    /* 0x10 */ u8 pal_and_texels[0x20]; /* palette, then pixels */
} TexFile;

#define GDL g->task1_gdl++
#define GDL2 G.task1_gdl++

/* gDPSetPrimColor with its four colours in one word. */
#define gDPSetPrimColorWord(pkt, l, c) \
    { \
        Gfx *_g = (Gfx *) (pkt); \
        _g->words.w0 = _SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(l, 0, 8); \
        _g->words.w1 = (c); \
    }

/* gSPNumLights with its command word in a local. */
#define gSPNumLightsWord(pkt, cmd, n) \
    { \
        Gfx *_g = (Gfx *) (pkt); \
        _g->words.w0 = (cmd); \
        _g->words.w1 = NUML(n); \
    }

/* Draws the queue: the nodes of entry 0, which have no texture, then in two passes the nodes of every other
   entry in use with the entry's textures, the opaque formats (below 5) first and the others second. An
   entry with a second texture is drawn as a blend of the two (gTexBlendLevel).
   The game sets the render mode in both arms of the wrap test (set once after it: 277 instructions differ). */
void draw_queued_nodes(void) {
    s32 n;
    u32 numlights;
    Global *g = &G;
    TexTable *s = &gTexTable;
    Camera *view = &gCamera;
    DrawBlock *last = NULL;
    s32 side = 0;
    s32 lit;
    DrawNode *node = s->entries[0].nodes;
    s32 pass;

    gSPNumLights(GDL, NUMLIGHTS_1);
    gSPLight(GDL, &gDrawQueueLights.l[0], 1);
    gSPLight(GDL, &gDrawQueueLights.a, 2);
    gSPClipRatio(GDL, FRUSTRATIO_6);
    if (node != NULL) {
        gDPPipeSync(GDL);
        gSPClearGeometryMode(GDL, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN
                                      | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
        gSPTexture(GDL, 0, 0, 0, 0, G_OFF);
        gDPSetCombineLERP(GDL, PRIMITIVE, ENVIRONMENT, SHADE, ENVIRONMENT, 0, 0, 0, ENVIRONMENT, PRIMITIVE,
                          ENVIRONMENT, SHADE, ENVIRONMENT, 0, 0, 0, ENVIRONMENT);
        gSPClearGeometryMode(GDL, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN
                                      | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
        if (view->zbuffer != 0) {
            gSPSetGeometryMode(GDL, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
            gDPSetRenderMode(GDL, 0x552230, 0);
        } else {
            gSPSetGeometryMode(GDL, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
            gDPSetRenderMode(GDL, G_RM_OPA_SURF, G_RM_OPA_SURF2);
        }
        gDPSetCycleType(GDL, G_CYC_1CYCLE);
        while (node != NULL) {
            MeshMaterial *ref;

            ref = node->item->material;
            gDPPipeSync(GDL);
            if (node->light_block != NULL && last != node->light_block) {
                DrawBlock *block = node->light_block;
                s32 count = block->lights.count;
                s32 i;
                GbiLight *light;

                for (i = 1, light = block->lights.l; i <= count; i++, light++) {
                    gSPLight(GDL, light, i);
                }
                gSPLight(GDL, block, count + 1);
                last = node->light_block;
                gSPNumLights(GDL, count);
            }
            gDPSetPrimColor(GDL, 0, 0, ref->prim[0], ref->prim[1], ref->prim[2], ref->prim[3]);
            gDPSetEnvColor(GDL, ref->env[0], ref->env[1], ref->env[2], ref->env[3]);
            gSPMatrix(GDL, &node->xform_block->mtx, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            if (node->vtx_buf != 0) {
                gSPSegment(GDL, 2, node->vtx_buf);
            } else {
                gSPSegment(GDL, 2, node->item->vertices);
            }
            gSPDisplayList(GDL, node->item->dlist);
            gSPPopMatrix(GDL, G_MTX_MODELVIEW);
            node = node->next;
        }
    }
    gDPPipeSync(GDL);
    gSPTexture(GDL, 0x8000, 0x8000, 0, 0, G_ON);
    gDPSetTexturePersp(GDL, G_TP_PERSP);
    gDPSetAlphaCompare(GDL, G_AC_NONE);
    gDPSetTextureFilter(GDL, G_TF_BILERP);
    gDPSetTextureDetail(GDL, G_TD_CLAMP);
    gDPSetTextureConvert(GDL, G_TC_FILT);
    gDPSetTextureLOD(GDL, G_TL_TILE);
    gDPSetCombineMode(GDL, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
    gDPSetCycleType(GDL, G_CYC_1CYCLE);
    // FAKE: the word gSPNumLights stores. The game loads it again at both uses: it is live over the whole pass loop
    // and gets no register (priority 88). With the macro loop.c moves it out of the innermost loop only, it is worth
    // 635 there and takes t8 from the matrix address, worth 267 (235 instructions differ; the macro at one of the two
    // uses: 209 and 211). Set anywhere from here down to node = e->nodes it is the same code. 52 other forms measured.
    numlights = _SHIFTL(G_MOVEWORD, 24, 8) | _SHIFTL(G_MW_NUMLIGHT, 16, 8) | _SHIFTL(G_MWO_NUMLIGHT, 0, 16);
    pass = 0;
    while (pass < 2) {
        TexEntry *e;

        gSPClearGeometryMode(GDL, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN
                                      | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
        if (pass == 0) {
            if (view->shade_only != 0) {
                gDPSetCombineLERP(GDL, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
            } else {
                gDPSetCombineMode(GDL, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            }
            if (view->zbuffer != 0) {
                gSPSetGeometryMode(GDL, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
                gDPSetRenderMode(GDL, 0x552230, 0);
            } else {
                gSPSetGeometryMode(GDL, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
                gDPSetRenderMode(GDL, G_RM_OPA_SURF, G_RM_OPA_SURF2);
            }
        } else {
            if (view->shade_only != 0) {
                gDPSetCombineLERP(GDL, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
            } else {
                gDPSetCombineMode(GDL, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
            }
            if (view->zbuffer != 0) {
                gSPSetGeometryMode(GDL, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
            } else {
                gSPSetGeometryMode(GDL, G_SHADE | G_CULL_BACK | G_LIGHTING | G_SHADING_SMOOTH);
            }
        }

        u32 *word;
        u32 bits;
        u32 mask;

        lit = 1;
        n = 0x7E;
        bits = s->used_bits[0];
        word = &s->used_bits[1];
        mask = 2;
        e = &s->entries[1];
        while (n-- != 0) {
            s32 wrap;
            s32 loaded;
            TexFile *tex;

            if (mask == 0) {
                mask = 1;
                bits = *word++;
            }
            if (bits & mask) {
                node = e->nodes;
                if (node != NULL) {
                    if (node->flags & NODE_WRAP) {
                        wrap = G_TX_WRAP;
                        if (pass == 1) {
                            gDPSetRenderMode(GDL, G_RM_ZB_XLU_SURF | Z_UPD, 0);
                        }
                    } else {
                        wrap = G_TX_CLAMP;
                        if (pass == 1) {
                            gDPSetRenderMode(GDL, G_RM_ZB_XLU_SURF | Z_UPD, 0);
                        }
                    }
                    if (node->flags & NODE_POINT_FILTER) {
                        gDPSetTextureFilter(GDL, G_TF_POINT);
                    } else {
                        gDPSetTextureFilter(GDL, G_TF_BILERP);
                    }
                    tex = (TexFile *) e->first_tex;
                    loaded = 0;
                    if ((pass == 0 && tex->format < 5) || (pass == 1 && tex->format >= 5)) {
                        s32 slot = 0;
                        s32 prim = 0;

                        while (slot < 2) {
                            s32 tmem;
                            s32 masks;
                            s32 maskt;
                            s32 v;

                            tmem = slot << 7;
                            if (slot != 0) {
                                tex = (TexFile *) e->second_tex;
                            } else {
                                tex = (TexFile *) e->first_tex;
                            }
                            if (tex != NULL) {
                                loaded++;
                                v = tex->width;
                                v >>= 1;
                                masks = 0;
                                while (v != 0) {
                                    v >>= 1;
                                    masks++;
                                }
                                v = tex->height;
                                v >>= 1;
                                maskt = 0;
                                while (v != 0) {
                                    v >>= 1;
                                    maskt++;
                                }
                                gDPPipeSync(GDL);
                                if (tex->format == 1 || tex->format == 7) {
                                    gDPSetTextureLUT(GDL, G_TT_RGBA16);
                                    gDPLoadTLUT_pal16(GDL, slot, tex->pal_and_texels);
                                    gDPLoadMultiBlock_4b(GDL, tex->pal_and_texels + 0x20, tmem, slot, G_IM_FMT_CI,
                                                         tex->width, tex->height, slot, wrap, wrap, masks, maskt,
                                                         8 - masks, 8 - maskt);
                                } else if (tex->format == 2 || tex->format == 8) {
                                    gDPSetTextureLUT(GDL, G_TT_RGBA16);
                                    gDPLoadTLUT_pal256(GDL, tex->pal_and_texels);
                                    gDPLoadMultiBlock(GDL, tex->pal_and_texels + 0x200, tmem, slot, G_IM_FMT_CI,
                                                      G_IM_SIZ_8b, tex->width, tex->height, 0, wrap, wrap, masks,
                                                      maskt, 8 - masks, 8 - maskt);
                                } else if (tex->format == 6) {
                                    gDPSetTextureLUT(GDL, G_TT_NONE);
                                    gDPLoadMultiBlock_4b(GDL, tex->pal_and_texels, tmem, slot, G_IM_FMT_IA,
                                                         tex->width, tex->height, 0, wrap, wrap, masks, maskt,
                                                         8 - masks, 8 - maskt);
                                } else if (tex->format == 9) {
                                    gDPSetTextureLUT(GDL, G_TT_NONE);
                                    gDPLoadMultiBlock(GDL, tex->pal_and_texels, tmem, slot, G_IM_FMT_IA, G_IM_SIZ_8b,
                                                      tex->width, tex->height, 0, wrap, wrap, masks, maskt, 8 - masks,
                                                      8 - maskt);
                                } else if (tex->format == 5) {
                                    gDPSetTextureLUT(GDL, G_TT_NONE);
                                    gDPLoadMultiBlock(GDL, tex->pal_and_texels, tmem, slot, G_IM_FMT_RGBA,
                                                      G_IM_SIZ_32b, tex->width, tex->height, 0, wrap, wrap, masks,
                                                      maskt, 8 - masks, 8 - maskt);
                                } else {
                                    gDPSetTextureLUT(GDL, G_TT_NONE);
                                    gDPLoadMultiBlock(GDL, tex->pal_and_texels, tmem, slot, G_IM_FMT_RGBA,
                                                      G_IM_SIZ_16b, tex->width, tex->height, 0, wrap, wrap, masks,
                                                      maskt, 8 - masks, 8 - maskt);
                                }
                            }
                            slot++;
                        }
                        if (loaded == 2) {
                            gDPSetCycleType(GDL, G_CYC_2CYCLE);
                            gDPSetCombineLERP(GDL, TEXEL0, TEXEL1, PRIM_LOD_FRAC, TEXEL1, 0, 0, 0, 0, COMBINED, 0,
                                              SHADE, 0, 0, 0, 0, TEXEL0);
                            gDPSetRenderMode(GDL, G_RM_PASS, 0x112230);
                            gSPTexture(GDL, 0x8000, 0x8000, 1, 0, G_ON);
                        }
                        while (node != NULL) {
                            s32 back;
                            s32 flat;

                            back = node->flags & NODE_MIRROR;
                            if (side != back) {
                                side = back;
                                gSPMatrix(GDL2, &view->proj_mtx, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
                                if (side != 0) {
                                    gSPClearGeometryMode(GDL2, G_CULL_BACK);
                                    gSPSetGeometryMode(GDL, G_CULL_FRONT);
                                    gSPMatrix(GDL2, &gCamera.turned_mtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
                                } else {
                                    gSPClearGeometryMode(GDL2, G_CULL_FRONT);
                                    gSPSetGeometryMode(GDL, G_CULL_BACK);
                                    gSPMatrix(GDL2, &gCamera.view_mtx, G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
                                }
                            }
                            if (node->flags & NODE_PRIM_COLOR) {
                                if (prim != 3) {
                                    gDPSetPrimColorWord(GDL, 0xFF, node->xform_block->prim_color);
                                }
                            } else if (loaded == 2) {
                                if (prim != loaded) {
                                    gDPSetPrimColor(GDL, 0, gTexBlendLevel, gTexBlendLevel, gTexBlendLevel,
                                                    gTexBlendLevel, gTexBlendLevel);
                                }
                            } else if (prim != 1) {
                                gDPSetPrimColor(GDL, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF);
                            }
                            flat = (node->flags & (NODE_WRAP | NODE_UNLIT | NODE_PRIM_COLOR)) == 0;
                            if (lit != flat) {
                                lit = flat;
                                if (flat != 0) {
                                    gSPSetGeometryMode(GDL, G_LIGHTING);
                                    if (view->shade_only != 0) {
                                        gDPSetCombineLERP(GDL, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0,
                                                          SHADE, 0);
                                    } else {
                                        gDPSetCombineMode(GDL, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
                                    }
                                } else {
                                    gSPClearGeometryMode(GDL, G_LIGHTING);
                                    gDPSetCombineMode(GDL, G_CC_MODULATEIDECALA_PRIM, G_CC_MODULATEIDECALA_PRIM);
                                }
                            }
                            gDPPipeSync(GDL);
                            if (node->light_block != NULL && last != node->light_block) {
                                DrawBlock *block = node->light_block;
                                s32 m = block->lights.count;
                                s32 i;
                                GbiLight *light;

                                gSPNumLightsWord(GDL, numlights, m);
                                for (i = 1, light = block->lights.l; i <= m; i++, light++) {
                                    gSPLight(GDL, light, i);
                                }
                                gSPLight(GDL, block, m + 1);
                                gSPNumLightsWord(GDL, numlights, m);
                                last = node->light_block;
                            }
                            gSPMatrix(GDL, &node->xform_block->mtx, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
                            if (node->vtx_buf != 0) {
                                gSPSegment(GDL, 2, node->vtx_buf);
                            } else {
                                gSPSegment(GDL, 2, node->item->vertices);
                            }
                            gSPDisplayList(GDL, node->item->dlist);
                            gSPPopMatrix(GDL, G_MTX_MODELVIEW);
                            node = node->next;
                        }
                        if (loaded == 2) {
                            gDPPipeSync(GDL);
                            gDPSetCycleType(GDL, G_CYC_1CYCLE);
                            if (view->shade_only != 0) {
                                gDPSetCombineLERP(GDL, 1, 0, SHADE, 0, 0, 0, SHADE, 0, 1, 0, SHADE, 0, 0, 0, SHADE, 0);
                            } else {
                                gDPSetCombineMode(GDL, G_CC_MODULATEIDECALA, G_CC_MODULATEIDECALA);
                            }
                            gSPTexture(GDL, 0x8000, 0x8000, 0, 0, G_ON);
                        }
                    }
                }
            }
            e++;
            mask <<= 1;
        }
        pass++;
    }
}

#undef GDL
#undef GDL2

/* Loads the h rows of w files listed at gTextureGrids[anim] (w, h, then the ids) after two
   tables of w * h words, the files' addresses and their handles. A file already seen in the same
   column of an earlier row shares that row's address and handle. Returns the next free address. */
s32 load_texture_grid(s32 addr, s32 **files_out, s32 **handles_out, s32 anim, DrawBlock *block) {
    u16 *p;
    u16 w;
    u16 h;
    s32 *handles;
    s32 *files;
    s32 size;
    s32 row;

    addr = (addr + 3) & ~3;
    if (anim < 0) {
        *files_out = NULL;
        *handles_out = NULL;
        return addr;
    }
    p = &gTextureGrids[anim];
    w = *p++;
    h = *p++;
    if (block != NULL) {
        block->tex_cols = w;
        block->tex_rows = h;
    }
    if (w == 0) {
        *files_out = NULL;
        *handles_out = NULL;
        return addr;
    }
    files = (s32 *) addr;
    row = 0;
    size = w * h * 4;
    *files_out = files;
    addr += size;
    handles = (s32 *) addr;
    *handles_out = handles;
    addr += size;
    while (row < h) {
        s32 col;

        col = 0;
        while (col < w) {
            u16 id;

            id = *p;
            if (id == 0x1835) {
                gEyeTexColumn = col;
            }
            if (row > 0) {
                s32 i = 0;

                while (i < row) {
                    s32 k;

                    k = w * (i + 1);
                    if (id == *(p - k)) {
                        *files = files[-k];
                        *handles = handles[-k];
                        goto next;
                    }
                    i++;
                }
            }
            addr = (addr + 7) & ~7;
            *files = addr;
            addr += Cd_read(*p, (void *) addr, 1, "T64");
            *handles = tex_entry_alloc(*files);
        next:
            p++;
            files++;
            handles++;
            col++;
        }
        row++;
    }
    return (addr + 7) & ~7;
}

/* load_texture_grid for two rows: the two files of a column share one handle, which blends them; a file
   both rows name is loaded once. Any other table goes to load_texture_grid. */
s32 load_texture_grid_two_rows(s32 addr, s32 **files_out, s32 **handles_out, s32 anim, DrawBlock *block) {
    u16 *p;
    u16 *q;
    u16 w;
    u16 h;
    s32 *handles;
    s32 *files;
    s32 col;

    addr = (addr + 3) & ~3;
    if (anim < 0) {
        *files_out = NULL;
        *handles_out = NULL;
        return addr;
    }
    p = &gTextureGrids[anim];
    w = *p++;
    h = *p++;
    if (h != 2) {
        return load_texture_grid(addr, files_out, handles_out, anim, block);
    }
    if (block != NULL) {
        block->tex_cols = w;
        block->tex_rows = h;
    }
    if (w == 0) {
        *files_out = NULL;
        *handles_out = NULL;
        return addr;
    }
    files = (s32 *) addr;
    *files_out = files;
    addr += w * 4;
    handles = (s32 *) addr;
    *handles_out = handles;
    addr += w * 4;
    q = p + w;
    col = 0;
    while (col < w) {
        s32 second;

        if (*p == *q) {
            addr = (addr + 7) & ~7;
            *files = addr;
            addr += Cd_read(*p, (void *) addr, 1, "T64");
            *handles = tex_entry_alloc(*files);
        } else {
            addr = (addr + 7) & ~7;
            *files = addr;
            addr += Cd_read(*p, (void *) addr, 1, "T64");
            addr = (addr + 7) & ~7;
            second = addr;
            addr += Cd_read(*q, (void *) addr, 1, "T64");
            *handles = tex_entry_alloc_pair(*files, second);
        }
        p++;
        q++;
        files++;
        handles++;
        col++;
    }
    return (addr + 7) & ~7;
}

/* Sets to -1 the texture index of every material of block's model that is past the width of grid anim (all
   of them when anim < 0) and returns how many. The largest index left is found and never used. */
s32 model_drop_tex_refs_past_grid(DrawBlock *block, s32 anim) {
    s32 max;
    s32 count;
    s32 n;
    s32 thr;
    ModelHeader *hdr;
    PartMesh *outer;

    max = 0;
    hdr = block->model;
    n = hdr->num_parts.w;
    outer = hdr->parts;
    count = 0;
    if (anim < 0) {
        thr = -1;
    } else {
        u16 *p = &gTextureGrids[anim];

        thr = *p;
    }
    while (n-- != 0) {
        SubMesh *inner;
        s32 m;

        inner = outer->items;
        m = outer->num_items;
        while (m-- != 0) {
            MeshMaterial *elem;

            elem = inner->material;
            if (elem->tex_index >= thr) {
                count++;
                elem->tex_index = -1;
            }
            if (max < elem->tex_index) {
                max = elem->tex_index;
            }
            inner++;
        }
        outer++;
    }
    return count;
}

void part_select_block_tex_row(DrawBlock *block, PARTS_W *part, s32 row) {
    if (row < block->tex_rows) {
        part->block.tex_files = block->tex_files + row * block->tex_cols;
        part->block.tex_handles = block->tex_handles + row * block->tex_cols;
    }
}

void part_select_tex_row(ENEMY_WORK *pEm, PARTS_W *part, s32 row) {
    if (row < pEm->block.tex_rows) {
        part->block.tex_files = pEm->block.tex_files + row * pEm->block.tex_cols;
        part->block.tex_handles = pEm->block.tex_handles + row * pEm->block.tex_cols;
    }
}
