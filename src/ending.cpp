#include "common.h"
#include "ending.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "monitor.h"
#include "movie.h"
#include "pad.h"
#include "player.h"
#include "sched.h"
#include "snd.h"
#include "status.h"
#include "title.h"

/* 10-byte glyph of gEndingGlyphs */
typedef struct EndingGlyph {
    /* 0x0 */ u16 tpage; /* tpage - 0x80 */
    /* 0x2 */ u16 clut; /* clut / 8 */
    /* 0x4 */ u8 u; /* u */
    /* 0x5 */ u8 v; /* v */
    /* 0x6 */ u8 tex_w; /* texture width */
    /* 0x7 */ u8 tex_h; /* texture height */
    /* 0x8 */ u8 w; /* width */
    /* 0x9 */ u8 h; /* height */
} EndingGlyph;

void ending_exit_to_title(void);
void ending_fade_in(void);
void ending_fade_out(void);
void ending_update(void);

TexImageHeader gEndingItemTex;
TexImageHeader gEndingCaptionTex2;
TexImageHeader gEndingCaptionTex1;
TexImageHeader gEndingFontTex;
u8 gEndingIsTextShown;
u8 gEndingHandlerIndex;
u8 gEndingPictureFlags;
u8 gEndingStep;
u16 gEndingRank;
u8 gEndingTimeScore;
u8 gEndingSaveScore;
u8 gEndingCureScore;
u8 gEndingPlayHours;
u8 gEndingPlayMinutes;
u8 gEndingPlaySeconds;
u8 gEndingSaveCount;
u32 gEndingStepTimer;
s32 gEndingPendingSlotMask;
u32 gEndingTextFadeStep;
u16 gEndingFlags;
ROOM_WORK gEndingRoom;
SAVE_DATA gEndingSavedState;
u8 gEndingResultDigits[12];
s32 gCreditsLoadedSection;
s32 gCreditsReadPtr;

void (*gEndingHandlers[])(void) = {
    ending_fade_in,
    ending_update,
    ending_fade_out,
    ending_exit_to_title,
};

EndingGlyph gEndingGlyphs[] = {
    { 0xE, 0x1C0, 0, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0xF, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0x1D, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0x2B, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0x3A, 0, 0xB, 0xE, 0xB, 0xE },
    { 0xE, 0x1C0, 0x47, 0, 0xB, 0xE, 0xB, 0xE },
    { 0xE, 0x1C0, 0x54, 0, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x71, 0x20, 0xC, 0xE, 0xC, 0xE },
    { 0xE, 0x1C0, 0x66, 0, 6, 0xE, 6, 0xE },
    { 0xE, 0x1C0, 0x70, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0x7F, 0, 0xB, 0xE, 0xB, 0xE },
    { 0xE, 0x1C0, 0x8C, 0, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x9A, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0xA8, 0, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0xB7, 0, 0xB, 0xE, 0xB, 0xE },
    { 0xE, 0x1C0, 0xC5, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0xD4, 0, 0xA, 0xE, 0xA, 0xE },
    { 0xE, 0x1C0, 0xE1, 0, 0xC, 0xE, 0xC, 0xE },
    { 0xE, 0x1C0, 0xEE, 0, 0xD, 0xE, 0xD, 0xE },
    { 0xE, 0x1C0, 0, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0xE, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x1C, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x2A, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x38, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x46, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x54, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x62, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x70, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x7E, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x8C, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0x9A, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0xA8, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0xB6, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0xC4, 0xE, 0xA, 0xE, 0xA, 0xE },
    { 0xE, 0x1C0, 0xD5, 0xE, 8, 0xE, 8, 0xE },
    { 0xE, 0x1C0, 0xE0, 0xE, 0xE, 0xE, 0xE, 0xE },
    { 0xE, 0x1C0, 0xF0, 0xE, 0xA, 0xE, 0xA, 0xE },
    { 0xE, 0x1C0, 0x98, 0x20, 0xA, 0xE, 0xA, 0xE },
    { 0xE, 0x1C0, 0x80, 0x20, 8, 0xE, 8, 0xE },
    { 0xE, 0x1C0, 0, 0x20, 0x2A, 0xE, 0x2A, 0xE },
    { 0xE, 0x1C0, 0x38, 0x20, 0x2A, 0xE, 0x2A, 0xE },
    { 0xE, 0x1C0, 0, 0x20, 0x38, 0xE, 0x38, 0xE },
    { 0xE, 0x1C0, 0x38, 0x20, 0x38, 0xE, 0x38, 0xE },
    { 0xC, 0x180, 0, 0, 0xFE, 0x30, 0xFE, 0x30 },
    { 0xC, 0x180, 0, 0x30, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xC, 0x180, 0, 0x50, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xC, 0x180, 0, 0x70, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xA, 0x140, 0, 0xA0, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xA, 0x140, 0, 0xC0, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xA, 0x140, 0, 0xE0, 0xFE, 0x1F, 0xFE, 0x1F },
    { 0xA, 0x100, 0, 0, 0xFE, 0x40, 0xFE, 0x40 },
    { 0xA, 0x100, 0, 0x40, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xA, 0x100, 0, 0x60, 0xFE, 0x20, 0xFE, 0x20 },
    { 0xA, 0x100, 0, 0x80, 0xFE, 0x20, 0xFE, 0x20 },
    { 8, 0, 0, 0, 0x70, 0x48, 0x54, 0x36 },
    { 8, 0x40, 0, 0x48, 0x70, 0x48, 0x54, 0x36 },
    { 8, 0x80, 0, 0x90, 0x70, 0x48, 0x54, 0x36 },
};

