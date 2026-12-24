#ifndef STATUS_H
#define STATUS_H

#include "draw.h"
#include "gfx.h"
#include "model.h"

/* The status screen: status.cpp, st_sub00.cpp to st_sub02.cpp and st_sub04.cpp. */

/* One way an item combines (Check_item_mix). */
typedef struct ItemMix {
    /* 0x0 */ u8 Object_item_id; /* with this item */
    /* 0x1 */ u8 Mix_type; /* the kind of mix */
    /* 0x2 */ u8 Result_item; /* what it makes */
    /* 0x3 */ s8 Mixed_pix_no; /* and its picture, -1 for none */
} ItemMix; /* size = 0x4 */

/* A file's last page, and the height of its picture in the list (St_disp_file). */
typedef struct FilePages {
    /* 0x0 */ u16 Page_max;
    /* 0x2 */ u16 Back_h;
} FilePages; /* size = 0x4 */

/* One upright line of a heart trace: its top and its height. */
typedef struct EcgLine {
    /* 0x0 */ u8 Y;
    /* 0x1 */ u8 H;
} EcgLine; /* size = 0x2 */

typedef struct ITEM_DATA {
    /* 0x0 */ u8 Item_max;
    /* 0x1 */ u8 Item_attribute; /* low nibble: St_disp_name */
    /* 0x2 */ u8 Item_num_col; /* how print_num draws the count: ITEM_NUM_ */
    /* 0x3 */ u8 Item_mix_num; /* entries at Item_mix_data */
    /* 0x4 */ ItemMix *Item_mix_data;
} ITEM_DATA; /* size = 0x8 */

/* The status screen's state (St). */
typedef struct STATUS {
    /* 0x00 */ u8 Main_rtn;
    /* 0x01 */ u8 Sub_rtn0;
    /* 0x02 */ u8 Sub_rtn1; /* a menu's state */
    /* 0x03 */ u8 Sub_rtn2; /* frames in that state */
    /* 0x04 */ u8 Sub_rtn3;
    /* 0x05 */ u8 Sub_rtn4;
    /* 0x06 */ u8 Sub_rtn5;
    /* 0x07 */ u8 Sub_rtn6;
    /* 0x08 */ u8 Equip_item_no;
    /* 0x09 */ u8 Equip_item_no_old;
    /* 0x0A */ u8 Equip_item_id;
    /* 0x0B */ u8 Equip_item_id_old;
    /* 0x0C */ u8 Icursol_main;
    /* 0x0D */ u8 Icursol_sub;
    /* 0x0E */ u8 Mcursol0;
    /* 0x0F */ u8 Mcursol1;
    /* 0x10 */ u8 St_type;
    /* 0x11 */ s8 F_sel_book;
    /* 0x12 */ s8 F_sel_file;
    /* 0x13 */ u8 F_page_no;
    /* 0x14 */ u8 Itembox_tpage;
    /* 0x15 */ u8 Fread_char;
    /* 0x16 */ u8 Exit_flg;
    /* 0x17 */ u8 Same_id_work_no; /* the Item_work entry found (St_get_check) */
    /* 0x18 */ u8 Using_item_no;
    /* 0x19 */ u8 File_flg;
    /* 0x1A */ u8 Map_no; /* the entry picked (Check_map_no) */
    /* 0x1B */ u8 Pl_chenge_flg;
    /* 0x1C */ s8 Add_cp_x0;
    /* 0x1D */ u8 Add_cp_y0;
    /* 0x1E */ s8 X0; /* x and y nudges (St_disp_cursol0 reads them with lb) */
    /* 0x1F */ s8 Y0;
    /* 0x20 */ s8 Add_cp_x1;
    /* 0x21 */ u8 Add_cp_y1;
    /* 0x22 */ s8 X1; /* x and y nudges (St_disp_cursol1 reads them with lb) */
    /* 0x23 */ s8 Y1;
    /* 0x24 */ u8 Ibox_sel; /* first entry shown, mod 64 */
    /* 0x25 */ s8 Ibox_moxe; /* scroll offset */
    /* 0x26 */ u8 Mixed_id;
    /* 0x27 */ u8 Mixed_pix_no;
    /* 0x28 */ u8 blink_timer0;
    /* 0x29 */ u8 blink_sw0;
    /* 0x2A */ u8 blink_timer1;
    /* 0x2B */ u8 blink_sw1;
    /* 0x2C */ s16 Machinegun_trg; /* shots since the last round was taken: one round lasts eight (Tama_decrease_i) */
    /* 0x2E */ s16 Goffset_add;
    /* 0x30 */ s16 F_move_x;
    /* 0x32 */ s16 F_move_y;
    /* 0x34 */ s16 Itemlist_pos_x;
    /* 0x36 */ s16 Itemlist_pos_y;
    /* 0x38 */ s16 Message_pos_x;
    /* 0x3A */ s16 Message_pos_y;
    /* 0x3C */ s16 Status_pos_x;
    /* 0x3E */ s16 Status_pos_y;
    /* 0x40 */ s16 Sub_pos_x;
    /* 0x42 */ s16 Sub_pos_y;
    /* 0x44 */ s16 Menu0_pos_x;
    /* 0x46 */ s16 Menu0_pos_y;
    /* 0x48 */ s16 Menu1_pos_x;
    /* 0x4A */ s16 Menu1_pos_y;
    /* 0x4C */ s16 Frame_pos_x;
    /* 0x4E */ s16 Frame_pos_y;
    /* 0x50 */ s16 Ibox_pos_x;
    /* 0x52 */ s16 Ibox_pos_y;
    /* 0x54 */ s16 Map_pos_x;
    /* 0x56 */ s16 Map_pos_y;
    /* 0x58 */ s16 Map_offset_x;
    /* 0x5A */ s16 Map_offset_y;
    /* 0x5C */ s16 File_pos_x;
    /* 0x5E */ u16 File_pos_y;
    /* 0x60 */ s16 Ecg_x;
    /* 0x62 */ s8 Recover_type;
    /* 0x63 */ s8 Ecg_rtn;
    /* 0x64 */ s16 Heal_x;
    /* 0x66 */ s16 Cure_y;
    /* the file menu's: per list, a binder and then its file tags, from 10 * list on */
    /* 0x68 */ MODEL_WORK Fmodel[50];
    /* 0x3588 */ u16 Add_life;
    /* 0x358A */ u8 map_hint;
    /* 0x358B */ u8 equip_stashed;
    /* 0x358C */ u8 stashed_equip_no; /* a slot of G.Item_work, like Equip_item_no (Sort_item) */
    /* 0x358D */ u8 stashed_equip_id; /* Equip_item_id, saved beside stashed_equip_no by St_exit */
} STATUS;

