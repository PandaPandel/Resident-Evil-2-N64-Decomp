#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "draw.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "model.h"
#include "mojidisp.h"
#include "monitor.h"
#include "pad.h"
#include "player.h"
#include "sched.h"
#include "snd.h"
#include "title.h"
#include "status.h"
#include "tm_rt.h"

static s32 gStatusSavedScreenMode;

void St_exit(void);

STATUS St;
u8 bk_cut;
LIGHT_CUT_DATA *bk_light;
TexImageHeader gStatusPlayerTex;
TexImageHeader gItemboxTex;
TexImageHeader gItemboxIconTex;
TexImageHeader gStatusCommonTex;

/* Loads the status screen's textures and the item pictures, and puts the pictures of the ten items carried in
   their cells. The second half of a two-slot item has a picture of its own, 0x56 after the first half's. */
void status_load_textures(void) {
    TexImageHeader *dst;
    void *base;
    ITEM_WORK *e;
    u32 i;
    s32 next;

    next = (s32) gBgImageBuffer0;
    if (!(G.Status_flg & STATUS_CLAIRE)) {
        next = tim_load(next, &gStatusPlayerTex, 0x14D0, 1);
    } else {
        next = tim_load(next, &gStatusPlayerTex, 0x14D1, 1);
    }
    next = tim_load(next, &gItemboxTex, 0x14D5, 1);
    gItemboxIconTex = gItemboxTex;
    dst = &gItemboxIconTex;
    dst->palettes = gStatusPlayerTex.palettes;
    dst->texels += dst->width * 0x3C;
    tim_load(next, &gStatusCommonTex, 0x14D2, 0);
    i = 10;
    base = gWorkHeap + 0x3B800;
    e = &G.Item_work[i];
    status_load_itps_pictures(base);
    do {
        e--;
        i--;
        if (e->Size == 2) {
            Pix_trans((i >> 1) + i, (s32) (gWorkHeap + ((e->Id + 0x56) * 0x4B0 + 0x3B800)));
        } else {
            Pix_trans((i >> 1) + i, (s32) (gWorkHeap + (e->Id * 0x4B0 + 0x3B800)));
        }
    } while (i != 0);
}

/* Fills the eleven items of G.Item_work from init_item_tbl (Claire, player 0xC and player 0xD have sets of their
   own), empties the item box and the file lists; STATUS_EASY adds a file, an item and three in the box. */
void Status_init(void) {
    static u8 init_item_tbl[][3] = {
        { ITEM_HAND_GUN_VP70, 0x12, 0 },
        { ITEM_KNIFE, 1, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_LIGHTER, 1, 0 },
        { ITEM_HAND_GUN_BROWNING, 0xD, 0 },
        { ITEM_KNIFE, 1, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_LOCKPICK, 1, 0 },
        { ITEM_HAND_GUN_VP70, 0x12, 0 },
        { ITEM_SHOTGUN, 5, 0 },
        { ITEM_MAGNUM, 8, 0 },
        { ITEM_H_GUN_BULLETS, 0x96, 0 },
        { ITEM_SHOTGUN_SHELLS, 0xF, 0 },
        { ITEM_M_BULLETS, 8, 0 },
        { ITEM_MIXED_HERB_GB, 1, 0 },
        { ITEM_MIXED_HERB_GB, 1, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_G_VIRUS, 1, 0 },
        { ITEM_KNIFE, 1, 0 },
        { ITEM_GREEN_HERB, 1, 0 },
        { ITEM_GREEN_HERB, 1, 0 },
        { ITEM_BLUE_HERB, 1, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_NONE, 0, 0 },
        { ITEM_G_VIRUS, 1, 0 },
    };
    ITEM_WORK *i_work = G.Item_work;
    STATUS *pSt = &St;
    u32 i = 11;
    u32 offset = 0;

    if (G.Status_flg & STATUS_CLAIRE) {
        offset = i;
    }
    if (G.Player.Id == 0xC) {
        offset = 0x16;
    }
    if (G.Player.Id == 0xD) {
        offset = 0x21;
    }
    do {
        i--;
        i_work[i].Id = init_item_tbl[i + offset][0];
        i_work[i].Num = init_item_tbl[i + offset][1];
        i_work[i].Size = init_item_tbl[i + offset][2];
    } while (i != 0);
    i = 0x40;
    i_work = G.Item_boxwork;
    pSt->Equip_item_id = init_item_tbl[offset][0];
    pSt->Equip_item_no = 0;
    do {
        i--;
        i_work[i].Id = 0;
        i_work[i].Num = 0;
        i_work[i].Size = 0;
    } while (i != 0);
    G.Max_item_num = 8;
    G.Weapon_mugen = 0;
    Flg_on(&G.Weapon_mugen, ITEM_GATLING_GUN);
    Flg_off(G.Common_flg, COMMON_FLG_SINGLE_SHOT);
    i = 0x18;
    do {
        i--;
        G.File_tag_bk[i] = 0xFF;
    } while (i != 0);
    if (gStatusInitByEnding == 0) {
        i = 8;
        do {
            i--;
            G.file_list3[i] = 0;
        } while (i != 0);
        G.file_list3_count = 0xFF;
    }
    if (G.Status_flg & STATUS_EASY) {
        if (!(G.System_flg & SYS_ENDING) && !(G.Status_flg & STATUS_SCENARIO_B)) {
            if (!(G.Status_flg & STATUS_CLAIRE)) {
                G.File_tag_bk[0] = 0x17;
            } else {
                G.File_tag_bk[0] = 0x18;
            }
        }
        G.Item_work[3].Id = ITEM_H_GUN_BULLETS;
        G.Item_work[3].Num = 0x78;
        G.Item_work[3].Size = 0;
        i_work[1].Id = 0x23;
        i_work[1].Num = 1;
        i_work[1].Size = 0;
        i_work[2].Id = 0x23;
        i_work[2].Num = 1;
        i_work[2].Size = 0;
        i_work[3].Id = 0x23;
        i_work[3].Num = 1;
        i_work[3].Size = 0;
    }
}

