#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gfx.h"
#include "main.h"
#include "model.h"
#include "mojidisp.h"
#include "monitor.h"
#include "player.h"
#include "sched.h"
#include "snd.h"
#include "status.h"
#include "tm_rt.h"

static s32 gMapSavedFrameHold;

void status_file_page_leave(void);
void St_menu0_select(void);
void St_menu0_item(void);
void St_menu0_map(void);
void St_menu1_map(void);
void map_hint_wait_close(void);

TexImageHeader gMapTex = { 0 };

TexImageHeader gFilePageTex = { 0 };

s32 gFilePagePad[2] = { 0 };

u16 gItemPictureFiles[] = {
    0x1550, 0x1551, 0x1552, 0x1553, 0x1554, 0x1555, 0x1556, 0x1557, 0x1558, 0x1559, 0x155A, 0x155B,
    0x155C, 0x155D, 0x155E, 0x155F, 0x1560, 0x1561, 0x1562, 0x1563, 0x1564, 0x1565, 0x1566, 0x1567,
    0x1568, 0x1569, 0x156A, 0x156B, 0x156C, 0x156D, 0x156E, 0x156F, 0x1570, 0x1571, 0x1572, 0x1573,
    0x1574, 0x1575, 0x1576, 0x1577, 0x1578, 0x1579, 0x157A, 0x157B, 0x157C, 0x157D, 0x157E, 0x157F,
    0x1580, 0x1581, 0x1582, 0x1583, 0x1584, 0x1585, 0x1586, 0x1587, 0x1588, 0x1589, 0x158A, 0x158B,
    0x158C, 0x158D, 0x158E, 0x158F, 0x1590, 0x1591, 0x1592, 0x1593, 0x1594, 0x1595, 0x1596, 0x1597,
    0x1598, 0x1599, 0x159A, 0x159B, 0x159C, 0x159D, 0x159E, 0x159F, 0x15A0, 0x15A1, 0x15A2, 0x15A3,
    0x15A4, 0x15A5, 0x15A6, 0x15A7, 0x15A8, 0x15A9, 0x15AA, 0x15AB, 0x15AC, 0x15AD, 0x15AE, 0x15AF,
    0x15B0, 0x15B1, 0x15B2, 0x15B3, 0, 0xCA60, 0, 0x4840, 0, 0x4840, 0, 0x4840,
    0, 0x4840, 0, 0x4840, 0, 0x4840, 0, 0xDA60, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840,
    0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xCA60, 0, 0x4840, 0, 0x4840,
    0, 0x4840, 0, 0x4840, 0, 0xCA60, 0, 0x4840, 0, 0x4840, 0, 0x4840,
    0, 0x4840, 0, 0x4840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0xC260, 0, 0x4040, 0, 0x4040, 0, 0xBA60, 0, 0x3840,
    0, 0x3840, 0, 0x3840, 0, 0xBA60, 0, 0x3840, 0, 0x3840, 0, 0x3840,
    0, 0xBA60, 0, 0x3840, 0, 0x3840, 0, 0x3840, 0, 0xCA60, 0, 0x4840,
    0, 0x4840, 0, 0x4840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0xBA60, 0, 0x3840, 0, 0x3840, 0, 0x5040, 0, 0xDA60,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xDA60,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0xD260, 0, 0x5040, 0, 0x5040,
    0, 0x5040, 0, 0x5040, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0xDA60, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840, 0, 0x5840,
    0, 0x5840, 0, 0x5840, 0, 0x5840,
};

TexImageHeader gItemPictureTex;
TexImageHeader gMapMarkerTex;
s32 gFileSavedEye[3];
s32 gFileSavedAt[5];

/* Opens the status screen: sets the last page of file 0x17 or 0x18 in File_data from the flags, fades, and
   draws until the fade ends. */
void St_init00(void) {
    STATUS *pSt = &St;

    St.Main_rtn = 1;
    pSt->Sub_rtn0 = 3;
    pSt->Mixed_id = 0;
    pSt->Mixed_pix_no = 0;
    if (!(G.Status_flg & STATUS_CLAIRE)) {
        if (G.Status_flg & STATUS_EASY) {
            File_data[0x17].Page_max = 2;
            if (Flg_ck(G.Common_flg, COMMON_FLG_LEON_CLAIRE_MET) != 0) {
                File_data[0x17].Page_max = 3;
            }
            if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_306) != 0) {
                File_data[0x17].Page_max = 5;
            }
            if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_302) != 0) {
                File_data[0x17].Page_max = 6;
            }
            if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_407) != 0) {
                File_data[0x17].Page_max = 8;
            }
            if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_501) != 0) {
                File_data[0x17].Page_max = 9;
            }
            if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_606) != 0) {
                File_data[0x17].Page_max = 0xB;
            }
            if (Flg_ck(G.Item_flg2, ITEM_FLG2_ROOM_615_KEY) != 0) {
                File_data[0x17].Page_max = 0xC;
            }
            if (Flg_ck(G.Scenario_flg, SCENARIO_FLG_LEON_G_VIRUS) != 0) {
                File_data[0x17].Page_max = 0xE;
            }
        }
    } else if (G.Status_flg & STATUS_EASY) {
        File_data[0x18].Page_max = 2;
        if (Flg_ck(G.Common_flg, COMMON_FLG_HELICOPTER_FIRE_OUT) != 0) {
            File_data[0x18].Page_max = 4;
        }
        if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_306) != 0) {
            File_data[0x18].Page_max = 6;
        }
        if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_407) != 0) {
            File_data[0x18].Page_max = 9;
        }
        if (Flg_ck(G.Item_flg2, ITEM_FLG2_ROOM_615_KEY) != 0) {
            File_data[0x18].Page_max = 0xA;
        }
        if (Flg_ck(G.Scenario_flg, SCENARIO_FLG_CLAIRE_VACCINE_FILE) != 0) {
            File_data[0x18].Page_max = 0xE;
        }
    }
    Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
    do {
        Task_sleep(1);
        prim_reset_state_cache();
        St_disp_message();
        St_disp_itemlist();
        St_disp_equip();
        St_disp_ECG(Check_pl_life());
        St_disp_face();
        St_disp_menu0();
        St_disp_name(0x10, 0xAF, 2, G.Item_work[pSt->Icursol_main].Id);
        St_disp_num();
        St_disp_cursol0(G.Item_work[pSt->Icursol_main].Size);
    } while (Fade_status(0) == 0);
    sched_hold_frame_ticks(1);
}

/* A frame of the main menu: draws every part of the screen, then runs the step of Sub_rtn0. */
void St_main00(void) {
    static void (*Status_menu0_proc_tbl[])(void) = {
        St_fade_out_set,
        St_fade_out_wait,
        St_menu0_select,
        St_menu0_item,
        St_menu0_map,
        St_menu0_file,
        status_file_page_leave,
    };

    prim_reset_state_cache();
    St_disp_message();
    St_disp_itemlist();
    St_disp_equip();
    St_disp_ECG(Check_pl_life());
    St_disp_face();
    St_disp_menu0();
    St_disp_num();
    Status_menu0_proc_tbl[St.Sub_rtn0]();
}

void status_file_page_leave(void) {
    tex_entries_free_range(gWorkHeap + 0x44800, gWorkHeap + 0x53E18, 0);
    St.Sub_rtn0 = 2;
}

/* The menu's top line: left and right move the cursor Mcursol0; a button takes the entry, the others leave. */
void St_menu0_select(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 c_old;

    c_old = pSt->Mcursol0;
    pSt->Exit_flg = 1;
    if (pG->System_flg & SYS_KEY_REPEAT) {
        if (pG->Padd1 & PADD_RIGHT) {
            if (pSt->Mcursol0 < 3) {
                pSt->Mcursol0++;
            }
        }
        if (pG->Padd1 & PADD_LEFT) {
            if (pSt->Mcursol0 != 0) {
                pSt->Mcursol0--;
            }
        }
        if (c_old != pSt->Mcursol0) {
            Snd_se_stad(0x04040000, NULL);
        }
    }
    if (pG->Key_trg & KEY_OK) {
        switch (pSt->Mcursol0) {
        case 0:
        case 1:
        case 2:
            pSt->Sub_rtn0 = 5 - pSt->Mcursol0;
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn5 = 0;
            pSt->Sub_rtn6 = 0;
            pSt->Icursol_main = 0;
            Snd_se_stad(0x04060000, NULL);
            break;
        case 3:
            pSt->Sub_rtn0 = 0;
            Snd_se_stad(0x04050000, NULL);
            break;
        }
    }
    if (pG->Key_trg & KEY_CANCEL) {
        Snd_se_stad(0x04050000, NULL);
        pSt->Sub_rtn0 = 0;
    }
    if ((G.Key_trg & KEY_STATUS) && St.Exit_flg == 1) {
        Snd_se_stad(0x04050000, NULL);
        St.Sub_rtn0 = 0;
    }
}

/* The item menu, by step Sub_rtn1: 0 moves the cursor Icursol_main over the slots, 1 moves Mcursol1 over the
   commands, 2 runs one (mix, inspect, use or equip), 3 and 4 slide the commands in and out. */