/* 0x10-byte records at gWorkHeap + 0x3B8F0 and + 0x3B910 (St_init_itembox). */
/* A 16-byte record of a Map_info list. */
typedef struct MAP_DATA {
    /* 0x0 */ u8 U;
    /* 0x1 */ u8 V;
    /* 0x2 */ u8 W;
    /* 0x3 */ u8 H;
    /* 0x4 */ s16 C_pos_x;
    /* 0x6 */ s16 C_pos_y;
    /* 0x8 */ s16 B_pos_x;
    /* 0xA */ s16 B_pos_y;
    /* 0xC */ u8 Map_flg;
    /* 0xD */ u8 Change_flag;
    /* 0xE */ u8 Pl0_flg;
    /* 0xF */ u8 Pl1_flg;
} MAP_DATA; /* size = 0x10 */

typedef struct MapSheet {
    /* 0x0 */ MAP_DATA *rooms; /* count records */
    /* 0x4 */ u8 count;
    /* 0x5 */ u8 reveal_flag;
    /* 0x6 */ u16 image_idx;
} MapSheet; /* size = 0x8 */

/* status.cpp */
void Status_init(void);
void Status_init_m(void);
void Status_screen(void);
void St_fade_out_set(void);
void St_fade_out_wait(void);
void St_chenge_pl(u32 pl_id);
s32 St_file_set(u32 file_no);
void St_room_set(void);
void St_disp_name(s32 x, s32 y, u32 at, u32 id);
void Set_iwork(u32 no, u32 id, u32 num, u32 size);
void Set_iwork_num(u32 no, u32 num);
s32 Check_pl_life(void);
s32 Check_item_space(u32 id);
s32 Check_item_mix(void);
u32 Search_item(u32 type);
s32 Search_item_id(u32 id);
void Sort_item(void);
void Shift_item(u32 type);
void Set_item(u32 id, u32 num, s32 adr);
void Pix_trans(u32 set_no, s32 data_addr);
void Pix_trans_pl(u32 cell, s32 item_id, u32 icon, u32 file_head);
void Pix_move(u32 base, u32 object);
void Pix_clear(u32 set_no);
s32 Tama_ck_i(u32 id);
s32 Tama_decrease_i(u32 id, u32 flag);
u8 Tama_reload_ck(void);
void Tama_reload(void);
void Check_cursol_distance(u32 type);
void *status_load_itps_pictures(void *dst); /* loads the "ITPS" pictures to the records it is given, returns the end */

