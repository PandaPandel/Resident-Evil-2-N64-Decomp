#include "common.h"
#include "mem_card.h"
#include "game.h"
#include "boot_api.h"
#include "cont_thread.h"
#include "draw.h"
#include "gfx.h"
#include "main.h"
#include "mojidisp.h"
#include "monitor.h"
#include "pad.h"
#include "pad_history.h"
#include "player.h"
#include "sched.h"
#include "snd.h"
#include "status.h"

s32 gCheatHunkIndex;
s32 gCheatTofuIndex;
s32 gCheatDebugIndex;
s32 gCheatNoDeathIndex;
s32 gCheatInfiniteAmmoIndex;
u32 gNoteScreenState;
s32 gNoteLoadStep;
volatile u32 gPakRequestState;
ContRequest gPakRequest;
PakInitRequest gPakInitRequest;
PakStatesRequest gPakStatesRequest;
PakFileRequest gPakNoteRequest;
MWORK Mcard;
s32 gNoteTaskSavedScreenMode;
s32 gNoteTaskSavedPicture;
OSMesg gPakReplyMesgs[40];
OSMesgQueue gPakReplyQueue;
s32 gNoteScreenSavedPicture;
u8 Cursor_x_old;

u8 card_mes_data[] = _(
    /*  0 */ "Do not save{END 0}",
    /*  1 */ "Do not load{END 0}",
    /*  2 */ "Saved games{END 0}",
    /*  3 */ "Saved games{END 0}",
    /*  4 */ "Do not{END 0}",
    /*  5 */ "Save on card 1 or 2{END 0}",
    /*  6 */ "Load from card 1 or 2{END 0}",
    /*  7 */ " {END 0}",
    /*  8 */ "Overwrite?{END 0}",
    /*  9 */ "Yes{END 0}",
    /* 10 */ "No{END 0}",
    /* 11 */ "Formatting is required{END 0}",
    /* 12 */ "Format this card{END 0}",
    /* 13 */ "Do not format this card{END 0}",
    /* 14 */ "Try Again?{END 0}",
    /* 15 */ "Don't try Again?{END 0}",
    /* 16 */ " {END 0}",
    /* 17 */ "No Data{END 0}",
    /* 18 */ "Are you sure to exit{END 0}",
    /* 19 */ "without saving?{END 0}",
    /* 20 */ "Failed to format the card{END 0}",
    /* 21 */ "Access error{END 0}",
    /* 22 */ "No empty block{END 0}",
    /* 23 */ "There are no files{END 0}",
    /* 24 */ "Access error{END 0}",
    /* 25 */ "Fail in save{END 0}",
    /* 26 */ "Fail in save{END 0}",
    /* 27 */ "This data is Claire's data{END 0}",
    /* 28 */ "This data is Leon's data{END 0}",
    /* 29 */ "Formatting is required{END 0}",
    /* 30 */ "LeonA  {END 0}",
    /* 31 */ "ClaireA{END 0}",
    /* 32 */ "LeonB  {END 0}",
    /* 33 */ "ClaireB{END 0}",
    /* 34 */ "Hunk   {END 0}",
    /* 35 */ "Tofu   {END 0}",
    /* 36 */ "/00/",
    /* 37 */ "Waiting Room{END 0}",
    /* 38 */ "Hall{END 0}",
    /* 39 */ "Dark Room{END 0}",
    /* 40 */ "Storeroom L{END 0}",
    /* 41 */ "Storeroom R{END 0}",
    /* 42 */ "Control Room1{END 0}",
    /* 43 */ "Control Room2{END 0}",
    /* 44 */ "Water Pool{END 0}",
    /* 45 */ "Factory{END 0}",
    /* 46 */ "Pump Room{END 0}",
    /* 47 */ "Security Room{END 0}",
    /* 48 */ "Monitor Room{END 0}",
    /* 49 */ "Gun Shop{END 0}",
    /* 50 */ "Cabin{END 0}",
    /* 51 */ "Train{END 0}",
    /* 52 */ "Scenario 1st{END 0}",
    /* 53 */ "Scenario 2nd{END 0}",
    /* 54 */ "4th Survivor{END 0}"
);

u16 card_mes_ofs[56] = { _offsets(card_mes_data), 0 };

u8 Input_wait_tbl[] = {
    0xA, 0x10, 0xC, 0x12, 0xC, 0xF, 0xB, 0xD, 0x14, 0x13, 0xD, 0xC, 0x12, 0x10, 0x11, 0x13,
    0xE, 0x12, 0xE, 0x12, 0xC, 0x14, 0xE, 0x12, 0x10, 0x11, 0x13, 0xE, 0x12, 0xE, 0x12, 0xC,
    0x14, 0xE, 0, 0,
};

MWORK *pMwork = &Mcard;

u8 Save_area[][0x1D] = {
    "Ｗａｉｔｉｎｇ　Ｒｏｏｍ　",
    "Ｈａｌｌ　　　　　　　　　",
    "Ｄａｒｋ　Ｒｏｏｍ　　　　",
    "Ｓｔｏｒｅｒｏｏｍ　Ｌ　　",
    "Ｓｔｏｒｅｒｏｏｍ　Ｒ　　",
    "Ｃｏｎｔｒｏｌ　Ｒｏｏｍ１",
    "Ｃｏｎｔｒｏｌ　Ｒｏｏｍ２",
    "Ｗａｔｅｒ　Ｐｏｏｌ　　　",
    "Ｆａｃｔｏｒｙ　　　　　　",
    "Ｐｕｍｐ　Ｒｏｏｍ　　　　",
    "Ｓｅｃｕｒｉｔｙ　Ｒｏｏｍ",
    "Ｍｏｎｉｔｏｒ　Ｒｏｏｍ　",
    "Ｇｕｎ　Ｓｈｏｐ　　　　　",
    "Ｃａｂｉｎ　　　　　　　　",
    "Ｔｒａｉｎ　　　　　　　　",
    "Ｓｃｅｎａｒｉｏ　１ｓｔ　",
    "Ｓｃｅｎａｒｉｏ　２ｎｄ　",
    "４ｔｈ　Ｓｕｒｖｉｖｏｒ　",
};

u8 gNoteControlCodes[] = {
    0xFE, 0xFD, 0xFB, 0xFA, 0xF9, 0xF8, 0, 0,
};

s32 gCheatTofuButtons[] = {
    U_JPAD, D_JPAD, L_JPAD, R_JPAD, L_JPAD, L_JPAD, R_JPAD, R_JPAD, L_TRIG, R_TRIG, U_CBUTTONS, L_CBUTTONS,
    D_CBUTTONS, R_CBUTTONS, 0,
};

s32 gCheatHunkButtons[] = {
    U_JPAD, D_JPAD, L_JPAD, R_JPAD, L_JPAD, L_JPAD, R_JPAD, R_JPAD, L_TRIG, R_TRIG, U_CBUTTONS, R_CBUTTONS,
    D_CBUTTONS, L_CBUTTONS, 0,
};

s32 gCheatNoDeathButtons[] = {
    D_JPAD, D_JPAD, D_JPAD, D_JPAD, L_JPAD, L_JPAD, L_JPAD, L_JPAD, L_TRIG, R_TRIG, R_TRIG, L_TRIG, U_CBUTTONS,
    D_CBUTTONS, 0,
};

s32 gCheatInfiniteAmmoButtons[] = {
    U_JPAD, U_JPAD, U_JPAD, U_JPAD, R_JPAD, R_JPAD, R_JPAD, R_JPAD, L_TRIG, R_TRIG, L_TRIG, R_TRIG, R_CBUTTONS,
    L_CBUTTONS, 0,
};

s32 gCheatDebugButtons[] = {
    U_JPAD, D_JPAD, L_JPAD, R_JPAD, L_TRIG, R_TRIG, U_CBUTTONS, U_CBUTTONS, D_CBUTTONS, D_CBUTTONS, R_TRIG, L_TRIG,
    U_JPAD, D_JPAD, L_JPAD, R_JPAD, 0,
};

