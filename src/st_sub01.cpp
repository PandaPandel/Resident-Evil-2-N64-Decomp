#include "common.h"
#include "game.h"
#include "draw.h"
#include "gfx.h"
#include "main.h"
#include "mojidisp.h"
#include "monitor.h"
#include "sched.h"
#include "snd.h"
#include "status.h"

s16 gItemboxPulse;
u16 gItemboxPulseFalling;

/* Puts the picture of item n in a slot: the pictures follow the first 133 records, 60 records each. draw_row does it
   for row i of the box. */
static inline void draw_entry(s32 slot, s32 n) {
    SPRT *p = status_sprites();

    Pix_trans_pl(slot, n, (u32)&p[n * 60 + 133], (u32)p);
}

static inline void draw_row(s32 i, s32 n) {
    SPRT *p = status_sprites();

    Pix_trans_pl(i * 3 + 10, n, (u32)&p[n * 60 + 133], (u32)p);
}

/* Opens the item box screen: loads its pictures, puts the items' in their slots (7 for the current one, 22 down
   to 10 for the five from it on, from Item_boxwork), then draws until the fade ends. */
void St_init01(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 i;

    status_load_itps_pictures(&status_sprites()[133]);
    St.Main_rtn = 1;
    pSt->Sub_rtn0 = 3;
    pSt->Ibox_moxe = 0;
    pSt->Ibox_sel = 0;
    St_init_itembox();
    draw_entry(7, pG->Item_boxwork[pSt->Ibox_sel].Id);
    i = 5;
    gItemboxPulse = 1;
    gItemboxPulseFalling = 0;
    do {
        i--;
        draw_row(i, pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Id);
    } while (i != 0);
    Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
    do {
        Task_sleep(1);
        prim_reset_state_cache();
        St_disp_message();
        St_disp_itemlist();
        St_disp_equip();
        St_disp_name(0x10, 0xAF, 2, pG->Item_work[pSt->Icursol_main].Id);
        St_disp_itembox();
        St_disp_num();
        St_disp_cursol0(pG->Item_work[pSt->Icursol_main].Size);
    } while (Fade_status(0) == 0);
    sched_hold_frame_ticks(1);
}

/* A frame of the item box (St_type 1): draws the item list, the equipped item and the message, runs its step, then
   draws the box and the cursor. */
void St_main01(void) {
    static void (*St_itembox_proc_tbl[])(void) = {
        St_fade_out_set,
        St_fade_out_wait,
        St_select_menu_m,
        St_select_item_m,
    };
    STATUS *pSt = &St;
    Global *pG = &G;

    pSt->Exit_flg = 1;
    prim_reset_state_cache();
    St_disp_message();
    St_disp_itemlist();
    St_disp_equip();
    St_itembox_proc_tbl[pSt->Sub_rtn0]();
    St_disp_itembox();
    St_disp_num();
    St_disp_cursol0(pG->Item_work[pSt->Icursol_main].Size);
}

/* Step 2 of the item box, the cursor above the items: down goes to the items (step 3); confirm or cancel closes the
   box. */
void St_select_menu_m(void) {
    if (G.Padd1 & PADD_DOWN) {
        St.Icursol_main = 1;
        St.Sub_rtn0++;
        Snd_se_stad(0x04040000, NULL);
    } else if (G.Key_trg & (KEY_OK | KEY_CANCEL)) {
        Snd_se_stad(0x04060000, NULL);
        St.Sub_rtn0 = 0;
    }
}

/* itembox list: 0 moves the cursor over the items carried, 1 the one over the box, 2 and 3 scroll the box a row
   up and down, 4 swaps the two items, 5 waits for a message to close */