/* Loads the textures, clears the menu's state, and sets rooms of the map sheets 5, 6 and 0x11 by the game's
   flags. */
void Status_init_m(void) {
    STATUS *pSt = &St;

    status_load_textures();
    pSt->St_type = 0;
    pSt->Machinegun_trg = 0;
    pSt->Pl_chenge_flg = 0;
    pSt->map_hint = 0;
    pSt->equip_stashed = 0;
    St.Main_rtn = 0;
    pSt->Sub_rtn0 = 0;
    pSt->Sub_rtn1 = 0;
    pSt->Sub_rtn2 = 0;
    pSt->Sub_rtn3 = 0;
    pSt->Sub_rtn4 = 0;
    pSt->Sub_rtn5 = 0;
    pSt->Sub_rtn6 = 0;
    if (G.Item_work[pSt->Equip_item_no].Num != 0) {
        G.Player.Status_flg |= EM_ST_MAG_IN;
    }
    if (G.Key_idx & 1) {
        Flg_off((u32 *)&G.Weapon_mugen, WEAPON_MUGEN_NO_AUTO_AIM);
    } else {
        Flg_on((u32 *)&G.Weapon_mugen, WEAPON_MUGEN_NO_AUTO_AIM);
    }
    if (G.Status_flg & STATUS_SCENARIO_B) {
        Map_info[0x11].rooms[4].W = 0x2C;
    } else {
        Map_info[0x11].rooms[4].W = 0x5F;
    }
    if (!(G.Status_flg & STATUS_CLAIRE)) {
        if (G.Status_flg & STATUS_4TH_SURVIVOR) {
            MAP_DATA *r = Map_info[6].rooms;

            if (!(G.System_flg & SYS_ENDING)) {
                Flg_on(G.Map_c_flg, MAP_C_FLG_30B_WHOLE);
            }
            r[0].Pl1_flg = 0;
            r[1].Pl1_flg = 0;
            r[2].Pl1_flg = 0;
            r[9].Pl1_flg = 0;
            r = Map_info[5].rooms;
            r[1].Pl1_flg = 0;
            r[9].Pl1_flg = 0;
            r[10].Pl1_flg = 0;
        } else {
            MAP_DATA *r = Map_info[6].rooms;

            r[0].Pl1_flg = MAP_PL_HIDDEN_A;
            r[1].Pl1_flg = MAP_PL_HIDDEN_A;
            r[2].Pl1_flg = MAP_PL_HIDDEN_A;
            r[9].Pl1_flg = MAP_PL_HIDDEN_A;
            r = Map_info[5].rooms;
            r[1].Pl1_flg = MAP_PL_HIDDEN_A;
            r[9].Pl1_flg = MAP_PL_HIDDEN_A;
            r[10].Pl1_flg = MAP_PL_HIDDEN_A;
        }
    } else if (G.Status_flg & (STATUS_4TH_SURVIVOR | STATUS_SCENARIO_B)) {
        MAP_DATA *r = Map_info[6].rooms;

        r[8].U = 0x30;
        r[8].V = 0x48;
        r[8].W = 0x28;
        r[8].H = 0x21;
        r[8].C_pos_x = 0x67;
        r[8].C_pos_y = 0x67;
        if (!(G.System_flg & SYS_ENDING)) {
            Flg_on(G.Map_c_flg, MAP_C_FLG_30B_WHOLE);
        }
        r[0].Pl1_flg = 0;
        r[1].Pl1_flg = 0;
        r[2].Pl1_flg = 0;
        r[9].Pl1_flg = 0;
        r = Map_info[5].rooms;
        r[1].Pl1_flg = 0;
        r[9].Pl1_flg = 0;
        r[10].Pl1_flg = 0;
    } else {
        MAP_DATA *r = Map_info[6].rooms;

        r[8].U = 0x28;
        r[8].V = 0x78;
        r[8].W = 0x14;
        r[8].H = 0x12;
        r[8].C_pos_x = 0x7B;
        r[8].C_pos_y = 0x66;
        r[0].Pl1_flg = MAP_PL_HIDDEN_A;
        r[1].Pl1_flg = MAP_PL_HIDDEN_A;
        r[2].Pl1_flg = MAP_PL_HIDDEN_A;
        r[9].Pl1_flg = MAP_PL_HIDDEN_A;
        r = Map_info[5].rooms;
        r[1].Pl1_flg = MAP_PL_HIDDEN_A;
        r[9].Pl1_flg = MAP_PL_HIDDEN_A;
        r[10].Pl1_flg = MAP_PL_HIDDEN_A;
    }
}

void St_pltex_operation(u32 type);

/* Sets the state up, then loops for ever through the routines of Status_proc_tbl, picked by St_type and
   Main_rtn. */