void Mem_card(void) {
    gStickAsDpadStack = (gStickAsDpadStack * 2) | 1;
    gNoteTaskSavedScreenMode = screen_get_mode();
    gNoteTaskSavedPicture = gBgPictureFile;
    Task_suspend(0);
    Card_access();
    Task_signal(0);
    gBgBuffer1PictureFile = -1;
    gBgBuffer0PictureFile = -1;
    gStickAsDpadStack = gStickAsDpadStack >> 1;
    select_video_mode(gNoteTaskSavedScreenMode);
    request_background_picture(gNoteTaskSavedPicture);
    request_room_depth_redraw();
    Task_exit();
}

/* the x that centres string string_id on the 320-pixel screen: characters below 0x57 by their width,
   the rest 14 wide; a code from gNoteControlCodes takes no room, its first one ends the string. */
s16 note_text_center_x(s32 string_id) {
    u8 *s;
    u32 w;
    u32 i;
    u32 c;

    w = 0;
    s = card_mes_data + card_mes_ofs[string_id];
    for (;;) {
        if (*s >= 0xEE) {
            for (i = 0; i < 6; i++) {
                if ((c = *s) == gNoteControlCodes[i]) {
                    if (i == 0) {
                        goto end;
                    }
                    s++;
                    break;
                }
            }
        } else if (*s < 0x57) {
            w += Prop_tbl[*s * 2 + 1];
        } else {
            w += 14;
        }
        s++;
    }
end:
    return (320 - w) >> 1;
}

/* string string_id's width, as note_text_center_x measures it. */
s16 note_text_width(s32 string_id) {
    u8 *s;
    u32 w;
    u32 i;
    u32 c;

    w = 0;
    s = card_mes_data + card_mes_ofs[string_id];
    for (;;) {
        if (*s >= 0xEE) {
            for (i = 0; i < 6; i++) {
                if ((c = *s) == gNoteControlCodes[i]) {
                    if (i == 0) {
                        goto end;
                    }
                    s++;
                    break;
                }
            }
        } else if (*s < 0x57) {
            w += Prop_tbl[*s * 2 + 1];
        } else {
            w += 14;
        }
        s++;
    }
end:
    return w;
}

/* One of the ten buttons the codes are made of went down. */
static inline bool cheat_pad_any_pressed(Pad *pad) {
    return pad->pressed(U_JPAD) || pad->pressed(D_JPAD) || pad->pressed(L_JPAD) || pad->pressed(R_JPAD) ||
           pad->pressed(L_TRIG) || pad->pressed(R_TRIG) || pad->pressed(U_CBUTTONS) || pad->pressed(R_CBUTTONS) ||
           pad->pressed(L_CBUTTONS) || pad->pressed(D_CBUTTONS);
}

/* The cheat codes: a press of any of ten buttons on pad 0 not in a code's next place resets that
   code; each code lives in a zero-ended table of button masks, and finishing one sets its flag and
   returns 1. Pad 3 has one more code. */
s32 note_check_cheat_codes(void) {
    Pad *pad = gPadHistoryHandle->get(0);
    s32 pressed = 0;

    if (cheat_pad_any_pressed(pad)) {
        pressed = 1;
    }
    if (pad->pressed(gCheatTofuButtons[gCheatTofuIndex])) {
        s32 next = gCheatTofuIndex + 1;

        gCheatTofuIndex = next;
        if (gCheatTofuButtons[next] == 0) {
            G.System_flg |= SYS_TOFU | SYS_4TH_SURVIVOR;
            return 1;
        }
    } else if (pressed) {
        gCheatTofuIndex = 0;
    }
    if (pad->pressed(gCheatHunkButtons[gCheatHunkIndex])) {
        s32 next = gCheatHunkIndex + 1;

        gCheatHunkIndex = next;
        if (gCheatHunkButtons[next] == 0) {
            G.System_flg = (G.System_flg | SYS_4TH_SURVIVOR) & ~SYS_TOFU;
            return 1;
        }
    } else if (pressed) {
        gCheatHunkIndex = 0;
    }
    if (pad->pressed(gCheatNoDeathButtons[gCheatNoDeathIndex])) {
        s32 next = gCheatNoDeathIndex + 1;

        gCheatNoDeathIndex = next;
        if (gCheatNoDeathButtons[next] == 0) {
            No_death = 1;
            return 1;
        }
    } else if (pressed) {
        gCheatNoDeathIndex = 0;
    }
    if (pad->pressed(gCheatInfiniteAmmoButtons[gCheatInfiniteAmmoIndex])) {
        s32 next = gCheatInfiniteAmmoIndex + 1;

        gCheatInfiniteAmmoIndex = next;
        if (gCheatInfiniteAmmoButtons[next] == 0) {
            mugen_sw = 1;
            return 1;
        }
    } else if (pressed) {
        gCheatInfiniteAmmoIndex = 0;
    }
    pad = gPadHistoryHandle->get(3);
    pressed = 0;
    if (pad != NULL && cheat_pad_any_pressed(pad)) {
        pressed = 1;
    }
    if (pad != NULL && pad->pressed(gCheatDebugButtons[gCheatDebugIndex])) {
        s32 next = gCheatDebugIndex + 1;

        gCheatDebugIndex = next;
        if (gCheatDebugButtons[next] == 0) {
            gControllerPakEnabled[0] = gIsDebugInfoShown = gIsFrameTimeShown = 1;
            return 1;
        }
    } else if (pressed) {
        gCheatDebugIndex = 0;
    }
    return 0;
}

/* The note screen's state machine: reads the pad, moves the cursor, runs state Rno0 (one case
   each, 0-20), then draws (Mess_disp) and waits a frame.
   Err_code, Cursor_range and Cursor_old are read before anything sets them on the first pass, as in the game. */
