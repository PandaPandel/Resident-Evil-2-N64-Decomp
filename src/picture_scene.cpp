#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "monitor.h"
#include "movie.h"
#include "room.h"
#include "sched.h"
#include "snd.h"

static u32 gPictureSceneSavedScreenMode;
static u8 gPictureSceneUnused[0x30]; /* not read anywhere: this file's or a movie file's */

void picture_scene_init(void);
void picture_scene_fade_out(void);
void picture_scene_draw_tiles(void);

typedef struct PictureTile {
    /* 0x0 */ u8 draw_flags;
    /* 0x1 */ u8 kind;
    /* 0x2 */ u8 pad2;
    /* 0x3 */ u8 image_no;
    /* 0x4 */ u8 pad4[4];
    /* 0x8 */ s32 color; /* colour */
} PictureTile; /* size = 0xC */

typedef struct PictureTileImage {
    /* 0x0 */ u16 tpage; /* tpage */
    /* 0x2 */ u8 pad2[2];
    /* 0x4 */ u8 u; /* u */
    /* 0x5 */ u8 v; /* v */
    /* 0x6 */ u8 tex_w; /* u size */
    /* 0x7 */ u8 tex_h; /* v size */
    /* 0x8 */ u8 w; /* w */
    /* 0x9 */ u8 h; /* h */
} PictureTileImage; /* size = 0xA */

void picture_scene_skip_fade(void);
void picture_scene_exit(void);
void picture_scene_fade_in(void);
void picture_scene_fade_idle_nop(void);
void picture_scene_script_a(void);
void picture_scene_script_b0(void);
void picture_scene_script_b1(void);

void (*gPictureSceneFadeFuncs[])(void) = {
    picture_scene_fade_in,
    picture_scene_fade_idle_nop,
    picture_scene_fade_out,
    picture_scene_exit,
};

void (*gPictureSceneScripts[])(void) = {
    picture_scene_script_a,
    picture_scene_script_a,
    picture_scene_script_b0,
    picture_scene_script_b1,
    picture_scene_skip_fade,
};

PictureTileImage gPictureSceneTileImages[] = {
    { 5, { 0x78, 0 }, 0, 0, 0xA0, 0xA0, 0xA0, 0xA0 },
    { 6, { 0x78, 0 }, 0x20, 0, 0x9F, 0xA0, 0xA0, 0xA0 },
    { 7, { 0x78, 0 }, 0x40, 0, 0xA0, 0xA0, 0xA0, 0xA0 },
    { 8, { 0x78, 0 }, 0x60, 0, 0x9F, 0xA0, 0xA0, 0xA0 },
    { 0x15, { 0x78, 0xC0 }, 0, 0, 0xBD, 0xBE, 0xC8, 0xC8 },
    { 0xA, { 0x78, 0x40 }, 0, 0, 0xA0, 0xA0, 0xA0, 0xA0 },
    { 0xA, { 0x78, 0x40 }, 0, 0xA0, 0x9F, 0x50, 0xA0, 0xA0 },
    { 0xB, { 0x78, 0x40 }, 0x20, 0, 0xA0, 0xA0, 0xA0, 0xA0 },
    { 0xB, { 0x78, 0x40 }, 0x20, 0xA0, 0x9F, 0x50, 0xA0, 0x50 },
    { 0x16, { 0x79, 0 }, 0, 0, 0xBD, 0xBE, 0x14, 0x14 },
    { 0xC, { 0x78, 0x80 }, 0x40, 0, 0xA0, 0xA0, 0xA0, 0xA0 },
    { 0xC, { 0x78, 0x80 }, 0x40, 0xA0, 0xA0, 0x50, 0xA0, 0x50 },
    { 0xD, { 0x78, 0x80 }, 0x60, 0, 0x9F, 0xA0, 0xA0, 0xA0 },
    { 0xD, { 0x78, 0x80 }, 0x60, 0xA0, 0x9F, 0x50, 0xA0, 0x50 },
    { 0x18, { 0x79, 0x40 }, 0, 0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x18, { 0x79, 0x40 }, 0, 0x20, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x18, { 0x79, 0x40 }, 0, 0x40, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x18, { 0x79, 0x40 }, 0, 0x60, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x18, { 0x79, 0x40 }, 0, 0x80, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x18, { 0x79, 0x40 }, 0, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x18, { 0x79, 0x40 }, 0, 0xC0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x20, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x40, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x60, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x80, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x20, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x40, 0xFF, 0x10, 0xFF, 0x10 },
    { 0x19, { 0x79, 0x40 }, 0, 0x50, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0x70, 0xFF, 0x10, 0xFF, 0x10 },
    { 0x19, { 0x79, 0x40 }, 0, 0x80, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0xA0, 0xFF, 0x20, 0xFF, 0x20 },
    { 0x19, { 0x79, 0x40 }, 0, 0xC0, 0xFF, 0x10, 0xFF, 0x10 },
    { 0x19, { 0x79, 0x40 }, 0, 0xD0, 0xFF, 0x10, 0xFF, 0x10 },
};