/* The name is not plain Status: the assembler keeps that word for a CPU register. */
void Status_screen(void) {
    static void (*Status_proc_tbl[])(void) = {
        St_init00,
        St_main00,
        St_exit,
        St_init01,
        St_main01,
        St_exit,
        St_init02,
        St_main02,
        St_exit,
        St_init03,
        St_main03,
        St_exit,
        map_hint_open,
        map_hint_frame,
        St_exit,
    };
    static LIGHT_CUT_DATA st_light = { 2, { 0, 0, 0 }, { { 0xF0, 0xF0, 0xF0 }, { 0xF0, 0xF0, 0xF0 }, { 0xF0, 0xF0, 0xF0 } }, { 0x49, 0x49, 0x49 }, { { -240, 1130, 3330 }, { -1500, -8000, 3000 }, { -1500, -8000, 3000 } }, { 0x12C0, 0xBB8, 0 } };
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 i;

    Task_suspend(0);
    gStickAsDpadStack = (gStickAsDpadStack << 1) | 1;
    gStatusSavedScreenMode = screen_get_mode();
    select_video_mode(0);
    Bg_set_mode(4, 0xD);
    Pad_rep_set(PADD_C_DOWN | PADD_R | PADD_B_CANCEL | PADD_UP | PADD_RIGHT | PADD_DOWN | PADD_LEFT, 0xA06);
    SetGeomScreen(0xD0);
    Main.vsync_wait = 0;
    status_load_textures();
    if (!(pG->Status_flg & STATUS_CLAIRE)) {
        Map_info[6].rooms = Map_stage3_0;
    } else {
        Map_info[6].rooms = Map_stage3_0_Claire;
    }
    if (pSt->Pl_chenge_flg != 0) {
        status_load_itps_pictures(gWorkHeap + 0x3B800);
        i = 10;
        do {
            i--;
            if (pG->Item_work[i].Size == 2) {
                Pix_trans((i >> 1) + i,
                                     (s32)(gWorkHeap + ((pG->Item_work[i].Id + 0x56) * 0x4B0 + 0x3B800)));
            } else {
                Pix_trans((i >> 1) + i,
                                     (s32)(gWorkHeap + (pG->Item_work[i].Id * 0x4B0 + 0x3B800)));
            }
        } while (i != 0);
        pSt->Pl_chenge_flg = 0;
    }
    if (Flg_ck(G.Item_flg, ITEM_FLG_SIDE_PACK) != 0) {
        G.Max_item_num = 0xA;
    }
    if (!(G.Status_flg & STATUS_CLAIRE) && Flg_ck(G.Scenario_flg, SCENARIO_FLG_G_VIRUS_THROWN) != 0) {
        G.Item_work[10].Id = ITEM_LIGHTER;
    }
    i = 1;
    do {
        if (Flg_ck(&G.Weapon_mugen, i) != 0) {
            Item_data_tbl[i].Item_num_col |= ITEM_NUM_ENDLESS;
        } else {
            Item_data_tbl[i].Item_num_col &= ~ITEM_NUM_ENDLESS;
        }
        i++;
    } while (i < 0x14);
    bk_cut = G.Cut_no;
    bk_light = G.pRoom->pLight;
    G.Cut_no = 0;
    G.pRoom->pLight = &st_light;
    St_init_disp_itemlist();
    St_init_disp_num();
    St_init_disp_equip();
    St_init_disp_ECG();
    St_init_disp_face();
    St_init_disp_cursol0();
    St_init_disp_cursol1();
    St_init_disp_menu0();
    St_init_disp_wall();
    St_init_disp_message();
    pSt->Main_rtn = 0;
    pSt->Sub_rtn0 = 0;
    pSt->Sub_rtn1 = 0;
    pSt->Sub_rtn2 = 0;
    pSt->Sub_rtn3 = 0;
    pSt->Sub_rtn4 = 0;
    pSt->Sub_rtn5 = 0;
    pSt->Sub_rtn6 = 0;
    pSt->Icursol_main = 0;
    pSt->Icursol_sub = 0;
    if (pSt->equip_stashed != 0) {
        pSt->Equip_item_no_old = 0x80;
        pSt->Equip_item_id_old = ITEM_NONE;
        pSt->equip_stashed = 0;
        pSt->Equip_item_no = pSt->stashed_equip_no;
        pSt->Equip_item_id = pSt->stashed_equip_id;
    } else {
        pSt->Equip_item_no_old = pSt->Equip_item_no;
        pSt->Equip_item_id_old = pSt->Equip_item_id;
    }
    pSt->Exit_flg = 1;
    pSt->Sub_pos_x = 0;
    pSt->Sub_pos_y = 0;
    St_pltex_operation(0);
    Sort_item();
    for (;;) {
        prim_reset_state_cache();
        Status_proc_tbl[pSt->St_type * 3 + pSt->Main_rtn]();
        Task_sleep(1);
    }
}

void pl_tim_load(ENEMY_WORK *pPl);

/* Closes the menu: the weapon model changed if the equipped item did, the room's cut and lights put back. The
   items 0x32, 0x43 and 0x4B put the equipped one away first. (Type masked once: 11 instructions differ.) */