extern s32 mugen_sw;
extern STATUS St;
extern u8 bk_cut;
extern LIGHT_CUT_DATA *bk_light;
extern TexImageHeader gStatusPlayerTex;
extern TexImageHeader gItemboxTex; /* status_load_textures reads this one and keeps a copy */
extern TexImageHeader gItemboxIconTex;
extern TexImageHeader gStatusCommonTex;

extern u16 gItemIconFiles[]; /* the file of each "ITP" entry */

/* st_sub00.cpp */
void St_com_inspect(void);
void St_com_mix(void);
void St_com_use_equip(void);
void move_file_tag(u32 type);
void St_init00(void);
void St_main00(void);
void St_menu0_file(void);
s32 Check_map_no(u32 stage, u32 room);
void St_init03(void);
void St_main03(void);
void map_hint_draw(void);
void map_hint_open(void);
void map_hint_frame(void);

extern TexImageHeader gFilePageTex;
extern u16 gItemPictureFiles[];
extern s32 gFileTagModelSelected;
extern s32 gFileTagModel;
extern TexImageHeader gItemPictureTex;

/* st_sub01.cpp */
void St_init01(void);
void St_main01(void);
void St_select_menu_m(void);
void St_select_item_m(void);
void Exchange_item(void);
void St_init_itembox(void);
void St_disp_itembox(void);

/* st_sub02.cpp */
void file_load_text(void);
void St_init02(void);
void St_main02(void);
void St_get_check(void);
void St_get_item(void);
void St_disp_file2(void);
void St_get_file(void);

extern u8 gIsExFileOpen;
extern s16 f_x;
extern s16 f_y;
extern s16 xx;
extern s16 yy;
extern s32 add_y;
extern s32 gPickupUnused; /* not read anywhere */
extern u8 gPickupPictureMoveCount;

/* st_sub04.cpp */
void St_init_disp_num(void);
void St_disp_num(void);
SPRT *print_num(SPRT *sp, u32 in, u32 pos, u32 mode);
void St_init_disp_cursol0(void);
void St_disp_cursol0(u32 type); /* never masks its argument: callers pass a byte */
void St_init_disp_cursol1(void);
void St_disp_cursol1(u32 type);
void St_init_disp_face(void);
void St_disp_face(void);
void St_init_disp_message(void);
void St_disp_message(void);
void St_init_disp_frame(u32 type);
void St_disp_frame(u32 type);
void St_init_disp_menu0(void);
void St_disp_menu0(void);
void St_init_disp_menu1(u32 ctype, u32 wtype);
void St_disp_menu1(u32 wtype);
void St_init_disp_itemlist(void);
void St_disp_itemlist(void);
void St_init_disp_equip(void);
void St_disp_equip(void);
void St_init_disp_wall(void);
void St_disp_wall(void);
void St_init_disp_ECG(void);
void St_disp_ECG(u32 type);
void St_init_disp_itp(u32 type);
void St_disp_itp(u32 type);
void St_init_disp_filesel(s32 buf);
void St_disp_filesel(void);
void St_init_disp_file(void *buf);
void St_disp_file(void);
void ST_Om_trans(void);
void model_disp(MODEL_WORK *pOm, u32 type, u32 no);

/* item_data.c */
extern MAP_DATA Map_stage3_0[];
extern MAP_DATA Map_stage3_0_Claire[];
extern FilePages gExFileData[];
extern ITEM_DATA Item_data_tbl[];
extern FilePages File_data[];
extern MapSheet Map_info[];
extern EcgLine Ecg_normal_tbl[]; /* the status screen's heart traces, one per condition (Ecg_line_tbl) */
extern EcgLine Ecg_caution0_tbl[];
extern EcgLine Ecg_caution1_tbl[];
extern EcgLine Ecg_danger_tbl[];
extern EcgLine Ecg_poison_tbl[];

/* The status screen's sprites: gWorkHeap + 0x3BB64, or + 0x3C004 when that is higher (it always is). */
static inline SPRT *status_sprites(void) {
    SPRT *p;
    SPRT *q;

    q = (SPRT *)(gWorkHeap + 0x3C004);
    p = (SPRT *)(gWorkHeap + 0x3BB64);
    if (p < q) {
        p = q;
    }
    return p;
}

#endif