PictureTile gPictureSceneTiles_A[] = {
    { 6, 0x10, 0x10, 0, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x10, 0x10, 0, { 0, 32, 0, 180 }, 0x00000000 },
    { 0, 0, 0x20, 0, { 0, 0, 0, 10 }, 0x00000000 },
    { 0, 0, 0x20, 1, { 0, 160, 0, 10 }, 0x00000000 },
    { 0, 0, 0x20, 2, { 0, 0, 0, 170 }, 0x00000000 },
    { 0, 0, 0x20, 3, { 0, 160, 0, 170 }, 0x00000000 },
    { 6, 0x11, 0x10, 1, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x11, 0x10, 1, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x12, 0x10, 2, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x12, 0x10, 2, { 0, 32, 0, 180 }, 0x00000000 },
    { 0, 0x20, 0x15, 4, { 0, 160, 0, 120 }, 0x00000000 },
    { 0, 1, 0x20, 5, { 0, 0, 0, 0 }, 0x00000000 },
    { 0, 1, 0x20, 6, { 0, 0, 0, 160 }, 0x00000000 },
    { 0, 1, 0x20, 7, { 0, 160, 0, 0 }, 0x00000000 },
    { 0, 1, 0x20, 8, { 0, 160, 0, 160 }, 0x00000000 },
    { 6, 0x13, 0x10, 3, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x13, 0x10, 3, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x14, 0x10, 4, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x14, 0x10, 4, { 0, 32, 0, 180 }, 0x00000000 },
    { 0, 0x20, 0x15, 9, { 0, 160, 0, 120 }, 0x00000000 },
    { 0, 2, 0x20, 0xA, { 0, 0, 0, 0 }, 0x00000000 },
    { 0, 2, 0x20, 0xB, { 0, 0, 0, 160 }, 0x00000000 },
    { 0, 2, 0x20, 0xC, { 0, 160, 0, 0 }, 0x00000000 },
    { 0, 2, 0x20, 0xD, { 0, 160, 0, 160 }, 0x00000000 },
    { 6, 0x15, 0x10, 5, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x15, 0x10, 5, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x16, 0x10, 6, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x16, 0x10, 6, { 0, 32, 0, 180 }, 0x00000000 },
};

PictureTile gPictureSceneTiles_B0[] = {
    { 6, 0x10, 0x10, 7, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x10, 0x10, 7, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x11, 0x10, 8, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x11, 0x10, 8, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x12, 0x10, 9, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x12, 0x10, 9, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x13, 0x10, 0xA, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x13, 0x10, 0xA, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x14, 0x10, 0xB, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x14, 0x10, 0xB, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x15, 0x10, 0xC, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x15, 0x10, 0xC, { 0, 32, 0, 180 }, 0x00000000 },
};

PictureTile gPictureSceneTiles_B1[] = {
    { 6, 0x10, 0x10, 0xD, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x10, 0x10, 0xD, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x11, 0x10, 0xE, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x11, 0x10, 0xE, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x12, 0x10, 0xF, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x12, 0x10, 0xF, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x13, 0x10, 0x10, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x13, 0x10, 0x10, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x14, 0x10, 0x11, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x14, 0x10, 0x11, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x15, 0x10, 0x12, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x15, 0x10, 0x12, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x16, 0x10, 0x13, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x16, 0x10, 0x13, { 0, 32, 0, 180 }, 0x00000000 },
    { 6, 0x17, 0x10, 0x14, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x17, 0x10, 0x14, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x18, 0x10, 0x15, { 0, 32, 0, 196 }, 0x00000000 },
    { 6, 0x18, 0x10, 0x15, { 0, 32, 0, 196 }, 0x00000000 },
};

u16 gPictureSceneImageFiles[] = {
    0x15B4, 0x15B5, 0x15B6, 0x15B7, 0x15B8, 0x15B4, 0x15B5, 0x15B9, 0x15BA, 0x15BB,
};

TexImageHeader gPictureSceneBlankTim;
TexImageHeader gPictureSceneTim_0;
TexImageHeader gPictureSceneTim_1;
TexImageHeader gPictureSceneTim_2;
TexImageHeader gPictureSceneTim_3;
TexImageHeader gPictureSceneTim_4;
TexImageHeader gPictureSceneTileTim_1;
TexImageHeader gPictureSceneTileTim_0;
TexImageHeader gPictureSceneTileTim;
u8 gPictureSceneUnusedWord[4];
u8 gPictureSceneFadeFlags;
u8 gPictureSceneCanSkip;
s8 gPictureSceneFadeState;
u8 gPictureSceneFadeNo;
u8 gPictureSceneSkipState;
u16 gPictureSceneStep;
u16 gPictureSceneUnusedStepDelay;
s16 gPictureSceneUnusedStep;
u16 gPictureSceneZoomDelay;
s16 gPictureSceneZoomStep;
s16 gPictureSceneTileCount;
s16 gPictureSceneTimer;
u16 gPictureSceneScriptNo;
u16 gPictureSceneNextScript;
u32 gPictureSceneTileMask;
s32 gPictureSceneFrameCount;
PictureTile *gPictureSceneTiles;
POLY_FT4 gPictureSceneTilePrims[2][32];

/* The task of an ending's picture scene: sets it up, then each frame runs its fade state, its script and its tiles.
   After 400 frames Start (PADD_START) skips it. */
