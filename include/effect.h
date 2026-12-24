#ifndef EFFECT_H
#define EFFECT_H

/* The effects: smoke, blood, sparks, fire (ESP); esp_r.c has the routine of each kind. */

#include "common.h"
#include "game.h"
#include "model.h"

/* An ESP_WORK's first 0x18 bytes as effect_copy_swapped_record copies them (words at 0 and 8), and the
   records of its pMoveseq table. */
typedef struct MSEQUENCE {
    /* 0x00 */ u8 Routine0; /* Routine0 to Free1 and Add_x to Free2 are copied as one word each */
    /* 0x01 */ u8 Routine1;
    /* 0x02 */ u8 Free0;
    /* 0x03 */ u8 Free1;
    /* 0x04 */ s16 Transx;
    /* 0x06 */ s16 Transy;
    /* 0x08 */ s8 Add_x;
    /* 0x09 */ s8 Add_y;
    /* 0x0A */ s8 Add_z;
    /* 0x0B */ u8 Free2;
    /* 0x0C */ s16 Speed_x;
    /* 0x0E */ s16 Speed_y;
    /* 0x10 */ s16 Speed_z;
    /* 0x12 */ s16 Free3;
    /* 0x14 */ s16 Free4;
    /* 0x16 */ s16 Free5;
} MSEQUENCE;

/* An effect: gEffectSlots holds 96 of them, gCurEffect points at the one being updated. */
typedef struct ESP_WORK {
    /* 0x00 */ u8 Routine0; /* Routine0 to Free1 are also cleared as one word (Esp_25) */
    /* 0x01 */ u8 Routine1;
    /* 0x02 */ u8 Free0;
    /* 0x03 */ u8 Free1;
    /* 0x04 */ u16 Transx;
    /* 0x06 */ u16 Transy;
    /* 0x08 */ s8 Add_x;
    /* 0x09 */ s8 Add_y;
    /* 0x0A */ s8 Add_z;
    /* 0x0B */ u8 Free2;
    /* 0x0C */ s16 Speed_x;
    /* 0x0E */ s16 Speed_y;
    /* 0x10 */ s16 Speed_z;
    /* 0x12 */ u16 Free3;
    /* 0x14 */ u16 Free4; /* with Free5 also read and written as one s32 */
    /* 0x16 */ u16 Free5;
    /* 0x18 */ u16 Be_flg;
    /* 0x1A */ u8 Wk_no; /* the first part's index */
    /* 0x1B */ s8 Padd0;
    /* 0x1C */ u8 Id;
    /* 0x1D */ u8 Id2;
    /* 0x1E */ u8 Type;
    /* 0x1F */ u8 Mov_cnt;
    /* 0x20 */ u8 Anm_time;
    /* 0x21 */ u8 Anm_cnt;
    /* 0x22 */ s16 DirY;
    /* 0x24 */ s16 Mov_x;
    /* 0x26 */ s16 Mov_y;
    /* 0x28 */ s16 Mov_z;
    /* 0x2A */ u16 Tpage;
    /* 0x2C */ s16 Hot_x;
    /* 0x2E */ s16 Hot_y;
    /* 0x30 */ s16 Hot_z;
    /* 0x32 */ u16 Clut;
    /* 0x34 */ s16 Pos[3];
    /* 0x3A */ u16 Mag;
    /* 0x3C */ s16 Old_x;
    /* 0x3E */ s16 Old_y;
    /* 0x40 */ s16 Old_z;
    /* 0x42 */ s16 Padd1;
    /* 0x44 */ s16 Cdir_x;
    /* 0x46 */ s16 Cdir_y;
    /* 0x48 */ s16 Cdir_z;
    /* 0x4A */ s16 Padd2;
    /* 0x4C */ s16 m[3][3]; /* with t, the two parts of a MATRIX */
    /* 0x5E */ s16 Padd3;
    /* 0x60 */ s32 t[3];
    /* 0x6C */ void *pMat;
    /* 0x70 */ SSEQUENCE *pAnmseq;
    /* 0x74 */ SPRITEGp *pSprg;
    /* 0x78 */ MSEQUENCE *pMoveseq;
} ESP_WORK; /* size = 0x7C: gEffectSlots's entries (Esp_move walks them) */

