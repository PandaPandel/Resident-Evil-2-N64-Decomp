#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "collision.h"
#include "effect.h"
#include "enemy.h"
#include "gfx.h"
#include "main.h"
#include "model.h"
#include "movie.h"
#include "pad.h"
#include "player.h"
#include "room.h"
#include "sce.h"
#include "sched.h"
#include "snd.h"
#include "status.h"
#include "subpl_tbl.h"

/* Script command: plays a sound at an offset from nothing, the player, the second object, an object
   of the list or one of G.Ob_model (an unknown kind falls through with pW unset). */
s32 Se_on(SCE_TASK *pSce) {
    s16 *pData = (s16 *)pSce->Data;
    Vec3i Vec;
    ENEMY_WORK *pW;
    u32 Pos_x;
    u32 Pos_y;
    u32 Pos_z;
    u32 D2 = pData[2];
    u32 D0 = ((u8 *)pData)[1];
    u32 D1 = pData[1];

    switch (D2 >> 8) {
        case 0:
            Pos_z = Pos_y = Pos_x = 0;
            goto add;
        case 1:
            pW = G.pEnemy[0];
            break;
        case 2:
            pW = G.pEnemy[1];
            break;
        case 3:
            pW = G.pEnemy[(u8)D2 + 2];
            break;
        case 4:
            pW = &G.Ob_model[(u8)D2];
            break;
    }
    Pos_x = pW->M.t.x;
    Pos_y = pW->M.t.y;
    Pos_z = pW->M.t.z;
add:
    Vec.x = pData[3] + Pos_x;
    Vec.y = pData[4] + Pos_y;
    Vec.z = pData[5] + Pos_z;
    Snd_se_stad((D0 << 24) | (D1 >> 8 << 16) | (D1 & 0xFF), &Vec);
    pSce->Data = (u8 *)pData + 0xC;
    return 1;
}

s32 Sca_id_set(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 D0 = pData[1] + 1;
    SCA_DATA *pSca = &G.pRoom->pSca[D0];

    pSca->Id = (pSca->Id & 0x7F) | (((u16 *)pData)[1] & 0xFF80);
    pSce->Data = pData + 4;
    return 1;
}

/* Script command: starts an effect (Esp_call) at an offset from the matrix Get_matrix picks. */
s32 Sce_espr_on(SCE_TASK *pSce) {
    u16 *pData = (u16 *)pSce->Data;
    u32 D0 = pData[1];
    s32 D1 = pData[2];
    MATRIX *pM = Get_matrix(D1 >> 8, D1);
    SVECTOR Svec;

    D1 = pData[3];
    Svec.x = pData[4];
    Svec.y = pData[5];
    Svec.z = pData[6];
    Esp_call((D0 >> 8 << 24) | ((D0 & 0xFF) << 16) | D1, pData[7], pM, &Svec);
    pSce->Data = (u8 *)pData + 0x10;
    return 1;
}

/* Sce_espr_on with Esp_call2. */
s32 Sce_espr_on2(SCE_TASK *pSce) {
    u16 *pData = (u16 *)pSce->Data;
    u32 D0 = pData[1];
    s32 D1 = pData[2];
    MATRIX *pM = Get_matrix(D1 >> 8, D1);
    SVECTOR Svec;

    D1 = pData[3];
    Svec.x = pData[4];
    Svec.y = pData[5];
    Svec.z = pData[6];
    Esp_call2((D0 >> 8 << 24) | ((D0 & 0xFF) << 16) | D1, (pData[7] << 16) | ((u8 *)pData)[1], pM, &Svec);
    pSce->Data = (u8 *)pData + 0x10;
    return 1;
}

/* Sce_espr_on with a second offset (Esp_call3D). */
s32 Sce_espr3d_on(SCE_TASK *pSce) {
    u16 *pData = (u16 *)pSce->Data;
    u32 D0 = pData[1];
    s32 D1 = (s16)pData[2];
    MATRIX *pM = Get_matrix(D1 >> 8, D1);
    u32 D2;
    SVECTOR Svec;
    SVECTOR Svec2;

    D2 = pData[3];
    Svec.x = pData[4];
    Svec.y = pData[5];
    Svec.z = pData[6];
    Svec2.x = pData[7];
    Svec2.y = pData[8];
    Svec2.z = pData[9];
    Esp_call3D((D0 >> 8 << 24) | ((D0 & 0xFF) << 16) | D2, pData[10], pM, &Svec, &Svec2);
    pSce->Data = (u8 *)pData + 0x16;
    return 1;
}

/* Sce_espr3d_on with Esp_call3D2. */
s32 Sce_espr3d_on2(SCE_TASK *pSce) {
    u16 *pData = (u16 *)pSce->Data;
    u32 D0 = pData[1];
    s32 D1 = (s16)pData[2];
    MATRIX *pM = Get_matrix(D1 >> 8, D1);
    u32 D2;
    SVECTOR Svec;
    SVECTOR Svec2;

    D2 = pData[3];
    Svec.x = pData[4];
    Svec.y = pData[5];
    Svec.z = pData[6];
    Svec2.x = pData[7];
    Svec2.y = pData[8];
    Svec2.z = pData[9];
    Esp_call3D2((D0 >> 8 << 24) | ((D0 & 0xFF) << 16) | D2, (pData[10] << 16) | ((u8 *)pData)[1], pM, &Svec, &Svec2);
    pSce->Data = (u8 *)pData + 0x16;
    return 1;
}