void picture_scene_task(void) {
    u16 saved;

    saved = G.Stage_no;
    gPictureSceneSavedScreenMode = screen_get_mode();
    G.Stage_no = -1;
    snd_select_voice_table();
    G.Stage_no = saved;
    picture_scene_init();
    sched_hold_frame_ticks(1);
    for (;;) {
        if ((u32) gPictureSceneFrameCount > 400 && gPictureSceneCanSkip != 0 && (G.Padd1 & PADD_START)) {
            if (gPictureSceneSkipState == 0) {
                gPictureSceneSkipState = 1;
                if (G.Status_flg & STATUS_VOICE) {
                    voice_stop();
                }
                Snd_bgm_fade_ON(90, 24);
                gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
                Main.fades[3].Add = 1;
                gPictureSceneFadeNo = 0;
                gPictureSceneFadeFlags = 0;
                picture_scene_fade_out();
                gPictureSceneFadeNo = 3;
                gPictureSceneFadeFlags = 0;
                picture_scene_fade_out();
                gPictureSceneTimer = 0;
                switch (gPictureSceneNextScript = gPictureSceneScriptNo) {
                case 0:
                case 1:
                    gPictureSceneStep = 6;
                    break;
                case 2:
                    gPictureSceneStep = 7;
                    break;
                case 3:
                    gPictureSceneStep = 10;
                    break;
                }
                gPictureSceneScriptNo = 4;
            }
            if (gPictureSceneSkipState == 2) {
                gPictureSceneScriptNo = gPictureSceneNextScript = 4;
                gPictureSceneSkipState = 3;
                gPictureSceneFadeState = 3;
            }
        }
        gPictureSceneFadeFuncs[(u8) gPictureSceneFadeState]();
        gPictureSceneScripts[gPictureSceneScriptNo]();
        picture_scene_draw_tiles();
        if (++gPictureSceneFrameCount == -1) {
            gPictureSceneFrameCount = 401;
        }
        Task_sleep(1);
    }
}

void picture_scene_skip_fade(void) {
    PictureTile *p = gPictureSceneTiles;
    u32 i = 0;

    do {
        if (p->kind & TILE_KIND_OFF) {
            p->draw_flags = 0;
        }
        i++;
        p++;
    } while (i < gPictureSceneTileCount);
    if (gPictureSceneSkipState == 1) {
        gPictureSceneFrameCount = 0;
        if (Fade_rtn == 0 && (Fade_status(0) != 0 || Main.fades[0].Kido == 0x7FFF)) {
            gPictureSceneTileMask = 0;
            picture_scene_set_tiles(0, 1);
            gPictureSceneSkipState = 2;
            gPictureSceneTimer = 90;
            gPictureSceneScriptNo = gPictureSceneNextScript;
        }
    }
}

// Sets the scene up: clears the blank picture, picks the script by Save_area and Status_flg, then loads that
// script's music, pictures and tiles.
void picture_scene_init(void) {
    s32 unused[4];
    u16 id;
    u8 *p;
    s32 end;
    s32 keep;

    p = gWorkHeap + 0x3B800;
    gBootHeapStart = gDepthBuffer;
    Task_sleep(1);
    p = (u8 *) (((s32) p + 0xF) & ~0xF);
    gPictureSceneBlankTim.texels = p;
    while ((u32) p < (u32) (gWorkHeap + 0x4E400)) {
        *p = 0;
        p++;
    }
    p = (u8 *) (((s32) p + 0xF) & ~0xF);
    gPictureSceneBlankTim.palettes = p;
    while ((u32) p < (u32) (gWorkHeap + 0x4E600)) {
        *p = 0;
        p++;
    }
    gPictureSceneBlankTim.height = 320;
    gPictureSceneBlankTim.width = 320;
    gPictureSceneBlankTim.num_colors = 240;
    gPictureSceneBlankTim.num_palettes = 1;
    {
        u8 fill[5] = { 0 };
        u8 five[5] = { 5, 10, 21, 24, 24 };

        Task_suspend(0);
        Bg_set_mode(2, 1);
        G.Status_flg |= STATUS_SCENE;
        SetGeomScreen(0xD0);
        Main.vsync_wait = 0;
        gPictureSceneCanSkip = 1;
        gPictureSceneFadeNo = 0;
        gPictureSceneFadeState = 1;
        gPictureSceneStep = 0;
        gPictureSceneTimer = 0;
        gPictureSceneTileMask = 0;
        gPictureSceneUnusedStepDelay = 0;
        gPictureSceneZoomDelay = 0;
        gPictureSceneSkipState = 0;
        gPictureSceneFrameCount = 0;
        gPictureSceneFadeFlags = 0;
        select_video_mode(0);
        Task_sleep(1);
        if (G.System_flg & SYS_NEW_GAME) {
            if (G.System_flg & SYS_4TH_SURVIVOR) {
                gPictureSceneFadeState = 3;
                gPictureSceneScriptNo = 4;
            } else if (G.Status_flg & STATUS_CLAIRE) {
                if (G.Status_flg & STATUS_SCENARIO_B) {
                    gPictureSceneScriptNo = 3;
                } else {
                    gPictureSceneScriptNo = 1;
                }
            } else if (G.Status_flg & STATUS_SCENARIO_B) {
                gPictureSceneScriptNo = 2;
            } else {
                gPictureSceneScriptNo = 0;
            }
        } else if (G.System_flg & SYS_4TH_SURVIVOR) {
            gPictureSceneFadeState = 3;
            gPictureSceneScriptNo = 4;
        } else {
            id = G.Save_area - 15;
            switch (id) {
            case 0:
                if (G.Status_flg & STATUS_CLAIRE) {
                    gPictureSceneScriptNo = 1;
                } else {
                    gPictureSceneScriptNo = 0;
                }
                break;
            case 1:
                if (G.Status_flg & STATUS_CLAIRE) {
                    gPictureSceneScriptNo = 3;
                } else {
                    gPictureSceneScriptNo = 2;
                }
                break;
            default:
                picture_scene_exit();
                break;
            }
        }
        G.Cclut = 0;
        id = 0;
        switch (gPictureSceneScriptNo) {
        case 0:
        case 1:
            keep = G.pFree_work;
            id = 0x2BFF;
            pBgm = (BgmPair *)&id;
            Seq_ctr[0].Ctrl = 0;
            Seq_ctr[0].Vol.left = 100;
            Seq_ctr[0].Vol.right = 100;
            G.pFree_work = gRoomHeap + 0x52C38;
            Snd_bgm_main();
            G.pFree_work = keep;
            gPictureSceneTileCount = 0x1C;
            gPictureSceneTiles = gPictureSceneTiles_A;
            tim_load(gRoomHeap, &gPictureSceneTim_0, gPictureSceneImageFiles[0], 0);
            tim_load(gRoomHeap + 0xF230, &gPictureSceneTim_1, gPictureSceneImageFiles[1], 0);
            tim_load(gRoomHeap + 0x255A8, &gPictureSceneTim_2, gPictureSceneImageFiles[2], 0);
            tim_load(gRoomHeap + 0x347D8, &gPictureSceneTim_3, gPictureSceneImageFiles[3], 0);
            tim_load(gRoomHeap + 0x43A08, &gPictureSceneTim_4, gPictureSceneImageFiles[4], 0);
            break;
        case 2:
            keep = G.pFree_work;
            id = 0x2CFF;
            pBgm = (BgmPair *)&id;
            Seq_ctr[0].Ctrl = 0;
            Seq_ctr[0].Vol.left = 100;
            Seq_ctr[0].Vol.right = 100;
            G.pFree_work = gRoomHeap;
            Snd_bgm_main();
            G.pFree_work = keep;
            gPictureSceneTileCount = 12;
            gPictureSceneTiles = gPictureSceneTiles_B0;
            tim_load(gRoomHeap, &gPictureSceneTim_0, gPictureSceneImageFiles[8], 0);
            tim_load(gRoomHeap + 0xF230, &gPictureSceneTim_1, gPictureSceneImageFiles[9], 0);
            break;
        case 3:
            G.Cclut = -1;
            G.Ctpage = five[4];
            Task_sleep(1);
            keep = G.pFree_work;
            id = 0x2CFF;
            pBgm = (BgmPair *)&id;
            Seq_ctr[0].Ctrl = 0;
            Seq_ctr[0].Vol.left = 100;
            Seq_ctr[0].Vol.right = 100;
            G.pFree_work = gRoomHeap + 0x52C38;
            Snd_bgm_main();
            G.pFree_work = keep;
            gPictureSceneTileCount = 18;
            gPictureSceneTiles = gPictureSceneTiles_B1;
            tim_load(gRoomHeap, &gPictureSceneTim_0, gPictureSceneImageFiles[7], 0);
            tim_load(gRoomHeap + 0xF230, &gPictureSceneTim_1, gPictureSceneImageFiles[9], 0);
            break;
        }
        end = tim_load((s32) (gWorkHeap + 0x3B800), &gPictureSceneTileTim_0, 0x15BC, 1);
        tim_load((end + 7) & ~7, &gPictureSceneTileTim_1, 0x15BD, 1);
        gPictureSceneTileTim = gPictureSceneTileTim_0;
        gBootHeapStart = 0;
        gPictureSceneTim_0.texels -= 0x1E00;
        gPictureSceneTim_1.texels -= 0x1E00;
        gPictureSceneTim_2.texels -= 0x1E00;
        gPictureSceneTim_3.texels -= 0x1E00;
        gPictureSceneTim_4.texels -= 0x1E00;
    }
}

