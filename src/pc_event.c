#include "common.h"
#include "game.h"
#include "draw.h"
#include "gfx.h"
#include "main.h"
#include "mojidisp.h"
#include "monitor.h"
#include "pad.h"
#include "player.h"
#include "snd.h"
#include "status.h"

u8 pc_mes_data[] = {
    0, 0, 0, 0, 9, 0xE3, 0xA7, 0xD1, 0xEE, 0xC, 0xAE, 0xB1, 0x3B, 0xE5, 0xB3, 0xA,
    0xFE, 0, 0, 9, 0xC4, 0x3B, 0xCF, 0x6F, 0xE3, 0xA7, 0xFE, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0xD1, 0xEE, 0xC, 0xAE, 0xEF, 0x5E, 0xF0, 0x45,
    0xA, 0xFE, 0, 0, 9, 0xC4, 0x3B, 0xCF, 0x6F, 0xE3, 0xA7, 0xFE, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xD1, 0xEE, 0xC, 0xAE, 0xEF, 0x5B,
    0xA, 0xFE, 0, 0, 0, 0, 9, 0xAC, 0x3B, 0xE3, 0xAD, 0x3B, 0x92, 0xE3, 0xA7, 0x6F,
    0xFE, 0, 0, 0, 0, 0, 0xD1, 0xEE, 0xC, 0xAE, 0x83, 0xEF, 0x5E, 0xF0, 0x45, 0x92,
    0x5D, 0x75, 0x63, 0xA, 0xFE, 0, 0, 0, 0, 9, 0xAC, 0x3B, 0xE3, 0xB7, 0xEE, 7,
    0xEE, 0xC, 0xAE, 0xEF, 0x5B, 0x3C, 0x3C, 0x3C, 0xA, 0xFE, 0, 0, 0, 9, 0xD1, 0xEE,
    0xC, 0xAE, 0x85, 0xEF, 0x5E, 0xF0, 0x45, 0x61, 0x80, 0x75, 0x62, 0x66, 0xA, 0xFE, 0, 0,
};

u16 pc_mes_ofs[10] = {
    0, 0x12, 0x1C, 0x33, 0x3D, 0x53, 0x62, 0x76, 0x8B, 0,
};

/* The door lock terminal: Up_eve_rtn walks its screens as in Computer613; screens 4 and 5 take item 0x35,
   the card key, and screen 7 shows the doors' cuts (9, 2 and 12) for 120 frames each and comes back. */
