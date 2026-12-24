#ifndef MEM_CARD_H
#define MEM_CARD_H

#include "common.h"
#include "libgpu.h"
#include "boot_api.h"
#include "game.h"
#include "cont_thread.h"

/* One listed note (Card_search): its names, copied from OSPfsState. */
typedef struct NoteEntry {
    /* 0x00 */ u8 name[16];
    /* 0x10 */ u8 ext[4]; /* the last two: the save slot's tens and units, each a letter from 'A' (0x1A) */
    /* 0x14 */ u8 terminator;
    /* 0x15 */ u8 unused15; /* cleared, read by nothing */
} NoteEntry; /* size = 0x16 */

typedef struct CFILE_INFO {
    /* 0x000 */ NoteEntry title[15];
    /* 0x14A */ u8 num;
    /* 0x14C */ u32 total_size; /* the notes' sizes added */
    /* 0x150 */ u32 size[15];
} CFILE_INFO; /* size = 0x18C */

/* A save in short. */
typedef struct CFILE_INFO_S {
    /* 0x0 */ u8 Pl;
    /* 0x1 */ u8 Save_area;
    /* 0x2 */ u16 Save_cnt;
} CFILE_INFO_S;

/* A whole save file. */
typedef struct CARD_SAVE_DATA {
    /* 0x000 */ _CARD Head;
    /* 0x200 */ SAVE_DATA Save_data;
    /* 0x6EC */ u8 Dummy[0x114];
} CARD_SAVE_DATA; /* size = 0x800 */

/* The save screen's state (pMwork). */
typedef struct MWORK {
    /* 0x000 */ u8 Port;
    /* 0x001 */ u8 Cdisp;
    /* 0x002 */ u8 Input_wait;
    /* 0x003 */ s8 Cursor_x;
    /* 0x004 */ u8 F_num[16]; /* per note slot, the note in it; 15 and up is none */
    /* 0x014 */ u8 Wait_cnt; /* steps the cursor has been held for: the wait before the next (Input_wait_tbl) */
    /* 0x015 */ u8 Scrl_ofs;
    /* 0x016 */ u8 Scrl_disp;
    /* 0x017 */ u8 Pad_stop;
    /* 0x018 */ s16 Bg_kido;
    /* 0x01A */ s16 Scrl_cnt;
    /* 0x01C */ u8 skip_exit_sound; /* 1: Card_access leaves without its closing sound */
    /* 0x01D */ u8 unused1D;
    /* 0x01E */ u8 unused1E;
    /* 0x01F */ u8 Cursor_old; /* the row the cursor is put back on */
    /* 0x020 */ s32 Total_size; /* of the game's notes on the pak; 0x1E000: it is full */
    /* 0x024 */ RECT Bg_rect; /* the darkened box behind the text (Cardaccess_init) */
    /* 0x02C */ CFILE_INFO File_info;
    /* 0x1B8 */ CFILE_INFO_S File_info_s[15]; /* not used */
    /* 0x1F4 */ CARD_SAVE_DATA Card; /* a whole note, read by Card_read */
    /* 0x9F4 */ u8 Save_info[15][0x80]; /* the head of each note's SAVE_DATA */
} MWORK; /* size = 0x1174 (Cardaccess_init clears 0x45D words) */

extern s32 gCheatHunkIndex;
extern s32 gCheatTofuIndex;
extern s32 gCheatDebugIndex;
extern s32 gCheatNoDeathIndex;
extern s32 gCheatInfiniteAmmoIndex;
extern u32 gNoteScreenState;
extern s32 gNoteLoadStep;
extern volatile u32 gPakRequestState; /* the reply state, written by the controller thread */
extern ContRequest gPakRequest;
extern PakInitRequest gPakInitRequest;
extern PakStatesRequest gPakStatesRequest;
extern PakFileRequest gPakNoteRequest;
extern MWORK Mcard;
extern s32 gNoteTaskSavedScreenMode;
extern s32 gNoteTaskSavedPicture;
extern OSMesg gPakReplyMesgs[40];
extern OSMesgQueue gPakReplyQueue;

extern MWORK *pMwork;

void Card_access(void);
/* The card screen's own Mess_disp: the message window has another, with other arguments (mojidisp.h). */
extern "C++" void Mess_disp(u32 Rno, s32 Mode, s32 Cursor, s32 Err_code);
void Cursor_disp(u32 X, u32 Y);

void Clear_event(void);
s32 Card_check(u32 Port);
s32 _card_info(s32 chan);
s32 format(char *fs);
s32 Get_card_event(void);
void Search_f_num(u8 *grid);
s32 _card_load(s32 chan);

void Card_search(u32 Port, CFILE_INFO *Buff, u16 company, u32 game);
s32 note_check_cheat_codes(void);
void Cardaccess_init(void);
void Cardaccess_exit(u32 Mode);
s32 Check_card(u8 *grid);
s32 note_check_pak_removed(s32 port);
s32 Wslot_check(void);
void Card_mess_make(u8 *Mess, SAVE_DATA *Save_data, u8 Cursor);
void Save_push(void);
void Load_pop(void);
s32 Card_write(_CARD *Head, u8 Port, NoteEntry *entry, u16 company, u32 game, u8 *Title, u32 Cap);
s32 Card_read(u8 *Head, NoteEntry *entry, u16 company, u32 game, u32 Cap, u32 Offset);
s32 Card_format_check(u32 Port);
s32 Card_format(u32 Port);

/* mem_card.cpp */
void Mem_card(void);

#endif