void picture_scene_exit(void) {
    u16 empty;
    s32 wait;
    MAIN_WORK *snd = &Main;
    Global *g;

    gBootHeapStart = gBgDepthImage;
    for (;;) {
        wait = 0;
        if (Fade_status(0) == 0 && snd->fades[0].Kido != 0x7FFF) {
            wait = Fade_status(3) == 0;
        }
        if (!wait) {
            break;
        }
        Task_sleep(1);
    }
    sched_hold_frame_ticks(0);
    Task_sleep(1);
    g = &G;
    if (g->Status_flg & STATUS_VOICE) {
        voice_stop();
    }
    empty = 0xFFFF; /* an empty 0xFFFF-ended list */
    pBgm = (BgmPair *)&empty;
    Snd_bgm_main();
    Snd_sys_Allvoff();
    g->Status_flg &= ~STATUS_SCENE;
    Bg_set_mode(2, 1);
    bg_reset_screens();
    select_video_mode(0xC);
    Main.fades[3].Add = 0;
    Main.fades[3].Kido = -1;
    Snd_bgm_ctr(0x01007800);
    gVoiceVolume = 0x78;
    Task_signal(0);
    Task_exit();
}

void picture_scene_fade_in(void) {
    if (gPictureSceneFadeFlags & PICTURE_FADE_IN) {
        if (Fade_status(gPictureSceneFadeNo) != 0) {
            gPictureSceneFadeState = 1;
            gPictureSceneFadeFlags ^= PICTURE_FADE_IN;
        }
    } else {
        Fade_set(gPictureSceneFadeNo | FADE_BLACK, -0x100, FADE_ALL, 1);
        gPictureSceneFadeState = 0;
        gPictureSceneFadeFlags |= PICTURE_FADE_IN;
        Bg_set_mode(5, 0);
    }
}

/* picture_scene_fade_in's opposite: fades out, then the flags choose the next fade state. */
void picture_scene_fade_out(void) {
    u8 flags;

    if (Main.fades[gPictureSceneFadeNo].Kido != 0x7FFF && (u16)Main.fades[gPictureSceneFadeNo].Kido != 0x8000 &&
        Main.fades[gPictureSceneFadeNo].Add != 0x100) {
        if (gPictureSceneFadeFlags & PICTURE_FADE_OUT) {
            if (Fade_status(gPictureSceneFadeNo) != 0) {
                flags = gPictureSceneFadeFlags;
                gPictureSceneFadeFlags = flags & 0xFD; /* PICTURE_FADE_OUT off */
                if (flags & PICTURE_FADE_THEN_EXIT) {
                    gPictureSceneFadeState = 3;
                    gPictureSceneTileMask = 0;
                    picture_scene_set_tiles(0, 1);
                } else {
                    if (flags & PICTURE_FADE_THEN_IDLE) {
                        gPictureSceneFadeState = 1;
                    } else {
                        gPictureSceneFadeState = 0;
                    }
                    gPictureSceneFadeFlags &= ~PICTURE_FADE_THEN_IDLE;
                }
                Bg_set_mode(5, 0);
            }
        } else {
            Fade_set(gPictureSceneFadeNo | FADE_BLACK, 0x100, FADE_ALL, 1);
            gPictureSceneFadeState = 2;
            gPictureSceneFadeFlags |= PICTURE_FADE_OUT;
        }
    }
}