s32 Sce_espr_kill(SCE_TASK *pSce) {
    MATRIX *pM = Get_matrix(pSce->Data[3], pSce->Data[4]);

    Esp_kill(pSce->Data[1], pSce->Data[2], pM);
    pSce->Data += 5;
    return 1;
}

s32 Sce_espr_kill2(SCE_TASK *pSce) {
    Esp_kill2(pSce->Data[1]);
    pSce->Data += 2;
    return 1;
}

s32 sce_op_espr_task(SCE_TASK *pSce) {
    u32 i;
    MATRIX *id;

    if (pSce->Data[1] != 6) {
        id = Get_matrix(pSce->Data[1], pSce->Data[2]);
        for (i = 0; i < 0x60; i++) {
            if (gEffectSlots[i].pMat == id) {
                gEffectSlots[i].Routine1 = 0;
                gEffectSlots[i].Routine0 = 0;
                gEffectSlots[i].Be_flg = 0;
            }
        }
    } else {
        effect_kill_all();
    }
    pSce->Data += 3;
    return 1;
}

s32 Sce_espr_control(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;

    Esp_ctrl(pData[1], pData[2], pData[3], Get_matrix(pData[4], pData[5]));
    pSce->Data = pData + 6;
    return 1;
}

/* A matrix by kind: without WORK_KIND_PART the identity, an object's M, or the Workm of an entry of G.Ob_model;
   with it, part (Work_kind & WORK_KIND_PART_NO_MASK) of the object that WORK_KIND_WHO_MASK picks. */
MATRIX *Get_matrix(s8 Work_kind, s8 Work_no) {
    ENEMY_WORK *pEm;

    if (!(Work_kind & WORK_KIND_PART)) {
        switch (Work_kind) {
            case 0:
                return &gIdentityMatrix;
            case 1:
                return &G.pEnemy[0]->M;
            case 2:
                return &G.pEnemy[1]->M;
            case 3:
                return &G.pEnemy[Work_no + 2]->M;
            case 4:
                return &G.Ob_model[Work_no].Workm;
        }
    } else {
        switch ((Work_kind & WORK_KIND_WHO_MASK) >> 5) {
            case 0:
                pEm = G.pEnemy[0];
                break;
            case 1:
                pEm = G.pEnemy[1];
                break;
            case 2:
                pEm = G.pEnemy[Work_no + 2];
                break;
        }
        return &pEm->pSin_parts_ptr[Work_kind & WORK_KIND_PART_NO_MASK].Workm;
    }
}

s32 Plc_motion(SCE_TASK *pSce) {
    ENEMY_WORK *pEw = pSce->pWork;
    u32 D0 = pSce->Data[2];
    u32 D1 = pSce->Data[3];
    s32 n = pSce->Data[1];

    pEw->anim.b[1] = 0;
    pEw->Sce_free0 = 0;
    pEw->Sce_free1 = 0;
    *(s32 *)&pEw->Routine_0 = (n << 16) | 0x4000000;
    pEw->anim.b[0] = D0;
    pEw->Sce_flg = D1;
    pSce->Data += 4;
    return 1;
}

s32 Plc_dest(SCE_TASK *pSce) {
    ENEMY_WORK *pEw = pSce->pWork;
    u8 *pData = pSce->Data;
    u32 Id = pEw->Id;
    u32 Type = pData[2];

    if (!(pEw->Sce_flg & SCE_GO_ON) || pEw->Routine_1 != Type) {
        *(s32 *)&pEw->Routine_0 = (Type << 16) | 0x4000000;
    }
    if (Id < 0x10) {
        switch (Type) {
        case 4:
        case 18:
            pEw->Sce_free0 = Subpl_walk[Id + 0x10][1];
            break;
        case 5:
            pEw->Sce_free0 = Subpl_run[Id + 0x10][1];
            break;
        case 7:
            pEw->Sce_free0 = Subpl_back[Id + 0x10][1];
            break;
        case 8:
            pEw->Sce_free0 = Subpl_ato[Id + 0x10][1];
            break;
        case 9:
            pEw->Sce_free0 = Subpl_dir[Id + 0x10][1];
            break;
        }
    } else {
        switch (Type) {
        case 4:
        case 18:
            pEw->Sce_free0 = Subpl_walk[Id - 0x40][1];
            break;
        case 5:
            pEw->Sce_free0 = Subpl_run[Id - 0x40][1];
            break;
        case 7:
            pEw->Sce_free0 = Subpl_back[Id - 0x40][1];
            break;
        case 8:
            pEw->Sce_free0 = Subpl_ato[Id - 0x40][1];
            break;
        case 9:
            pEw->Sce_free0 = Subpl_dir[Id - 0x40][1];
            break;
        }
    }
    pEw->Set_flg_no = pData[3];
    pEw->Sce_flg = 0;
    pEw->Sce_free1 = 0;
    pEw->Dest_x = ((u16 *)pData)[2];
    pEw->Dest_z = ((u16 *)pData)[3];
    pEw->Sce_free2 = pEw->Dest_x;
    pEw->Sce_free3 = pEw->Dest_z;
    pSce->Data = pData + 8;
    return 1;
}

