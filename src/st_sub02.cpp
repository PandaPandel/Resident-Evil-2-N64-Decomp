#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "effect.h"
#include "gfx.h"
#include "main.h"
#include "mojidisp.h"
#include "monitor.h"
#include "player.h"
#include "sched.h"
#include "snd.h"
#include "status.h"

static s32 gPickupPictureBuffer;
static u8 *gFileTextLines[15]; /* the text's lines */

extern u8 gFileTextBuffer[];    /* the text file */

u16 gFilePageTexts_0[] = {
    0x84F, 0x850, 0x851, 0x852, 0x853, 0x854,
};

u16 gFilePageTexts_1[] = {
    0x855, 0x856, 0x857, 0x858, 0x859, 0x85A,
};

u16 gFilePageTexts_2[] = {
    0x85B, 0x85C,
};

u16 gFilePageTexts_3[] = {
    0x85D, 0x85E, 0x85F, 0,
};

u16 gFilePageTexts_4[] = {
    0x860, 0x861, 0x862, 0x863, 0x864, 0x865, 0x866, 0x867, 0x868, 0x869,
};

u16 gFilePageTexts_5[] = {
    0x86A, 0x86B, 0x86C, 0x86D, 0x86E, 0x86F, 0x870, 0x871, 0x872, 0x873,
};

u16 gFilePageTexts_7[] = {
    0x876, 0x877, 0x878, 0x879, 0x87A, 0x87B, 0x87C, 0,
};

u16 gFilePageTexts_8[] = {
    0x87D, 0x87E, 0x87F, 0x880, 0x881, 0,
};

u16 gFilePageTexts_9[] = {
    0x882, 0x883, 0x884, 0x885, 0x886, 0,
};

u16 gFilePageTexts_10[] = {
    0x887, 0x888,
};

u16 gFilePageTexts_11[] = {
    0x889, 0x88A,
};

u16 gFilePageTexts_12[] = {
    0x88B, 0x88C, 0x88D, 0,
};

u16 gFilePageTexts_13[] = {
    0x88E, 0x88F,
};

u16 gFilePageTexts_14[] = {
    0x890, 0x891, 0x892, 0x893,
};

u16 gFilePageTexts_15[] = {
    0x894, 0x895, 0x896, 0x897, 0x898, 0x899, 0x89A, 0x89B, 0x89C, 0,
};

u16 gFilePageTexts_16[] = {
    0x89D, 0x89E, 0x89F, 0x8A0, 0x8A1, 0x8A2, 0x8A3, 0,
};

u16 gFilePageTexts_17[] = {
    0x8A4, 0x8A5, 0x8A6, 0x8A7, 0x8A8, 0x8A9, 0x8AA, 0x8AB, 0x8AC, 0x8AD,
};

u16 gFilePageTexts_18[] = {
    0x8AE, 0x8AF, 0x8B0, 0x8B1, 0x8B2, 0x8B3,
};

u16 gFilePageTexts_19[] = {
    0x8B4, 0,
};

u16 gFilePageTexts_20[] = {
    0x8B5, 0x8B6, 0x8B7, 0x8B8, 0x8B9, 0x8BA, 0x8BB, 0,
};

u16 gFilePageTexts_21[] = {
    0x8BC, 0x8BD, 0x8BE, 0x8BF, 0x8C0, 0x8C1,
};

u16 gFilePageTexts_22[] = {
    0x8C2, 0x8C3, 0x8C4, 0x8C5, 0x8C6, 0,
};

u16 gFilePageTexts_23[] = {
    0x8C7, 0x8C8, 0x8C9, 0x8CA, 0x8CB, 0x8CC, 0x8CD, 0x8CE, 0x8CF, 0x8D0, 0x8D1, 0x8D2,
    0x8D3, 0x8D4, 0x8D5, 0x8D6,
};

u16 gFilePageTexts_24[] = {
    0x8D7, 0x8D8, 0x8D9, 0x8DA, 0x8DB, 0x8DC, 0x8DD, 0x8DE, 0x8DF, 0x8E0, 0x8E1, 0x8E2,
    0x8E3, 0x8E4, 0x8E5, 0,
};

