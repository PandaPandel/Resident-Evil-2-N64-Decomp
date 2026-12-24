#ifndef SCE_H
#define SCE_H

/* The rooms' scripts: the opcodes (sce1.cpp, sce2.cpp; their table is sce0.cpp's), the areas that start them (sce_at.cpp)
   and the scrolling textures. */

#include "common.h"
#include "game.h"

/* Adds d to both u16 halves of w, each wrapped (signed %) at 0xFFFF. */
#define SCROLL_ADD(w, d) \
    ((((s32)(((w) >> 16) + (d)) % 0xFFFF) << 16) | ((s32)(((w) & 0xFFFF) + (d)) % 0xFFFF))

/* An event script runner: Data walks the bytecode, pWork is the actor it drives. */
typedef struct SCE_TASK {
    /* 0x000 */ u8 Routine0;
    /* 0x001 */ u8 Status;          /* 0: free, 1: running */
    /* 0x002 */ s8 Sub_ctr;           /* nesting level: indexes Ifel_ctr, Loop_ctr and Lcnt */
    /* 0x003 */ u8 Task_level;
    /* 0x004 */ s8 Ifel_ctr[4];
    /* 0x008 */ s8 Loop_ctr[4];
    /* 0x00C */ u8 Loop_if_class[4][4];      /* saved Ifel_ctr values, per Sub_ctr, per Loop_ctr[Sub_ctr] */
    /* 0x01C */ u8 *Data;
    /* 0x020 */ u8 *Lstack[4][4];   /* saved pcs, per Sub_ctr, per Loop_ctr[Sub_ctr] */
    /* 0x060 */ u8 *Lbreak[4][4];   /* return pcs, per Sub_ctr, per Loop_ctr[Sub_ctr] */
    /* 0x0A0 */ s16 Lcnt[4][4];   /* per Sub_ctr, per Loop_ctr[Sub_ctr] */
    /* 0x0C0 */ u8 *Stack[4][8];   /* call stacks, one per Sub_ctr; pS_SP points into the current one */
    /* 0x140 */ u8 **pS_SP;
    /* 0x144 */ u8 *Ret_addr[4];      /* pcs saved per Sub_ctr */
    /* 0x154 */ ENEMY_WORK *pWork;
    /* 0x158 */ s16 Spd_x;
    /* 0x15A */ s16 Spd_y;
    /* 0x15C */ s16 Spd_z;
    /* 0x15E */ s16 Dspd_x;
    /* 0x160 */ s16 Dspd_y;
    /* 0x162 */ s16 Dspd_z;
    /* 0x164 */ s16 Aspd_x;
    /* 0x166 */ s16 Aspd_y;
    /* 0x168 */ s16 Aspd_z;
    /* 0x16A */ s16 Adspd_x;
    /* 0x16C */ s16 Adspd_y;
    /* 0x16E */ s16 Adspd_z;
    /* 0x170 */ s32 R_no_bak;
} SCE_TASK;

/* The condition opcodes: each returns its truth (While_main ands/ors them). */
typedef s32 (*SceOpFunc)(SCE_TASK *script);

/* Bytecode records (one opcode byte, then its operands). */
typedef struct SceOpVec {
    /* 0x0 */ u8 op;
    /* 0x1 */ u8 id;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ s16 z;
} SceOpVec;

typedef struct SceOpJump {
    /* 0x0 */ u8 op;
    /* 0x1 */ u8 pad1;
    /* 0x2 */ u16 offset;
} SceOpJump;

typedef struct SceOpHalf {
    /* 0x0 */ u8 op;
    /* 0x1 */ u8 id;
    /* 0x2 */ s16 value;
} SceOpHalf;

/* The table at Sce (the 14 event scripts, Event_exec's slots) and the random seed
   kept after it. */
