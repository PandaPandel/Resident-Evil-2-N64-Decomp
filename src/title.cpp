#include "common.h"
#include "title.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "monitor.h"
#include "movie.h"
#include "pad.h"
#include "player.h"
#include "room.h"
#include "sce.h"
#include "sched.h"
#include "snd.h"
#include "spl.h"
#include "status.h"

/* The story's captions, and where each starts. Nothing in the game reads them. */
u8 gTitleStoryText[] = _(
    /* 0 */ "{SPEED 0}       They were parted by\n"
            "       an unescapable destiny.{SPEED 1}{PAGE 115}"
            "{SPEED 0}      This is just the beginning\n"
            "      of their worst nightmare.{SPEED 1}{END 115}",
    /* 1 */ "{SPEED 0}          At the same time,\n"
            "          at the same place.{SPEED 1}{PAGE 90}"
            "{SPEED 0}         You have to survive\n"
            "         this nightmare{SPEED 1}{PAGE 90}"
            "{SPEED 0}\n"
            "        to know the true end.{SPEED 1}{END 50}",
    /* 2 */ "{SPEED 0}\n"
            "    You once again stepped into{SPEED 1}{PAGE 60}"
            "{SPEED 0}\n"
            "    the world of survival horror.{SPEED 1}{PAGE 60}"
            "{SPEED 0}\n"
            "              Good luck...{SPEED 1}{END 35}",
    /* 3 */ "{SPEED 0}           Fighting foes is\n"
            "           not the only way{SPEED 1}{PAGE 115}"
            "{SPEED 0}\n"
            "        to survive this horror.{SPEED 1}{END 115}",
    /* 4 */ "{SPEED 0}\n"
            "            G... G-Virus...{SPEED 1}{PAGE 115}"
            "{SPEED 0}           I have to bring it\n"
            "           to Umbrella...{SPEED 1}{END 115}"
);

u16 gTitleStoryTextOffsets[] = { _offsets(gTitleStoryText) };

#include "subpl_tbl.h"

/* what the blood takes out of the picture, 0xRRGGBB00, by the option: blue blood, green, red; then the colours
   themselves */
u32 gTitleBloodColors[] = { 0xBFBF1000, 0xBF10BF00, 0x10BFBF00 };

u32 gTitleBloodColorsInv[] = { 0x4040EF00, 0x40EF4000, 0xEF404000 };

TILE gTitleFlashRects[] = {
    { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0x140, 0x28, 0 } } },
    { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 320, 0x28, 0, 0 } } },
    { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 200, 0x140, 0x28, 0 } } },
    { { 0, 0, 0, 0 }, { { 0, 0, 0, 0xC8 } }, { { 320, 0x28, 0, 0 } } },
};

TitleSpriteDef Moji_work_tbl[] = {
    { 32, 148, 256, 16, 0, 0, 1, 1 },
    { 32, 149, 256, 16, 0, 0, 1, 2 },
    { 107, 132, 102, 16, 0x4A, 0x20, 1, 1 },
    { 107, 133, 102, 16, 0x4A, 0x20, 1, 2 },
    { 106, 152, 102, 16, 0x4A, 0x10, 1, 1 },
    { 106, 153, 102, 16, 0x4A, 0x10, 1, 2 },
    { 126, 172, 66, 16, 0x5E, 0x30, 1, 1 },
    { 126, 173, 66, 16, 0x5E, 0x30, 1, 2 },
    { 88, 152, 42, 16, 0x1D, 0x21, 1, 1 },
    { 88, 153, 42, 16, 0x1D, 0x21, 1, 2 },
    { 183, 151, 38, 16, 0xA9, 0xD0, 1, 1 },
    { 183, 152, 38, 16, 0xA9, 0xD0, 1, 2 },
    { 183, 151, 70, 16, 0x48, 0xAF, 1, 1 },
    { 183, 152, 70, 16, 0x48, 0xAF, 1, 2 },
    { 183, 152, 65, 16, 0xB4, 0x21, 1, 1 },
    { 183, 153, 65, 16, 0xB4, 0x21, 1, 2 },
    { 183, 151, 45, 16, 0x2B, 0xD0, 1, 1 },
    { 183, 152, 45, 16, 0x2B, 0xD0, 1, 2 },
    { 99, 154, 120, 12, 0x7E, 0xEF, 1, 1 },
    { 99, 155, 120, 12, 0x7E, 0xEF, 1, 2 },
    { 95, 154, 81, 12, 0x16, 0xEF, 1, 1 },
    { 95, 155, 81, 12, 0x16, 0xEF, 1, 2 },
    { 50, 154, 81, 12, 0x19, 0xE1, 1, 1 },
    { 50, 155, 81, 12, 0x19, 0xE1, 1, 2 },
    { 178, 154, 108, 12, 0x6D, 0xE1, 1, 1 },
    { 178, 155, 108, 12, 0x6D, 0xE1, 1, 2 },
    { 88, 152, 74, 16, 0x30, 0x90, 1, 1 },
    { 88, 153, 74, 16, 0x30, 0x90, 1, 2 },
    { 182, 152, 52, 16, 0x8E, 0x90, 1, 1 },
    { 182, 153, 52, 16, 0x8E, 0x90, 1, 2 },
    { 32, 172, 256, 16, 0, 0xA0, 1, 1 },
    { 32, 173, 256, 16, 0, 0xA0, 1, 2 },
    { 32, 152, 128, 16, 0, 0xC0, 1, 1 },
    { 32, 153, 128, 16, 0, 0xC0, 1, 2 },
    { 160, 152, 256, 16, 0x80, 0xC0, 1, 1 },
    { 160, 153, 256, 16, 0x80, 0xC0, 1, 2 },
    { 32, 172, 256, 16, 0, 0xD0, 1, 1 },
    { 32, 173, 256, 16, 0, 0xD0, 1, 2 },
    { 320, 102, 128, 24, 0x80, 0x70, 0, 0 },
    { 32, 172, 256, 16, 0, 0xC0, 1, 1 },
    { 32, 173, 256, 16, 0, 0xC0, 1, 2 },
    { 32, 192, 256, 16, 0, 0xA0, 1, 1 },
    { 32, 193, 256, 16, 0, 0xA0, 1, 2 },
    { 32, 198, 256, 24, 0, 0x58, 0, 0 },
    { 100, 40, 75, 40, 0, 0, 0, 1 },
    { 25, 80, 128, 56, 0, 0x28, 0, 1 },
    { 153, 80, 128, 56, 0, 0x60, 0, 1 },
    { 281, 80, 12, 56, 0, 0x98, 0, 1 },
    { 150, 20, 128, 200, 0x80, 0, 1, 1 },
    { 18, 76, 128, 80, 0, 0, 0, 2 },
    { 146, 76, 128, 80, 0, 0x50, 0, 2 },
    { 274, 76, 128, 80, 0, 0xA0, 0, 2 },
};

u8 gStatusInitByEnding;
TITLE_WORK Ti;
TexImageHeader gTitlePageTex;
TexImageHeader gTitleMenuTex;
TexImageHeader gTitleBloodSwatchTex;

static s32 gTitleRowChoice;
static s32 gTitleTexEnd;
static u8 gTitleBloodSwatchPixels[2000];

/* Runs routine Main_rtn of Title_rtn_tbl, endlessly. */
void Title(void) {
    static void (*Title_rtn_tbl[])(void) = {
        Capcom_logo,
        Title_init,
        Title_main,
        title_extra_init,
        title_extra_dispatch,
    };
    gBgBuffer0PictureFile = -1;
    gBgBuffer1PictureFile = -1;
    gStickAsDpadStack = 1;
    Pad_rep_set(PADD_UP | PADD_DOWN, 0xA02);
    Ti.Main_rtn = 0;
    for (;;) {
        if (Ti.Main_rtn >= 2) {
            title_draw_dropping_sprites();
        }
        Title_rtn_tbl[Ti.Main_rtn]();
        Task_sleep(1);
    }
}

void Capcom_logo(void) {
    Snd_sys_init2();
    Snd_sys_core_set(0x11, 0);
    Main.Pollhost_flg = 2;
    Task_sleep(1);
    if (G.System_flg & SYS_OPENING_MOVIE) {
        Title_bg_load();
        while (Main.Pollhost_flg != 0) {
            Task_sleep(1);
        }
        Title_bg_reload();
        movie_request(0);
        while (G.System_flg & SYS_MOVIE) {
            Task_sleep(1);
        }
        if (Main.demo_skipped == 2) {
            G.System_flg &= ~SYS_OPENING_MOVIE;
        }
    } else {
        Title_bg_load();
        Title_bg_reload();
    }
    Main.Scrl_type = 1;
    if (G.System_flg & SYS_4TH_SURVIVOR) {
        Ti.Main_rtn = 3;
    } else {
        Ti.Main_rtn = 1;
    }
}

