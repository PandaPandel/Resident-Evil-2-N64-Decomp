#include "common.h"
#include "config.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gfx.h"
#include "main.h"
#include "monitor.h"
#include "pad.h"
#include "player.h"
#include "sched.h"
#include "snd.h"

/* One 8-byte row of Cnf_work: the flags, the page, a string number, a position. */
typedef struct CNF_SPR {
    /* 0x0 */ u8 Be_flg;
    /* 0x1 */ u8 Id;
    /* 0x2 */ u8 Otz;
    /* 0x3 */ u8 Chars;
    /* 0x4 */ s16 Ofs_x;
    /* 0x6 */ u16 Ofs_y;
} CNF_SPR;

/* One 0xE10-byte page of Cnf_Oprim; pOprim walks the current one. */
typedef struct OptionsPrimPage {
    /* 0x000 */ POLY_FT4 polys[90];
} OptionsPrimPage;

void Config_main(void);
void Config_fade_in_wait(void);
void Config_fade_out_set(void);
void Config_fade_out_wait(void);
void Config_exit(void);
void Config_padd_opt(void);
void Config_padd_con(void);
void Config_padd_snd(void);
void Config_padd_res(void);
void Config_lrgb(void);

/* A page's rows of Cnf_work: the first and how many. */
typedef struct MODE {
    /* 0x0 */ u8 Moji_tbl_top;
    /* 0x1 */ u8 Moji_Nobj;
} MODE; /* size = 0x2 */

/* A letter's place and size in the options' font picture. */
typedef struct P_XY {
    /* 0x0 */ u8 Hot_x;
    /* 0x1 */ u8 Hot_y;
    /* 0x2 */ u8 W;
    /* 0x3 */ u8 H;
} P_XY; /* size = 0x4 */

MODE Cnf_st[] = {
    { 0, 0xC },
    { 0xC, 0x1B },
    { 0x27, 0x10 },
    { 0x37, 2 },
    { 0x39, 6 },
};

P_XY Cnf_char[] = {
    { 0, 0, 0xD, 0xE },
    { 0xF, 0, 0xD, 0xE },
    { 0x1D, 0, 0xD, 0xE },
    { 0x2B, 0, 0xD, 0xE },
    { 0x3A, 0, 0xB, 0xE },
    { 0x47, 0, 0xB, 0xE },
    { 0x54, 0, 0xE, 0xE },
    { 0xE1, 0xE, 0xC, 0xE },
    { 0x66, 0, 6, 0xE },
    { 0x70, 0, 0xD, 0xE },
    { 0x7F, 0, 0xB, 0xE },
    { 0x8C, 0, 0xE, 0xE },
    { 0x9A, 0, 0xD, 0xE },
    { 0xA8, 0, 0xE, 0xE },
    { 0xB7, 0, 0xB, 0xE },
    { 0xC5, 0, 0xD, 0xE },
    { 0xD4, 0, 0xA, 0xE },
    { 0xE1, 0, 0xC, 0xE },
    { 0xEE, 0, 0xD, 0xE },
    { 0, 0xE, 0xE, 0xE },
    { 0xE, 0xE, 0xE, 0xE },
    { 0x1C, 0xE, 0xE, 0xE },
    { 0x2A, 0xE, 0xE, 0xE },
    { 0x38, 0xE, 0xE, 0xE },
    { 0x46, 0xE, 0xE, 0xE },
    { 0x54, 0xE, 0xE, 0xE },
    { 0x62, 0xE, 0xE, 0xE },
    { 0x70, 0xE, 0xE, 0xE },
    { 0x7E, 0xE, 0xE, 0xE },
    { 0x8C, 0xE, 0xE, 0xE },
    { 0x9A, 0xE, 0xE, 0xE },
    { 0xA8, 0xE, 0xE, 0xE },
    { 0xB6, 0xE, 0xE, 0xE },
    { 0xC6, 0xE, 8, 0xE },
    { 0xF0, 0xE, 0xA, 0xE },
    { 0x20, 0x30, 0xE, 0xE },
    { 0xF0, 0xE, 0xA, 0xE },
    { 0xD3, 0xF, 0xB, 0xE },
    { 0xA4, 0x30, 0x5A, 0xE },
    { 0x28, 0x20, 0x48, 0x10 },
    { 0x37, 0x30, 0x29, 0x10 },
    { 0x70, 0x20, 0x48, 0x10 },
    { 0x70, 0x30, 0x48, 0x10 },
    { 0, 0x20, 0xE, 0xE },
    { 0xE, 0x20, 0xE, 0xE },
    { 0, 0x30, 0xE, 0xE },
    { 0xE, 0x30, 0xE, 0xE },
    { 0xB8, 0x20, 0x47, 0x10 },
    { 0xB8, 0x30, 0x47, 0x10 },
    { 0x94, 0x20, 2, 5 },
    { 0x94, 0x20, 2, 1 },
    { 0x94, 0x20, 2, 3 },
    { 0x1C, 0x38, 0x40, 8 },
    { 0x1C, 0x38, 0x2A, 8 },
    { 0x1C, 0x38, 0x14, 8 },
    { 0x60, 0x30, 0xD, 0xE },
    { 0, 0x40, 0x40, 0x30 },
    { 0, 0x70, 0x40, 0x30 },
    { 0, 0xA0, 0x40, 0x30 },
    { 0x40, 0x40, 0x40, 0x30 },
    { 0x40, 0x70, 0x40, 0x30 },
    { 0x40, 0xA0, 0x40, 0x30 },
    { 0x80, 0x40, 0x40, 0x30 },
    { 0x80, 0x70, 0x40, 0x30 },
    { 0x80, 0xA0, 0x3E, 0x2E },
    { 0, 0xD0, 0x3E, 0x2E },
    { 0xC0, 0x70, 0x3E, 0x2E },
    { 0x40, 0xD0, 0x3E, 0x2E },
    { 0xC0, 0xA0, 0x3E, 0x2E },
    { 0x80, 0xD0, 0x3E, 0x2E },
    { 0xC0, 0x40, 0x3E, 0x2E },
    { 0xC0, 0xD0, 0x3E, 0x2E },
};