void picture_scene_fade_idle_nop(void) {

}

// The script of scenes 0 and 1: each step waits on gPictureSceneTimer, then plays voices, changes the picture
// and the tiles, and fades.
void picture_scene_script_a(void) {
    switch (gPictureSceneStep) {
    case 0:
        fade_set_color_rect_first(3, 0, 0xFFFF, 0);
        Snd_bgm_ctr(0x01006B00);
        gVoiceVolume = 0x6B;
        gPictureSceneTimer = 0;
        gPictureSceneStep = 1;
        gPictureSceneFadeNo = 3;
        break;
    case 1:
        if ((u16)gPictureSceneTimer == 0xF0) {
            bg_set_image(1, 2, &gPictureSceneTim_0);
            bg_set_image(0, 2, &gPictureSceneBlankTim);
            picture_scene_fade_in();
        }
        if ((u16)gPictureSceneTimer == 0x1A4) {
            Xa_play(1, 1);
        }
        if ((u16)gPictureSceneTimer == 0x1AE) {
            gPictureSceneTileMask = 3;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 1);
        }
        if ((u16)gPictureSceneTimer == 0x319) {
            gPictureSceneTileMask = 3;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x337) {
            gPictureSceneTim_0.texels = gRoomHeap + 0xF230;
            bg_set_image(0, 2, &gPictureSceneTim_0);
            picture_scene_fade_out();
            gPictureSceneFadeNo = 0;
            picture_scene_fade_in();
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            gPictureSceneTileMask = 0x3C;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x12, 0);
            gPictureSceneStep = 2;
            gPictureSceneTimer = 0;
        }
        break;
    case 2:
        if (!(gPictureSceneTimer & 0xF)) {
            gPictureSceneTim_1.texels += 0x140;
            bg_set_image(0, 2, &gPictureSceneTim_1);
        }
        if ((u16)gPictureSceneTimer == 0x40) {
            Xa_play(1, 2);
        }
        if ((u16)gPictureSceneTimer == 0x4A) {
            gPictureSceneTileMask = 0xC0;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x15D) {
            gPictureSceneTileMask = 0xC0;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x167) {
            gPictureSceneTileMask = 0x300;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x36B) {
            gPictureSceneTileMask = 0x300;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            picture_scene_fade_out();
        }
        if ((u16)gPictureSceneTimer == 0x389) {
            gPictureSceneTileMask = 0x3C;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x12, 0);
            gPictureSceneTileMask = 0x400;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | TILE_SHRINK | 0x02, 0);
            gPictureSceneStep = 3;
            gPictureSceneTimer = 0;
        }
        break;
    case 3:
        if ((u16)gPictureSceneTimer == 0x5E) {
            bg_set_image(1, 2, &gPictureSceneTim_2);
            gPictureSceneFadeNo = 3;
            picture_scene_fade_in();
            gPictureSceneTileMask = 0x7800;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
            Xa_play(1, 3);
        }
        if ((u16)gPictureSceneTimer == 0x68) {
            gPictureSceneTileMask = 0x18000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0xCC) {
            gPictureSceneTileMask = 0x400;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | TILE_SHRINK | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x17D) {
            gPictureSceneTileMask = 0x18000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x19B) {
            bg_set_image(0, 2, &gPictureSceneTim_3);
            gPictureSceneFadeNo = 3;
            gPictureSceneFadeFlags = 0;
            picture_scene_fade_out();
            gPictureSceneFadeNo = 0;
            picture_scene_fade_in();
            gPictureSceneTileMask = 0x7800;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneStep = 4;
            gPictureSceneTimer = 0;
        }
        break;
    case 4:
        if ((u16)gPictureSceneTimer == 0x5E) {
            gPictureSceneTileMask = 0;
            picture_scene_set_tiles(0, 1);
            Xa_play(1, 4);
        }
        if ((u16)gPictureSceneTimer == 0x68) {
            gPictureSceneTileMask = 0x60000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x226) {
            gPictureSceneTileTim = gPictureSceneTileTim_1;
            gPictureSceneFadeFlags ^= PICTURE_FADE_OUT;
            picture_scene_fade_out();
            gPictureSceneTileMask = 0x60000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x244) {
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            gPictureSceneTileMask = 0x80000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | TILE_GROW | 0x02, 0);
            gPictureSceneStep = 5;
            gPictureSceneTimer = 0;
        }
        break;
    case 5:
        if ((u16)gPictureSceneTimer == 0x60) {
            bg_set_image(1, 2, &gPictureSceneTim_4);
            gPictureSceneFadeNo = 3;
            gPictureSceneFadeFlags = 0;
            picture_scene_fade_in();
            gPictureSceneTileMask = 0xF00000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
            Xa_play(1, 5);
        }
        if ((u16)gPictureSceneTimer == 0x6A) {
            gPictureSceneTileMask = 0x03000000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0xC9) {
            gPictureSceneTileMask = 0x03000000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0xD3) {
            gPictureSceneTileMask = 0x0C000000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x105) {
            gPictureSceneTileMask = 0x80000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | TILE_GROW | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x145) {
            gPictureSceneTileMask = 0x0C000000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x1BD) {
            Snd_bgm_fade_ON(0x5A, 0x18);
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            gPictureSceneCanSkip = 0;
            gPictureSceneSkipState = 2;
            picture_scene_fade_out();
        }
        if (gPictureSceneTimer >= 0x1BEU) {
            if (Fade_status(gPictureSceneFadeNo) != 0) {
                gPictureSceneCanSkip = 1;
                gPictureSceneTileMask = 0;
                picture_scene_set_tiles(0, 1);
                gPictureSceneStep = 6;
                gPictureSceneTimer = 0;
            }
        }
        break;
    case 6:
        if (((u16)gPictureSceneTimer == 0x64) && (Fade_rtn == 0)) {
            G.Status_flg &= ~STATUS_SCENE;
            sched_hold_frame_ticks(0);
            movie_request(3);
            gPictureSceneStep = 7;
            gPictureSceneTimer = 0;
        }
        break;
    case 7:
        if (!(G.System_flg & SYS_MOVIE)) {
            sched_hold_frame_ticks(1);
            gPictureSceneStep = 8;
            gPictureSceneTimer = 0;
        }
        break;
    case 8:
        if ((u16)gPictureSceneTimer == 1) {
            sched_hold_frame_ticks(0);
            movie_request(0xF);
            gPictureSceneStep = 9;
            gPictureSceneTimer = 0;
        }
        break;
    case 9:
        if (!(G.System_flg & SYS_MOVIE)) {
            sched_hold_frame_ticks(1);
            gPictureSceneStep = 0xA;
            gPictureSceneTimer = 0;
        }
        break;
    case 10:
        if ((u16)gPictureSceneTimer == 0xA) {
            gPictureSceneFadeState = 3;
            gPictureSceneScriptNo = 4;
        }
        break;
    }
    gPictureSceneTimer += 1;
}