void St_select_item_m(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 c_old;
    s32 i;

    switch (pSt->Sub_rtn1) {
    case 0:
        c_old = pSt->Icursol_main;
        if (G.System_flg & SYS_KEY_REPEAT) {
            if ((pG->Padd1 & PADD_RIGHT) && pSt->Icursol_main < pG->Max_item_num - 1) {
                if (pG->Item_work[pSt->Icursol_main].Size == 1) {
                    pSt->Icursol_main++;
                }
                pSt->Icursol_main++;
            }
            if (pG->Padd1 & PADD_LEFT) {
                if (pSt->Icursol_main != 0 && pSt->Icursol_main != 10) {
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
                } else if (pSt->Icursol_main == 10) {
                    pSt->Icursol_main = 1;
                }
            }
            if (pG->Padd1 & PADD_UP) {
                if (pSt->Icursol_main >= 2 && pSt->Icursol_main != 10) {
                    pSt->Icursol_main -= 2;
                } else {
                    c_old = 10;
                    pSt->Sub_rtn0--;
                }
            }
            if (c_old != pSt->Icursol_main) {
                Snd_se_stad(0x04040000, NULL);
            }
        }
        if (pG->Key_trg & KEY_OK) {
            Snd_se_stad(0x04060000, NULL);
            pSt->Sub_rtn1 = 1;
        } else if (pG->Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn0 = 0;
        } else if (G.Key_trg & KEY_STATUS) {
            if (St.Exit_flg == 1) {
                Snd_se_stad(0x04050000, NULL);
                St.Sub_rtn0 = 1;
            }
        }
        break;
    case 1:
        if (G.System_flg & SYS_KEY_REPEAT) {
            if (pG->Padd1 & PADD_UP) {
                Snd_se_stad(0x02140000, NULL);
                pSt->Sub_rtn1 = 2;
                draw_entry(7, pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id);
                break;
            }
            if (pG->Padd1 & PADD_DOWN) {
                Snd_se_stad(0x02140000, NULL);
                pSt->Sub_rtn1 = 3;
                draw_entry(7, pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id);
                break;
            }
            if (pG->Padd1 & PADD_C_DOWN) {
                Snd_se_stad(0x04060000, NULL);
                pSt->Ibox_sel = (pSt->Ibox_sel - 5) & 0x3F;
                goto redraw;
            }
            if (pG->Padd1 & PADD_R) {
                Snd_se_stad(0x04060000, NULL);
                pSt->Ibox_sel = (pSt->Ibox_sel + 5) & 0x3F;
                goto redraw;
            }
        }
        if (pG->Key_trg & KEY_CANCEL) {
            Snd_se_stad(0x04050000, NULL);
            pSt->Sub_rtn1 = 0;
        } else if (pG->Key_trg & KEY_OK) {
            Snd_se_stad(0x04060000, NULL);
            pSt->Sub_rtn1 = 4;
        }
        break;
    case 2:
        pSt->Exit_flg = 0;
        if (pSt->Sub_rtn2++ >= 6) {
            if (!(pG->Padd1 & PADD_UP)) {
                pSt->Sub_rtn1 = 1;
            } else {
                Snd_se_stad(0x02140000, NULL);
            }
            pSt->Ibox_moxe = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Ibox_sel = (pSt->Ibox_sel - 1) & 0x3F;
        redraw:
            draw_entry(7, pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id);
            i = 0;
            do {
                draw_row(i, pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Id);
                i++;
            } while (i < 5);
        } else {
            pSt->Ibox_moxe += 3;
        }
        if (pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id != ITEM_NONE) {
            St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 9 + St.Ibox_moxe, 6,
                         pG->Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F].Id);
        } else {
            St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 9 + St.Ibox_moxe, 6, 100);
        }
        break;
    case 3:
        pSt->Exit_flg = 0;
        if (pSt->Sub_rtn2++ >= 6) {
            if (!(pG->Padd1 & PADD_DOWN)) {
                pSt->Sub_rtn1 = 1;
            } else {
                Snd_se_stad(0x02140000, NULL);
            }
            pSt->Ibox_moxe = 0;
            pSt->Sub_rtn2 = 0;
            pSt->Ibox_sel = (pSt->Ibox_sel + 1) & 0x3F;
            draw_entry(7, pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id);
            i = 0;
            do {
                draw_row(i, pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Id);
                i++;
            } while (i < 5);
        } else {
            pSt->Ibox_moxe -= 3;
        }
        if (pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id != ITEM_NONE) {
            St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 0x81 + St.Ibox_moxe, 6,
                         pG->Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F].Id);
        } else {
            St_disp_name(pSt->Ibox_pos_x + 7, pSt->Ibox_pos_y + 0x81 + St.Ibox_moxe, 6, 100);
        }
        break;
    case 4:
        pSt->Exit_flg = 0;
        pSt->Sub_rtn1 = 0;
        Exchange_item();
        break;
    case 5:
        pSt->Exit_flg = 0;
        if (!(Moji.Mess_flg & MESS_ACTIVE)) {
            pSt->Sub_rtn1 = 1;
        }
        return;
    }
    St_disp_name(0x10, 0xAF, 6, pG->Item_work[pSt->Icursol_main].Id);
}