CNF_SPR Cnf_work[] = {
    { 0x27, 0, 10, 17, 37, 80 },
    { 5, 0, 10, 18, 37, 100 },
    { 5, 0, 10, 19, 37, 120 },
    { 5, 0, 10, 20, 37, 140 },
    { 5, 0, 10, 21, 37, 167 },
    { 0x40, 0, 10, 26, 206, 80 },
    { 0x40, 0, 10, 27, 206, 80 },
    { 0x40, 0, 10, 28, 206, 80 },
    { 0x40, 0, 10, 29, 206, 80 },
    { 0x40, 0, 10, 22, 210, 100 },
    { 0x40, 0, 10, 23, 176, 100 },
    { 1, 0, 10, 16, 125, 51 },
    { 0x40, 1, 10, 26, 195, 20 },
    { 0x40, 1, 10, 27, 195, 20 },
    { 0x40, 1, 10, 28, 195, 20 },
    { 0x40, 1, 10, 29, 195, 20 },
    { 5, 1, 10, 21, 209, 37 },
    { 0, 1, 10, 41, 181, 20 },
    { 1, 1, 11, 42, 181, 20 },
    { 0, 1, 10, 43, 270, 20 },
    { 1, 1, 11, 44, 270, 20 },
    { 0, 1, 10, 48, 123, 91 },
    { 0, 1, 10, 46, 31, 89 },
    { 0, 1, 10, 40, 239, 137 },
    { 0, 1, 10, 39, 202, 157 },
    { 0, 1, 10, 37, 202, 117 },
    { 0, 1, 10, 38, 181, 137 },
    { 0, 1, 10, 48, 123, 91 },
    { 0, 1, 10, 46, 31, 89 },
    { 0, 1, 10, 40, 239, 137 },
    { 0, 1, 10, 39, 202, 157 },
    { 0, 1, 10, 37, 202, 117 },
    { 0, 1, 10, 45, 164, 137 },
    { 0, 1, 10, 47, 136, 91 },
    { 0, 1, 10, 49, 50, 91 },
    { 0, 1, 10, 40, 239, 137 },
    { 0, 1, 10, 39, 202, 157 },
    { 0, 1, 10, 37, 202, 117 },
    { 0, 1, 10, 38, 181, 137 },
    { 5, 2, 10, 22, 37, 83 },
    { 5, 2, 10, 24, 37, 108 },
    { 5, 2, 10, 25, 37, 131 },
    { 5, 2, 10, 21, 37, 167 },
    { 5, 2, 10, 23, 176, 83 },
    { 0, 2, 10, 31, 209, 108 },
    { 0, 2, 10, 31, 209, 131 },
    { 0, 2, 10, 41, 192, 108 },
    { 1, 2, 11, 42, 192, 108 },
    { 0, 2, 10, 43, 248, 108 },
    { 1, 2, 11, 44, 248, 108 },
    { 0, 2, 10, 41, 192, 131 },
    { 1, 2, 11, 42, 192, 131 },
    { 0, 2, 10, 43, 248, 131 },
    { 1, 2, 11, 44, 248, 131 },
    { 1, 2, 10, 18, 128, 51 },
    { 5, 3, 10, 21, 250, 202 },
    { 1, 3, 10, 19, 75, 38 },
    { 5, 4, 10, 35, 180, 122 },
    { 5, 4, 10, 33, 111, 122 },
    { 1, 4, 10, 55, 79, 94 },
    { 1, 4, 10, 55, 79, 94 },
    { 1, 4, 10, 34, 154, 122 },
    { 1, 4, 10, 34, 154, 122 },
    /* 63: the big letters behind pages 5 to 7 */
    { 1, 5, 20, 0, 32, 72 },
    { 1, 5, 20, 1, 32, 120 },
    { 1, 5, 20, 2, 96, 72 },
    { 1, 5, 20, 3, 96, 120 },
    { 1, 5, 20, 4, 160, 72 },
    { 1, 5, 20, 5, 160, 120 },
    { 1, 5, 20, 6, 224, 72 },
    { 1, 5, 20, 7, 224, 120 },
    { 1, 6, 20, 8, -120, 0 },
    { 1, 6, 20, 9, -60, 0 },
    { 1, 6, 20, 10, 0, 0 },
    { 1, 6, 20, 11, 60, 0 },
    { 1, 6, 20, 8, 120, 0 },
    { 1, 6, 20, 9, 180, 0 },
    { 1, 6, 20, 10, 240, 0 },
    { 1, 6, 20, 11, 300, 0 },
    { 1, 7, 20, 12, -120, 191 },
    { 1, 7, 20, 13, -60, 191 },
    { 1, 7, 20, 14, 0, 191 },
    { 1, 7, 20, 15, 60, 191 },
    { 1, 7, 20, 12, 120, 191 },
    { 1, 7, 20, 13, 180, 191 },
    { 1, 7, 20, 14, 240, 191 },
    { 1, 7, 20, 15, 300, 191 },
};

u8 Mojiretu[] = _CONFIG(
    "{PICTURE 1}{END}", "{PICTURE 2}{END}", "{PICTURE 3}{END}", "{PICTURE 4}{END}", "{PICTURE 5}{END}",
    "{PICTURE 6}{END}", "{PICTURE 7}{END}", "{PICTURE 8}{END}", "{PICTURE 9}{END}", "{PICTURE 10}{END}",
    "{PICTURE 11}{END}", "{PICTURE 12}{END}", "{PICTURE 13}{END}", "{PICTURE 14}{END}", "{PICTURE 15}{END}",
    "{PICTURE 16}{END}", "OPTION{END}", "BUTTON CONFIG.{END}", "SOUND{END}", "MONITOR ADJUST{END}",
    "EXIT GAME{END}", "BACK{END}", "STEREO{END}", "MONAURAL{END}", "BGM VOL.{END}", "SE VOL.{END}",
    "TYPE A{END}", "TYPE B{END}", "TYPE C{END}", "TYPE D{END}", "OK{END}", "OFF{END}", "CANCEL{END}",
    "YES{END}", "/{END}", "NO{END}", "G{END}", "{CANCEL}{END}", "{RUN}{END}", "{OK/ATTACK}{END}",
    "{STATUS}{END}", "{LEFT, GREEN}{END}", "{LEFT}{END}", "{RIGHT, GREEN}{END}", "{RIGHT}{END}",
    "{CANCEL/RUN}{END}", "{NO USE}{END}", "AUTO{END}", "MANUAL{END}", "AIM{END}", "{34}{END}", "{35}{END}",
    "{36}{END}", "{26}{END}", "H{END}", "EXIT THE GAME?{END}"
);