void Card_access(void) {
    CFILE_INFO Finfo;
    u8 Card_mess[65];
    ITEM_WORK Item_work_bak[11];
    u8 Fname_bak[22];
    MWORK *p;
    u8 Rno0;
    u8 Cursor;
    u8 Cursor_range;
    u8 Err_code;
    u8 Key_wait;
    u8 Ccnt;
    u8 Cursor_old;
    u8 Equip_no_bak;
    u8 Mode;
    u8 Dcursor;
    s32 r;
    u32 paks;

    Rno0 = 0;
    Cursor = 0;
    p = pMwork;
    Ccnt = 0;
    osCreateMesgQueue(&gPakReplyQueue, gPakReplyMesgs, 0x1E);
    gNoteScreenSavedPicture = gBgPictureFile;
    request_background_picture(0xFDA);
    Mode = 0;
    if (G.System_flg & SYS_LOAD_SCREEN) {
        Mode = 1;
    }
    G.System_flg &= ~SYS_LOAD_SCREEN;
    Task_sleep(1);
    Cardaccess_init();
    p->Pad_stop = 1;
    p->skip_exit_sound = 0;
    p->unused1E = 0;
    for (;;) {
        if (Mode != 0 && note_check_cheat_codes() != 0) {
            Err_code = 1;
            goto leave;
        }
        p->unused1D = 0;
        if (p->Pad_stop == 0) {
            if (G.Padd1_trg & (PADD_UP | PADD_DOWN)) {
                Key_wait = 6;
                goto move;
            }
            if (Key_wait == 0) {
                Key_wait = 2;
            move:
                if (Rno0 == 2) {
                    if (G.Padd1 & PADD_UP) {
                        Ccnt = 0;
                        Cursor -= 1;
                        Snd_se_stad(0x04040000, NULL);
                    }
                    if (G.Padd1 & PADD_DOWN) {
                        Ccnt = 0;
                        Cursor += 1;
                        Snd_se_stad(0x04040000, NULL);
                    }
                    if (Cursor > 0x7F) {
                        Cursor = Cursor_range;
                    }
                    if (Cursor > Cursor_range) {
                        Cursor = 0;
                    }
                } else {
                    if (Rno0 == 6) {
                        if (G.Padd1 & PADD_UP && Cursor == 0) {
                            if (p->Scrl_ofs != 0) {
                                Rno0 = 0x10;
                                Ccnt = 0;
                                p->Scrl_ofs -= 1;
                                p->Scrl_cnt = -0x14;
                                Snd_se_stad(0x04040000, NULL);
                                goto moved;
                            }
                            if (G.Padd1_trg & PADD_UP) {
                                Rno0 = 0x12;
                                Cursor = 4;
                                Ccnt = 0;
                                p->Scrl_ofs = 0xA;
                                p->Pad_stop = 1;
                                Snd_se_stad(0x04040000, NULL);
                                goto moved;
                            }
                        }
                        if (G.Padd1 & PADD_DOWN && Cursor == 4) {
                            if (p->Scrl_ofs < 0xA) {
                                Rno0 = 0x11;
                                p->Scrl_ofs += 1;
                                Ccnt = 0;
                                Snd_se_stad(0x04040000, NULL);
                                goto moved;
                            }
                            if (G.Padd1_trg & PADD_DOWN) {
                                Rno0 = 0x12;
                                Cursor = 0;
                                Ccnt = 0;
                                p->Scrl_ofs = 0;
                                p->Pad_stop = 1;
                                Snd_se_stad(0x04040000, NULL);
                                goto moved;
                            }
                        }
                    }
                    if ((G.Padd1 & PADD_UP) && Cursor != 0) {
                        Ccnt = 0;
                        Cursor -= 1;
                        Snd_se_stad(0x04040000, NULL);
                    }
                    if ((G.Padd1 & PADD_DOWN) && Cursor < Cursor_range) {
                        Ccnt = 0;
                        Cursor += 1;
                        Snd_se_stad(0x04040000, NULL);
                    }
                }
            moved:
                if (Cursor_range != 0 && Cursor_range < Cursor) {
                    Cursor = Cursor_range;
                }
                p->Cdisp = 0;
            } else {
                Key_wait -= 1;
            }
        }
        if (Cursor != Cursor_old) {
            Ccnt = 0;
        }
        Ccnt = (Ccnt + 1) & 0x1F;
        p->Cdisp = Ccnt >> 4;
        gNoteScreenState = Rno0;
        Cursor_old = Cursor;
        switch (Rno0) {
        case 0:
            paks = Wslot_check();
            if (paks == 1 || paks == 2) {
                p->Port = paks & 1;
                Rno0 = 4;
            } else {
                Rno0 = 2;
                if (paks == 3) {
                    p->Port = 0;
                    Rno0 = 3;
                    Err_code = 4;
                    break;
                }
                p->Pad_stop = 0;
                Cursor = 0;
            }
            break;
        case 1:
            Cursor_range = 1;
            if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
                if (Cursor != 1) {
                    Snd_se_stad(0x04060000, NULL);
                    Rno0 = 0;
                    p->Pad_stop = 1;
                    Cursor = 0;
                    break;
                }
                goto out;
            }
            if (G.Key_trg & KEY_CANCEL) {
                goto out;
            }
            break;
        case 2:
            Cursor_range = 2;
            if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
                if (Cursor != 2) {
                    Snd_se_stad(0x04060000, NULL);
                    Rno0 = 4;
                    p->Port = Cursor;
                    p->Pad_stop = 1;
                    break;
                }
                goto out;
            }
            if (G.Key_trg & KEY_CANCEL) {
                goto out;
            }
            break;
        case 3:
            Cursor_range = 0;
            Cursor = 0;
            if ((G.Key_trg & (KEY_OK | KEY_CANCEL)) || (G.Padd_trg.w & PADD_PS_START)) {
                Snd_se_stad(0x04050000, NULL);
                Rno0 = 1;
                p->Pad_stop = 0;
                p->Scrl_cnt = 0;
                p->Scrl_ofs = 0;
            }
            break;
        case 4:
            Mess_print(note_text_center_x(7), 0xC0, &card_mes_data[card_mes_ofs[7]], MESS_ATTR_PROPORTIONAL | 2);
            Rno0 = 5;
            Task_sleep(1);
            break;
        case 5:
            gNoteLoadStep = 0;
            p->Pad_stop = 0;
            gNoteLoadStep = 1;
            Cursor_range = 5;
            Err_code = Card_check(p->Port);
            gNoteLoadStep = 2;
            if (Err_code != 0) {
                switch (Err_code) {
                case 1:
                case 2:
                    Rno0 = 3;
                    Err_code = 4;
                    break;
                case 3:
                    Rno0 = 3;
                    Err_code = 1;
                    break;
                }
                break;
            }
            gNoteLoadStep = 3;
            Err_code = Card_format_check(p->Port);
            if (Err_code == 0) {
                gNoteLoadStep = 4;
                Err_code = Check_card(p->F_num);
                gNoteLoadStep = 5;
                Card_search(p->Port, &Finfo, 0, 0);
                p->Total_size = Finfo.total_size;
            }
            gNoteLoadStep = 6;
            switch (Err_code) {
            case 0:
                if (Mode == 1 && p->File_info.num == 0) {
                    Err_code = 3;
                    Rno0 = 3;
                } else if (Mode == 0 && p->File_info.num == 0 && p->Total_size == 0x1E000) {
                    Err_code = 2;
                    Rno0 = 3;
                } else {
                    Rno0 = 6;
                    Cursor = G.Save_cursor & 0xF;
                    p->Scrl_ofs = G.Save_cursor >> 4;
                }
                break;
            case 1:
                Rno0 = 3;
                Err_code = 4;
                break;
            case 2:
                if (Mode == 1) {
                    Rno0 = 3;
                    Err_code = 9;
                } else {
                    Cursor = 1;
                    Rno0 = 0xC;
                }
                break;
            case 3:
                Rno0 = 3;
                Err_code = 1;
                break;
            }
            break;
        case 6:
            Cursor_range = 4;
            G.Save_cursor = Cursor | (p->Scrl_ofs * 0x10);
            if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
                Snd_se_stad(0x04060000, NULL);
                Card_search(p->Port, &Finfo, 0xFEED, 0xDEADBEEF);
                Dcursor = Cursor;
                if (Finfo.num == 0) {
                    Err_code = Card_check(p->Port);
                    if (Err_code != 0) {
                        Rno0 = 3;
                        Err_code = 4;
                        break;
                    }
                }
                p->Pad_stop = 1;
                Rno0 = 7;
                break;
            }
            if (G.Key_trg & KEY_CANCEL) {
                Snd_se_stad(0x04050000, NULL);
                Rno0 = 0x13;
                break;
            }
            if (note_check_pak_removed(p->Port) != 0) {
                p->Port = 0;
                Rno0 = 3;
                Err_code = 4;
            }
            break;
        case 7:
            Cursor = Dcursor;
            if (Mode == 0) {
                u8 i;

                strcpy(Fname_bak, Finfo.title[Cursor + p->Scrl_ofs].name);
                for (i = 0; i < 22; i++) {
                    Finfo.title[Cursor + p->Scrl_ofs].name[i] = 0;
                }
                /* "ABCDEFGHIJKLMNOP", then "QRAA" in ext, in the Controller Pak's letters (A is 0x1A) */
                strcpy(Finfo.title[Cursor + p->Scrl_ofs].name,
                       "\x1A\x1B\x1C\x1D\x1E\x1F\x20\x21\x22\x23\x24\x25\x26\x27\x28\x29\x2A\x2B\x1A\x1A");
                Finfo.title[Cursor + p->Scrl_ofs].ext[2] += (Cursor + p->Scrl_ofs) / 10;
                Finfo.title[Cursor + p->Scrl_ofs].ext[3] += (Cursor + p->Scrl_ofs) % 10;
                Finfo.title[Cursor + p->Scrl_ofs].terminator = 0;
                Rno0 = 0xF;
                if (p->F_num[Cursor + p->Scrl_ofs] < 15) {
                    p->Cursor_old = Cursor;
                    Cursor = 1;
                    p->Pad_stop = 0;
                } else {
                    Rno0 = 8;
                    if (p->Total_size == 0x1E000) {
                        Err_code = 2;
                        Rno0 = 0xE;
                        p->Cursor_old = Cursor;
                    }
                }
                break;
            }
            Rno0 = 0xE;
            if (p->F_num[Cursor + p->Scrl_ofs] == 0xF) {
                Err_code = 3;
                p->Pad_stop = 0;
                p->Cursor_old = Cursor;
                break;
            }
            Mess_print(note_text_center_x(0x10), 0xCA, &card_mes_data[card_mes_ofs[16]], MESS_ATTR_PROPORTIONAL | 2);
            Rno0 = 0xA;
            break;
        case 8:
            Memcpy((u8 *)Item_work_bak, (u8 *)G.Item_work, sizeof(Item_work_bak));
            Equip_no_bak = G.Equip_no;
            r = Search_item_id(ITEM_INK_RIBBON);
            Cursor = Dcursor;
            if (--G.Item_work[r].Num == 0) {
                G.Item_work[r].Id = 0;
                G.Item_work[r].Size = 0;
                Sort_item();
            }
            G.Save_cnt += 1;
            Save_push();
            Memcpy(p->Save_info[Cursor + p->Scrl_ofs], (u8 *) G.Save_data_head, 0x80);
            Card_mess_make(Card_mess, (SAVE_DATA *) &G.Card_head, Cursor + p->Scrl_ofs);
            Err_code = Card_write(&G.Card_head, p->Port, &Finfo.title[Cursor + p->Scrl_ofs], 0xFEED,
                                  0xDEADBEEF, Card_mess, 0x800);
            if (Err_code != 0) {
                G.Save_cnt -= 1;
                Memcpy((u8 *)G.Item_work, (u8 *)Item_work_bak, sizeof(Item_work_bak));
                Err_code = 5;
                Rno0 = 3;
                G.Equip_no = Equip_no_bak;
                p->Pad_stop = 0;
                break;
            }
            p->F_num[Cursor + p->Scrl_ofs] = 0;
            p->Cursor_x = -1;
            p->Wait_cnt = 0;
            Rno0 = 9;
            p->Input_wait = Input_wait_tbl[0] >> 1;
        case 9:
            if (--p->Input_wait == 0) {
                if (++p->Cursor_x < 0) {
                    goto done;
                }
                p->Wait_cnt += 1;
                p->Input_wait = Input_wait_tbl[p->Wait_cnt] >> 1;
            }
            break;
        case 10:
            Rno0 = 0xB;
            break;
        case 11:
            {

                Cursor = Dcursor;
                Err_code = Card_read((u8 *) &p->Card, &p->File_info.title[p->F_num[Cursor + p->Scrl_ofs]], 0xFEED,
                                     0xDEADBEEF, 0x800, 0);
                if (Err_code != 0) {
                    Err_code = 6;
                    Rno0 = 0xE;
                    p->Cursor_old = Cursor;
                    p->Pad_stop = 0;
                    break;
                }
                *(SaveBlock *) &G.Card_head = *(SaveBlock *) &p->Card;
                if (G.Pl_id == 0xC || G.Pl_id == 0xD) {
                    G.System_flg = (G.System_flg & ~SYS_TOFU) | SYS_4TH_SURVIVOR;
                    if (G.Pl_id == 0xD) {
                        G.System_flg |= SYS_TOFU;
                    }
                    Err_code = 1;
                    goto leave;
                }
                Load_pop();
                goto done;
            }
        case 12:
            Cursor_range = 1;
            if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
                if (Cursor != 0) {
                    Snd_se_stad(0x04050000, NULL);
                    Cursor = 0;
                    Rno0 = 1;
                } else {
                    Snd_se_stad(0x04060000, NULL);
                    Rno0 = 0xD;
                }
                break;
            }
            if (G.Key_trg & KEY_CANCEL) {
                Snd_se_stad(0x04050000, NULL);
                Rno0 = 0;
                p->Pad_stop = 1;
                Cursor = 0;
            }
            if (note_check_pak_removed(p->Port) != 0) {
                p->Port = 0;
                Rno0 = 3;
                Err_code = 4;
            }
            break;
        case 13:
            Err_code = Card_check(p->Port);
            if (Err_code == 0) {
                Err_code = Card_format_check(p->Port);
                if (Err_code != 2) {
                    Err_code = 0;
                    Rno0 = 3;
                } else if (Card_format(p->Port) == 0) {
                    Rno0 = 4;
                    G.Save_cursor = 0;
                    p->Pad_stop = 1;
                } else {
                    Err_code = 0;
                    Rno0 = 3;
                }
            } else {
                if (Err_code == 1) {
                    Err_code = 4;
                } else {
                    Err_code = 0;
                }
                Cursor = 0;
                Rno0 = 3;
            }
            break;
        case 14:
            Cursor_range = 0;
            Cursor = 0;
            if ((G.Key_trg & (KEY_OK | KEY_CANCEL)) || (G.Padd_trg.w & PADD_PS_START)) {
                p->Pad_stop = 0;
                Snd_se_stad(0x04040000, NULL);
                Rno0 = 6;
                if (Err_code == 2) {
                    Rno0 = 1;
                    p->Scrl_cnt = 0;
                    p->Scrl_ofs = 0;
                } else {
                    Cursor = p->Cursor_old;
                    Cursor_range = Cursor;
                }
            }
            Mess_print(note_text_center_x(Err_code + 0x14), 0xC4, card_mes_data + card_mes_ofs[Err_code + 0x14],
                       MESS_ATTR_PROPORTIONAL | 0x12);
            if (note_check_pak_removed(p->Port) != 0) {
                p->Port = 0;
                Rno0 = 3;
                Err_code = 4;
            }
            break;
        case 15:
            Cursor_range = 1;
            if ((G.Key_trg & KEY_OK) || (G.Padd_trg.w & PADD_PS_START)) {
                if (Cursor == 0) {
                    Snd_se_stad(0x04060000, NULL);
                    Rno0 = 8;
                    Ccnt = 0;
                    p->Pad_stop = 1;
                } else {
                    Snd_se_stad(0x04050000, NULL);
                    Rno0 = 6;
                }
                Cursor = p->Cursor_old;
                Cursor_range = Cursor;
                break;
            }
            if (G.Key_trg & KEY_CANCEL) {
                Snd_se_stad(0x04050000, NULL);
                Cursor = p->Cursor_old;
                Rno0 = 6;
                Cursor_range = Cursor;
            }
            if (note_check_pak_removed(p->Port) != 0) {
                p->Port = 0;
                Rno0 = 3;
                Err_code = 4;
            }
            break;
        case 16:
            p->Scrl_cnt += 0x14;
            if (p->Scrl_cnt == 0) {
                Rno0 = 6;
            }
            break;
        case 17:
            p->Scrl_cnt -= 0x14;
            if (p->Scrl_cnt == -0x14) {
                p->Scrl_cnt = 0;
                Rno0 = 6;
            }
            break;
        case 18:
            Rno0 = 6;
            p->Pad_stop = 0;
            break;
        case 19:
            if (Card_check(p->Port ^ 1) != 0) {
                Cursor = 0;
                p->skip_exit_sound = 1;
                goto out;
            }
            Cursor = 0;
            Rno0 = 0;
            break;
        case 20:
            Cursor_range = 1;
            if (G.Key_trg & KEY_OK) {
                if (Cursor == 0) {
                    Snd_se_stad(0x04050000, NULL);
                    goto done;
                }
                Cursor = 0;
                Snd_se_stad(0x04060000, NULL);
                Rno0 = 0;
            }
            if (G.Key_trg & KEY_CANCEL) {
                Snd_se_stad(0x04060000, NULL);
                Rno0 = 0;
            }
            break;
        }
    draw:
        Mess_disp(Rno0, Mode, Cursor, Err_code);
        p->unused1E = 0;
        Task_sleep(1);
    }