EndingTextSlot gEndingTextSlots[31] = {
    { 0, 0, 0xA, 0x10, 0x20, 0x5A, 0 },
    { 0, 0, 0xA, 0x11, 0x20, 0x61, 0 },
    { 0, 0x20, 0xA, 0x12, 0x20, 0xB4, 0x80808000 },
    { 0, 0x20, 0xA, 0x13, 0x20, 0xB4, 0x80808000 },
    { 0, 0, 0xA, 7, 0xF0, 0x4C, 0 },
    { 0, 0, 0xA, 8, 0xF0, 0x4C, 0 },
    { 0, 0, 0xA, 9, 0xF0, 0x4C, 0 },
    { 0, 0, 0xA, 0xA, 0xF0, 0x4C, 0 },
    { 0, 0, 0xA, 0xB, 0xF0, 0x4C, 0 },
    { 0, 0, 0xA, 2, 0xD2, 0x6C, 0 },
    { 0, 0, 0xA, 3, 0xC9, 0x6C, 0 },
    { 0, 0, 0xA, 4, 0xD2, 0x6C, 0 },
    { 0, 0, 0xA, 5, 0xC9, 0x6C, 0 },
    { 0, 0, 0xA, 0, 0x3C, 0x19, 0 },
    { 0, 0, 0xA, 6, 0x1E, 0x4C, 0 },
    { 0, 0, 0xA, 1, 0x1E, 0x6C, 0 },
    { 0, 0, 0xA, 0xC, 0x1E, 0x8C, 0 },
    { 0, 0, 0xA, 0xD, 0x1E, 0xAC, 0 },
    { 0, 0x10, 0xA, 0x1B, 0x7A, 0x50, 0 },
    { 0, 0x11, 0xA, 0x1C, 0x7A, 0x50, 0 },
    { 0, 0x12, 0xA, 0x1D, 0x7A, 0x50, 0 },
    { 0, 0, 0xA, 0x15, 0x20, 0x96, 0x80808000 },
    { 0, 0x20, 0xA, 0x16, 0x20, 0x96, 0x80808000 },
    { 0, 0, 0xA, 0xE, 0x5C, 0x1E, 0x80808000 },
    { 0, 0, 0xA, 0xF, 0x47, 0xC8, 0x80808000 },
    { 0, 0x20, 0xA, 0x14, 0x20, 0xB4, 0x80808000 },
    { 0, 0x20, 0xA, 0x14, 0x20, 0xB4, 0x80808000 },
    { 0, 0, 0xA, 0x17, 0x20, 0x46, 0 },
    { 0, 0, 0xA, 0x18, 0x20, 0x64, 0 },
    { 0, 0x20, 0xA, 0x19, 0x20, 0xB4, 0x80808000 },
    { 0, 0x20, 0xA, 0x1A, 0x20, 0xB4, 0x80808000 },
};

u8 gEndingTexts[] = _ENDING(
    "CONGRATULATIONS!!{END}", "CLEAR GAME{END}", "LEON A{END}", "CLAIRE A{END}", "LEON B{END}", "CLAIRE B{END}",
    "RANKING{END}", "A{END}", "B{END}", "C{END}", "D{END}", "E{END}", "TOTAL TIME{END}", "NUMBER OF SAVES{END}",
    "YOUR REWARD{END}", "CHECK ITEM BOX!!{END}", "{CAPTION 1}{END}", "{CAPTION 2}{END}", "{CAPTION 3}{END}",
    "{CAPTION 4}{END}", "{CAPTION 5}{END}", "{CAPTION 6}{END}", "{CAPTION 7}{END}", "{CAPTION 8}{END}",
    "{CAPTION 9}{END}", "{CAPTION 10}{END}", "{CAPTION 11}{END}", "{MACHINE GUN}{END}",
    "{ROCKET LAUNCHER}{END}", "{GATLING GUN}{END}"
);

/* No code reads this. */
s32 gUnreadEndingWord = 0;

TexImageHeader *gEndingTexList[] = {
    &gEndingItemTex,
    &gEndingCaptionTex2,
    &gEndingCaptionTex1,
    &gEndingFontTex,
};

u16 gEndingPictureFiles[] = {
    0x14BE, 0x14BF, 0x14C0, 0x14C1, 0x14C2, 0,
};

CreditsSection gCreditsSections[] = {
    { 5315, 0x73D, 0 },
    { 5316, 0x3DF, 0 },
    { 0, 0xC8, 2 },
    { 5318, 0x70, 1 },
    { 0, 0xC8, 2 },
    { 5317, 0x27, 1 },
    { 0, 0xC8, 2 },
    { 5319, 0x4D, 1 },
    { 0, 0x50, 2 },
};

CreditsPause gCreditsPauses[] = {
    { 3220, 320 },
    { 3496, 320 },
    { 3751, 720 },
};

void ending_main(void) {
    ending_init();
    for (;;) {
        gEndingHandlers[gEndingHandlerIndex]();
        ending_draw_text_slots();
        Task_sleep(1);
    }
}

void ending_compute_results(void);

#define ALIGN8(x) (((x) + 7) & ~7)

#define g (&G)

void ending_init(void) {
    s32 pad[4]; // FAKE: unused, the game's frame holds 0x10 bytes of locals (as Om_Jump_ck)
    s32 size;
    s32 addr;

    select_video_mode(0);
    Snd_bgm_fade_ON(0xB4, 0x18);
    g->Status_flg &= ~STATUS_SCENE;
    Bg_set_mode(2, 1);
    Main.bg_changed = 0;
    Pad_rep_set(PADD_C_DOWN | PADD_R | PADD_B_CANCEL | PADD_UP | PADD_RIGHT | PADD_DOWN | PADD_LEFT, 0x803);
    SetGeomScreen(0xC8);
    Main.vsync_wait = 0;
    gEndingPictureFlags = 0;
    g->pFree_work = ALIGN8(gRoomHeap + 0x10000);
    g->pFree_work = ALIGN8(tim_load(g->pFree_work, &gEndingItemTex, 0x15BE, 1));
    g->pFree_work = ALIGN8(tim_load(g->pFree_work, &gEndingCaptionTex2, 0x15BF, 1));
    g->pFree_work = ALIGN8(tim_load(g->pFree_work, &gEndingCaptionTex1, 0x15C0, 1));
    g->pFree_work = ALIGN8(tim_load(g->pFree_work, &gEndingFontTex, 0x15C1, 1));
    gEndingCaptionTex2.palettes = gEndingCaptionTex1.palettes = gEndingFontTex.palettes = gEndingItemTex.palettes;
    g->pFree_work = ALIGN8(g->pFree_work);
    g->Cclut = 0x10;
    g->Ctpage = 8;
    size = Cd_read(0x758, (void *)g->pFree_work, 1, "ROOM800_SND_LD");
    gEndingRoom.Reverb_lv = 0;
    g->pRoom = &gEndingRoom;
    addr = g->pFree_work;
    gEndingRoom.pEdt0 = (u32 *)addr;
    addr += size;
    g->pFree_work = addr;
    Snd_sys_room_set();
    gEndingHandlerIndex = 1;
    if (g->Status_flg & STATUS_4TH_SURVIVOR) {
        gEndingStep = 0x11;
    } else {
        gEndingStep = 0;
    }
    gEndingStepTimer = 0;
    gEndingFlags = ENDING_HIDE_TEXT;
    gEndingPendingSlotMask = 0;
    gEndingSavedState = *(SAVE_DATA *) G.Save_data_head;
    gEndingRank = 0;
    gEndingTimeScore = 0;
    gEndingSaveScore = 0;
    gEndingCureScore = 0;
    ending_compute_results();
}
#undef g

void ending_exit_to_title(void) {
    s32 i = 60;

    do {
        i--;
        Bg_set_mode(2, 1);
        Task_sleep(1);
    } while (i != 0);
    Init_global();
    Bg_set_mode(2, 1);
    Task_lchain(1);
}