SPRT gOptionsControlSprites[] = {
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xE7, 0xE, 2, 0x27, 0x20, &gOptionsControlTex, 0x2B, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x9D, 0x39, 2, 0x10, 0, &gOptionsControlTex, 0x12, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xA1, 0x2D, 2, 0xAB, 0, &gOptionsControlTex, 0x35, 9 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD8, 0x7E, 2, 0x97, 0, &gOptionsControlTex, 0x3A, 0x12 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xF1, 0x19, 2, 0x1B, 0, &gOptionsControlTex, 0x19, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD9, 0xF, 2, 0x59, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x113, 0xF, 2, 0x6F, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xE7, 0xE, 2, 0x34, 0x20, &gOptionsControlTex, 0x2B, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x9D, 0x39, 2, 0x10, 0, &gOptionsControlTex, 0x12, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xA1, 0x2D, 2, 0xB7, 0, &gOptionsControlTex, 0x20, 9 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD8, 0x7E, 2, 0x83, 0, &gOptionsControlTex, 0x3A, 0x12 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xF1, 0x19, 2, 0x1B, 0, &gOptionsControlTex, 0x19, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD9, 0xF, 2, 0x59, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x113, 0xF, 2, 0x6F, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xE7, 0xE, 2, 0x41, 0x20, &gOptionsControlTex, 0x2B, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x9D, 0x39, 2, 4, 0, &gOptionsControlTex, 0x12, 9 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xA1, 0x2D, 2, 0xAB, 0, &gOptionsControlTex, 0x35, 9 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD8, 0x7E, 2, 0x97, 0, &gOptionsControlTex, 0x3A, 0x12 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xF1, 0x19, 2, 0x1B, 0, &gOptionsControlTex, 0x19, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD9, 0xF, 2, 0x59, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x113, 0xF, 2, 0x6F, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xE7, 0xE, 2, 0x4D, 0x20, &gOptionsControlTex, 0x2B, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x9D, 0x39, 2, 4, 0, &gOptionsControlTex, 0x12, 9 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xA1, 0x2D, 2, 0xB7, 0, &gOptionsControlTex, 0x20, 9 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD8, 0x7E, 2, 0x83, 0, &gOptionsControlTex, 0x3A, 0x12 },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xF1, 0x19, 2, 0x1B, 0, &gOptionsControlTex, 0x19, 0xA },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0xD9, 0xF, 2, 0x59, 0, &gOptionsControlTex, 0xA, 0xB },
    { { { 0xFF, 0xFF, 0xFF, 0 } }, 0x113, 0xF, 2, 0x6F, 0, &gOptionsControlTex, 0xA, 0xB },
};

u32 Botan_offset[] = {
    0xFFFC003F, 0xFFFC0FC0, 0xFFFFD000,
};

void (*Config_tblj[])(void) = {
    Config_fade_in_wait,
    Config_main,
    Config_fade_out_set,
    Config_fade_out_wait,
    Config_exit,
    Config_lrgb,
};

void (*Config_padd[])(void) = {
    Config_padd_opt,
    Config_padd_con,
    Config_padd_snd,
    Config_padd_clr,
    Config_padd_res,
};

TexImageHeader gOptionsFontTex;

/* The size of one more image's header; nothing names it. */
TexImageHeader gOptionsUnusedTex;

TexImageHeader gOptionsControlTex;
s32 gOptionsTexLoadAddr;
s32 gOptionsSavedScreenMode;
s32 gOptionsSavedPicture;
u8 gOptionsPictureIndex;
u8 gOptionsControlType;
u8 Cnf_debug;
u8 Cnf_status;
u8 gOptionsUnused;
u8 gOptionsVolumeStep;
u8 gOptionsFadeStarted;
s8 gOptionsVolumeRepeatCount;
u8 Cnf_cur[5];
u8 Cnf_r_no;
u8 Cnf_kido;
u8 gOptionsSavedScrlType;
u8 Cnf_mode_naw;
u8 Cnf_mode_next;
u8 Bak_cut;
u32 B_rgb;
LIGHT_CUT_DATA *pBak_light;
POLY_FT4 *pOprim;
u8 Suuji[1032];
OptionsPrimPage Cnf_Oprim[2];

void options_ctrl_reset_sprites(void) {
    SPRT *e = gOptionsControlSprites;

    e[5].clut = e[12].clut = e[19].clut = e[26].clut = 0;
    e[6].clut = e[13].clut = e[20].clut = e[27].clut = 0;
    if (Cnf_cur[Cnf_mode_naw] == 4) {
        e[0].clut = e[7].clut = e[14].clut = e[21].clut = 0;
        e[4].clut = e[11].clut = e[18].clut = e[25].clut = 0x20;
    } else {
        e[0].clut = e[7].clut = e[14].clut = e[21].clut = 0x20;
        e[4].clut = e[11].clut = e[18].clut = e[25].clut = 0;
    }
}

/* The screen's main loop. The name is not plain Config: the assembler keeps that word for a CPU register. */
void Config_screen(void) {
    Config_init();
    for (;;) {
        pOprim = Cnf_Oprim[G.Cbuf_id].polys;
        Config_tblj[Cnf_r_no]();
        Config_move();
        if (Cnf_mode_naw != 1) {
            Config_main_trans();
        } else {
            options_draw_control_type();
        }
        Task_sleep(1);
    }
}

/* Entry 1 of Config_tblj, run while no fade is under way. */
void Config_main(void) {
    Config_padd_main();
}

/* Entry 0 of Config_tblj: when the fade in is over, clears it and lets the page take input (Config_main). */
void Config_fade_in_wait(void) {
    RECT rect; // FAKE: never used, as the two fades below have one (without it 4 instructions differ)

    if (Fade_status(0) != 0) {
        Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
        Cnf_status &= ~CNF_ST_NEXT_PAGE;
        Cnf_r_no = 1;
        sched_hold_frame_ticks(1);
    }
}

/* Entry 2 of Config_tblj: starts the fade out, on two frames, once for each buffer. CNF_ST_NEXT_PAGE (another
   page follows) without page 1 or 3 on either side darkens only a box of the screen. */