typedef struct SCENARIO {
    /* 0x0000 */ SCE_TASK Sce_task[14];
    /* 0x1458 */ u32 Random_base;
    /* 0x145C */ u8 *pCScd;
    /* 0x1460 */ ENEMY_WORK *pC_em;
    /* 0x1464 */ u8 Type;
    /* 0x1465 */ u8 Cut_old;
    /* 0x1466 */ u8 C_id;
    /* 0x1467 */ u8 C_model_type;
    /* 0x1468 */ u8 C_kind;
    /* 0x1469 */ u8 Mizu_div_max;
    /* 0x146A */ u8 Mizu_div_ctr;
    /* 0x146B */ u8 Rbj_reset_flg;
    /* 0x146C */ u8 Se_tmp0;
    /* 0x146D */ u8 Se_tmp1;
    /* 0x146E */ u8 Se_vol;   /* saved Volume_Se; 0xFF = none */
} SCENARIO;

/* A flag bank: 32 flags per word, MSB first (a u8 flag number reaches 8 words). A struct, not a
   bare u32 pointer: the bytes of Ck need it so. */
typedef struct FlagBank {
    /* 0x00 */ u32 bits[8];
} FlagBank;

/* The record event handlers like Sce_Event receive. */
typedef struct SceAtEvent {
    /* 0x0 */ u16 task_level;
    /* 0x2 */ u8 pad2;
    /* 0x3 */ u8 evt_no;
} SceAtEvent;

/* sce0.cpp */
void Sce_aot_init(void);
void Sce_model_init(void);
void Sce_scheduler_set(void);
extern RoomOmodel *gRandomItemModels;
s32 Em_kind_search(u32 Id);
void Sce_test_init(void);
extern SceOpFunc Sce_jmp_tbl[];
extern SCENARIO Sce;
void Sce_rnd_set(void);
void Event_init(SCE_TASK *pSce, u32 Evt_no);
void Event_exec(u32 Task_level, u32 Evt_no); /* script id in slot (or the first idle one of a range) */
void Sce_work_clr(void);
void Sce_work_clr_set(void);
void Sce_se_set(void);
void Sce_col_chg_init(void);
void Sce_mirror_init(void);
void Sce_kirakira_set(void);
void sce_update_dark_fade(void);
void Sce_scheduler_main(void);
void Sce_scheduler(void);