s32 Plc_gun(SCE_TASK *pSce) {
    ENEMY_WORK *pEw = pSce->pWork;
    s32 n = pSce->Data[1];

    pEw->Sce_free0 = 0;
    pEw->Sce_free1 = 0;
    *(s32 *)&pEw->Routine_0 = (n << 16) | 0x4000000;
    pSce->Data += 2;
    return 1;
}

s32 Plc_gun_eff(SCE_TASK *pSce) {
    Vec3i tvec;

    tvec.x = 0x8C;
    tvec.y = 0x25D;
    tvec.z = 0;
    tvec.x = 0x91;
    tvec.y = 0x1F4;
    tvec.z = -0x19;
    tvec.x = 0x91;
    tvec.y = 0x109;
    tvec.z = -0x32;
    pSce->Data += 1;
    return 1;
}

/* Script command: turns the object's head by kind Data[1] (6: no longer), to the point at Data + 2; with kind 5
   the point's x becomes the object to look at, an index of pEnemy. The two bytes at Data + 8 go to part 8. */
s32 Plc_neck(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];
    u32 D1;
    s32 S0, S1, S2;
    ENEMY_WORK *pEw = pSce->pWork;
    PARTS_W *pP_ptr;
    s16 *pData;

    pEw->Neck_flg = NECK_SCRIPT;
    pData = (s16 *)pSce->Data;
    S0 = pData[1];
    S1 = pData[2];
    S2 = pData[3];
    pP_ptr = &pEw->pSin_parts_ptr[8];
    D1 = pData[4];
    switch (D0) {
    case 0:
        pEw->Neck_flg |= NECK_AHEAD_Y | NECK_AHEAD_Z;
        break;
    case 1:
        pEw->Neck_flg |= NECK_TO_POINT;
        break;
    case 2:
        pEw->Neck_flg |= NECK_TO_ANGLES;
        break;
    case 3:
        pEw->Neck_flg |= NECK_AHEAD_Y | NECK_TO_ANGLES | NECK_NOD;
        break;
    case 4:
        pEw->Neck_flg |= NECK_TO_ANGLES | NECK_AHEAD_Z | NECK_SHAKE;
        break;
    case 5:
        pEw->Neck_flg |= NECK_TO_POINT;
        break;
    case 6:
        pEw->Neck_flg = 0;
        break;
    }
    pEw->Neck_point_x = S0;
    pEw->Neck_point_y = S1;
    pEw->Neck_point_z = S2;
    if (D0 == 5) {
        switch (pEw->Neck_point_x) {
        case 1:
            pEw->Neck_point_x = 0;
            break;
        case 2:
            pEw->Neck_point_x = 1;
            break;
        default:
            pEw->Neck_point_x = pEw->Neck_point_y + 2;
            break;
        }
        pEw->Neck_point_y = -0x8000;
    }
    pP_ptr->Free.neck.Sce_add_dir_y = D1 >> 8;
    pP_ptr->Free.neck.Sce_add_dir_z = D1;
    pSce->Data += 10;
    return 1;
}

s32 Plc_ret(SCE_TASK *pSce) {
    ENEMY_WORK *pEw = pSce->pWork;

    *(s32 *)&pEw->Routine_0 = 0x01000000;
    if (pEw->Id < 0x10) {
        pEw->Type &= EM_TYPE_NUMBER_MASK;
    }
    pEw->Neck_flg = 0;
    pEw->Type &= ~(EM_TYPE_GOES_STRAIGHT | EM_TYPE_NO_TARGET);
    pSce->Data += 1;
    return 1;
}

s32 Plc_stop(SCE_TASK *pSce) {
    if (*(s32 *)&pSce->pWork->Routine_0 == 0x04140000) {
        *(s32 *)&pSce->pWork->Routine_0 = pSce->R_no_bak;
    } else {
        pSce->R_no_bak = *(s32 *)&pSce->pWork->Routine_0;
        *(s32 *)&pSce->pWork->Routine_0 = 0x04140000;
    }
    pSce->Data += 1;
    return 1;
}

s32 Plc_flg(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];
    u32 D1 = ((u16 *)pSce->Data)[1];

    switch (D0) {
        case 0:
            pSce->pWork->Sce_flg |= D1;
            break;
        case 1:
            pSce->pWork->Sce_flg = D1;
            break;
        case 2:
            pSce->pWork->Sce_flg ^= D1;
            break;
    }
    pSce->Data += 4;
    return 1;
}

s32 Plc_rot(SCE_TASK *pSce) {
    SceOpHalf *op = (SceOpHalf *)pSce->Data;

    switch (op->id) {
    case 0:
        pSce->pWork->Sce_free0 = op->value;
        break;
    case 1:
        pSce->pWork->Sce_free1 = op->value;
        break;
    }
    pSce->Data += 4;
    return 1;
}

s32 Plc_cnt(SCE_TASK *pSce) {
    pSce->pWork->anim.b[1] = pSce->Data[1];
    pSce->Data += 2;
    return 1;
}