void Config_fade_out_set(void) {
    sched_hold_frame_ticks(0);
    if (Cnf_status & CNF_ST_NEXT_PAGE) {
        Fade_set(FADE_BLACK, 0xC00, FADE_ALL, 1);
        if (Cnf_mode_next == 3 || Cnf_mode_naw == 3) {
            Fade_adjust(0, 0, 0xFFFF, NULL);
        } else if (Cnf_mode_next == 1 || Cnf_mode_naw == 1) {
            Fade_adjust(0, 0, 0xFFFF, NULL);
        } else {
            /* The rectangle { 0, 48, 320, 143 } with the bytes of its halfwords swapped, so it reads { 0, 0x3000, 0x4001,
               0x8F00 }. */
            RECT rect;

            *(u32 *) &rect.x = 0x3000;
            *(u32 *) &rect.w = 0x40018F00;
            Fade_adjust(0, 0, 0xFFFF, &rect);
        }
    } else {
        Fade_set(FADE_BLACK, 0x1800, FADE_ALL, 1);
        Fade_adjust(0, 0, 0xFFFF, NULL);
    }
    if (gOptionsFadeStarted) {
        Cnf_r_no = 3;
        gOptionsFadeStarted = 0;
    } else {
        gOptionsFadeStarted = 1;
    }
}

/* Entry 3 of Config_tblj: when the fade out is over, turns to page Cnf_mode_next and fades it in, loading its
   picture first for pages 1 and 3; without CNF_ST_NEXT_PAGE it goes to Config_exit. */
void Config_fade_out_wait(void) {
    if (Fade_status(0) != 0) {
        Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN | CNF_BE_PALE_BLUE;
        if (Cnf_status & CNF_ST_NEXT_PAGE) {
            Fade_set(FADE_BLACK, -0xC00, FADE_ALL, 1);
            if (Cnf_mode_next == 3 || Cnf_mode_naw == 3 || Cnf_mode_next == 1 || Cnf_mode_naw == 1) {
                if (Cnf_mode_next == 3 || Cnf_mode_next == 1) {
                    Bg_set_mode(4, 1);
                    Cnf_status |= CNF_ST_HIDE_COMMON_ROWS;
                    Bg_set_mode(3, 0);
                    if (Cnf_mode_next == 3) {
                        gOptionsPictureIndex = 1;
                    } else {
                        gOptionsPictureIndex = 0;
                    }
                    Cnf_r_no = 5;
                } else {
                    Bg_set_mode(4, 1);
                    Cnf_r_no = 0;
                    Cnf_status &= ~CNF_ST_HIDE_COMMON_ROWS;
                }
                Fade_adjust(0, 0x7FFF, 0xFFFF, NULL);
            } else {
                RECT rect;

                *(u32 *) &rect.x = 0x3000;
                *(u32 *) &rect.w = 0x40018F00;
                Fade_adjust(0, 0x7FFF, 0xFFFF, &rect);
                Cnf_r_no = 0;
            }
            Cnf_mode_naw = Cnf_mode_next;
            return;
        }
        Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
        Fade_adjust(0, 0x7FFF, 1, NULL);
        Cnf_r_no = 4;
    }
}

/* Sets up the options screen: keeps the picture, screen mode, scroll type and lights that Config_exit
   puts back, and loads the font. */
void Config_init(void) {
    RECT rect0; // never used
    RECT rect1;
    Global *g;
    u8 saved;
    u8 cb;

    Cnf_debug = 0;
    gStickAsDpadStack = (gStickAsDpadStack << 1) | 1;
    Task_suspend(0);
    gOptionsSavedPicture = gBgPictureFile;
    gOptionsSavedScreenMode = screen_get_mode();
    select_video_mode(0);
    Bg_set_mode(4, 1);
    g = &G;
    saved = g->Cbuf_id;
    g->Cbuf_id = 0;
    Fade_adjust(0, 0x7FFF, 1, NULL);
    g->Cbuf_id = 1;
    Fade_adjust(0, 0x7FFF, 1, NULL);
    cb = Main.Scrl_type;
    Main.Scrl_type = 0;
    g->Cbuf_id = saved;
    gOptionsSavedScrlType = cb;
    Pad_rep_set(PADD_C_DOWN | PADD_R | PADD_UP | PADD_RIGHT | PADD_DOWN | PADD_LEFT, 0xC04);
    Main.vsync_wait = 0;
    Bak_cut = g->Cut_no;
    if (g->pRoom != NULL) {
        pBak_light = g->pRoom->pLight;
    }
    Cnf_r_no = 0;
    Cnf_kido = 0;
    B_rgb = 0x2C808080;
    Cnf_status = 0;
    gOptionsPictureIndex = 0;
    gOptionsControlType = 0;
    Cnf_mode_next = 0;
    Cnf_mode_naw = 0;
    Cnf_cur[0] = 0;
    Cnf_cur[1] = 0;
    Cnf_cur[2] = 0;
    Cnf_cur[3] = 0;
    Cnf_cur[4] = 0;
    gOptionsFadeStarted = 0;
    gOptionsUnused = 0;
    gOptionsVolumeStep = 0;
    gOptionsTexLoadAddr = tim_load((s32)(gWorkHeap + 0x3B800), &gOptionsFontTex, 0x14C8, 1);
    Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
}

/* Puts back what Config_init kept and ends the task; with CNF_ST_RESET it asks to leave the game. */
void Config_exit(void) {
    RECT rect0; // never used

    Main.Scrl_type = gOptionsSavedScrlType;
    if (Cnf_status & CNF_ST_RESET) {
        G.System_flg |= SYS_RESET;
    }
    if (!(G.System_flg & SYS_OPTIONS)) {
        if (G.pRoom != NULL) {
            G.pRoom->pLight = pBak_light;
        }
        Main.vsync_wait = 2;
        G.Cut_no = Bak_cut;
        Bg_set_mode(0, 0);
    }
    Task_signal(0);
    select_video_mode(gOptionsSavedScreenMode);
    gBgBuffer1PictureFile = -1;
    gBgBuffer0PictureFile = -1;
    gStickAsDpadStack >>= 1;
    request_background_picture(gOptionsSavedPicture);
    request_room_depth_redraw();
    Task_exit();
}

/* Runs the page's entry of Config_padd unless the screen is being left (CNF_ST_LEAVING, CNF_ST_NEXT_PAGE);
   PADD_C_UP leaves from any page. */
void Config_padd_main(void) {
    if (!(Cnf_status & (CNF_ST_LEAVING | CNF_ST_NEXT_PAGE))) {
        if (G.Padd1_trg & PADD_C_UP) {
            Snd_se_stad(0x04050000, NULL);
            Cnf_r_no = 2;
        } else {
            Config_padd[Cnf_mode_naw]();
        }
    }
}

/* The first page's input: up and down move over its five rows; confirm opens a row's page, or leaves on the last
   row; cancel leaves. */