out:
    if (p->skip_exit_sound == 0) {
        Snd_se_stad(0x04050000, NULL);
    }
leave:
    if (Mode == 0) {
        Rno0 = 0x14;
        if (G.System_flg & SYS_ENDING) {
            Cursor = 1;
            goto draw;
        }
    }
    if (Mode == 1) {
        G.System_flg |= SYS_LOAD_SCREEN;
    }
done:
    Cardaccess_exit(Mode);
}

/* opens the note screen: fades, clears the state block, lays out its box from the width of
   string 0x21. The rect on the stack is written and never read. */
void Cardaccess_init(void) {
    RECT Rect;

    Fade_set(FADE_COLOR | 3, 0, FADE_ALL, 1);
    Fade_adjust(3, 0, 0, NULL);
    Memclr((s32 *)pMwork, 0x45D);
    Main.vsync_wait = 2;
    Bg_set_mode(0, 1);
    Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
    while (!Fade_status(0)) {
        Task_sleep(1);
    }
    Rect.x = (0x68 - note_text_width(0x21)) / 2;
    Rect.w = 0x140 - (0x68 - note_text_width(0x21)) / 2 * 2;
    pMwork->Bg_kido = 0;
    pMwork->Bg_rect.x = (0x68 - note_text_width(0x21)) / 2 - 4;
    pMwork->Bg_rect.y = 0x32;
    pMwork->Bg_rect.w = note_text_width(0x21) + 0xE2;
    pMwork->Bg_rect.h = 0x6A;
    pMwork->Scrl_ofs = 0;
    pMwork->Scrl_cnt = 0;
    pMwork->Scrl_disp = 0;
    pMwork->Pad_stop = 0;
    Task_sleep(2);
}