void Computer200(void) {
    static s8 Id_card_work;
    static s8 Wait; // never used
    static u32 Kend = 0;
    static u32 Mend = 0;
    static u8 *pM1;
    static u8 *pM2;
    static u8 Key_type = 0;
    COM_WORK *pCom = pCom_work;
    s32 i;
    s32 Rtn_bak;
    s32 Cut_old;

    if (Wframe_in_out() == 0) {
        switch (Key_type) {
        case 0:
            if (Mend != 0 && (G.Key & KEY_OK)) {
                Kend = 1;
            }
            break;
        case 1:
            if (Mend != 0) {
                if (G.Padd1_trg & (PADD_B_CANCEL | PADD_START | PADD_A_Z | PADD_B_RUN)) {
                    Kend = 1;
                }
                if (G.Padd1_trg & (PADD_L | PADD_C_LEFT | PADD_C_DOWN | PADD_R)) {
                    Kend = 1;
                }
            }
            break;
        }
        if (Kend != 0) {
            pM2 = NULL;
            pM1 = NULL;
        }
        Rtn_bak = G.Up_eve_rtn;
        switch (Rtn_bak) {
        case 0:
            pCom_work = (COM_WORK *)G.pFree_work;
            pCom = pCom_work;
            G.pFree_work += sizeof(COM_WORK);
            Computer_init(G.Window_no >> 4, 1);
            Id_card_work = Search_item_id(ITEM_BLUE_CARD_KEY);
            if (Id_card_work < 0) {
                Id_card_work = Search_item_id(ITEM_BLUE_CARD_KEY);
            }
            Mend = 0;
            Kend = 0;
            G.Up_eve_rtn = 1;
            /* fallthrough */
        case 1:
            pM2 = &pc_mes_data[pc_mes_ofs[0]];
            Cprint(1, "DOOR LOCK SERVICE]------------------------------", &Mend);
            if (Mend & Kend) {
                G.Up_eve_rtn = 2;
            }
            break;
        case 2:
            if (Flg_ck(G.Common_flg, COMMON_FLG_HALL_SIDE_DOORS_UNLOCKED)) {
                pM1 = &pc_mes_data[pc_mes_ofs[1]];
                pM2 = &pc_mes_data[pc_mes_ofs[2]];
                Cprint(1, "Hall side doors:      |2RELEASED|0]", &Mend);
                if (Mend & Kend) {
                    G.Up_eve_rtn = 0xB;
                }
            } else {
                pM1 = &pc_mes_data[pc_mes_ofs[3]];
                pM2 = &pc_mes_data[pc_mes_ofs[4]];
                Cprint(1, "Hall side doors:      |2LOCKED|0]", &Mend);
                if (Mend & Kend) {
                    G.Up_eve_rtn = 3;
                }
            }
            break;
        case 3:
            pM1 = &pc_mes_data[pc_mes_ofs[5]];
            pM2 = &pc_mes_data[pc_mes_ofs[6]];
            Cprint(1, "]The doors can be unlocked]by a |2CARD KEY|0.]", &Mend);
            if (Mend & Kend) {
                if (Flg_ck(G.Common_flg, COMMON_FLG_HALL_SIDE_DOORS_UNLOCKED)) {
                    G.Up_eve_rtn = 0xB;
                } else {
                    G.Up_eve_rtn = 4;
                }
            }
            break;
        case 4:
            if (Search_item_id(ITEM_BLUE_CARD_KEY) >= 0) {
                Moji.Mess_item = 0x35;
                Mess_set(0, MESS_ATTR_PLACE_COMMON, 7, STOP_ALL);
            } else {
                G.Up_eve_rtn = 0xB;
            }
            G.Up_eve_rtn = 5;
            break;
        case 5:
            if (!(Moji.Mess_flg & MESS_ACTIVE)) {
                if (Search_item_id(ITEM_BLUE_CARD_KEY) >= 0) {
                    if (!(Moji.Mess_flg & MESS_CHOICE_SECOND)) {
                        Flg_on(G.Common_flg, COMMON_FLG_HALL_SIDE_DOORS_UNLOCKED);
                        i = Search_item_id(ITEM_BLUE_CARD_KEY);
                        G.Item_work[i].Id = 0;
                        G.Item_work[i].Num = 0;
                        G.Item_work[i].Size = 0;
                        Sort_item();
                        G.Up_eve_rtn = 6;
                    } else {
                        Cprint(0, "]", &Mend);
                        Console_clr();
                        G.Up_eve_rtn = 0xB;
                    }
                } else {
                    G.Up_eve_rtn = 0xB;
                    Cprint(0, "]", &Mend);
                }
            }
            break;
        case 6:
            pM2 = &pc_mes_data[pc_mes_ofs[7]];
            Cprint(1, "]Checking up ID CARD[025.[025.[025.[025.", &Mend);
            if (Mend != 0) {
                G.Up_eve_rtn = 7;
            }
            break;
        case 7:
            Cut_old = G.Cut_no;
            if (!(G.Status_flg & STATUS_SCENARIO_B) || !Flg_ck(G.Key_flg, KEY_FLG_DOOR_200_20A)) {
                set_camera_cut(9);
                for (i = 0; i < 0x3C; i++) {
                    Task_sleep(1);
                }
                Snd_se_stad(0x02120000, NULL);
                for (i = 0; i < 0x3C; i++) {
                    Task_sleep(1);
                }
            }
            set_camera_cut(2);
            for (i = 0; i < 0x3C; i++) {
                Task_sleep(1);
            }
            Snd_se_stad(0x02120000, NULL);
            for (i = 0; i < 0x3C; i++) {
                Task_sleep(1);
            }
            if (G.Status_flg & STATUS_SCENARIO_B) {
                set_camera_cut(0xC);
                for (i = 0; i < 0x3C; i++) {
                    Task_sleep(1);
                }
                Snd_se_stad(0x02120000, NULL);
                for (i = 0; i < 0x3C; i++) {
                    Task_sleep(1);
                }
            }
            set_camera_cut(Cut_old);
            G.Up_eve_rtn = 8;
            break;
        case 8:
            pM2 = &pc_mes_data[pc_mes_ofs[8]];
            Cprint(1, "]OK!]Hall side doors lock released.", &Mend);
            if (Mend & Kend) {
                G.Up_eve_rtn = 0xB;
            }
            break;
        case 9:
            pM2 = &pc_mes_data[pc_mes_ofs[9]];
            Cprint(1, "press any key]>", &Mend);
            Key_type = 1;
            if (Mend & Kend) {
                Console_clr();
                G.Up_eve_rtn = 0xB;
                Key_type = 0;
            }
            break;
        case 10:
            if (Keyboard_Input(0, 2) != 0) {
                Console_clr();
                G.Up_key_rtn = 2;
                G.Up_eve_rtn = 0xB;
            }
            break;
        case 11:
            Computer_exit(1);
            return;
        }
        if (pCom->Moji_code == 1) {
            pCom->Moji_code = 0;
            G.Up_eve_rtn = 0xB;
        }
    }
    if ((Kend & Mend) || Rtn_bak != G.Up_eve_rtn) {
        pM2 = NULL;
        Mend = 0;
        Kend = 0;
        pM1 = NULL;
    }
    Console_trans(1);
    Sprite_Trans(0x16C);
}