/* esp.cpp */
void Esp_die(void);
void effect_kill_all(void);
/* svec: the offset from pmat. Returns the gEffectSlots slot (0xFF: none) */
s32 Esp_call(u32 bit, s16 dir_y, MATRIX *pmat, SVECTOR *svec);
s32 Esp_call3D(u32 bit, s16 dir_y, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv);
/* Esp_call's sibling: em2b hands it a part's matrix */
s32 Esp_call2(u32 bit, u32 dir_y_id2, MATRIX *pmat, SVECTOR *svec);
u8 Esp_kill(u8 id, u8 tp, MATRIX *pmat);
u8 Esp_kill2(u32 id2);
s32 Esp_init_R(void);
void effect_copy_texels(u16 *dst, u16 *src, u32 size, s32 pic_size, s32 kind);
u8 Esp_init_C(void);
void copy_colors_swap_channels(u16 *dst, u16 *src, s32 n);
u8 Esp_ctrl(u8 id, u8 tp, u16 rtn, MATRIX *pmat);
extern void (*Esp_tblj[])(void); /* the effects' handlers, by ESP_WORK's Routine0, Routine1, Free0 and Free1 */
extern ESP_WORK *gCurEffect;
extern u8 Espid[16];
extern u32 *pEspdt[64];
extern u32 *pEspmv[64];
extern ESP_WORK gEffectSlots[0x60];
s32 Esp_call3(u32 bit, s16 dir_y, MATRIX *pmat, SVECTOR *svec);
s32 Esp_data_set0(void *list, u32 addr, s32 first);
void Esp_data_set1(u32 *plong, u32 *ptr);
void effect_step(s32 run_state);
void Esp_pos(void);
s32 Esp_call3D2(u32 bit, u32 dir_y_id2, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv);
void Esp_move(void);

/* esp_r.c */
void Esp_01(void);
void effect_set_point_light(s32 r, s32 g, s32 b);
void Esp_02(void);
void Esp_0f(void);
void Esp_32(void);
void effect_copy_swapped_record(void *dst_rec, void *src_rec);
void Esp_10(void);
void Esp_0c(void);
void Esp_37(void);
void Esp_14(void);
void dummy(void);
void Esp_03(void);
void Esp_04(void);
void Esp_05(void);
void Esp_06(void);
void Esp_07(void);
void Esp_08(void);
void Esp_09(void);
void Esp_0a(void);
void Esp_0b(void);
void Esp_0d(void);
void Esp_0e(void);
void Esp_11(void);
void Esp_12(void);
void Esp_13(void);
void Esp_15(void);
void Esp_16(void);
void Esp_17(void);
void Esp_18(void);
void Esp_19(void);
void Esp_1a(void);
void Esp_1b(void);
void Esp_1c(void);
void Esp_1d(void);
void Esp_1e(void);
void Esp_1f(void);
void Esp_20(void);
void Esp_21(void);
void Esp_22(void);
void Esp_23(void);
void Esp_24(void);
void Esp_26(void);
void Esp_27(void);
void Esp_28(void);
void Esp_29(void);
void Esp_2a(void);
void Esp_2b(void);
void Esp_2c(void);
void Esp_2d(void);
void Esp_2e(void);
void Esp_2f(void);
void Esp_30(void);
void Esp_31(void);
void Esp_33(void);
void Esp_34(void);
void Esp_35(void);
void Esp_36(void);
void Esp_38(void);
void Esp_39(void);
void Esp_3a(void);
void Esp_3b(void);
void Esp_3c(void);
void Esp_3d(void);
void Esp_3e(void);
void Esp_3f(void);
void Esp_40(void);
void Esp_41(void);
void Esp_42(void);
void Esp_43(void);
void Esp_44(void);
void Esp_45(void);
void Esp_46(void);
void Esp_47(void);
void Esp_48(void);
void Esp_49(void);
void Esp_4a(void);
void Esp_4b(void);
void Esp_4c(void);
void Esp_4d(void);
void Esp_4e(void);
void Esp_4f(void);
void Esp_50(void);
void Esp_51(void);
void Esp_52(void);
void Esp_53(void);
void Esp_54(void);
void Esp_55(void);
void Esp_56(void);
void Esp_57(void);
void Esp_58(void);
void Esp_59(void);
void Esp_5a(void);
void Esp_5b(void);
void Esp_5c(void);
void Esp_5d(void);
void Esp_5e(void);
void Esp_5f(void);
void Esp_25(void);

#endif