void Title_bg_load(void) {
    gTitleTexEnd = tim_load(gRoomHeap, &gTitleMenuTex, 0x14CC, 1);
}

void Title_bg_reload(void) {
    gTitleTexEnd = tim_load(gRoomHeap, &gTitleMenuTex, 0x14CC, 1);
    gTitlePageTex = gTitleMenuTex;
    gTitlePageTex.texels += 0x100;
    select_video_mode(0);
    request_background_picture(0x14BA);
}

/* The screen's first frame: loads the blood colour's swatch, clears its state, and fades in one of two
   ways by SYS_OPENING_MOVIE. */
void Title_init(void) {
    select_video_mode(0);
    tim_load((s32) gTitleBloodSwatchPixels, &gTitleBloodSwatchTex, 0x14D7, 0);
    Main.Scrl_type = 1;
    Main.vsync_wait = 0;
    Ti.drop_y = -0x2E;
    Ti.Sel_mode = 0;
    Ti.Cur = 0;
    Ti.Disp_cnt = 0;
    Ti.Disp_add = 1;
    Ti.Sub_rtn0 = 0;
    Ti.Sub_rtn1 = 0;
    Ti.Sub_rtn2 = 0;
    Ti.Stereo_bak = 0;
    Ti.Timer = 0;
    Ti.Rookie_cnt = 0;
    Ti.Rookie_flg = 0;
    Ti.flash = 0;
    Ti.drop_timer = -1;
    if (G.System_flg & SYS_OPENING_MOVIE) {
        G.System_flg &= ~SYS_OPENING_MOVIE;
        Title_bg_reload();
        Fade_set(FADE_COLOR, 0, FADE_ALL, 1);
        Fade_adjust(0, 0x7F80, 0, NULL);
        Ti.drop_y = 0xF0;
        Ti.Sub_rtn0 = 5;
    } else {
        Bg_set_mode(0, 0);
        Title_bg_reload();
        Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
        Fade_adjust(0, 0x7C00, 0, NULL);
        Ti.Add = -0x400;
        Ti.Kido = 0x7C00;
        Ti.Sub_rtn0 = 1;
    }
    Moji_set_work();
    Ti.Main_rtn += 1;
}

void Title_main(void) {
    static void (*Title_main_tbl[])(void) = {
        Title_main_wait,
        Title_main_select,
        Title_main_load,
        Title_main_game,
        Title_main_option,
        title_menu_replay_flash,
    };

    prim_reset_state_cache();
    Title_main_tbl[Ti.Sub_rtn0]();
}

void Title_main_game(void) {
    Task_lchain(7);
}

void Title_main_wait(void) {
    Ti.Kido += Ti.Add;
    Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
    Fade_adjust(0, Ti.Kido, 0, 0);
    if (Fade_status(0)) {
        Ti.Add = 0;
        Ti.Kido = -1;
    }
    if ((G.Padd1_trg & PADD_ANY) || Fade_status(0)) {
        if (G.Padd1_trg & PADD_ANY) {
            Snd_se_stad(0x04060000, NULL);
        }
        Ti.Add = -0x1000;
        Ti.Timer = 0;
        Ti.Sub_rtn0 = 1;
        Ti.Sub_rtn1 = 0;
        Ti.Sub_rtn2 = 0;
    }
    Moji_License();
}

void title_menu_replay_flash(void) {
    switch (Ti.Sub_rtn1) {
    case 0:
        Bg_set_mode(0, 0);
        Ti.flash = 0x36;
        Ti.drop_timer = 0x16;
        Ti.drop_y = 0;
        Ti.Sub_rtn1 = 1;
        /* fallthrough */
    case 1:
        Ti.Sub_rtn0 = 1;
        Ti.Sub_rtn1 = 0;
        break;
    case 2:
        Ti.Sub_rtn0 = 1;
        Ti.Sub_rtn1 = 0;
        break;
    }
    title_draw_flash_rects();
}

// The menu's frame: after 0x708 idle frames loads the next PDEM_DAT demo; otherwise runs page Sub_rtn1.
void Title_main_select(void) {
    static u16 gTitleDemoFiles[] = {
        0x1F95, 0x1F98, 0x1F96, 0x1F99, 0x1F97, 0x1F9A,
    };

    Ti.Kido += Ti.Add;
    Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
    Fade_adjust(0, Ti.Kido, 0, 0);
    if (Fade_status(0)) {
        Ti.Add = 0;
        Ti.Kido = -1;
    }
    Ti.Timer++;
    if (Ti.Timer >= 0x708) {
        if (Ti.Timer == 0x708) {
            Ti.Add = 0x100;
            Ti.Kido = 0;
        } else if (Fade_status(0)) {
            Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
            Fade_adjust(0, 0x7FFF, 0, 0);
            G.System_flg |= SYS_DEMO;
            if (G.demo_no & 1) {
                G.Status_flg |= STATUS_CLAIRE;
            } else {
                G.Status_flg &= ~STATUS_CLAIRE;
            }
            Cd_read(gTitleDemoFiles[G.demo_no], &gGameLoop.demo_stage, 0x80000000, "PDEM_DAT");
            G.demo_no++;
            if (G.demo_no >= 6) {
                G.demo_no = 0;
            }
            Ti.Sub_rtn0 = 3;
        }
        if (G.Padd1_trg & PADD_ANY) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Timer = 0;
            Ti.Add = -0x1000;
            Ti.Sub_rtn2 = 0;
        }
    } else {
        if (G.Padd1_trg) {
            Ti.Timer = 0;
        }
        switch (Ti.Sub_rtn1) {
        case 0:
            Title_sel_menu();
            break;
        case 1:
            Title_sel_mode();
            break;
        case 2:
            Title_sel_sound();
            break;
        case 3:
            title_page_character_update();
            break;
        case 4:
            title_page_violence_update();
            break;
        case 5:
            title_page_blood_color_update();
            break;
        case 6:
            Ti.Sub_rtn0 = Ti.Sel_mode + 2;
            if (Ti.Sub_rtn0 != 4) {
                Snd_se_stad(0x04000000, NULL);
                Fade_set(FADE_COLOR, -0x800, FADE_ALL, 1);
                while (!Fade_status(0)) {
                    Moji_Sel();
                    title_draw_dropping_sprites();
                    Task_sleep(1);
                }
                Fade_set(FADE_BLACK, 0x800, FADE_ALL, 1);
                Fade_adjust(0, 0x200, 0x1085, 0);
                while (!Fade_status(0)) {
                    Moji_Sel();
                    title_draw_dropping_sprites();
                    Task_sleep(1);
                }
            } else {
                Snd_se_stad(0x04060000, NULL);
                Fade_set(FADE_BLACK, 0x1800, FADE_ALL, 1);
                Fade_adjust(0, 0x200, 0x1085, 0);
                while (!Fade_status(0)) {
                    title_draw_dropping_sprites();
                    Moji_Sel();
                    Task_sleep(1);
                }
            }
            Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFF, 0);
            Task_sleep(1);
            /* fallthrough */
        case 7:
            title_page_randomizer_update();
            break;
        }
    }
    Moji_License();
}

void Moji_Sel(void) {
    Moji_License();
    if (Ti.Sel_mode == 1) {
        title_draw_blood_color_rows(Ti.Cur);
        Moji_SelectMode(1, 1, 0x1B, 0);
    } else {
        Moji_SelectMode(Ti.Cur, Ti.Cur, 0, 0);
    }
}

/* Reads the table file past gRoomHeap and copies entry scenario over G from Card_head on,
   keeping options, which the copy covers. */
void Init_tbl_load(void) {
    Global *pG = &G;
    s32 base = gRoomHeap;
    u8(*Init_tbl)[sizeof(SaveBlock)] = (u8(*)[sizeof(SaveBlock)]) ((base + 7) & ~7);
    u8 keep;

    pG->pFree_work = base;
    Cd_read(0x1F94, Init_tbl, 0, "Init tbl");
    keep = pG->options;
    Init_tbl += pG->scenario;
    memcpy(&pG->Card_head, Init_tbl, sizeof(SaveBlock));
    G.options = keep;
}

