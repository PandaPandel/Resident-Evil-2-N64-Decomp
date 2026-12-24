#include "common.h"
#include "game.h"
#include "main.h"
#include "room.h"
#include "sce.h"

u8 em_se_tbl[] = {
    3, 0, 5, 0, 6, 0, 0x24, 0, 0x2E, 0, 0x2F, 0, 0xC, 0, 0xD, 0,
    0xE, 0, 0x33, 0, 0xF, 0, 0x10, 0, 0x12, 0, 0x13, 0, 0x30, 0, 0x32, 0,
    0x14, 0, 0x16, 0, 0x17, 0, 0x18, 0, 0x1C, 0, 0x21, 0, 0x23, 0, 0x22, 0,
    0x26, 0, 0x27, 0, 0x1A, 0, 0x28, 0, 0, 0x1D, 0, 0x1E, 0, 0x1F, 0, 0x20,
    1, 2, 3, 4, 3, 6, 3, 0x2A, 3, 0xA, 3, 0x1F, 3, 0x20, 4, 6,
    5, 6, 5, 0xA, 5, 0x11, 5, 0x1F, 5, 0x20, 6, 0x2B, 6, 0x1F, 6, 0x20,
    7, 8, 7, 0x29, 9, 0x29, 9, 0xB, 9, 0x2D, 0x25, 0x1F, 0x25, 0x20, 0x2A, 0x2B,
    0x2A, 0x2C, 0x2E, 0x20, 0x2F, 0x20, 0x14, 0x15, 0x12, 0x20, 0x1C, 0x20, 0x23, 0x1F, 0x23, 0x20,
    0x31, 0x28, 0x10, 0x1F, 0x10, 0x20, 0x16, 0x1F, 0x16, 0x20, 0x17, 0x28, 0x13, 0x1F, 0x13, 0x20,
    0xFF, 0, 0, 0,
};

RoomOmodel *gRandomItemModels = NULL;

SceOpFunc Sce_jmp_tbl[] = {
    Nop,
    Evt_end,
    Evt_next,
    Evt_chain,
    Evt_exec,
    Evt_kill,
    Ifel_ck,
    Else_ck,
    Endif,
    Sleep,
    Sleeping,
    Wsleep,
    Wsleeping,
    For,
    Next,
    While,
    Ewhile,
    Do,
    Edwhile,
    Switch,
    Case,
    Default,
    Eswitch,
    Goto,
    Gosub,
    Return,
    Break,
    For2,
    Break_point,
    Work_copy,
    Nop,
    Nop,
    Nop,
    Ck,
    Set,
    Cmp,
    Save,
    Copy,
    Calc,
    Calc2,
    Sce_rnd,
    Cut_chg,
    Cut_old,
    Message_on,
    Aot_set,
    Obj_model_set,
    Work_set,
    Speed_set,
    Add_speed,
    Add_aspeed,
    Pos_set,
    Dir_set,
    Member_set,
    Member_set2,
    Se_on,
    Sca_id_set,
    Flr_set,
    Dir_ck,
    Sce_espr_on,
    Door_aot_set,
    Cut_auto,
    Member_copy,
    Member_cmp,
    Plc_motion,
    Plc_dest,
    Plc_neck,
    Plc_ret,
    Plc_flg,
    Sce_em_set,
    Col_chg_set,
    Aot_reset,
    Aot_on,
    Super_set,
    Super_reset,
    Plc_gun,
    Cut_replace,
    Sce_espr_kill,
    Door_model_set,
    Item_aot_set,
    Sce_key_ck,
    Sce_trg_ck,
    Sce_bgm_control,
    Sce_espr_control,
    Sce_fade_set,
    Sce_espr3d_on,
    Member_calc,
    Member_calc2,
    Sce_bgmtbl_set,
    Plc_rot,
    Xa_on,
    sce_op_weapon_chg,
    Plc_cnt,
    Sce_shake_on,
    Mizu_div_set,
    Keep_Item_ck,
    Xa_vol,
    Kage_set,
    Cut_be_set,
    Sce_Item_lost,
    Plc_gun_eff,
    Sce_espr_on2,
    Sce_espr_kill2,
    Plc_stop,
    Aot_set_4p,
    Door_aot_set_4p,
    Item_aot_set_4p,
    Light_pos_set,
    Light_kido_set,
    Rbj_reset,
    Sce_scr_move,
    Parts_set,
    Movie_on,
    Splc_ret,
    Splc_sce,
    Super_on,
    Mirror_set,
    Sce_fade_adjust,
    Sce_espr3d_on2,
    Sce_Item_get,
    Sce_line_start,
    Sce_line_main,
    Sce_line_end,
    Sce_parts_bomb,
    Sce_parts_down,
    Light_color_set,
    Light_pos_set2,
    Light_kido_set2,
    Light_color_set2,
    Se_vol,
    sce_op_item_cmp,
    sce_op_espr_task,
    sce_op_plc_heal,
    sce_op_st_map_hint,
    sce_op_em_pos_ck,
    sce_op_poison_ck,
    sce_op_poison_clr,
    sce_op_item_lost2,
    sce_op_partner_life_reset,
    sce_op_rumble_set0,
    sce_op_rumble_set1,
    sce_op_rumble_fade,
    NULL,
};