void St_menu0_item(void) {
    static u8 shot;
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 c_old;
    s32 tmp; /* the slot in step 0, the menu kind in step 2 */

    switch (pSt->Sub_rtn1) {
    case 0:
        pSt->Exit_flg = 1;
        c_old = pSt->Icursol_main;
        if (G.System_flg & SYS_KEY_REPEAT) {
            if (pG->Padd1 & PADD_RIGHT) {
                tmp = pSt->Icursol_main;
                if (tmp < pG->Max_item_num - 1) {
                    if (pG->Item_work[tmp].Size == 1) {
                        pSt->Icursol_main = tmp + 1;
                    }
                    pSt->Icursol_main++;
                }
            }
            if (pG->Padd1 & PADD_LEFT) {
                if (pSt->Icursol_main != 0 && pSt->Icursol_main != 0xA) {
                    if (pG->Item_work[pSt->Icursol_main].Size == 2) {
                        if (pSt->Icursol_main == 1) {
                            pSt->Icursol_main++;
                        } else {
                            pSt->Icursol_main--;
                        }
                    }
                    pSt->Icursol_main--;
                }
            }
            if (pG->Padd1 & PADD_DOWN) {
                if (pSt->Icursol_main < pG->Max_item_num - 2) {
                    pSt->Icursol_main += 2;
                } else if (pSt->Icursol_main == 0xA) {
                    pSt->Icursol_main = 1;
                }
            }
            if (pG->Padd1 & PADD_UP) {
                if (pSt->Icursol_main == 0xA) {
                    pSt->Sub_rtn0 = 2;
                    Snd_se_stad(0x04050000, NULL);
                    goto done;
                }
                if (pSt->Icursol_main >= 2) {
                    pSt->Icursol_main -= 2;
                } else {
                    pSt->Icursol_main = 0xA;
                }
            }
            if (c_old != pSt->Icursol_main) {
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if ((pG->Key_trg & KEY_OK) && pG->Item_work[pSt->Icursol_main].Id != ITEM_NONE) {
            shot = 0;
            if (pG->Item_work[pSt->Icursol_main].Id < 0x14) {
                if (pG->Item_work[pSt->Icursol_main].Id == ITEM_C_HAND_GUN) {
                    s32 set = Flg_ck(G.Common_flg, COMMON_FLG_SINGLE_SHOT) != 0;

                    St_init_disp_menu1((set << 1) | MENU1_WEAPON, 1);
                    shot = 1;
                } else {
                    St_init_disp_menu1(MENU1_WEAPON, 0);
                }
            } else {
                St_init_disp_menu1(0, 0);
            }
            Snd_se_stad(0x04060000, NULL);
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
            pSt->Menu1_pos_x += 0x41;
        } else if (pG->Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn0 = 2;
        } else if ((G.Key_trg & KEY_STATUS) && St.Exit_flg == 1) {
            Snd_se_stad(0x04050000, NULL);
            St.Sub_rtn0 = 0;
        }
done:
        St_disp_name(0x10, 0xAF, 2, pG->Item_work[pSt->Icursol_main].Id);
        break;
    case 1:
        pSt->Exit_flg = 1;
        if (G.System_flg & SYS_KEY_REPEAT) {
            if (shot != 0) {
                if (pG->Padd1 & PADD_DOWN) {
                    if (pSt->Mcursol1 == 0) {
                        pSt->Mcursol1 = 3;
                    } else {
                        pSt->Mcursol1--;
                    }
                }
                if (pG->Padd1 & PADD_UP) {
                    if (pSt->Mcursol1 == 3) {
                        pSt->Mcursol1 = 0;
                    } else {
                        pSt->Mcursol1++;
                    }
                }
            } else {
                if (pG->Padd1 & PADD_DOWN) {
                    if (pSt->Mcursol1 == 1) {
                        pSt->Mcursol1 = 3;
                    } else {
                        pSt->Mcursol1--;
                    }
                }
                if (pG->Padd1 & PADD_UP) {
                    if (pSt->Mcursol1 == 3) {
                        pSt->Mcursol1 = 1;
                    } else {
                        pSt->Mcursol1++;
                    }
                }
            }
            if (pG->Padd1 & (PADD_UP | PADD_DOWN)) {
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if (pG->Key_trg & KEY_OK) {
            pSt->Sub_rtn1 = 2;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn2 = pSt->Mcursol1;
            pSt->Icursol_sub = pSt->Icursol_main;
            Snd_se_stad(0x04060000, NULL);
        } else if (pG->Key_trg & KEY_CANCEL) {
            pSt->Sub_rtn1 = 4;
            pSt->Sub_rtn2 = 0;
            Snd_se_stad(0x04050000, NULL);
        }
        St_disp_menu1(shot);
        break;
    case 2:
        St_disp_menu1(shot);
        switch (pSt->Sub_rtn2) {
        case 0:
            if (Flg_ck(G.Common_flg, COMMON_FLG_SINGLE_SHOT) != 0) {
                Flg_off(G.Common_flg, COMMON_FLG_SINGLE_SHOT);
                tmp = 0;
            } else {
                Flg_on(G.Common_flg, COMMON_FLG_SINGLE_SHOT);
                tmp = MENU1_SINGLE_SHOT;
            }
            St_init_disp_menu1(tmp | MENU1_WEAPON, 1);
            pSt->Mcursol1 = 0;
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
            break;
        case 1:
            St_com_mix();
            break;
        case 2:
            St_com_inspect();
            break;
        case 3:
            St_com_use_equip();
            break;
        }
        break;
    case 3:
        if (pSt->Sub_rtn2++ >= 4) {
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Menu1_pos_x -= 0xD;
        St_disp_menu1(shot);
        break;
    case 4:
        if (pSt->Sub_rtn2++ >= 4) {
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Menu1_pos_x += 0xD;
        St_disp_menu1(shot);
        break;
    }
    St_disp_cursol0(pG->Item_work[pSt->Icursol_main].Size);
}

/* The grid cell of a slot: slots go two to a row of three cells. */
static inline u32 slot_cell(u32 slot) {
    return (slot >> 1) + slot;
}

/* Slot Icursol_main: a kind below 0x14 (a weapon) is equipped or put away; ITEM_F_AID_SPRAY and the herbs but
   ITEM_RED_HERB set Add_life and Recover_type, and step 4 adds Add_life to the health, up to the maximum. */
void St_com_use_equip(void) {
    STATUS *pSt = &St;
    Global *pG = &G;

    pSt->Exit_flg = 0;
    if (pG->Item_work[pSt->Icursol_main].Id < 0x14) {
        pSt->Sub_rtn1 = 4;
        pSt->Sub_rtn2 = 0;
        if (pSt->Equip_item_no == pSt->Icursol_main) {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_NONE;
        } else {
            pSt->Equip_item_no = pSt->Icursol_main;
            pSt->Equip_item_id = pG->Item_work[pSt->Icursol_main].Id;
        }
        return;
    }
    switch (pSt->Sub_rtn3) {
    case 0:
        if (pG->Item_work[pSt->Icursol_main].Id < 0x1E) {
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                5, 0);
            pSt->Sub_rtn3 = 1;
            break;
        }
        /* heal and cure are shared (their stores written in every case: 67 instructions differ) */
        switch (pG->Item_work[pSt->Icursol_main].Id) {
        case ITEM_F_AID_SPRAY:
            pG->Cure_cnt++;
            pSt->Add_life = pG->Player.Max_life;
        heal:
            pSt->Recover_type = 1;
            pSt->Sub_rtn3 = 4;
            break;
        case ITEM_GREEN_HERB:
            pSt->Add_life = pG->Player.Max_life >> 2;
            goto heal;
        case ITEM_BLUE_HERB:
            pSt->Add_life = 0;
            pG->Player.Poison_timer = 0;
            pSt->Recover_type = 2;
            pSt->Sub_rtn3 = 4;
            break;
        case ITEM_MIXED_HERB_GG:
            pSt->Add_life = pG->Player.Max_life >> 1;
            goto heal;
        case ITEM_MIXED_HERB_GR:
            pSt->Add_life = pG->Player.Max_life;
            goto heal;
        case ITEM_MIXED_HERB_GB:
            pSt->Add_life = pG->Player.Max_life >> 2;
            goto cure;
        case ITEM_MIXED_HERB_GGG:
            pSt->Add_life = pG->Player.Max_life;
            goto heal;
        case ITEM_MIXED_HERB_GGB:
            pSt->Add_life = pG->Player.Max_life >> 1;
            goto cure;
        case ITEM_MIXED_HERB_GRB:
            pSt->Add_life = pG->Player.Max_life;
        cure:
            pG->Player.Poison_timer = 0;
            pSt->Recover_type = 3;
            pSt->Sub_rtn3 = 4;
            break;
        default:
            if (Flg_ck(G.Use_flg, pG->Item_work[pSt->Icursol_main].Id) != 0) {
                pSt->Sub_rtn3 = 3;
            } else {
                Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL |
                    MESS_ATTR_HURRY, 7, 0);
                pSt->Sub_rtn3 = 1;
            }
            break;
        }
        break;
    case 1:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            pSt->Sub_rtn1 = 4;
            pSt->Sub_rtn2 = 0;
        }
        break;
    case 2:
        Set_iwork(pSt->Icursol_main, 0, 0, 0);
        Pix_clear(slot_cell(pSt->Icursol_main));
        pSt->Sub_rtn2 = 1;
        pSt->Sub_rtn3 = 2;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    case 3:
        pG->Use_id = pG->Item_work[pSt->Icursol_main].Id;
        pSt->Sub_rtn0 = 0;
        break;
    case 4:
        if (pSt->Recover_type == 0) {
            pSt->Sub_rtn3 = 2;
            pG->Player.Status_flg &= ~EM_ST_SPARED_ONCE;
            pG->Player.Life += pSt->Add_life;
            if (pG->Player.Life >= pG->Player.Max_life) {
                pG->Player.Life = pG->Player.Max_life;
            }
        }
        break;
    }
}

/* Combines slot Icursol_main with slot Icursol_sub, by step Sub_rtn3: 0 picks the second slot, 1 brings the
   two together, 2 closes the gap in the list, 3 says they do not go together, 4 makes item Mixed_id, 5 and 6
   join two amounts, 7 and 8 swap what the slots hold, 9 and 10 turn up to 6 rounds into item 0x19 or 0x1A,
   11 asks first. The game leaves tmp unset for kinds other than 0x24 and 0x25. */
void St_com_mix(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 id_m = pG->Item_work[pSt->Icursol_main].Id;
    u32 id_s = pG->Item_work[pSt->Icursol_sub].Id;
    u32 limit = pG->Item_work[pSt->Icursol_main].Num + pG->Item_work[pSt->Icursol_sub].Num; /* both counts */
    u32 c_old;
    s32 slot;
    s32 sort_no;
    s32 tmp;

    pSt->Exit_flg = 0;
    switch (pSt->Sub_rtn3) {
    case 0:
        c_old = pSt->Icursol_sub;
        if (G.System_flg & SYS_KEY_REPEAT) {
            if (pG->Padd1 & PADD_RIGHT) {
                slot = pSt->Icursol_sub;
                if (slot < pG->Max_item_num - 1) {
                    if (pG->Item_work[slot].Size == 1) {
                        pSt->Icursol_sub = slot + 1;
                    }
                    pSt->Icursol_sub++;
                }
            }
            if (pG->Padd1 & PADD_LEFT) {
                if (pSt->Icursol_sub != 0 && pSt->Icursol_sub != 0xA) {
                    if (pG->Item_work[pSt->Icursol_sub].Size == 2) {
                        if (pSt->Icursol_sub == 1) {
                            pSt->Icursol_sub++;
                        } else {
                            pSt->Icursol_sub--;
                        }
                    }
                    pSt->Icursol_sub--;
                }
            }
            if (pG->Padd1 & PADD_DOWN) {
                if (pSt->Icursol_sub < pG->Max_item_num - 2) {
                    pSt->Icursol_sub += 2;
                } else if (pSt->Icursol_sub == 0xA) {
                    pSt->Icursol_sub = 1;
                }
            }
            if (pG->Padd1 & PADD_UP) {
                if (pSt->Icursol_sub != 0xA) {
                    if (pSt->Icursol_sub >= 2) {
                        pSt->Icursol_sub -= 2;
                    } else {
                        pSt->Icursol_sub = 0xA;
                    }
                }
            }
            if (c_old != pSt->Icursol_sub) {
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if (pG->Key_trg & KEY_OK) {
            pSt->Sub_rtn3 = Check_item_mix();
            if (pSt->Sub_rtn3 != 0) {
                Snd_se_stad(0x04060000, NULL);
            } else {
                Snd_se_stad(0x04070000, NULL);
            }
        } else if (pG->Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = 0;
        }
        St_disp_cursol1(pG->Item_work[pSt->Icursol_sub].Size);
        St_disp_name(0x10, 0xAF, 2, pG->Item_work[pSt->Icursol_sub].Id);
        break;
    case 1:
        if (pSt->Sub_rtn4++ < 0xA) {
            pSt->X0 += pSt->Add_cp_x0;
            pSt->Y0 += pSt->Add_cp_y0;
            pSt->X1 += pSt->Add_cp_x1;
            pSt->Y1 += pSt->Add_cp_y1;
            St_disp_cursol1(pG->Item_work[pSt->Icursol_sub].Size);
            break;
        }
        if (pSt->Sub_rtn5 != 0) {
            pSt->Icursol_main = pSt->Icursol_sub;
        }
        pSt->Y1 = 0;
        pSt->X1 = 0;
        pSt->Y0 = 0;
        pSt->X0 = 0;
        pSt->Add_cp_y1 = 0;
        pSt->Add_cp_x1 = 0;
        pSt->Add_cp_y0 = 0;
        pSt->Add_cp_x0 = 0;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn3++;
        break;
    case 2:
        if (++pSt->Sub_rtn4 >= 4) {
            sort_no = Search_item(0);
            if (sort_no < 0 || sort_no >= 9) {
                goto done;
            }
            tmp = Search_item(1);
            if (sort_no >= pG->Max_item_num - tmp) {
                goto done;
            }
            Pix_move(((sort_no + 1) / 2) + (sort_no + 1), (sort_no / 2) + sort_no);
            pG->Item_work[sort_no].Id = pG->Item_work[sort_no + 1].Id;
            pG->Item_work[sort_no].Num = pG->Item_work[sort_no + 1].Num;
            pG->Item_work[sort_no].Size = pG->Item_work[sort_no + 1].Size;
            pSt->Sub_rtn4 = 0;
            if (pSt->Equip_item_no == sort_no + 1) {
                pSt->Equip_item_no = sort_no;
            }
            Pix_clear(((sort_no + 1) / 2) + (sort_no + 1));
            Set_iwork(sort_no + 1, 0, 0, 0);
        }
        if (pSt->Sub_rtn5 != 0) {
        done:
            pSt->Sub_rtn1 = 4;
            pSt->Sub_rtn5 = 0;
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn2 = 0;
        }
        break;
    case 3:
        if (++pSt->Sub_rtn4 == 1) {
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                2, 0);
        } else if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn1 = 0;
        }
        break;
    case 4:
        Cd_read(0x14D6, gWorkHeap + 0x44800, 0, "MIX ITP");
        Pix_trans(slot_cell(pSt->Icursol_main), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
        pG->Item_work[pSt->Icursol_main].Id = pSt->Mixed_id;
        pG->Item_work[pSt->Icursol_main].Num = Item_data_tbl[pSt->Mixed_id].Item_max;
        if (pSt->Icursol_main == pSt->Equip_item_no) {
            pSt->Equip_item_id = pSt->Mixed_id;
        }
        if (pSt->Icursol_sub == pSt->Equip_item_no) {
            pSt->Equip_item_no = pSt->Icursol_main;
            pSt->Equip_item_id = pSt->Mixed_id;
        }
        Set_iwork(pSt->Icursol_sub, 0, 0, 0);
        Pix_clear(slot_cell(pSt->Icursol_sub));
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(0);
        break;
    case 5:
        if (pG->Item_work[pSt->Icursol_main].Num == Item_data_tbl[id_m].Item_max
            && pG->Item_work[pSt->Icursol_main].Id < 0x14) {
            pSt->Sub_rtn3 = 3;
            pSt->Sub_rtn4 = 0;
            break;
        }
        if (pG->Item_work[pSt->Icursol_main].Id == ITEM_S_MACHINE_GUN && pG->Item_work[pSt->Icursol_main].Num == 0xFF) {
            pSt->Sub_rtn3 = 3;
            pSt->Sub_rtn4 = 0;
            break;
        }
        if (Item_data_tbl[id_m].Item_max >= limit) {
            Set_iwork_num(pSt->Icursol_main, limit);
            Set_iwork(pSt->Icursol_sub, 0, 0, 0);
            Pix_clear(slot_cell(pSt->Icursol_sub));
        } else {
            Set_iwork_num(pSt->Icursol_main, Item_data_tbl[id_m].Item_max);
            pG->Item_work[pSt->Icursol_sub].Num = limit - Item_data_tbl[id_m].Item_max;
        }
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(0);
        break;
    case 6:
        if (pG->Item_work[pSt->Icursol_sub].Num == Item_data_tbl[id_s].Item_max
            && pG->Item_work[pSt->Icursol_sub].Id < 0x14) {
            pSt->Sub_rtn3 = 3;
            pSt->Sub_rtn4 = 0;
            break;
        }
        if (pG->Item_work[pSt->Icursol_sub].Id == ITEM_S_MACHINE_GUN && pG->Item_work[pSt->Icursol_sub].Num == 0xFF) {
            pSt->Sub_rtn3 = 3;
            pSt->Sub_rtn4 = 0;
            break;
        }
        if (Item_data_tbl[id_s].Item_max >= limit) {
            Set_iwork_num(pSt->Icursol_sub, limit);
            Set_iwork(pSt->Icursol_main, 0, 0, 0);
            Pix_clear(slot_cell(pSt->Icursol_main));
        } else {
            Set_iwork_num(pSt->Icursol_sub, Item_data_tbl[id_s].Item_max);
            pG->Item_work[pSt->Icursol_main].Num = limit - Item_data_tbl[id_s].Item_max;
        }
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn5 = 1;
        Check_cursol_distance(1);
        break;
    case 7:
        Cd_read(0x14D6, gWorkHeap + 0x44800, 0, "MIX ITP");
        tmp = pG->Item_work[pSt->Icursol_main].Id;
        pG->Item_work[pSt->Icursol_main].Id =
            pG->Item_work[pSt->Icursol_sub].Id - (ITEM_G_ROUNDS - ITEM_G_LAUNCHER_GRENADE);
        if (pSt->Equip_item_no == pSt->Icursol_main) {
            pSt->Equip_item_id = pG->Item_work[pSt->Icursol_main].Id;
        }
        pG->Item_work[pSt->Icursol_sub].Id = tmp + (ITEM_G_ROUNDS - ITEM_G_LAUNCHER_GRENADE);
        tmp = pG->Item_work[pSt->Icursol_main].Num;
        pG->Item_work[pSt->Icursol_main].Num = pG->Item_work[pSt->Icursol_sub].Num;
        pG->Item_work[pSt->Icursol_sub].Num = tmp;
        if (pG->Item_work[pSt->Icursol_sub].Num != 0) {
            Pix_trans(slot_cell(pSt->Icursol_sub), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
        } else {
            Set_iwork(pSt->Icursol_sub, 0, 0, 0);
            Pix_clear(slot_cell(pSt->Icursol_sub));
        }
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(0);
        break;
    case 8:
        Cd_read(0x14D6, gWorkHeap + 0x44800, 0, "MIX ITP");
        Pix_trans(slot_cell(pSt->Icursol_main), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
        tmp = pG->Item_work[pSt->Icursol_sub].Id;
        pG->Item_work[pSt->Icursol_sub].Id =
            pG->Item_work[pSt->Icursol_main].Id - (ITEM_G_ROUNDS - ITEM_G_LAUNCHER_GRENADE);
        if (pSt->Equip_item_no == pSt->Icursol_sub) {
            pSt->Equip_item_id = pG->Item_work[pSt->Icursol_sub].Id;
        }
        pG->Item_work[pSt->Icursol_main].Id = tmp + (ITEM_G_ROUNDS - ITEM_G_LAUNCHER_GRENADE);
        tmp = pG->Item_work[pSt->Icursol_main].Num;
        pG->Item_work[pSt->Icursol_main].Num = pG->Item_work[pSt->Icursol_sub].Num;
        pG->Item_work[pSt->Icursol_sub].Num = tmp;
        if (pG->Item_work[pSt->Icursol_main].Num != 0) {
            Pix_trans(slot_cell(pSt->Icursol_main), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
        } else {
            Set_iwork(pSt->Icursol_main, 0, 0, 0);
            Pix_clear(slot_cell(pSt->Icursol_main));
        }
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        Check_cursol_distance(1);
        break;
    case 9:
        Cd_read(0x14D6, gWorkHeap + 0x44800, 0, "MIX ITP");
        if (pG->Item_work[pSt->Icursol_sub].Id == ITEM_CHEMICAL_FR_W09) {
            tmp = 0x19;
        }
        if (pG->Item_work[pSt->Icursol_sub].Id == ITEM_CHEMICAL_AC_W24) {
            tmp = 0x1A;
        }
        if (pG->Item_work[pSt->Icursol_main].Num < 7) {
            pG->Item_work[pSt->Icursol_main].Id = tmp;
            Pix_trans(slot_cell(pSt->Icursol_main), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
            Set_iwork(pSt->Icursol_sub, 0, 0, 0);
            Pix_clear(slot_cell(pSt->Icursol_sub));
        } else {
            pG->Item_work[pSt->Icursol_main].Num -= 6;
            pG->Item_work[pSt->Icursol_sub].Id = tmp;
            pG->Item_work[pSt->Icursol_sub].Num = 6;
            Pix_trans(slot_cell(pSt->Icursol_sub), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
        }
        Check_cursol_distance(0);
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    case 10:
        Cd_read(0x14D6, gWorkHeap + 0x44800, 0, "MIX ITP");
        if (pG->Item_work[pSt->Icursol_main].Id == ITEM_CHEMICAL_FR_W09) {
            tmp = 0x19;
        }
        if (pG->Item_work[pSt->Icursol_main].Id == ITEM_CHEMICAL_AC_W24) {
            tmp = 0x1A;
        }
        if (pG->Item_work[pSt->Icursol_sub].Num < 7) {
            pG->Item_work[pSt->Icursol_sub].Id = tmp;
            Pix_trans(slot_cell(pSt->Icursol_sub), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
            Set_iwork(pSt->Icursol_main, 0, 0, 0);
            Pix_clear(slot_cell(pSt->Icursol_main));
        } else {
            pG->Item_work[pSt->Icursol_sub].Num -= 6;
            pG->Item_work[pSt->Icursol_main].Id = tmp;
            pG->Item_work[pSt->Icursol_main].Num = 6;
            Pix_trans(slot_cell(pSt->Icursol_main), gWorkHeap + 0x44800 + pSt->Mixed_pix_no * 0x4B0);
        }
        Check_cursol_distance(0);
        pSt->Sub_rtn3 = 1;
        pSt->Sub_rtn5 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    case 11:
        if (pSt->Sub_rtn4 == 0) {
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                0xB, 0);
            pSt->Sub_rtn4++;
        } else if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            if (!(Moji.Mess_flg & MESS_CHOICE_SECOND)) {
                pSt->Sub_rtn3 = 4;
            } else {
                pSt->Sub_rtn5 = 0;
                pSt->Sub_rtn4 = 0;
                pSt->Sub_rtn3 = 0;
            }
        }
        St_disp_cursol1(pG->Item_work[pSt->Icursol_sub].Size);
        break;
    }
}

/* Examines slot Icursol_main, by step Sub_rtn3: 0 to 5 load the picture and slide it in, step 6 calls Mess_set with
   id + 0x10, step 7 waits for MESS_ACTIVE to clear, 8 to 12 slide it out. */
void St_com_inspect(void) {
    STATUS *pSt = &St;
    u32 id = G.Item_work[pSt->Icursol_main].Id;
    u32 mess_no = id + 0x10;

    pSt->Exit_flg = 0;
    switch (pSt->Sub_rtn3) {
    case 0:
        tim_load((gWorkHeap + 0x44800), &gItemPictureTex, gItemPictureFiles[id], 1);
        *(s16 *)&G.Ctpage = 0x817;
        Mapping_tim(gWorkHeap + 0x44800);
        St_init_disp_frame(0);
        St_init_disp_itp(0);
        pSt->Frame_pos_y = 0x102;
        pSt->Sub_rtn4 = 0;
        pSt->Sub_rtn3++;
    case 1:
        pSt->Message_pos_x -= 0xC;
    case 2:
        if (++pSt->Sub_rtn4 >= 5) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3++;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y += 8;
        pSt->Menu1_pos_x += 8;
        pSt->Sub_pos_x -= 6;
        break;
    case 3:
        if (++pSt->Sub_rtn4 >= 7) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3++;
        }
        pSt->Frame_pos_y -= 0xF;
        break;
    case 4:
        pSt->Frame_pos_y -= 0xF;
        pSt->Message_pos_x -= 0xC;
    case 5:
        if (++pSt->Sub_rtn4 >= 5) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3++;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y -= 8;
        break;
    case 6:
        if (++pSt->Sub_rtn4 >= 9) {
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                mess_no, 0);
            pSt->Sub_rtn3++;
        }
        break;
    case 7:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            Snd_se_stad(0x04050000, NULL);
            Flg_on(G.Item_c_flg, Item_data_tbl[id].Item_attribute);
            pSt->Sub_rtn3 = 8;
            pSt->Sub_rtn4 = 0;
        }
        break;
    case 8:
        pSt->Message_pos_x -= 0xC;
    case 9:
        if (++pSt->Sub_rtn4 >= 5) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3++;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y += 8;
        break;
    case 10:
        if (++pSt->Sub_rtn4 >= 7) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3++;
        }
        pSt->Frame_pos_y += 0xF;
        break;
    case 11:
        pSt->Frame_pos_y += 0xF;
        pSt->Message_pos_x -= 0xC;
    case 12:
        if (++pSt->Sub_rtn4 >= 5) {
            pSt->Sub_rtn4 = 0;
            pSt->Sub_rtn3++;
        }
        pSt->Message_pos_x += 6;
        pSt->Message_pos_y -= 8;
        pSt->Sub_pos_x += 6;
        break;
    case 13:
        pSt->Sub_rtn3 = 0;
        pSt->Sub_rtn2 = 0;
        pSt->Sub_rtn1 = 0;
        pSt->Sub_rtn4 = 0;
        break;
    }
    St_disp_itp(0);
    St_disp_frame(0);
}

/* The file menu, by Sub_rtn1. 0 loads the binder and tag models and enters, 1 and 2 slide the menu in and out, 3
   picks a binder (4 and 5 turn to it), 6 to 9 open and close it, 10 picks a file, 11 and 12 open and close its
   pages, 13 reads them (14 is past the last page, 15 to 18 turn a page). */

static inline s32 align8(s32 x) {
    return (x + 7) & ~7;
}

s32 gFileTagModelSelected = 0;

s32 gFileTagModel = 0;

void St_menu0_file(void) {
    static s32 gFilePageHeap;
    static s32 gFileBinderTexFiles[] = {
        1687, 1695, 1703, 1711,
    };
    static u8 add[] = {
        1, 2, 4, 6, 8, 0xA, 0x10, 0x20, 0x30, 0x40, 0x60, 0x70, 0, 7, 0xE, 0x11,
        0x15, 0x20, 0x2B, 0x36, 0x3E, 0x44, 0x4C, 0x4F, 0x53, 0x58, 0x5C, 0x61, 0x6B, 0x73, 0x7E, 0x85,
        0x88, 0x90, 0x97, 0x9D, 0xAE, 0, 0, 0,
    };
    STATUS *pSt = &St;
    Global *pG = &G;
    void *heap;
    u32 i;
    u32 j;
    MODEL_WORK *pOm;
    u32 old_file;
    u8 ok;
    u32 page_max;
    u8 next;

    pSt->Exit_flg = 0;
    switch (pSt->Sub_rtn1) {
    case 0:
        sched_hold_frame_ticks(0);
        tex_entries_free_range(gWorkHeap + 0x44800, gWorkHeap + 0x53E18, NULL);
        i = 4;
        gFilePageHeap = align8((s32) (gWorkHeap + 0x44800));
        heap = (void *) gFilePageHeap;
        gFilePageHeap = align8(gFilePageHeap + Cd_read(0x1F5E, heap, 0, "FILEM"));
        Mapping_tmd((ModelHeader *) heap);
        do {
            i--;
            pOm = &St.Fmodel[i * 10];
            pOm->block.prim_color = -1;
            pOm->block.model = (ModelHeader *) heap;
            pOm->Poly_rgb = 0x808080;
            pOm->Cdir.y = 0xC00;
            pOm->M.t.x = 0;
            pOm->Old_x = 0;
            pOm->M.t.y = 0;
            pOm->Old_y = 0;
            pOm->M.t.z = 0;
            pOm->Old_z = 0;
            pOm->Cdir.x = 0;
            pOm->Cdir.z = 0;
            pOm->pSuper = &gIdentityMatrix;
            pOm->M = gIdentityMatrix;
            gFilePageHeap = load_texture_grid(gFilePageHeap, &pOm->block.tex_files, &pOm->block.tex_handles,
                                              gFileBinderTexFiles[i],
                                              &pOm->block);
            j = (i == 3) ? 16 : 8;
            do {
                j--;
                pOm = &St.Fmodel[i * 10 + j + 1];
                pOm->block.prim_color = -1;
                pOm->Poly_rgb = 0x808080;
                pOm->M.t.x = 0;
                pOm->Old_x = 0;
                pOm->Cdir.x = 0;
                pOm->M.t.y = 0;
                pOm->Old_y = 0;
                pOm->Cdir.y = 0;
                pOm->M.t.z = 0;
                pOm->Old_z = 0;
                pOm->Cdir.z = 0;
                pOm->pSuper = &St.Fmodel[i * 10].M;
                pOm->M = gIdentityMatrix;
            } while (j != 0);
        } while (i != 0);
        gFileTagModelSelected = gFilePageHeap;
        gFilePageHeap = align8(gFilePageHeap + Cd_read(0x1F5A, (void *) gFilePageHeap, 0, "TAG"));
        Mapping_tmd((ModelHeader *) gFileTagModelSelected);
        ((ModelHeader *) gFileTagModelSelected)->parts->items->material->prim[0] = 0xB0;
        ((ModelHeader *) gFileTagModelSelected)->parts->items->material->prim[1] = 0xC8;
        ((ModelHeader *) gFileTagModelSelected)->parts->items->material->prim[2] = 0x78;
        ((ModelHeader *) gFileTagModelSelected)->parts->items->material->prim[3] = 0;
        gFileTagModel = gFilePageHeap;
        gFilePageHeap = align8(gFilePageHeap + Cd_read(0x1F5A, (void *) gFilePageHeap, 0, "TAG"));
        Mapping_tmd((ModelHeader *) gFileTagModel);
        ((ModelHeader *) gFileTagModel)->parts->items->material->prim[0] = 0;
        ((ModelHeader *) gFileTagModel)->parts->items->material->prim[1] = 0;
        ((ModelHeader *) gFileTagModel)->parts->items->material->prim[2] = 0;
        ((ModelHeader *) gFileTagModel)->parts->items->material->prim[3] = 0;
        St_init_disp_frame(1);
        St_init_disp_filesel(gFilePageHeap);
        pSt->F_sel_book = 0;
        pSt->Frame_pos_y = 0x11E;
        pSt->F_move_x = 0x400;
        pSt->F_sel_file = 0;
        pSt->Goffset_add = 0;
        if (pSt->F_sel_book != 3 && G.File_tag_bk[pSt->F_sel_book * 8] != 0xFF) {
            pSt->F_sel_file = 0;
        } else if (pSt->F_sel_book == 3 && G.file_list3_count != 0xFF) {
            pSt->F_sel_file = 0;
        } else {
            move_file_tag(0);
        }
        cam_get_eye_at(gFileSavedEye, gFileSavedAt);
        pSt->Sub_rtn1 = 1;
        pSt->Sub_rtn2 = 0;
    case 1:
        if (pSt->Sub_rtn2++ >= 12) {
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Message_pos_y += (pSt->Sub_rtn2 + 1) * 2;
        pSt->Frame_pos_y -= (pSt->Sub_rtn2 + 2) * 2;
        pSt->Sub_pos_x -= 6;
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 2:
        if (pSt->Sub_rtn2++ >= 12) {
            pSt->Sub_rtn0 = 6;
            pSt->Sub_rtn1 = 0;
        }
        pSt->Message_pos_y -= 14;
        pSt->Frame_pos_y += 13;
        pSt->Sub_pos_x += 6;
        St_disp_filesel();
        ST_Om_trans();
        if (pSt->Sub_rtn2 >= 13) {
            pSt->Sub_rtn2 = 0;
            Set_view(gFileSavedEye, gFileSavedAt);
        }
        break;
    case 3:
        sched_hold_frame_ticks(1);
        if (G.System_flg & SYS_KEY_REPEAT) {
            if (pG->Padd1 & PADD_LEFT) {
                pSt->Sub_rtn1 = 4;
                Snd_se_stad(0x040A0000, NULL);
            }
            if (pG->Padd1 & PADD_RIGHT) {
                pSt->Sub_rtn1 = 5;
                Snd_se_stad(0x040A0000, NULL);
            }
        }
        if ((pG->Key_trg & KEY_OK) && pSt->F_sel_book != 3 && G.File_tag_bk[pSt->F_sel_book * 8] != 0xFF) {
            pSt->F_page_no = 0;
            pSt->Sub_rtn1 = 6;
            Snd_se_stad(0x04060000, NULL);
        } else if ((pG->Key_trg & KEY_OK) && pSt->F_sel_book == 3 && G.file_list3_count != 0xFF) {
            pSt->F_page_no = 0;
            pSt->Sub_rtn1 = 6;
            Snd_se_stad(0x04060000, NULL);
        } else if (pG->Key_trg & KEY_CANCEL) {
            pSt->Sub_rtn1 = 2;
            Snd_se_stad(0x04050000, NULL);
        }
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 4:
    case 5:
        if (pSt->Sub_rtn2++ >= 10) {
            if (pSt->Sub_rtn1 == 4) {
                if (--pSt->F_sel_book < 0) {
                    pSt->F_sel_book = 3;
                }
            } else {
                if (++pSt->F_sel_book >= 4) {
                    pSt->F_sel_book = 0;
                }
            }
            if (pSt->F_sel_book != 3 && G.File_tag_bk[pSt->F_sel_book * 8] != 0xFF) {
                pSt->F_sel_file = 0;
            } else if (pSt->F_sel_book == 3 && G.file_list3_count != 0xFF) {
                pSt->F_sel_file = 0;
            } else {
                move_file_tag(0);
            }
            pSt->F_move_x = 0x400;
            pSt->F_move_y = 0;
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
            pSt->Sub_rtn3 = 0;
            if (pG->Padd1 & PADD_LEFT) {
                pSt->Sub_rtn1 = 4;
                Snd_se_stad(0x040A0000, NULL);
            }
            if (pG->Padd1 & PADD_RIGHT) {
                pSt->Sub_rtn1 = 5;
                Snd_se_stad(0x040A0000, NULL);
            }
        } else if (pSt->Sub_rtn1 == 4) {
            pSt->F_move_x -= pSt->Sub_rtn2 * 16;
        } else {
            pSt->F_move_x += pSt->Sub_rtn2 * 16;
        }
        St_disp_filesel();
        ST_Om_trans();
        break;
    case 6:
        if (pSt->Sub_rtn2++ >= 11) {
            pSt->Sub_rtn1 = 8;
            pSt->Sub_rtn2 = 0;
        } else {
            s32 step = pSt->Sub_rtn2 * 4 + 20;
            pSt->Goffset_add += step;
        }
        ST_Om_trans();
        break;
    case 7:
        if (pSt->Sub_rtn2++ >= 11) {
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
        } else {
            s32 step = pSt->Sub_rtn2 * 4 + 20;
            pSt->Goffset_add -= step;
        }
        ST_Om_trans();
        break;
    case 8:
    case 9:
        if (pSt->Sub_rtn2++ >= 11) {
            if (pSt->Sub_rtn1 == 8) {
                pSt->Sub_rtn1 = 10;
            } else {
                pSt->Sub_rtn1 = 7;
            }
            pSt->Sub_rtn2 = 0;
        }
        ST_Om_trans();
        break;
    case 10:
        old_file = pSt->F_sel_file;
        if (G.System_flg & SYS_KEY_REPEAT) {
            if (pG->Padd1 & PADD_UP) {
                move_file_tag(1);
            }
            if (pG->Padd1 & PADD_DOWN) {
                move_file_tag(0);
            }
            if (old_file != pSt->F_sel_file) {
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if ((pG->Key_trg & KEY_OK) && pSt->F_sel_book != 3
            && G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file] != 0xFF) {
            pSt->Sub_rtn1 = 11;
            pSt->F_page_no = 0;
            gIsExFileOpen = 0;
            file_load_text();
            St_init_disp_file((void *) gFilePageHeap);
            Snd_se_stad(0x04060000, NULL);
        } else if ((pG->Key_trg & KEY_OK) && pSt->F_sel_book == 3) {
            ok = 0;
            if (G.file_list3_count != 0xFF && pSt->F_sel_file < G.file_list3_count) {
                ok = 1;
                // FAKE: a dead store keeps this test a branch. Where ok = 1 is one instruction right before the end of
                // the test, jump.c makes one slt of the two (87 instructions differ). An inline that returns the 1, or
                // ok = j = 1, does the same as the store. With the test in an inline and one && condition 6 differ, all
                // of them from the slt.
                j = 0;
            }
            if (ok) {
                pSt->Sub_rtn1 = 11;
                pSt->F_page_no = 0;
                gIsExFileOpen = 1;
                file_load_text();
                St_init_disp_file((void *) gFilePageHeap);
                Snd_se_stad(0x04060000, NULL);
            } else if (pG->Key_trg & KEY_CANCEL) {
                pSt->Sub_rtn1 = 9;
                Snd_se_stad(0x04050000, NULL);
            }
        } else if (pG->Key_trg & KEY_CANCEL) {
            pSt->Sub_rtn1 = 9;
            Snd_se_stad(0x04050000, NULL);
        }
        if (pSt->F_sel_book != 3) {
            St_disp_name(0x10, 0xCB, 2, G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file] + 0x68);
        } else {
            u8 odd = pSt->F_sel_file % 2;
            u8 half = pSt->F_sel_file / 2;

            if (odd == 0) {
                St_disp_name(0x10, 0xCB, 2, (G.file_list3[half] >> 4) + 0x81);
            } else {
                St_disp_name(0x10, 0xCB, 2, (G.file_list3[half] & 0xF) + 0x81);
            }
        }
        ST_Om_trans();
        break;
    case 11:
        if (pSt->Sub_rtn2++ >= 14) {
            pSt->Sub_rtn1 = 16;
            pSt->Sub_rtn2 = 0;
            pSt->File_pos_x = 0x138;
            Snd_se_stad(0x04080000, NULL);
            Bg_set_mode(4, 1);
            break;
        }
        pSt->Frame_pos_y += 22;
        pSt->Status_pos_x -= 22;
        pSt->Menu0_pos_y -= 19;
        pSt->Itemlist_pos_x += 21;
        pSt->Message_pos_y += 21;
        ST_Om_trans();
        break;
    case 12:
    close_page:
        if (pSt->Sub_rtn2++ >= 13) {
            Bg_set_mode(4, 13);
            pSt->Sub_rtn1 = 10;
            pSt->Sub_rtn2 = 0;
            pSt->Frame_pos_y -= 22;
            pSt->Status_pos_x += 22;
            pSt->Menu0_pos_y += 19;
            pSt->Itemlist_pos_x -= 21;
            pSt->Message_pos_y -= 21;
            St_init_disp_filesel(gFilePageHeap);
        } else {
            pSt->Frame_pos_y -= 22;
            pSt->Status_pos_x += 22;
            pSt->Menu0_pos_y += 19;
            pSt->Itemlist_pos_x -= 21;
            pSt->Message_pos_y -= 21;
        }
        ST_Om_trans();
        break;
    case 13:
        if (St.F_sel_book != 3) {
            page_max = File_data[G.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file]].Page_max;
        } else {
            u8 odd = St.F_sel_file % 2;
            u8 half = St.F_sel_file / 2;

            if (odd == 0) {
                page_max = gExFileData[G.file_list3[half] >> 4].Page_max;
            } else {
                page_max = gExFileData[G.file_list3[half] & 0xF].Page_max;
            }
        }
        if (pSt->blink_sw0 != 0) {
            if (pSt->blink_timer0 < 10) {
                pSt->blink_sw0 = 0;
            }
            pSt->blink_timer0 -= 4;
        } else {
            if (pSt->blink_timer0 >= 51) {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 4;
        }
        if (pG->Key_trg & KEY_CANCEL) {
            pSt->Sub_rtn1 = 12;
            Snd_se_stad(0x04050000, NULL);
            goto close_page;
        }
        if ((G.System_flg & SYS_KEY_REPEAT) && (pG->Padd1 & (PADD_RIGHT | PADD_LEFT))) {
            if (pG->Padd1 & PADD_RIGHT) {
                if (pSt->F_page_no < page_max) {
                    pSt->F_page_no++;
                    next = 15;
                    goto turn_page;
                }
                pSt->Sub_rtn1 = 14;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((pG->Padd1 & PADD_LEFT) && pSt->F_page_no != 0) {
                pSt->F_page_no--;
                next = 17;
            turn_page:
                pSt->Sub_rtn1 = next;
                Snd_se_stad(0x04080000, NULL);
            }
        }
        St_disp_file2();
        break;
    case 14:
        if (pG->Key_trg & (KEY_OK | KEY_CANCEL)) {
            *(s16 *)&G.Ctpage = 0x917;
            Mapping_tim(gWorkHeap + 0x44800);
            pSt->Sub_rtn1 = 12;
            Snd_se_stad(0x04060000, NULL);
            goto close_page;
        }
        if ((G.System_flg & SYS_KEY_REPEAT) && (pG->Padd1 & PADD_LEFT)) {
            pSt->Sub_rtn1 = 13;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 4;
        }
        St_disp_file2();
        break;
    case 15:
    case 16:
        if (pSt->Sub_rtn2++ >= 11) {
            if (pSt->Sub_rtn1 == 15) {
                file_load_text();
                pSt->File_pos_x = 0x138;
                pSt->Sub_rtn1 = 16;
            } else {
                pSt->Sub_rtn1 = 13;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 4;
            St_disp_file2();
            break;
        }
        if (pSt->Sub_rtn1 == 15) {
            pSt->File_pos_x -= add[pSt->Sub_rtn2];
        } else {
            pSt->File_pos_x -= add[11 - pSt->Sub_rtn2];
        }
        St_disp_file2();
        break;
    case 17:
    case 18:
        if (pSt->Sub_rtn2++ >= 11) {
            if (pSt->Sub_rtn1 == 17) {
                file_load_text();
                pSt->File_pos_x = -0x106;
                pSt->Sub_rtn1 = 18;
            } else {
                pSt->Sub_rtn1 = 13;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 4;
            St_disp_file2();
            break;
        }
        if (pSt->Sub_rtn1 == 17) {
            pSt->File_pos_x += add[pSt->Sub_rtn2];
        } else {
            pSt->File_pos_x += add[11 - pSt->Sub_rtn2];
        }
        St_disp_file2();
        break;
    }
    St_disp_frame(1);
}

/* Calls Task_exit on every path; when F_sel_book is 3 it first tests F_sel_file's parity. */
void status_task_exit_unused(void) {
    STATUS *m = &St;

    if (m->F_sel_book == 3) {
        u8 odd = m->F_sel_file % 2;

        if (odd == 0) {
            Task_exit();
        } else {
            Task_exit();
        }
    } else {
        Task_exit();
    }
}

/* Moves the cursor F_sel_file to the next filled entry of binder F_sel_book, backward when type is set. (The two
   steps as do-while loops: 33 instructions differ.) */
void move_file_tag(u32 type) {
    STATUS *pSt = &St;
    u32 i = 8;
    u32 cnt = 0;
    u32 book_no = pSt->F_sel_book * 8;

    if (pSt->F_sel_book != 3) {
        do {
            i--;
            if (G.File_tag_bk[book_no + i] != 0xFF) {
                cnt++;
            }
        } while (i != 0);
        if (cnt == 0) {
            return;
        }
        if (type != 0) {
        back:
            if (--pSt->F_sel_file < 0) {
                pSt->F_sel_file = 7;
            }
            if (G.File_tag_bk[book_no + pSt->F_sel_file] == 0xFF) {
                goto back;
            }
            return;
        }
    forward:
        if (++pSt->F_sel_file >= 8) {
            pSt->F_sel_file = 0;
        }
        if (G.File_tag_bk[book_no + pSt->F_sel_file] == 0xFF) {
            goto forward;
        }
        return;
    }
    if (G.file_list3_count == 0xFF) {
        return;
    }
    if (type != 0) {
        if (--pSt->F_sel_file < 0) {
            pSt->F_sel_file = G.file_list3_count - 1;
        }
    } else {
        if (++pSt->F_sel_file > G.file_list3_count - 1) {
            pSt->F_sel_file = 0;
        }
    }
}

void St_init_disp_map(void);
void St_disp_map(void);

u8 map_up_floor[] = {
    0, 0, 3, 4, 0, 2, 0, 0, 7, 0, 0, 0, 0, 0, 0xD, 0xE,
    0xF, 0x10, 0, 0, 0, 0, 0, 0,
};

u8 map_down_floor[] = {
    0, 0, 5, 2, 3, 0, 0, 8, 0, 0, 0, 0, 0, 0xE, 0xF, 0x10,
    0x11, 0, 0, 0, 0, 0, 0, 0,
};

u16 maps_floc[] = {
    0x15C4, 0x15C5, 0x15C6, 0x15C7, 0x15C8, 0x15C9, 0x15CA, 0x15CB, 0x15CC, 0x15CD, 0x15CE, 0x15CF,
    0x15D0, 0x15D1, 0x15D2, 0x15D3, 0x15D4, 0x15D5, 0x15D6, 0x15D7,
};

/* Step 4 of the main menu, the map: loads it, slides the menu out, then shows it until cancel; up and down change
   the floor when the map there is known (Map_o_flg). */
void St_menu0_map(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    RECT rect;
    u32 old_map_no;
    u32 file_no;

    pSt->Exit_flg = 0;
    switch (pSt->Sub_rtn1) {
    case 0:
        gMapSavedFrameHold = gSchedHoldFrameTicks;
        sched_hold_frame_ticks(0);
        pSt->Map_no = Check_map_no(G.Stage_no, G.Room_no);
        file_no = maps_floc[Map_info[pSt->Map_no].image_idx];
        tim_load(align8((s32) (gWorkHeap + 0x44800)), &gMapTex, file_no, 1);
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        pSt->Sub_rtn1 = 1;
        pSt->Sub_rtn2 = 0;
        pSt->Map_offset_x = 0;
        pSt->Map_offset_y = 0;
        St_init_disp_map();
        break;
    case 1:
        if (pSt->Sub_rtn2++ >= 13) {
            pSt->Sub_rtn1 = 3;
            pSt->Sub_rtn2 = 0;
            Snd_se_stad(0x04090000, NULL);
        }
        pSt->Status_pos_x -= 0x16;
        pSt->Menu0_pos_y -= 0x13;
        pSt->Itemlist_pos_x += 0x15;
        pSt->Message_pos_y += 0x15;
        break;
    case 2:
        if (pSt->Sub_rtn2++ >= 13) {
            pSt->Sub_rtn0 = 2;
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->Status_pos_x += 0x16;
        pSt->Menu0_pos_y += 0x13;
        pSt->Itemlist_pos_x -= 0x15;
        pSt->Message_pos_y -= 0x15;
        break;
    case 3:
        old_map_no = pSt->Map_no;
        if (pSt->blink_sw0 != 0) {
            if (pSt->blink_timer0 < 10) {
                pSt->blink_sw0 = 0;
            }
            pSt->blink_timer0 -= 4;
        } else {
            if (pSt->blink_timer0 > 80) {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 4;
        }
        if ((G.System_flg & SYS_KEY_REPEAT) && pSt->Map_no >= 2) {
            if (pG->Padd1 & PADD_UP) {
                if (map_up_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_up_floor[pSt->Map_no]) != 0) {
                    pSt->Map_no = map_up_floor[pSt->Map_no];
                }
            }
            if (pG->Padd1 & PADD_DOWN) {
                if (map_down_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_down_floor[pSt->Map_no]) != 0) {
                    pSt->Map_no = map_down_floor[pSt->Map_no];
                }
            }
            if (old_map_no != pSt->Map_no) {
                pSt->Sub_rtn1 = 4;
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if (pG->Key_trg & KEY_CANCEL) {
            pSt->Sub_rtn1 = 2;
            Snd_se_stad(0x04050000, NULL);
            sched_hold_frame_ticks(gMapSavedFrameHold);
        }
        if (pSt->Sub_rtn1 == 3) {
            St_disp_map();
        }
        break;
    case 4:
        file_no = maps_floc[Map_info[pSt->Map_no].image_idx];
        tim_load(align8((s32) (gWorkHeap + 0x44800)), &gMapTex, file_no, 1);
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        St_init_disp_map();
        pSt->blink_timer0 = 4;
        pSt->blink_sw0 = 0;
        pSt->Sub_rtn1 = 3;
        break;
    }
    St_disp_wall();
}

/* 8-byte entries of a rodata table (map_init_marker_sprites). */
typedef struct MapMarker {
    /* 0x0 */ u8 hide_flag;
    /* 0x1 */ u8 map_no;
    /* 0x2 */ u8 flags;
    /* 0x3 */ u8 icon_set;
    /* 0x4 */ u16 x;
    /* 0x6 */ u16 y;
} MapMarker; /* size = 0x8 */

MapMarker gMapMarkers[] = {
    { 4, 2, 3, 1, 0xF4, 0x87 },
    { 0x13, 2, 2, 1, 0xF4, 0x5B },
    { 0xC, 2, 2, 0, 0xD3, 0x7A },
    { 0xD, 2, 1, 0, 0xC9, 0x52 },
    { 8, 2, 1, 0, 0x65, 0x6C },
    { 5, 2, 0, 0, 0x37, 0x8C },
    { 9, 3, MARKER_NOT_IN_B, 0, 0x40, 0x9F },
    { 0xE, 5, 2, 1, 0xF7, 0x89 },
    { 0xE, 5, 2, 1, 0xF9, 0x89 },
    { 0x16, 0xD, 1, 0, 0xB0, 0x7B },
    { 0x16, 0xD, 1, 0, 0xB0, 0x7D },
    { 0x18, 0x10, MARKER_LEON_B_ONLY | 2, 0, 0x94, 0x35 },
    { 0x15, 0x10, 0, 1, 0xCB, 0xAC },
    { 0x17, 0x11, 0, 0, 0x47, 0x3C },
};

void map_init_marker_sprites(void) {
    SPRT *rec;
    s32 i;
    s32 j;

    tim_load(align8((s32) (gWorkHeap + 0x4D000)), &gMapMarkerTex, 0x15C3, 1);
    rec = &status_sprites()[133];
    i = 14;
    do {
        i--;
        j = 2;
        do {
            prim_set_semitrans_sprt(rec, 0);
            prim_set_rgb_sprt(rec, 0x80, 0x80, 0x80);
            if (gMapMarkers[i].icon_set != 0) {
                prim_set_uv_sprt(rec, (gMapMarkers[i].flags & MARKER_ICON_MASK) * 8, 0);
            } else {
                prim_set_uv_sprt(rec, ((gMapMarkers[i].flags & MARKER_ICON_MASK) * 8) | 0x20, 0);
            }
            j--;
            prim_set_xy0(rec, gMapMarkers[i].x, gMapMarkers[i].y);
            prim_set_wh_sprt(rec, 8, 8);
            rec->tex = &gMapMarkerTex;
            rec->clut = 0;
            rec->col.c.code = 0;
            rec++;
        } while (j != 0);
    } while (i != 0);
}

/* Draws the markers of map Map_no whose hide_flag is not set, bright or dim as the cursor blinks. */
void map_draw_markers(void) {
    SPRT *rec;
    s32 i;

    prim_reset_state_cache();
    rec = &status_sprites()[133];
    i = 14;
    do {
        i--;
        if (St.blink_sw0 != 0) {
            prim_set_rgb_sprt(rec, 0x80, 0x80, 0x80);
        } else {
            prim_set_rgb_sprt(rec, 0x50, 0x50, 0x50);
        }
        if (Flg_ck(&G.Map_i_flg, St.Map_no) != 0 && gMapMarkers[i].map_no == St.Map_no) {
            if (Flg_ck(G.Key_flg, gMapMarkers[i].hide_flag) == 0) {
                if (!(G.Status_flg & STATUS_SCENARIO_B)) {
                    if (!(gMapMarkers[i].flags & MARKER_LEON_B_ONLY)) {
                        G.pOt2 = prim_draw_sprt(G.pOt2, rec, 0, 0);
                    }
                } else if (!((G.Status_flg & STATUS_CLAIRE) && (gMapMarkers[i].flags & MARKER_LEON_B_ONLY)) &&
                    !(gMapMarkers[i].flags & MARKER_NOT_IN_B)) {
                    G.pOt2 = prim_draw_sprt(G.pOt2, rec, 0, 0);
                }
            }
        }
        rec += 2;
    } while (i != 0);
}

/* Fills the records at gWorkHeap + 0x40800, two per row of each list, then map_init_marker_sprites. */
void St_init_disp_map(void) {
    static u8 Map_char_tbl[][4] = {
        { 0, 0, 0x60, 0x20 },
        { 0x60, 0, 0x20, 0x30 },
    };
    u32 no = St.Map_no;
    SPRT *sp = (SPRT *)(gWorkHeap + 0x40800);
    MAP_DATA *pMap_data;
    u32 i;
    u32 j;

    j = 2;
    do {
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, 0, 0);
        prim_set_wh_sprt(sp, 0xC, 0xC);
        sp->tex = &gStatusCommonTex;
        sp->clut = 0x20;
        sp++;
        j--;
    } while (j != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            prim_set_semitrans_sprt(sp, 1);
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            prim_set_uv_sprt(sp, i * 0xE, 0xC);
            prim_set_wh_sprt(sp, 0xE, 0xC);
            sp->tex = &gStatusCommonTex;
            sp->clut = 0x40;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            prim_set_semitrans_sprt(sp, 1);
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            prim_set_uv_sprt(sp, Map_char_tbl[i][0], Map_char_tbl[i][1]);
            prim_set_wh_sprt(sp, Map_char_tbl[i][2], Map_char_tbl[i][3]);
            sp->tex = &gMapTex;
            sp->clut = 0;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    i = Map_info[no].count;
    pMap_data = Map_info[no].rooms;
    do {
        i--;
        j = 2;
        do {
            prim_set_semitrans_sprt(sp, 1);
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            prim_set_uv_sprt(sp, pMap_data[i].U, pMap_data[i].V);
            prim_set_wh_sprt(sp, pMap_data[i].W, pMap_data[i].H);
            sp->tex = &gMapTex;
            sp->clut = 0x20;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    map_init_marker_sprites();
}

u32 Check_room_no(u32 map_no, u32 room);

/* Draws map Map_no at Map_offset_x, Map_offset_y: the arrows to the floors above and below, the rooms with
   their palette (clut) by the flags, and the player's arrow when it is the current map. (No labels, each arm
   with its own draw: 177 instructions differ.) */
void St_disp_map(void) {
    STATUS *pSt;
    SPRT *sp;
    MAP_DATA *pMap_data;
    u32 now_room;
    u32 now_map;
    u32 col;
    u32 i;
    u8 bits;

    prim_reset_state_cache();
    sp = (SPRT *)(gWorkHeap + 0x40800);
    i = 2;
    col = 0x40;
    pSt = &St;
    now_map = Check_map_no(G.Stage_no, G.Room_no);
    sp += 2;
    now_room = Check_room_no(pSt->Map_no, G.Room_no);
    pMap_data = Map_info[pSt->Map_no].rooms;
    if (pSt->Map_no >= 2) {
        do {
            i--;
            prim_set_xy0(sp, 0x98, i * 0xC2 + 0x14);
            if (pSt->blink_sw0) {
                prim_set_rgb_sprt(sp, 0x40, 0x40, 0x40);
            } else {
                prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            }
            if (i != 0) {
                if (map_down_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_down_floor[pSt->Map_no]) != 0) {
                    G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
                }
            } else {
                if (map_up_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_up_floor[pSt->Map_no]) != 0) {
                    G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
                }
            }
            sp += 2;
        } while (i != 0);
    } else {
        sp += 4;
    }
    i = 2;
    do {
        i--;
        prim_set_xy0(sp, i * 0xF0 + 0xA, i * 5 + 0x10);
        G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
        sp += 2;
    } while (i != 0);
    i = Map_info[pSt->Map_no].count;
    do {
        i--;
        prim_set_xy0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
        if (pSt->Map_no == 2 && i == 0xE) {
            if (G.Room_no == i) {
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_ON_MIRROR_SIDE) != 0) {
                    if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_WINDOW_SIDE_SEEN) != 0) {
                        prim_set_uv_sprt(sp, pMap_data[14].U, 0x50);
                        col = 0x120;
                    } else {
                        prim_set_uv_sprt(sp, pMap_data[14].U, 0x98);
                        col = 0xA0;
                    }
                }
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_ON_WINDOW_SIDE) != 0) {
                    if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_MIRROR_SIDE_SEEN) != 0) {
                        prim_set_uv_sprt(sp, pMap_data[i].U, 0x98);
                        col = 0x120;
                    } else {
                        prim_set_uv_sprt(sp, pMap_data[i].U, 0x50);
                        col = 0xA0;
                    }
                }
                goto place;
            } else if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_20E) == 0) {
                if (Flg_ck(&G.Map_i_flg, Map_info[pSt->Map_no].reveal_flag) == 0) {
                    goto next;
                }
            }
            if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_MIRROR_SIDE_SEEN) != 0) {
                prim_set_uv_sprt(sp, pMap_data[14].U, 0x98);
                col = 0x80;
                Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_WINDOW_SIDE_SEEN);
            } else {
                prim_set_uv_sprt(sp, pMap_data[14].U, 0x50);
                col = 0x20;
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_WINDOW_SIDE_SEEN) != 0) {
                    col = 0x80;
                }
            }
            sp->clut = col;
            G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
            goto next;
        }
        if (Flg_ck(G.Map_c_flg, pMap_data[i].Change_flag) != 0) {
            col = 0x120;
        } else {
            col = 0x80;
        }
        if (pSt->Map_no == now_map && i == now_room) {
            col += 0x20;
        }
        if (Flg_ck(&G.Map_i_flg, Map_info[pSt->Map_no].reveal_flag) != 0) {
            if (Flg_ck(G.Map_flg, pMap_data[i].Map_flg) == 0) {
                bits = (G.Player.Id & PL_ID_CLAIRE) ? pMap_data[i].Pl1_flg : pMap_data[i].Pl0_flg;
                if (((bits & MAP_PL_HIDDEN_A) && !(G.Status_flg & STATUS_SCENARIO_B)) || ((bits & MAP_PL_HIDDEN_B) &&
                    (G.Status_flg & STATUS_SCENARIO_B))) {
                    goto next;
                }
                if (Flg_ck(G.Map_c_flg, pMap_data[i].Change_flag) != 0) {
                    col = 0xC0;
                } else {
                    col = 0x20;
                }
                sp->clut = col;
                G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
                goto next;
            }
        } else if (Flg_ck(G.Map_flg, pMap_data[i].Map_flg) == 0) {
            goto next;
        }
    place:
        sp->clut = col;
        G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
    next:
        sp += 2;
    } while (i != 0);
    sp = (SPRT *)(gWorkHeap + 0x40800);
    now_room = Check_room_no(pSt->Map_no, G.Room_no);
    pMap_data = Map_info[pSt->Map_no].rooms;
    if (pSt->Map_no == now_map) {
        pSt->Map_pos_x = (G.Player.M.t.x + 0x6D60) / 450;
        pSt->Map_pos_y = -((G.Player.M.t.z + 0x6D60) / 450);
        pSt->Map_pos_x += pSt->Map_offset_x;
        pSt->Map_pos_y += pSt->Map_offset_y;
        i = ((G.Player.Cdir.y + 0x100) >> 9) & 7;
        prim_set_uv_sprt(sp, i * 12, 0);
        i = pSt->blink_timer0 + 0x28;
        prim_set_rgb_sprt(sp, i & 0xFF, i & 0xFF, i & 0xFF);
        prim_set_xy0(sp, St.Map_pos_x + pMap_data[now_room].B_pos_x, St.Map_pos_y + pMap_data[now_room].B_pos_y);
        G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
    }
    if (!(G.Status_flg & STATUS_4TH_SURVIVOR)) {
        map_draw_markers();
    }
}