void St_exit(void) {
    STATUS *pSt;

    sched_hold_frame_ticks(0);
    pSt = &St;
    St_pltex_operation(1);
    if (G.Use_id == 0x32 || G.Use_id == 0x4B
        || G.Use_id == 0x43) {
        pSt->stashed_equip_no = pSt->Equip_item_no;
        pSt->stashed_equip_id = pSt->Equip_item_id;
        St.Equip_item_no = 0x80;
        St.Equip_item_id = ITEM_NONE;
        pSt->equip_stashed = 1;
    }
    if (pSt->St_type == 1) {
        pl_tim_load((ENEMY_WORK *)&G.Player);
        Weapon_cls((ENEMY_WORK *)&G.Player);
        Pl_weapon_ch((ENEMY_WORK *)&G.Player);
    }
    if (pSt->Equip_item_id_old != pSt->Equip_item_id) {
        G.Player.Type &= EM_TYPE_FLAGS_MASK;
        if (pSt->Equip_item_id != ITEM_NONE) {
            G.Player.Type |= G.Item_work[pSt->Equip_item_no].Id;
        } else {
            G.Player.Type &= EM_TYPE_FLAGS_MASK;
        }
        Weapon_cls((ENEMY_WORK *)&G.Player);
        Pl_weapon_ch((ENEMY_WORK *)&G.Player);
        if (G.Status_flg & STATUS_MIRROR) {
            mirror_weapon_change_stub((ENEMY_WORK *)&G.Player);
        }
        Snd_sys_arms_set(G.Player.Type);
    }
    if (pSt->St_type == 2) {
        Main.bg_changed = 1;
    } else {
        Main.bg_changed = 2;
    }
    pSt->St_type = 0;
    if (G.Item_work[pSt->Equip_item_no].Num != 0) {
        G.Player.Status_flg |= EM_ST_MAG_IN;
    }
    Main.vsync_wait = 2;
    select_video_mode(gStatusSavedScreenMode);
    Bg_set_mode(0, 0);
    G.Cut_no = bk_cut;
    SetGeomScreen(G.pRoom->pRcut[G.Cut_no].ViewR >> 7);
    G.pRoom->pLight = bk_light;
    Task_signal(0);
    gBgBuffer0PictureFile = gBgBuffer1PictureFile = -1;
    gStickAsDpadStack >>= 1;
    request_background_picture(gBgPictureFile);
    request_room_depth_redraw();
    Task_exit();
}

void St_fade_out_set(void) {
    Fade_set(FADE_BLACK, 0x1800, FADE_ALL, 1);
    St.Sub_rtn0 = 1;
}

void St_fade_out_wait(void) {
    if (Fade_status(0) != 0) {
        Fade_set(FADE_BLACK, 0, FADE_ALL, 1);
        Fade_adjust(0, 0x7FFF, 0xFFFF, 0);
        St.Main_rtn = 2;
    }
}

/* Kinds 0xE and 0xF save the slots and load the set at init_item_tbl (0xE from entry 0, 0xF from 0xB); otherwise,
   with COMMON_FLG_ITEMS_SET_ASIDE on, puts the saved slots back. (Num and Size of slot 10 set after the test: 2
   instructions differ.) */
void St_chenge_pl(u32 pl_id) {
    static u8 init_item_tbl[][3] = {
        { 3, 0xD, 0 },
        { 0x14, 0x2D, 0 },
        { 0x23, 1, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0x57, 0xF, 0 },
        { 0x23, 1, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0, 0, 0 },
        { 0x31, 1, 0 },
    };
    Global *pG = &G;
    STATUS *pSt = &St;
    u32 i = 0;
    u32 offset;

    if (pl_id == 0xE || pl_id == 0xF) {
        pG->Bk_equip_no = pSt->Equip_item_no;
        pG->Bk_item_num = pG->Max_item_num;
        Flg_on(G.Common_flg, COMMON_FLG_ITEMS_SET_ASIDE);
        if (pl_id == 0xE) {
            offset = 0;
            pSt->Equip_item_id = ITEM_HAND_GUN_BROWNING;
            pSt->Equip_item_no = 0;
        } else {
            offset = 0xB;
            pSt->Equip_item_id = ITEM_NONE;
            pSt->Equip_item_no = 0x80;
        }
        pG->Max_item_num = 8;
        for (; i < 0xB; i++) {
            pG->Bk_item_work[i].Id = pG->Item_work[i].Id;
            pG->Bk_item_work[i].Num = pG->Item_work[i].Num;
            pG->Bk_item_work[i].Size = pG->Item_work[i].Size;
            pG->Item_work[i].Id = init_item_tbl[offset + i][0];
            pG->Item_work[i].Num = init_item_tbl[offset + i][1];
            pG->Item_work[i].Size = init_item_tbl[offset + i][2];
        }
    } else {
        if (Flg_ck(G.Common_flg, COMMON_FLG_ITEMS_SET_ASIDE) != 0) {
            for (; i < 0xA; i++) {
                pG->Item_work[i].Id = pG->Bk_item_work[i].Id;
                pG->Item_work[i].Num = pG->Bk_item_work[i].Num;
                pG->Item_work[i].Size = pG->Bk_item_work[i].Size;
            }
            pG->Max_item_num = pG->Bk_item_num;
            pSt->Equip_item_no = pG->Bk_equip_no;
            if (pSt->Equip_item_no != 0x80) {
                pSt->Equip_item_id = pG->Item_work[pG->Bk_equip_no].Id;
            } else {
                pSt->Equip_item_id = ITEM_NONE;
            }
            if (pl_id & PL_ID_CLAIRE) {
                pG->Item_work[10].Id = ITEM_LOCKPICK;
                pG->Item_work[10].Num = 1;
                pG->Item_work[10].Size = 0;
            } else {
                pG->Item_work[10].Id = ITEM_LIGHTER;
                pG->Item_work[10].Num = 1;
                pG->Item_work[10].Size = 0;
            }
        }
        Flg_off(G.Common_flg, COMMON_FLG_ITEMS_SET_ASIDE);
    }
}