void Config_padd_opt(void) {
    options_ctrl_reset_sprites();
    if (G.Key_trg & KEY_CANCEL) {
        Cnf_status |= CNF_ST_LEAVING;
        Cnf_r_no = 2;
        Snd_se_stad(0x04050000, NULL);
        return;
    }
    if (G.Key_trg & KEY_OK) {
        if (Cnf_cur[Cnf_mode_naw] == 4) {
            Cnf_status |= CNF_ST_LEAVING;
            Cnf_r_no = 2;
            Snd_se_stad(0x04050000, NULL);
            return;
        }
        Cnf_status |= CNF_ST_NEXT_PAGE;
        Cnf_r_no = 2;
        Snd_se_stad(0x04060000, NULL);
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = Cnf_cur[Cnf_mode_naw] + 1;
        switch (Cnf_mode_next) {
        case 0:
            return;
        case 1:
            Cnf_cur[1] = G.Key_idx;
            gOptionsControlType = G.Key_idx;
            return;
        case 2:
            gOptionsVolumeStep = 1;
            gOptionsVolumeRepeatCount = 0;
            Config_suuji(0, Volume_Bgm, Cnf_mode_next);
            Config_suuji(3, Volume_Se, Cnf_mode_next);
            if (G.Sound_mode != 0) {
                Cnf_cur[Cnf_mode_next] = 4;
                return;
            }
            Cnf_cur[Cnf_mode_next] = 0;
            return;
        case 3:
        case 4:
            Cnf_cur[Cnf_mode_next] = 0;
            return;
        }
        return;
    }
    if (G.System_flg & SYS_KEY_REPEAT) {
        if (G.Padd1 & PADD_UP) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN |
                CNF_BE_PALE_BLUE;
            Cnf_cur[Cnf_mode_naw]--;
            if (Cnf_cur[Cnf_mode_naw] == 0xFF) {
                Cnf_cur[Cnf_mode_naw] = 0;
            } else {
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if (G.Padd1 & PADD_DOWN) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN |
                CNF_BE_PALE_BLUE;
            Cnf_cur[Cnf_mode_naw]++;
            if (Cnf_cur[Cnf_mode_naw] == 5) {
                Cnf_cur[Cnf_mode_naw] = 4;
            } else {
                Snd_se_stad(0x04040000, NULL);
            }
        }
    }
}

void options_draw_control_type(void) {
    SPRT *e = gOptionsControlSprites;
    s32 i;

    e += gOptionsControlType * 7;
    for (i = 7; i != 0; i--) {
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, e++, 0, 0);
    }
}

/* page controller update: left and right step through the four control types; BACK keeps the choice.
   WEAPON_MUGEN_NO_AUTO_AIM is on for an even type (pl_wep.cpp reads it). */
void Config_padd_con(void) {
    if (G.Key_trg & KEY_CANCEL) {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_ST_NEXT_PAGE;
        Snd_se_stad(0x04050000, NULL);
        return;
    }
    if ((G.Key_trg & KEY_OK) && Cnf_cur[Cnf_mode_naw] == 4) {
        if (gOptionsControlType & 1) {
            G.Weapon_mugen &= ~FLG_BIT(WEAPON_MUGEN_NO_AUTO_AIM);
        } else {
            G.Weapon_mugen |= FLG_BIT(WEAPON_MUGEN_NO_AUTO_AIM);
        }
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_ST_NEXT_PAGE;
        Main.Key_idx = G.Key_idx = gOptionsControlType;
        Snd_se_stad(0x04050000, NULL);
        return;
    }
    options_ctrl_reset_sprites();
    if (G.System_flg & SYS_KEY_REPEAT) {
        if (G.Padd1 & PADD_UP) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 4) {
                Snd_se_stad(0x04040000, NULL);
            }
            Cnf_cur[Cnf_mode_naw] = gOptionsControlType;
        }
        if (G.Padd1 & PADD_DOWN) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] != 4) {
                Snd_se_stad(0x04040000, NULL);
            }
            Cnf_cur[Cnf_mode_naw] = 4;
        }
        if ((G.Padd1 & PADD_LEFT) && Cnf_cur[Cnf_mode_naw] != 4) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Snd_se_stad(0x04040000, NULL);
            if (--gOptionsControlType == 0xFF) {
                gOptionsControlType = 3;
            }
            Cnf_cur[Cnf_mode_naw] = gOptionsControlType;
        }
        if ((G.Padd1 & PADD_RIGHT) && Cnf_cur[Cnf_mode_naw] != 4) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Snd_se_stad(0x04040000, NULL);
            if (++gOptionsControlType == 4) {
                gOptionsControlType = 0;
            }
            Cnf_cur[Cnf_mode_naw] = gOptionsControlType;
        }
    }
    if ((G.Padd1 & PADD_LEFT) && Cnf_cur[Cnf_mode_naw] != 4) {
        gOptionsControlSprites[5].clut = gOptionsControlSprites[12].clut =
            gOptionsControlSprites[19].clut = gOptionsControlSprites[26].clut = 0x20;
    }
    if ((G.Padd1 & PADD_RIGHT) && Cnf_cur[Cnf_mode_naw] != 4) {
        gOptionsControlSprites[6].clut = gOptionsControlSprites[13].clut =
            gOptionsControlSprites[20].clut = gOptionsControlSprites[27].clut = 0x20;
    }
    options_draw_control_type();
}

/* The row n below the current page's first. */
#define CNF_ROW(n) Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + (n)].Be_flg

/* The sound page's input: stereo or mono, and the BGM and SE volumes, which left and right step by 1, then by 10
   once held for ten steps. Cancel, or confirm on row 3, goes back to the first page. */