/* The registration terminal: Up_eve_rtn walks its screens, Cprint types each, and a key press (or
   Key_type's mode) moves on. */
void Computer613(void) {
    static s8 Id_card_work; // never used, as Wait
    static s8 Wait;
    static u32 Kend = 0;
    static u32 Mend = 0;
    static u8 M1;
    static u8 M2;
    static u8 Key_type = 0;
    COM_WORK *pCom = pCom_work;
    s32 Rtn_bak;

    if (Wframe_in_out() == 0) {
        switch (Key_type) {
        case 0:
            if (Mend != 0 && (G.Key & KEY_OK)) {
                Kend = 1;
            }
            break;
        case 1:
            if (Mend != 0) {
                if (G.Padd1_trg & (PADD_B_CANCEL | PADD_START | PADD_A_Z | PADD_B_RUN)) {
                    Kend = 1;
                }
                if (G.Padd1_trg & (PADD_L | PADD_C_LEFT | PADD_C_DOWN | PADD_R)) {
                    Kend = 1;
                }
            }
            break;
        }
        if (Kend != 0) {
            M2 = 0;
            M1 = 0;
        }
        Rtn_bak = G.Up_eve_rtn;
        switch (Rtn_bak) {
        case 0:
            pCom_work = (COM_WORK *)G.pFree_work;
            pCom = pCom_work;
            G.pFree_work += sizeof(COM_WORK);
            if (G.Status_flg & STATUS_PC_NAME_OK) {
                Computer_init(G.Window_no >> 4, 0);
                Cprint(0, "Register your fingerprint.]", &Mend);
            } else {
                Computer_init(G.Window_no >> 4, 1);
            }
            Mend = 0;
            Kend = 0;
            if (G.Status_flg & STATUS_PC_NAME_OK) {
                G.Up_eve_rtn = 8;
                break;
            }
            G.Up_eve_rtn = 1;
            /* fallthrough */
        case 1:
            Cprint(1, "UMBRELLA \"RODEM\" SYSTEM]                      Ver 5.0]", &Mend);
            if (Mend != 0) {
                G.Up_eve_rtn = 2;
            }
            break;
        case 2:
            M2 = 0xC;
            Cprint(1, "Culture Experiment Room Staff Registry.]]", &Mend);
            if (Mend & Kend) {
                G.Up_eve_rtn = 3;
            }
            break;
        case 3:
            M2 = 2;
            Cprint(1, "Accessing[020.[020.[020.[020.[020.]]", &Mend);
            if (Mend != 0) {
                G.Up_eve_rtn = 4;
            }
            break;
        case 4:
            M2 = 3;
            Cprint(1, "Enter your user name.]>", &Mend);
            if (Mend & Kend) {
                G.Up_eve_rtn = 5;
                G.Up_key_rtn = 1;
            }
            break;
        case 5:
            if (Keyboard_Input(8, 0) != 0) {
                G.Up_key_rtn = 2;
                if (strcmp(pCom->In_buf, "NEMESIS") == 0) {
                    G.Up_eve_rtn = 7;
                    Console_clr();
                } else {
                    G.Up_eve_rtn = 6;
                }
            }
            break;
        case 6:
            M2 = 4;
            Cprint(1, "|1This name is not in the]researcher data base.|0]", &Mend);
            if (Mend & Kend) {
                G.Up_eve_rtn = 4;
            }
            break;
        case 7:
            M2 = 6;
            Cprint(1, "Register your fingerprint.", &Mend);
            if (Mend & Kend) {
                G.Status_flg |= STATUS_PC_NAME_OK;
                Flg_on(G.Common_flg, COMMON_FLG_FINGERPRINT_REGISTERED);
                G.Up_eve_rtn = 0xC;
            }
            break;
        case 8:
            M2 = 8;
            Cprint(1, "Please wait[025.[025.[025.[025.[025.]", &Mend);
            if (Mend != 0) {
                G.Up_eve_rtn = 9;
            }
            break;
        case 9:
            M2 = 9;
            Cprint(1, "Registration complete.]]", &Mend);
            if (Mend & Kend) {
                G.Up_eve_rtn = 0xA;
            }
            break;
        case 10:
            M1 = 0xA;
            M2 = 0xB;
            Cprint(1, "Guest registration is valid]for 24 hours.]", &Mend);
            if (Mend & Kend) {
                G.Status_flg &= ~STATUS_PC_NAME_OK;
                Computer_exit(1);
                return;
            }
            break;
        case 11:
            Computer_exit(1);
            return;
        case 12:
            Computer_exit(0);
            return;
        }
        if (pCom->Moji_code == 1) {
            pCom->Moji_code = 0;
            G.Up_eve_rtn = 0xB;
        }
    }
    if ((Kend & Mend) || Rtn_bak != G.Up_eve_rtn) {
        M2 = 0;
        Mend = 0;
        Kend = 0;
        M1 = 0;
    }
    Console_trans(1);
    Sprite_Trans(0x16C);
}

