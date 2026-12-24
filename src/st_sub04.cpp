#include "common.h"
#include "game.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "player.h"
#include "sched.h"
#include "status.h"
#include "tm_rt.h"
#include "devmenu.h"

u16 gFilePagePictureFiles[] = {
    0x1542, 0x1543, 0x1544, 0x1545, 0x1545, 0x1543, 0x1544, 0x1546, 0x1547, 0x1545, 0x1548, 0x1549,
    0x154A, 0x154B, 0x154C, 0x154D, 0x154E, 0x154D, 0x1543, 0x154F, 0x1543, 0x1543, 0x1543, 0x1543,
    0x1543, 0,
};

/* Sets up the 80 sprites that St_disp_num writes its digits with. */
void St_init_disp_num(void) {
    SPRT *sp;
    SPRT *wall_end;
    u32 i;

    wall_end = (SPRT *)(gWorkHeap + 0x3C004);
    sp = (SPRT *)(gWorkHeap + 0x3BB64);
    if (sp < wall_end) {
        sp = wall_end;
    }
    i = 0x50;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_wh_sprt(sp, 8, 9);
        sp->tex = &gStatusCommonTex;
        sp++;
    } while (i != 0);
}

/* Draws the counts: the 13 slots from the last (slot kind 2 or past Max_item_num leave a gap), the
   equipped slot Equip_item_no (0x80: a gap), and when St_type is 1 the list at G.Item_boxwork from entry
   Ibox_sel, in print_num's four records each. */
void St_disp_num(void) {
    static s16 N_pos[][2] = {
        { 6, 24 },
        { 46, 24 },
        { 6, 54 },
        { 46, 54 },
        { 6, 84 },
        { 46, 84 },
        { 6, 114 },
        { 46, 114 },
        { 6, 144 },
        { 46, 144 },
        { 46, -14 },
        { -46, -15 },
        { -67, -18 },
        { -67, -18 },
        { -67, 2 },
        { -67, 22 },
        { -67, 42 },
        { -67, 62 },
    };
    SPRT *sp;
    SPRT *q;
    STATUS *pSt;
    ITEM_DATA *i_data;
    ITEM_WORK *i_work;
    u32 i;
    u32 per;
    u32 pps;
    s32 add;

    q = (SPRT *)(gWorkHeap + 0x3C004);
    sp = (SPRT *)(gWorkHeap + 0x3BB64);
    if (sp < q) {
        sp = q;
    }
    pSt = &St;
    i_data = Item_data_tbl;
    i = 13;
    pps = 0;
    do {
        i--;
        i_work = &G.Item_work[i];
        per = 0;
        if (i_data[i_work->Id].Item_num_col & ITEM_NUM_PERCENT) {
            per = 10;
        }
        if (i_work->Size == 2) {
            sp += 4;
        } else if (i >= G.Max_item_num) {
            sp += 4;
        } else {
            sp = print_num(sp, i_work->Num,
                           ((N_pos[i][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i][1] + pSt->Itemlist_pos_y,
                           (per << 16) | i_data[i_work->Id].Item_num_col);
        }
    } while (i != 0);
    i_work = &G.Item_work[pSt->Equip_item_no];
    if (pSt->Equip_item_no != 0x80) {
        per = 0;
        if (i_data[i_work->Id].Item_num_col & ITEM_NUM_PERCENT) {
            per = 10;
        }
        if (i_work->Size == 0) {
            pps = 0x14;
        }
        if (pSt->St_type == 1) {
            pps += 0x36;
        }
        sp = print_num(sp, i_work->Num,
                       ((N_pos[11][0] + pSt->Itemlist_pos_x + pps) << 16) + (N_pos[11][1] + pSt->Itemlist_pos_y),
                       (per << 16) | i_data[i_work->Id].Item_num_col);
    } else {
        sp += 4;
    }
    if (pSt->St_type == 1) {
        if (pSt->Sub_rtn1 == 3) {
            add = 0x52;
            i_work = &G.Item_boxwork[(pSt->Ibox_sel + 5) & 0x3F];
        }
        if (pSt->Sub_rtn1 == 2) {
            add = -0x26;
            i_work = &G.Item_boxwork[(pSt->Ibox_sel - 1) & 0x3F];
        }
        per = 0;
        if (i_data[i_work->Id].Item_num_col & ITEM_NUM_PERCENT) {
            per = 10;
        }
        if (pSt->Sub_rtn1 >= 2 && pSt->Sub_rtn1 < 4) {
            sp = print_num(sp, i_work->Num,
                           ((N_pos[i + 12][0] + pSt->Itemlist_pos_x) << 16)
                               + (pSt->Itemlist_pos_y + pSt->Ibox_moxe + add),
                           (per << 16) | i_data[i_work->Id].Item_num_col);
        }
        i = 5;
        do {
            i--;
            i_work = &G.Item_boxwork[(pSt->Ibox_sel + i) & 0x3F];
            per = 0;
            if (i_data[i_work->Id].Item_num_col & ITEM_NUM_PERCENT) {
                per = 10;
            }
            sp = print_num(sp, i_work->Num,
                           ((N_pos[i + 13][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i + 13][1] + pSt->Itemlist_pos_y
                               + pSt->Ibox_moxe,
                           (per << 16) | i_data[i_work->Id].Item_num_col);
        } while (i != 0);
    }
}

/* Draws in (0-255; 0xFF or ITEM_NUM_ENDLESS: an infinity sign, in two halves) as up to three digits at pos
   (x << 16 | y) in the four records from sp, in mode's colour; returns the record after them. */
SPRT *print_num(SPRT *sp, u32 in, u32 pos, u32 mode) {
    static u8 num[4]; /* byte 2 of the flags, then the ones, tens and hundreds digits */
    u32 offset_x = 0;
    u32 j;

    if ((mode & 0x7F) == ITEM_NUM_NONE) {
        return sp + 4;
    }
    if (in != 0xFF) {
        num[0] = mode >> 16;
        num[3] = in / 100;
        num[2] = in % 100 / 10;
        num[1] = in % 100 % 10;
    }
    if (in == 0xFF || (mode & ITEM_NUM_ENDLESS)) {
        j = 2;
        do {
            j--;
            prim_set_xy0(sp, (pos >> 16) + offset_x, pos);
            prim_set_uv_sprt(sp, 0x60 - j * 8, 0x1A);
            sp->clut = ((mode & ITEM_NUM_COL_MASK) + 2) << 5;
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
            offset_x += 7;
            sp++;
        } while (j != 0);
        sp += 2;
    } else {
        j = 4;
        do {
            j--;
            if ((num[3] != 0 || (j != 3 && (num[2] != 0 || j != 2)))
                && (num[0] != 0 || j != 0)) {
                prim_set_xy0(sp, (pos >> 16) + offset_x, pos);
                prim_set_uv_sprt(sp, num[j] * 8, 0x1A);
                sp->clut = ((mode & ITEM_NUM_COL_MASK) + 2) << 5;
                G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
                offset_x += 7;
            }
            sp++;
        } while (j != 0);
    }
    return sp;
}

/* Sets up the 3 records after the 128 at the top of the block from Cursol0_char_tbl. */
void St_init_disp_cursol0(void) {
    static u8 Cursol0_char_tbl[3][4] = {
        { 0xD0, 0, 0x16, 0x22 },
        { 0xD2, 0, 0x28, 0x22 },
        { 0xE6, 0, 0x16, 0x22 },
    };
    SPRT *sp = status_sprites() + 128;
    STATUS *pSt;
    u32 i;

    pSt = &St;
    i = 3;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Cursol0_char_tbl[i][0], Cursol0_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Cursol0_char_tbl[i][2], Cursol0_char_tbl[i][3]);
        sp->tex = &gStatusCommonTex;
        sp->clut = 0x20;
        sp++;
    } while (i != 0);
    pSt->Mcursol0 = 0;
    pSt->blink_sw0 = 0;
    pSt->blink_timer0 = 0x32;
    pSt->Add_cp_x0 = pSt->Add_cp_y0 = 0;
    pSt->X0 = pSt->Y0 = 0;
}

/* St_disp_cursol1's sibling for the 3 records St_init_disp_cursol0 set up: grey level blink_timer0,
   fixed at 0x3C while Sub_rtn1 is set, else pulsing by 3 between 0x32 and 0x79; cursor Icursol_main. */
void St_disp_cursol0(u32 type) {
    static s16 Cursol0_pos_tbl[][2] = {
        { 3, 1 },
        { 3, 1 },
        { 0x19, 1 },
        { 3, 1 },
        { 0x19, 1 },
        { 0x41, 1 },
        { 0xFFDB, 1 },
        { 0xFFF1, 1 },
        { 0x19, 1 },
    };
    SPRT *sp = status_sprites() + 128;
    STATUS *pSt;
    u32 i;
    u32 x;
    u32 y;

    i = 3;
    pSt = &St;
    type *= 3;
    x = pSt->Itemlist_pos_x + pSt->X0;
    y = pSt->Itemlist_pos_y + pSt->Y0;
    if (pSt->Sub_rtn1 != 0) {
        pSt->blink_timer0 = 0x3C;
    } else if (pSt->blink_sw0 != 0) {
        if (pSt->blink_timer0 < 0x32) {
            pSt->blink_sw0 = 0;
        }
        pSt->blink_timer0 -= 3;
    } else {
        if (pSt->blink_timer0 >= 0x79) {
            pSt->blink_sw0 = 1;
        }
        pSt->blink_timer0 += 3;
    }
    if (pSt->Icursol_main == 10) {
        x += 0x28;
        y -= 0x26;
    } else {
        x += (pSt->Icursol_main % 2) * 40;
        y += (pSt->Icursol_main / 2) * 30;
    }
    do {
        i--;
        prim_set_xy0(sp, Cursol0_pos_tbl[i + type][0] + x, Cursol0_pos_tbl[i + type][1] + y);
        prim_set_rgb_sprt(sp, pSt->blink_timer0, pSt->blink_timer0, pSt->blink_timer0);
        prim_reset_state_cache();
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp++;
    } while (i != 0);
}

/* Sets up the 2 records after the 131 at the top of the block from Cursol1_char_tbl. */
void St_init_disp_cursol1(void) {
    static u8 Cursol1_char_tbl[3][4] = {
        { 0xA0, 0, 0x16, 0x1E },
        { 0xB4, 0, 0x16, 0x1E },
        { 0xEC, 0x24, 0x14, 0x14 },
    };
    SPRT *sp = status_sprites() + 131;
    STATUS *pSt;
    u32 i;

    pSt = &St;
    i = 2;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Cursol1_char_tbl[i][0], Cursol1_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Cursol1_char_tbl[i][2], Cursol1_char_tbl[i][3]);
        sp->tex = &gStatusCommonTex;
        sp->clut = 0x20;
        sp++;
    } while (i != 0);
    pSt->blink_sw1 = 0;
    pSt->blink_timer1 = 0x50;
    pSt->Add_cp_x1 = pSt->Add_cp_y1 = 0;
    pSt->X1 = pSt->Y1 = 0;
    pSt->Mcursol1 = pSt->Mcursol0;
}