/* Puts the picture of item n in a slot; the slot's number is worked out before n is read. */
#define show_image(slot, n)                                \
    {                                                      \
        u32 s = (slot);                                    \
                                                           \
        Pix_trans(s, (s32)&status_sprites()[(n) * 60 + 133]); \
    }

/* itembox swap item: items ITEM_H_GUN_BULLETS to ITEM_SMALL_KEY add up with a stack of their own kind instead.
   type's bit 1 is set when the item carried takes two places, bit 0 when the one in the box does. In case 2 the
   second clear of Item_work[main] takes the item's other half, which Sort_item has moved there. */
void Exchange_item(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 main = pSt->Icursol_main;
    ITEM_WORK bk_work;
    u32 sel;
    u32 type;
    u32 sel_id;
    u32 sel_num;
    s32 space_num;
    u32 i;

    sel = (pSt->Ibox_sel + 2) & 0x3F;
    bk_work.Id = pG->Item_work[main].Id;
    bk_work.Num = pG->Item_work[main].Num;
    bk_work.Size = pG->Item_work[main].Size;
    type = 0;
    if (pG->Item_work[main].Size != 0) {
        type = 2;
    }
    if (pG->Item_boxwork[sel].Size != 0) {
        type++;
    }
    sel_id = pG->Item_boxwork[sel].Id;
    sel_num = pG->Item_boxwork[sel].Num;
    if (sel_id >= ITEM_H_GUN_BULLETS && sel_id < ITEM_H_GUN_PARTS) {
        if (sel_id == pG->Item_work[main].Id) {
            if (pG->Item_work[main].Num == Item_data_tbl[sel_id].Item_max) {
                i = pG->Item_work[main].Num;
                pG->Item_work[main].Num = sel_num;
                pG->Item_boxwork[sel].Num = i;
                return;
            }
            i = pG->Item_work[main].Num + sel_num;
            if (Item_data_tbl[sel_id].Item_max < i) {
                pG->Item_work[main].Num = Item_data_tbl[sel_id].Item_max;
                pG->Item_boxwork[sel].Num = i - Item_data_tbl[sel_id].Item_max;
                return;
            }
            goto add;
        }
        if (pG->Item_work[main].Id == ITEM_NONE) {
            i = 0;
            do {
                if (sel_id == pG->Item_work[i].Id &&
                    Item_data_tbl[sel_id].Item_max - sel_num >= pG->Item_work[i].Num) {
                    main = i;
                add:
                    pG->Item_work[main].Num += sel_num;
                    pG->Item_boxwork[sel].Id = ITEM_NONE;
                    pG->Item_boxwork[sel].Num = 0;
                    pG->Item_boxwork[sel].Size = 0;
                    draw_entry(0x10, pG->Item_boxwork[sel].Id);
                    return;
                }
                i++;
            } while (i < pG->Max_item_num);
        }
    }
    switch (type) {
    case 0:
        if (pSt->Equip_item_no == main) {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_NONE;
        }
        space_num = Search_item(0);
        if (main > space_num) {
            main = space_num;
        }
        pG->Item_work[main].Id = pG->Item_boxwork[sel].Id;
        pG->Item_work[main].Num = pG->Item_boxwork[sel].Num;
        pG->Item_work[main].Size = pG->Item_boxwork[sel].Size;
        pG->Item_boxwork[sel].Id = bk_work.Id;
        pG->Item_boxwork[sel].Num = bk_work.Num;
        pG->Item_boxwork[sel].Size = bk_work.Size;
        draw_entry(0x10, pG->Item_boxwork[sel].Id);
        show_image((main >> 1) + main, pG->Item_work[main].Id);
        Sort_item();
        return;
    case 1:
        space_num = Search_item(1);
        if (space_num == 1 && pG->Item_work[main].Id == ITEM_NONE) {
        full:
            Mess_set(0xAF0010, MESS_ATTR_TABLE_SUB | MESS_ATTR_CHOICE_SOUND | MESS_ATTR_PROPORTIONAL | MESS_ATTR_HURRY,
                8, 0);
            pSt->Sub_rtn1 = 5;
            return;
        }
        if (space_num == 0) {
            goto full;
        }
        if (pSt->Equip_item_no == main) {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_NONE;
        }
        pG->Item_work[main].Id = ITEM_NONE;
        Sort_item();
        Shift_item(1);
        pG->Item_work[0].Id = pG->Item_work[1].Id = pG->Item_boxwork[sel].Id;
        pG->Item_work[0].Num = pG->Item_work[1].Num = pG->Item_boxwork[sel].Num;
        pG->Item_work[0].Size = 1;
        pG->Item_work[1].Size = 2;
        pG->Item_boxwork[sel].Id = bk_work.Id;
        pG->Item_boxwork[sel].Num = bk_work.Num;
        pG->Item_boxwork[sel].Size = bk_work.Size;
        draw_entry(0x10, pG->Item_boxwork[sel].Id);
        show_image(0, pG->Item_work[0].Id);
        show_image(1, pG->Item_work[0].Id + 0x56);
        return;
    case 2:
        if (pG->Item_work[main].Size == 2) {
            if (pSt->Equip_item_no == main || pSt->Equip_item_no == main - 1) {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_NONE;
            }
            pG->Item_work[main].Id = ITEM_NONE;
            Sort_item();
            pG->Item_work[main - 1].Id = ITEM_NONE;
            Sort_item();
        } else if (pG->Item_work[main].Size == 1) {
            if (pSt->Equip_item_no == main || pSt->Equip_item_no == main + 1) {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_NONE;
            }
            pG->Item_work[main].Id = ITEM_NONE;
            Sort_item();
            pG->Item_work[main].Id = ITEM_NONE;
            Sort_item();
        }
        space_num = Search_item(0);
        pG->Item_work[space_num].Id = pG->Item_boxwork[sel].Id;
        pG->Item_work[space_num].Num = pG->Item_boxwork[sel].Num;
        pG->Item_work[space_num].Size = pG->Item_boxwork[sel].Size;
        pG->Item_boxwork[sel].Id = bk_work.Id;
        pG->Item_boxwork[sel].Num = bk_work.Num;
        pG->Item_boxwork[sel].Size = 3;
        draw_entry(0x10, pG->Item_boxwork[sel].Id);
        show_image(space_num / 2 + space_num, pG->Item_work[space_num].Id);
        return;
    case 3:
        if (pG->Item_work[main].Size == 1) {
            if (pSt->Equip_item_no == main || pSt->Equip_item_no == main + 1) {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_NONE;
            }
            {
                u32 other;

                pG->Item_work[main].Id = pG->Item_work[other = main + 1].Id = pG->Item_boxwork[sel].Id;
                pG->Item_work[main].Num = pG->Item_work[other].Num = pG->Item_boxwork[sel].Num;
                pG->Item_work[main].Size = 1;
                pG->Item_work[other].Size = 2;
                pG->Item_boxwork[sel].Id = bk_work.Id;
                pG->Item_boxwork[sel].Num = bk_work.Num;
                pG->Item_boxwork[sel].Size = 3;
                draw_entry(0x10, pG->Item_boxwork[sel].Id);
                show_image((main >> 1) + main, pG->Item_work[main].Id);
                show_image((other >> 1) + main + 1, pG->Item_work[main].Id + 0x56);
            }
        } else {
            if (pSt->Equip_item_no == main || pSt->Equip_item_no == main - 1) {
                pSt->Equip_item_no = 0x80;
                pSt->Equip_item_id = ITEM_NONE;
            }
            {
                u32 other;

                pG->Item_work[main].Id = pG->Item_work[other = main - 1].Id = pG->Item_boxwork[sel].Id;
                pG->Item_work[main].Num = pG->Item_work[other].Num = pG->Item_boxwork[sel].Num;
                pG->Item_work[main].Size = 2;
                pG->Item_work[other].Size = 1;
                pG->Item_boxwork[sel].Id = bk_work.Id;
                pG->Item_boxwork[sel].Num = bk_work.Num;
                pG->Item_boxwork[sel].Size = 3;
                draw_entry(0x10, pG->Item_boxwork[sel].Id);
                show_image((main >> 1) + main, pG->Item_work[main].Id + 0x56);
                show_image((other >> 1) + main - 1, pG->Item_work[main].Id);
            }
        }
        return;
    }
}