// The ending's script: each step waits on the frame counter gPictureSceneTimer, then plays voices and fades.
void picture_scene_script_b0(void) {
    switch (gPictureSceneStep) {
    case 0:
        fade_set_color_rect_first(3, 0, 0xFFFF, 0);
        Snd_bgm_ctr(0x01006B00);
        gVoiceVolume = 0x6B;
        gPictureSceneTimer = 0;
        gPictureSceneStep = 1;
        gPictureSceneFadeNo = 3;
        break;
    case 1:
        if ((u16)gPictureSceneTimer == 0xF0) {
            Xa_play(1, 6);
        }
        if ((u16)gPictureSceneTimer == 0xFA) {
            gPictureSceneTileMask = 3;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x20B) {
            gPictureSceneTileMask = 3;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 2;
        }
        break;
    case 2:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 7);
        }
        if ((u16)gPictureSceneTimer == 11) {
            gPictureSceneTileMask = 12;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0xBE) {
            Xa_play(1, 8);
        }
        if ((u16)gPictureSceneTimer == 0x184) {
            gPictureSceneTileMask = 12;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            bg_set_image(0, 2, &gPictureSceneBlankTim);
            bg_set_image(1, 2, &gPictureSceneTim_0);
            picture_scene_fade_in();
            gPictureSceneTimer = 0;
            gPictureSceneStep = 3;
        }
        break;
    case 3:
        if ((u16)gPictureSceneTimer == 0x80) {
            Xa_play(1, 9);
        }
        if ((u16)gPictureSceneTimer == 0x8A) {
            gPictureSceneTileMask = 0x30;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x150) {
            gPictureSceneTileMask = 0x30;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x18C) {
            picture_scene_fade_out();
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            gPictureSceneTimer = 0;
            gPictureSceneStep = 4;
        }
        break;
    case 4:
        if ((u16)gPictureSceneTimer == 0x3C) {
            Xa_play(1, 10);
        }
        if ((u16)gPictureSceneTimer == 0x46) {
            gPictureSceneTileMask = 0xC0;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x112) {
            gPictureSceneTileMask = 0xC0;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 5;
        }
        break;
    case 5:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 11);
        }
        if ((u16)gPictureSceneTimer == 11) {
            gPictureSceneTileMask = 0x300;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0xFD) {
            gPictureSceneTileMask = 0x300;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            bg_set_image(1, 2, &gPictureSceneTim_1);
            picture_scene_fade_in();
            gPictureSceneTimer = 0;
            gPictureSceneStep = 6;
        }
        break;
    case 6:
        if ((u16)gPictureSceneTimer == 0x80) {
            Xa_play(1, 12);
        }
        if ((u16)gPictureSceneTimer == 0x8A) {
            gPictureSceneTileMask = 0xC00;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x133) {
            gPictureSceneTileMask = 0xC00;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x205) {
            Snd_bgm_fade_ON(0x5A, 0x18);
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            picture_scene_fade_out();
            gPictureSceneCanSkip = 0;
            gPictureSceneSkipState = 2;
        }
        if ((u16)gPictureSceneTimer >= 0x206) {
            if (Fade_status(gPictureSceneFadeNo) != 0) {
                gPictureSceneTileMask = 0;
                picture_scene_set_tiles(0, 1);
                gPictureSceneCanSkip = 1;
                gPictureSceneStep = 7;
                gPictureSceneTimer = 0;
            }
        }
        break;
    case 7:
        if ((u16)gPictureSceneTimer == 100 && Fade_rtn == 0) {
            G.Status_flg &= ~STATUS_SCENE;
            sched_hold_frame_ticks(0);
            movie_request(3);
            gPictureSceneStep = 8;
            gPictureSceneTimer = 0;
        }
        break;
    case 8:
        if (!(G.System_flg & SYS_MOVIE)) {
            sched_hold_frame_ticks(1);
            gPictureSceneStep = 9;
            gPictureSceneTimer = 0;
        }
        break;
    case 9:
        if ((u16)gPictureSceneTimer == 1) {
            sched_hold_frame_ticks(0);
            movie_request(0x10);
            gPictureSceneStep = 10;
            gPictureSceneTimer = 0;
        }
        break;
    case 10:
        if (!(G.System_flg & SYS_MOVIE)) {
            sched_hold_frame_ticks(1);
            gPictureSceneStep = 11;
            gPictureSceneTimer = 0;
        }
        break;
    case 11:
        if ((u16)gPictureSceneTimer == 10) {
            gPictureSceneFadeState = 3;
            gPictureSceneScriptNo = 4;
        }
        break;
    }
    gPictureSceneTimer++;
}