/* Places the 2 records St_init_disp_cursol1 set up at Cursol1_pos_tbl[type * 3 ..] beside
   X1/Y1 (by the cursor Icursol_sub), their grey level blink_timer1 pulsing by 3 between 0x46 and 0x7D. */
void St_disp_cursol1(u32 type) {
    static s16 Cursol1_pos_tbl[][2] = {
        { 5, 3 },
        { 0x19, 3 },
        { 0xF, 8 },
        { 5, 3 },
        { 0x41, 3 },
        { 0x23, 8 },
        { 0xFFDD, 3 },
        { 0x19, 3 },
        { 0xFFFB, 8 },
    };
    SPRT *sp = status_sprites() + 131;
    STATUS *pSt;
    u32 i;
    u32 x;
    u32 y;

    i = 2;
    pSt = &St;
    type *= 3;
    x = pSt->Itemlist_pos_x + pSt->X1;
    y = pSt->Itemlist_pos_y + pSt->Y1;
    if (pSt->blink_sw1 != 0) {
        if (pSt->blink_timer1 < 0x46) {
            pSt->blink_sw1 = 0;
        }
        pSt->blink_timer1 -= 3;
    } else {
        if (pSt->blink_timer1 >= 0x7D) {
            pSt->blink_sw1 = 1;
        }
        pSt->blink_timer1 += 3;
    }
    if (pSt->Icursol_sub == 10) {
        x += 0x28;
        y -= 0x26;
    } else {
        x += (pSt->Icursol_sub % 2) * 40;
        y += (pSt->Icursol_sub / 2) * 30;
    }
    do {
        i--;
        prim_set_xy0(sp, Cursol1_pos_tbl[i + type][0] + x, Cursol1_pos_tbl[i + type][1] + y);
        prim_set_rgb_sprt(sp, pSt->blink_timer1, pSt->blink_timer1, pSt->blink_timer1);
        prim_reset_state_cache();
        G.pOt2 = prim_draw_sprt(G.pOt2, sp, 0, 0);
        sp++;
    } while (i != 0);
}

/* Sets up 13 records at + 0x3BA28 from Face_char_tbl (its first three u/v by the
   player's Id) and 10 at + 0x3BB2C from Face_subchar_tbl. */