SCENARIO Sce;

/* At the start of a game: empties the 14 script slots and sets where the scripts' random numbers start. */
void Sce_test_init(void) {
    SCE_TASK *e = Sce.Sce_task;
    u32 i = 14;

    do {
        i--;
        e->Task_level = i;
        e->Status = 0;
        e->Sub_ctr = 0;
        e->Ifel_ctr[0] = -1;
        e->Loop_ctr[0] = -1;
        e++;
    } while (i != 0);
    Sce.Random_base = 0x138201C3;
}

void sce_unused_stub(void) {
}

/* empty: a trace hook on every opcode */
void sce_trace_opcode(u8 op) {
}

/* 0x10 for kind 0x10, 0x80 for any other. */
s32 Em_kind_search(u32 Id) {
    if (Id == 0x10) {
        return 0x10;
    }
    return 0x80;
}

/* Looks Se_tmp0/Se_tmp1 up in the pair table em_se_tbl (ended by 0xFF, either way round): stores the pair's index in
   Em_se_set_no, or 0xFF, and sets EM_BE_SE_SECOND_HALF on the live objects of the kind on the pair's near side. */
void Sce_se_set(void) {
    u32 Flg;
    u8 *A0;
    u32 D0;
    u32 i;
    ENEMY_WORK **pp;
    ENEMY_WORK *pEm;

    if (Sce.Se_tmp0 == 0 && Sce.Se_tmp1 == 0) {
    none:
        G.Em_se_set_no = 0xFF;
        return;
    }
    Flg = 0;
    A0 = em_se_tbl;
    D0 = Sce.Se_tmp0;
    i = 0;
    while (*A0 != 0xFF) {
        if (A0[0] == D0 && (Sce.Se_tmp1 == 0 || Sce.Se_tmp1 == A0[1])) {
            goto found;
        }
        if (A0[1] == D0 && (Sce.Se_tmp1 == 0 || Sce.Se_tmp1 == A0[0])) {
            goto found_reversed;
        }
        A0 += 2;
        i++;
    }
    goto none;
found_reversed:
    Flg = 1;
found:
    G.Em_se_set_no = i;
    for (pp = &G.pEnemy[1]; pp != G.ppEnemy_end; pp++) {
        pEm = *pp;
        if (pEm->Be_flg & EM_BE_ACTIVE) {
            if (pEm->Se_type == Sce.Se_tmp0) {
                if (Flg == 1) {
                    pEm->Be_flg |= EM_BE_SE_SECOND_HALF;
                }
            } else if (pEm->Se_type == Sce.Se_tmp1) {
                if (Flg == 0) {
                    pEm->Be_flg |= EM_BE_SE_SECOND_HALF;
                }
            }
        }
    }
}

/* The next random number for the scripts, G.Sce_random: once a frame, and by the script command Sce_rnd. */
void Sce_rnd_set(void) {
    u32 D0 = Sce.Random_base;
    u32 D1 = D0 << 1;

    G.Sce_random = Sce.Random_base = ((D0 + (D1 >> 16)) & 0xFFFF) + (D1 & 0xFFFF0000);
}

/* Frees the room's 32 objects and forgets the last model and picture loaded; the second loop does nothing. */
void Sce_model_init(void) {
    Global *pG = &G;
    u32 i;
    ENEMY_WORK *pOm;

    pG->pOld_tim = 0;
    pG->pOld_tmd = 0;
    pOm = pG->Ob_model;
    for (i = 0x20; i != 0; i--) {
        pOm->Be_flg = 0;
        pOm->Spd.b[1] = 0;
        pOm++;
    }
    for (i = pG->pRoom->nOmodel; i != 0; i--) {
    }
}

/* Forgets F_atari, U_atari, Use_id, Get_id and the use flags once the scripts have run, so that each holds for one
   frame. */