void Config_padd_snd(void) {
    Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
    Config_suuji(3, Volume_Se, Cnf_mode_naw);
    if ((G.Key_trg & KEY_CANCEL) ||
        ((G.Key_trg & KEY_OK) && Cnf_cur[Cnf_mode_naw] == 3)) {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_ST_NEXT_PAGE;
        Snd_se_stad(0x04050000, NULL);
        return;
    }
    if (G.Key_trg & KEY_OK) {
        return;
    }
    if (G.Padd1 & (PADD_RIGHT | PADD_LEFT)) {
        if ((u8) gOptionsVolumeRepeatCount >= 10) {
            gOptionsVolumeRepeatCount--;
            gOptionsVolumeStep = 10;
        }
    } else {
        gOptionsVolumeStep = 1;
        gOptionsVolumeRepeatCount = 0;
    }
    if (G.System_flg & SYS_KEY_REPEAT) {
        if (G.Padd1 & PADD_UP) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            CNF_ROW(Cnf_cur[Cnf_mode_naw]) = 5;
            if (Cnf_cur[Cnf_mode_naw] < 4) {
                Cnf_cur[Cnf_mode_naw]--;
                if (Cnf_cur[Cnf_mode_naw] == 0xFF) {
                    Cnf_cur[Cnf_mode_naw] = 0;
                } else {
                    Snd_se_stad(0x04040000, NULL);
                }
            }
        }
        if (G.Padd1 & PADD_DOWN) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 0 || Cnf_cur[Cnf_mode_naw] == 4) {
                CNF_ROW(Cnf_cur[Cnf_mode_naw]) = 1;
            } else {
                CNF_ROW(Cnf_cur[Cnf_mode_naw]) = 5;
            }
            if (Cnf_cur[Cnf_mode_naw] < 4) {
                Cnf_cur[Cnf_mode_naw]++;
                if (Cnf_cur[Cnf_mode_naw] == 4) {
                    Cnf_cur[Cnf_mode_naw] = 3;
                } else {
                    Snd_se_stad(0x04040000, NULL);
                }
            } else {
                Cnf_cur[Cnf_mode_naw] = 1;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if (G.Padd1 & PADD_LEFT) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            switch (Cnf_cur[Cnf_mode_naw]) {
            case 0:
                CNF_ROW(0) = 5;
                Cnf_cur[Cnf_mode_naw] = 4;
                G.Sound_mode = 1;
                Snd_sys_stereo(1);
                Snd_se_stad(0x04040000, NULL);
                break;
            case 1:
                gOptionsVolumeRepeatCount++;
                Volume_Bgm -= gOptionsVolumeStep;
                if (Volume_Bgm > 100) {
                    Volume_Bgm = 0;
                } else {
                    Snd_se_stad(0x04040000, NULL);
                }
                Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
                CNF_ROW(7) = 1;
                snd_track_set_volume(Seq_ctr[0].Seq_no, Seq_ctr[0].Vol.left, Seq_ctr[0].Vol.right);
                snd_track_set_volume(Seq_ctr[1].Seq_no, Seq_ctr[1].Vol.left, Seq_ctr[1].Vol.right);
                snd_track_set_volume(Seq_ctr[2].Seq_no, Seq_ctr[2].Vol.left, Seq_ctr[2].Vol.right);
                snd_apply_master_volume(1);
                break;
            case 2:
                gOptionsVolumeRepeatCount++;
                Volume_Se -= gOptionsVolumeStep;
                if (Volume_Se > 100) {
                    Volume_Se = 0;
                } else {
                    Snd_se_stad(0x04040000, NULL);
                }
                Config_suuji(3, Volume_Se, Cnf_mode_naw);
                CNF_ROW(11) = 1;
                snd_apply_master_volume(1);
                break;
            case 4:
                CNF_ROW(4) = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                G.Sound_mode = 0;
                Snd_sys_stereo(0);
                Snd_se_stad(0x04040000, NULL);
                break;
            }
        }
        if (G.Padd1 & PADD_RIGHT) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            switch (Cnf_cur[Cnf_mode_naw]) {
            case 0:
                CNF_ROW(0) = 5;
                Cnf_cur[Cnf_mode_naw] = 4;
                G.Sound_mode = 1;
                Snd_sys_stereo(1);
                Snd_se_stad(0x04040000, NULL);
                break;
            case 1:
                gOptionsVolumeRepeatCount++;
                Volume_Bgm += gOptionsVolumeStep;
                if (Volume_Bgm > 100) {
                    Volume_Bgm = 100;
                } else {
                    Snd_se_stad(0x04040000, NULL);
                }
                Config_suuji(0, Volume_Bgm, Cnf_mode_naw);
                CNF_ROW(9) = 1;
                snd_track_set_volume(Seq_ctr[0].Seq_no, Seq_ctr[0].Vol.left, Seq_ctr[0].Vol.right);
                snd_track_set_volume(Seq_ctr[1].Seq_no, Seq_ctr[1].Vol.left, Seq_ctr[1].Vol.right);
                snd_track_set_volume(Seq_ctr[2].Seq_no, Seq_ctr[2].Vol.left, Seq_ctr[2].Vol.right);
                snd_apply_master_volume(1);
                break;
            case 2:
                gOptionsVolumeRepeatCount++;
                Volume_Se += gOptionsVolumeStep;
                if (Volume_Se > 100) {
                    Volume_Se = 100;
                } else {
                    Snd_se_stad(0x04040000, NULL);
                }
                Config_suuji(3, Volume_Se, Cnf_mode_naw);
                CNF_ROW(13) = 1;
                snd_apply_master_volume(1);
                break;
            case 4:
                CNF_ROW(4) = 5;
                Cnf_cur[Cnf_mode_naw] = 0;
                G.Sound_mode = 0;
                Snd_sys_stereo(0);
                Snd_se_stad(0x04040000, NULL);
                break;
            }
        }
    }
    CNF_ROW(7) = 0;
    CNF_ROW(8) = 1;
    CNF_ROW(9) = 0;
    CNF_ROW(10) = 1;
    CNF_ROW(11) = 0;
    CNF_ROW(12) = 1;
    CNF_ROW(13) = 0;
    CNF_ROW(14) = 1;
    if (G.Padd1 & PADD_LEFT) {
        if (Cnf_cur[Cnf_mode_naw] == 1) {
            CNF_ROW(7) = 1;
            CNF_ROW(8) = 0;
        }
        if (Cnf_cur[Cnf_mode_naw] == 2) {
            CNF_ROW(11) = 1;
            CNF_ROW(12) = 0;
        }
    }
    if (G.Padd1 & PADD_RIGHT) {
        if (Cnf_cur[Cnf_mode_naw] == 1) {
            CNF_ROW(9) = 1;
            CNF_ROW(10) = 0;
        }
        if (Cnf_cur[Cnf_mode_naw] == 2) {
            CNF_ROW(13) = 1;
            CNF_ROW(14) = 0;
        }
    }
}

/* The picture page's input: confirm and cancel both go back to the first page. */
void Config_padd_clr(void) {
    u32 buttons = G.Key_trg;

    if (buttons & (KEY_OK | KEY_CANCEL)) {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_ST_NEXT_PAGE;
        Main.Scrl_type = Main.Scrl_type; /* the game reloads and rewrites this byte (lbu/sb) */
        if (buttons & KEY_OK) {
            Snd_se_stad(0x04060000, NULL);
        } else {
            Snd_se_stad(0x04050000, NULL);
        }
    }
}