void ending_fade_in(void) {
    u16 flags;

    if (gEndingFlags & ENDING_FADING_IN) {
        if (Fade_status(0) != 0) {
            gEndingHandlerIndex = 1;
            gEndingFlags ^= ENDING_FADING_IN;
        }
    } else {
        Fade_set(FADE_BLACK, -0x100, FADE_ALL, 1);
        gEndingHandlerIndex = 0;
        flags = gEndingFlags | ENDING_FADING_IN;
        gEndingFlags = flags;
        if (flags & ENDING_SHOW_PICTURE) {
            Bg_set_mode(0, 0);
            gEndingFlags ^= ENDING_SHOW_PICTURE;
        } else {
            Bg_set_mode(2, 1);
        }
        if (gEndingFlags & ENDING_SHOW_TEXT) {
            ending_set_text_slots(gEndingPendingSlotMask, ENDING_TEXT_SHOWN, 0);
            gEndingPendingSlotMask = 0;
            gEndingFlags ^= ENDING_SHOW_TEXT;
        }
    }
}

void ending_fade_out(void) {
    u16 flags;
    u16 cleared;

    flags = gEndingFlags;
    if (flags & ENDING_FADING_OUT) {
        if ((Main.fades[0].Kido < 0) || (Main.fades[0].Kido == 0x7FFF)) {
            cleared = flags ^ ENDING_FADING_OUT;
            gEndingFlags = cleared;
            if (cleared & ENDING_THEN_EXIT) {
                gEndingFlags = flags ^ (ENDING_FADING_OUT | ENDING_THEN_EXIT);
                gEndingHandlerIndex = 3;
            } else if (cleared & ENDING_THEN_UPDATE) {
                gEndingFlags = flags ^ (ENDING_FADING_OUT | ENDING_THEN_UPDATE);
                gEndingHandlerIndex = 1;
            } else {
                gEndingHandlerIndex = 0;
            }
            if (gEndingFlags & ENDING_HIDE_TEXT) {
                gEndingFlags ^= ENDING_HIDE_TEXT;
                ending_set_text_slots(-1, 0, 1);
            }
            Bg_set_mode(2, 1);
        }
    } else {
        Fade_set(FADE_BLACK, 0x100, FADE_ALL, 1);
        gEndingHandlerIndex = 2;
        gEndingFlags |= ENDING_FADING_OUT;
    }
}

/* Plays a pair of sound ids at full volume (Snd_bgm_main reads the pair and the record). */
#define ENDING_PLAY_BGM(id)                                                                             \
    {                                                                                                \
        pair = (id);                                                                                 \
        pBgm = (BgmPair *)&pair;                                                                   \
        Seq_ctr[0].Ctrl = 0;                                                               \
        Seq_ctr[0].Vol.left = 100;                                                           \
        Seq_ctr[0].Vol.right = 100;                                                        \
        Snd_bgm_main();                                                                      \
    }

/* Flips one bit of Status_flg. */
#define FLIP_STATUS_FLG(value)                                                                          \
    {                                                                                                \
        s32 bit = (value);                                                                           \
                                                                                                     \
        if (G.Status_flg & bit) {                                                    \
            G.Status_flg &= ~bit;                                                    \
        } else {                                                                                     \
            G.Status_flg |= bit;                                                     \
        }                                                                                            \
    }