void Sce_work_clr(void) {
    G.F_atari = -1;
    G.U_atari = -1;
    G.Use_id = -1;
    G.Get_id = -1;
    G.Room_flg[1] = 0;
    G.Use_flg[0] = 0;
    G.Use_flg[1] = 0;
    G.Use_flg[2] = 0;
    G.Use_flg[3] = 0;
    Sce.Mizu_div_ctr = 0;
}

/* Sets At_obj_no to 0xFFFF in the player, in every live enemy and in every live object of the room. */
void Sce_work_clr_at(void) {
    ENEMY_WORK **ppEm;
    ENEMY_WORK *pOm;
    ENEMY_WORK *pOm2;

    *(u16 *)&G.Player.At_obj_no = 0xFFFF;
    for (ppEm = &G.pEnemy[2]; ppEm != G.ppEnemy_end; ppEm++) {
        if ((*ppEm)->Be_flg & EM_BE_ACTIVE) {
            *(u16 *)&(*ppEm)->At_obj_no = 0xFFFF;
        }
    }
    pOm = G.Ob_model;
    pOm2 = &pOm[G.pRoom->nOmodel];
    for (; pOm < pOm2; pOm++) {
        if (pOm->Be_flg & EM_BE_ACTIVE) {
            *(u16 *)&pOm->At_obj_no = 0xFFFF;
        }
    }
}

/* Resets the first ten event scripts, the flags they keep in the state block, and the 64 words of
   G.Pri_be_flg. */
void Sce_work_clr_set(void) {
    Global *pG = &G;
    SCE_TASK *e = Sce.Sce_task;
    u32 i;
    s32 *A0;

    for (i = 0; i < 10; i++) {
        e->Task_level = i;
        e->Status = 0;
        e->Sub_ctr = 0;
        e->Ifel_ctr[0] = -1;
        e->Loop_ctr[0] = -1;
        e++;
    }
    Sce_aot_init();
    pG->Room_flg[0] = 0;
    Sce.Mizu_div_max = 0;
    Sce.Mizu_div_ctr = 0;
    Sce.Rbj_reset_flg = 0;
    gVoiceVolume = 0x78;
    G.Status_flg &= ~0x800;
    G.Status_flg &= ~0x400;
    pG->Room_enemy_flg = 0;
    pG->Room_player_flg = 0;
    pG->Def_em_set = -1;
    pG->Def_aot_set = -1;
    Sce.C_id = 0xFF;
    Sce.C_model_type = 0xFF;
    Sce.C_kind = 0xFF;
    Sce.Se_tmp0 = 0;
    Sce.Se_tmp1 = 0;
    Sce.Se_vol = 0xFF;
    Sce.pC_em = G.pEnemy[2];
    A0 = (s32 *)G.Pri_be_flg;
    for (i = 0x40; i != 0; i--) {
        *A0++ = -1;
    }
    if (G.Player.Be_flg & EM_BE_NO_SHADOW) {
        G.Player.Be_flg &= ~EM_BE_NO_SHADOW;
    }
    G.Player.Type &= EM_TYPE_NUMBER_MASK;
}

/* Empties the room's list of areas, Sce_aot. */
void Sce_aot_init(void) {
    s32 *pAot = (s32 *)G.Sce_aot;
    u32 i;

    for (i = 32; i != 0; i--) {
        *pAot++ = 0;
    }
    G.nSce_aot = 0;
}

void Event_init(SCE_TASK *pSce, u32 Evt_no) {
    u8 *pScd = Sce.pCScd;
    u32 D0 = ((u16 *)pScd)[Evt_no];

    pSce->Status = 1;
    pSce->pS_SP = pSce->Stack[pSce->Sub_ctr];
    pSce->Routine0 = 0;
    pSce->Ifel_ctr[0] = -1;
    pSce->Loop_ctr[0] = -1;
    pSce->Data = pScd + D0;
}

/* starts event script Evt_no in a slot; Task_level numbers from 10 (14 in the other mode) take the first
   idle slot of 2-9 (10-13), the last one if none is idle. */
void Event_exec(u32 Task_level, u32 Evt_no) {
    SCENARIO *pSce = &Sce;
    u32 i;
    s32 *pSpd;
    SCE_TASK *pTask;

    if (pSce->Type == 0) {
        if (Task_level >= 10) {
            Task_level = 2;
            pTask = &pSce->Sce_task[2];
            while (pTask->Status != 0 && Task_level != 9) {
                if (++Task_level >= 10) {
                    return;
                }
                pTask++;
            }
        }
    } else if (Task_level >= 14) {
        Task_level = 10;
        pTask = &pSce->Sce_task[10];
        while (pTask->Status != 0 && Task_level != 13) {
            if (++Task_level >= 14) {
                return;
            }
            pTask++;
        }
    }
    pTask = &pSce->Sce_task[Task_level];
    pTask->Sub_ctr = 0;
    pSpd = (s32 *)&pTask->Spd_x; /* the twelve speeds, cleared as six words */
    for (i = 6; i != 0; i--) {
        *pSpd++ = 0;
    }
    Event_init(pTask, Evt_no);
}