/* Sets up the item box's sprites, the five item pictures and one more, the two fills and six lines, all in
   gWorkHeap, and where the box goes. */
void St_init_itembox(void) {
    static u8 Ibox_char_tbl[25][4] = {
        { 0x80, 0xF8, 0x80, 4 },
        { 0x80, 0xFC, 0x80, 3 },
        { 0x80, 0xF0, 0x4D, 4 },
        { 0x80, 0xF4, 0x4D, 3 },
        { 0x8C, 0x3C, 3, 0x98 },
        { 0x8F, 0x3C, 3, 0x98 },
        { 0x80, 0xE3, 0x27, 0xC },
        { 0x80, 0, 0x80, 0x13 },
        { 0x80, 0x14, 0x80, 0x13 },
        { 0x80, 0x28, 0x3E, 0x13 },
        { 0xBE, 0x28, 0x3E, 0x13 },
        { 0x88, 0x3C, 2, 0x8E },
        { 0x8A, 0x3C, 2, 0x8E },
        { 0x80, 0x3B, 8, 0x82 },
        { 0x80, 0xC9, 8, 6 },
        { 0x80, 0xD5, 8, 6 },
        { 0x80, 0xBE, 6, 2 },
        { 0x80, 0xBE, 6, 2 },
        { 0x80, 0xBE, 6, 2 },
        { 0x80, 0xBE, 6, 2 },
        { 0x80, 0xBE, 6, 2 },
        { 0x94, 0x4E, 0x14, 0x14 },
        { 0x94, 0x74, 0x14, 0x14 },
        { 0x80, 0xA4, 0x37, 0xC },
        { 0x90, 0x2E, 0x2F, 0xA },
    };
    TILE *pf4 = (TILE *)(gWorkHeap + 0x3B8F0);
    LINE_F2 *lf2 = (LINE_F2 *)(gWorkHeap + 0x3B910);
    POLY_FT4 *pft4 = (POLY_FT4 *)(gWorkHeap + 0x3B800);
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3B970);
    u32 i;
    u32 clut = 0;

    i = 25;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Ibox_char_tbl[i][0], Ibox_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Ibox_char_tbl[i][2], Ibox_char_tbl[i][3]);
        sp->clut = clut;
        sp->tex = &gItemboxTex;
        sp++;
    } while (i != 0);
    i = 6;
    do {
        i--;
        prim_set_uvwh_ft4(pft4, 40, (i + 1) * 30, 40, 30);
        pft4->tex = &gItemboxIconTex;
        pft4->clut = 0x200;
        prim_set_semitrans_ft4(pft4, 0);
        prim_set_rgb_ft4(pft4, 0x80, 0x80, 0x80);
        pft4++;
    } while (i != 0);
    i = 2;
    do {
        i--;
        prim_set_semitrans_rect(pf4, 0);
        prim_set_rgb_rect(pf4, 0x20, 0x20, 0x40);
        pf4++;
    } while (i != 0);
    i = 6;
    do {
        i--;
        prim_set_rgb_line(lf2, 0x80, 0x20, 0x20);
        prim_set_semitrans_line(lf2, 0);
        lf2->col.c.code = 0;
        lf2++;
    } while (i != 0);
    St.Ibox_pos_x = 7;
    St.Ibox_pos_y = 14;
}