/* The entry of Map_info that shows a stage's room; the callers give it to Flg_on or Map_no. */
s32 Check_map_no(u32 stage, u32 room) {
    u32 v = G.Player.nFloor;

    switch (stage) {
    case 0:
        if (room == 0x11 || room == 0x17 || (room == 0x12 && v == 3)) {
            return 4;
        }
        if (room < 4) {
            return 0;
        }
        if (room < 8) {
            return 1;
        }
        if (room < 0x16) {
            return 3;
        }
        if (room != 0x16) {
            return 0;
        }
        if (v == 4) {
            return 3;
        }
        return 2;
    case 1:
        if (room == 0x1B) {
            return 3;
        }
        if (room >= 0x11) {
            return 5;
        }
        return 2;
    case 2:
        if (room < 2 || room == 8) {
            return 5;
        }
        return 6;
    case 3:
        if (room == 0 && v >= 4) {
            return 7;
        }
        if (room == 1 && v >= 4) {
            return 7;
        }
        if (room == 3 && v >= 4) {
            return 7;
        }
        if (room == 0xB || room == 2 || room == 9) {
            return 7;
        }
        return 8;
    case 4:
        if (room < 3 || room == 8) {
            return 9;
        }
        if ((G.Status_flg & STATUS_SCENARIO_B) && room == 3) {
            if (Flg_ck(G.Common_flg, COMMON_FLG_TURN_TABLE_RAISED) != 0) {
                return 0xA;
            }
            return 0xB;
        }
        if (room == 5) {
            if (G.Status_flg & STATUS_SCENARIO_B) {
                if (Flg_ck(G.Common_flg, COMMON_FLG_TURN_TABLE_STOPPED) != 0) {
                    return 0xD;
                }
            } else if (Flg_ck(G.Common_flg, COMMON_FLG_TURN_TABLE_STOPPED) != 0) {
                return 0x10;
            }
            if (Flg_ck(G.Common_flg, COMMON_FLG_TURN_TABLE_STARTED) != 0) {
                return 0xC;
            }
        }
        if (room < 6) {
            return 0xA;
        }
        if (room == 9) {
            return 0xC;
        }
        return 0xB;
    case 5:
        if (room == 1) {
            if (G.Room_no_old == 0x602) {
                return 0xD;
            }
            return 0x10;
        }
        if (room == 3 && v < 3) {
            return 0xE;
        }
        if (room == 0xE && bk_cut == 1) {
            return 0x11;
        }
        if (room < 5) {
            return 0xD;
        }
        if (room == 5) {
            return 0xF;
        }
        if (room < 0x12) {
            return 0x10;
        }
        return 0x11;
    case 6:
        if (Flg_ck(G.Common_flg, COMMON_FLG_TRAIN_RUNNING) != 0) {
            return 0x13;
        }
        return 0x12;
    default:
        return 0;
    }
}