u16 *gFilePageTexts[] = {
    gFilePageTexts_0,
    gFilePageTexts_1,
    gFilePageTexts_2,
    gFilePageTexts_3,
    gFilePageTexts_4,
    gFilePageTexts_5,
    gFilePageTexts_5,
    gFilePageTexts_7,
    gFilePageTexts_8,
    gFilePageTexts_9,
    gFilePageTexts_10,
    gFilePageTexts_11,
    gFilePageTexts_12,
    gFilePageTexts_13,
    gFilePageTexts_14,
    gFilePageTexts_15,
    gFilePageTexts_16,
    gFilePageTexts_17,
    gFilePageTexts_18,
    gFilePageTexts_19,
    gFilePageTexts_20,
    gFilePageTexts_21,
    gFilePageTexts_22,
    gFilePageTexts_23,
    gFilePageTexts_24,
};

u16 gExFilePageTexts_0[] = {
    0x8E6, 0x8E7, 0x8E8, 0x8E9,
};

u16 gExFilePageTexts_1[] = {
    0x8EA, 0x8EB, 0x8EC, 0x8ED,
};

u16 gExFilePageTexts_2[] = {
    0x8EE, 0x8EF, 0x8F0, 0,
};

u16 gExFilePageTexts_3[] = {
    0x8F1, 0x8F2, 0x8F3, 0x8F4,
};

u16 gExFilePageTexts_4[] = {
    0x8F5, 0x8F6, 0x8F7, 0x8F8, 0x8F9, 0,
};

u16 gExFilePageTexts_5[] = {
    0x8FA, 0x8FB, 0x8FC, 0x8FD, 0x8FE, 0x8FF,
};

u16 gExFilePageTexts_6[] = {
    0x900, 0x901, 0x902, 0x903, 0x904, 0,
};

u16 gExFilePageTexts_7[] = {
    0x905, 0x906, 0x907, 0x908,
};

u16 gExFilePageTexts_8[] = {
    0x909, 0x90A, 0x90B, 0x90C, 0x90D, 0,
};

u16 gExFilePageTexts_9[] = {
    0x90E, 0x90F, 0x910, 0,
};

u16 gExFilePageTexts_10[] = {
    0x911, 0x912, 0x913, 0x914,
};

u16 gExFilePageTexts_11[] = {
    0x915, 0x916, 0x917, 0,
};

u16 gExFilePageTexts_12[] = {
    0x918, 0x919, 0x91A, 0x91B,
};

u16 gExFilePageTexts_13[] = {
    0x91C, 0x91D, 0x91E, 0x91F, 0x920, 0x921, 0x922, 0x923, 0x924, 0,
};

u16 gExFilePageTexts_14[] = {
    0x925, 0x926, 0x927, 0x928, 0x929, 0x92A,
};

u16 gExFilePageTexts_15[] = {
    0x92B, 0x92C, 0x92D, 0x92E,
};

u16 *gExFilePageTexts[] = {
    gExFilePageTexts_0,
    gExFilePageTexts_1,
    gExFilePageTexts_2,
    gExFilePageTexts_3,
    gExFilePageTexts_4,
    gExFilePageTexts_5,
    gExFilePageTexts_6,
    gExFilePageTexts_7,
    gExFilePageTexts_8,
    gExFilePageTexts_9,
    gExFilePageTexts_10,
    gExFilePageTexts_11,
    gExFilePageTexts_12,
    gExFilePageTexts_13,
    gExFilePageTexts_14,
    gExFilePageTexts_15,
};

u8 gIsExFileOpen = 0;

s16 f_x;
s16 f_y;
s16 xx;
s16 yy;
s32 add_y;
s32 gPickupUnused;
u8 gPickupPictureMoveCount;

/* Loads the selected entry's "FILE TXT" text into gFileTextBuffer and splits it at its CR LF line
   ends into gFileTextLines (more than 14 lines: Task_exit). */
void file_load_text(void) {
    STATUS *pSt = &St;
    s32 i;
    u16 *t;
    s32 idx;
    u8 *s;
    u8 *end;

    for (i = 14; i >= 0; i--) {
        gFileTextLines[i] = NULL;
    }
    if (gIsExFileOpen == 0) {
        // the list is flat: a [3][8] index would add the column first
        idx = G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file];
        t = gFilePageTexts[idx];
    } else {
        u8 odd = pSt->F_sel_file % 2;
        u8 half = pSt->F_sel_file / 2;

        if (odd == 0) {
            idx = G.file_list3[half] >> 4;
        } else {
            idx = G.file_list3[half] & 0xF;
        }
        t = gExFilePageTexts[idx];
    }
    end = gFileTextBuffer + (u16) Cd_read(t[pSt->F_page_no], gFileTextBuffer, 0, "FILE TXT");
    s = gFileTextBuffer;
    i = 0;
    while (s < end) {
        gFileTextLines[i++] = s;
        while (s < end && *s != '\r') {
            s++;
        }
        if (s < end && *s == '\r') {
            *s = 0;
            s += 2;
        }
    }
    if (i >= 15) {
        Task_exit();
    }
    *s = 0;
}