void pl_tim_load(ENEMY_WORK *pPl) {
}

/* Kinds 0x19 to 0x28 go in the nibbles of file_list3, counted by file_list3_count; the others in the first free byte of
   File_tag_bk. Returns the entry's index; with no free byte it returns nothing. */
s32 St_file_set(u32 file_no) {
    u32 i = 0;
    u8 half;
    u8 odd;

    if (file_no >= 0x19 && file_no < 0x29) {
        if (G.file_list3_count != 0xFF) {
            if (++G.file_list3_count > 0x10) {
                Task_exit();
                return 0;
            }
        } else {
            G.file_list3_count = 1;
        }
        half = (G.file_list3_count - 1) / 2;
        odd = (G.file_list3_count - 1) % 2;
        if (odd == 0) {
            G.file_list3[half] = (G.file_list3[half] & 0xF) | ((file_no - 0x19) << 4);
            return G.file_list3_count - 1;
        } else {
            G.file_list3[half] = (G.file_list3[half] & 0xF0) | (file_no - 0x19);
            return G.file_list3_count - 1;
        }
    }
    do {
        if (G.File_tag_bk[i] == 0xFF) {
            G.File_tag_bk[i] = file_no;
            return i;
        }
        i++;
    } while (i < 0x18);
}

/* Marks the room as visited (Map_flg) and its map as known (Map_o_flg), when a room is loaded. */
void St_room_set(void) {
    s32 base = 0;

    switch (G.Stage_no) {
    case 0:
        break;
    case 1:
        base = 0x1E;
        break;
    case 2:
        base = 0x3A;
        break;
    case 3:
        base = 0x48;
        break;
    case 4:
        base = 0x59;
        break;
    case 5:
        base = 0x63;
        break;
    case 6:
        base = 0x7B;
        break;
    }
    base += G.Room_no;
    Flg_on(G.Map_flg, base);
    Flg_on(&G.Map_o_flg, Check_map_no(G.Stage_no, G.Room_no));
}

/* Prints an item's name at x, y in colour at. An item with an Item_attribute takes the other name, 0x91 + it, once
   its flag in Item_c_flg is on. */
void St_disp_name(s32 x, s32 y, u32 at, u32 id) {
    u32 item_at = 0;

    if (id < 100) {
        item_at = Item_data_tbl[id].Item_attribute & 0xF;
    }
    at |= MESS_ATTR_PROPORTIONAL;
    if (item_at != 0 && Flg_ck(G.Item_c_flg, item_at) != 0) {
        Name_disp(x, y, at, item_at + 0x91);
    } else {
        Name_disp(x, y, at, id);
    }
}

/* Sets a slot. size: 0 for a one-slot item, 1 and 2 for the halves of a two-slot one. */
void Set_iwork(u32 no, u32 id, u32 num, u32 size) {
    Global *g = &G;

    g->Item_work[no].Id = id;
    g->Item_work[no].Num = num;
    g->Item_work[no].Size = size;
}

/* Sets the count of the item in slot no; the two halves of a two-slot item keep the same count. */
void Set_iwork_num(u32 no, u32 num) {
    Global *g = &G;

    if (g->Item_work[no].Size == 1) {
        g->Item_work[no + 1].Num = num;
    }
    if (g->Item_work[no].Size == 2) {
        g->Item_work[no - 1].Num = num;
    }
    g->Item_work[no].Num = num;
}

/* The player's condition: 0 fine, 1 to 3 worse and worse, 4 poisoned. */
s32 Check_pl_life(void) {
    Global *pG = &G;
    u32 now_life = pG->Player.Life;
    u32 max_life = pG->Player.Max_life;

    if (pG->Player.Poison_timer != 0) {
        return 4;
    }
    if (max_life / 2 < now_life) {
        return 0;
    }
    if (now_life > 40) {
        return 1;
    }
    if (now_life > 20) {
        return 2;
    }
    return 3;
}

/* Returns 1 for an item that takes two slots, 0xE to 0x13. */
s32 Check_item_space(u32 id) {
    return id >= ITEM_SPARK_SHOT && id < ITEM_H_GUN_BULLETS;
}

/* Looks for the item under Icursol_sub in the mix list of the one under Icursol_main. Found, it sets Mixed_id and Mixed_pix_no and returns
   the kind; else 0. */
s32 Check_item_mix(void) {
    STATUS *pSt = &St;
    Global *pG = &G;
    u32 c = pSt->Icursol_main;
    u32 d = pSt->Icursol_sub;
    u32 id_m = pG->Item_work[c].Id;
    u32 id_s = pG->Item_work[d].Id;
    u32 ctr = 0;
    u32 mix_max;
    ItemMix *im_data;

    if (d != c && id_s != 0) {
        mix_max = Item_data_tbl[id_m].Item_mix_num;
        if (mix_max != 0) {
            im_data = Item_data_tbl[id_m].Item_mix_data;
            do {
                if (im_data->Object_item_id == id_s) {
                    goto found;
                }
                ctr++;
                im_data++;
            } while (ctr < mix_max);
        }
    }
    return 0;
found:
    pSt->Mixed_id = im_data->Result_item;
    pSt->Mixed_pix_no = im_data->Mixed_pix_no;
    return im_data->Mix_type;
}

