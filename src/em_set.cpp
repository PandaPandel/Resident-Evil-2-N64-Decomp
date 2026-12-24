#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "enemy.h"
#include "inflater.h"
#include "main.h"
#include "model.h"
#include "player.h"
#include "ovl_entries.h"
#include "tm_rt.h"

u8 Emd_name[52] = "d:/bio2/room/emd/em000.emd";

u8 Emd_tim_name[52] = "d:/bio2/room/emd/em000.tim";

ROOM_ENEMY_TBL Room_100[] = {
    { 11686, 0, 2760, 1024, 0, 1, 0x10, 0, 0, 0 },
    { 13374, 0, -547, 1024, 0, 2, 0x10, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_102[] = {
    { -13918, -3600, -9937, 1024, 257, 2, 0x22, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_101[] = {
    { -23456, 0, -14444, 0, 0, 2, 0x48, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_202[] = {
    { -7356, 0, -16264, 3072, 0, 2, 0x4A, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_109[] = {
    { -14650, 0, -21020, 3072, 0, 2, 0x10, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_10B[] = {
    { -21660, -7200, -21216, 2208, 1282, 1, 0x22, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_110[] = {
    { -1788, 0, -6596, 1024, 0, 2, 0x10, 0, 0, 0 },
    { -25848, 0, -18646, 3072, 0, 3, 0x10, 0, 0, 0 },
    { -26188, 0, -3646, 3072, 0, 4, 0x10, 0, 0, 0 },
    { -13728, -9000, 14854, 3072, 0, 5, 0x22, 5, 0, 0 },
};

ROOM_ENEMY_TBL Room_117[] = {
    { 2800, -7200, -1900, 0, 0, 2, 0x10, 4, 0, 0 },
    { 2800, -7200, -2000, 0, 0, 3, 0x10, 4, 0, 0 },
    { 2800, -7200, -2000, 0, 0, 4, 0x10, 4, 0, 0 },
    { 2800, -7200, -2000, 0, 0, 5, 0x10, 4, 0, 0 },
    { 2800, -7200, -2000, 0, 0, 6, 0x10, 4, 0, 0 },
    { 2800, -7200, -2000, 0, 0, 7, 0x10, 4, 0, 0 },
    { 2800, -7200, -2000, 0, 0, 8, 0x10, 4, 0, 0 },
};

ROOM_ENEMY_TBL Room_700[] = {
    { -15910, 0, -3033, 1024, 0, 2, 0x22, 0, 0, 0 },
    { -15000, 0, -8900, 0, 0, 3, 0x22, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_702[] = {
    { -15000, 0, -19000, 0, 0, 2, 0x10, 0, 0, 0 },
    { -20000, 0, -18000, 0, 0, 3, 0x10, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_703[] = {
    { -2800, 0, -25000, 0, 0, 2, 0x10, 0, 0, 0 },
    { -16000, 0, -25000, 0, 0, 3, 0x10, 0, 0, 0 },
};

ROOM_ENEMY_TBL Room_705[] = {
    { 15159, 0, 8971, 2048, 0, 2, 0x10, 0, 0, 0 },
    { 15469, 0, 6339, 2048, 0, 3, 0x10, 0, 0, 0 },
    { 17607, 0, 4836, 2048, 0, 4, 0x10, 0, 0, 0 },
    { 17571, 0, 7100, 2048, 0, 5, 0x10, 0, 0, 0 },
    { 17722, 0, 9434, 2048, 0, 6, 0x10, 0, 0, 0 },
};

SET_EM_JMP Em_stbl_st1[] = {
    { 2, Room_100 },
    { 1, Room_101 },
    { 1, Room_102 },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 1, Room_109 },
    { 0, NULL },
    { 1, Room_10B },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 4, Room_110 },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, Room_117 },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
};

SET_EM_JMP Em_stbl_st2[] = {
    { 0, NULL },
    { 0, NULL },
    { 1, Room_202 },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
    { 0, NULL },
};

SET_EM_JMP Em_stbl_st7[] = {
    { 1, Room_700 },
    { 0, NULL },
    { 2, Room_702 },
    { 2, Room_703 },
    { 0, NULL },
    { 5, Room_705 },
};

SET_EM_JMP *Room_Enemy_tbl[] = {
    Em_stbl_st1,
    Em_stbl_st2,
    NULL,
    NULL,
    NULL,
    NULL,
    Em_stbl_st7,
    NULL,
};

u16 gEnemyFilesByKind[] = {
    0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE,
    0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE,
    0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE,
    0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE,
    0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x1686, 0x15EE, 0x15EE, 0x15EE,
    0x15EE, 0x15EE, 0x15EE, 0x15EE, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC,
    0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC,
    0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC,
    0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC,
    0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC,
    0x1682, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15EC, 0x15ED, 0x15ED, 0x15ED, 0x15ED,
    0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED,
    0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED,
    0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED,
    0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED,
    0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x1683, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED, 0x15ED,
    0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB,
    0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB,
    0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB,
    0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB,
    0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x1684, 0x15DB, 0x15DB, 0x15DB,
    0x15DB, 0x15DB, 0x15DB, 0x15DB, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC,
    0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC,
    0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC,
    0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC,
    0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC,
    0x1685, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DC, 0x15DD, 0x15DD, 0x15DD, 0x15DD,
    0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD,
    0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD,
    0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD,
    0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD,
    0x15DD, 0x15DD, 0x15DD, 0x15DD, 0, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD, 0x15DD,
    0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE,
    0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE,
    0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE,
    0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE,
    0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0x15DE, 0, 0x15DE, 0x15DE, 0x15DE,
    0x15DE, 0x15DE, 0x15DE, 0x15DE,
};

u8 gSabunEnemyKinds[] = {
    0x10, 0x22, 0x24, 0x28, 0x2B, 0x30, 0x31, 0x33, 0x34, 0x36, 0x40, 0x42, 0x44, 0x46, 0xFF, 0,
};

u16 gSabunFiles[] = {
    0x92F, 0x930, 0x930, 0x931, 0x932, 0x933, 0x934, 0x935, 0x936, 0x937, 0x938, 0x938,
    0x939, 0x939,
};

u8 gEnemyOverlaysSlot0[0x30] = {
    0xB, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0xC, 0xD, 0xE, 0xF, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B,
    0x1C, 0x1D, 0, 0x1E, 0x1F, 0, 0x20, 0x21, 0x22, 0, 0x23, 0x24, 0, 0, 0x25, 0x26,
};

u8 gEnemyOverlaysSlot1[0x30] = "'\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000()*+,-./0123456789\000:;\000<=>\000?@\000\000AB";

u8 *gEnemyOverlayTable[] = {
    gEnemyOverlaysSlot0,
    gEnemyOverlaysSlot1,
};

u8 gEnemyBinPath[] = {
    0x64, 0x3A, 0x2F, 0x62, 0x69, 0x6F, 0x32, 0x2F, 0x70, 0x72, 0x6F, 0x67, 0x2F, 0x65, 0x6D, 0x30,
    0x30, 0x5F, 0x30, 0x2E, 0x62, 0x69, 0x6E, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0,
};

// Carves Enemy_num 0x300-byte models out of pFree_work into pEnemy[1..].
void Enemy_work_set(void) {
    Global *pG = &G;
    u32 Mem_top;
    u32 i;
    u32 Em_num;
    u32 Size;

    Size = 0x300;
    Em_num = pG->Enemy_num;
    i = -1;
    Mem_top = pG->pFree_work;
    pG->pFree_work = Mem_top + Em_num * Size;
    do {
        Mem_top = (Mem_top + 8) & ~7;
        pG->pEnemy[i + 2] = (ENEMY_WORK *)Mem_top;
        ((ENEMY_WORK *)Mem_top)->Be_flg = 0;
        Mem_top += Size;
        i++;
        Em_num--;
    } while (Em_num != 0);
    pG->ppEnemy_end = &pG->pEnemy[i + 2];
}

/* Empty; the room loader calls it between Rbj_set and Em_init_move. */
void Em_set(void) {
}

/* Gives every submesh of block's model the number of its first vertex and takes room at addr for one
   0x10-byte record per vertex (vtx_buf); returns the next free address. */
s32 obj_alloc_part_records(DrawBlock *block, s32 addr) {
    s32 n;
    s32 start;
    s32 next;
    SubMesh *ent;
    s32 nents;
    s32 total;
    s32 nsubs;
    PartMesh *sub;

    next = addr;
    total = 0;
    start = 0;
    nsubs = block->model->num_parts.w;
    sub = block->model->parts;
    for (;;) {
        SubMesh *ents;

        if (--nsubs == -1) {
            break;
        }
        ents = sub->buf_items;
        if (ents != NULL) {
            nents = sub->num_items;
            ent = ents;
            while (--nents != -1) {
                ent->first_vertex = start;
                n = ent->num_vertices;
                ent++;
                total += n;
                start += n;
            }
        }
        sub++;
    }
    if (total > 0) {
        next = (next + 7) & ~7;
        block->vtx_buf = next;
        next += total * 0x10;
    } else {
        block->vtx_buf = 0;
    }
    return next;
}

/* Loads an object's data blocks at Mem_top, one after another, each 8-aligned, and records each block
   in the object (kinds 0x50..0x5A pick a variant from flags); returns the first address left free. */
s32 Emd_load(u32 Id, ENEMY_WORK *pEm, u32 Mem_top) {
    u16 *tbl;
    u32 Chg_id;
    s32 anim;
    s32 base;
    s32 idx;
    u16 i;

    Chg_id = pEm->Id;
    if (Chg_id >= 0x50 && Chg_id <= 0x5A) {
        if (Chg_id & 1) {
            if (Flg_ck(G.Zapping_flg, ZAPPING_FLG_CLAIRE_OUTFIT) != 0) {
                Chg_id = 0x59;
            }
        } else {
            if (Flg_ck(G.Zapping_flg, ZAPPING_FLG_LEON_STARS_OUTFIT) != 0) {
                Chg_id = 0x58;
            }
            if (Flg_ck(G.Zapping_flg, ZAPPING_FLG_LEON_BLACK_OUTFIT) != 0) {
                Chg_id = 0x5A;
            }
        }
    }
    idx = (Chg_id - 0x10) * 4 + 2;
    if (!(G.Status_flg & STATUS_CLAIRE)) {
        if (G.Player.Id == 0xE) {
            tbl = gEnemyFileIndex_PlayerE;
        } else {
            tbl = gEnemyFileIndex_Leon;
        }
    } else if (G.Player.Id >= 0xC && G.Player.Id <= 0xD) {
        tbl = gEnemyFileIndex_PlayerCD;
    } else {
        tbl = gEnemyFileIndex_Claire;
    }
    Mem_top = (Mem_top + 7) & ~7;
    anim = tbl[idx];
    base = tbl[idx + 1];
    pEm->block.model = (ModelHeader *)Mem_top;
    Mem_top += Cd_read(gEnemyFiles[base + 7], (void *)Mem_top, 0, "EMD");
    Mapping_tmd(pEm->block.model);
    Mem_top = obj_alloc_part_records(&pEm->block, Mem_top);
    model_drop_tex_refs_past_grid(&pEm->block, anim);
    if (Id == 0x1C || Id == 0x1F || Id == 0x1E || Id == 0x21 || Id == 0x22 || Id == 0x24) {
        gEyeTexColumn = -2;
    }
    if (anim >= 0) {
        if (Id == 0x4A) {
            Mem_top = load_texture_grid_two_rows(Mem_top, &pEm->block.tex_files, &pEm->block.tex_handles, anim,
                                                 &pEm->block);
        } else {
            Mem_top = load_texture_grid(Mem_top, &pEm->block.tex_files, &pEm->block.tex_handles, anim, &pEm->block);
        }
    } else {
        pEm->block.tex_files = NULL;
        pEm->block.tex_handles = NULL;
        pEm->block.tex_cols = 0;
        pEm->block.tex_rows = 0;
    }
    Mem_top = (Mem_top + 7) & ~7;
    pEm->block.prim_color = -1;
    pEm->pSeq_t_ptr = Mem_top;
    Mem_top = (asset_load_bitpacked(gEnemyFiles[base + 1], Mem_top) + 7) & ~7;
    pEm->pKan_t_ptr = Mem_top;
    Mem_top = (asset_load_composite(gEnemyFiles[base + 2], Mem_top) + 7) & ~7;
    pEm->pSub0_seq_t_ptr = Mem_top;
    Mem_top = (asset_load_bitpacked(gEnemyFiles[base + 3], Mem_top) + 7) & ~7;
    pEm->pSub0_kan_t_ptr = Mem_top;
    Mem_top = (asset_load_composite(gEnemyFiles[base + 4], Mem_top) + 7) & ~7;
    pEm->pSub1_seq_t_ptr = Mem_top;
    Mem_top = (asset_load_bitpacked(gEnemyFiles[base + 5], Mem_top) + 7) & ~7;
    pEm->pSub1_kan_t_ptr = Mem_top;
    Mem_top = (asset_load_composite(gEnemyFiles[base + 6], Mem_top) + 7) & ~7;
    for (i = 0; gSabunEnemyKinds[i] != 0xFF; i++) {
        if (pEm->Id == gSabunEnemyKinds[i]) {
            break;
        }
    }
    if (gSabunEnemyKinds[i] != 0xFF) {
        pEm->pSa_dat = Mem_top;
        Mem_top += asset_load_file_wrapper(gSabunFiles[i], (void *)Mem_top, 0, "SABUN");
        Mem_top = (Mem_top + 7) & ~7;
    } else {
        pEm->pSa_dat = 0;
    }
    return Mem_top;
}

/* Finds an object of the given kind: a free one (EM_BE_ACTIVE off) is reset and reused; else, if one exists at all,
   a new one is carved out of pFree_work into a free slot of pEnemy[2..] and set up as a copy of it. */
ENEMY_WORK *Set_enemy_work(u8 Id) {
    ENEMY_WORK *pMoto = NULL;
    Global *pG = &G;
    ENEMY_WORK **ppEm = pG->pEnemy;
    ENEMY_WORK *pEm;
    u32 Mem_top;
    s32 n;

    do {
        pEm = *ppEm;
        if (pEm->Id == Id) {
            if (!(pEm->Be_flg & EM_BE_ACTIVE)) {
                *(s32 *)&pEm->Routine_0 = 0;
                Init_Parts_work(pEm);
                pEm->Be_flg |= EM_BE_ACTIVE;
                pG->Enemy_num++;
                return pEm;
            }
            pMoto = pEm;
        }
        ppEm++;
    } while (ppEm != pG->ppEnemy_end);
    if (pMoto == NULL) {
        return NULL;
    }
    ppEm = &pG->pEnemy[2];
    n = 0x20;
    pEm = NULL;
    do {
        if (!((*ppEm)->Be_flg & EM_BE_ACTIVE)) {
            pEm = *ppEm;
            break;
        }
        ppEm++;
    } while (--n != 0);
    if (pEm == NULL) {
        return NULL;
    }
    if (ppEm >= pG->ppEnemy_end) {
        pG->ppEnemy_end = ppEm + 1;
    }
    Mem_top = pG->pFree_work;
    *ppEm = (ENEMY_WORK *) Mem_top;
    pG->Enemy_num++;
    pEm = (ENEMY_WORK *) Mem_top;
    pEm->pSa_dat = pMoto->pSa_dat;
    pEm->pSeq_t_ptr = pMoto->pSeq_t_ptr;
    pEm->pKan_t_ptr = pMoto->pKan_t_ptr;
    pEm->pSub0_seq_t_ptr = pMoto->pSub0_seq_t_ptr;
    pEm->pSub0_kan_t_ptr = pMoto->pSub0_kan_t_ptr;
    pEm->pSub1_seq_t_ptr = pMoto->pSub1_seq_t_ptr;
    pEm->pSub1_kan_t_ptr = pMoto->pSub1_kan_t_ptr;
    pEm->pRoom_seq_t_ptr = pMoto->pRoom_seq_t_ptr;
    pEm->pRoom_kan_t_ptr = pMoto->pRoom_kan_t_ptr;
    pEm->block.model = pMoto->block.model;
    pEm->Poly_rgb = 0x808080;
    pEm->Model_type = pMoto->Model_type;
    pEm->Clut = pMoto->Clut;
    pEm->Tpage = pMoto->Tpage;
    pEm->block.pTmd2 = (TMD_MEM *) ((u8 *) pEm->block.model + 0x1C);
    pEm->Id = pMoto->Id;
    pEm->Type = pMoto->Type;
    pEm->nFloor = pMoto->nFloor;
    pEm->Ground = pMoto->Ground;
    pEm->pTbefore_func = pMoto->pTbefore_func;
    pEm->pTafter_func = pMoto->pTafter_func;
    pEm->Sc_id = pMoto->Sc_id;
    pEm->Atd[0] = pMoto->Atd[0];
    *(AT_DATA *) &pEm->Atd[1].X = *(AT_DATA *) &pMoto->Atd[1].X;
    *(AT_DATA *) &pEm->Atd[2].X = *(AT_DATA *) &pMoto->Atd[2].X;
    pEm->Super_matrix = pMoto->Super_matrix;
    pEm->Super_vector = pMoto->Super_vector;
    pEm->pSuper = pMoto->pSuper;
    pEm->Old_x = pMoto->Old_x;
    pEm->Old_y = pMoto->Old_y;
    pEm->Old_z = pMoto->Old_z;
    pEm->Size = pMoto->Size;
    pEm->Em_set_flg = pMoto->Em_set_flg;
    pEm->nOba = pMoto->nOba;
    Mem_top = (s32) model_copy_for_obj(pMoto, pEm, (u8 *) pEm + 0x300);
    pEm->M.t.x = pMoto->M.t.x;
    pEm->M.t.y = pMoto->M.t.y;
    pEm->M.t.z = pMoto->M.t.z;
    pEm->Cdir.x = 0;
    pEm->Cdir.y = 0;
    pEm->Cdir.z = 0;
    pEm->M.m = gIdentityRotation;
    pEm->Be_flg = EM_BE_ACTIVE;
    pEm->Work_no = n;
    *(s32 *)&pEm->Routine_0 = 0;
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Status_flg = 0;
    pEm->Spd.b[6] = 0;
    pEm->Sce_flg = 0;
    pEm->Spl_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->Timer0 = 0;
    pEm->Timer1 = 0;
    pEm->Root_ck_cnt = pG->Enemy_num & 7;
    pEm->pTbefore_func = 0;
    pEm->pTafter_func = 0;
    pEm->pOn_om = NULL;
    Mem_top = PartsWork_link(pEm, PartsWork_set(pEm, (PARTS_W *) Mem_top), pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, (u8 *)pEm->pSa_dat);
    pG->pFree_work = Mem_top;
    return pEm;
}

/* Takes an enemy out of its slot: Be_flg 0, so nothing runs or draws it, and Enemy_num one less. */
void Kill_enemy_work(ENEMY_WORK *pEm) {
    pEm->Be_flg = 0;
    *(s32 *)&pEm->Routine_0 = 0;
    G.Enemy_num--;
}

/* Each entry of Em_ov_mtbl is one overlay's own routine (include/ovl_entries.h says which, and how the game picks
   the overlay); entries 0x1E and 0x29 share em2e's. Row 1 is the same routine in the second slot, 0xCB90 higher. */
void Em_move_tbl_set(void) {
    G.Em_bin_info[0].Id = 0xFF;
    G.Em_bin_info[1].Id = 0xFF;
    G.Em_ov_mtbl[0][0] = Em110;
    G.Em_ov_mtbl[0][1] = Em110;
    G.Em_ov_mtbl[0][2] = Em110;
    G.Em_ov_mtbl[0][3] = Em110;
    G.Em_ov_mtbl[0][4] = Em110;
    G.Em_ov_mtbl[0][5] = Em110;
    G.Em_ov_mtbl[0][6] = Em110;
    G.Em_ov_mtbl[0][7] = Em110;
    G.Em_ov_mtbl[0][8] = Em110;
    G.Em_ov_mtbl[0][9] = Em110;
    G.Em_ov_mtbl[0][0xA] = Em110;
    G.Em_ov_mtbl[0][0xB] = Em110;
    G.Em_ov_mtbl[0][0xC] = Em110;
    G.Em_ov_mtbl[0][0xD] = Em110;
    G.Em_ov_mtbl[0][0xE] = Em110;
    G.Em_ov_mtbl[0][0xF] = Em110;
    G.Em_ov_mtbl[0][0x10] = Em120;
    G.Em_ov_mtbl[0][0x11] = Em121;
    G.Em_ov_mtbl[0][0x12] = Em122;
    G.Em_ov_mtbl[0][0x13] = Em123;
    G.Em_ov_mtbl[0][0x14] = Em124;
    G.Em_ov_mtbl[0][0x15] = Em125;
    G.Em_ov_mtbl[0][0x16] = Em126;
    G.Em_ov_mtbl[0][0x17] = Em127;
    G.Em_ov_mtbl[0][0x18] = Em128;
    G.Em_ov_mtbl[0][0x19] = Em129;
    G.Em_ov_mtbl[0][0x1A] = Em12a;
    G.Em_ov_mtbl[0][0x1B] = Em12b;
    G.Em_ov_mtbl[0][0x1C] = Em12c;
    G.Em_ov_mtbl[0][0x1D] = Em12d;
    G.Em_ov_mtbl[0][0x1E] = Em12e;
    G.Em_ov_mtbl[0][0x1F] = Em12f;
    G.Em_ov_mtbl[0][0x20] = Em130;
    G.Em_ov_mtbl[0][0x21] = Em131;
    G.Em_ov_mtbl[0][0x23] = Em133;
    G.Em_ov_mtbl[0][0x24] = Em134;
    G.Em_ov_mtbl[0][0x26] = Em136;
    G.Em_ov_mtbl[0][0x27] = Em137;
    G.Em_ov_mtbl[0][0x28] = Em138;
    G.Em_ov_mtbl[0][0x29] = Em12e;
    G.Em_ov_mtbl[0][0x2A] = Em13a;
    G.Em_ov_mtbl[0][0x2B] = Em13b;
    G.Em_ov_mtbl[0][0x2E] = Em13e;
    G.Em_ov_mtbl[0][0x2F] = Em13f;
    G.Em_ov_mtbl[1][0] = Em110_slot1;
    G.Em_ov_mtbl[1][1] = Em110_slot1;
    G.Em_ov_mtbl[1][2] = Em110_slot1;
    G.Em_ov_mtbl[1][3] = Em110_slot1;
    G.Em_ov_mtbl[1][4] = Em110_slot1;
    G.Em_ov_mtbl[1][5] = Em110_slot1;
    G.Em_ov_mtbl[1][6] = Em110_slot1;
    G.Em_ov_mtbl[1][7] = Em110_slot1;
    G.Em_ov_mtbl[1][8] = Em110_slot1;
    G.Em_ov_mtbl[1][9] = Em110_slot1;
    G.Em_ov_mtbl[1][0xA] = Em110_slot1;
    G.Em_ov_mtbl[1][0xB] = Em110_slot1;
    G.Em_ov_mtbl[1][0xC] = Em110_slot1;
    G.Em_ov_mtbl[1][0xD] = Em110_slot1;
    G.Em_ov_mtbl[1][0xE] = Em110_slot1;
    G.Em_ov_mtbl[1][0xF] = Em110_slot1;
    G.Em_ov_mtbl[1][0x10] = Em120_slot1;
    G.Em_ov_mtbl[1][0x11] = Em121_slot1;
    G.Em_ov_mtbl[1][0x12] = Em122_slot1;
    G.Em_ov_mtbl[1][0x13] = Em123_slot1;
    G.Em_ov_mtbl[1][0x14] = Em124_slot1;
    G.Em_ov_mtbl[1][0x15] = Em125_slot1;
    G.Em_ov_mtbl[1][0x16] = Em126_slot1;
    G.Em_ov_mtbl[1][0x17] = Em127_slot1;
    G.Em_ov_mtbl[1][0x18] = Em128_slot1;
    G.Em_ov_mtbl[1][0x19] = Em129_slot1;
    G.Em_ov_mtbl[1][0x1A] = Em12a_slot1;
    G.Em_ov_mtbl[1][0x1B] = Em12b_slot1;
    G.Em_ov_mtbl[1][0x1C] = Em12c_slot1;
    G.Em_ov_mtbl[1][0x1D] = Em12d_slot1;
    G.Em_ov_mtbl[1][0x1E] = Em12e_slot1;
    G.Em_ov_mtbl[1][0x1F] = Em12f_slot1;
    G.Em_ov_mtbl[1][0x20] = Em130_slot1;
    G.Em_ov_mtbl[1][0x21] = Em131_slot1;
    G.Em_ov_mtbl[1][0x23] = Em133_slot1;
    G.Em_ov_mtbl[1][0x24] = Em134_slot1;
    G.Em_ov_mtbl[1][0x26] = Em136_slot1;
    G.Em_ov_mtbl[1][0x27] = Em137_slot1;
    G.Em_ov_mtbl[1][0x28] = Em138_slot1;
    G.Em_ov_mtbl[1][0x29] = Em12e_slot1;
    G.Em_ov_mtbl[1][0x2A] = Em13a_slot1;
    G.Em_ov_mtbl[1][0x2B] = Em13b_slot1;
    G.Em_ov_mtbl[1][0x2E] = Em13e_slot1;
    G.Em_ov_mtbl[1][0x2F] = Em13f_slot1;
}

/* Inflates src_entry's block when its stored size differs from the packed span (as
   rom_inflate does), else hands it to dma_read_rom_args_swapped; returns how many bytes that gave, or 0. */
s32 overlay_load_entry_data(OverlayRecord *src_entry, OverlayRecord *dst_entry) {
    if (src_entry->size != 0) {
        if (src_entry->size != src_entry->end - src_entry->start) {
            Inflater inflater(gBgDepthImage);

            inflater.inflate_all(src_entry->rom, (void *) dst_entry->start, src_entry->size);
            return inflater.z.total_out;
        }
        dma_read_rom_args_swapped(src_entry->rom, (void *)src_entry->start, src_entry->size);
    }
    return 0;
}

/* Takes one of the two slots of Em_bin_info for a kind (kinds 0x10 to 0x1F count as 0x10), points
   Em_move_tbl at that slot's routine and loads the kind's data, patching it when the slot is the second. */
void Em_bin_load(u32 Id) {
    Global *pG = &G;
    u32 nEm;
    s32 slot;
    OverlayRecord *first;
    OverlayRecord *second;
    s32 count;
    s32 i;
    s32 at;
    s32 base;

    if (pG->Em_ov_mtbl[0][Id - 0x10] == NULL) {
        return;
    }
    nEm = Id;
    if (Id >= 0x10 && Id < 0x20) {
        nEm = 0x10;
    }
    if (nEm == 0x10) {
        for (slot = 1; slot >= 0; slot--) {
            if (pG->Em_bin_info[slot].Id == nEm) {
                pG->Em_bin_info[slot].Use = 1;
                pG->Em_move_tbl[Id - 0x10] = pG->Em_ov_mtbl[slot][Id - 0x10];
                return;
            }
        }
        if (pG->Em_bin_info[1].Use == 0) {
            slot = 1;
        } else if (pG->Em_bin_info[0].Use == 0) {
            slot = 0;
        }
    } else {
        for (slot = 0; slot < 2; slot++) {
            if (pG->Em_bin_info[slot].Id == nEm) {
                pG->Em_bin_info[slot].Use = 1;
                return;
            }
        }
        if (pG->Em_bin_info[0].Use == 0) {
            slot = 0;
        } else if (pG->Em_bin_info[1].Use == 0) {
            slot = 1;
        }
    }
    pG->Em_bin_info[slot].Use = 1;
    pG->Em_bin_info[slot].Id = nEm;
    pG->Em_move_tbl[Id - 0x10] = pG->Em_ov_mtbl[slot][Id - 0x10];
    if (nEm == 0x39) {
        nEm = 0x2E;
    }
    first = get_overlay_table_entry(gEnemyOverlayTable[0][nEm - 0x10]);
    if (slot == 0) {
        overlay_load_entry_data(first, first);
        return;
    }
    second = get_overlay_table_entry(gEnemyOverlayTable[slot][nEm - 0x10]);
    if (second->end != second->start) {
        overlay_load_entry_data(first, second);
        dma_read_rom_args_swapped(second->rom, (void *) gBgDepthImage, second->size);
        at = 0;
        count = second->size >> 2;
        base = gBgDepthImage;
        for (i = 0; i < count; i++) {
            at += *(u16 *) (base + i * 4);
            *(u8 *) (second->start + at) = *(u8 *) (base + i * 4 + 2);
        }
    }
}