static inline void ex_file_open_set(s32 on) {
    gIsExFileOpen = on;
}

/* Opens the pickup screen. An item: its picture file and its "ITP" picture. A file: its first page of text. */
void St_init02(void) {
    STATUS *pSt = &St;
    Global *pG = &G;

    if (pG->Get_item_id < 0x68) {
        St.Main_rtn = 1;
        pSt->Sub_rtn0 = 2;
        pSt->File_flg = 0;
        gPickupPictureBuffer = tim_load(gWorkHeap + 0x44800, &gItemPictureTex,
                                          gItemPictureFiles[pG->Get_item_id], 1);
        Cd_read(gItemIconFiles[pG->Get_item_id], (void *)gPickupPictureBuffer, 0, "ITP");
        if (pG->Get_item_id >= 14 && pG->Get_item_id < 20) {
            Cd_read(gItemIconFiles[pG->Get_item_id + 0x56], (void *)(gPickupPictureBuffer + 0x4B0), 0, "ITP");
        }
        St_init_disp_itp(1);
        St_init_disp_frame(0);
        Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
        do {
            Task_sleep(1);
            St_disp_message();
            St_disp_itemlist();
            St_disp_equip();
            St_disp_ECG(Check_pl_life());
            St_disp_face();
            St_disp_frame(0);
            St_disp_menu0();
            St_disp_num();
            St_disp_itp(1);
        } while (Fade_status(0) == 0);
    } else {
        u32 i = St_file_set(pG->Get_item_id - 0x68);

        pSt->F_sel_book = i >> 3;
        pSt->F_sel_file = i & 7;
        pSt->F_page_no = 0;
        pSt->File_flg = 1;
        if (pG->Get_item_id >= 0x81 && pG->Get_item_id < 0x91) {
            pSt->F_sel_book = 3;
            pSt->F_sel_file = i;
            ex_file_open_set(1);
        } else {
            ex_file_open_set(0);
        }
        file_load_text();
        Bg_set_mode(2, 1);
        St_init_disp_file(&status_sprites()[133]);
        pSt->File_pos_x = 0x138;
        pSt->Main_rtn = 1;
        pSt->Sub_rtn0 = 4;
        pSt->Sub_rtn1 = 3;
        Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
        do {
            Task_sleep(1);
            St_disp_file();
        } while (Fade_status(0) == 0);
        Snd_se_stad(0x04080000, NULL);
    }
    sched_hold_frame_ticks(1);
}

/* A frame of the found-item screen (St_type 2): runs its step, then draws the menu around it, unless a file is
   being shown (File_flg). */
void St_main02(void) {
    static void (*St_getitem_proc_tbl[])(void) = {
        St_fade_out_set,
        St_fade_out_wait,
        St_get_check,
        St_get_item,
        St_get_file,
    };

    St_getitem_proc_tbl[St.Sub_rtn0]();
    if (St.File_flg == 0) {
        St_disp_message();
        St_disp_itemlist();
        St_disp_equip();
        St_disp_ECG(Check_pl_life());
        St_disp_face();
        St_disp_frame(0);
        St_disp_menu0();
        St_disp_num();
        St_disp_itp(1);
    }
}

/* Decides if the found item (Get_item_id) can be taken: ammunition may join a slot with room for it, the
   rest needs a free slot. Sets the message to show and the next state. */
void St_get_check(void) {
    s32 num;
    u32 i;
    SCE_AOT *pAot;
    u16 *pData;
    s32 kind;

    num = Search_item(1);
    i = 0;
    pAot = G.pAot_data;
    if (pAot->Type & AOT_TYPE_QUAD) {
        pData = &pAot->v[8];
    } else {
        pData = &pAot->v[4];
    }
    if (!(G.Status_flg & STATUS_CLAIRE)) {
        kind = 0x52;
    } else {
        kind = 0x4E;
    }
    if (G.Get_item_id == kind) {
        St.Sub_rtn0 = 3;
        St.Sub_rtn1 = 0x13;
        St.Sub_rtn2 = 0;
        return;
    }
    if (G.Get_item_id >= 0x14 && G.Get_item_id < 0x20) {
        do {
            if (G.Get_item_id == G.Item_work[i].Id
                && Item_data_tbl[G.Item_work[i].Id].Item_max - pData[1]
                       >= G.Item_work[i].Num) {
                St.Same_id_work_no = i;
                St.Sub_rtn2 = 1;
                goto none;
            }
            i++;
        } while (i < G.Max_item_num);
    }
    if (num > 0) {
        if (num == 1 && Check_item_space(G.Get_item_id) != 0) {
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                4, 0);
        } else {
        none:
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                0, 0);
            St.Sub_rtn1 = 1;
        }
    } else {
        Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
            1, 0);
    }
    St.Sub_rtn0 = 3;
}