/* sce1.cpp */
s32 Break_point(SCE_TASK *pSce);
s32 Nop(SCE_TASK *pSce);
s32 Evt_end(SCE_TASK *pSce);
s32 Evt_next(SCE_TASK *pSce);
s32 Evt_chain(SCE_TASK *pSce);
s32 Evt_exec(SCE_TASK *pSce);
s32 Evt_kill(SCE_TASK *pSce);
s32 Ifel_ck(SCE_TASK *pSce);
s32 Else_ck(SCE_TASK *pSce);
s32 Endif(SCE_TASK *pSce);
s32 Sleep(SCE_TASK *pSce);
s32 Sleeping(SCE_TASK *pSce);
s32 Wsleep(SCE_TASK *pSce);
s32 Wsleeping(SCE_TASK *pSce);
s32 For(SCE_TASK *pSce);
s32 For2(SCE_TASK *pSce);
s32 Next(SCE_TASK *pSce);
s32 While(SCE_TASK *pSce);
s32 Ewhile(SCE_TASK *pSce);
s32 Do(SCE_TASK *pSce);
s32 Edwhile(SCE_TASK *pSce);
s32 Switch(SCE_TASK *pSce);
s32 Case(SCE_TASK *pSce);
s32 Default(SCE_TASK *pSce);
s32 Eswitch(SCE_TASK *pSce);
s32 Goto(SCE_TASK *pSce);
s32 Gosub(SCE_TASK *pSce);
s32 Return(SCE_TASK *pSce);
s32 Break(SCE_TASK *pSce);
s32 Work_copy(SCE_TASK *pSce);
s32 Rbj_reset(SCE_TASK *pSce);
s32 Ck(SCE_TASK *pSce);
s32 Set(SCE_TASK *pSce);
s32 Cmp(SCE_TASK *pSce);
s32 Save(SCE_TASK *pSce);
s32 Copy(SCE_TASK *pSce);
s32 Calc(SCE_TASK *pSce);
s32 Calc2(SCE_TASK *pSce);
s32 Sce_rnd(SCE_TASK *pSce);
s32 Cut_chg(SCE_TASK *pSce);
s32 Cut_old(SCE_TASK *pSce);
s32 Cut_auto(SCE_TASK *pSce);
s32 Cut_replace(SCE_TASK *pSce);
s32 Cut_be_set(SCE_TASK *pSce);
s32 Message_on(SCE_TASK *pSce);
s32 Aot_set(SCE_TASK *pSce);
s32 Aot_set_4p(SCE_TASK *pSce);
s32 Door_aot_set(SCE_TASK *pSce);
s32 Door_aot_set_4p(SCE_TASK *pSce);
s32 Item_aot_set(SCE_TASK *pSce);
s32 Item_aot_set_4p(SCE_TASK *pSce);
s32 Aot_reset(SCE_TASK *pSce);
s32 Aot_on(SCE_TASK *pSce);
s32 Obj_model_set(SCE_TASK *pSce);
s32 Super_set(SCE_TASK *pSce);
s32 Super_on(SCE_TASK *pSce);
s32 Super_reset(SCE_TASK *pSce);
s32 Work_set(SCE_TASK *pSce);
s32 Parts_set(SCE_TASK *pSce);
s32 Speed_set(SCE_TASK *pSce);
s32 Add_speed(SCE_TASK *pSce);
s32 Add_aspeed(SCE_TASK *pSce);
s32 Pos_set(SCE_TASK *pSce);
s32 Dir_set(SCE_TASK *pSce);
s32 Member_set(SCE_TASK *pSce);
s32 Member_set2(SCE_TASK *pSce);
s32 Member_copy(SCE_TASK *pSce);
s32 Member_cmp(SCE_TASK *pSce);
s32 Member_calc(SCE_TASK *pSce);
s32 Member_calc2(SCE_TASK *pSce);
s32 Dir_ck(SCE_TASK *pSce);
void item_randomize_room_items(void);
extern s32 gRandomItemPlayerKind;
s32 While_main(SCE_TASK *pSce, u8 *pData, u8 Ofs);
void Calc_branch(u32 Exp, s16 *Ans, s32 Num);
extern u16 gSceByteVarCount;   /* counts byte variables handed out by Load_member_addr_branch */
void *Load_member_addr_branch(ENEMY_WORK *pW, u32 Member);   /* a work variable's address by id */
void Member_set_branch(ENEMY_WORK *pW, u32 Member, s32 D0);
s32 Load_member_branch(ENEMY_WORK *pW, u32 Member);   /* a work field's value by id (lhu/lbu, no sign) */
extern FlagBank *Flg_addr[];
void Cut_chg_main(u32 Cut_no);