/* The script command Sce_em_set reads: 0x16 bytes, an object's set-up. */
typedef struct EmSetCmd {
    /* 0x00 */ u8 pad0[2];
    /* 0x02 */ s8 slot;
    /* 0x03 */ u8 id;
    /* 0x04 */ u16 type;
    /* 0x06 */ u8 floor;
    /* 0x07 */ u8 sound_type;
    /* 0x08 */ u8 model_type;
    /* 0x09 */ u8 set_flag;
    /* 0x0A */ u16 pos_x;
    /* 0x0C */ u16 pos_y;
    /* 0x0E */ u16 pos_z;
    /* 0x10 */ u16 dir_y;
    /* 0x12 */ u16 timer0;
    /* 0x14 */ u16 timer1;
} EmSetCmd;

s32 gTexColourChangeFrame;

EmSetCmd *pSce_em;

/* Script command: sets up the object of pEnemy[slot + 2] unless its set_flag (0xFF: none) is already on: the end
   mark ppEnemy_end, its place, turn and defaults, its model (a new one through Emd_load when its kind is not
   the last kind, else shared with that object through model_copy_for_obj), and its buffers at pFree_work. */
s32 Sce_em_set(SCE_TASK *pSce) {
    Global *pG = &G;
    u32 *A0;
    ENEMY_WORK *pEm;
    ENEMY_WORK *pT;
    u32 Mem_top;
    s32 Em_no;

    pSce_em = (EmSetCmd *)pSce->Data;
    if (pG->Stage_no >= 3 || (pG->Status_flg & STATUS_4TH_SURVIVOR)) {
        A0 = G.Enemy_flg2;
    } else {
        A0 = G.Enemy_flg;
    }
    if (pSce_em->set_flag == 0xFF || Flg_ck(A0, pSce_em->set_flag) == 0) {
        Em_bin_load(pSce_em->id);
        Em_no = pSce_em->slot + 2;
        if (Em_no != 1) {
            pG->Enemy_num++;
        }
        pG->pFree_work = (pG->pFree_work + 7) & ~7;
        pEm = pG->pEnemy[Em_no] = (ENEMY_WORK *)pG->pFree_work;
        pEm->Work_no = Em_no;
        pG->pFree_work += 0x300;
        if (pG->ppEnemy_end < &pG->pEnemy[Em_no + 1]) {
            pG->ppEnemy_end = &pG->pEnemy[Em_no + 1];
        }
        Mem_top = pG->pFree_work;
        pEm->Be_flg = EM_BE_ACTIVE;
        pEm->Se_type = pSce_em->sound_type;
        if (Sce.Se_tmp0 != pSce_em->sound_type) {
            if (Sce.Se_tmp0 != 0) {
                Sce.Se_tmp1 = pSce_em->sound_type;
            } else {
                Sce.Se_tmp0 = pSce_em->sound_type;
            }
        }
        pEm->M.t.x = pEm->Old_x = pSce_em->pos_x;
        pEm->M.t.y = pEm->Old_y = pSce_em->pos_y;
        pEm->M.t.z = pEm->Old_z = pSce_em->pos_z;
        pEm->Sca_old_x = pSce_em->pos_x;
        pEm->Sca_old_z = pSce_em->pos_z;
        pEm->Cdir.x = 0;
        pEm->Cdir.y = pSce_em->dir_y;
        pEm->Cdir.z = 0;
        pEm->Id = pSce_em->id;
        pEm->Type = pSce_em->type;
        pEm->Em_set_flg = pSce_em->set_flag;
        pEm->Model_type = pSce_em->model_type;
        pEm->nFloor = pSce_em->floor;
        pEm->Ground = -(pSce_em->floor * 0x708);
        *(s32 *)&pEm->Routine_0 = 0;
        pEm->Damage_flg = 0;
        pEm->Damage_cnt = 0;
        pEm->Status_flg = 0;
        pEm->Spd.b[6] = 0;
        pEm->Sce_flg = 0;
        pEm->Parts0_pos_y = 0x1000;
        pEm->Sce_free0 = 0;
        pEm->Sce_free1 = 0;
        pEm->Sce_free2 = 0;
        pEm->Sce_free3 = 0;
        pEm->pTbefore_func = NULL;
        pEm->pTafter_func = NULL;
        pEm->pOn_om = NULL;
        pEm->Kage_ofs = 0;
        pEm->Water = 0;
        pEm->L_pl = 0;
        pEm->L_spl = 0;
        if (pEm->Id < 0x40) {
            pEm->Sc_id = SCA_ID_STOPS_ENEMIES >> 8;
        } else {
            pEm->Sc_id = SCA_ID_STOPS_PLAYER >> 8;
        }
        pEm->Atd[0].Ofs_y = -0x5FA;
        pEm->Atd[0].At_w = 0x1C2;
        pEm->Atd[0].At_h = 0x5FA;
        pEm->Root_ck_cnt = Em_no & 7;
        pEm->Atd[0].At_d = 0x1C2;
        pEm->Atd[0].W = 0x1C2;
        pEm->Atd[0].D = 0x1C2;
        pEm->nOba = 0;
        pEm->Atd[0].Ofs_x = 0;
        pEm->Atd[0].Ofs_z = 0;
        if (pEm->Id != Sce.C_id) {
            u32 Kind;

            Sce.C_id = pEm->Id;
            Sce.C_model_type = pEm->Model_type;
            pT = Sce.pC_em;
            Sce.pC_em = pEm;
            Kind = Em_kind_search(pEm->Id);
            if (Kind != Sce.C_kind) {
                pEm->Model_type &= ~MODEL_TYPE_SHARES_SUB;
            }
            Sce.C_kind = Kind;
            Mem_top = Emd_load(Sce.C_id, pEm, Mem_top);
            Sce.Type = 0;
            Sce.pCScd = (u8 *)G.pRoom->pScd;
            if (pEm->Model_type & MODEL_TYPE_SHARES_SUB) {
                pEm->pSub0_kan_t_ptr = pT->pSub0_kan_t_ptr;
                pEm->pSub0_seq_t_ptr = pT->pSub0_seq_t_ptr;
                pEm->pSub1_kan_t_ptr = pT->pSub1_kan_t_ptr;
                pEm->pSub1_seq_t_ptr = pT->pSub1_seq_t_ptr;
            }
        } else {
            pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
            pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
            pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
            pEm->pSa_dat = Sce.pC_em->pSa_dat;
            Mem_top = (s32)model_copy_for_obj(Sce.pC_em, pEm, (void *)Mem_top);
            pEm->Tpage = Sce.pC_em->Tpage;
            pEm->Clut = Sce.pC_em->Clut;
        }
        Mem_top = PartsWork_link(pEm, PartsWork_set(pEm, (PARTS_W *)Mem_top), pEm->pKan_t_ptr, 0);
        Sa_dat_set(pEm, (u8 *)pEm->pSa_dat);
        pG->pFree_work = Mem_top;
        pEm->anim.b[0] = 0;
        pEm->Timer0 = pSce_em->timer0;
        pEm->Timer1 = pSce_em->timer1;
        if (pEm->Type & EM_TYPE_NO_TARGET) {
            pEm->Neck_flg = NECK_AHEAD_Y | NECK_AHEAD_Z | NECK_SCRIPT;
        }
    }
    pSce->Data += 0x16;
    return 1;
}