/* type == 0: the first free slot (or -1); otherwise the number of free slots. */
u32 Search_item(u32 type) {
    u32 ctr = 0;
    u32 rt = 0;

    do {
        if (G.Item_work[ctr].Id == ITEM_NONE) {
            if (type == 0) {
                return ctr;
            }
            rt++;
        }
        ctr++;
    } while (ctr < G.Max_item_num);
    if (type == 0) {
        return -1;
    }
    return rt;
}

/* Returns the first slot that holds item id, or -1. */
s32 Search_item_id(u32 id) {
    u32 i = 0;

    do {
        if (G.Item_work[i].Id == id) {
            return i;
        }
        i++;
    } while (i < G.Max_item_num);
    return -1;
}

/* Closes the gap at the first free slot, moving the later slots, with their pictures, down one. */
void Sort_item(void) {
    Global *pG = &G;
    STATUS *pSt = &St;
    s32 no;
    u32 ctr;

    no = Search_item(0);
    ctr = no + 1;
    if (no == 9) {
        Pix_clear(13);
        pG->Item_work[no].Id = ITEM_NONE;
        pG->Item_work[no].Num = 0;
        pG->Item_work[no].Size = 0;
        return;
    }
    if (no >= 0 && ctr < 10) {
        do {
            Pix_move((ctr >> 1) + ctr, ((ctr - 1) >> 1) + (ctr - 1));
            pG->Item_work[ctr - 1].Id = pG->Item_work[ctr].Id;
            pG->Item_work[ctr - 1].Num = pG->Item_work[ctr].Num;
            pG->Item_work[ctr - 1].Size = pG->Item_work[ctr].Size;
            if (pSt->Equip_item_no == ctr) {
                pSt->Equip_item_no = ctr - 1;
            }
            if (pSt->stashed_equip_no == ctr) {
                pSt->stashed_equip_no = ctr - 1;
            }
            ctr++;
        } while (ctr < pG->Max_item_num);
        Pix_clear(((ctr - 1) >> 1) + (ctr - 1));
        pG->Item_work[ctr - 1].Id = ITEM_NONE;
        pG->Item_work[ctr - 1].Num = 0;
        pG->Item_work[ctr - 1].Size = 0;
    }
}

/* Moves the slots two up (type == 1) or two down, each with its cell, and moves the selected slot with them. */
void Shift_item(u32 type) {
    Global *pG = &G;
    STATUS *pSt = &St;
    u32 i;

    if (type == 1) {
        i = pG->Max_item_num - 2;
        do {
            i--;
            pG->Item_work[i + 2].Id = pG->Item_work[i].Id;
            pG->Item_work[i + 2].Num = pG->Item_work[i].Num;
            pG->Item_work[i + 2].Size = pG->Item_work[i].Size;
            Pix_move((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (pSt->Equip_item_no < pG->Max_item_num - 2 && pSt->Equip_item_no != 0x80) {
            pSt->Equip_item_no += 2;
        } else {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_NONE;
        }
    } else {
        i = 0;
        do {
            pG->Item_work[i].Id = pG->Item_work[i + 2].Id;
            pG->Item_work[i].Num = pG->Item_work[i + 2].Num;
            pG->Item_work[i].Size = pG->Item_work[i + 2].Size;
            Pix_move((i >> 1) + i + 3, (i >> 1) + i);
            i++;
        } while (i < (pG->Max_item_num - 2));
        Set_iwork(pG->Max_item_num - 1, 0, 0, 0);
        Pix_clear(0xB);
        Set_iwork(pG->Max_item_num - 2, 0, 0, 0);
        Pix_clear(0xC);
        if (pSt->Equip_item_no < 2 || pSt->Equip_item_no == 0x80) {
            pSt->Equip_item_no = 0x80;
            pSt->Equip_item_id = ITEM_NONE;
        } else {
            pSt->Equip_item_no -= 2;
        }
    }
}

/* Puts num of item id, whose picture is at adr, in the first free slot. A two-slot item takes slots 0 and 1, and
   all the others move two up. */
void Set_item(u32 id, u32 num, s32 adr) {
    u32 work_no;

    work_no = Search_item(0);
    if (id >= ITEM_SPARK_SHOT && id < ITEM_H_GUN_BULLETS) {
        Shift_item(1);
        Set_iwork(0, id, num, 1);
        Pix_trans(0, adr);
        Set_iwork(1, id, num, 2);
        Pix_trans(1, adr + 1200);
    } else {
        Set_iwork(work_no, id, num, 0);
        Pix_trans((work_no >> 1) + work_no, adr);
    }
}

/* Puts a picture in a cell of the status texture, three cells of 40 x 30 to a row. */
void Pix_trans(u32 set_no, s32 data_addr) {
    RECT rect;

    if (G.Status_flg & STATUS_MENU_OPEN) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (set_no % 3) * 40;
        rect.y = (set_no / 3) * 30;
        image_load_rect(&gStatusPlayerTex, &rect, data_addr);
    }
}

/* Puts a picture in a cell of gItemboxTex; a two-slot item (0xE to 0x13) gets its second half, icon + 0x19320,
   in the next cell. file_head is unused. */
void Pix_trans_pl(u32 cell, s32 item_id, u32 icon, u32 file_head) {
    RECT rect;

    if (G.Status_flg & STATUS_MENU_OPEN) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (cell % 3) * 40;
        rect.y = (cell / 3) * 30;
        image_load_rect(&gItemboxTex, &rect, icon);
        if (item_id >= ITEM_SPARK_SHOT && item_id < ITEM_H_GUN_BULLETS) {
            rect.x = ((cell + 1) % 3) * 40;
            rect.y = ((cell + 1) / 3) * 30;
            image_load_rect(&gItemboxTex, &rect, icon);
            image_load_rect(&gItemboxTex, &rect, icon + 0x19320);
        }
    }
}

/* Copies an item's picture from cell base of the status texture to cell object, three cells of 40 x 30 to a row;
   only while the menu is open (STATUS_MENU_OPEN). */
void Pix_move(u32 base, u32 object) {
    RECT rect;

    if (G.Status_flg & STATUS_MENU_OPEN) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (base % 3) * 40;
        rect.y = (base / 3) * 30;
        image_move_rect(&gStatusPlayerTex, &rect, (object % 3) * 40, (object / 3) * 30);
    }
}