/* Returns a room's place in the list of map map_no (Map_info), where the rooms are not numbered as in the stage. */
u32 Check_room_no(u32 map_no, u32 room) {
    switch (map_no) {
    case 0:
        if (room >= 0x18) {
            return room - 0x14;
        }
        return room;
    case 13:
    case 18:
        return room;
    case 2:
        if (room == 0x16) {
            return 0x11;
        }
        return room;
    case 3:
        if (room == 0x1B) {
            return 0xE;
        }
        if (room >= 0x12) {
            room -= 1;
        }
        return room - 8;
    case 4:
        if (room == 0x17) {
            room = 0x10;
        }
        return room - 0x10;
    case 5:
        if (room == 8) {
            return 2;
        }
        if (room >= 0x19) {
            return room - 0x10;
        }
        if (room >= 0x11) {
            return room - 0xE;
        }
        return room;
    case 6:
        if (room >= 9) {
            return room - 3;
        }
        return room - 2;
    case 10:
        return room - 3;
    case 7:
        if (room == 9) {
            return 4;
        }
        if (room == 0xB) {
            return 5;
        }
        return room;
    case 8:
        if (room < 2) {
            return room;
        }
        if (room < 6) {
            return room - 1;
        }
        if (room < 9) {
            return room - 2;
        }
        if (room < 0xB) {
            return room - 3;
        }
        if (room < 0x11) {
            return room - 4;
        }
        return room;
    case 1:
        return room - 4;
    case 9:
        if (room == 8) {
            return 3;
        }
        return room;
    case 11:
        if (room == 3) {
            return 0;
        }
        return room - 5;
    case 14:
    case 15:
        return 0;
    case 12:
        return room != 9;
    case 16:
        if (room == 5) {
            return 0xC;
        }
        if (room == 1) {
            return 0xB;
        }
        if (room == 0x11) {
            return 2;
        }
        return room - 6;
    case 17:
        if (room == 0xE) {
            return 6;
        }
        return room - 0x12;
    case 19:
        return room != 3;
    default:
        return 0;
    }
}