s32 Sce_key_ck(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];
    u32 D1 = ((u16 *)pSce->Data)[1];

    pSce->Data += 4;
    if (G.Key & D1) {
        return D0;
    }
    return D0 ^ 1;
}

s32 Sce_trg_ck(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];
    u32 D1 = ((u16 *)pSce->Data)[1];

    pSce->Data += 4;
    if (G.Key_trg & D1) {
        return D0;
    }
    return D0 ^ 1;
}

s32 Sce_bgm_control(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;

    Snd_bgm_ctr((pData[1] << 28) | (pData[2] << 24) | (pData[3] << 16) | (pData[4] << 8) | pData[5]);
    pSce->Data = pData + 6;
    return 1;
}

s32 Sce_bgmtbl_set(SCE_TASK *pSce) {
    u32 D0 = ((u16 *)pSce->Data)[1];
    u32 D1 = ((u16 *)pSce->Data)[2];
    u32 D2 = ((u16 *)pSce->Data)[3];

    Snd_bgm_tbl_set((D0 << 16) | D1 | D2);
    pSce->Data += 8;
    return 1;
}

/* Script command: starts fade Data[1] (kind Data[2], colors Data[3]) over the full screen, by the step at
   Data + 4 a frame; it starts full when it steps down, else at 0 */
s32 Sce_fade_set(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 No = pData[1];
    s32 kind = pData[2];
    s32 colors = pData[3];
    s16 Add = ((s16 *)pData)[2];
    RECT rect;
    FADE *pF;

    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 240;
    Fade_set(No | (kind << 8), Add, colors, 7);
    Fade_adjust(No, 0, 0, &rect);
    pF = &Main.fades[No];
    if (Add != 0) {
        if (Add <= 0) {
            pF->Kido = (u16)Add + 0x8000;
        } else {
            pF->Kido = 0;
        }
    }
    pSce->Data = pData + 6;
    return 1;
}

s32 Sce_fade_adjust(SCE_TASK *pSce) {
    SceOpHalf *op = (SceOpHalf *)pSce->Data;

    Fade_adjust(op->id, op->value, 0, 0);
    pSce->Data = (u8 *)(op + 1);
    return 1;
}

s32 Xa_on(SCE_TASK *pSce) {
    Xa_play(pSce->Data[1], ((u16 *)pSce->Data)[1]);
    G.Status_flg |= STATUS_VOICE;
    pSce->Data += 4;
    return 1;
}

s32 Xa_vol(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];

    if (D0 < 0x80) {
        gVoiceVolume = D0;
    }
    pSce->Data += 2;
    return 1;
}

s32 Se_vol(SCE_TASK *pSce) {
    if (Sce.Se_vol == 0xFF) {
        Sce.Se_vol = Volume_Se;
        Volume_Se = (Volume_Se * pSce->Data[1]) / 100;
    } else {
        Volume_Se = Sce.Se_vol;
        Sce.Se_vol = 0xFF;
    }
    snd_apply_master_volume(0);
    pSce->Data += 2;
    return 1;
}

/* Script command: shifts the picture for a shake: the screen mode in use again, its start and end moved by the
   pSce's two signed bytes. */