/* Empties a cell: copies cell 2 at (80, 0), which no slot uses, over it. */
void Pix_clear(u32 set_no) {
    RECT rect;
    u32 x;
    u32 y;

    if (G.Status_flg & STATUS_MENU_OPEN) {
        rect.x = 80;
        rect.y = 0;
        rect.w = 40;
        rect.h = 30;
        x = (set_no % 3) * 40;
        y = (set_no / 3) * 30;
        image_move_rect(&gStatusPlayerTex, &rect, x, y);
    }
}

/* Does nothing: it fills a RECT that nothing reads. */
void St_pltex_operation(u32 type) {
    RECT rect;

    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
}

s32 mugen_sw = 0;

/* Whether the weapon can fire: it has shots left (0xE needs five) or never runs out. (One
   tail for both counts: 7 instructions differ.) */
s32 Tama_ck_i(u32 id) {

    if (mugen_sw != 0) {
        return 1;
    }
    if (id == ITEM_GATLING_GUN && Flg_ck(&G.Weapon_mugen, id) != 0) {
        G.Status_flg |= STATUS_ENDLESS_WEAPON;
    }
    if (id == ITEM_S_MACHINE_GUN && G.Item_work[St.Equip_item_no].Num == 0xFF) {
        G.Status_flg |= STATUS_ENDLESS_WEAPON;
        return 1;
    }
    if (id == ITEM_R_LAUNCHER && G.Item_work[St.Equip_item_no].Num == 0xFF) {
        G.Status_flg |= STATUS_ENDLESS_WEAPON;
        return 1;
    }
    if (St.Equip_item_no != 0x80 && Flg_ck(&G.Weapon_mugen, id) != 0) {
        return 1;
    }
    if (id == ITEM_SPARK_SHOT) {
        if (St.Equip_item_no != 0x80 && G.Item_work[St.Equip_item_no].Num >= 5) {
            return 1;
        }
        return 0;
    }
    if (St.Equip_item_no != 0x80 && G.Item_work[St.Equip_item_no].Num != 0) {
        return 1;
    }
    return 0;
}

/* Spends the equipped weapon's shots, and returns 0 when there are none: one a call, four for the Spark Shot with flag
   set; two every eighth call for the machine guns, the Gatling gun and the flamethrower. Nothing is spent by a weapon
   that never runs out. */
s32 Tama_decrease_i(u32 id, u32 flag) {
    u32 item_no = St.Equip_item_no;
    u32 num = G.Item_work[item_no].Num;

    if (Flg_ck(&G.Weapon_mugen, id) != 0) {
        return 1;
    }
    if (num == 0xFF) {
        return 1;
    }
    if (id == ITEM_S_MACHINE_GUN || id == ITEM_MACHINE_GUN || id == ITEM_GATLING_GUN) {
        if (++St.Machinegun_trg < 8) {
            return 1;
        }
        St.Machinegun_trg = 0;
        if (num == 0) {
            return 0;
        }
        Set_iwork_num(item_no, --num);
    }
    if (id == ITEM_FLAMETHROWER) {
        if (++St.Machinegun_trg < 8) {
            return 1;
        }
        St.Machinegun_trg = 0;
        if (num == 0) {
            return 0;
        }
        Set_iwork_num(item_no, --num);
    }
    if (id == ITEM_SPARK_SHOT) {
        if (flag != 0) {
            num -= 4;
        } else {
            num--;
        }
        Set_iwork_num(item_no, num);
    } else {
        if (num == 0) {
            return 0;
        }
        Set_iwork_num(item_no, num - 1);
    }
    return 1;
}

/* Returns 1 when the equipped weapon's ammunition, the first of its Item_mix_data, is carried; never for the rocket
   launcher. */
u8 Tama_reload_ck(void) {
    s32 i = Search_item_id(
        Item_data_tbl[G.Item_work[St.Equip_item_no].Id].Item_mix_data->Object_item_id);

    if (St.Equip_item_id == ITEM_R_LAUNCHER) {
        return 0;
    }
    return i >= 0;
}

/* Reloads the equipped weapon from the first item of its mix list: by the most a slot holds (Item_max), or by all
   that is left, which empties that item's slot. */
