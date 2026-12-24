#ifndef PAD_H
#define PAD_H

/* The controller's keys, the rumble, and the police station's terminal. */

#include "common.h"
#include "game.h"
#include "draw.h"

/* A sprite of the terminal's screen, copied by the word between tables. */
typedef struct SP_WORK {
    /* 0x0 */ u16 Pos_x;
    /* 0x2 */ u16 Pos_y;
    /* 0x4 */ u16 W;
    /* 0x6 */ u16 H;
    /* 0x8 */ u8 U;
    /* 0x9 */ u8 V;
    /* 0xA */ u16 Clut;
    /* 0xC */ u8 Pri;
    /* 0xD */ u8 Semi;
    /* 0xE */ u8 Col;
    /* 0xF */ u8 Be_flg;
} SP_WORK; /* size = 0x10 */

/* The police station's terminal. */
typedef struct COM_WORK {
    /* 0x0000 */ u8 Cx; /* the console's cursor */
    /* 0x0001 */ u8 Cy;
    /* 0x0002 */ s8 Kx; /* the keyboard's cursor */
    /* 0x0003 */ s8 Ky;
    /* 0x0004 */ u8 Con_buf[12][30]; /* the console's text and its colours */
    /* 0x016C */ u8 Con_col_buf[12][30];
    /* 0x02D4 */ u8 Disp_wait;
    /* 0x02D5 */ u8 Cursor_disp; /* the cursor's blink: shown at 0x10 and up */
    /* 0x02D6 */ u8 Wait; /* frames until Cprint's next character */
    /* 0x02D7 */ u8 Ccol;
    /* 0x02D8 */ u8 nMoji; /* the characters typed */
    /* 0x02D9 */ u8 Moji_code; /* the last key */
    /* 0x02DA */ u8 Kcursor_disp; /* the keyboard cursor's brightness */
    /* 0x02DB */ s8 Kcursor_add; /* its step each frame */
    /* 0x02DC */ u8 Key_timer;
    /* 0x02DD */ u8 Cut_no_old; /* a room: Computer_exit makes it current */
    /* 0x02DE */ u8 Key_input_flg;
    /* 0x02DF */ u8 Keta;
    /* 0x02E0 */ u32 Num;
    /* 0x02E4 */ u8 In_buf[17]; /* the keys typed so far (Keyboard_Input) */
    /* 0x02F8 */ u8 *pMess_start; /* the string Cprint was given */
    /* 0x02FC */ u8 *pMess; /* the next character Cprint prints */
    /* the keyboard, its cursor, the console's cursor, [3], then the console */
    /* 0x0300 */ SP_WORK Sp_work[4 + 12 * 30];
    /* 0x19C0 */ SPRT Packet[2][4 + 12 * 30]; /* per frame */
    /* 0x52A0 */ LINE_F2 Line_work[2][4]; /* a box's four edges, per frame (Wframe_set) */
} COM_WORK; /* size = 0x5320 */

/* 0xA-byte records of gRumbleMotor0Pool and gRumbleMotor1Pool. */
typedef struct RumbleFade {
    /* 0x0 */ u8 active;    /* in use */
    /* 0x1 */ u8 level;    /* level: level_fixed >> 7 */
    /* 0x2 */ u16 delay;   /* delay before the run */
    /* 0x4 */ u16 frames_left;   /* frames left */
    /* 0x6 */ s16 step;   /* step added to level_fixed each frame */
    /* 0x8 */ u16 level_fixed;
} RumbleFade;

/* pad.cpp */
u32 rumble_step_pool(RumbleFade *f);
void rumble_add_motor0(s32 frames, s32 delay);
void rumble_add_motor1(s32 frames, s32 level, s32 delay);
void rumble_add_motor1_ramp(s32 frames, s32 start_level, s32 end_level, s32 delay);
void Pad_set(void);
/* bit 0: the stick acts as the D-pad (pad_map_controllers); a screen shifts its bit in and out */
extern u32 gStickAsDpadStack;
void Pad_rep_set(u32 Mask, u16 Data);
void rumble_clear_all(void);
extern RumbleFade gRumbleMotor0Pool[0x21];
extern RumbleFade gRumbleMotor1Pool[0x21];
extern s32 gPadUnused; /* not read anywhere */
extern s32 gStickDirsTrg;
extern RumbleFade *gRumbleMotor0NewFade;
extern RumbleFade *gRumbleMotor1NewFade;
RumbleFade *rumble_find_free(RumbleFade *pool);
u32 rumble_count_active(RumbleFade *pool);

/* pc_sys.cpp */
s32 Wframe_move(u32 X, u32 Y, u32 W, u32 H);
extern COM_WORK *pCom_work;
extern TexImageHeader gPcScreenTim; /* the file Computer_init loads */
extern SP_WORK Init_work_tbl[];
void Set_sp_work(SP_WORK *pSp, SP_WORK *pSw);
s32 Cprint(u32 Speed, u8 *pMess, u32 *Mend);
void Console_clr(void);
void Console_trans(u32 Be_flg);
s32 Keyboard_Input(u32 Length, u32 Flg);
s32 Wframe_in_out(void);
void Sprite_Trans(u32 nPacket);
void Windows(void);

/* pc_event.c */
void Computer200(void);
void Computer613(void);
void Computer_init(u32 Cut_no, u32 Open_flg);
void Computer_exit(u32 Close_flg);

#endif