void Cardaccess_exit(u32 Mode) {
    Fade_off(3);
    Fade_set(FADE_BLACK, 0x1800, FADE_ALL, 1);
    while (!Fade_status(0)) {
        Task_sleep(1);
    }
    request_background_picture(gNoteScreenSavedPicture);
    Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
    Fade_adjust(0, 0x7FFF, 0xFFFF, 0);
    Task_sleep(1);
    if (Mode == 0 && !(G.System_flg & SYS_ENDING)) {
        Main.bg_changed = Main.vsync_wait = 2;
    }
}

/* draws the note screen's text for state Rno, with the note list and its box in states 6-10, 14-17;
   Cursor is the cursor's row. Bg_kido, the box's brightness, steps up to 0x1E while the list is up. */
extern "C++" void Mess_disp(u32 Rno, s32 Mode, s32 Cursor, s32 Err_code) {
    u8 Mess_work[0x48];
    TILE rect;
    MWORK *p = pMwork;
    s32 Kido_flg = 0;
    SAVE_DATA *pSave_info;
    u32 i;
    u32 No;
    s32 Col;
    u8 Disp_ofs;
    u8 *pMes;
    u8 shade;
    u8 End_flg;

    switch (Rno) {
    case 2:
        if (Mode == 0) {
            Mess_print(note_text_center_x(5), 0x40, &card_mes_data[card_mes_ofs[5]], MESS_ATTR_PROPORTIONAL | 2);
            Mess_print(note_text_center_x(3), 0x90, &card_mes_data[card_mes_ofs[0]], MESS_ATTR_PROPORTIONAL | 2);
        } else {
            Mess_print(note_text_center_x(6), 0x40, &card_mes_data[card_mes_ofs[6]], MESS_ATTR_PROPORTIONAL | 2);
            Mess_print(note_text_center_x(3), 0x90, &card_mes_data[card_mes_ofs[1]], MESS_ATTR_PROPORTIONAL | 2);
        }
        Mess_print(note_text_center_x(3), 0x60, &card_mes_data[card_mes_ofs[2]], MESS_ATTR_PROPORTIONAL | 2);
        Mess_print(note_text_center_x(3), 0x78, &card_mes_data[card_mes_ofs[3]], MESS_ATTR_PROPORTIONAL | 2);
        Cursor_disp(note_text_center_x(3) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case 15:
        Mess_print(note_text_center_x(8), 0xB2, &card_mes_data[card_mes_ofs[8]], MESS_ATTR_PROPORTIONAL | 0x12);
        Mess_print(0x8B, 0xC4, &card_mes_data[card_mes_ofs[9]], MESS_ATTR_PROPORTIONAL | 2);
        Mess_print(0x8B, 0xD6, &card_mes_data[card_mes_ofs[10]], MESS_ATTR_PROPORTIONAL | 2);
        Cursor_disp(0x7B, Cursor * 0x12 + 0xC4);
        Print14((0x68 - note_text_width(0x21)) / 2 - 7, p->Cursor_old * 0x14 + 0x38, 3, 0, "&", 0);
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
    case 16:
    case 17:
        shade = p->Bg_kido;
        shade = shade + shade * 2 + (p->Bg_kido >> 1);
        rect.rgba.c.r = rect.rgba.c.b = rect.rgba.c.g = rect.rgba.c.a = shade;
        rect.box.s.x = p->Bg_rect.x;
        rect.box.s.y = p->Bg_rect.y;
        rect.box.s.w = p->Bg_rect.w;
        rect.box.s.h = p->Bg_rect.h;
        G.task2_gdl = prim_draw_fill_rect(G.task2_gdl, &rect);
        for (i = 0; p->Scrl_cnt != 0 ? i < 6 : i < 5; i++) {
            Col = 0;
            if (Rno == 0x11) {
                No = i + p->Scrl_ofs - 1;
            } else {
                No = i + p->Scrl_ofs;
            }
            if (No < 9) {
                Mess_work[0] = 0;
            } else {
                Mess_work[0] = (No + 1) / 10 + 0xC;
            }
            Mess_work[2] = 0xFE;
            Mess_work[1] = (No + 1) % 10 + 0xC;
            Mess_print((0x68 - note_text_width(0x21)) / 2 + 2, p->Scrl_cnt + 0x38 + i * 0x14, Mess_work,
                MESS_ATTR_PROPORTIONAL | 2);
            Mess_work[0] = 1;
            Mess_work[1] = 0xFE;
            Mess_print((0x68 - note_text_width(0x21)) / 2 + 0x19, p->Scrl_cnt + 0x38 + i * 0x14, Mess_work, 2);
            if (p->F_num[No] < 15) {
                pSave_info = (SAVE_DATA *) p->Save_info[No];
                if (pSave_info->Status_bak & STATUS_SCENARIO_B) {
                    if (pSave_info->Pl_id & PL_ID_CLAIRE) {
                        Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x21]], 0xE);
                        Col = 2;
                    } else {
                        Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x20]], 0xE);
                        Col = 4;
                    }
                } else if (pSave_info->Pl_id & PL_ID_CLAIRE) {
                    Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x1F]], 0xE);
                    Col = 2;
                } else {
                    Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x1E]], 0xE);
                    Col = 4;
                }
                if (pSave_info->Status_bak & STATUS_EASY) {
                    Col = 0;
                }
                if (pSave_info->Pl_id == 0xC) {
                    Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x22]], 0xE);
                    Col = 3;
                }
                if (pSave_info->Pl_id == 0xD) {
                    Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x23]], 0xE);
                    Col = 0;
                }
                for (pMes = Mess_work, Disp_ofs = 0; *pMes != 0xFE; pMes++, Disp_ofs++) {
                }
                Memcpy(&Mess_work[Disp_ofs], &card_mes_data[card_mes_ofs[0x24]], 4);
                Mess_work[Disp_ofs + 1] += pSave_info->Save_cnt / 10;
                Mess_work[Disp_ofs + 2] += pSave_info->Save_cnt % 10;
                Memcpy(&Mess_work[Disp_ofs + 4], &card_mes_data[card_mes_ofs[pSave_info->Save_area + 0x25]], 0x18);
                if (Rno == 9 && i == Cursor) {
                    End_flg = p->Input_wait == 1 && Mess_work[p->Cursor_x + 1] == 0xFE;
                    if (p->Cursor_x >= 0) {
                        if (Mess_work[p->Cursor_x] >= 0xEE && Mess_work[p->Cursor_x] <= 0xF0) {
                            p->Cursor_x += 1;
                        }
                        if (Cursor_x_old != p->Cursor_x) {
                            if (Mess_work[p->Cursor_x] != 0) {
                                Snd_se_stad(0x02220000, NULL);
                            } else {
                                Snd_se_stad(0x02240000, NULL);
                                p->Input_wait = 0xA;
                            }
                        }
                        Mess_work[p->Cursor_x + 1] = 0xFE;
                    } else {
                        Mess_work[0] = 0xFE;
                    }
                    if (p->Cursor_x >= Disp_ofs) {
                        Mess_print((0x68 - note_text_width(0x21)) / 2 + 0x25 + note_text_width(0x21),
                                   p->Scrl_cnt + 0x38 + i * 0x14, &Mess_work[Disp_ofs], MESS_ATTR_PROPORTIONAL | 2);
                    }
                    if (End_flg) {
                        p->Cursor_x = -2;
                    }
                } else {
                    Mess_print((0x68 - note_text_width(0x21)) / 2 + 0x25 + note_text_width(0x21),
                               p->Scrl_cnt + 0x38 + i * 0x14, &Mess_work[Disp_ofs], MESS_ATTR_PROPORTIONAL | 2);
                }
                Mess_work[Disp_ofs] = 0xFE;
            } else {
                if (p->Total_size == 0x1E000) {
                    Col = 3;
                }
                Memcpy(Mess_work, &card_mes_data[card_mes_ofs[0x11]], 0xF);
            }
            Mess_print((0x68 - note_text_width(0x21)) / 2 + 0x25, p->Scrl_cnt + 0x38 + i * 0x14, Mess_work,
                       Col * 0x10 | MESS_ATTR_PROPORTIONAL | 2);
        }
        if (p->Port == 0) {
            Mess_print(note_text_center_x(2), 0x14, &card_mes_data[card_mes_ofs[2]], MESS_ATTR_PROPORTIONAL | 2);
        } else {
            Mess_print(note_text_center_x(3), 0x14, &card_mes_data[card_mes_ofs[3]], MESS_ATTR_PROPORTIONAL | 2);
        }
        if (Rno != 0xE && Rno != 0xF && Rno != 9) {
            Cursor_disp((0x68 - note_text_width(0x21)) / 2 - 7, Cursor * 0x14 + 0x38);
        }
        if (Rno == 0xE && (Err_code == 2 || Err_code == 3 || Err_code == 7 || Err_code == 8)) {
            Print14((0x68 - note_text_width(0x21)) / 2 - 7, p->Cursor_old * 0x14 + 0x38, 3, 0, "&", 0);
        }
        Kido_flg = 1;
        if (Rno != 9) {
            Mess_work[0] = 0xFE;
            Mess_work[1] = 0xFE;
            p->Scrl_disp += 1;
            if (p->Scrl_disp >= 0x20) {
                p->Scrl_disp = 0;
            }
            if (p->Scrl_disp < 0x10 || p->Scrl_cnt != 0) {
                if (p->Scrl_ofs != 0) {
                    Mess_work[0] = 0x9C;
                    Mess_print(0x99, 0x24, Mess_work, 2);
                }
                if (p->Scrl_ofs < 0xA) {
                    Mess_work[0] = 0xB;
                    Mess_print(0x99, 0x9C, Mess_work, 2);
                }
            }
        }
        break;
    case 12:
        if (p->Port == 0) {
            Mess_print(note_text_center_x(2), 0x14, &card_mes_data[card_mes_ofs[2]], MESS_ATTR_PROPORTIONAL | 2);
        } else {
            Mess_print(note_text_center_x(3), 0x14, &card_mes_data[card_mes_ofs[3]], MESS_ATTR_PROPORTIONAL | 2);
        }
        Mess_print(note_text_center_x(0xB), 0x40, &card_mes_data[card_mes_ofs[0xB]], MESS_ATTR_PROPORTIONAL | 0x12);
        Mess_print(note_text_center_x(0xD), 0x60, &card_mes_data[card_mes_ofs[0xC]], MESS_ATTR_PROPORTIONAL | 2);
        Mess_print(note_text_center_x(0xD), 0x78, &card_mes_data[card_mes_ofs[0xD]], MESS_ATTR_PROPORTIONAL | 2);
        Cursor_disp(note_text_center_x(0xD) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case 1:
        Mess_print(note_text_center_x(0xF), 0x60, &card_mes_data[card_mes_ofs[0xE]], MESS_ATTR_PROPORTIONAL | 2);
        Mess_print(note_text_center_x(0xF), 0x78, &card_mes_data[card_mes_ofs[0xF]], MESS_ATTR_PROPORTIONAL | 2);
        Cursor_disp(note_text_center_x(0xF) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case 3:
        if (Err_code != 4) {
            if (pMwork->Port == 0) {
                Mess_print(note_text_center_x(2), 0x14, &card_mes_data[card_mes_ofs[2]], MESS_ATTR_PROPORTIONAL | 2);
            } else {
                Mess_print(note_text_center_x(3), 0x14, &card_mes_data[card_mes_ofs[3]], MESS_ATTR_PROPORTIONAL | 2);
            }
        }
        Mess_print(note_text_center_x(Err_code + 0x14), 0x60,
                   &card_mes_data[card_mes_ofs[Err_code + 0x14]], MESS_ATTR_PROPORTIONAL | 0x12);
        break;
    case 20:
        Mess_print(note_text_center_x(0x12), 0x40, &card_mes_data[card_mes_ofs[0x12]], MESS_ATTR_PROPORTIONAL | 0x12);
        Mess_print(note_text_center_x(0x12), 0x54, &card_mes_data[card_mes_ofs[0x13]], MESS_ATTR_PROPORTIONAL | 0x12);
        Mess_print(note_text_center_x(0xA), 0x74, &card_mes_data[card_mes_ofs[9]], MESS_ATTR_PROPORTIONAL | 2);
        Mess_print(note_text_center_x(0xA), 0x8C, &card_mes_data[card_mes_ofs[10]], MESS_ATTR_PROPORTIONAL | 2);
        Cursor_disp(note_text_center_x(0xA) - 0x10, Cursor * 0x18 + 0x74);
        break;
    case 0:
    case 4:
    case 5:
    case 11:
    case 13:
    case 18:
    case 19:
        break;
    }
    if (Kido_flg) {
        p->Bg_kido += 3;
        if (p->Bg_kido >= 0x1F) {
            p->Bg_kido = 0x1E;
        }
    } else {
        p->Bg_kido = 0;
    }
    Cursor_x_old = p->Cursor_x;
    Fade_adjust(3, p->Bg_kido << 7, 0, &p->Bg_rect);
}