void Tama_reload(void) {
    ITEM_DATA *tbl_ptr = Item_data_tbl;
    Global *pG = &G;
    ITEM_DATA *e;
    u32 max;
    s32 i;

    e = &tbl_ptr[pG->Item_work[St.Equip_item_no].Id];
    max = e->Item_max;
    i = Search_item_id(e->Item_mix_data->Object_item_id);
    if (max < pG->Item_work[i].Num) {
        pG->Item_work[i].Num -= max;
    } else {
        max = pG->Item_work[i].Num;
        pG->Item_work[i].Id = ITEM_NONE;
        Sort_item();
    }
    Set_iwork_num(St.Equip_item_no, G.Item_work[St.Equip_item_no].Num + max);
}

/* How far the cursor moves from the main item to the sub one (type: Add_cp_x0 and y0) or back (x1 and y1): across
   by the columns and the item's width, down by 3 a row. (Both arms of each row test give the same
   distance; without the test 16 instructions differ.) */
void Check_cursol_distance(u32 type) {
    STATUS *pSt = &St;
    u32 size;

    if (type != 0) {
        size = G.Item_work[pSt->Icursol_sub].Size;
        if (pSt->Icursol_main & 1) {
            if (size != 0) {
                pSt->Add_cp_x0 = -2;
            } else if (!(pSt->Icursol_sub & 1)) {
                pSt->Add_cp_x0 = -4;
            } else {
                pSt->Add_cp_x0 = 0;
            }
        } else if (size != 0) {
            pSt->Add_cp_x0 = 2;
        } else if (pSt->Icursol_sub & 1) {
            pSt->Add_cp_x0 = 4;
        } else {
            pSt->Add_cp_x0 = 0;
        }
        if (pSt->Icursol_main > pSt->Icursol_sub) {
            pSt->Add_cp_y0 = -((pSt->Icursol_main >> 1) - (pSt->Icursol_sub >> 1)) * 3;
        } else {
            pSt->Add_cp_y0 = ((pSt->Icursol_sub >> 1) - (pSt->Icursol_main >> 1)) * 3;
        }
    } else {
        size = G.Item_work[pSt->Icursol_main].Size;
        if (pSt->Icursol_main & 1) {
            if (size != 0) {
                if (pSt->Icursol_sub & 1) {
                    pSt->Add_cp_x1 = -2;
                } else {
                    pSt->Add_cp_x1 = 2;
                }
            } else if (!(pSt->Icursol_sub & 1)) {
                pSt->Add_cp_x1 = 4;
            } else {
                pSt->Add_cp_x1 = 0;
            }
        } else if (size != 0) {
            if (pSt->Icursol_sub & 1) {
                pSt->Add_cp_x1 = -2;
            } else {
                pSt->Add_cp_x1 = 2;
            }
        } else if (pSt->Icursol_sub & 1) {
            pSt->Add_cp_x1 = -4;
        } else {
            pSt->Add_cp_x1 = 0;
        }
        if (pSt->Icursol_main > pSt->Icursol_sub) {
            pSt->Add_cp_y1 = ((pSt->Icursol_main >> 1) - (pSt->Icursol_sub >> 1)) * 3;
        } else {
            pSt->Add_cp_y1 = -((pSt->Icursol_sub >> 1) - (pSt->Icursol_main >> 1)) * 3;
        }
    }
}

u16 gItemIconFiles[] = {
    0x14D8, 0x14D9, 0x14DA, 0x14DB, 0x14DC, 0x14DD, 0x14DE, 0x14DF, 0x14E0, 0x14E1, 0x14E2, 0x14E3,
    0x14E4, 0x14E5, 0x14E6, 0x14E7, 0x14E8, 0x14E9, 0x14EA, 0x14EB, 0x14EC, 0x14ED, 0x14EE, 0x14EF,
    0x14F0, 0x14F1, 0x14F2, 0x14F3, 0x14F4, 0x14F5, 0x14F6, 0x14F7, 0x14F8, 0x14F9, 0x14FA, 0x14FB,
    0x14FC, 0x14FD, 0x14FE, 0x14FF, 0x1500, 0x1501, 0x1502, 0x1503, 0x1504, 0x1505, 0x1506, 0x1507,
    0x1508, 0x1509, 0x150A, 0x150B, 0x150C, 0x150D, 0x150E, 0x150F, 0x1510, 0x1511, 0x1512, 0x1513,
    0x1514, 0x1515, 0x1516, 0x1517, 0x1518, 0x1519, 0x151A, 0x151B, 0x151C, 0x151D, 0x151E, 0x151F,
    0x1520, 0x1521, 0x1522, 0x1523, 0x1524, 0x1525, 0x1526, 0x1527, 0x1528, 0x1529, 0x152A, 0x152B,
    0x152C, 0x152D, 0x152E, 0x152F, 0x1530, 0x1531, 0x1532, 0x1533, 0x1534, 0x1535, 0x1536, 0x1537,
    0x1538, 0x1539, 0x153A, 0x153B, 0x153C, 0x153D, 0x153E, 0x153F, 0x1540, 0x1541, 0, 0,
};

/* loads the 0x6A "ITPS" pictures to dst, each 8-aligned; returns the end */
void *status_load_itps_pictures(void *dst) {
    s32 i;

    for (i = 0; i < 0x6A; i++) {
        dst = (void *)(((u32)dst + 7) & ~7);
        dst = (u8 *)dst + Cd_read(gItemIconFiles[i], dst, 0, "ITPS");
    }
    return dst;
}