void Title_sel_menu(void) {

    G.System_flg &= ~SYS_EASY;
    switch (Ti.Sub_rtn2) {
    case 0:
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Disp_cnt = 0;
        Ti.Sub_rtn2 = 1;
        /* fallthrough */
    case 1:
        if (G.System_flg & SYS_KEY_REPEAT) {
            if ((G.Padd1 & PADD_DOWN) && Ti.Cur < 2) {
                Ti.Cur++;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1 & PADD_UP) && Ti.Cur != 0) {
                Ti.Cur--;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        Moji_SelectMode(Ti.Cur, 0, 0, 0);
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            switch (Ti.Cur) {
            case 0:
                Ti.Sel_mode = 0;
                Ti.Sub_rtn1 = 6;
                Ti.Sub_rtn2 = 0;
                rumble_add_motor0(7, 0);
                rumble_add_motor1(9, 0xFF, 0);
                rumble_add_motor1_ramp(4, 0xFF, 0x3C, 0xA);
                break;
            case 1:
                Snd_se_stad(0x04060000, NULL);
                Ti.Cur = 0;
                Ti.Sub_rtn1 = 1;
                Ti.Sub_rtn2 = 0;
                Ti.Rookie_cnt = 0;
                break;
            case 2:
                Ti.Sel_mode = 2;
                Ti.Sub_rtn1 = 6;
                Ti.Sub_rtn2 = 0;
                break;
            }
        }
        break;
    }
}

void Title_sel_mode(void) {
    static u32 Flg;
    static u32 Easy_flg; /* the flag as it was when the page opened */

    switch (Ti.Sub_rtn2) {
    case 0:
        Ti.Moji_kido = 0x80;
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Moji_kido2 = 0;
        Ti.Disp_cnt = 0;
        Flg = 0;
        Ti.Sub_rtn2 = 1;
        Easy_flg = Ti.Rookie_flg;
        /* fallthrough */
    case 1:
        Ti.Moji_kido -= 0x10;
        Ti.Moji_move_cnt++;
        Ti.Moji_kido2 += 0x10;
        if (Ti.Moji_move_cnt == 8) {
            Ti.Moji_kido = 0;
            Ti.Moji_kido2 = 0x80;
            Ti.Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
            Ti.Cur++;
            Snd_se_stad(0x04040000, NULL);
        }
        if ((G.Padd1_trg & PADD_UP) && Ti.Cur != 0) {
            Ti.Cur--;
            Snd_se_stad(0x04040000, NULL);
        }
        if (Ti.Cur == 0) {
            if ((G.Padd1_trg & PADD_LEFT) && Ti.Rookie_flg == 1) {
                Ti.Rookie_flg = 0;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1_trg & PADD_RIGHT) && Ti.Rookie_flg == 0) {
                Ti.Rookie_flg = 1;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Sub_rtn2 = 3;
            Ti.Rookie_flg = Easy_flg;
        }
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            if (Ti.Cur == 1) {
                Snd_se_stad(0x04050000, NULL);
                Ti.Sub_rtn2 = 3;
                Ti.Rookie_flg = 0;
            } else {
                if (Ti.Rookie_flg == 1) {
                    G.System_flg |= SYS_EASY;
                }
                Ti.Sel_mode = 1;
                Ti.Sub_rtn1 = 3;
                Snd_se_stad(0x04060000, NULL);
                rumble_add_motor0(7, 0);
                rumble_add_motor1(9, 0xFF, 0);
                rumble_add_motor1_ramp(4, 0xFF, 0x3C, 0xA);
            }
        }
        break;
    case 3:
        Flg = 1;
        Ti.Disp_cnt = 0;
        Ti.Moji_kido += 0x10;
        Ti.Moji_kido2 -= 0x10;
        Ti.Moji_move_cnt--;
        if (Ti.Moji_move_cnt == 0) {
            Ti.Moji_kido = 0x80;
            Ti.Moji_kido2 = 0;
            Ti.Cur = 1;
            Ti.Sub_rtn1 = 0;
            Ti.Sub_rtn2 = 0;
        }
        break;
    }
    Moji_Game_mode(Ti.Cur);
    Moji_SelectMode(1, 1, 0x1B, Flg);
}

/* The character page: the choice becomes STATUS_CLAIRE, and the next page is the randomizer's with
   SRAM_SCENARIO_B_DONE. (Sub_rtn1 from a ?: 21 instructions differ.) */
void title_page_character_update(void) {
    static u32 Flg;
    static u32 Easy_flg; /* never used: left from Title_sel_mode */

    switch (Ti.Sub_rtn2) {
    case 0:
        gTitleRowChoice = 0;
        Ti.Moji_kido = 0x80;
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Moji_kido2 = 0;
        Ti.Disp_cnt = 0;
        Flg = 0;
        Ti.Sub_rtn2 = 1;
        /* fallthrough */
    case 1:
        Ti.Moji_kido -= 0x10;
        Ti.Moji_move_cnt++;
        Ti.Moji_kido2 += 0x10;
        if (Ti.Moji_move_cnt == 8) {
            Ti.Moji_kido = 0;
            Ti.Moji_kido2 = 0x80;
            Ti.Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
            Ti.Cur++;
            Snd_se_stad(0x04040000, NULL);
        }
        if ((G.Padd1_trg & PADD_UP) && Ti.Cur != 0) {
            Ti.Cur--;
            Snd_se_stad(0x04040000, NULL);
        }
        if (Ti.Cur == 0) {
            if ((G.Padd1_trg & PADD_LEFT) && gTitleRowChoice != 0) {
                gTitleRowChoice--;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1_trg & PADD_RIGHT) && gTitleRowChoice == 0) {
                gTitleRowChoice = 1;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Sub_rtn2 = 3;
        }
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            if (Ti.Cur == 1) {
                Snd_se_stad(0x04050000, NULL);
                Ti.Sub_rtn2 = 3;
                Ti.Rookie_flg = 0;
            } else {
                Ti.Sel_mode = 1;
                if (sram_get_flags((SramHeader *)gBgDepthImage) & SRAM_SCENARIO_B_DONE) {
                    Ti.Sub_rtn1 = 7;
                } else {
                    Ti.Sub_rtn1 = 4;
                }
                if (gTitleRowChoice & 1) {
                    G.Status_flg |= STATUS_CLAIRE;
                } else {
                    G.Status_flg &= ~STATUS_CLAIRE;
                }
                Snd_se_stad(0x04060000, NULL);
            }
        }
        break;
    case 3:
        Flg = 1;
        Ti.Disp_cnt = 0;
        Ti.Moji_kido += 0x10;
        Ti.Moji_kido2 -= 0x10;
        Ti.Moji_move_cnt--;
        if (Ti.Moji_move_cnt == 0) {
            Ti.Moji_kido = 0x80;
            Ti.Moji_kido2 = 0;
            Ti.Cur = 1;
            Ti.Sub_rtn1 = 0;
            Ti.Sub_rtn2 = 0;
        }
        break;
    }
    title_draw_character_rows(Ti.Cur);
    Moji_SelectMode(1, 1, 0x1B, Flg);
}

