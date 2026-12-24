#ifndef CONFIG_H
#define CONFIG_H

#include "common.h"
#include "game.h"
#include "draw.h"

extern TexImageHeader gOptionsFontTex;
extern TexImageHeader gOptionsUnusedTex;
extern TexImageHeader gOptionsControlTex;
extern s32 gOptionsTexLoadAddr;
extern s32 gOptionsSavedScreenMode;
extern s32 gOptionsSavedPicture;
extern u8 gOptionsPictureIndex; /* picks the config file: 0x14CA or 0x14C9 */
extern u8 gOptionsControlType;
extern u8 Cnf_debug; /* CNF_DEBUG_LOAD_FAILED: the page's last file load returned -1 */
extern u8 Cnf_status;
extern u8 gOptionsUnused;
extern u8 gOptionsVolumeStep;
extern u8 gOptionsFadeStarted;
extern s8 gOptionsVolumeRepeatCount;
extern u8 Cnf_cur[5]; /* the cursor's row, by page */
extern u8 Cnf_r_no;
extern u8 Cnf_kido;
extern u8 gOptionsSavedScrlType;
extern u8 Cnf_mode_naw;
extern u8 Cnf_mode_next;
extern u8 Bak_cut;
extern u32 B_rgb;

void options_ctrl_reset_sprites(void);
void Config_init(void);
void Config_padd_clr(void);
void Config_move(void);
void Config_main_trans(void);
void Config_suuji_trans(void);

extern void (*Config_padd[])(void);
extern SPRT gOptionsControlSprites[]; /* the page's sprites, seven to a row */

void Config_padd_main(void);
void options_draw_control_type(void);
void Config_suuji(s32 digit, u32 n, s32 row);

/* config.cpp */
void Config_screen(void);

#endif