/* The results screen, one step a frame: gEndingStep is the state, gEndingStepTimer frames in it. */
void ending_update(void) {
    u16 unused[2] = { 600, 1200 };
    u16 pair;

    switch (gEndingStep) {
    case 0:
        if (Fade_rtn == 0) {
            if (G.Status_flg & STATUS_SCENARIO_B) {
                movie_request(0xE);
            }
            ENDING_PLAY_BGM(0x26FF);
            Snd_bgm_ctr(0x01000000);
            gEndingStep = 1;
            gEndingStepTimer = 0;
        }
        break;
    case 1:
        if (gEndingStepTimer == 300) {
            credits_scroll();
            gEndingStep = 3;
            gEndingStepTimer = 0;
        }
        break;
    case 3:
        if (!(G.System_flg & SYS_MOVIE)) {
            if (!(G.Status_flg & STATUS_SCENARIO_B)) {
                gEndingFlags |= ENDING_SHOW_PICTURE;
                Snd_bgm_fade_ON(0xB4, 0x18);
            }
            gEndingStep = 4;
            gEndingStepTimer = 0;
        }
        break;
    case 4:
        if (Fade_rtn == 0) {
            if (!(G.Status_flg & STATUS_SCENARIO_B)) {
                ENDING_PLAY_BGM(0xFFFF);
            }
            if (G.Status_flg & STATUS_CLAIRE) {
                ending_show_picture(1);
            } else {
                ending_show_picture(0);
            }
            ending_set_fade_level(0, 0, 1, 0);
            gEndingFlags |= ENDING_SHOW_PICTURE;
            ending_fade_in();
            ENDING_PLAY_BGM(0x26FF);
            Snd_bgm_ctr(0x01000000);
            gEndingStep = 5;
            gEndingStepTimer = 0;
            gEndingIsTextShown = 0;
        }
        break;
    case 5:
        if (G.Padd1 & PADD_PS_START) {
            if (gEndingStepTimer < 300) {
                if (gEndingIsTextShown == 0) {
                    gEndingStepTimer = 480;
                }
            } else {
                if (gEndingIsTextShown == 0) {
                    gEndingStepTimer = 480;
                }
                if (gEndingIsTextShown == 1) {
                    gEndingStepTimer = 1201;
                }
            }
        }
        if (gEndingStepTimer == 480 && gEndingIsTextShown == 0) {
            gEndingTextSlots[gEndingRank + 4].flags = ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN;
            if (G.Status_flg & STATUS_SCENARIO_B) {
                if (G.Status_flg & STATUS_CLAIRE) {
                    gEndingTextSlots[12].flags = ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN;
                } else {
                    gEndingTextSlots[11].flags = ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN;
                }
            } else if (G.Status_flg & STATUS_CLAIRE) {
                gEndingTextSlots[10].flags = ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN;
            } else {
                gEndingTextSlots[9].flags = ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN;
            }
            ending_set_text_slots(0x3E000, ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN, 0);
            gEndingTextFadeStep = 0x10101000;
            gEndingIsTextShown = 1;
            gEndingStepTimer = 0;
        }
        if (gEndingStepTimer >= 1201) {
            if (gEndingFlags & ENDING_NEW_WEAPON) {
                gEndingFlags |= ENDING_SHOW_TEXT | ENDING_HIDE_TEXT;
                gEndingPendingSlotMask = 0x01BC0000;
                gEndingStep = 6;
            } else {
                Snd_bgm_fade_ON(0xB4, 0x18);
                gEndingStep = 7;
                gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            }
            ending_fade_out();
            gEndingStepTimer = 0;
        }
        break;
    case 6:
        if (gEndingStepTimer >= 301 && (G.Padd1 & PADD_PS_START)) {
            gEndingStepTimer = 901;
        }
        if (gEndingStepTimer >= 901) {
            Snd_bgm_fade_ON(0xB4, 0x18);
            gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            ending_fade_out();
            gEndingStep = 7;
            gEndingStepTimer = 0;
        }
        break;
    case 7:
        if (Fade_rtn == 0) {
            s32 flags = G.Status_flg;

            if (flags & STATUS_SCENARIO_B) {
                G.Status_flg = flags & ~STATUS_SCENARIO_B;
                sram_set_flags((SramHeader *)gBgDepthImage,
                               sram_get_flags((SramHeader *)gBgDepthImage) | SRAM_SCENARIO_B_DONE);
            } else {
                G.Status_flg = flags | STATUS_SCENARIO_B;
            }
            FLIP_STATUS_FLG(STATUS_CLAIRE);
            ending_setup_next_game();
            G.System_flg &= ~SYS_SAVE_SCREEN;
            Task_lexecute(1, 2);
            Task_sleep(1);
            FLIP_STATUS_FLG(STATUS_SCENARIO_B);
            FLIP_STATUS_FLG(STATUS_CLAIRE);
            if (G.Status_flg & STATUS_SCENARIO_B) {
                ENDING_PLAY_BGM(0xFFFF);
                pair = 0xFF33;
                pBgm = (BgmPair *)&pair;
                Seq_ctr[1].Ctrl = 0;
                Seq_ctr[1].Vol.left = 100;
                Seq_ctr[1].Vol.right = 100;
                Seq_ctr[2].Ctrl = 0;
                Seq_ctr[2].Vol.left = 100;
                Seq_ctr[2].Vol.right = 100;
                Snd_bgm_main();
                Snd_bgm_sub();
                gEndingStep = 8;
                gEndingStepTimer = 0;
            } else {
                ending_exit_to_title();
            }
        }
        break;
    case 8:
        if (gEndingFlags & ENDING_NEW_4TH_SURVIVOR) {
            ending_show_picture(2);
            ending_set_fade_level(0, 0, 1, 0);
            gEndingFlags |= ENDING_SHOW_PICTURE;
            ending_fade_in();
            Snd_bgm_ctr(0x11000000);
            gEndingStep = 9;
        } else {
            gEndingStep = 11;
        }
        gEndingStepTimer = 0;
        gEndingIsTextShown = 1;
        break;
    case 9:
        if (G.Padd1 & PADD_PS_START) {
            if (gEndingStepTimer >= 181 && gEndingIsTextShown == 1) {
                gEndingStepTimer = 341;
            }
        }
        if (gEndingStepTimer == 40) {
            if (gEndingIsTextShown == 0) {
                ending_set_text_slots(0x02000000, ENDING_TEXT_SHOWN, 0);
                gEndingIsTextShown = 1;
            }
        }
        if (gEndingStepTimer >= 341) {
            ending_set_text_slots(0x02000000, 0, 0);
            gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            ending_fade_out();
            gEndingStep = 10;
            gEndingStepTimer = 0;
        }
        break;
    case 10:
        if (gEndingStepTimer == 60) {
            *(SAVE_DATA *) G.Save_data_head = gEndingSavedState;
            G.System_flg |= SYS_4TH_SURVIVOR;
            ending_setup_next_game();
            G.System_flg &= ~SYS_SAVE_SCREEN;
            Task_lexecute(1, 2);
            Task_sleep(1);
            gEndingStep = 11;
            gEndingStepTimer = 0;
            G.System_flg &= ~SYS_4TH_SURVIVOR;
        }
        break;
    case 11:
        if (gEndingFlags & ENDING_NEW_TOFU) {
            ending_show_picture(4);
            ending_set_fade_level(0, 0, 1, 0);
            gEndingFlags |= ENDING_SHOW_PICTURE;
            ending_fade_in();
            Snd_bgm_ctr(0x11000000);
            gEndingStep = 12;
        } else {
            gEndingStep = 14;
        }
        gEndingStepTimer = 0;
        gEndingIsTextShown = 1;
        break;
    case 12:
        if (G.Padd1 & PADD_PS_START) {
            if (gEndingStepTimer >= 181 && gEndingIsTextShown == 1) {
                gEndingStepTimer = 341;
            }
        }
        if (gEndingStepTimer == 40) {
            if (gEndingIsTextShown == 0) {
                ending_set_text_slots(0x04000000, ENDING_TEXT_SHOWN, 0);
                gEndingIsTextShown = 1;
                gEndingStepTimer = 0;
            }
        }
        if (gEndingStepTimer >= 341) {
            ending_set_text_slots(0x04000000, 0, 0);
            gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            ending_fade_out();
            gEndingStep = 13;
            gEndingStepTimer = 0;
        }
        break;
    case 13:
        if (gEndingStepTimer == 60) {
            *(SAVE_DATA *) G.Save_data_head = gEndingSavedState;
            G.System_flg |= SYS_TOFU | SYS_4TH_SURVIVOR;
            ending_setup_next_game();
            G.System_flg &= ~SYS_SAVE_SCREEN;
            Task_lexecute(1, 2);
            Task_sleep(1);
            gEndingStep = 14;
            gEndingStepTimer = 0;
            G.System_flg &= ~SYS_4TH_SURVIVOR;
            G.System_flg &= ~SYS_TOFU;
        }
        break;
    case 14:
        if (gEndingFlags & ENDING_SPECIAL_KEY_MISSED) {
            ending_show_picture(3);
            ending_set_fade_level(0, 0, 1, 0);
            gEndingFlags |= ENDING_SHOW_PICTURE;
            ending_fade_in();
            Snd_bgm_ctr(0x21000000);
            gEndingStep = 15;
            gEndingStepTimer = 0;
            gEndingIsTextShown = 1;
        } else {
            ending_exit_to_title();
        }
        break;
    case 15:
        if (gEndingStepTimer == 40 && gEndingIsTextShown == 0) {
            ending_set_text_slots(0x08000000, ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN, 0);
        }
        if (gEndingStepTimer == 60) {
            ending_set_text_slots(0x20000000, ENDING_TEXT_SHOWN, 0);
        }
        if (gEndingStepTimer == 240) {
            ending_set_text_slots(0x28000000, 0, 0);
            ending_set_text_slots(0x10000000, ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN, 0);
        }
        if (gEndingStepTimer == 260) {
            ending_set_text_slots(0x40000000, ENDING_TEXT_SHOWN, 0);
        }
        if (gEndingStepTimer >= 441) {
            ending_set_text_slots(0x40000000, 0, 0);
            gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            ending_fade_out();
            gEndingStep = 16;
            gEndingStepTimer = 0;
        }
        break;
    case 16:
        if (gEndingStepTimer == 30) {
            ending_set_text_slots(0x50000000, 0, 0);
            ending_exit_to_title();
        }
        break;
    case 17:
        if (Fade_rtn == 0) {
            ENDING_PLAY_BGM(0x30FF);
            Snd_bgm_ctr(0x01000000);
            ending_fade_in();
            gEndingTextFadeStep = 0x10101000;
            gEndingStep = 18;
            gEndingStepTimer = 0;
        }
        break;
    case 18:
        if (gEndingStepTimer == 180) {
            ending_set_text_slots(1, ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN, 0);
        }
        if (gEndingStepTimer == 200) {
            ending_set_text_slots(4, ENDING_TEXT_SHOWN, 0);
        }
        if (gEndingStepTimer == 500) {
            ending_set_text_slots(4, 0, 0);
            gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            ending_fade_out();
        }
        if (gEndingStepTimer == 640) {
            ending_set_text_slots(2, ENDING_TEXT_SHOWN | ENDING_TEXT_FADE_IN, 0);
        }
        if (gEndingStepTimer == 660) {
            ending_set_text_slots(8, ENDING_TEXT_SHOWN, 0);
        }
        if (gEndingStepTimer == 1060) {
            ending_set_text_slots(8, 0, 0);
            gEndingFlags |= ENDING_THEN_UPDATE | ENDING_HIDE_TEXT;
            ending_fade_out();
            Snd_bgm_fade_ON(0xB4, 0x18);
        }
        if (gEndingStepTimer == 1200) {
            ending_exit_to_title();
        }
        break;
    }
    gEndingStepTimer++;
}
void ending_draw_time_digits(void);