// The randomizer page: the stick moves Cur and gTitleRowChoice; a choice clears options's high nibble and,
// when gTitleRowChoice is odd, puts a random 1-15 in it.
void title_page_randomizer_update(void) {
    static u32 Flg;
    static u32 Easy_flg; /* never used: left from Title_sel_mode */

    switch (Ti.Sub_rtn2) {
    case 0:
        gTitleRowChoice = 0;
        Ti.Moji_kido = 0x80;
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Moji_kido2 = 0;
        Ti.Disp_cnt = 0;
        Flg = 0;
        Ti.Sub_rtn2 = 1;
        /* fallthrough */
    case 1:
        Ti.Moji_kido -= 0x10;
        Ti.Moji_move_cnt++;
        Ti.Moji_kido2 += 0x10;
        if (Ti.Moji_move_cnt == 8) {
            Ti.Moji_kido = 0;
            Ti.Moji_kido2 = 0x80;
            Ti.Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
            Ti.Cur++;
            Snd_se_stad(0x04040000, NULL);
        }
        if ((G.Padd1_trg & PADD_UP) && Ti.Cur != 0) {
            Ti.Cur--;
            Snd_se_stad(0x04040000, NULL);
        }
        if (Ti.Cur == 0) {
            if ((G.Padd1_trg & PADD_LEFT) && gTitleRowChoice != 0) {
                gTitleRowChoice--;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1_trg & PADD_RIGHT) && gTitleRowChoice == 0) {
                gTitleRowChoice = 1;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Sub_rtn2 = 3;
        }
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            if (Ti.Cur == 1) {
                Snd_se_stad(0x04050000, NULL);
                Ti.Sub_rtn2 = 3;
                Ti.Rookie_flg = 0;
            } else {
                Ti.Sel_mode = 1;
                Ti.Sub_rtn1 = 4;
                G.options &= OPTION_BLOOD_COLOR_MASK | OPTION_VIOLENCE_MASK;
                if (gTitleRowChoice & 1) {
                    gRandomSeed = osGetCount();
                    G.options |= random_1_to_15() << 4;
                }
                Snd_se_stad(0x04060000, NULL);
            }
        }
        break;
    case 3:
        Flg = 1;
        Ti.Disp_cnt = 0;
        Ti.Moji_kido += 0x10;
        Ti.Moji_kido2 -= 0x10;
        Ti.Moji_move_cnt--;
        if (Ti.Moji_move_cnt == 0) {
            Ti.Moji_kido = 0x80;
            Ti.Moji_kido2 = 0;
            Ti.Cur = 1;
            Ti.Sub_rtn1 = 0;
            Ti.Sub_rtn2 = 0;
        }
        break;
    }
    title_draw_randomizer_rows(Ti.Cur);
    Moji_SelectMode(1, 1, 0x1B, Flg);
}

void title_page_violence_update(void) {
    static u32 Flg;
    static u32 Easy_flg; /* never used: left from Title_sel_mode */

    switch (Ti.Sub_rtn2) {
    case 0:
        Ti.Moji_kido = 0x80;
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Moji_kido2 = 0;
        Ti.Disp_cnt = 0;
        Flg = 0;
        Ti.Sub_rtn2 = 1;
        G.options &= ~OPTION_VIOLENCE_MASK;
        /* fallthrough */
    case 1:
        Ti.Moji_kido -= 0x10;
        Ti.Moji_move_cnt++;
        Ti.Moji_kido2 += 0x10;
        if (Ti.Moji_move_cnt == 8) {
            Ti.Moji_kido = 0;
            Ti.Moji_kido2 = 0x80;
            Ti.Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
            Ti.Cur++;
            Snd_se_stad(0x04040000, NULL);
        }
        if ((G.Padd1_trg & PADD_UP) && Ti.Cur != 0) {
            Ti.Cur--;
            Snd_se_stad(0x04040000, NULL);
        }
        if (Ti.Cur == 0) {
            if ((G.Padd1_trg & PADD_LEFT) && (G.options & OPTION_VIOLENCE_MASK) != OPTION_VIOLENCE_LOW) {
                G.options = (G.options & ~OPTION_VIOLENCE_MASK) | ((G.options & OPTION_VIOLENCE_MASK) - 4);
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1_trg & PADD_RIGHT) && ((G.options & OPTION_VIOLENCE_MASK) >> 2) < 2) {
                G.options = (G.options & ~OPTION_VIOLENCE_MASK) | ((((G.options & OPTION_VIOLENCE_MASK) >> 2) + 1) * 4);
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Sub_rtn2 = 3;
        }
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            if (Ti.Cur == 1) {
                Snd_se_stad(0x04050000, NULL);
                Ti.Sub_rtn2 = 3;
                Ti.Rookie_flg = 0;
            } else {
                Ti.Sel_mode = 1;
                Ti.Sub_rtn1 = 5;
                Snd_se_stad(0x04060000, NULL);
            }
        }
        break;
    case 3:
        Flg = 1;
        Ti.Disp_cnt = 0;
        Ti.Moji_kido += 0x10;
        Ti.Moji_kido2 -= 0x10;
        Ti.Moji_move_cnt--;
        if (Ti.Moji_move_cnt == 0) {
            Ti.Moji_kido = 0x80;
            Ti.Moji_kido2 = 0;
            Ti.Cur = 1;
            Ti.Sub_rtn1 = 0;
            Ti.Sub_rtn2 = 0;
        }
        break;
    }
    title_draw_violence_rows(Ti.Cur);
    Moji_SelectMode(1, 1, 0x1B, Flg);
}

void title_page_blood_color_update(void) {
    static u32 Flg;
    static u32 Easy_flg; /* never used: left from Title_sel_mode */

    switch (Ti.Sub_rtn2) {
    case 0:
        Ti.Moji_kido = 0x80;
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Moji_kido2 = 0;
        Ti.Disp_cnt = 0;
        Flg = 0;
        Ti.Sub_rtn2 = 1;
        G.options &= ~OPTION_BLOOD_COLOR_MASK;
        /* fallthrough */
    case 1:
        Ti.Moji_kido -= 0x10;
        Ti.Moji_move_cnt++;
        Ti.Moji_kido2 += 0x10;
        if (Ti.Moji_move_cnt == 8) {
            Ti.Moji_kido = 0;
            Ti.Moji_kido2 = 0x80;
            Ti.Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
            Ti.Cur++;
            Snd_se_stad(0x04040000, NULL);
        }
        if ((G.Padd1_trg & PADD_UP) && Ti.Cur != 0) {
            Ti.Cur--;
            Snd_se_stad(0x04040000, NULL);
        }
        if (Ti.Cur == 0) {
            if ((G.Padd1_trg & PADD_LEFT) && (G.options & OPTION_BLOOD_COLOR_MASK) != OPTION_BLOOD_BLUE) {
                G.options = (G.options & ~OPTION_BLOOD_COLOR_MASK) | ((G.options & OPTION_BLOOD_COLOR_MASK) - 1);
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1_trg & PADD_RIGHT) && (G.options & OPTION_BLOOD_COLOR_MASK) < 2) {
                G.options = (G.options & ~OPTION_BLOOD_COLOR_MASK) | ((G.options & OPTION_BLOOD_COLOR_MASK) + 1);
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Sub_rtn2 = 3;
        }
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            if (Ti.Cur == 1) {
                Snd_se_stad(0x04050000, NULL);
                Ti.Sub_rtn2 = 3;
                Ti.Rookie_flg = 0;
            } else {
                G.System_flg |= SYS_NEW_GAME;
                if (Ti.Rookie_flg == 1) {
                    G.System_flg |= SYS_EASY;
                }
                Ti.Sel_mode = 1;
                Ti.Sub_rtn1 = 6;
                G.blood_color = gTitleBloodColors[G.options & OPTION_BLOOD_COLOR_MASK];
                G.blood_color_inv = gTitleBloodColorsInv[G.options & OPTION_BLOOD_COLOR_MASK];
            }
        }
        break;
    case 3:
        Flg = 1;
        Ti.Disp_cnt = 0;
        Ti.Moji_kido += 0x10;
        Ti.Moji_kido2 -= 0x10;
        Ti.Moji_move_cnt--;
        if (Ti.Moji_move_cnt == 0) {
            Ti.Moji_kido = 0x80;
            Ti.Moji_kido2 = 0;
            Ti.Cur = 1;
            Ti.Sub_rtn1 = 0;
            Ti.Sub_rtn2 = 0;
        }
        break;
    }
    title_draw_blood_color_rows(Ti.Cur);
    Moji_SelectMode(1, 1, 0x1B, Flg);
}