/* By state Sub_rtn1: 0 waits for MESS_ACTIVE to clear, then as 18 plays 0x04050000 and goes back to Sub_rtn0 0; 1
   picks the move_tbl entry; 2 moves and shrinks the picture for Sub_rtn3 passes; 3 takes the item and sets its flags;
   19 counts Sub_rtn2 to 0x33; 20 starts entry 10. */
void St_get_item(void) {
    // where the picture starts (x, y), how far it goes in a frame, and for how many
    static s8 move_tbl[11][4] = {
        { 0x10, 8, -1, 0xD },
        { 0xE, 9, -1, 0xF },
        { 0x10, 0xB, 1, 0xD },
        { 0xE, 0xB, 1, 0xF },
        { 0x11, 0xF, 3, 0xD },
        { 0xE, 0xA, 3, 0xF },
        { 0x12, 8, 6, 0xD },
        { 0xE, 0xA, 5, 0xF },
        { 0x11, 0xB, 8, 0xD },
        { 0xE, 0xA, 7, 0xF },
        { 0xE, 2, -3, 0xF },
    };
    STATUS *pSt = &St;
    SceItemData *pData;
    SCE_AOT *pAot;
    u32 w_no;
    u32 Om_no;
    u32 D0;

    switch (pSt->Sub_rtn1) {
    case 0:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn0 = 0;
        }
        break;
    case 1:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            if (!(Moji.Mess_flg & MESS_CHOICE_SECOND)) {
                if (pSt->Sub_rtn2 != 0) {
                    w_no = pSt->Same_id_work_no;
                } else {
                    w_no = Search_item(0);
                }
                if (!(G.Status_flg & STATUS_CLAIRE)) {
                    if (G.Get_item_id == 0x52) {
                        Snd_se_stad(0x04060000, NULL);
                        w_no = 0xA;
                    }
                } else if (G.Get_item_id == 0x4E) {
                    Snd_se_stad(0x04060000, NULL);
                    w_no = 0xA;
                }
                f_x = move_tbl[w_no][0];
                f_y = move_tbl[w_no][1];
                add_y = move_tbl[w_no][2];
                pSt->Sub_rtn3 = move_tbl[w_no][3];
                pSt->Sub_rtn1 = 2;
            } else {
                pSt->Sub_rtn1 = 4;
            }
        }
        break;
    case 2:
        if (pSt->Sub_rtn3 != 0) {
            f_x += pSt->Sub_rtn3 + 8;
            f_y += add_y;
            xx -= 6;
            if (xx < 0x2E) {
                xx = 0x2D;
            }
            yy -= 4;
            if (yy < 0x1F) {
                yy = 0x1E;
            }
            pSt->Sub_rtn3--;
        }
        if (++gPickupPictureMoveCount == 0x12) {
            pSt->Sub_rtn1++;
        }
        break;
    case 3:
        pAot = G.pAot_data;
        pAot->Id = 0;
        if (pAot->Type & AOT_TYPE_QUAD) {
            pData = (SceItemData *)&pAot->v[8];
        } else {
            pData = (SceItemData *)&pAot->v[4];
        }
        if (pSt->Sub_rtn2 != 0) {
            G.Item_work[pSt->Same_id_work_no].Num += pData->count;
        } else {
            if (!(G.Status_flg & STATUS_CLAIRE)) {
                if (G.Get_item_id == 0x52) {
                    Set_iwork(0xA, 0x52, 1, 0);
                } else {
                    Set_item(G.Get_item_id, pData->count, gPickupPictureBuffer);
                }
            } else {
                if (G.Get_item_id == 0x4E) {
                    Set_iwork(0xA, 0x4E, 1, 0);
                } else {
                    Set_item(G.Get_item_id, pData->count, gPickupPictureBuffer);
                }
            }
        }
        G.Get_id = pData->get_id;
        if (G.Stage_no >= 4) {
            Flg_on(G.Item_flg2, pData->taken_flag);
        } else {
            Flg_on(G.Item_flg, pData->taken_flag);
        }
        Om_no = pData->model_no;
        if (Om_no != 0xFF) {
            G.Ob_model[Om_no].Be_flg = 0;
        }
        D0 = pData->flags;
        if (D0 & SCE_ITEM_SPARKLE) {
            D0 = (D0 & SCE_ITEM_SPARKLE_CLUT_MASK) >> 5;
            if (D0 == 0) {
                D0 = 1;
            }
            D0 = D0 * 8 + 7;
            Esp_kill(5, D0, &G.Ob_model[Om_no].M);
        }
        Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
            6, 0);
        pSt->Sub_rtn1 = 0;
        break;
    case 18:
        Snd_se_stad(0x04050000, NULL);
        pSt->Sub_rtn0 = 0;
        break;
    case 19:
        if (St.Sub_rtn2++ < 0x33) {
            break;
        }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    next:
        pSt->Sub_rtn1++;
        break;
    case 20:
        pSt->Sub_rtn1 = 2;
        pSt->Sub_rtn2 = 0;
        f_x = move_tbl[10][0];
        f_y = move_tbl[10][1];
        add_y = move_tbl[10][2];
        pSt->Sub_rtn3 = move_tbl[10][3];
        Snd_se_stad(0x04060000, NULL);
        break;
    }
}