void Cursor_disp(u32 X, u32 Y) {
    if (pMwork->Cdisp == 0) {
        Print14(X, Y, 0, 0, "&", 0);
    }
}

void Search_f_num(u8 *F_num) {
    u32 i;
    u32 W;

    for (i = 0; i < 15; i++) {
        F_num[i] = 15;
    }
    for (i = 0; i < 15; i++) {
        if (i >= pMwork->File_info.num) {
            break;
        }
        W = pMwork->File_info.title[i].ext[2] - 0x1A;
        F_num[W * 10 + pMwork->File_info.title[i].ext[3] - 0x1A] = i;
    }
}

/* fills F_num from the notes on the current port and reads each one's 0x80-byte head into MWORK.Save_info,
   by way of MWORK.Card + 0x200. Returns 0, or what is wrong with the port. */
s32 Check_card(u8 *F_num) {
    MWORK *p;
    u32 i;
    u32 Status;

    p = pMwork;
    gNoteLoadStep = 6;
    Card_search(p->Port, &p->File_info, 0xFEED, 0xDEADBEEF);
    gNoteLoadStep = 7;
    Search_f_num(F_num);
    gNoteLoadStep = 8;
    if (p->File_info.num != 0) {
        gNoteLoadStep = 9;
        for (i = 0; i < 15; i++) {
            if (F_num[i] != 15) {
                gNoteLoadStep = 10;
                Status = Card_read((u8 *) &p->Card.Save_data, &p->File_info.title[F_num[i]], 0xFEED, 0xDEADBEEF, 0x80,
                                   0x200);
                gNoteLoadStep = 11;
                if (Status != 0) {
                    goto fail;
                }
                Memcpy(p->Save_info[i], (u8 *) &p->Card.Save_data, 0x80);
            }
        }
        return 0;
    }
fail:
    gNoteLoadStep = 12;
    Status = Card_check(p->Port);
    gNoteLoadStep = 13;
    if (Status != 0) {
        if (Status != 3) {
            Status = Card_format_check(p->Port);
            gNoteLoadStep = 14;
            return Status;
        }
        return 3;
    }
    return 0;
}