void St_init_disp_face(void) {
    static u8 Face_char_tbl[13][4] = {
        { 0x80, 0xC8, 0x27, 0xA },
        { 0x80, 0xD6, 0x27, 0x14 },
        { 0x80, 0xEB, 0x27, 0x14 },
        { 0xB8, 0xA4, 0x27, 4 },
        { 0xB8, 0xA8, 0x27, 2 },
        { 0xB8, 0xAB, 0x27, 4 },
        { 0xEA, 0x5C, 4, 0x3B },
        { 0xEA, 0x98, 4, 0x3B },
        { 0xEB, 0xF2, 0x10, 0xE },
        { 0xEB, 0xF2, 0x10, 0xE },
        { 0xEB, 0xF2, 0x10, 0xE },
        { 0xB8, 0xB2, 7, 7 },
        { 0xB8, 0xB2, 7, 7 },
    };
    static u8 Face_subchar_tbl[10][4] = {
        { 0x2C, 0xC8, 0x27, 0xA },
        { 0x2C, 0xD6, 0x27, 0x28 },
        { 0xB8, 0xA4, 0x27, 4 },
        { 0xB8, 0xA8, 0x27, 2 },
        { 0xB8, 0xAB, 0x27, 4 },
        { 0xEA, 0x5C, 4, 0x3B },
        { 0xEA, 0x98, 4, 0x3B },
        { 0xEB, 0xF2, 0x10, 0xE },
        { 0xEB, 0xF2, 0x10, 0xE },
        { 0xEB, 0xF2, 0x10, 0xE },
    };
    SPRT *sp;
    u32 i;

    sp = (SPRT *)(gWorkHeap + 0x3BA28);
    i = 13;
    if (G.Player.Id == 13) {
        Face_char_tbl[0][0] = 0x2A;
        Face_char_tbl[1][0] = Face_char_tbl[2][0] = 0;
        Face_char_tbl[0][1] = Face_char_tbl[1][1] = Face_char_tbl[2][1] = 0xB4;
    } else {
        if (G.Player.Id >= 14) {
            Face_char_tbl[0][0] = Face_char_tbl[1][0] = Face_char_tbl[2][0] = 0x2C;
        } else if (G.Player.Id == 12) {
            Face_char_tbl[0][0] = Face_char_tbl[1][0] = Face_char_tbl[2][0] = 0x58;
        } else {
            Face_char_tbl[0][0] = Face_char_tbl[1][0] = Face_char_tbl[2][0] = 0;
        }
        Face_char_tbl[0][1] = 0xC8;
        Face_char_tbl[1][1] = 0xD6;
        Face_char_tbl[2][1] = 0xEB;
    }
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Face_char_tbl[i][0], Face_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Face_char_tbl[i][2], Face_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    sp = (SPRT *)(gWorkHeap + 0x3BB2C);
    i = 10;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Face_subchar_tbl[i][0], Face_subchar_tbl[i][1]);
        prim_set_wh_sprt(sp, Face_subchar_tbl[i][2], Face_subchar_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
}

/* Places the 13 records at + 0x3BA28 from Face_pos_tbl and, when St_type is 0 and there is a partner
   (STATUS_PARTNER), the 10 at + 0x3BB2C from Face_subpos_tbl, each list back to front; the last four and three of them
   with the gStatusPlayerTex image, clut 0x400. */
void St_disp_face(void) {
    static s16 Face_pos_tbl[][2] = {
        { 4, 4 },
        { 4, 0xF },
        { 4, 0x23 },
        { 4, 0 },
        { 4, 0xE },
        { 4, 0x37 },
        { 0, 0 },
        { 0x2A, 0 },
        { 0xFFF0, 0 },
        { 0xFFF0, 0x10 },
        { 0xFFF0, 0x20 },
        { 0x2E, 0x10 },
        { 0x2E, 0x2C },
    };
    static s16 Face_subpos_tbl[][2] = {
        { 4, 0x65 },
        { 4, 0x3B },
        { 4, 0x38 },
        { 4, 0x63 },
        { 4, 0x6F },
        { 0, 0x38 },
        { 0x2A, 0x38 },
        { 0xFFF0, 0x4A },
        { 0xFFF0, 0x58 },
        { 0xFFF0, 0x66 },
    };
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3BA28);
    SPRT *sps = (SPRT *)(gWorkHeap + 0x3BB2C);
    u32 i;
    u32 j;
    u32 x;
    u32 y;
    u32 x1;
    u32 y1;

    i = 13;
    j = 10;
    x = St.Status_pos_x - 0x33;
    x1 = St.Sub_pos_x + x;
    y = St.Status_pos_y - 0xD;
    y1 = St.Sub_pos_y + y + 6;
    do {
        i--;
        prim_set_xy0(sp, Face_pos_tbl[i][0] + x, Face_pos_tbl[i][1] + y);
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp++;
    } while (i >= 4);
    if (St.St_type == 0 && (G.Status_flg & STATUS_PARTNER)) {
        do {
            j--;
            prim_set_xy0(sps, Face_subpos_tbl[j][0] + x1, Face_subpos_tbl[j][1] + y1);
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sps, 0, 0);
            sps++;
        } while (j >= 3);
    }
    do {
        i--;
        prim_set_xy0(sp, Face_pos_tbl[i][0] + x, Face_pos_tbl[i][1] + y);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0x400;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp++;
    } while (i != 0);
    if (St.St_type == 0 && (G.Status_flg & STATUS_PARTNER)) {
        do {
            j--;
            prim_set_xy0(sps, Face_subpos_tbl[j][0] + x1, Face_subpos_tbl[j][1] + y1);
            sps->tex = &gStatusPlayerTex;
            sps->clut = 0x400;
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sps, 0, 0);
            sps++;
        } while (j != 0);
    }
}

/* Sets up the 17 records after the 94 at the top of the block from Message_char_tbl. */
void St_init_disp_message(void) {
    static u8 Message_char_tbl[17][4] = {
        { 0x80, 0x93, 0x53, 4 },
        { 0x80, 0x58, 0x80, 4 },
        { 0x80, 0x97, 0x53, 4 },
        { 0x80, 0x54, 0x80, 4 },
        { 0xFB, 0x5C, 5, 0x1A },
        { 0xFB, 0x97, 5, 0x17 },
        { 0xFB, 0xAE, 5, 0x1A },
        { 0xFB, 0xE9, 5, 0x17 },
        { 0xEB, 0xF2, 8, 0xE },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
    };
    SPRT *sp = status_sprites() + 94;
    STATUS *pSt;
    u32 i;

    pSt = &St;
    i = 17;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Message_char_tbl[i][0], Message_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Message_char_tbl[i][2], Message_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    pSt->Message_pos_x = 7;
    pSt->Message_pos_y = 0xAA;
}

/* Places the 17 records after the 94 at the top of the block at Message_pos_tbl + Message_pos_x/y. */
void St_disp_message(void) {
    static s16 Message_pos_tbl[17][2] = {
        { 0, 0 },
        { 0x53, 0 },
        { 0, 0x35 },
        { 0x53, 0x35 },
        { 0, 4 },
        { 0, 0x1E },
        { 0xCE, 4 },
        { 0xCE, 0x1E },
        { 0xD3, 0x28 },
        { 0xDB, 0x2A },
        { 0xEB, 0x2A },
        { 0xFB, 0x2A },
        { 0x10B, 0x2A },
        { 0x11B, 0x2A },
        { 0x12B, 0x2A },
        { 0x13B, 0x2A },
        { 0x14B, 0x2A },
    };
    SPRT *sp = status_sprites() + 94;
    u32 i;
    u32 x;
    u32 y;

    i = 17;
    x = St.Message_pos_x;
    y = St.Message_pos_y;
    do {
        i--;
        prim_set_xy0(sp, Message_pos_tbl[i][0] + x, Message_pos_tbl[i][1] + y);
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp++;
    } while (i != 0);
}

/* Sets up 6 (17 with type) records from gWorkHeap + 0x3BBF4 from Frame_char_tbl. */
void St_init_disp_frame(u32 type) {
    static u8 Frame_char_tbl[17][4] = {
        { 0x80, 0x93, 0x53, 4 },
        { 0x80, 0x48, 0x80, 0xC },
        { 0x80, 0x97, 0x53, 4 },
        { 0x80, 0x54, 0x80, 4 },
        { 0xFB, 0x5C, 5, 0x52 },
        { 0xFB, 0xAE, 5, 0x52 },
        { 0xFB, 0x5C, 5, 0x3B },
        { 0xFB, 0xAE, 5, 0x3B },
        { 0xEB, 0xF2, 8, 0xE },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
        { 0xD0, 0x9B, 0x10, 9 },
    };
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3BBF4);
    u32 i = 6;
    STATUS *pSt = &St;

    if (type != 0) {
        i = 17;
    }
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Frame_char_tbl[i][0], Frame_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Frame_char_tbl[i][2], Frame_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    pSt->Frame_pos_x = 7;
    pSt->Frame_pos_y = 78;
}