void Sce_col_chg_init(void) {
    u32 D0 = gTexAnims.count;
    u32 i;

    for (i = 0; i < D0; i++) {
        if (gTexAnims.entries[i].Cc_ctr & CC_CTR_COL_CHG) {
            Col_chg_init(i, &gTexAnims.entries[i]);
        } else if (gTexAnims.entries[i].Cc_ctr & CC_CTR_TEX_CHG) {
            Tex_chg_init(i, &gTexAnims.entries[i]);
        }
    }
}

/* Empty; Sce_scheduler_set calls it once for each room. */
void Sce_mirror_init(void) {
}

/* a sparkle effect on each live object of the room whose Spd.b[1] has SCE_ITEM_SPARKLE, in the palette row of
   SCE_ITEM_SPARKLE_CLUT_MASK */
void Sce_kirakira_set(void) {
    ENEMY_WORK *pOm;
    u32 D0;
    SVECTOR Svec;
    u32 i;
    u32 Cnt = G.pRoom->nOmodel;

    for (i = 0; i < Cnt;) {
        pOm = &G.Ob_model[i++];
        if (pOm->Be_flg & EM_BE_ACTIVE) {
            D0 = pOm->Spd.b[1];
            if (D0 & SCE_ITEM_SPARKLE) {
                Svec.x = 0;
                Svec.y = -90;
                Svec.z = 0;
                D0 = (D0 & SCE_ITEM_SPARKLE_CLUT_MASK) >> 5;
                if (D0 == 0) {
                    D0 = 1;
                }
                Esp_call(((D0 * 8 + 7) << 16) | 0x05002800, 0, &pOm->M, &Svec);
            }
        }
    }
}

void sce_update_dark_fade(void) {
    if (G.Status_flg & STATUS_GREEN_TINT) {
        Fade_set(FADE_COLOR | 2, -0x8000, FADE_GREEN, 7);
        Fade_adjust(2, 0x1800, 0, 0);
    }
}

/* Once a room is loaded: starts script 0 of its first file (pScdx) and script 0 of its main one (pScd), runs them
   once, then sets up the enemy sounds and the sparkles. */
void Sce_scheduler_set(void) {
    Sce_rnd_set();
    Sce_work_clr();
    Sce_work_clr_set();
    Sce.Type = 0;
    Sce.pCScd = (u8 *)G.pRoom->pScdx;
    Event_exec(0, 0);
    Sce.pCScd = (u8 *)G.pRoom->pScd;
    Event_exec(1, 0);
    Sce_scheduler_main();
    Sce_se_set();
    Sce_col_chg_init();
    Sce_mirror_init();
    Sce_kirakira_set();
}

/* The room's scripts for this frame: starts script 1 of pScd in slot 0 and runs all that are going; nothing runs
   under STOP_SCRIPTS. */
void Sce_scheduler(void) {
    sce_update_dark_fade();
    if (!(G.Stop_flg & STOP_SCRIPTS)) {
        Sce_rnd_set();
        Sce.Type = 0;
        Sce.pCScd = (u8 *)G.pRoom->pScd;
        Event_exec(0, 1);
        Sce_scheduler_main();
    }
}

/* runs the event scripts: each busy one executes opcodes until one returns 2 (wait); a 0 ends
   the block, popping an address while the level's count of open ifs (Ifel_ctr) is not negative */
void Sce_scheduler_main(void) {
    SCE_TASK *pSce;
    u32 D0;
    u32 Level;

    for (Level = 0; Level < 10; Level++) {
        pSce = &Sce.Sce_task[Level];

        if (pSce->Status != 0) {
        next:
            sce_trace_opcode(*pSce->Data);
            D0 = Sce_jmp_tbl[*pSce->Data](pSce);
            if (D0 == 1) {
                goto next;
            }
            if (D0 != 2 && pSce->Ifel_ctr[pSce->Sub_ctr] >= 0) {
                pSce->Data = *--pSce->pS_SP;
                pSce->Ifel_ctr[pSce->Sub_ctr]--;
                goto next;
            }
        }
    }
    Sce_work_clr();
    Sce_work_clr_at();
}