s32 note_check_pak_removed(s32 port) {
    return 0;
}

/* tests both places a note can be: bit 0 is set when port 0 (the save copy) fails, bit 1 when port 1 does */
s32 Wslot_check(void) {
    u8 Ret;

    Mess_print(note_text_center_x(7), 0xC0, &card_mes_data[card_mes_ofs[7]], MESS_ATTR_PROPORTIONAL | 2);
    Task_sleep(2);
    Ret = Card_check(0) & 1;
    return Ret | ((Card_check(1) & 1) * 2);
}

/* fills in the line of save slot `Cursor`'s note: the character's template ("RE2  00.ClaireB/00/", in
   the full-width letters of the PlayStation's memory card titles), then the slot number, the save
   count and the room's name */
void Card_mess_make(u8 *Mess, SAVE_DATA *Save_data, u8 Cursor) {
    Global *g = &G;
    u8 number = Cursor + 1;
    u8 id = g->Pl_id;

    if (id != 0xC && id != 0xD) {
        if (g->Status_bak & STATUS_SCENARIO_B) {
            if (id & PL_ID_CLAIRE) {
                Memcpy(Mess, "ＲＥ２　　００．ＣｌａｉｒｅＢ／００／", 0x2E);
            } else {
                Memcpy(Mess, "ＲＥ２　　００．ＬｅｏｎＢ　　／００／", 0x2E);
            }
        } else if (id & PL_ID_CLAIRE) {
            Memcpy(Mess, "ＲＥ２　　００．ＣｌａｉｒｅＡ／００／", 0x2E);
        } else {
            Memcpy(Mess, "ＲＥ２　　００．ＬｅｏｎＡ　　／００／", 0x2E);
        }
    } else if (id == 0xC) {
        Memcpy(Mess, "ＲＥ２　　００．Ｈｕｎｋ　　　／００／", 0x2E);
    } else {
        Memcpy(Mess, "ＲＥ２　　００．Ｔｏｆｕ　　　／００／", 0x2E);
    }
    if (number >= 10) {
        Mess[0x13] += number / 10;
    } else {
        Memcpy(Mess + 0x12, "　", 2);
    }
    if (g->Status_bak & STATUS_EASY) {
        Memcpy(Mess + 0x10, "Ｅ", 2);
    }
    Mess[0x15] += number % 10;
    Mess[0x29] += g->Save_cnt / 10;
    Mess[0x2B] += g->Save_cnt % 10;
    Memcpy(Mess + 0x2E, Save_area[g->Save_area], 0x1B);
}

/* saves the state Load_pop puts back, and adds the time played since the last save */
void Save_push(void) {
    Global *g = &G;

    g->Pl_id = g->Player.Id;
    g->Pl_pos_x = g->Player.M.t.x;
    g->Pl_pos_y = g->Player.M.t.y;
    g->Pl_pos_z = g->Player.M.t.z;
    g->saved_cdir_y = g->Player.Cdir.y;
    if (g->System_flg & SYS_ENDING) {
        g->Game_play_time = 0;
    } else {
        g->Game_play_time += sched_wait_frames(-1) - g->Game_time_offset;
        g->Game_time_offset = sched_wait_frames(-1);
    }
    g->Equip_id = St.Equip_item_id;
    g->Equip_no = St.Equip_item_no;
    if (G.System_flg & SYS_EASY) {
        G.Status_flg |= STATUS_EASY;
    }
    g->Status_bak = g->Status_flg;
    g->Pl_life = g->Player.Life;
    g->Pl_poison_down = g->Player.Poison_down;
    g->Pl_poison_timer = g->Player.Poison_timer;
    g->Vol_Se = Volume_Se;
    g->Vol_Bgm = Volume_Bgm;
    g->Stereo = g->Sound_mode;
    g->Key_idx = Main.Key_idx;
}

/* puts back what Save_push saved, all but the player's place: flags (STATUS_EASY sets SYS_EASY), the equipped item,
   health, poison, the two channel volumes, stereo and the key layout */
void Load_pop(void) {
    G.Status_flg = G.Status_bak;
    if (G.Status_flg & STATUS_EASY) {
        G.System_flg |= SYS_EASY;
    }
    Snd_sys_stereo(G.Stereo);
    St.Equip_item_id = G.Equip_id;
    St.Equip_item_no = G.Equip_no;
    G.Player.Life = G.Pl_life;
    G.Player.Poison_down = G.Pl_poison_down;
    G.Player.Poison_timer = G.Pl_poison_timer;
    Volume_Se = G.Vol_Se;
    Volume_Bgm = G.Vol_Bgm;
    snd_apply_master_volume(1);
    G.Sound_mode = G.Stereo;
    Main.Key_idx = G.Key_idx;
}

void Clear_event(void) {

}

void Clear_event2(void) {

}

void mem_card_unused_stub(void) {

}

/* one saved note: its checksum, then 0x820 bytes, opening with its state */
typedef struct SaveSlot {
    /* 0x000 */ u32 sum;
    /* 0x004 */ OSPfsState state;
    /* 0x024 */ u8 rest[0x820 - 0x20];
} SaveSlot; /* size = 0x824 */

typedef struct SramSaveFile {
    /* 0x00 */ SramHeader header;
    /* 0x08 */ SaveSlot saves[15];
} SramSaveFile;

static SramSaveFile gSramImage;

/* writes a note: Cap bytes from Head, whose blockEntry and title it sets first, to the pak on port 1 and up,
   else to the save copy, with its checksum. */