/* Enters the text screen (Computer_exit's counterpart): loads its picture, sets up its sprites and turns to
   cut `Cut_no`; with Open_flg set, plays 0x2060000 and waits while Wframe_move opens the window. */
void Computer_init(u32 Cut_no, u32 Open_flg) {
    u32 i;
    COM_WORK *pCom = pCom_work;

    Main.vsync_wait = 0;
    tim_load((s32)(gWorkHeap + 0x3B800), &gPcScreenTim, 0x14D4, 1);
    Main.vsync_wait = 0;
    Console_clr();
    for (i = 0; i < 0x16C; i++) {
        Set_sp_work(&pCom->Sp_work[i], &Init_work_tbl[i]);
    }
    pCom->Kcursor_disp = 0x40;
    pCom->Kcursor_add = 4;
    pCom->Ky = 0;
    pCom->Kx = 0;
    pCom->Cursor_disp = 0;
    pCom->nMoji = 0;
    pCom->Key_timer = 0;
    pCom->Cut_no_old = G.Cut_no;
    set_camera_cut(Cut_no);
    Task_sleep(1);
    if (Open_flg != 0) {
        Snd_se_stad(0x02060000, NULL);
        G.Up_wnd_rtn = 0;
        while (Wframe_move(0xC, 0xA, 0xFC, 0x8B)) {
            Sprite_Trans(0x16C);
            Task_sleep(1);
        }
    }
}

/* Leaves the text screen for the cut kept in Cut_no_old: with Close_flg set, plays a sound, then waits while
   Wframe_move closes the window; gives its COM_WORK back to pFree_work and ends the task. */
void Computer_exit(u32 Close_flg) {
    COM_WORK *pCom = pCom_work;

    if (Close_flg) {
        Snd_se_stad(0x2070000, NULL);
        G.Up_wnd_rtn = 1;
        while (Wframe_move(0xC, 0xA, 0xFC, 0x8B)) {
            Task_sleep(1);
        }
    }
    G.Up_event_no = 0;
    G.Up_eve_rtn = 0;
    G.pFree_work -= sizeof(COM_WORK);
    set_camera_cut(pCom->Cut_no_old);
    Main.vsync_wait = 2;
    gStickAsDpadStack <<= 1; /* sic: the other screens shift their bit back out (>>= 1) */
    Task_signal(0);
    Main.vsync_wait = 2;
    Task_exit();
}