/* sce2.cpp */
extern s32 gTexColourChangeFrame;
MATRIX *Get_matrix(s8 Work_kind, s8 Work_no);
s32 Se_on(SCE_TASK *pSce);
s32 Sca_id_set(SCE_TASK *pSce);
s32 Sce_espr_on(SCE_TASK *pSce);
s32 Plc_motion(SCE_TASK *pSce);
s32 Plc_ret(SCE_TASK *pSce);
s32 Plc_flg(SCE_TASK *pSce);
s32 Sce_em_set(SCE_TASK *pSce);
s32 Col_chg_set(SCE_TASK *pSce);
s32 Plc_gun(SCE_TASK *pSce);
s32 Sce_espr_kill(SCE_TASK *pSce);
s32 Sce_key_ck(SCE_TASK *pSce);
s32 Sce_trg_ck(SCE_TASK *pSce);
s32 Sce_bgm_control(SCE_TASK *pSce);
s32 Sce_espr_control(SCE_TASK *pSce);
s32 Sce_espr3d_on(SCE_TASK *pSce);
s32 Sce_bgmtbl_set(SCE_TASK *pSce);
s32 Plc_rot(SCE_TASK *pSce);
s32 Xa_on(SCE_TASK *pSce);
s32 sce_op_weapon_chg(SCE_TASK *script);
s32 Plc_cnt(SCE_TASK *pSce);
s32 Sce_shake_on(SCE_TASK *pSce);
s32 Mizu_div_set(SCE_TASK *pSce);
s32 Keep_Item_ck(SCE_TASK *pSce);
s32 Xa_vol(SCE_TASK *pSce);
s32 Kage_set(SCE_TASK *pSce);
s32 Sce_Item_lost(SCE_TASK *pSce);
s32 Plc_gun_eff(SCE_TASK *pSce);
s32 Sce_espr_on2(SCE_TASK *pSce);
s32 Sce_espr_kill2(SCE_TASK *pSce);
s32 Plc_stop(SCE_TASK *pSce);
s32 Light_kido_set(SCE_TASK *pSce);
s32 Sce_scr_move(SCE_TASK *pSce);
s32 Movie_on(SCE_TASK *pSce);
s32 Splc_ret(SCE_TASK *pSce);
s32 Splc_sce(SCE_TASK *pSce);
s32 Mirror_set(SCE_TASK *pSce);
s32 Sce_fade_adjust(SCE_TASK *pSce);
s32 Sce_espr3d_on2(SCE_TASK *pSce);
s32 Sce_Item_get(SCE_TASK *pSce);
s32 Sce_line_start(SCE_TASK *pSce);
s32 Sce_line_main(SCE_TASK *pSce);
s32 Sce_line_end(SCE_TASK *pSce);
s32 Sce_parts_bomb(SCE_TASK *pSce);
s32 Sce_parts_down(SCE_TASK *pSce);
s32 Light_color_set(SCE_TASK *pSce);
s32 Light_pos_set2(SCE_TASK *pSce);
s32 Light_kido_set2(SCE_TASK *pSce);
s32 Se_vol(SCE_TASK *pSce);
s32 sce_op_item_cmp(SCE_TASK *script);
s32 sce_op_espr_task(SCE_TASK *script);
s32 sce_op_plc_heal(SCE_TASK *script);
s32 sce_op_st_map_hint(SCE_TASK *script);
s32 sce_op_poison_ck(SCE_TASK *script);
s32 sce_op_poison_clr(SCE_TASK *script);
s32 sce_op_item_lost2(SCE_TASK *script);
s32 sce_op_partner_life_reset(SCE_TASK *script);
s32 sce_op_rumble_set0(SCE_TASK *script);
s32 sce_op_rumble_set1(SCE_TASK *script);
s32 sce_op_rumble_fade(SCE_TASK *script);
s32 Flr_set(SCE_TASK *pSce);
s32 Sce_fade_set(SCE_TASK *pSce);
s32 sce_op_em_pos_ck(SCE_TASK *script);
s32 Light_color_set2(SCE_TASK *pSce);
s32 Light_pos_set(SCE_TASK *pSce);
s32 Plc_dest(SCE_TASK *pSce);
s32 Plc_neck(SCE_TASK *pSce);

/* sce_at.cpp */
s32 Water_ck(s32 Pos_x, s32 Pos_z);
extern SCE_AOT *gSceAtCurrent;
void Item_box_entrance(void);
void Save_entrance(void);
u8 Floor_check(s32 check_x, s32 check_z, u32 nfloor);
extern s32 (*Sce_at_jump_tbl[])(void *pAot);
void Sce_at(void);

/* line_scr.cpp */
void Scr_quake(u32 Amp);
void Scr_effect(void);

#endif