/* page "exit the game" update: row 0 is no, row 1 yes. */
void Config_padd_res(void) {
    u32 buttons = G.Key_trg;

    if (buttons & KEY_CANCEL) {
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_ST_NEXT_PAGE;
        Snd_se_stad(0x04050000, NULL);
        return;
    }
    if (buttons & KEY_OK) {
        Snd_se_stad(0x04060000, NULL);
        if (Cnf_cur[Cnf_mode_naw] == 1) {
            Cnf_status |= CNF_ST_RESET;
            Cnf_r_no = 2;
            return;
        }
        Cnf_r_no = 2;
        Cnf_kido = 0;
        B_rgb = 0x2C808080;
        Cnf_mode_next = 0;
        Cnf_status |= CNF_ST_NEXT_PAGE;
        return;
    }
    if (G.System_flg & SYS_KEY_REPEAT) {
        if (G.Padd1 & PADD_UP) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            if (Cnf_cur[Cnf_mode_naw] == 2) {
                Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN |
                    CNF_BE_PALE_BLUE;
                if (Cnf_cur[Cnf_mode_naw] != 0) {
                    Snd_se_stad(0x04040000, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
        if (G.Padd1 & PADD_DOWN) {
            Cnf_kido = 0;
            B_rgb = 0x2C808080;
            Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN |
                CNF_BE_PALE_BLUE;
            if (Cnf_cur[Cnf_mode_naw] != 2) {
                Snd_se_stad(0x04040000, NULL);
            }
            Cnf_cur[Cnf_mode_naw] = 2;
        }
        if (Cnf_cur[Cnf_mode_naw] != 2) {
            if (G.Padd1 & PADD_LEFT) {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN |
                    CNF_BE_PALE_BLUE;
                if (Cnf_cur[Cnf_mode_naw] != 1) {
                    Snd_se_stad(0x04040000, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = 1;
            }
            if (G.Padd1 & PADD_RIGHT) {
                Cnf_kido = 0;
                B_rgb = 0x2C808080;
                Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg = CNF_BE_SHOWN |
                    CNF_BE_PALE_BLUE;
                if (Cnf_cur[Cnf_mode_naw] != 0) {
                    Snd_se_stad(0x04040000, NULL);
                }
                Cnf_cur[Cnf_mode_naw] = 0;
            }
        }
    }
}

/* Refreshes the current page's marks in the Cnf_work rows from the settings. */
void Config_move(void) {
    switch (Cnf_mode_naw) {
        case 0:
            Cnf_work[5].Be_flg = CNF_BE_SETTING;
            Cnf_work[6].Be_flg = CNF_BE_SETTING;
            Cnf_work[7].Be_flg = CNF_BE_SETTING;
            Cnf_work[8].Be_flg = CNF_BE_SETTING;
            Cnf_work[G.Key_idx + 5].Be_flg = CNF_BE_SHOWN | CNF_BE_SETTING;
            Cnf_work[9].Be_flg = CNF_BE_SETTING;
            Cnf_work[10].Be_flg = CNF_BE_SETTING;
            Cnf_work[G.Sound_mode + 9].Be_flg = CNF_BE_SHOWN | CNF_BE_SETTING;
            break;
        case 1: {
            u32 cnt0 = 18;
            u32 r0 = Cnf_st[1].Moji_tbl_top + 8;

            while (cnt0 != 0) {
                cnt0--;
                Cnf_work[r0 + cnt0].Be_flg = 0;
                Cnf_work[r0 + cnt0].Be_flg = (Botan_offset[gOptionsControlType] >> cnt0) & 1;
            }
            break;
        }
        case 2:
            if (Cnf_cur[2] == 0) {
                if (G.Sound_mode != 0) {
                    Cnf_cur[2] = 4;
                } else {
                    Cnf_cur[2] = 0;
                }
            }
            Config_suuji_trans();
            break;
    }
}

/* Draws the menu rows of Cnf_work, walking back from its end, each row's string as quads.
   From &Cnf_work[63] on are the big letters. The game compares for them, and gives both kinds the same texture. */
void Config_main_trans(void) {
    u16 flg;
    u8 *pChars;
    s32 pos_x;
    s32 pos_y;
    u32 cnt0;
    P_XY *pCnf_char;
    POLY_FT4 *pPoly;
    s32 u1;
    s32 v2;
    s32 x1;
    s32 y2;
    CNF_SPR *pCnf_work = (CNF_SPR *) Mojiretu;
    u32 rgb_code;

    if (Cnf_kido & 0x20) {
        B_rgb += 0x20202;
    } else {
        B_rgb -= 0x20202;
    }
    Cnf_kido++;
    prim_reset_state_cache();
    do {
        pCnf_work--;
        if (pCnf_work->Be_flg & CNF_BE_SHOWN) {
            flg = 0;
            if (pCnf_work->Id == Cnf_mode_naw) {
                Cnf_work[Cnf_st[Cnf_mode_naw].Moji_tbl_top + Cnf_cur[Cnf_mode_naw]].Be_flg |= CNF_BE_CURSOR | 0x2;
                rgb_code = 0x2C808080;
                if (pCnf_work->Be_flg & CNF_BE_PALE_BLUE) {
                    rgb_code = 0x2EA07070;
                }
                if (pCnf_work->Be_flg & CNF_BE_CURSOR) {
                    rgb_code = B_rgb;
                }
                if (pCnf_work->Be_flg & CNF_BE_SETTING) {
                    rgb_code = 0x2EFF5858;
                }
                flg = (Cnf_status & CNF_ST_HIDE_PAGE_ROWS) ? 0 : 0x8000;
            } else {
                if (pCnf_work->Id >= 5) {
                    rgb_code = 0x2C606060;
                    flg = 0x200;
                    if (G.Cbuf_id != 0) {
                        if (pCnf_work->Id == 6) {
                            pCnf_work->Ofs_x++;
                            if (pCnf_work->Ofs_x > 360) {
                                pCnf_work->Ofs_x = -119;
                            }
                        }
                        if (pCnf_work->Id == 7) {
                            pCnf_work->Ofs_x--;
                            if (pCnf_work->Ofs_x < -120) {
                                pCnf_work->Ofs_x = 359;
                            }
                        }
                    }
                }
                if (Cnf_status & CNF_ST_HIDE_COMMON_ROWS) {
                    flg = 0;
                }
            }
            if (flg) {
                pChars = Mojiretu;
                cnt0 = 0;

                while (pCnf_work->Chars != cnt0) {
                    if (*pChars == 0xFF) {
                        cnt0++;
                    }
                    pChars++;
                }
                pos_x = (u16)pCnf_work->Ofs_x;
                pos_y = pCnf_work->Ofs_y;
                while (*pChars != 0xFF) {
                    pCnf_char = &Cnf_char[*pChars];
                    pPoly = pOprim;
                    u1 = pCnf_char->Hot_x + pCnf_char->W;
                    v2 = pCnf_char->Hot_y + pCnf_char->H;
                    x1 = pCnf_char->W + pos_x;
                    y2 = pCnf_char->H + pos_y;

                    pPoly->col.w = byteswap32(rgb_code);
                    pPoly->x0 = pos_x;
                    pPoly->y0 = pos_y;
                    pPoly->u0 = pCnf_char->Hot_x;
                    pPoly->v0 = pCnf_char->Hot_y;
                    pPoly->clut = 0;
                    pPoly->x1 = x1;
                    pPoly->y1 = pos_y;
                    pPoly->u1 = u1;
                    pPoly->v1 = pCnf_char->Hot_y;
                    pPoly->tpage = 0x9E;
                    pPoly->x2 = pos_x;
                    pPoly->y2 = y2;
                    pPoly->u2 = pCnf_char->Hot_x;
                    pPoly->v2 = v2;
                    pPoly->x3 = x1;
                    pPoly->y3 = y2;
                    pPoly->u3 = u1;
                    pPoly->v3 = v2;
                    pPoly->col.c.code = 0;
                    pPoly->depth = 0;
                    if (pCnf_work < &Cnf_work[63]) {
                        pPoly->tex = &gOptionsFontTex;
                    } else {
                        pPoly->tex = &gOptionsFontTex;
                    }
                    pChars++;
                    G.task1_gdl = prim_draw_poly_ft4(G.task1_gdl, pPoly, 0);
                    pos_x += pCnf_char->W;
                    pOprim++;
                }
            }
        }
    } while (pCnf_work != Cnf_work);
}

/* Draws the six digits of Suuji, skipping a blank number's three. */
void Config_suuji_trans(void) {
    P_XY *pCnf_char;
    POLY_FT4 *pPoly;
    s32 u1;
    s32 v2;
    s32 x1;
    s32 y2;
    u16 pos_x[6] = { 0xED, 0xDF, 0xD1, 0xED, 0xDF, 0xD1 };
    u16 pos_y[6] = { 0x6C, 0x6C, 0x6C, 0x83, 0x83, 0x83 };
    u32 cnt0 = 6;

    prim_reset_state_cache();
    while (cnt0 != 0) {
        cnt0--;
        if (Suuji[cnt0] == 0xFF) {
            cnt0 -= 2;
        } else {
            pCnf_char = &Cnf_char[Suuji[cnt0]];
            pPoly = pOprim;
            u1 = pCnf_char->Hot_x + pCnf_char->W;
            v2 = pCnf_char->Hot_y + pCnf_char->H;
            x1 = pCnf_char->W + pos_x[cnt0];
            y2 = pCnf_char->H + pos_y[cnt0];

            pPoly->col.w = 0x2C58A058;
            pPoly->x0 = pos_x[cnt0];
            pPoly->y0 = pos_y[cnt0];
            pPoly->u0 = pCnf_char->Hot_x;
            pPoly->v0 = pCnf_char->Hot_y;
            pPoly->clut = 0;
            pPoly->x1 = x1;
            pPoly->y1 = pos_y[cnt0];
            pPoly->u1 = u1;
            pPoly->v1 = pCnf_char->Hot_y;
            pPoly->tpage = 0x9E;
            pPoly->x2 = pos_x[cnt0];
            pPoly->y2 = y2;
            pPoly->u2 = pCnf_char->Hot_x;
            pPoly->v2 = v2;
            pPoly->x3 = x1;
            pPoly->y3 = y2;
            pPoly->u3 = u1;
            pPoly->v3 = v2;
            pPoly->col.c.code = 0;
            pPoly->tex = &gOptionsFontTex;
            pPoly->depth = 0;
            G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, pPoly, 0);
            pOprim++;
        }
    }
}

/* loads the page's picture ("CONF_LD", file 0x14CA or 0x14C9), then for picture 0 the controller page's
   texture (0x14CB) too; if the last load returned -1 it sets CNF_DEBUG_LOAD_FAILED in Cnf_debug */
void Config_lrgb(void) {
    u16 files[2] = { 0x14CA, 0x14C9 };
    s32 r;

    r = Cd_read(files[gOptionsPictureIndex], gBgImageBuffer0, 0x80000000, "CONF_LD");
    bg_set_frame_image(gBgImageBuffer0);
    if (gOptionsPictureIndex == 0) {
        r = tim_load(gOptionsTexLoadAddr, &gOptionsControlTex, 0x14CB, 1);
    }
    if (r == -1) {
        Cnf_debug |= CNF_DEBUG_LOAD_FAILED;
    }
    Cnf_r_no = 0;
}

/* Writes n as three glyphs at Suuji[digit] (0x17 is '0', 0x37 a blank; 100 and up read
   as "001" backwards), or blanks them for 0, and sets the row's mark to match. */
void Config_suuji(s32 digit, u32 n, s32 row) {
    u32 tens;

    if (n != 0) {
        if (n >= 100) {
            Suuji[digit] = 0x17;
            Suuji[digit + 1] = 0x17;
            Suuji[digit + 2] = 0x18;
        } else {
            tens = n / 10;
            if (tens != 0) {
                Suuji[digit + 1] = tens + 0x17;
            } else {
                Suuji[digit + 1] = 0x37;
            }
            Suuji[digit] = n % 10 + 0x17;
            Suuji[digit + 2] = 0x37;
        }
        if (digit != 0) {
            Cnf_work[Cnf_st[row].Moji_tbl_top + 6].Be_flg = 0;
        } else {
            Cnf_work[Cnf_st[row].Moji_tbl_top + 5].Be_flg = 0;
        }
    } else {
        Suuji[digit] = 0xFF;
        Suuji[digit + 1] = 0xFF;
        Suuji[digit + 2] = 0xFF;
        if (digit != 0) {
            Cnf_work[Cnf_st[row].Moji_tbl_top + 6].Be_flg = CNF_BE_SHOWN;
        } else {
            Cnf_work[Cnf_st[row].Moji_tbl_top + 5].Be_flg = CNF_BE_SHOWN;
        }
    }
}