s32 Sce_shake_on(SCE_TASK *pSce) {
    s32 D0 = (s8)pSce->Data[1];
    s32 D1 = (s8)pSce->Data[2];

    vi_build_mode(gScreenModes[gVideoMode].width, gScreenModes[gVideoMode].height,
                         gScreenModes[gVideoMode].border_left, gScreenModes[gVideoMode].border_right,
                         gScreenModes[gVideoMode].border_top, gScreenModes[gVideoMode].border_bottom,
                         gScreenModes[gVideoMode].h_start - D0,
                         gScreenModes[gVideoMode].h_end - D0,
                         gScreenModes[gVideoMode].v_start - D1,
                         gScreenModes[gVideoMode].v_end - D1, 0, 0);
    pSce->Data += 3;
    return 1;
}

s32 Sce_line_start(SCE_TASK *pSce) {
    pSce->Data += 4;
    return 1;
}

s32 Sce_line_main(SCE_TASK *pSce) {
    pSce->Data += 6;
    return 1;
}

s32 Sce_line_end(SCE_TASK *pSce) {
    pSce->Data += 1;
    return 1;
}

s32 Mizu_div_set(SCE_TASK *pSce) {
    pSce->Data += 2;
    return 1;
}

s32 Keep_Item_ck(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];

    pSce->Data += 2;
    return Search_item_id(D0) >= 0;
}

/* Script command: compares the count of the item in hand (0 when there is none) with Data[2], by Member_cmp's
   comparisons (Data[1]), unsigned. */
s32 sce_op_item_cmp(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 v;
    u32 b;

    if (St.Equip_item_no & 0x80) {
        v = 0;
    } else {
        v = G.Item_work[St.Equip_item_no].Num;
    }
    pSce->Data += 3;
    b = pData[2];
    switch (pData[1]) {
        case 0:
            return v == b;
        case 1:
            return b < v;
        case 2:
            return !(v < b);
        case 3:
            return v < b;
        case 4:
            return !(b < v);
        case 5:
            return v != b;
        case 6:
            return (v & b) != 0;
    }
    return 1;
}

s32 Sce_Item_lost(SCE_TASK *pSce) {
    s32 D0 = Search_item_id(pSce->Data[1]);

    if (D0 >= 0) {
        G.Item_work[D0].Id = ITEM_NONE;
        G.Item_work[D0].Num = 0;
        G.Item_work[D0].Size = 0;
    }
    Sort_item();
    pSce->Data += 2;
    return 1;
}

s32 sce_op_item_lost2(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 i;

    pSce->Data = pData + 3;
    i = Search_item_id(pData[1]);
    if (i < 0) {
        return 1;
    }
    G.Item_work[i].Num -= pData[2];
    if (G.Item_work[i].Num == 0) {
        G.Item_work[i].Id = ITEM_NONE;
        G.Item_work[i].Num = 0;
        G.Item_work[i].Size = 0;
    }
    Sort_item();
    return 1;
}

s32 sce_op_weapon_chg(SCE_TASK *pSce) {
    ENEMY_WORK *pl = (ENEMY_WORK *)&G.Player;
    s32 id = pSce->Data[1];

    pl->Type = (pl->Type & EM_TYPE_FLAGS_MASK) | id;
    if (id != 0) {
        St.Equip_item_no = Search_item_id(id);
        St.Equip_item_id = id;
    } else {
        St.Equip_item_no = 0x80;
        St.Equip_item_id = ITEM_NONE;
    }
    Weapon_cls(pl);
    Pl_weapon_ch(pl);
    request_room_depth_redraw();
    pSce->Data += 2;
    return 1;
}

/* loads entry Data[1]'s "ITP" file at the free pointer (8-aligned) and hands it to
   Set_item with Data[2] */
s32 Sce_Item_get(SCE_TASK *pSce) {
    u32 Id = pSce->Data[1];

    G.pFree_work = (G.pFree_work + 7) & ~7;
    Cd_read(gItemIconFiles[Id], (void *)G.pFree_work, 0, "ITP");
    Set_item(Id, pSce->Data[2], G.pFree_work);
    pSce->Data += 3;
    return 1;
}

/* Script command: sets an object's shadow: its colour (0xBFBF10 means the room's) and two sizes. */
s32 Kage_set(SCE_TASK *pSce) {
    KAGE_WORK *pKage;

    switch (pSce->Data[1]) {
        case 1:
            pKage = G.pEnemy[0]->pKage_work;
            break;
        case 2:
            pKage = G.pEnemy[1]->pKage_work;
            break;
        case 3:
            pKage = G.pEnemy[(s8)pSce->Data[2] + 2]->pKage_work;
            break;
    }
    if ((pSce->Data[3] | (pSce->Data[4] << 8) | (pSce->Data[5] << 16)) == 0xBFBF10) {
        Kage_work_color_set(pKage, G.blood_color);
    } else {
        Kage_work_color_set(pKage, (pSce->Data[3] << 24) | (pSce->Data[4] << 16) | (pSce->Data[5] << 8));
    }
    pKage->Half_x = ((u16 *)pSce->Data)[3];
    pKage->Half_z = ((u16 *)pSce->Data)[4];
    pKage->Off_x = ((u16 *)pSce->Data)[5];
    pKage->Off_z = ((u16 *)pSce->Data)[6];
    pSce->Data += 0xE;
    return 1;
}