/* Places the records St_init_disp_frame set up at Frame_pos_tbl + Frame_pos_x/y. */
void St_disp_frame(u32 type) {
    static s16 Frame_pos_tbl[17][2] = {
        { 0, 0 },
        { 0x53, 0xFFF8 },
        { 0, 0x55 },
        { 0x53, 0x55 },
        { 0, 4 },
        { 0xCE, 4 },
        { 0, 0x56 },
        { 0xCE, 0x56 },
        { 0xD3, 0x84 },
        { 0xDB, 0x86 },
        { 0xEB, 0x86 },
        { 0xFB, 0x86 },
        { 0x10B, 0x86 },
        { 0x11B, 0x86 },
        { 0x12B, 0x86 },
        { 0x13B, 0x86 },
        { 0x14B, 0x86 },
    };
    SPRT *sp;
    u32 i;
    u32 x;
    u32 y;

    prim_reset_state_cache();
    sp = (SPRT *)(gWorkHeap + 0x3BBF4);
    x = St.Frame_pos_x;
    y = St.Frame_pos_y;
    i = 6;
    if (type != 0) {
        i = 17;
        Frame_pos_tbl[3][1] = 0x91;
        Frame_pos_tbl[2][1] = 0x91;
    } else {
        Frame_pos_tbl[3][1] = 0x55;
        Frame_pos_tbl[2][1] = 0x55;
    }
    do {
        i--;
        prim_set_xy0(sp, Frame_pos_tbl[i][0] + x, Frame_pos_tbl[i][1] + y);
        G.task1_gdl = prim_draw_sprt(G.task1_gdl, sp, 0, 0);
        sp++;
    } while (i != 0);
}

/* Sets up the 8 records after the 111 at the top of the block from Menu0_char_tbl. */
void St_init_disp_menu0(void) {
    static u8 Menu0_char_tbl[8][4] = {
        { 0, 0x2E, 0x2F, 0xA },
        { 0x30, 0x2E, 0x2F, 0xA },
        { 0x60, 0x2E, 0x2F, 0xA },
        { 0x90, 0x2E, 0x2F, 0xA },
        { 0x80, 0xA4, 0x34, 0xC },
        { 0x83, 0xA4, 0x31, 0xC },
        { 0x83, 0xA4, 0x31, 0xC },
        { 0x83, 0xA4, 0x34, 0xC },
    };
    SPRT *sp = status_sprites() + 111;
    STATUS *pSt;
    u32 i;

    pSt = &St;
    i = 8;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Menu0_char_tbl[i][0], Menu0_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Menu0_char_tbl[i][2], Menu0_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    pSt->Menu0_pos_x = 0x3B;
    pSt->Menu0_pos_y = 0x10;
    pSt->Mcursol0 = 2;
}

/* Places the 8 records St_init_disp_menu0 set up at Menu0_pos_tbl + Menu0_pos_x/y, the last
   5 also coloured (the Mcursol0 one lit unless St_type is set), then hands them out back to front. */
void St_disp_menu0(void) {
    static s16 Menu0_pos_tbl[8][2] = {
        { 0x35, 1 },
        { 0x66, 1 },
        { 0x97, 1 },
        { 0xC8, 1 },
        { 0x31, 0 },
        { 0x65, 0 },
        { 0x96, 0 },
        { 0xC7, 0 },
    };
    SPRT *sp = status_sprites() + 111;
    u32 x;
    u32 y;
    u32 i;

    i = 8;
    x = St.Menu0_pos_x;
    y = St.Menu0_pos_y;
    do {
        i--;
        prim_set_xy0(sp, Menu0_pos_tbl[i][0] + x, Menu0_pos_tbl[i][1] + y);
        sp++;
    } while (i >= 5);
    do {
        i--;
        if (St.St_type == 0 && St.Mcursol0 == i) {
            if (St.Sub_rtn0 >= 3) {
                prim_set_rgb_sprt(sp, 0x80, 0x40, 0x40);
            } else {
                prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            }
        } else {
            prim_set_rgb_sprt(sp, 0x28, 0x28, 0x28);
        }
        prim_set_xy0(sp, Menu0_pos_tbl[i][0] + x, Menu0_pos_tbl[i][1] + y);
        sp->tex = &gStatusCommonTex;
        sp->clut = 0xC0;
        sp++;
    } while (i != 0);
    do {
        sp--;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    } while (status_sprites() + 111 < sp);
}

/* Sets up the 8 (9 with wtype) records St_disp_menu1 places, from Menu1_char_tbl (two
   of its entries by ctype, MENU1_). */
void St_init_disp_menu1(u32 ctype, u32 wtype) {
    static u8 Menu1_char_tbl[9][4] = {
        { 0xC0, 0x38, 0x30, 0x10 },
        { 0x90, 0x38, 0x30, 0x10 },
        { 0x60, 0x38, 0x30, 0x10 },
        { 0x30, 0x38, 0x30, 0x10 },
        { 0x80, 0xB0, 0x38, 0xD },
        { 0x80, 0xBD, 0x38, 0x15 },
        { 0x80, 0xBD, 0x38, 0x15 },
        { 0x80, 0xBD, 0x38, 0x15 },
        { 0x80, 0xBD, 0x38, 0x15 },
    };
    SPRT *sp = status_sprites() + 119;
    STATUS *pSt;
    u32 clut;
    u32 i;

    clut = 0;
    i = 8;
    pSt = &St;
    if (wtype != 0) {
        i = 9;
    }
    if (ctype & MENU1_WEAPON) {
        Menu1_char_tbl[3][0] = 0;
    } else {
        Menu1_char_tbl[3][0] = 0x30;
    }
    if (ctype & MENU1_SINGLE_SHOT) {
        Menu1_char_tbl[0][0] = 0x68;
        Menu1_char_tbl[0][1] = 0x13;
    } else {
        Menu1_char_tbl[0][0] = 0xC0;
        Menu1_char_tbl[0][1] = 0x38;
    }
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Menu1_char_tbl[i][0], Menu1_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Menu1_char_tbl[i][2], Menu1_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = clut;
        sp++;
    } while (i >= 5);
    clut = 0;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        if (i == pSt->Mcursol1) {
            prim_set_rgb_sprt(sp, 0x40, 0x40, 0x80);
        } else {
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        }
        prim_set_uv_sprt(sp, Menu1_char_tbl[i][0], Menu1_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Menu1_char_tbl[i][2], Menu1_char_tbl[i][3]);
        sp->tex = &gStatusCommonTex;
        sp->clut = clut;
        sp++;
    } while (i != 0);
    pSt->Menu1_pos_x = 0xA2;
    pSt->Menu1_pos_y = 0x46;
    pSt->Mcursol1 = 3;
}

/* Places the 8 (9 with wtype) records after the 119 at the top of the block at Menu1_pos_tbl
   + Menu1_pos_x/y, the last 5 also set up (the Mcursol1 one darker), then hands them out back to front. */