void Title_sel_sound(void) {
    static u32 Flg;

    switch (Ti.Sub_rtn2) {
    case 0:
        Ti.Moji_kido = 0x80;
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Moji_kido2 = 0;
        Ti.Disp_cnt = 0;
        Flg = 0;
        Ti.Sub_rtn2 = 1;
        /* fallthrough */
    case 1:
        Ti.Moji_kido -= 0x10;
        Ti.Moji_move_cnt++;
        Ti.Moji_kido2 += 0x10;
        if (Ti.Moji_move_cnt == 8) {
            Ti.Moji_kido = 0;
            Ti.Moji_kido2 = 0x80;
            Ti.Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
            Ti.Cur++;
            Snd_se_stad(0x04040000, NULL);
        }
        if ((G.Padd1_trg & PADD_UP) && Ti.Cur != 0) {
            Ti.Cur--;
            Snd_se_stad(0x04040000, NULL);
        }
        if (Ti.Cur == 0) {
            if ((G.Padd1_trg & PADD_LEFT) && G.Sound_mode != 0) {
                G.Sound_mode = 0;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((G.Padd1_trg & PADD_RIGHT) && G.Sound_mode == 0) {
                G.Sound_mode = 1;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        Ti.Disp_cnt += Ti.Disp_add;
        if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
            Ti.Disp_add *= -1;
        }
        if (G.Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            Ti.Sub_rtn2 = 3;
            G.Sound_mode = Ti.Stereo_bak;
        }
        if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
            Snd_sys_stereo(G.Sound_mode);
            if (Ti.Cur == 0) {
                Snd_se_stad(0x04060000, NULL);
            } else {
                Snd_se_stad(0x04050000, NULL);
            }
            Ti.Sub_rtn2 = 3;
        }
        break;
    case 3:
        Ti.Disp_cnt = 0;
        Flg = 1;
        Ti.Moji_kido += 0x10;
        Ti.Moji_kido2 -= 0x10;
        Ti.Moji_move_cnt--;
        if (Ti.Moji_move_cnt == 0) {
            Ti.Moji_kido = 0x80;
            Ti.Moji_kido2 = 0;
            Ti.Cur = 2;
            Ti.Sub_rtn1 = 0;
            Ti.Sub_rtn2 = 0;
        }
        break;
    }
    Moji_Sound(Ti.Cur);
    Moji_SelectMode(2, 2, 0x2F, Flg);
}

void Title_main_load(void) {

    G.System_flg |= SYS_LOAD_SCREEN;
    Main.Scrl_type = 0;
    Task_lexecute(1, 2);
    Task_sleep(1);
    Main.Scrl_type = 1;
    G.blood_color = gTitleBloodColors[G.options & OPTION_BLOOD_COLOR_MASK];
    G.blood_color_inv = gTitleBloodColorsInv[G.options & OPTION_BLOOD_COLOR_MASK];
    if (G.System_flg & SYS_LOAD_SCREEN) {
        G.System_flg &= ~SYS_LOAD_SCREEN;
        if (G.System_flg & SYS_4TH_SURVIVOR) {
            Ti.Main_rtn = 3;
        } else {
            Title_bg_reload();
            Ti.Main_rtn = 1;
        }
    } else {
        G.System_flg &= ~SYS_NEW_GAME;
        Ti.Sub_rtn0 = 3;
    }
}

void Title_main_option(void) {
    G.System_flg |= SYS_OPTIONS;
    Task_lexecute(1, 4);
    Task_sleep(1);
    Main.Scrl_type = 1;
    G.System_flg &= ~SYS_OPTIONS;
    Title_bg_reload();
    Ti.Main_rtn = 1;
}

void Title_main_information(void) {

}

void title_extra_init(void) {
    Main.vsync_wait = 0;
    if (G.System_flg & SYS_TOFU) {
        Snd_sys_core_set(0x13, 0);
        tim_load(gTitleTexEnd, &gTitlePageTex, 0x14CD, 1);
    } else {
        Snd_sys_core_set(0x12, 0);
        tim_load(gTitleTexEnd, &gTitlePageTex, 0x14CE, 1);
    }
    Main.Scrl_type = 1;
    Fade_set(FADE_BLACK | 3, 0, FADE_ALL, 0);
    Fade_adjust(3, 0x7C00, 0, 0);
    select_video_mode(0);
    request_background_picture((G.System_flg & SYS_TOFU) ? 0x14BC : 0x14BB);
    Moji_set_work();
    Ti.Disp_add = 2;
    Ti.Cur = 0;
    Ti.Add = 0;
    Ti.Kido = 0;
    Ti.Disp_cnt = 0;
    Ti.Sub_rtn0 = 0;
    Ti.Sub_rtn1 = 0;
    Ti.Sub_rtn2 = 0;
    Ti.Moji_kido = 0;
    Ti.Moji_kido2 = 0;
    Ti.drop_y = 0xF0;
    Ti.flash = 0;
    Ti.drop_timer = -1;
    Ti.Main_rtn++;
    Bg_set_mode(0, 0);
    Fade_off(0);
}

void title_extra_dispatch(void) {
    static void (*gTitleExtraRoutines[])(void) = {
        title_extra_fade_in,
        title_extra_confirm,
    };

    gTitleExtraRoutines[Ti.Sub_rtn0]();
}

/* The extra game's screen comes in: the tall picture (row 48), then the other's four parts (rows 44-47),
   then the background; a button goes straight to the choice. */
void title_extra_fade_in(void) {
    Fade_adjust(3, 0x7C00, 0, 0);
    switch (Ti.Sub_rtn1) {
    case 0:
        Ti.Moji_kido += 2;
        title_draw_extra_picture(0, Ti.Moji_kido, 0);
        if ((s8)Ti.Moji_kido < 0) {
            Ti.Moji_kido = 0x80;
            Ti.Sub_rtn1++;
        }
        break;
    case 1:
        Ti.Moji_kido2++;
        title_draw_extra_picture(Ti.Moji_kido2, 0x80, 0);
        if ((s8)Ti.Moji_kido2 < 0) {
            Ti.Moji_kido2 = 0x80;
            Ti.Add = -0x100;
            Ti.Kido = 0x5A00;
            Ti.Sub_rtn1++;
        }
        break;
    case 2:
        title_draw_extra_picture(0x80, 0x80, 0);
        Ti.Kido += Ti.Add;
        Fade_adjust(3, Ti.Kido, 0, 0);
        if (Fade_status(3)) {
            Snd_se_stad(0x04060000, NULL);
            Ti.Add = 0;
            Ti.Kido = -1;
            Ti.Sub_rtn0 = 1;
        }
        break;
    }
    if (G.Padd1_trg & PADD_ANY) {
        Snd_se_stad(0x04060000, NULL);
        Ti.Add = -0x1000;
        Ti.Sub_rtn0++;
        if (Ti.Kido == 0) {
            Ti.Kido = 0x5A00;
        }
    }
}

void title_extra_confirm(void) {

    Ti.Kido += Ti.Add;
    Fade_adjust(3, Ti.Kido, 0, NULL);
    if (Fade_status(3) != 0) {
        Ti.Add = 0;
        Ti.Kido = -1;
    }
    if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
        if (Fade_status(3) != 0) {
            if (Ti.Cur == 0) {
                Ti.Main_rtn = 2;
                Ti.Sub_rtn0 = 3;
                G.System_flg |= SYS_NEW_GAME;
                Snd_se_stad(0x04000000, NULL);
                Fade_set(FADE_COLOR, -0x800, FADE_ALL, 1);
                while (Fade_status(0) == 0) {
                    title_draw_extra_picture(0x80, 0x80, 1);
                    title_draw_yes_no_rows();
                    Task_sleep(1);
                }
                Fade_set(FADE_BLACK, 0x80, FADE_ALL, 1);
            } else {
                Ti.Main_rtn = 1;
                G.options = 0;
                Snd_se_stad(0x04050000, NULL);
                G.System_flg &= ~SYS_4TH_SURVIVOR;
                G.System_flg &= ~SYS_TOFU;
                Fade_set(FADE_BLACK, 0x1800, FADE_ALL, 1);
            }
            Fade_adjust(0, 0x200, 0x1085, NULL);
            while (Fade_status(0) == 0) {
                title_draw_extra_picture(0x80, 0x80, 1);
                title_draw_yes_no_rows();
                Task_sleep(1);
            }
            Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFF, NULL);
            Task_sleep(1);
            if (Ti.Cur != 0) {
                Snd_sys_core_set(0x11, 0);
            }
            Title_bg_reload();
            return;
        }
        Ti.Add = -0x1000;
    }
    Ti.Disp_cnt += Ti.Disp_add;
    if ((u8)(Ti.Disp_cnt - 1) >= 0x30) {
        Ti.Disp_add *= -1;
    }
    if ((G.Padd1_trg & PADD_UP) && Ti.Cur == 1) {
        Snd_se_stad(0x04040000, NULL);
        Ti.Cur = 0;
    }
    if ((G.Padd1_trg & PADD_DOWN) && Ti.Cur == 0) {
        Snd_se_stad(0x04040000, NULL);
        Ti.Cur = 1;
    }
    Ti.Moji_kido += 0x10;
    if (Ti.Moji_kido > 0x7F) {
        Ti.Moji_kido = 0x80;
    }
    Ti.Moji_kido2 += 0x10;
    if (Ti.Moji_kido2 > 0x7F) {
        Ti.Moji_kido2 = 0x80;
    }
    title_draw_extra_picture(Ti.Moji_kido2, Ti.Moji_kido, 0);
    title_draw_yes_no_rows();
}

