#ifndef ENDING_H
#define ENDING_H

#include "common.h"
#include "game.h"
#include "libgpu.h"

extern TexImageHeader gEndingItemTex;
extern TexImageHeader gEndingCaptionTex2;
extern TexImageHeader gEndingCaptionTex1;
extern TexImageHeader gEndingFontTex;
extern u8 gEndingIsTextShown;
extern u8 gEndingHandlerIndex;
extern u8 gEndingPictureFlags;
extern u8 gEndingStep;
extern u16 gEndingRank;
extern u8 gEndingTimeScore;
extern u8 gEndingSaveScore;
extern u8 gEndingCureScore;
extern u8 gEndingPlayHours;
extern u8 gEndingPlayMinutes;
extern u8 gEndingPlaySeconds;
extern u8 gEndingSaveCount;
extern u32 gEndingStepTimer;
extern s32 gEndingPendingSlotMask;
extern u32 gEndingTextFadeStep;
extern u16 gEndingFlags;
extern ROOM_WORK gEndingRoom;
extern SAVE_DATA gEndingSavedState;
extern u8 gEndingResultDigits[12];
extern s32 gCreditsLoadedSection; /* the entry loaded last */
extern s32 gCreditsReadPtr; /* where it was loaded */

extern void (*gEndingHandlers[])(void);

/* 0xC-byte element of gEndingTextSlots. */
typedef struct EndingTextSlot {
    /* 0x0 */ u8 flags;
    /* 0x1 */ u8 Id;
    /* 0x2 */ u8 Otz;
    /* 0x3 */ u8 text_id; /* strings of gEndingTexts to skip */
    /* 0x4 */ u16 x; /* x */
    /* 0x6 */ u16 y; /* y */
    /* 0x8 */ u32 color; /* colour */
} EndingTextSlot;

/* 8-byte element of gCreditsPauses: an id and a blink count for credits_hold_frames. */
typedef struct CreditsPause {
    /* 0x0 */ s32 id;
    /* 0x4 */ s32 frames;
} CreditsPause;

extern EndingTextSlot gEndingTextSlots[31];
extern CreditsPause gCreditsPauses[];

/* 9 entries: a file and the run of indices it covers, one after the other (credits_load_line_source) */
typedef struct CreditsSection {
    /* 0x0 */ s32 file;  /* 0x14C3-0x14C7, or 0 */
    /* 0x4 */ u32 count; /* indices in this entry */
    /* 0x8 */ s32 kind;  /* 0 or 1 picks the buffer half; 2 loads nothing */
} CreditsSection;
extern CreditsSection gCreditsSections[];

void credits_hold_frames(s32 frames);

extern u16 gEndingPictureFiles[];
void ending_show_picture(u8 id);
void ending_set_fade_level(s32 i, s16 v, s32 unused2, s32 unused3); /* its callers pass 1, 0 it never reads */

void ending_init(void);
void ending_draw_text_slots(void);
void ending_set_text_slots(u32 mask, u8 value, u8 clear);

/* ending.cpp */
void credits_scroll(void);
void ending_load_init_tbl(void);
void ending_setup_next_game(void);
void ending_main(void);

#endif