/* Step 2 of the map screen: blinks the current room and changes the floor with up and down when the map there is
   known (Map_o_flg); cancel, or KEY_STATUS, leaves. */
void St_menu1_map(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    RECT rect;
    u32 old_map_no;
    u32 file_no;

    switch (pSt->Sub_rtn1) {
    case 0:
        old_map_no = pSt->Map_no;
        if (pSt->blink_sw0 != 0) {
            if (pSt->blink_timer0 < 10) {
                pSt->blink_sw0 = 0;
            }
            pSt->blink_timer0 -= 4;
        } else {
            if (pSt->blink_timer0 > 80) {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 4;
        }
        if ((G.System_flg & SYS_KEY_REPEAT) && pSt->Map_no >= 2) {
            if (pG->Padd1 & PADD_UP) {
                if (map_up_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_up_floor[pSt->Map_no]) != 0) {
                    pSt->Map_no = map_up_floor[pSt->Map_no];
                }
            }
            if (pG->Padd1 & PADD_DOWN) {
                if (map_down_floor[pSt->Map_no] >= 2 && Flg_ck(&G.Map_o_flg, map_down_floor[pSt->Map_no]) != 0) {
                    pSt->Map_no = map_down_floor[pSt->Map_no];
                }
            }
            if (old_map_no != pSt->Map_no) {
                pSt->Sub_rtn1 = 1;
                Snd_se_stad(0x04040000, NULL);
                break;
            }
        }
        if ((G.Key_trg & KEY_STATUS) || (pG->Key_trg & (KEY_CANCEL | KEY_STATUS))) {
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn0 = 0;
        }
        break;
    case 1:
        file_no = maps_floc[Map_info[pSt->Map_no].image_idx];
        tim_load(align8((s32) (gWorkHeap + 0x44800)), &gMapTex, file_no, 1);
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        St_init_disp_map();
        pSt->blink_sw0 = 0;
        pSt->blink_timer0 = 4;
        pSt->Sub_rtn1 = 0;
        break;
    }
}