void Title_info_sel(void) {
    static TILE Frame[2][4] = {
        {
            { { 0, 0, 0, 0x64 }, { { 0x64, 0x64, 0, 0 } }, { { 24, 0x14, 0xC3, 0x64 } } },
            { { 0, 0, 0, 0x64 }, { { 0x64, 0, 0x98, 0x18 } }, { { 168, 0xC3, 0, 0 } } },
            { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 } } },
            { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 } } },
        },
        {
            { { 0, 0, 0, 0x64 }, { { 0x64, 0x64, 0, 0 } }, { { 24, 0x14, 0xC3, 0x64 } } },
            { { 0, 0, 0, 0x64 }, { { 0x64, 0, 0x98, 0x18 } }, { { 168, 0xC3, 0, 0 } } },
            { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 } } },
            { { 0, 0, 0, 0 }, { { 0, 0, 0, 0 } }, { { 0, 0, 0, 0 } } },
        },
    };
    s32 Cursor;
    s32 Ofs_x;
    s32 Rno;
    s32 Kettei_flg;
    s32 Cnt;
    s32 i;

    Task_suspend(0);
    Fade_set(FADE_BLACK, 0x555, FADE_ALL, 0);
    Fade_adjust(0, 0, 0, NULL);
    while (Fade_status(0) == 0) {
        Task_sleep(1);
    }
restart:
    Fade_set(FADE_BLACK, -0x554, FADE_ALL, 0);
    Fade_adjust(0, 0, 0, NULL);
    Cursor = 0;
    Ofs_x = 0;
    Rno = 0;
    Kettei_flg = 0;
    for (;;) {
        switch (Rno) {
        case 0:
            if (Fade_status(0) != 0) {
                Rno = 1;
            }
            break;
        case 1:
            Cnt = 8;
            if (Cursor == 0 && (G.Padd1_trg & PADD_RIGHT)) {
                Snd_se_stad(0x04040000, NULL);
                Rno = 2;
            }
            if (Cursor == 1 && (G.Padd1_trg & PADD_LEFT)) {
                Snd_se_stad(0x04040000, NULL);
                Rno = 3;
            }
            if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
                if (Cursor == 0) {
                    Snd_se_stad(0x04060000, NULL);
                    Kettei_flg = 1;
                } else {
                    Snd_se_stad(0x04060000, NULL);
                    Kettei_flg = 2;
                }
                Rno = 4;
            }
            if (G.Key_trg & KEY_CANCEL) {
                Snd_se_stad(0x04050000, NULL);
                Ti.Main_rtn = 1;
                Rno = 4;
            }
            break;
        case 2:
            Cursor = 1;
            Ofs_x = 0x94 - Cnt * 0x94 * Cnt * Cnt * Cnt / 4096;
            if (--Cnt < 0) {
                Rno = 0;
            }
            break;
        case 3:
            Cursor = 0;
            Ofs_x = Cnt * 0x94 * Cnt * Cnt * Cnt / 4096;
            if (--Cnt < 0) {
                Rno = 0;
            }
            break;
        case 4:
            Fade_set(FADE_BLACK, 0x555, FADE_ALL, 0);
            Fade_adjust(0, 0, 0, NULL);
            Rno = 5;
            /* fallthrough */
        case 5:
            if (Fade_status(0) != 0) {
                Bg_set_mode(2, 1);
                switch (Kettei_flg) {
                case 1:
                    Rno = 6;
                    break;
                case 2:
                    G.System_flg |= SYS_4TH_SURVIVOR;
                    /* fallthrough */
                case 0:
                    Task_signal(0);
                    Task_exit();
                    break;
                }
            }
            break;
        case 6:
            while (G.System_flg & SYS_MOVIE) {
                Task_sleep(1);
            }
            Bg_set_mode(0, 0);
            Fade_adjust(0, 0x7FFF, 0xFFFF, NULL);
            goto restart;
        }
        Frame[0][0].box.s.w = Ofs_x + 0x14;
        Frame[0][1].box.s.x = Ofs_x + 0x98;
        Frame[0][1].box.s.w = 0xA8 - Ofs_x;
        for (i = 0; i < 2; i++) {
            G.task2_gdl = prim_draw_fill_rect(G.task2_gdl, &Frame[0][i]);
        }
        Task_sleep(1);
    }
}

// sets up both sprites of the 52 rows of Moji from Moji_work_tbl
void Moji_set_work(void) {
    u32 i;
    u32 j;
    SPRT *pSp;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 52; j++) {
            pSp = &Ti.Moji[j].Sp[i];
            pSp->col.w = 0x808080;
            pSp->col.c.code = 0;
            pSp->tex = &gTitleMenuTex;
            pSp->x = Moji_work_tbl[j].x;
            pSp->y = Moji_work_tbl[j].y;
            pSp->w = Moji_work_tbl[j].w;
            pSp->h = Moji_work_tbl[j].h;
            pSp->u = Moji_work_tbl[j].u;
            pSp->v = Moji_work_tbl[j].v;
            if (j < 44) {
                pSp->clut = 0;
            } else if (j == 48) {
                pSp->clut = 0x140;
            } else if (j > 48) {
                pSp->tex = &gTitlePageTex;
                pSp->clut = 0;
            } else {
                pSp->clut = 0x100;
            }
            prim_set_semitrans_sprt(pSp, Moji_work_tbl[j].flg);
        }
    }
    if (G.System_flg & SYS_TOFU) {
        Ti.Moji[48].Sp[0].x += 0x10;
        Ti.Moji[48].Sp[1].x += 0x10;
        Ti.Moji[48].Sp[0].y -= 4;
        Ti.Moji[48].Sp[1].y -= 4;
    }
}

/* Places the three menu rows, sliding row No by Dis * (Cnt / 8)^4 (with Flg clear, by what that leaves of Dis) and
   marking row Mode. (Without the test of j round the two equal stores: 113 instructions differ.) */
void Moji_SelectMode(u32 Mode, u32 No, u32 Dis, u32 Flg) {
    SPRT *pSp;
    u32 i;
    u32 j;
    u32 Cnt;

    prim_reset_state_cache();
    if (Flg != 0) {
        Cnt = Ti.Moji_move_cnt;
    } else {
        Cnt = 8 - Ti.Moji_move_cnt;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[i * 2 + 2 + j].Sp;
            pSp->y = Moji_work_tbl[i * 2 + 2 + j].y;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = 0x80;
            if (Ti.Moji_move_cnt != 0) {
                if (i == No) {
                    if (Flg != 0) {
                        pSp->y -= (Dis * Cnt * Cnt * Cnt * Cnt) >> 12;
                    } else {
                        pSp->y -= Dis - ((Dis * Cnt * Cnt * Cnt * Cnt) >> 12);
                    }
                } else {
                    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido;
                }
            }
            if (i == Mode) {
                if (Ti.Moji_move_cnt == 8) {
                    if (j == 0) {
                        Ti.Moji[i * 2 + 2 + j].Sp[G.Cbuf_id].clut = 0;
                    } else {
                        Ti.Moji[i * 2 + 2 + j].Sp[G.Cbuf_id].clut = 0;
                    }
                } else {
                    if (j == 0) {
                        Ti.Moji[i * 2 + 2 + j].Sp[G.Cbuf_id].clut = 0;
                    } else {
                        Ti.Moji[i * 2 + 2 + j].Sp[G.Cbuf_id].clut = 0;
                    }
                    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Disp_cnt + 0x80;
                }
            } else {
                Ti.Moji[i * 2 + 2 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, pSp, 0, 0);
        }
    }
}

/* Draws the three rows from row 26, the chosen one brighter. */
void Moji_Game_mode(u32 Mode) {
    SPRT *pSp;
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[26 + i * 2 + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2;
        }
    }
    for (j = 0; j < 1; j++) {
        if (Mode == 0) {
            if (Ti.Rookie_flg == 1) {
                Ti.Moji[26 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[28 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[28 + j].Sp[G.Cbuf_id].clut = 0;
                }
                k = 1;
            } else {
                Ti.Moji[28 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[26 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[26 + j].Sp[G.Cbuf_id].clut = 0;
                }
                k = 0;
            }
            Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
        } else {
            Ti.Moji[26 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[28 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            k = 2;
        }
    }
    pSp = Ti.Moji[26 + k * 2].Sp;
    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2 + Ti.Disp_cnt;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[26 + i * 2 + j].Sp, 0, 0);
        }
    }
}