void St_disp_menu1(u32 wtype) {
    static s16 Menu1_pos_tbl[9][2] = {
        { 4, 0x4D },
        { 4, 0x38 },
        { 4, 0x23 },
        { 4, 0xE },
        { 0, 0 },
        { 0, 0xD },
        { 0, 0x22 },
        { 0, 0x37 },
        { 0, 0x4C },
    };
    SPRT *sp = status_sprites() + 119;
    u32 x;
    u32 y;
    u32 cursol;
    u32 i;

    x = St.Menu1_pos_x;
    y = St.Menu1_pos_y;
    cursol = St.Mcursol1;
    prim_reset_state_cache();
    if (wtype != 0) {
        Menu1_pos_tbl[0][1] = 0x4D;
        i = 9;
    } else {
        Menu1_pos_tbl[0][1] = 0x38;
        i = 8;
    }
    do {
        i--;
        prim_set_xy0(sp, Menu1_pos_tbl[i][0] + x, Menu1_pos_tbl[i][1] + y);
        sp++;
    } while (i >= 5);
    do {
        i--;
        if (i == cursol) {
            prim_set_rgb_sprt(sp, 0x40, 0x40, 0x80);
        } else {
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        }
        prim_set_xy0(sp, Menu1_pos_tbl[i][0] + x, Menu1_pos_tbl[i][1] + y);
        sp->tex = &gStatusCommonTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    do {
        sp--;
        G.task1_gdl = prim_draw_sprt(G.task1_gdl, sp, 0, 0);
    } while (status_sprites() + 119 < sp);
}

/* Sets up the 7 records after the 87 at the top of the block from Itemlist_char_tbl, whose
   first v is 0x1E for a player Id below 0xE and 0x3C from it. */
void St_init_disp_itemlist(void) {
    static u8 Itemlist_char_tbl[7][4] = {
        { 0x50, 0x1E, 0x28, 0x1E },
        { 0, 0, 0x50, 0x3C },
        { 0x80, 0xD3, 0x32, 0x29 },
        { 0x80, 0x8C, 0x5A, 3 },
        { 0x80, 0x8F, 0x5A, 4 },
        { 0xF1, 0x5C, 5, 0x96 },
        { 0xF6, 0x5C, 5, 0x96 },
    };
    SPRT *sp = status_sprites() + 87;
    STATUS *pSt;
    u32 i;

    i = 7;
    pSt = &St;
    if (G.Player.Id >= 0xE) {
        Itemlist_char_tbl[0][1] = 0x3C;
    } else {
        Itemlist_char_tbl[0][1] = 0x1E;
    }
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Itemlist_char_tbl[i][0], Itemlist_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Itemlist_char_tbl[i][2], Itemlist_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    pSt->Itemlist_pos_x = 0xDC;
    pSt->Itemlist_pos_y = 0x46;
}

/* Draws the item list: its frame, as tall as Max_item_num slots, the pictures of the items in it, and that of the
   item in slot 10 above. The item box (St_type 1) leaves one piece of the frame out. */
void St_disp_itemlist(void) {
    static s16 Itemlist_pos_tbl[7][2] = {
        { 0x2D, 0xFFDD },
        { 5, 3 },
        { 0x28, 0xFFD7 },
        { 0, 0 },
        { 0, 0x99 },
        { 0, 3 },
        { 0x55, 3 },
    };
    SPRT *sp = status_sprites() + 87;
    u32 x;
    u32 y;
    u32 max;
    u32 i;

    i = 7;
    x = St.Itemlist_pos_x;
    max = G.Max_item_num;
    y = St.Itemlist_pos_y;
    Itemlist_pos_tbl[4][1] = (max - 6) * 15 + 0x5D;
    do {
        i--;
        prim_set_wh_sprt(sp, 5, (max >> 1) * 30);
        prim_set_xy0(sp, Itemlist_pos_tbl[i][0] + x, Itemlist_pos_tbl[i][1] + y);
        prim_reset_state_cache();
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp++;
    } while (i >= 6);
    do {
        i--;
        prim_set_xy0(sp, Itemlist_pos_tbl[i][0] + x, Itemlist_pos_tbl[i][1] + y);
        if (St.St_type != 1 || i != 2) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        }
        sp++;
    } while (i >= 3);
    do {
        i--;
        prim_set_xy0(sp, Itemlist_pos_tbl[i][0] + x, Itemlist_pos_tbl[i][1] + y);
        if (i != 0) {
            prim_set_wh_sprt(sp, 0x50, (max >> 1) * 30);
        } else {
            if (G.Item_work[10].Id == ITEM_VACCINE) {
                prim_set_uv_sprt(sp, 0x50, 0x5A);
            }
            if (G.Item_work[10].Id == ITEM_G_VIRUS) {
                prim_set_uv_sprt(sp, 0x50, 0x78);
            }
        }
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0x200;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp++;
    } while (i != 0);
}

/* Sets up the seven sprites of the equipped item's box, for St_disp_equip. */
void St_init_disp_equip(void) {
    static u8 Equip_char_tbl[7][4] = {
        { 0, 0, 0x28, 0x1E },
        { 0, 0x96, 0x50, 0x1E },
        { 0x80, 0x9B, 0x50, 3 },
        { 0x80, 0x9E, 0x50, 6 },
        { 0xDB, 0xA4, 5, 0x27 },
        { 0xE0, 0xA4, 5, 0x27 },
        { 0xB2, 0xD3, 0xB, 0x27 },
    };
    SPRT *sp = status_sprites() + 80;
    u32 i;

    i = 7;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, Equip_char_tbl[i][0], Equip_char_tbl[i][1]);
        prim_set_wh_sprt(sp, Equip_char_tbl[i][2], Equip_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
}

/* Draws the box of the equipped item with its picture, one or two slots wide; no picture when nothing is equipped
   (Equip_item_no 0x80). */
void St_disp_equip(void) {
    static s16 Equip_pos_tbl[][2] = {
        { 5, 6 },
        { 5, 6 },
        { 5, 0x24 },
        { 5, 0 },
        { 0, 0 },
        { 0x55, 0 },
        { 0xFFF9, 0 },
    };
    SPRT *sp;
    STATUS *pSt;
    u32 x;
    u32 y;
    u16 n;
    u32 i;
    SPRT *r;
    u32 size;
    u32 equip_no;

    sp = status_sprites() + 80;
    i = 7;
    pSt = &St;
    equip_no = pSt->Equip_item_no;
    y = pSt->Itemlist_pos_y - 0x29;
    size = G.Item_work[equip_no].Size;
    x = pSt->Itemlist_pos_x - 0x34;
    if (pSt->St_type == 1) {
        i = 6;
        x = pSt->Itemlist_pos_x;
        sp++;
    }
    n = i;
    do {
        i--;
        prim_set_xy0(sp++, Equip_pos_tbl[i][0] + x, Equip_pos_tbl[i][1] + y);
    } while (i >= 3);
    r = sp;
    do {
        n--;
        r--;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, r, 0, 0);
    } while (n >= 3);
    prim_set_xy0(sp, Equip_pos_tbl[1][0] + x, Equip_pos_tbl[1][1] + y);
    sp->tex = &gStatusPlayerTex;
    sp->clut = 0x200;
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    sp++;
    if (size != 0) {
        prim_set_xy0(sp, Equip_pos_tbl[0][0] + x, Equip_pos_tbl[0][1] + y);
        prim_set_wh_sprt(sp, 0x50, 0x1E);
        if (size == 2) {
            equip_no -= 1;
        }
    } else {
        prim_set_xy0(sp, Equip_pos_tbl[0][0] + x + 0x14, Equip_pos_tbl[0][1] + y);
        prim_set_wh_sprt(sp, 0x28, 0x1E);
    }
    prim_set_uv_sprt(sp, (equip_no & 1) * 0x28, (equip_no >> 1) * 0x1E);
    sp->tex = &gStatusPlayerTex;
    sp->clut = 0x200;
    if (pSt->Equip_item_no != 0x80) {
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    }
}