/* Opens the map screen for St_type 3, straight from the game: loads the current room's map and fades in. */
void St_init03(void) {
    STATUS *pSt = &St;
    RECT rect;
    u32 file_no;

    pSt->Main_rtn = 1;
    pSt->Sub_rtn0 = 2;
    pSt->Map_no = Check_map_no(G.Stage_no, G.Room_no);
    file_no = maps_floc[Map_info[pSt->Map_no].image_idx];
    tim_load(align8((s32) (gWorkHeap + 0x44800)), &gMapTex, file_no, 1);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    pSt->Map_offset_x = 0;
    pSt->Map_offset_y = 0;
    St_init_disp_map();
    Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
    do {
        Task_sleep(1);
        St_disp_wall();
        St_disp_map();
    } while (Fade_status(0) == 0);
    Snd_se_stad(0x04090000, NULL);
}

/* A frame of the map screen (St_type 3): its step, then the wall and, unless another floor is loading, the map. */
void St_main03(void) {
    static void (*Status_direct_map_proc_tbl[])(void) = {
        St_fade_out_set,
        St_fade_out_wait,
        St_menu1_map,
    };

    Status_direct_map_proc_tbl[St.Sub_rtn0]();
    St_disp_wall();
    if (St.Sub_rtn1 == 0) {
        St_disp_map();
    }
}