/* Draws the three rows of table gTitleCharacterRows, the chosen one brighter. */
void title_draw_character_rows(u32 Mode) {
    static u16 gTitleCharacterRows[] = {
        8, 0xE, 0x1E, 0,
    };
    SPRT *pSp;
    u32 i;
    u32 j;
    u32 row;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[gTitleCharacterRows[i] + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2;
        }
    }
    for (j = 0; j < 1; j++) {
        if (Mode == 0) {
            switch (gTitleRowChoice) {
            case 0:
                Ti.Moji[14 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[8 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[8 + j].Sp[G.Cbuf_id].clut = 0;
                }
                row = 0;
                break;
            case 1:
                Ti.Moji[8 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[14 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[14 + j].Sp[G.Cbuf_id].clut = 0;
                }
                row = 2;
                break;
            }
            Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
        } else {
            Ti.Moji[8 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[14 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            row = 4;
        }
    }
    pSp = Ti.Moji[gTitleCharacterRows[row >> 1]].Sp;
    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2 + Ti.Disp_cnt;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[gTitleCharacterRows[i] + j].Sp, 0, 0);
        }
    }
}

/* Draws the three rows of table gTitleRandomizerRows, the chosen one brighter. */
void title_draw_randomizer_rows(u32 Mode) {
    static u16 gTitleRandomizerRows[] = {
        0x16, 0x18, 0x1E, 0,
    };
    SPRT *pSp;
    u32 i;
    u32 j;
    u32 row;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[gTitleRandomizerRows[i] + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2;
        }
    }
    for (j = 0; j < 1; j++) {
        if (Mode == 0) {
            switch (gTitleRowChoice) {
            case 0:
                Ti.Moji[24 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[22 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[22 + j].Sp[G.Cbuf_id].clut = 0;
                }
                row = 0;
                break;
            case 1:
                Ti.Moji[22 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[24 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[24 + j].Sp[G.Cbuf_id].clut = 0;
                }
                row = 2;
                break;
            }
            Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
        } else {
            Ti.Moji[22 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[24 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            row = 4;
        }
    }
    pSp = Ti.Moji[gTitleRandomizerRows[row >> 1]].Sp;
    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2 + Ti.Disp_cnt;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[gTitleRandomizerRows[i] + j].Sp, 0, 0);
        }
    }
}

/* Draws the rows of table gTitleViolenceRows, the chosen one brighter: the two first and the chosen of the rest. */
void title_draw_violence_rows(u32 Mode) {
    static u16 gTitleViolenceRows[] = {
        0x14, 0x1E, 0xA, 0xC, 0x10, 0x1E,
    };
    SPRT *pSp;
    u32 row;
    u32 j;
    u32 i;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[gTitleViolenceRows[i] + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2;
        }
    }
    for (j = 0; j < 1; j++) {
        if (Mode == 0) {
            Ti.Moji[20 + j].Sp[G.Cbuf_id].clut = 0;
            Ti.Moji[16 + j].Sp[G.Cbuf_id].clut = 0;
            Ti.Moji[12 + j].Sp[G.Cbuf_id].clut = 0;
            Ti.Moji[10 + j].Sp[G.Cbuf_id].clut = 0;
            row = (G.options >> 2) & 3;
        } else {
            Ti.Moji[20 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[16 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[12 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[10 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            row = 3;
        }
    }
    pSp = Ti.Moji[gTitleViolenceRows[row + 2]].Sp;
    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2 + Ti.Disp_cnt;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[gTitleViolenceRows[i] + j].Sp, 0, 0);
        }
    }
    for (j = 0; j < 1; j++) {
        G.task2_gdl = prim_draw_sprt(
            G.task2_gdl,
            Ti.Moji[gTitleViolenceRows[((G.options >> 2) & 3) + 2] + j].Sp, 0, 0);
    }
}

/* Draws the page's two rows, the chosen one brighter, and the swatch of the blood colour chosen. */
void title_draw_blood_color_rows(u32 Mode) {
    static u16 gTitleBloodColorRows[] = {
        0x12, 0x1E,
    };
    SPRT cursor = { { 0 }, 217, 144, 0, 0, 0, &gTitleBloodSwatchTex, 32, 32 };
    SPRT *pSp;
    u32 i;
    u32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[gTitleBloodColorRows[i] + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2;
        }
    }
    for (j = 0; j < 1; j++) {
        k = 0;
        if (Mode == 0) {
            Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[18 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[18 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
        } else {
            Ti.Moji[18 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[30 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            k = 1;
        }
    }
    pSp = Ti.Moji[gTitleBloodColorRows[k]].Sp;
    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2 + Ti.Disp_cnt;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[gTitleBloodColorRows[i] + j].Sp, 0, 0);
        }
    }
    cursor.clut = (G.options & OPTION_BLOOD_COLOR_MASK) << 5;
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, &cursor, 0, 0);
}

/* Draws the three rows from row 32, the chosen one brighter. */
void Moji_Sound(u32 Mode) {
    SPRT *pSp;
    u32 i;
    u32 j;
    u32 k;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[32 + i * 2 + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2;
        }
    }
    for (j = 0; j < 1; j++) {
        if (Mode == 0) {
            if (G.Sound_mode != 0) {
                Ti.Moji[32 + j].Sp[G.Cbuf_id].clut = 0x100;
                if (j == 0) {
                    Ti.Moji[34 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[34 + j].Sp[G.Cbuf_id].clut = 0;
                }
                k = 1;
            } else {
                if (j == 0) {
                    Ti.Moji[32 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[32 + j].Sp[G.Cbuf_id].clut = 0;
                }
                k = 0;
                Ti.Moji[34 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            Ti.Moji[36 + j].Sp[G.Cbuf_id].clut = 0x100;
        } else {
            Ti.Moji[32 + j].Sp[G.Cbuf_id].clut = 0x100;
            Ti.Moji[34 + j].Sp[G.Cbuf_id].clut = 0x100;
            if (j == 0) {
                Ti.Moji[36 + j].Sp[G.Cbuf_id].clut = 0;
            } else {
                Ti.Moji[36 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            k = 2;
        }
    }
    pSp = Ti.Moji[32 + k * 2].Sp;
    pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Moji_kido2 + Ti.Disp_cnt;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[32 + i * 2 + j].Sp, 0, 0);
        }
    }
}

/* Places the two yes/no rows, the chosen one brighter. (Without the empty loops 62 instructions differ.) */
void title_draw_yes_no_rows(void) {
    SPRT *pSp;
    u32 i;
    u32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            pSp = Ti.Moji[0x27 + i * 2 + j].Sp;
            pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = 0x80;
            if (i == Ti.Cur) {
                if (j == 0) {
                    Ti.Moji[0x27 + i * 2 + j].Sp[G.Cbuf_id].clut = 0;
                } else {
                    Ti.Moji[0x27 + i * 2 + j].Sp[G.Cbuf_id].clut = 0;
                }
                pSp->col.c.r = pSp->col.c.g = pSp->col.c.b = Ti.Disp_cnt + 0x80;
            } else {
                Ti.Moji[0x27 + i * 2 + j].Sp[G.Cbuf_id].clut = 0x100;
            }
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[0x27 + i * 2 + j].Sp, 0, 0);
        }
    }
}

void title_draw_extra_picture(s32 c, s32 c2, s32 flag) {
    u32 i;

    for (i = 0; i < 4; i++) {
        Ti.Moji[44 + i].Sp[0].tex = &gTitlePageTex;
        Ti.Moji[44 + i].Sp[0].clut = 0;
        Ti.Moji[44 + i].Sp[0].col.c.r = Ti.Moji[44 + i].Sp[0].col.c.g = Ti.Moji[44 + i].Sp[0].col.c.b = c;
        if (flag) {
            prim_set_semitrans_sprt(Ti.Moji[44 + i].Sp, 0);
        } else {
            prim_set_semitrans_sprt(Ti.Moji[44 + i].Sp, 1);
        }
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[44 + i].Sp, 0, 0);
    }
    Ti.Moji[48].Sp[0].tex = &gTitlePageTex;
    Ti.Moji[48].Sp[0].clut = 0x200;
    Ti.Moji[48].Sp[0].col.c.r = Ti.Moji[48].Sp[0].col.c.g = Ti.Moji[48].Sp[0].col.c.b = c2;
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[48].Sp, 0, 0);
}