s32 Card_write(_CARD *Head, u8 Port, NoteEntry *entry, u16 company, u32 game, u8 *Title, u32 Cap) {
    u8 Cardinf[0x200];
    char Filename[32] = "bu00:"; /* the PlayStation's memory card path, never used here */
    s32 slot;

    Head->blockEntry = Cap / 0x2000 + (Cap % 0x2000 != 0); /* its size in the PlayStation's blocks */
    strcpy(Head->title, Title);
    gPakRequest.kind = 7;
    gPakRequest.args = &gPakNoteRequest;
    gPakNoteRequest.port = Port;
    gPakNoteRequest.state = (u32 *) &gPakRequestState;
    gPakNoteRequest.size = Cap;
    gPakNoteRequest.game = game;
    gPakNoteRequest.company = company;
    strncpy(gPakNoteRequest.name, entry->name, 16);
    strncpy(gPakNoteRequest.ext, entry->ext, 4);
    gPakNoteRequest.rw_flag = 1;
    gPakNoteRequest.offset = 0;
    gPakNoteRequest.buf = (u8 *) Head;
    gPakNoteRequest.queue = &gPakReplyQueue;
    if (pMwork->Port == 0) {
        slot = (entry->ext[2] - 0x1A) * 10 + (entry->ext[3] - 0x1A);
        memcpy(&gSramImage.saves[slot].state, &gPakNoteRequest.size, sizeof(OSPfsState));
        memcpy(gSramImage.saves[slot].rest, gPakNoteRequest.buf, gPakNoteRequest.size);
        gSramImage.saves[slot].sum = save_checksum((u16 *) &gSramImage.saves[slot].state, 0x820);
        if (gSramEnabled != 0) {
            if (sram_write_verify((s32 *) &gSramImage) != 0) {
                gPakRequestState = 0xB;
            } else {
                gPakRequestState = 0;
            }
        } else {
            gPakRequestState = 0;
        }
        osSendMesg(gPakNoteRequest.queue, NULL, 0);
        return gPakRequestState;
    }
    cont_send_request(&gPakRequest);
    osRecvMesg(&gPakReplyQueue, NULL, 1);
    return gPakRequestState;
}

/* reads Cap bytes at Offset of a note into Head: from the pak on port 1 and up, else from the save copy. */
s32 Card_read(u8 *Head, NoteEntry *entry, u16 company, u32 game, u32 Cap, u32 Offset) {
    s32 slot;

    gPakRequest.kind = 7;
    gPakRequest.args = &gPakNoteRequest;
    gPakNoteRequest.port = pMwork->Port;
    gPakNoteRequest.state = (u32 *) &gPakRequestState;
    gPakNoteRequest.company = company;
    gPakNoteRequest.size = Cap;
    gPakNoteRequest.game = game;
    strncpy(gPakNoteRequest.name, entry->name, 16);
    strncpy(gPakNoteRequest.ext, entry->ext, 4);
    gPakNoteRequest.rw_flag = 0;
    gPakNoteRequest.offset = Offset;
    gPakNoteRequest.buf = (u8 *) Head;
    gPakNoteRequest.queue = &gPakReplyQueue;
    if (pMwork->Port == 0) {
        slot = (entry->ext[2] - 0x1A) * 10 + (entry->ext[3] - 0x1A);
        memcpy(Head, gSramImage.saves[slot].rest + Offset, gPakNoteRequest.size);
        osSendMesg(gPakNoteRequest.queue, NULL, 0);
        gPakRequestState = 0;
        return gPakRequestState;
    }
    cont_send_request(&gPakRequest);
    osRecvMesg(&gPakReplyQueue, NULL, 1);
    return gPakRequestState;
}

/* Lists the notes of the given company and game code. */
void Card_search(u32 Port, CFILE_INFO *Buff, u16 company, u32 game) {
    s32 i;

    Buff->num = 0;
    Buff->total_size = 0;
    for (i = 0; i < 16; i++) {
        if (gPakStatesRequest.state_errors[i] == 0 && gPakStatesRequest.states[i].company_code == company &&
            gPakStatesRequest.states[i].game_code == game) {
            strncpy(Buff->title[Buff->num].name, gPakStatesRequest.states[i].game_name, 16);
            strncpy(Buff->title[Buff->num].ext, gPakStatesRequest.states[i].ext_name, 4);
            Buff->title[Buff->num].terminator = 0;
            Buff->title[Buff->num].unused15 = 0;
            Buff->size[Buff->num] = gPakStatesRequest.states[i].file_size;
            Buff->total_size += gPakStatesRequest.states[i].file_size;
            Buff->num++;
        }
    }
}

// Returns Ret unset if every try fails (the game returns whatever s0 held).
s32 Card_check(u32 Port) {
    u32 Cnt = 8;
    u32 Old_ret = 0xFF;
    u32 Ret;

    Clear_event();
    for (; Cnt != 0; Cnt--) {
        if (_card_info(Port << 4)) {
            Ret = Get_card_event();
            if (Ret == 3) {
                return 3;
            }
            if (!(Ret & 1) && Ret == Old_ret) {
                break;
            }
            Old_ret = Ret;
        }
    }
    return Ret;
}

s32 Card_format_check(u32 Port) {
    u32 Cnt = 3;
    u32 Ret;

    Clear_event();
    do {
        if (_card_load(Port << 4)) {
            Ret = Get_card_event();
            if (Ret == 0) {
                return 0;
            }
        }
    } while (--Cnt);
    return Ret;
}

s32 Card_format(u32 Port) {
    char Key[] = "bu00:";

    Key[2] += Port;
    return format(Key) ^ 1;
}

// States 5-9 and out-of-range ones leave result unset; the game returns whatever s0 held.
s32 Get_card_event(void) {
    s32 result;
    u32 state;

    osRecvMesg(&gPakReplyQueue, NULL, 1);
    state = gPakRequestState;
    switch (state) {
    case 0:
        result = 0;
        break;
    case 2:
        result = 2;
        break;
    case 1:
    case 3:
    case 4:
    case 10:
    case 11:
        result = 3;
        break;
    }
    return result;
}

/* A stub: Card_format uses its (undefined) result. */
s32 format(char *fs) {

}

/* Asks the controller thread to set up the pak on the port (kind 5). Port 0, the save copy, answers at once
   with 0; with gControllerPakEnabled off the others answer at once with 10. */
s32 _card_info(s32 chan) {
    s32 port;

    gPakRequest.kind = 5;
    port = chan >> 4;
    gPakRequest.args = &gPakInitRequest;
    gPakInitRequest.channel = port;
    gPakInitRequest.result = (u32 *) &gPakRequestState;
    gPakInitRequest.done_queue = &gPakReplyQueue;
    if (port == 0) {
        gPakRequestState = 0;
        osSendMesg(&gPakReplyQueue, NULL, 0);
    } else if (gControllerPakEnabled[0] != 0) {
        cont_send_request(&gPakRequest);
        return 1;
    } else {
        gPakRequestState = 10;
        osSendMesg(&gPakReplyQueue, NULL, 0);
    }
    return 1;
}

/* Asks for the file states of a port's notes: from the controller thread (kind 6), or for port 0 from the save
   copy, where a save with a wrong checksum is cleared. */
s32 _card_load(s32 chan) {
    s32 port;
    s32 r;
    s32 i;

    gPakRequest.kind = 6;
    port = chan >> 4;
    gPakRequest.args = &gPakStatesRequest;
    gPakStatesRequest.port = port;
    gPakStatesRequest.state = (u32 *) &gPakRequestState;
    gPakStatesRequest.queue = &gPakReplyQueue;
    if (port == 0) {
        if (gSramEnabled != 0) {
            r = sram_read_or_format(&gSramImage);
        } else {
            r = gSaveCopyUnformatted != 0;
        }
        switch (r) {
        case -3:
        case -2:
        case -1:
            gPakRequestState = 10;
            break;
        case 1:
            gSaveCopyUnformatted = 0;
        case 0:
            for (i = 0; i < 15; i++) {
                u32 sum = save_checksum((u16 *) &gSramImage.saves[i].state, 0x820);

                if (sum != gSramImage.saves[i].sum) {
                    bzero(&gSramImage.saves[i], sizeof(SaveSlot));
                }
                memcpy(&gPakStatesRequest.states[i], &gSramImage.saves[i].state, sizeof(OSPfsState));
            }
            gPakRequestState = 0;
            break;
        }
        osSendMesg(gPakStatesRequest.queue, NULL, 0);
        return 1;
    }
    cont_send_request(&gPakRequest);
    return 1;
}