void ending_draw_text_slots(void) {
    POLY_FT4 q;
    s32 i;
    s32 n;
    u8 *p;
    u32 col;
    EndingGlyph *g;
    s32 base = 0x80; /* the first texture's page (0x80 written in the sum: 6 instructions differ) */
    s32 tp;
    s16 x, y;
    s16 x1, y1;
    s16 u1, v1;
    EndingTextSlot *slot;
    POLY_FT4 *qp = &q;

    qp->depth = 0;
    slot = gEndingTextSlots;
    i = 31;
    do {
        i--;
        if (slot->Id & ENDING_SLOT_OFF) {
            slot->flags = 0;
        }
        if (slot->flags & ENDING_TEXT_SHOWN) {
            p = gEndingTexts;
            n = 0;
            while (slot->text_id != n) {
                if (*p == 0xFF) {
                    n++;
                }
                p++;
            }
            col = 0x2C;
            if (slot->flags & ENDING_TEXT_FADE_OUT) {
                col = 0x2E;
                slot->color -= gEndingTextFadeStep;
                if (slot->color > 0x80807FFF) {
                    slot->flags = 0;
                    slot->color = 0;
                }
            }
            if (slot->flags & ENDING_TEXT_FADE_IN) {
                col = 0x2E;
                slot->color += gEndingTextFadeStep;
                if (slot->color > 0x80807FFF) {
                    slot->flags &= ~ENDING_TEXT_FADE_IN;
                    slot->color = 0x80808000;
                    col = 0x2C;
                }
            }
            x = slot->x;
            col += slot->color;
            y = slot->y;
            while (*p != 0xFF) {
                prim_reset_state_cache();
                g = &gEndingGlyphs[*p];
                x1 = x + g->w;
                y1 = y + g->h;
                u1 = g->u + g->tex_w;
                v1 = g->v + g->tex_h;
                qp->col.w = col;
                if (qp->col.c.b != 0) {
                    qp->col.c.b = (qp->col.c.b - 1) << 1;
                }
                qp->x0 = x;
                qp->y0 = y;
                qp->u0 = g->u;
                qp->v0 = g->v;
                qp->clut = g->clut * 8;
                qp->x1 = x1;
                qp->y1 = y;
                qp->u1 = u1;
                qp->v1 = g->v;
                tp = base + g->tpage;
                qp->tpage = tp;
                qp->x2 = x;
                qp->y2 = y1;
                qp->u2 = g->u;
                qp->v2 = v1;
                qp->x3 = x1;
                qp->y3 = y1;
                qp->u3 = u1;
                qp->v3 = v1;
                qp->tex = gEndingTexList[(qp->tpage - 0x88) >> 1];
                qp->col.c.code = PRIM_BLEND_ALPHA;
                G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, qp, 0);
                x += g->w;
                p++;
            }
        }
        slot++;
    } while (i != 0);
    if (gEndingTextSlots[13].flags & ENDING_TEXT_SHOWN) {
        ending_draw_time_digits();
    }
}

/* Draws the ten characters at gEndingResultDigits at the positions in the two tables, last first, with
   ending_draw_text_slots's glyph quads; the colour follows slot 13. */
void ending_draw_time_digits(void) {
    POLY_FT4 q;
    EndingTextSlot *slot = gEndingTextSlots;
    u32 col = slot[13].color;
    u16 xs[10] = { 0xC3, 0xD1, 0xDF, 0xE9, 0xF7, 0x105, 0x10F, 0x11D, 0xE9, 0xF7 };
    u16 ys[10] = { 0x8C, 0x8C, 0x8C, 0x8C, 0x8C, 0x8C, 0x8C, 0x8C, 0xAC, 0xAC };
    POLY_FT4 *qp = &q;
    EndingGlyph *g;
    s32 i;
    s16 x1, y1;
    s16 u1, v1;

    if (slot[13].flags & (ENDING_TEXT_FADE_IN | ENDING_TEXT_FADE_OUT)) {
        col |= 0x2E;
    } else {
        col |= 0x2C;
    }
    i = 10;
    qp->depth = 0;
    do {
        i--;
        prim_reset_state_cache();
        g = &gEndingGlyphs[gEndingResultDigits[i]];
        x1 = xs[i] + g->w;
        y1 = ys[i] + g->h;
        u1 = g->u + g->tex_w;
        v1 = g->v + g->tex_h;
        qp->col.w = col;
        if (qp->col.c.b != 0) {
            qp->col.c.b = (qp->col.c.b - 1) << 1;
        }
        qp->x0 = xs[i];
        qp->y0 = ys[i];
        qp->u0 = g->u;
        qp->v0 = g->v;
        qp->clut = g->clut * 8;
        qp->x1 = x1;
        qp->y1 = ys[i];
        qp->u1 = u1;
        qp->v1 = g->v;
        qp->tpage = g->tpage + 0x80;
        qp->x2 = xs[i];
        qp->y2 = y1;
        qp->u2 = g->u;
        qp->v2 = v1;
        qp->x3 = x1;
        qp->y3 = y1;
        qp->u3 = u1;
        qp->v3 = v1;
        qp->tex = gEndingTexList[(qp->tpage - 0x88) >> 1];
        qp->col.c.code = PRIM_BLEND_ALPHA;
        G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, qp, 0);
    } while (i != 0);
}