/* Draws the 15 lines of gFileTextLines from y = File_pos_y, 0x11 apart, then the sprite at (100, 60), the
   right arrow (a word in its place on the last page) and the left arrow. */
void St_disp_file2(void) {
    STATUS *pSt = &St;
    SPRT *sp;
    u32 i;
    u32 page_max;
    u16 y;

    sp = (SPRT *)(gWorkHeap + 0x3F900);
    i = 0;
    if (gIsExFileOpen == 0) {
        page_max = File_data[G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file]].Page_max;
    } else {
        u8 odd = pSt->F_sel_file % 2;
        u8 half = pSt->F_sel_file / 2;

        if (odd == 0) {
            page_max = gExFileData[G.file_list3[half] >> 4].Page_max;
        } else {
            page_max = gExFileData[G.file_list3[half] & 0xF].Page_max;
        }
    }
    y = pSt->File_pos_y;
    for (; i < 15; i++, y += 0x11) {
        if (gFileTextLines[i] != NULL && *gFileTextLines[i] != 0) {
            Print8(pSt->File_pos_x, y, 0, MESS_ATTR_PROPORTIONAL, gFileTextLines[i]);
        }
    }
    sp += 2;
    prim_set_xy0(sp, 100, 60);
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    sp += 2;
    if (pSt->F_page_no == page_max) {
        prim_set_wh_sprt(sp, 0x2A, 0xE);
        prim_set_uv_sprt(sp, 0x38, 0xC);
        prim_set_xy0(sp, 0x118, 0x6E);
        sp->clut = 0;
        if (pSt->Sub_rtn1 == 1 || pSt->Sub_rtn1 == 0xE) {
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        } else {
            prim_set_rgb_sprt(sp, 0x30, 0x30, 0x30);
        }
    } else {
        prim_set_wh_sprt(sp, 0xC, 0xD);
        prim_set_uv_sprt(sp, 0x2A, 0xC);
        prim_set_xy0(sp, pSt->blink_sw0 * 3 + 0x11A, 0x6E);
        sp->clut = 0x40;
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
    }
    if (pSt->Sub_rtn1 <= 1 || (pSt->Sub_rtn1 >= 0xD && pSt->Sub_rtn1 <= 0xE)) {
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    }
    sp += 2;
    prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
    prim_set_xy0(sp, 0xC - pSt->blink_sw0 * 3, 0x6E);
    if (pSt->Sub_rtn1 == 0 && pSt->F_page_no != 0) {
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    }
    if (pSt->Sub_rtn1 == 0xD && pSt->F_page_no != 0) {
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    }
}

/* By state Sub_rtn1: 0 and 1 read the pad, 2-5 step File_pos_x through add (file_load_text at the turn), 6 waits for
   MESS_ACTIVE to clear, then takes the file and sets its flags. Then St_disp_file2 for states 0-5. (The page's turn
   written in both arms: 12 instructions differ.) */