/* The list screen's frame: its two boxes, the sprites from Ibox_pos_tbl (the five scroll marks moved by
   Ibox_sel), the row quads with their names, and its lines, all then drawn back to front. (nx written
   out: 6 instructions differ; ny: 45.) */
void St_disp_itembox(void) {
    static u8 f4_tbl[2][4] = {
        { 0x19, 0x60, 0x60, 0x60 },
        { 0x57, 0x60, 0x60, 0x60 },
    };
    static s16 Ibox_pos_tbl[25][2] = {
        { 3, 0 },
        { 3, 0x95 },
        { 0x83, 0 },
        { 0x83, 0x95 },
        { 0, 0 },
        { 0xD0, 0 },
        { 0xD3, 0 },
        { 6, 6 },
        { 6, 0x80 },
        { 0x86, 6 },
        { 0x86, 0x80 },
        { 4, 6 },
        { 0xC4, 6 },
        { 0xC7, 0xC },
        { 0xC7, 5 },
        { 0xC7, 0x8F },
        { 0xC8, 0xD },
        { 0xC8, 0xD },
        { 0xC8, 0xD },
        { 0xC8, 0xD },
        { 0xC8, 0xD },
        { 0x5E, 5 },
        { 0x5E, 0x7F },
        { 0xF8, 0 },
        { 0xFC, 1 },
    };
    TILE *pf4 = (TILE *)(gWorkHeap + 0x3B8F0);
    LINE_F2 *lf2 = (LINE_F2 *)(gWorkHeap + 0x3B910);
    POLY_FT4 *pft4 = (POLY_FT4 *)(gWorkHeap + 0x3B800);
    POLY_FT4 *first = pft4;
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3B970);
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 x = pSt->Ibox_pos_x;
    s32 y = pSt->Ibox_pos_y;
    s32 i;
    s32 add_y;
    s32 sel;
    s32 add_x;

    if (gItemboxPulseFalling != 0) {
        gItemboxPulse -= 2;
    } else {
        gItemboxPulse += 2;
    }
    if (gItemboxPulse >= 0x3F) {
        gItemboxPulse = 0x3F;
        gItemboxPulseFalling = 1;
    }
    if (gItemboxPulse <= 0) {
        gItemboxPulse = 0;
        gItemboxPulseFalling = 0;
    }
    i = 2;
    do {
        i--;
        pf4->box.s.x = x + 6;
        pf4->box.s.y = f4_tbl[i][0] + y;
        pf4->box.s.w = 0xBF;
        pf4->box.s.h = 0x29;
        prim_set_rgb_rect(pf4, f4_tbl[i][1], f4_tbl[i][2], f4_tbl[i][3]);
        pf4++;
    } while (i != 0);
    prim_set_xy0(sp, Ibox_pos_tbl[24][0] + x, Ibox_pos_tbl[24][1] + y);
    sp->tex = &gStatusCommonTex;
    sp->clut = 0xC0;
    if (pSt->Sub_rtn0 == 2) {
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
    } else {
        prim_set_rgb_sprt(sp, 0x40, 0x40, 0x40);
    }
    sp++;
    prim_set_xy0(sp, Ibox_pos_tbl[23][0] + x, Ibox_pos_tbl[23][1] + y);
    sp->tex = &gStatusPlayerTex;
    sp->clut = 0;
    sp++;
    prim_set_xy0(sp, Ibox_pos_tbl[22][0] + x, Ibox_pos_tbl[22][1] + y);
    if ((pG->Padd1 & (PADD_R | PADD_DOWN)) && pSt->Sub_rtn1 != 0) {
        prim_set_uv_sprt(sp, 0x12, 0x64);
    } else {
        prim_set_uv_sprt(sp, 0x12, 0x78);
    }
    sp++;
    prim_set_xy0(sp, Ibox_pos_tbl[21][0] + x, Ibox_pos_tbl[21][1] + y);
    if ((pG->Padd1 & (PADD_C_DOWN | PADD_UP)) && pSt->Sub_rtn1 != 0) {
        prim_set_uv_sprt(sp, 0x12, 0x3C);
    } else {
        prim_set_uv_sprt(sp, 0x12, 0x50);
    }
    sp++;
    i = 5;
    do {
        i--;
        prim_set_xy0(sp, Ibox_pos_tbl[20 - i][0] + x,
                             Ibox_pos_tbl[20 - i][1] + y + (((pSt->Ibox_sel + i) & 0x3F) << 1));
        sp++;
    } while (i != 0);
    i = 16;
    do {
        i--;
        prim_set_xy0(sp, Ibox_pos_tbl[i][0] + x, Ibox_pos_tbl[i][1] + y);
        sp++;
    } while (i != 0);
    if (pSt->Sub_rtn1 >= 2 && pSt->Sub_rtn1 < 4) {
        if (pSt->Sub_rtn1 == 2) {
            add_y = -20;
            sel = -1;
        }
        if (pSt->Sub_rtn1 == 3) {
            add_y = 100;
            sel = 5;
        }
        if (pG->Item_boxwork[(pSt->Ibox_sel + sel) & 0x3F].Size != 0) {
            prim_set_uvwh_ft4(pft4, 0x28, 0, 0x50, 0x1E);
            add_x = 0x30;
        } else {
            prim_set_uvwh_ft4(pft4, 0x28, 0, 0x28, 0x1E);
            add_x = 0x18;
        }
        prim_set_xy4_ft4(pft4, (u16)(pSt->Ibox_pos_x + 0x92),
                         (u16)(pSt->Ibox_pos_y + 0x1B + add_y + pSt->Ibox_moxe),
                         (u16)(pSt->Ibox_pos_x + add_x + 0x93),
                         (u16)(pSt->Ibox_pos_y + 0x1B + add_y + pSt->Ibox_moxe),
                         (u16)(pSt->Ibox_pos_x + 0x92),
                         (u16)(pSt->Ibox_pos_y + 0x2E + add_y + pSt->Ibox_moxe),
                         (u16)(pSt->Ibox_pos_x + add_x + 0x93),
                         (u16)(pSt->Ibox_pos_y + 0x2E + add_y + pSt->Ibox_moxe));
    } else {
        first++;
    }
    pft4++;
    {
        s32 nx;
        s32 ny;

        i = 5;
        nx = (u16)(x + 0x92);
        ny = y + 0x1D;
        do {
            i--;
            if (pG->Item_boxwork[(pSt->Ibox_sel + i) & 0x3F].Size != 0) {
                prim_set_uvwh_ft4(pft4, 0x28, (i + 1) * 30, 0x50, 0x1E);
                add_x = 0x30;
            } else {
                prim_set_uvwh_ft4(pft4, 0x28, (i + 1) * 30, 0x28, 0x1E);
                add_x = 0x18;
            }
            prim_set_xy4_ft4(pft4, nx, (u16)(y + 0x1B + i * 20 + pSt->Ibox_moxe), (u16)(x + add_x + 0x93),
                             (u16)(y + 0x1B + i * 20 + pSt->Ibox_moxe), nx,
                             (u16)(y + 0x2E + i * 20 + pSt->Ibox_moxe), (u16)(x + add_x + 0x93),
                             (u16)(y + 0x2E + i * 20 + pSt->Ibox_moxe));
            pft4++;
            if (pG->Item_boxwork[(i + pSt->Ibox_sel) & 0x3F].Id != ITEM_NONE) {
                St_disp_name(x + 7, ny + i * 20 + pSt->Ibox_moxe, 6, pG->Item_boxwork[(i + pSt->Ibox_sel) & 0x3F].Id);
            } else {
                St_disp_name(x + 7, i * 20 + ny + pSt->Ibox_moxe, 6, 100);
            }
        } while (i != 0);
    }
    prim_set_xy2_line(lf2, (u16)(x + 5), (u16)(y + 7 + (0x3F - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe),
                      (u16)(x + 0xC4), (u16)(y + 7 + (0x3F - ((pSt->Ibox_sel - 4) & 0x3F)) * 20 + pSt->Ibox_moxe));
    if ((u32)((pSt->Ibox_sel + 2) & 0x3F) < 5 || ((pSt->Ibox_sel + 2) & 0x3F) == 0x3F) {
        lf2++;
    }
    i = 2;
    do {
        i--;
        prim_set_xy2_line(lf2, (u16)(x + 5), (u16)(y + (i * 20 + 0x42)), (u16)(x + 0xC4), (u16)(y + (i * 20 + 0x42)));
        if (pSt->Sub_rtn1 != 0) {
            prim_set_rgb_line(lf2, (u8)(gItemboxPulse + 0x50), (u8)(gItemboxPulse + 0x40),
                              (u8)gItemboxPulse & 0x1F);
        } else {
            prim_set_rgb_line(lf2, 0x30, 0x20, 8);
        }
        lf2++;
    } while (i != 0);
    prim_reset_state_cache();
    do {
        pft4--;
        G.task2_gdl = prim_draw_poly_ft4(G.task2_gdl, pft4, 0);
    } while (pft4 > first);
    do {
        sp--;
        prim_reset_state_cache();
        G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
    } while (sp > (SPRT *)(gWorkHeap + 0x3B970));
    do {
        lf2--;
        G.task2_gdl = prim_draw_line_f2(G.task2_gdl, lf2);
    } while (lf2 > (LINE_F2 *)(gWorkHeap + 0x3B910));
    prim_reset_state_cache();
    do {
        pf4--;
        pf4->rgba.c.a = 0x60;
        G.pOt2 = prim_draw_fill_rect(G.pOt2, pf4);
    } while (pf4 > (TILE *)(gWorkHeap + 0x3B8F0));
}