void ending_set_text_slots(u32 mask, u8 value, u8 clear) {
    EndingTextSlot *slot = gEndingTextSlots;
    u32 i;

    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            slot->flags = value;
        } else if (clear) {
            slot->flags = 0;
        }
        if (slot->Id & ENDING_SLOT_OFF) {
            slot->flags = 0;
        }
        slot++;
    }
}

s32 ending_find_item_in_save(u8 id);

/* Turns the play time, a frame count at 60 a second, into digits at gEndingResultDigits (0x17 is 0), makes three
   scores out of 100 (from the time, Save_cnt and Cure_cnt) and their rank, gEndingRank, and sets gEndingFlags and
   the bonus items' text slots by them. */
void ending_compute_results(void) {
    u16 ranks[5] = { 0x10D, 0xC7, 0x90, 0x63, 0 };
    Global *p = &G;
    u32 t = p->Game_play_time + sched_wait_frames(-1) - p->Game_time_offset;
    u8 *digits;
    u8 saves;
    u32 rest;
    u32 i;
    u16 *r;

    gEndingPlayHours = t / 216000;
    if (gEndingPlayHours != 0) {
        if (gEndingPlayHours >= 99) {
            gEndingResultDigits[0] = 0x20;
            gEndingResultDigits[1] = 0x20;
        } else {
            gEndingResultDigits[0] = gEndingPlayHours / 10 + 0x17;
            gEndingResultDigits[1] = gEndingPlayHours % 10 + 0x17;
        }
    } else {
        gEndingResultDigits[0] = 0x17;
        gEndingResultDigits[1] = 0x17;
    }
    digits = gEndingResultDigits;
    digits[2] = 0x24;
    digits[5] = 0x24;
    rest = t % 216000;
    gEndingPlayMinutes = rest / 3600;
    rest = t % 3600;
    gEndingPlaySeconds = rest / 60;
    digits[3] = gEndingPlayMinutes / 10 + 0x17;
    saves = gEndingSavedState.Save_cnt;
    gEndingSaveCount = saves;
    digits[4] = gEndingPlayMinutes % 10 + 0x17;
    digits[6] = gEndingPlaySeconds / 10 + 0x17;
    digits[7] = gEndingPlaySeconds % 10 + 0x17;
    if (saves >= 99) {
        digits[8] = 0x20;
        digits[9] = 0x20;
    } else {
        digits[8] = gEndingSaveCount / 10 + 0x17;
        digits[9] = gEndingSaveCount % 10 + 0x17;
    }
    rest = 0x83D60;
    i = 0;
    while (rest < t) {
        i++;
        rest += 0x34BC0;
        if (i >= 10) {
            i = 10;
            break;
        }
    }
    gEndingTimeScore = 100 - i * 10;
    if (gEndingSavedState.Save_cnt >= 20) {
        gEndingSaveScore = 0;
    } else {
        gEndingSaveScore = 100 - gEndingSavedState.Save_cnt * 5;
    }
    if (gEndingSavedState.Cure_cnt >= 6) {
        gEndingCureScore = 0;
    } else {
        gEndingCureScore = 100 - gEndingSavedState.Cure_cnt * 15;
    }
    gEndingRank = gEndingTimeScore + gEndingSaveScore + gEndingCureScore;
    if (G.Status_flg & STATUS_ENDLESS_WEAPON) {
        if (gEndingRank >= 50) {
            gEndingRank -= 50;
        } else {
            gEndingRank = 0;
        }
    }
    i = 0;
    r = ranks;
    while (gEndingRank < r[i]) {
        i++;
    }
    gEndingRank = i;
    if (G.Status_flg & STATUS_EASY) {
        return;
    }
    if (gEndingTimeScore == 100 && gEndingRank < 2) {
        if (ending_find_item_in_save(0x11) == 0) {
            gEndingTextSlots[19].color = 0x808080;
            gEndingFlags |= ENDING_R_LAUNCHER | ENDING_NEW_WEAPON;
        } else {
            goto clear11;
        }
    } else if (ending_find_item_in_save(0x11) != 0) {
    clear11:
        gEndingTextSlots[19].color = 0;
        gEndingFlags |= ENDING_R_LAUNCHER;
    }
    if (G.Status_flg & STATUS_SCENARIO_B) {
        if (gEndingCureScore == 100 && gEndingRank < 2) {
            if (ending_find_item_in_save(0xF) == 0) {
                gEndingTextSlots[18].color = 0x808080;
                gEndingFlags |= ENDING_S_MACHINE_GUN | ENDING_NEW_WEAPON;
            } else {
                goto clearF;
            }
        } else if (ending_find_item_in_save(0xF) != 0) {
        clearF:
            gEndingTextSlots[18].color = 0;
            gEndingFlags |= ENDING_S_MACHINE_GUN;
        }
        if (gEndingSaveScore == 100 && gEndingRank < 2) {
            if (ending_find_item_in_save(0x12) == 0) {
                gEndingTextSlots[20].color = 0x808080;
                gEndingFlags |= ENDING_GATLING_GUN | ENDING_NEW_WEAPON;
            } else {
                goto clear12;
            }
        } else if (ending_find_item_in_save(0x12) != 0) {
        clear12:
            gEndingTextSlots[20].color = 0;
            gEndingFlags |= ENDING_GATLING_GUN;
        }
        if (Flg_ck(gEndingSavedState.Zapping_flg, ZAPPING_FLG_4TH_SURVIVOR_GIVEN) != 0) {
            if (Flg_ck(gEndingSavedState.Zapping_flg, ZAPPING_FLG_TOFU_GIVEN) == 0 && gEndingSavedState.clear_count >= 2) {
                Flg_on(gEndingSavedState.Zapping_flg, ZAPPING_FLG_TOFU_GIVEN);
                gEndingFlags |= ENDING_NEW_TOFU;
            }
        } else if (gEndingRank == 0) {
            Flg_on(gEndingSavedState.Zapping_flg, ZAPPING_FLG_4TH_SURVIVOR_GIVEN);
            gEndingFlags |= ENDING_NEW_4TH_SURVIVOR;
        }
        if (Flg_ck(gEndingSavedState.Item_flg, ITEM_FLG_SPECIAL_KEY) == 0) {
            if (Flg_ck(gEndingSavedState.Zapping_flg, ZAPPING_FLG_SPECIAL_KEY_MISSED) != 0) {
                gEndingFlags |= ENDING_SPECIAL_KEY_MISSED;
            }
        }
    } else {
        if (ending_find_item_in_save(0xF) != 0) {
            gEndingTextSlots[18].color = 0;
            gEndingFlags |= ENDING_S_MACHINE_GUN;
        }
        if (ending_find_item_in_save(0x12) != 0) {
            gEndingTextSlots[20].color = 0;
            gEndingFlags |= ENDING_GATLING_GUN;
        }
        if (Flg_ck(gEndingSavedState.Item_flg, ITEM_FLG_SPECIAL_KEY) == 0) {
            Flg_on(gEndingSavedState.Zapping_flg, ZAPPING_FLG_SPECIAL_KEY_MISSED);
        }
    }
}