/* Sets up the 35 tiles, 0x30 square, that the screens' background is made of. */
void St_init_disp_wall(void) {
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3BD48);
    u32 i;

    i = 35;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, 0x50, 0x96);
        prim_set_wh_sprt(sp, 0x30, 0x30);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0x200;
        sp++;
    } while (i != 0);
}

/* Places the 35 records from gWorkHeap + 0x3BD48 on a 7 x 5 grid of 0x30 steps. */
void St_disp_wall(void) {
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3BD48);
    u32 i;
    u32 j;

    i = 5;
    do {
        i--;
        j = 7;
        do {
            j--;
            prim_set_xy0(sp, j * 0x30, i * 0x30);
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
            sp++;
        } while (j != 0);
    } while (i != 0);
}

u8 Ecg_col_tbl[][6] = {
    { 0x20, 0xFF, 0x20, 1, 8, 1 },
    { 0xFF, 0xFF, 0x20, 8, 8, 1 },
    { 0xFF, 0x80, 0x20, 8, 4, 1 },
    { 0xFF, 0x20, 0x20, 8, 1, 1 },
    { 0xFF, 0x20, 0xFF, 8, 1, 8 },
};

EcgLine *Ecg_line_tbl[] = {
    Ecg_normal_tbl,
    Ecg_caution0_tbl,
    Ecg_caution1_tbl,
    Ecg_danger_tbl,
    Ecg_poison_tbl,
};

/* Sets up two records at + 0x3B800 from ECG_char_tbl and the 32 after them. */
void St_init_disp_ECG(void) {
    static u8 ECG_char_tbl[2][4] = {
        { 0x80, 0x5C, 0x63, 0x2E },
        { 0x80, 0, 0x2E, 0xB },
    };
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3B800);
    STATUS *pSt = &St;
    LINE_F2 *lf2 = (LINE_F2 *)(gWorkHeap + 0x3B828);
    u32 i;

    i = 2;
    do {
        i--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, ECG_char_tbl[i][0], ECG_char_tbl[i][1]);
        prim_set_wh_sprt(sp, ECG_char_tbl[i][2], ECG_char_tbl[i][3]);
        sp->tex = &gStatusPlayerTex;
        sp->clut = 0;
        sp++;
    } while (i != 0);
    i = 32;
    do {
        prim_set_semitrans_line(lf2, 1);
        prim_set_rgb_line(lf2, 0x80, 0x80, 0x80);
        lf2->col.c.code = PRIM_BLEND_ALPHA;
        i--;
        lf2++;
    } while (i != 0);
    pSt->Heal_x = 10;
    pSt->Cure_y = 0x46;
    pSt->Status_pos_x = 0x3A;
    pSt->Ecg_x = 0;
    pSt->Recover_type = pSt->Ecg_rtn = 0;
    pSt->Status_pos_y = 0x1D;
}

/* One frame of the status panel: up to 32 lines by Recover_type (0 the live trace from
   Ecg_line_tbl[type], 1 a green and 3 a yellow sweep along Heal_x, 2 a blue one along Cure_y), then
   the panel's records and the lines drawn back to front. */
void St_disp_ECG(u32 type) {
    u32 i = 32;
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3B800);
    LINE_F2 *lf2 = (LINE_F2 *)(gWorkHeap + 0x3B828);
    STATUS *pSt = &St;
    EcgLine *pTbl = Ecg_line_tbl[type];
    s32 tbl;
    s16 y;

    pSt->Ecg_x = (pSt->Ecg_x + 1) & 0x7F;
    switch (pSt->Recover_type) {
    case 0:
        do {
            i--;
            tbl = pSt->Ecg_x - i;
            if (tbl >= 0 && tbl < 0x50) {
                lf2->col.c.r = Ecg_col_tbl[type][0] - Ecg_col_tbl[type][3] * i;
                lf2->col.c.g = Ecg_col_tbl[type][1] - Ecg_col_tbl[type][4] * i;
                lf2->col.c.b = Ecg_col_tbl[type][2] - Ecg_col_tbl[type][5] * i;
                lf2->x1 = lf2->x0 = pSt->Status_pos_x + (tbl + 0xC);
                y = pSt->Status_pos_y + 2;
                lf2->y0 = pTbl[tbl].Y + y;
                lf2->y1 = lf2->y0 + pTbl[tbl].H;
                lf2++;
            }
        } while (i != 0);
        break;
    case 1:
        if (pSt->Ecg_rtn != 0) {
            pSt->Heal_x = 10;
            pSt->Ecg_x = pSt->Ecg_rtn = pSt->Recover_type = 0;
        } else {
            pSt->Heal_x += 3;
            do {
                i--;
                tbl = pSt->Heal_x - i;
                if (tbl > 0xA && tbl < 0x5D) {
                    lf2->col.c.r = 0x10;
                    lf2->col.c.g = -i * 8 + 0xFF;
                    lf2->col.c.b = 0x10;
                    lf2->x0 = lf2->x1 = pSt->Status_pos_x + tbl;
                    lf2->y0 = pSt->Status_pos_y + 4;
                    lf2->y1 = pSt->Status_pos_y + 0x23;
                    lf2++;
                }
            } while (i != 0);
            if (pSt->Heal_x > 0x80) {
                pSt->Ecg_rtn = 1;
            }
        }
        break;
    case 2:
        if (pSt->Ecg_rtn != 0) {
            pSt->Cure_y = 0x46;
            pSt->Ecg_x = pSt->Ecg_rtn = pSt->Recover_type = 0;
        } else {
            pSt->Cure_y -= 3;
            do {
                i--;
                tbl = pSt->Cure_y - i;
                if (tbl > 2 && tbl < 0x24) {
                    lf2->col.c.r = lf2->col.c.g = 0x10;
                    lf2->col.c.b = i * 8;
                    lf2->x0 = pSt->Status_pos_x + 0xB;
                    lf2->x1 = pSt->Status_pos_x + 0x5C;
                    lf2->y0 = lf2->y1 = pSt->Status_pos_y + tbl;
                    lf2++;
                }
            } while (i != 0);
            if (pSt->Cure_y < -0x14) {
                pSt->Ecg_rtn = 1;
            }
        }
        break;
    case 3:
        if (pSt->Ecg_rtn != 0) {
            pSt->Heal_x = 10;
            pSt->Ecg_x = pSt->Ecg_rtn = pSt->Recover_type = 0;
        } else {
            pSt->Heal_x += 3;
            do {
                i--;
                tbl = pSt->Heal_x - i;
                if (tbl > 0xA && tbl < 0x5D) {
                    lf2->col.c.g = lf2->col.c.r = -i * 8 + 0xFF;
                    lf2->col.c.b = 0x10;
                    lf2->x0 = lf2->x1 = pSt->Status_pos_x + tbl;
                    lf2->y0 = pSt->Status_pos_y + 4;
                    lf2->y1 = pSt->Status_pos_y + 0x23;
                    lf2++;
                }
            } while (i != 0);
            if (pSt->Heal_x > 0x80) {
                pSt->Ecg_rtn = 1;
            }
        }
        break;
    }
    prim_set_uv_sprt(sp, type * 46, 0x23);
    prim_set_xy0(sp, pSt->Status_pos_x + 0x2F, pSt->Status_pos_y + 0x19);
    sp->tex = &gStatusCommonTex;
    sp->clut = 0x20;
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    sp++;
    prim_set_xy0(sp, pSt->Status_pos_x + 2, pSt->Status_pos_y);
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    do {
        sp--;
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    } while (sp > (SPRT *)(gWorkHeap + 0x3B814));
    while (lf2 > (LINE_F2 *)(gWorkHeap + 0x3B828)) {
        lf2--;
        G.task2_gdl = prim_draw_line_f2(G.task2_gdl, lf2);
    }
}

