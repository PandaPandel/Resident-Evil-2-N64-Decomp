#ifndef TITLE_H
#define TITLE_H

#include "common.h"
#include "game.h"
#include "draw.h"

/* A 0x28-byte item of the state's list: two sprites. */
typedef struct TitleItem {
    /* 0x00 */ SPRT Sp[2];
} TitleItem;

/* A 0xC-byte entry of Moji_work_tbl: one sprite's position and size, and a mode byte. */
typedef struct TitleSpriteDef {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 w;
    /* 0x6 */ s16 h;
    /* 0x8 */ u8 u;
    /* 0x9 */ u8 v;
    /* 0xA */ u8 flg;
    /* the PlayStation's blend rate, GetTPage's second argument; 1 adds the text, 2 subtracts its shadow. Nothing
       reads it here */
    /* 0xB */ u8 rate;
} TitleSpriteDef;

extern TitleSpriteDef Moji_work_tbl[];

/* The overlay's state at Ti. */
typedef struct TITLE_WORK {
    /* 0x00 */ u8 Main_rtn;
    /* 0x01 */ u8 Sub_rtn0;
    /* 0x02 */ u8 Sub_rtn1;
    /* 0x03 */ u8 Sub_rtn2;
    /* 0x04 */ u8 Stereo_bak;
    /* 0x05 */ u8 Sel_mode;
    /* 0x06 */ u8 Cur;
    /* 0x07 */ u8 Disp_cnt;
    /* 0x08 */ u8 Disp_add;
    /* 0x09 */ u8 Moji_move_cnt;
    /* 0x0A */ u8 Moji_kido;
    /* 0x0B */ u8 Moji_kido2;
    /* 0x0C */ u8 Rookie_cnt;
    /* 0x0D */ u8 Rookie_flg;
    /* 0x0E */ u16 Timer; /* frames idle on the menu: the demo starts at 0x708 */
    /* 0x10 */ s16 Kido;
    /* 0x12 */ s16 Add;
    /* 0x14 */ s16 flash;
    /* 0x16 */ s16 drop_y;
    /* 0x18 */ s32 drop_timer;
    /* 0x1C */ TitleItem Moji[53]; /* 52 filled from Moji_work_tbl */
} TITLE_WORK;

extern u8 gStatusInitByEnding; /* 1 while the ending calls Status_init: the third list of files is kept */
extern TITLE_WORK Ti;
extern TexImageHeader gTitlePageTex;
extern TexImageHeader gTitleMenuTex;
extern u32 gTitleBloodColors[];
extern u32 gTitleBloodColorsInv[];

void Snd_sys_core_set(u8 core_type_no, u8 sw);

/* title.cpp, in its order. Title is the screen's task; Title_game_init starts the game (called by Game_loop). */
void Title(void);
void Capcom_logo(void);
void Title_bg_load(void);
void Title_bg_reload(void);
void Title_init(void);
void Title_main(void);
void Title_main_game(void);
void Title_main_wait(void);
void title_menu_replay_flash(void);
void Title_main_select(void);
void Moji_Sel(void);
void Init_tbl_load(void);
void Title_sel_menu(void);
void Title_sel_mode(void);
void title_page_character_update(void);
void title_page_randomizer_update(void);
void title_page_violence_update(void);
void title_page_blood_color_update(void);
void Title_sel_sound(void);
void Title_main_load(void);
void Title_main_option(void);
void Title_main_information(void);
void title_extra_init(void);
void title_extra_dispatch(void);
void title_extra_fade_in(void);
void title_extra_confirm(void);
void Title_info_sel(void);
void Moji_set_work(void);
void Moji_SelectMode(u32 Mode, u32 No, u32 Dis, u32 Flg);
void Moji_Game_mode(u32 Mode);
void title_draw_character_rows(u32 Mode);
void title_draw_randomizer_rows(u32 Mode);
void title_draw_violence_rows(u32 Mode);
void title_draw_blood_color_rows(u32 Mode);
void Moji_Sound(u32 Mode);
void title_draw_yes_no_rows(void);
void title_draw_extra_picture(s32 c, s32 c2, s32 flag);
void Moji_PressAnyKey(u32 Kido);
void Moji_License(void);
void title_draw_dropping_sprites(void);
void Moji_Sample(void);
void title_draw_flash_rects(void);
void Title_game_init(void);

#endif