void St_get_file(void) {
    static u8 add[] = {
        1, 2, 4, 6, 8, 0xA, 0x10, 0x20, 0x30, 0x40, 0x60, 0x70,
    };
    Global *pG = &G;
    STATUS *pSt = &St;
    u32 page_max;
    SCE_AOT *pAot;
    SceItemData *pData;
    s32 state;
    u32 Om_no;

    switch (pSt->Sub_rtn1) {
    case 0:
        if (gIsExFileOpen == 0) {
            page_max = File_data[G.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file]].Page_max;
        } else {
            u8 odd = pSt->F_sel_file % 2;
            u8 half = pSt->F_sel_file / 2;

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
            pSt->blink_timer0 -= 2;
        } else {
            if (pSt->blink_timer0 >= 0x51) {
                pSt->blink_sw0 = 1;
            }
            pSt->blink_timer0 += 2;
        }
        if (pG->Key_trg & KEY_CANCEL) {
            pSt->Sub_rtn1 = 6;
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                0xA, 0);
            Snd_se_stad(0x04050000, NULL);
            St_disp_file2();
            break;
        }
        if ((G.System_flg & SYS_KEY_REPEAT) && (pG->Padd1 & (PADD_RIGHT | PADD_LEFT))) {
            if (pG->Padd1 & PADD_RIGHT) {
                if (pSt->F_page_no < page_max) {
                    pSt->F_page_no++;
                    state = 2;
                    goto step;
                }
                pSt->Sub_rtn1 = 1;
                Snd_se_stad(0x04040000, NULL);
            }
            if ((pG->Padd1 & PADD_LEFT) && pSt->F_page_no != 0) {
                pSt->F_page_no--;
                state = 4;
            step:
                pSt->Sub_rtn1 = state;
                Snd_se_stad(0x04080000, NULL);
            }
        }
        St_disp_file2();
        break;
    case 1:
        if ((G.System_flg & SYS_KEY_REPEAT) && (pG->Padd1 & PADD_LEFT)) {
            pSt->Sub_rtn1 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        }
        if (pG->Key_trg & (KEY_OK | KEY_CANCEL)) {
            pSt->Sub_rtn1 = 6;
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                0xA, 0);
            Snd_se_stad(0x04060000, NULL);
        }
        St_disp_file2();
        break;
    case 2:
    case 3:
        if (pSt->Sub_rtn2++ >= 0xB) {
            if (pSt->Sub_rtn1 == 2) {
                file_load_text();
                pSt->File_pos_x = 0x138;
                pSt->Sub_rtn1 = 3;
            } else {
                pSt->Sub_rtn1 = 0;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        } else {
            if (pSt->Sub_rtn1 == 2) {
                pSt->File_pos_x -= add[pSt->Sub_rtn2];
            } else {
                pSt->File_pos_x -= add[0xB - pSt->Sub_rtn2];
            }
        }
        St_disp_file2();
        break;
    case 4:
    case 5:
        if (pSt->Sub_rtn2++ >= 0xB) {
            if (pSt->Sub_rtn1 == 4) {
                file_load_text();
                pSt->File_pos_x = -0x106;
                pSt->Sub_rtn1 = 5;
            } else {
                pSt->Sub_rtn1 = 0;
            }
            pSt->Sub_rtn2 = 0;
            pSt->blink_sw0 = 0;
            pSt->blink_timer0 = 2;
        } else {
            if (pSt->Sub_rtn1 == 4) {
                pSt->File_pos_x += add[pSt->Sub_rtn2];
            } else {
                pSt->File_pos_x += add[0xB - pSt->Sub_rtn2];
            }
        }
        St_disp_file2();
        break;
    case 6:
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            pAot = G.pAot_data;
            pAot->Id = 0;
            if (pAot->Type & AOT_TYPE_QUAD) {
                pData = (SceItemData *)&pAot->v[8];
            } else {
                pData = (SceItemData *)&pAot->v[4];
            }
            pG->Get_id = pData->get_id;
            if (G.Stage_no >= 4) {
                Flg_on(G.Item_flg2, pData->taken_flag);
            } else {
                Flg_on(G.Item_flg, pData->taken_flag);
            }
            Om_no = pData->model_no;
            if (Om_no != 0xFF) {
                pG->Ob_model[Om_no].Be_flg = 0;
            }
            if (pData->flags & SCE_ITEM_SPARKLE) {
                Esp_kill(5, ((pData->flags & SCE_ITEM_SPARKLE_CLUT_MASK) >> 2) | 7, &G.Ob_model[Om_no].M);
            }
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn0 = 0;
        }
        gIsExFileOpen = 0;
        break;
    }
}