/* Two records at + 0x3FB00 (and with type, two at + 0x3F800 and 16 more after the first two, in
   pairs from Itemget_char[7] down to [0]). */
void St_init_disp_itp(u32 type) {
    static u8 Itemget_char[8][4] = {
        { 0x3E, 0xC9, 0x1B, 0x14 },
        { 0x3E, 0xDD, 0x1B, 0x14 },
        { 0x5A, 0xDA, 7, 0x13 },
        { 0x5A, 0xDA, 7, 0x13 },
        { 0x5A, 0xDA, 7, 0x13 },
        { 0x5A, 0xDA, 7, 0x13 },
        { 0x5A, 0xDA, 7, 0x13 },
        { 0x62, 0xDA, 0xC, 0x13 },
    };
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3FB00);
    SPRT *sp2 = (SPRT *)(gWorkHeap + 0x3F800);
    s32 i;
    s32 j;

    j = i = 2;
    do {
        j--;
        prim_set_semitrans_sprt(sp, 0);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, 0, 0);
        prim_set_wh_sprt(sp, 0x70, 0x48);
        sp->clut = 0;
        sp->tex = &gItemPictureTex;
        sp++;
    } while (j != 0);
    if (type != 0) {
        do {
            prim_set_semitrans_sprt(sp2, 1);
            prim_set_uv_wh_sprt(sp2, 0, 0, 0x70, 0x48);
            prim_set_rgb_sprt(sp2, 0x80, 0x80, 0x80);
            sp2->clut = 0;
            sp2->tex = &gItemPictureTex;
            sp2++;
            i--;
        } while (i != 0);
        i = 8;
        do {
            i--;
            j = 2;
            do {
                prim_set_semitrans_sprt(sp, 0);
                prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
                prim_set_uv_sprt(sp, Itemget_char[i][0], Itemget_char[i][1]);
                j--;
                prim_set_wh_sprt(sp, Itemget_char[i][2], Itemget_char[i][3]);
                sp->tex = &gStatusPlayerTex;
                sp->clut = 0;
                sp++;
            } while (j != 0);
        } while (i != 0);
        f_x = 16;
        f_y = 10;
        xx = 0x70;
        yy = 0x48;
        gPickupPictureMoveCount = 0;
    }
}

/* Places the record at + 0x3FB00 (the second when Cbuf_id is set) beside Frame_pos_x/y, and with
   type the one at + 0x3F800 at f_x's offset, sized xx. */
void St_disp_itp(u32 type) {
    static s16 Itemget_pos_tbl[8][2] = {
        { 0x94, 0x5A },
        { 0xAF, 0x5A },
        { 0x96, 0x82 },
        { 0x9E, 0x82 },
        { 0xA6, 0x82 },
        { 0xAE, 0x82 },
        { 0xB6, 0x82 },
        { 0xBE, 0x82 },
    };
    SPRT *sp = (SPRT *)(gWorkHeap + 0x3FB00);
    SPRT *sp2 = (SPRT *)(gWorkHeap + 0x3F800);
    u32 x = St.Frame_pos_x + f_x;
    u32 y = St.Frame_pos_y + f_y;

    if (G.Cbuf_id != 0) {
        sp++;
    }
    if (type != 0) {
        prim_set_xy0(sp, St.Frame_pos_x + 0x10, St.Frame_pos_y + 10);
    } else {
        prim_set_xy0(sp, St.Frame_pos_x + 0x32, St.Frame_pos_y + 10);
    }
    G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
    if (type != 0) {
        if (G.Cbuf_id != 0) {
            sp2++;
        }
        prim_set_xy0(sp2, x, y);
        prim_set_wh_sprt(sp2, xx, yy);
        if (St.Sub_rtn1 == 2) {
            G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp2, 0x70, 0x48);
        }
    }
}

/* Hands tim_load the 8-aligned buf, then sets up four records at + 0x3F800, two per
   row, at u 0x38 and 0x30. */
void St_init_disp_filesel(s32 buf) {
    SPRT *sp;
    u32 i;
    u32 j;

    if (gSchedHoldFrameTicks != 0) {
        sched_hold_frame_ticks(0);
    }
    sp = (SPRT *)(gWorkHeap + 0x3F800);
    i = 2;
    tim_load((buf + 7) & ~7, &gFilePageTex, 0x15C2, 0);
    do {
        i--;
        j = 2;
        do {
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            prim_set_uv_sprt(sp, i * 8 + 0x30, 0);
            prim_set_wh_sprt(sp, 8, 8);
            sp->clut = 0;
            sp->col.c.code = 0;
            sp->tex = &gFilePageTex;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
}

/* Draws the two arrows that change the book of files, the one being followed (Sub_rtn1 4 left, 5 right) with its
   other picture. */
void St_disp_filesel(void) {
    SPRT *sp;
    u32 i;

    prim_reset_state_cache();
    sp = (SPRT *)(gWorkHeap + 0x3F800);
    i = 2;
    do {
        i--;
        if (St.Sub_rtn1 == i + 4) {
            prim_set_uv_sprt(sp, i * 0x10 + 0x10, 8);
        } else {
            prim_set_uv_sprt(sp, i * 0x10 + 0x18, 8);
        }
        prim_set_xy0(sp, St.Frame_pos_x + 0x13 + i * 0xBA - 10, St.Frame_pos_y + 0x36);
        G.task2_gdl = prim_draw_sprt(G.task2_gdl, sp, 0, 0);
        sp += 2;
    } while (i != 0);
}

/* Hands tim_load the 8-aligned buf and the picture gFilePagePictureFiles gives for the selected
   entry, then sets up eight records at + 0x3F900: two of 0x100 by 0x100 - h, two of 0x80 by h, four
   of 0xC by 0xD at u 0x2A and 0x1C. */
void St_init_disp_file(void *buf) {
    SPRT *sp;
    u32 i;
    u32 j; /* the entry, then the inner count */
    u32 h;

    sched_hold_frame_ticks(0);
    buf = (void *)(((s32)buf + 7) & ~7);
    sp = (SPRT *)(gWorkHeap + 0x3F900);
    i = 2;
    if (gIsExFileOpen == 0) {
        // the list is flat: a [3][8] index would add the column first
        j = G.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file];
        h = File_data[j].Back_h;
    } else {
        u8 odd = St.F_sel_file % 2;
        u8 half = St.F_sel_file / 2;

        if (odd == 0) {
            j = G.file_list3[half] >> 4;
        } else {
            j = G.file_list3[half] & 0xF;
        }
        h = gExFileData[j].Back_h;
        if (j >= 0xB && j < 0xE) {
            j = 1;
        }
    }
    tim_load((s32)buf, &gFilePageTex, gFilePagePictureFiles[j], 1);
    do {
        prim_set_semitrans_sprt(sp, 1);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, 0, 0);
        prim_set_wh_sprt(sp, 0x100, 0x100 - h);
        sp->clut = 0;
        sp->tex = &gFilePageTex;
        sp++;
        i--;
    } while (i != 0);
    i = 2;
    do {
        prim_set_semitrans_sprt(sp, 1);
        prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
        prim_set_uv_sprt(sp, 0, 0x100 - h);
        prim_set_wh_sprt(sp, 0x80, h);
        sp->clut = 0;
        sp->tex = &gFilePageTex;
        sp++;
        i--;
    } while (i != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            prim_set_semitrans_sprt(sp, 1);
            prim_set_rgb_sprt(sp, 0x80, 0x80, 0x80);
            prim_set_uv_sprt(sp, i * 0xE + 0x1C, 0xC);
            prim_set_wh_sprt(sp, 0xC, 0xD);
            sp->tex = &gStatusCommonTex;
            sp->clut = 0x40;
            sp++;
            j--;
        } while (j != 0);
    } while (i != 0);
    St.File_pos_x = 0x19;
    St.File_pos_y = 0x1E;
}