/* Where the saved state holds item id (ITEM_R_LAUNCHER and ITEM_S_MACHINE_GUN only with a count of 0xFF), searched
   from the end: i + 1 in Item_work, (i + 1) << 16 in Item_boxwork, 0 when it is in neither. */

s32 ending_find_item_in_save(u8 id) {
    s32 i;

    i = 11;
    do {
        i--;
        if (gEndingSavedState.Item_work[i].Id == id) {
            if ((gEndingSavedState.Item_work[i].Id != ITEM_R_LAUNCHER &&
                gEndingSavedState.Item_work[i].Id != ITEM_S_MACHINE_GUN) ||
                gEndingSavedState.Item_work[i].Num == 0xFF) {
                return ++i;
            }
        }
    } while (i != 0);
    i = 64;
    do {
        i--;
        if (gEndingSavedState.Item_boxwork[i].Id == id) {
            if ((gEndingSavedState.Item_boxwork[i].Id != ITEM_R_LAUNCHER &&
                gEndingSavedState.Item_boxwork[i].Id != ITEM_S_MACHINE_GUN) ||
                gEndingSavedState.Item_boxwork[i].Num == 0xFF) {
                return ++i << 16;
            }
        }
    } while (i != 0);
    return 0;
}

/* Fills G: scenario, the room and position, the counters, and fields from
   gEndingSavedState. */
void ending_setup_next_game(void) {
    u8 table[5] = { 0xF, 0x10, 0xF, 0x10, 0x11 };
    Global *g = &G;
    s32 n;

    if (g->System_flg & SYS_4TH_SURVIVOR) {
        g->scenario = 4;
    } else if (g->Status_flg & STATUS_SCENARIO_B) {
        g->scenario = 1;
        if (g->Status_flg & STATUS_CLAIRE) {
            g->scenario = 3;
        }
    } else {
        g->scenario = 0;
        if (g->Status_flg & STATUS_CLAIRE) {
            g->scenario = 2;
        }
    }
    if (g->options & OPTION_ITEM_SEED_MASK) {
        s32 r;
        u8 old;

        gRandomSeed = osGetCount();
        old = g->options >> 4;
        r = random_1_to_15();
        while (old == (u8) r) {
            s32 next;

            next = random_1_to_15();
            r = next;
        }
        g->options = (g->options & (OPTION_BLOOD_COLOR_MASK | OPTION_VIOLENCE_MASK)) | (r << 4);
    }
    ending_load_init_tbl();
    if (G.System_flg & SYS_4TH_SURVIVOR) {
        g->Stage_no = 2;
        g->Room_no = 4;
        g->Cut_no = 3;
        g->Player.M.t.x = -0x1CFF;
        g->Player.M.t.z = -0x5FAC;
        g->Player.M.t.y = 0;
        g->Player.Cdir.y = 0x800;
        if (G.System_flg & SYS_TOFU) {
            g->Player.Id = 0xD;
            g->Pl_id = 0xD;
            g->Player_life = 0x190;
            g->Pl_life = 0x190;
            g->Player.Life = 0x190;
            g->partner_life = 0x190;
        } else {
            g->Player.Id = 0xC;
            g->Pl_id = 0xC;
            g->Player_life = 0xC8;
            g->Pl_life = 0xC8;
            g->Player.Life = 0xC8;
            g->partner_life = 0xC8;
        }
    } else {
        if (G.Status_flg & STATUS_SCENARIO_B) {
            g->Room_no = 4;
            g->Stage_no = 0;
            g->Cut_no = 0;
            g->Player.M.t.x = -0x4600;
            g->Player.M.t.z = -0x54DA;
            g->Player.M.t.y = 0;
            g->Player.Cdir.y = 0x190;
        } else {
            g->Stage_no = 0;
            g->Room_no = 0;
            g->Cut_no = 0;
            g->Player.M.t.x = 0x4972;
            g->Player.M.t.z = -0xC5C;
            g->Player.M.t.y = 0;
            g->Player.Cdir.y = 0x800;
        }
        g->Player.Id = 0;
        g->Pl_id = 0;
        if (G.Status_flg & STATUS_CLAIRE) {
            g->Player.Id = 1;
            g->Pl_id = 1;
        }
        g->Player_life = 0xC8;
        g->Pl_life = 0xC8;
        g->Player.Life = 0xC8;
        g->partner_life = 0xC8;
        g->partner_flags = 0;
    }
    gStatusInitByEnding = 1;
    Status_init();
    Status_init_m();
    gStatusInitByEnding = 0;
    g->Game_play_time = 0;
    g->Max_item_num = 8;
    g->Stereo = g->Sound_mode;
    g->Save_area = table[G.scenario];
    g->Vol_Se = Volume_Se;
    g->Vol_Bgm = Volume_Bgm;
    g->Key_idx = Main.Key_idx;
    g->Pl_poison_down = 0;
    g->Player.Poison_down = 0;
    g->Pl_poison_timer = 0;
    g->Player.Poison_timer = 0;
    g->Dummy16 = gEndingSavedState.Save_cnt;
    g->Status_flg = g->Status_bak = g->Status_flg & (STATUS_EASY | STATUS_SCENARIO_B | STATUS_CLAIRE);
    if (G.System_flg & SYS_4TH_SURVIVOR) {
        Flg_on((u32 *) &g->Status_flg, STATUS_FLG_4TH_SURVIVOR);
        Flg_on((u32 *) &g->Status_bak, STATUS_FLG_4TH_SURVIVOR);
    }
    if (G.System_flg & SYS_TOFU) {
        Flg_on((u32 *) &g->Status_flg, STATUS_FLG_4TH_SURVIVOR);
        Flg_on((u32 *) &g->Status_bak, STATUS_FLG_4TH_SURVIVOR);
    }
    g->Cure_cnt = 0;
    g->Save_cnt = 0xFFFF;
    if (!(G.System_flg & SYS_4TH_SURVIVOR)) {
        g->Zonbi_cnt = gEndingSavedState.Zonbi_cnt;
        if (G.Status_flg & STATUS_SCENARIO_B) {
            g->Front_play_time = 0;
            g->clear_count = gEndingSavedState.clear_count;
            g->Zapping_flg[0] = gEndingSavedState.Zapping_flg[0];
            g->Zapping_flg[1] = gEndingSavedState.Zapping_flg[1];
        } else {
            g->Front_play_time = 0;
            g->clear_count = gEndingSavedState.clear_count + 1;
            if (Flg_ck(gEndingSavedState.Zapping_flg, ZAPPING_FLG_TOFU_GIVEN) != 0) {
                Flg_on(&g->Zapping_flg[0], ZAPPING_FLG_TOFU_GIVEN);
            }
            if (Flg_ck(gEndingSavedState.Zapping_flg, ZAPPING_FLG_4TH_SURVIVOR_GIVEN) != 0) {
                Flg_on(&g->Zapping_flg[0], ZAPPING_FLG_4TH_SURVIVOR_GIVEN);
            }
        }
        n = 2;
        g->Weapon_mugen = gEndingSavedState.Weapon_mugen & FLG_BIT(WEAPON_MUGEN_NO_AUTO_AIM);
        if (gEndingFlags & ENDING_S_MACHINE_GUN) {
            g->Item_boxwork[n].Id = ITEM_S_MACHINE_GUN;
            g->Item_boxwork[n].Num = 0xFF;
            g->Item_boxwork[n].Size = 1;
            n++;
        }
        if (gEndingFlags & ENDING_R_LAUNCHER) {
            g->Item_boxwork[n].Id = ITEM_R_LAUNCHER;
            g->Item_boxwork[n].Num = 0xFF;
            g->Item_boxwork[n].Size = 1;
            n++;
        }
        if (gEndingFlags & ENDING_GATLING_GUN) {
            Flg_on((u32 *) &g->Weapon_mugen, ITEM_GATLING_GUN);
            g->Item_boxwork[n].Id = ITEM_GATLING_GUN;
            g->Item_boxwork[n].Num = 1;
            g->Item_boxwork[n].Size = 1;
        }
    }
}

