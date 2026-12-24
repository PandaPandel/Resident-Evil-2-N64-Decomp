#ifndef MOJIDISP_H
#define MOJIDISP_H

/* The messages: letters, numbers and the windows they stand in. */

#include "common.h"
#include "draw.h"
#include "game.h"

/* The message writer and its sprites. */
typedef struct {
    /* 0x0000 */ SPRT Prim_sprt[0x200];
    /* 0x2800 */ SPRT Prim_sprt_8[0x800];
    /* 0xC800 */ SPRT *pSprt_keep; /* the next free one of Prim_sprt */
    /* 0xC804 */ SPRT *pSprt_8_keep; /* ... and of Prim_sprt_8 */
    /* 0xC808 */ s16 Moji_buff[0x400]; /* a command list (moji_trans_main) */
    /* 0xD008 */ void *pBuff_ptr; /* its end */
    /* 0xD00C */ u8 Mess_flg;
    /* 0xD00D */ u8 Mess_r_no0; /* the message writer's state (Mess_disp) */
    /* 0xD00E */ u8 Mess_type;
    /* 0xD00F */ u8 Mess_item; /* the door's id (Sce_Item) */
    /* 0xD010 */ u8 Mess_wait; /* the message writer's speed (Mess_disp) */
    /* 0xD011 */ s8 Mess_time; /* its frames to wait */
    /* 0xD012 */ u8 Mcol_init;
    /* 0xD013 */ u8 Mcol_next;
    /* 0xD014 */ u8 *Mess_top;
    /* 0xD018 */ u8 *Mess_end; /* where the text has got to */
    /* 0xD01C */ u8 *Mess_svp;
    /* 0xD020 */ u16 Mess_pos_x;
    /* 0xD022 */ u16 Mess_pos_y;
    /* 0xD024 */ u16 Pos_x_def;
    /* 0xD026 */ u16 Pos_y_def;
    /* 0xD028 */ u16 Mess_attr;
    /* 0xD02A */ s8 Timer;
    /* 0xD02B */ u8 dummy0;
    /* 0xD02C */ s32 Stop_keep;
    /* 0xD030 */ s32 Stop_data;
} MOJIDISP;

/* mojidisp.cpp */
extern s8 Prop_tbl[]; /* two bytes per character below 0x57: the second is its width */
extern u32 Moji_count;
extern u32 Sprt_count;
extern u32 Sprt8_count;
extern s32 gIsChoiceShown;
void Moji_init(void);
extern MOJIDISP Moji;
extern TexImageHeader gFontTex; /* the font image */
void Moji_trans_main(void);
s32 Mess_set(u32 Pos_xy, u16 Attr, u32 Mess_no, u32 Stop_data); /* returns 0, or -1 while busy */
void Mess_print(u32 Pos_x, u32 Pos_y, u8 *pMess, u32 Attr);
void Print8(u32 x, u32 y, u32 c, u32 p, const char *pPtr, ...);
void Print14(u32 x, u32 y, u32 c, u32 p, const char *pPtr, ...);
void Moji_mode_init(void);
s16 *moji_trans_8(u8 *pBuff0, u32 Pos, MOJIDISP *pMoji); /* moji_trans_main's two command handlers */
void Mess_disp(MOJIDISP *pMoji);
void moji_trans_main(MOJIDISP *pMoji);
void Moji_buff_init(void);
s16 *moji_trans_14(u8 *pBuff0, u32 Pos, MOJIDISP *pMoji);
s32 Print_main(u32 x, u32 y, u32 attr, s32 *pSave);
void Name_disp(s32 Pos_x, s32 Pos_y, u32 Attr, u32 Item_id);

#endif