/* St_disp_map's twin, for the map a hint shows. */
void map_hint_draw(void) {
    static u8 gMapHintRooms[] = {
        0x16, 0xA, 0x1A, 7, 8, 0, 0, 0,
    };
    STATUS *pSt;
    SPRT *sp;
    MAP_DATA *pMap_data;
    u32 now_room;
    s32 col;
    u32 i;
    u8 bits;

    sp = (SPRT *)(gWorkHeap + 0x40800);
    col = 0x40;
    pSt = &St;
    if (pSt->blink_sw0 != 0) {
        if (pSt->blink_timer0 < 10) {
            Snd_se_stad(0x022B0000, NULL);
            pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 4;
    } else {
        if (pSt->blink_timer0 > 80) {
            pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 4;
    }
    sp += 6;
    i = 2;
    now_room = Check_room_no(pSt->Map_no, gMapHintRooms[pSt->map_hint]);
    pMap_data = Map_info[pSt->Map_no].rooms;
    do {
        i--;
        prim_set_xy0(sp, i * 0xF0 + 0xA, i * 5 + 0x10);
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp += 2;
    } while (i != 0);
    i = Map_info[pSt->Map_no].count;
    do {
        i--;
        prim_set_xy0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
        if (pSt->Map_no == 2 && i == 0xE) {
            if (G.Room_no == i) {
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_ON_MIRROR_SIDE) != 0) {
                    if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_WINDOW_SIDE_SEEN) != 0) {
                        prim_set_uv_sprt(sp, pMap_data[14].U, 0x50);
                        col = 0x120;
                    } else {
                        prim_set_uv_sprt(sp, pMap_data[14].U, 0x98);
                        col = 0x1A0;
                    }
                }
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_ON_WINDOW_SIDE) != 0) {
                    if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_MIRROR_SIDE_SEEN) != 0) {
                        prim_set_uv_sprt(sp, pMap_data[i].U, 0x98);
                        col = 0x120;
                    } else {
                        prim_set_uv_sprt(sp, pMap_data[i].U, 0x50);
                        col = 0x1A0;
                    }
                }
                goto place;
            }
            if (Flg_ck(G.Map_flg, MAP_FLG_ROOM_20E) == 0) {
                goto next;
            } else if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_MIRROR_SIDE_SEEN) != 0) {
                prim_set_uv_sprt(sp, pMap_data[14].U, 0x98);
                col = 0x180;
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_WINDOW_SIDE_SEEN) != 0) {
                    col = 0x80;
                }
            } else {
                prim_set_uv_sprt(sp, pMap_data[14].U, 0x50);
                col = 0x20;
                if (Flg_ck(G.Map_c_flg, MAP_C_FLG_20E_WINDOW_SIDE_SEEN) != 0) {
                    col = 0x180;
                }
            }
            goto place;
        }
        if (Flg_ck(G.Map_c_flg, pMap_data[i].Change_flag) != 0) {
            col = 0x120;
        } else {
            col = 0x80;
        }
        if (i == now_room) {
            if (pSt->blink_sw0 != 0) {
                if (Flg_ck(G.Map_c_flg, pMap_data[i].Change_flag) != 0) {
                    col = 0xC0;
                } else {
                    col = 0x20;
                }
            } else {
                col += 0x20;
            }
            sp->clut = col;
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
            goto next;
        }
        if (Flg_ck(&G.Map_i_flg, Map_info[pSt->Map_no].reveal_flag) != 0) {
            if (Flg_ck(G.Map_flg, pMap_data[i].Map_flg) == 0) {
                bits = (G.Player.Id & PL_ID_CLAIRE) ? pMap_data[i].Pl1_flg : pMap_data[i].Pl0_flg;
                if (((bits & MAP_PL_HIDDEN_A) && !(G.Status_flg & STATUS_SCENARIO_B)) || ((bits & MAP_PL_HIDDEN_B) &&
                    (G.Status_flg & STATUS_SCENARIO_B))) {
                    goto next;
                }
                if (Flg_ck(G.Map_c_flg, pMap_data[i].Change_flag) != 0) {
                    col = 0xC0;
                } else {
                    col = 0x20;
                }
            }
        } else if (Flg_ck(G.Map_flg, pMap_data[i].Map_flg) == 0) {
            goto next;
        }
    place:
        sp->clut = col;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    next:
        sp += 2;
    } while (i != 0);
    if (!(G.Status_flg & STATUS_4TH_SURVIVOR)) {
        map_draw_markers();
    }
}