// picture_scene_script_b0's twin script for the other ending.
void picture_scene_script_b1(void) {
    switch (gPictureSceneStep) {
    case 0:
        fade_set_color_rect_first(3, 0, 0xFFFF, 0);
        Snd_bgm_ctr(0x01006B00);
        gVoiceVolume = 0x6B;
        gPictureSceneTimer = 0;
        gPictureSceneStep = 1;
        gPictureSceneFadeNo = 3;
        break;
    case 1:
        if ((u16)gPictureSceneTimer == 0xF0) {
            Xa_play(1, 6);
        }
        if ((u16)gPictureSceneTimer == 0xFA) {
            gPictureSceneTileMask = 3;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x20B) {
            gPictureSceneTileMask = 3;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 2;
        }
        break;
    case 2:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 7);
        }
        if ((u16)gPictureSceneTimer == 0xB) {
            gPictureSceneTileMask = 0xC;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x1B6) {
            gPictureSceneTileMask = 0xC;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 3;
        }
        break;
    case 3:
        if ((u16)gPictureSceneTimer == 0xA) {
            Xa_play(1, 8);
        }
        if ((u16)gPictureSceneTimer == 0x14) {
            gPictureSceneTileMask = 0x30;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x8C) {
            gPictureSceneTileMask = 0x30;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 4;
        }
        break;
    case 4:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 9);
        }
        if ((u16)gPictureSceneTimer == 0xB) {
            gPictureSceneTileMask = 0xC0;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x142) {
            gPictureSceneTileMask = 0xC0;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            bg_set_image(0, 2, &gPictureSceneBlankTim);
            bg_set_image(1, 2, &gPictureSceneTim_0);
            picture_scene_fade_in();
            gPictureSceneTimer = 0;
            gPictureSceneStep = 5;
        }
        break;
    case 5:
        if ((u16)gPictureSceneTimer == 0x80) {
            Xa_play(1, 0xE);
        }
        if ((u16)gPictureSceneTimer == 0x151) {
            picture_scene_fade_out();
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            gPictureSceneTimer = 0;
            gPictureSceneStep = 6;
        }
        break;
    case 6:
        if ((u16)gPictureSceneTimer == 0x5A) {
            Xa_play(1, 0xA);
        }
        if ((u16)gPictureSceneTimer == 0x64) {
            gPictureSceneTileMask = 0x300;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x150) {
            gPictureSceneTileMask = 0x300;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 7;
        }
        break;
    case 7:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 0xB);
        }
        if ((u16)gPictureSceneTimer == 0xB) {
            gPictureSceneTileMask = 0xC00;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x10A) {
            gPictureSceneTileMask = 0xC00;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            gPictureSceneTimer = 0;
            gPictureSceneStep = 8;
        }
        break;
    case 8:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 0xC);
        }
        if ((u16)gPictureSceneTimer == 0xB) {
            gPictureSceneTileMask = 0x3000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x1B9) {
            gPictureSceneTileMask = 0x3000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
            bg_set_image(1, 2, &gPictureSceneTim_1);
            picture_scene_fade_in();
        }
        if ((u16)gPictureSceneTimer == 0x1C3) {
            gPictureSceneTileMask = 0xC000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x2E2) {
            gPictureSceneTileMask = 0xC000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x300) {
            gPictureSceneTimer = 0;
            gPictureSceneStep = 9;
        }
        break;
    case 9:
        if ((u16)gPictureSceneTimer == 1) {
            Xa_play(1, 0xD);
        }
        if ((u16)gPictureSceneTimer == 0xB) {
            gPictureSceneTileMask = 0x30000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_IN | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x181) {
            gPictureSceneTileMask = 0x30000;
            picture_scene_set_tiles(TILE_SHOWN | TILE_FADE_OUT | 0x02, 0);
        }
        if ((u16)gPictureSceneTimer == 0x253) {
            Snd_bgm_fade_ON(0x5A, 0x18);
            gPictureSceneFadeFlags = PICTURE_FADE_THEN_IDLE;
            picture_scene_fade_out();
            gPictureSceneCanSkip = 0;
            gPictureSceneSkipState = 2;
        }
        if (gPictureSceneTimer >= 0x254U) {
            if (Fade_status(gPictureSceneFadeNo) != 0) {
                gPictureSceneTileMask = 0;
                picture_scene_set_tiles(0, 1);
                gPictureSceneCanSkip = 1;
                gPictureSceneStep = 0xA;
                gPictureSceneTimer = 0;
            }
        }
        break;
    case 10:
        if (((u16)gPictureSceneTimer == 0x64) && (Fade_rtn == 0)) {
            G.Status_flg &= ~STATUS_SCENE;
            sched_hold_frame_ticks(0);
            movie_request(3);
            gPictureSceneStep = 0xB;
            gPictureSceneTimer = 0;
        }
        break;
    case 11:
        if (!(G.System_flg & SYS_MOVIE)) {
            sched_hold_frame_ticks(1);
            gPictureSceneStep = 0xC;
            gPictureSceneTimer = 0;
        }
        break;
    case 12:
        if ((u16)gPictureSceneTimer == 1) {
            sched_hold_frame_ticks(0);
            movie_request(0x10);
            gPictureSceneStep = 0xD;
            gPictureSceneTimer = 0;
        }
        break;
    case 13:
        if (!(G.System_flg & SYS_MOVIE)) {
            sched_hold_frame_ticks(1);
            gPictureSceneStep = 0xE;
            gPictureSceneTimer = 0;
        }
        break;
    case 14:
        if ((u16)gPictureSceneTimer == 0xA) {
            gPictureSceneFadeState = 3;
            gPictureSceneScriptNo = 4;
        }
        break;
    }
    gPictureSceneTimer += 1;
}