void Moji_PressAnyKey(u32 Kido) {
    u32 j;

    for (j = 0; j < 1; j++) {
        Ti.Moji[j].Sp[0].col.c.b = Kido;
        Ti.Moji[j].Sp[0].col.c.g = Kido;
        Ti.Moji[j].Sp[0].col.c.r = Kido;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[j].Sp, 0, 0);
    }
}

void Moji_License(void) {
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[43].Sp, 0, 0);
    Moji_Sample();
}

void title_draw_dropping_sprites(void) {
    s32 t;

    if (Ti.flash != 0) {
        Ti.flash -= 2;
    }
    if (Ti.drop_timer >= 0) {
        t = --Ti.drop_timer;
        Ti.drop_y = 46 * t * t / 484 - 46;
    }
    Ti.Moji[51].Sp[0].y = Ti.Moji[50].Sp[0].y = Ti.Moji[49].Sp[0].y = Ti.drop_y + 0x4C;
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[49].Sp, 0, 0);
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[50].Sp, 0, 0);
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[51].Sp, 0, 0);
}

void Moji_Sample(void) {
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, Ti.Moji[38].Sp, 0, 0);
}

/* Colours two rects from the low byte of flash and draws them while flash is above 0. (&r[2] for the second
   instead of r += 2: 12 instructions differ.) */
void title_draw_flash_rects(void) {
    TILE *r = gTitleFlashRects;
    u8 c = Ti.flash;

    r[2].rgba.c.r = c;
    r[2].rgba.c.g = c;
    r[2].rgba.c.b = c;
    r[0].rgba.c.r = c;
    r[0].rgba.c.g = c;
    r[0].rgba.c.b = c;
    if (Ti.flash > 0) {
        G.task2_gdl = prim_draw_fill_rect(G.task2_gdl, r);
        r += 2;
        G.task2_gdl = prim_draw_fill_rect(G.task2_gdl, r);
    }
}

// Starts a game: sets the player up from the demo record, the save or the start position, then
// the room. (The partner's two stores once, after both arms of the STATUS_SCENARIO_B test: 19 instructions differ.)
void Title_game_init(void) {
    Global *pG;

    gGameLoop.state = 3;
    Main.Scrl_type = 0;
    pG = &G;
    Bg_set_mode(2, 1);
    if (pG->Status_flg & STATUS_CLAIRE) {
        pG->scenario = 2;
    } else {
        pG->scenario = 0;
    }
    if (G.Status_flg & STATUS_SCENARIO_B) {
        G.scenario++;
    }
    if (G.System_flg & SYS_4TH_SURVIVOR) {
        G.Status_flg |= STATUS_4TH_SURVIVOR;
        G.scenario = 4;
    }
    if (!(G.System_flg & (SYS_4TH_SURVIVOR | SYS_DEMO))) {
        Task_lexecute(1, 5);
        Task_sleep(1);
    }
    G.Status_flg |= STATUS_NO_MENU;
    if (G.System_flg & SYS_NEW_GAME) {
        if (G.System_flg & SYS_EASY) {
            G.Status_flg |= STATUS_EASY;
        }
        Init_tbl_load();
        if (G.System_flg & SYS_4TH_SURVIVOR) {
            pG->Stage_no = 2;
            pG->Room_no = 4;
            pG->Player.M.t.x = pG->Player.Old_x = pG->Player.Sca_old_x = -0x1CFF;
            pG->Player.M.t.z = pG->Player.Old_z = pG->Player.Sca_old_z = -0x5FAC;
            pG->Player.Cdir.y = 0x800;
            pG->Player.Ground = 0;
            pG->Player.M.t.y = 0;
            pG->Player.nFloor = 0;
            pG->Cut_no = 3;
            if (G.System_flg & SYS_TOFU) {
                pG->Player.Id = 0xD;
                pG->Player.Life = 0x190;
            } else {
                pG->Player.Id = 0xC;
                pG->Player.Life = 0xC8;
            }
        } else {
            if (!(G.Status_flg & STATUS_SCENARIO_B)) {
                pG->Stage_no = 0;
                pG->Room_no = 0;
                pG->Player.M.t.x = pG->Player.Old_x = pG->Player.Sca_old_x = 0x4972;
                pG->Player.M.t.z = pG->Player.Old_z = pG->Player.Sca_old_z = -0xC5C;
                pG->Player.Ground = 0;
                pG->Player.M.t.y = 0;
                pG->Player.Cdir.y = 0x800;
                pG->Player.nFloor = 0;
                pG->Cut_no = 0;
                pG->partner_life = 0xC8;
                pG->partner_flags = 0;
            } else {
                pG->Room_no = 4;
                pG->Stage_no = 0;
                pG->Player.M.t.x = pG->Player.Old_x = pG->Player.Sca_old_x = -0x4600;
                /* the game's slip: Sca_old_x twice */
                pG->Player.M.t.z = pG->Player.Old_z = pG->Player.Sca_old_x = -0x54DA;
                pG->Player.Ground = 0;
                pG->Player.M.t.y = 0;
                pG->Player.Cdir.y = 0x190;
                pG->Player.nFloor = 0;
                pG->Cut_no = 0;
                pG->partner_life = 0xC8;
                pG->partner_flags = 0;
            }
            pG->Player.Id = 0;
            if (G.Status_flg & STATUS_CLAIRE) {
                pG->Player.Id = 1;
            }
            pG->Player.Life = G.Pl_life = 0xC8;
        }
        pG->Player.Poison_timer = 0;
        pG->Player.Poison_down = 0;
        gStatusInitByEnding = 0;
        G.Key_idx = Main.Key_idx;
        Status_init();
    } else {
        if (G.System_flg & SYS_DEMO) {
            G.System_flg &= ~SYS_EASY;
            G.Status_flg &= ~STATUS_EASY;
            pG->Stage_no = gGameLoop.demo_stage;
            pG->Room_no = gGameLoop.demo_room;
            pG->Cut_no = gGameLoop.demo_cut;
            St.Equip_item_id = pG->Equip_id = gGameLoop.demo_equip_id;
            St.Equip_item_no = pG->Equip_no = gGameLoop.demo_equip_no;
            pG->Player.Id = gGameLoop.demo_pl_id;
            pG->Player.M.t.x = gGameLoop.demo_pos_x;
            pG->Player.M.t.y = gGameLoop.demo_pos_y;
            pG->Player.M.t.z = gGameLoop.demo_pos_z;
            pG->Player.Cdir.y = gGameLoop.demo_cdir_y;
            pG->Player.nFloor = gGameLoop.demo_pos_y / -1800;
            pG->Max_item_num = 8;
            *(ItemWords *) G.Item_work = gGameLoop.demo_items;
            gGameLoop.saved_key_idx = G.Key_idx;
            G.Key_idx = gGameLoop.demo_key_idx;
            pG->Player.Life = G.Pl_life = 0xC8;
            Main.demo_skipped = 0;
        } else {
            pG->Player.Id = pG->Pl_id;
            pG->Player.M.t.x = pG->Pl_pos_x;
            pG->Player.M.t.y = pG->Pl_pos_y;
            pG->Player.M.t.z = pG->Pl_pos_z;
            pG->Player.Cdir.y = pG->saved_cdir_y;
            pG->Player.nFloor = pG->Pl_pos_y / -1800;
            pG->Player.Life = pG->Pl_life;
        }
        G.Room_no_old = 0xFF;
    }
    Status_init_m();
    switch (G.scenario) {
    case 0:
    case 1:
        Snd_sys_core_set(0, 0);
        break;
    case 2:
    case 3:
        Snd_sys_core_set(1, 0);
        break;
    case 4:
        Snd_sys_core_set((G.System_flg & SYS_TOFU) ? 0xD : 0xC, 0);
        break;
    }
    Snd_sys_init_sub2();
    Esp_init_C();
    Em_move_tbl_set();
    Set_stage();
    pG->pEnemy[0] = (ENEMY_WORK *)&pG->Player;
    pG->Player.Be_flg = EM_BE_ACTIVE;
    pG->pFree_work = pG->pFree_work_head;
    Player_set((ENEMY_WORK *)&pG->Player);
    Spl_set();
    Kage_work_init();
    Sce_test_init();
    Set_room();
    G.System_flg |= SYS_IN_GAME;
    pG->Game_time_offset = sched_wait_frames(-1);
    Main.vsync_wait = 2;
    Bg_set_mode(0, 0);
    Main.bg_changed = 1;
    Cut_change(pG->Cut_no);
    Cut_check(1);
}