void map_hint_open(void) {
    STATUS *pSt = &St;
    RECT rect;
    u32 file_no;

    pSt->Main_rtn = 1;
    pSt->blink_sw0 = 1;
    pSt->Sub_rtn0 = 2;
    pSt->Map_offset_x = 0;
    pSt->Map_offset_y = 0;
    pSt->blink_timer0 = 0xA;
    switch (pSt->map_hint) {
    case 0:
        pSt->Map_no = 5;
        break;
    case 2:
        pSt->Map_no = 5;
        break;
    case 3:
        pSt->Map_no = 0x10;
        break;
    case 1:
    case 4:
        pSt->Map_no = 3;
        break;
    }
    file_no = maps_floc[Map_info[pSt->Map_no].image_idx];
    tim_load(align8((s32) (gWorkHeap + 0x44800)), &gMapTex, file_no, 1);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    St_init_disp_map();
    Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
    do {
        Task_sleep(1);
        St_disp_wall();
        map_hint_draw();
    } while (Fade_status(0) == 0);
    Snd_se_stad(0x04090000, NULL);
    sched_hold_frame_ticks(1);
}

void map_hint_wait_close(void) {
    if (G.Key_trg & (KEY_CANCEL | KEY_STATUS)) {
        Snd_se_stad(0x4050000, NULL);
        St.Sub_rtn0 = 0;
    }
}

void map_hint_frame(void) {
    static void (*gMapHintRoutines[])(void) = {
        St_fade_out_set,
        St_fade_out_wait,
        map_hint_wait_close,
    };

    gMapHintRoutines[St.Sub_rtn0]();
    St_disp_wall();
    map_hint_draw();
}