void St_disp_file(void) {

}

/* Draws the four binders and their file tags (St.Fmodel): binders 0 to 2 hold 8 files (G.File_tag_bk, 0xFF for
   none), binder 3 holds 16 (file_list3_count of them). The tag at F_sel_book, F_sel_file has
   gFileTagModelSelected. */
void ST_Om_trans(void) {
    static s32 v_p[3] = {
        0, 540, 1600,
    };
    static s32 v_r[3] = {
        0, -10, 0,
    };
    u32 j;
    MODEL_WORK *pOm;
    u32 i = 4;

    gCamera.vtrans_x = 0x1C8;
    gCamera.vtrans_y = ((u16)St.Frame_pos_y + 0x46) * 4;
    SetGeomScreen(0xCF);
    Set_view(v_p, v_r);
    v_p[1] = 0x21C - St.Goffset_add;
    do {
        i--;
        cam_write_view_dl(NULL);
        model_disp(&St.Fmodel[i * 10], 0, i);
        if (i != 3) {
            j = 8;
        } else {
            j = 16;
        }
        do {
            j--;
            pOm = &St.Fmodel[i * 10 + j + 1];
            if (i == St.F_sel_book && j == St.F_sel_file) {
                pOm->block.model = (ModelHeader *)gFileTagModelSelected;
            } else {
                pOm->block.model = (ModelHeader *)gFileTagModel;
            }
            if (i != 3) {
                if (G.File_tag_bk[i * 8 + j] != 0xFF) {
                    model_disp(pOm, 1, j);
                }
            } else if (G.file_list3_count != 0xFF && j < G.file_list3_count) {
                model_disp(pOm, 2, j);
            }
        } while (j != 0);
        cam_draw_render_queue();
    } while (i != 0);
}

/* Places one model of the file menu (type 0 a binder, turned round the ring by F_sel_book and F_move_x, 1 a
   file's tag, 2 a tag of the fourth binder, whose second 8 sit further in), then builds its matrices and its
   three lights from LIGHTMATRIX and COLORMATRIX. (An else in place of goto placed: 55 instructions differ.) */
void model_disp(MODEL_WORK *pOm, u32 type, u32 no) {
    MATRIX Mx = gIdentityMatrix;
    MATRIX M; // never used
    SVECTOR sv;
    SVECTOR rot;
    Vec3i pp;
    GbiLights *lights;
    STATUS *pSt;
    s16 k;
    s32 i;
    s32 j;

    if (type == 1) {
        rot.x = sv.x = 0;
        rot.y = sv.y = 0;
        rot.z = sv.z = 0;
        RotMatrix(&rot, &Mx);
        ApplyMatrix(&Mx, &sv, &pp);
        pOm->M.t.x = sv.x + (-0x17 - no);
        pOm->M.t.y = sv.y + no * 62 - 0xDE;
        pOm->M.t.z = sv.z + 0xE9;
    } else if (type == 2) {
        rot.x = sv.x = 0;
        rot.y = sv.y = 0;
        rot.z = sv.z = 0;
        RotMatrix(&rot, &Mx);
        ApplyMatrix(&Mx, &sv, &pp);
        {
            Vec3s off = { 0, 0, 0xE9 };

            k = no;
            if (no >= 8) {
                k = no - 8;
                off.x = -10;
                off.y = 12;
                off.z = 0xFF;
            }
            pOm->M.t.x = sv.x + (-0x17 - k) + off.x;
            pOm->M.t.y = sv.y + k * 62 - 0xDE + off.y;
            pOm->M.t.z = sv.z + off.z;
        }
    } else {
        pSt = &St;
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        rot.y = -(pSt->F_move_x + (pSt->F_sel_book - no) * 1024);
        RotMatrix(&rot, &Mx);
        sv.x = 0x1AE;
        sv.y = 0;
        sv.z = 0;
        ApplyMatrix(&Mx, &sv, &pp);
        pOm->M.t.x = pp.x;
        pOm->M.t.y = pp.y;
        pOm->M.t.z = pp.z;
        if (pSt->Sub_rtn1 == 8) {
            pOm->Cdir.y += 0x26;
        }
        if (pSt->Sub_rtn1 == 9) {
            pOm->Cdir.y -= 0x26;
        }
        if (pSt->Sub_rtn1 == 0xB) {
            pOm->M.t.y += 0x26;
        }
        if (pSt->Sub_rtn1 == 0xC) {
            pOm->M.t.y -= 0x26;
        }
        if (pSt->Sub_rtn1 < 9) {
            if (pOm->M.t.x >= 0) {
                pOm->M.t.x -= (pSt->Goffset_add + 2) * 2;
                if (pOm->M.t.x > 0) {
                    goto placed;
                }
                pOm->M.t.x = 0;
            }
            pOm->M.t.x += (pSt->Goffset_add + 2) * 2;
            if (pOm->M.t.x >= 0) {
                pOm->M.t.x = 0;
            }
        } else {
            pOm->M.t.x = 0;
        }
    }
placed:
    RotMatrix(&pOm->Cdir, &pOm->M);
    CompM(pOm->pSuper, &pOm->M, &pOm->Workm);
    matrix_to_n64_mtx(&pOm->Workm, &pOm->block.mtx);
    lights = &pOm->block.lights;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            lights->l[i].dir[j] = LIGHTMATRIX.m[j][i] >> 8;
            lights->l[i].col[j] = COLORMATRIX.m[j][i] >> 4;
            lights->l[i].colc[j] = COLORMATRIX.m[j][i] >> 4;
        }
        light_set_dir(lights, i, LIGHTMATRIX.m[0][i], LIGHTMATRIX.m[1][i], LIGHTMATRIX.m[2][i]);
        lights->col[i] = 0x7D;
        lights->colc[i] = 0x7D;
    }
    lights->count = 3;
    draw_set_obj_position_stub(&pOm->Workm.t);
    pOm->block.mesh = pOm->block.model->parts;
    draw_queue_block(&pOm->block);
}