/* Reads the init table file and copies the entry for scenario over the state, keeping the options and the file
   menu's list 3. */
void ending_load_init_tbl(void) {
    u8 list[9];
    u8(*Init_tbl)[sizeof(SaveBlock)] = (u8(*)[sizeof(SaveBlock)])ALIGN8(gRoomHeap);
    Global *g = &G;
    u8 nibbles;
    s32 i;

    g->pFree_work = gRoomHeap;
    Cd_read(0x1F94, Init_tbl, 0, "Init tbl");
    Init_tbl += g->scenario;
    nibbles = g->options;
    for (i = 0; i < 8; i++) {
        list[i] = G.file_list3[i];
    }
    list[8] = G.file_list3_count;
    memcpy(&g->Card_head, Init_tbl, sizeof(SaveBlock));
    G.options = nibbles;
    for (i = 0; i < 8; i++) {
        G.file_list3[i] = list[i];
    }
    G.file_list3_count = list[8];
}

// result is tested without ever being set: the game's own slip.
void ending_show_picture(u8 id) {
    s32 result;

    request_background_picture(gEndingPictureFiles[id]);
    if (result == -1) {
        gEndingPictureFlags |= ENDING_PICTURE_FAILED;
    }
}

void ending_set_fade_level(s32 i, s16 v, s32 unused2, s32 unused3) {
    FADE *ch = &Main.fades[i];

    ch->Kido = v;
}

void credits_line_from_bits(u16 **cursor, u8 **bits) {
    u16 *p = *cursor;
    u8 *b = *bits;
    u32 i;
    u32 j;

    for (i = 0; i < 40; i++) {
        for (j = 0; j < 8; j++) {
            *p++ = ((b[i] >> j) & 1) ? 0xFFFF : 1;
        }
    }
    b += 40;
    *bits = b;
    *cursor = p;
}

void credits_line_from_rgb(u16 **cursor, u8 **rgb) {
    u8 *s = *rgb;
    u16 *p = *cursor;
    u32 i;

    for (i = 0; i < 320; i++) {
        *p++ = ((s[2] >> 3) << 1) + ((s[1] >> 3) << 6) + ((s[0] >> 3) << 11) | 1;
        s += 3;
    }
    *cursor = p;
    *rgb = s;
}

void credits_line_blank(u16 **cursor) {
    u16 *p = *cursor;
    u32 i;

    for (i = 0; i < 320; i++) {
        *p++ = 0;
    }
    *cursor = p;
}

/* Finds the entry of gCreditsSections that holds index line, loads its file (once; kind 2 has none) at
   gDepthBuffer, or 0x17700 past it for kind 1, and returns its kind; -1 when no entry holds it. */
s32 credits_load_line_source(u32 line) {
    u32 start = 0;
    u32 i;
    s32 buf;

    for (i = 0; i < 9; i++) {
        if (line >= start && line < start + gCreditsSections[i].count) {
            if (gCreditsLoadedSection != i && gCreditsSections[i].kind != 2) {
                buf = gDepthBuffer;
                gCreditsReadPtr = gCreditsSections[i].kind != 0 ? buf + 0x17700 : buf;
                Cd_read(gCreditsSections[i].file, (void *)gCreditsReadPtr, 0, NULL);
                gCreditsLoadedSection = i;
            }
            return gCreditsSections[i].kind;
        }
        start += gCreditsSections[i].count;
    }
    return -1;
}

void credits_hold_frames(s32 frames) {
    s32 flag = gIsDrawingToFrameBuffer0 == 0;

    while (--frames != 0) {
        gIsDrawingToFrameBuffer0 = flag;
        Task_sleep(1);
    }
}

void credits_pause_at_line(s32 id) {
    u32 i = 0;
    CreditsPause *b = gCreditsPauses;

    for (; i < 3; i++) {
        if (id == b->id) {
            credits_hold_frames(b->frames);
        }
        b++;
    }
}

void credits_scroll(void) {
    u32 total;
    u32 i;
    u32 j;
    s32 src;
    s32 dst;
    u64 *s;
    u64 *d;

    gCreditsLoadedSection = -1;
    total = 0;
    Bg_set_mode(1, 0);
    for (i = 0; i < 9; i++) {
        total += gCreditsSections[i].count;
    }
    i = 0;
    while (i < total) {
        u16 *cursor;

        src = gIsDrawingToFrameBuffer0 == 0 ? gFrameBuffer0 : gSecondFramebuffer;
        dst = gIsDrawingToFrameBuffer0 == 0 ? gSecondFramebuffer : gFrameBuffer0;
        s = (u64 *)(src + gScreenWidth * 2);
        d = (u64 *)dst;
        for (j = 0; j < (gScreenWidth * (gScreenHeight - 1)) >> 2; j += 4) {
            d[j] = s[j];
            d[j + 1] = s[j + 1];
            d[j + 2] = s[j + 2];
            d[j + 3] = s[j + 3];
        }
        cursor = (u16 *)(dst + (gScreenWidth * gScreenHeight - gScreenWidth) * 2);
        switch ((u32)credits_load_line_source(i)) {
        case 0:
            credits_line_from_bits(&cursor, (u8 **)&gCreditsReadPtr);
            break;
        case 1:
            credits_line_from_rgb(&cursor, (u8 **)&gCreditsReadPtr);
            break;
        case 2:
            credits_line_blank(&cursor);
            break;
        }
        Task_sleep(1);
        credits_pause_at_line(i);
        i++;
    }
    G.task1_gdl = dl_clear_both_framebuffers(G.task1_gdl);
    Task_sleep(1);
}