s32 Light_pos_set(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s16 *pPos_work = G.pRoom->pLight[G.Cut_no].Pos[pData[2]];

    switch (pData[3]) {
        case 11:
            pPos_work[0] = ((u16 *)pData)[2];
            break;
        case 12:
            pPos_work[1] = ((u16 *)pData)[2];
            break;
        case 13:
            pPos_work[2] = ((u16 *)pData)[2];
            break;
    }
    pSce->Data = pData + 6;
    return 1;
}

s32 Light_kido_set(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;

    G.pRoom->pLight[G.Cut_no].L[pData[1]] = ((u16 *)pData)[1];
    pSce->Data = pData + 4;
    return 1;
}

s32 Light_color_set(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u8 *pCol = G.pRoom->pLight[G.Cut_no].Col[pData[1]];

    pCol[0] = pData[2];
    pCol[1] = pData[3];
    pCol[2] = pData[4];
    pSce->Data = pData + 6;
    return 1;
}

s32 Light_pos_set2(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s16 *pPos_work = G.pRoom->pLight[pData[1]].Pos[pData[2]];

    switch (pData[3]) {
        case 11:
            pPos_work[0] = ((u16 *)pData)[2];
            break;
        case 12:
            pPos_work[1] = ((u16 *)pData)[2];
            break;
        case 13:
            pPos_work[2] = ((u16 *)pData)[2];
            break;
    }
    pSce->Data = pData + 6;
    return 1;
}

s32 Light_kido_set2(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;

    G.pRoom->pLight[pData[2]].L[pData[3]] = ((u16 *)pData)[2];
    pSce->Data = pData + 6;
    return 1;
}

s32 Light_color_set2(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u8 *pCol = G.pRoom->pLight[pData[1]].Col[pData[2]];

    pCol[0] = pData[3];
    pCol[1] = pData[4];
    pCol[2] = pData[5];
    pSce->Data = pData + 6;
    return 1;
}

s32 Sce_scr_move(SCE_TASK *pSce) {
    G.Scrl_y = ((u16 *)pSce->Data)[1];
    pSce->Data += 4;
    return 1;
}

/* Script command: switches zone Data[1] of the room's floor list on (Data[2] of 1) or off. */
s32 Flr_set(SCE_TASK *pSce) {
    u16 *A0 = (u16 *)G.pRoom->pFloor; /* read as halfwords: the count, then six for each zone */
    u32 D0 = pSce->Data[1];

    if (D0 < *A0) {
        A0++;             /* past the count */
        A0 += D0 * 6 + 5; /* the zone's floor_no */
        if (pSce->Data[2] == 1) {
            *A0 &= ~FLOOR_ZONE_OFF;
        } else {
            *A0 |= FLOOR_ZONE_OFF;
        }
    }
    pSce->Data += 3;
    return 1;
}

s32 Movie_on(SCE_TASK *pSce) {
    movie_request(pSce->Data[1]);
    pSce->Data += 2;
    return 1;
}

s32 Splc_ret(SCE_TASK *pSce) {
    ENEMY_WORK *pEw = pSce->pWork;

    *(s32 *)&pEw->Routine_0 = 0x1000000;
    pEw->pEnemy_neck = (ENEMY_WORK *)&G.Player;
    pEw->Neck_flg = 0;
    pEw->Type = (pEw->Type & ~(EM_TYPE_GOES_STRAIGHT | EM_TYPE_NO_TARGET)) | SPL_TYPE_PARTNER;
    G.Status_flg |= STATUS_PARTNER;
    pEw->Life = G.partner_life;
    pEw->Max_life = 200;
    if (pEw->Id == 0x45 || pEw->Id == 0x4F) {
        pEw->Free.spl.Move_flg &= ~SPL_MOVE_LEFT_BEHIND;
    }
    pSce->Data++;
    return 1;
}

s32 Splc_sce(SCE_TASK *pSce) {
    ENEMY_WORK *pEw = pSce->pWork;

    *(s32 *)&pEw->Routine_0 = 0x4060000;
    pEw->Neck_flg = NECK_AHEAD_Y | NECK_AHEAD_Z | NECK_SCRIPT;
    pEw->pEnemy_neck = pEw;
    pEw->Type = (pEw->Type | (EM_TYPE_GOES_STRAIGHT | EM_TYPE_NO_TARGET)) & ~SPL_TYPE_PARTNER;
    G.Status_flg &= ~STATUS_PARTNER;
    pEw->Life = -1;
    pEw->Max_life = -1;
    pSce->Data++;
    return 1;
}

s32 sce_op_partner_life_reset(SCE_TASK *pSce) {
    G.partner_flags = 0;
    G.partner_life = 200;
    G.pEnemy[1]->Life = 200;
    G.pEnemy[1]->Max_life = 200;
    pSce->Data += 1;
    return 1;
}

s32 Mirror_set(SCE_TASK *pSce) {
    G.Status_flg |= STATUS_MIRROR;
    G.Mirror_flg = pSce->Data[1];
    G.Mirror_pos = ((u16 *)pSce->Data)[1];
    G.Mirror_min = ((u16 *)pSce->Data)[2];
    G.Mirror_max = ((u16 *)pSce->Data)[3];
    pSce->Data += 8;
    return 1;
}