/* Steps the zoom's delay, then draws each type-2 tile that is on as a centred textured quad, fading its color
   and growing or shrinking it as its flags say. */
void picture_scene_draw_tiles(void) {
    PictureTile *rec;
    POLY_FT4 *prim;
    PictureTileImage *e;
    s32 n;
    s32 tag;
    s16 x0, y0, x1, y1, u1, v2;

    prim_reset_state_cache();
    if (gPictureSceneUnusedStepDelay != 0) {
        gPictureSceneUnusedStepDelay--;
        gPictureSceneUnusedStep = 0;
    } else {
        gPictureSceneUnusedStepDelay = 0xA;
        gPictureSceneUnusedStep = -1;
    }
    if (gPictureSceneZoomDelay != 0) {
        gPictureSceneZoomDelay--;
        gPictureSceneZoomStep = 0;
    } else {
        gPictureSceneZoomDelay = 3;
        gPictureSceneZoomStep = -1;
    }
    rec = gPictureSceneTiles;
    n = gPictureSceneTileCount;
    prim = gPictureSceneTilePrims[G.Cbuf_id];
    do {
        n--;
        if (rec->kind & TILE_KIND_OFF) {
            rec->draw_flags = 0;
        }
        if ((rec->draw_flags & TILE_SHOWN) && (rec->kind >> 4) == 2) {
            e = &gPictureSceneTileImages[rec->image_no];
            if (rec->draw_flags & TILE_FADE_IN) {
                if ((rec->color += 0x20202) > 0x60605F) {
                    rec->color = 0x606060;
                    rec->draw_flags &= TILE_SHOWN | TILE_FADE_OUT | TILE_GROW | TILE_SHRINK | 0x90;
                }
            }
            if (rec->draw_flags & TILE_FADE_OUT) {
                if ((rec->color -= 0x10101) <= 0) {
                    rec->color = 0;
                    rec->draw_flags &= TILE_SHOWN | TILE_FADE_IN | TILE_GROW | TILE_SHRINK | 0x92;
                }
            }
            tag = rec->color + 0x2E000000;
            if (rec->draw_flags & TILE_GROW) {
                e->w -= gPictureSceneZoomStep * 2;
                e->h -= gPictureSceneZoomStep * 2;
            }
            if (rec->draw_flags & TILE_SHRINK) {
                e->w += gPictureSceneZoomStep * 2;
                e->h += gPictureSceneZoomStep * 2;
            }
            x0 = (320 - e->w) / 2;
            y0 = (240 - e->h) / 2;
            x1 = x0 + e->w;
            y1 = y0 + e->h;
            u1 = e->u + e->tex_w;
            v2 = e->v + e->tex_h;
            prim->col.w = tag;
            prim->x0 = x0;
            prim->y0 = y0;
            prim->u0 = e->u;
            prim->v0 = e->v;
            prim->clut = 0;
            prim->x1 = x1;
            prim->y1 = y0;
            prim->u1 = u1;
            prim->v1 = e->v;
            prim->tpage = e->tpage + 0xA0;
            prim->x2 = x0;
            prim->y2 = y1;
            prim->u2 = e->u;
            prim->v2 = v2;
            prim->x3 = x1;
            prim->y3 = y1;
            prim->u3 = u1;
            prim->v3 = v2;
            prim->tex = &gPictureSceneTileTim;
            prim->col.c.code = PRIM_BLEND_ALPHA;
            G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, prim, 0);
            prim++;
        }
        rec++;
    } while (n != 0);
}

void picture_scene_set_tiles(s8 draw_flags, s32 clear_others) {
    u32 i;
    PictureTile *p;

    p = gPictureSceneTiles;
    i = 0;
    do {
        if ((gPictureSceneTileMask >> i) & 1) {
            p->draw_flags = draw_flags;
        } else if (clear_others & 0xFF) {
            p->draw_flags = 0;
        }
        if (p->kind & TILE_KIND_OFF) {
            p->draw_flags = 0;
        }
        i += 1;
        p++;
    } while (i < gPictureSceneTileCount);
}

void fade_set_color_rect_first(s32 fade_no, s16 kido, s32 color, RECT *rect) {
    FADE *p = &Main.fades[fade_no];

    p->Kido = kido;
    p->T[0].rgba.w = color | ((u8)p->T[0].rgba.w << 24);
    if (rect != NULL) {
        p->T[0].box.s.x = rect->x;
        p->T[0].box.s.y = rect->y;
        p->T[0].box.s.w = rect->w;
        p->T[0].box.s.h = rect->h;
    } else {
        p->T[0].box.w[0] = 0;
        p->T[0].box.w[1] = (320 << 16) | 240;
    }
}