s32 Sce_parts_bomb(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    PARTS_W *pP_ptr = &pSce->pWork->pSin_parts_ptr[pData[2]];
    s32 flags = pP_ptr->Be_flg;

    if (G.options & OPTION_VIOLENCE_HIGH) {
        flags |= PARTS_BE_THROWN;
    }
    pP_ptr->Be_flg = flags;
    pP_ptr->Poly_rgb.w = pData[3] | (pData[4] << 8) | (pData[5] << 16);
    pP_ptr->Free.bomb.Cnt0 = 0;
    pP_ptr->Free.bomb.V0_x = ((u16 *)pData)[3];
    pP_ptr->Free.bomb.V0_z = ((u16 *)pData)[4];
    pP_ptr->Free.bomb.Gxz = ((u16 *)pData)[5];
    pP_ptr->Free.bomb.V0_y = ((u16 *)pData)[6];
    pP_ptr->Free.bomb.G = ((u16 *)pData)[7];
    pSce->Data += 16;
    return 1;
}

s32 Sce_parts_down(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    PARTS_W *pP_ptr = &pSce->pWork->pSin_parts_ptr[pData[1]];
    s32 flags = pP_ptr->Be_flg;

    if (G.options & OPTION_VIOLENCE_HIGH) {
        flags |= PARTS_BE_DROPPED;
    }
    pP_ptr->Be_flg = flags;
    pP_ptr->Timer3 = 0;
    pP_ptr->Old.x = ((u16 *)pData)[1];
    pP_ptr->Old.z = ((u16 *)pData)[2];
    pP_ptr->Old.y = ((u16 *)pData)[3];
    pP_ptr->Timer1 = pData[9];
    pP_ptr->Old2.x = ((u16 *)pData)[5];
    pP_ptr->Old2.y = ((u16 *)pData)[6];
    pP_ptr->Old2.z = ((u16 *)pData)[7];
    pSce->Data += 16;
    return 1;
}

/* Script command: gives the texture animation of the object being scripted a new mode (its top two bits stay),
   frame, frames per cel and cel count. (the block inside the loop with a break: 20 instructions differ) */
s32 Col_chg_set(SCE_TASK *pSce) {
    u32 i;
    u32 D0;
    u8 *pData;

    D0 = gTexAnims.count;
    for (i = 0; i < D0; i++) {
        if (gTexAnims.entries[i].pOm == pSce->pWork) {
            goto found;
        }
    }
    goto end;
found:
    pData = pSce->Data;
    gTexAnims.entries[i].Cc_ctr = pData[1] | (gTexAnims.entries[i].Cc_ctr & CC_CTR_KIND_MASK);
    gTexAnims.entries[i].Cc_cnt = pData[2];
    gTexAnims.entries[i].Cc_wait = pData[3];
    gTexAnims.entries[i].Cc_num = pData[4];
end:
    gTexColourChangeFrame = 1;
    pSce->Data += 5;
    return 1;
}

s32 sce_op_plc_heal(SCE_TASK *pSce) {
    pSce->Data += 1;
    G.Player.Poison_timer = 0;
    G.Player.Poison_down = 0;
    G.Player.Life = G.Player.Max_life;
    return 1;
}

s32 sce_op_st_map_hint(SCE_TASK *pSce) {
    St.St_type = 4;
    gGameLoop.state = 1;
    gGameLoop.saved_stop_flg = G.Stop_flg;
    G.Status_flg |= STATUS_MENU_OPEN;
    St.map_hint = pSce->Data[1];
    pSce->Data += 2;
    return 1;
}

s32 sce_op_em_pos_ck(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 i = pData[1];
    s32 j = pData[2];
    Vec3i a;
    Vec3i b;

    a.x = G.pEnemy[i]->M.t.x;
    a.y = G.pEnemy[i]->M.t.y;
    a.z = G.pEnemy[i]->M.t.z;
    b.x = G.pEnemy[j]->M.t.x;
    b.y = G.pEnemy[j]->M.t.y;
    b.z = G.pEnemy[j]->M.t.z;
    pSce->Data += 6;
    return Sca_ck_line(&a, &b, ((u16 *)pData)[2], pData[3]) == 0;
}

s32 sce_op_poison_ck(SCE_TASK *pSce) {
    pSce->Data += 1;
    return G.Player.Poison_timer != 0;
}

s32 sce_op_poison_clr(SCE_TASK *pSce) {
    *(s32 *)&G.Player.Routine_0 = 0x1000000;
    pSce->Data += 1;
    G.Player.Poison_timer = 0;
    G.Player.Poison_down = 0;
    return 1;
}

s32 sce_op_rumble_set0(SCE_TASK *pSce) {
    rumble_add_motor0(((u16 *)pSce->Data)[1], ((u16 *)pSce->Data)[2]);
    pSce->Data += 6;
    return 1;
}

s32 sce_op_rumble_set1(SCE_TASK *pSce) {
    rumble_add_motor1(((u16 *)pSce->Data)[1], pSce->Data[1], ((u16 *)pSce->Data)[2]);
    pSce->Data += 6;
    return 1;
}

/* Script command: motor 1, from level Data[2] to level Data[3]. */
s32 sce_op_rumble_fade(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;

    rumble_add_motor1_ramp(((u16 *)pData)[2], pData[2], pData[3], ((u16 *)pData)[3]);
    pSce->Data += 8;
    return 1;
}
