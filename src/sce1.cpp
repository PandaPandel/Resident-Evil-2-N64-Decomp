#include "common.h"
#include "game.h"
#include "enemy.h"
#include "main.h"
#include "mojidisp.h"
#include "player.h"
#include "room.h"
#include "sce.h"

#include "subpl_tbl.h"

FlagBank *Flg_addr[36] = {
    (FlagBank *) &G.System_flg,
    (FlagBank *) &G.Status_flg,
    (FlagBank *) &G.Stop_flg,
    (FlagBank *) G.Scenario_flg,
    (FlagBank *) G.Common_flg,
    (FlagBank *) G.Room_flg,
    (FlagBank *) G.Enemy_flg,
    (FlagBank *) G.Enemy_flg2,
    (FlagBank *) G.Item_flg,
    (FlagBank *) G.Map_flg,
    (FlagBank *) G.Use_flg,
    (FlagBank *) &Moji.Mess_flg,
    (FlagBank *) &G.Room_enemy_flg,
    (FlagBank *) G.Pri_be_flg[0],
    (FlagBank *) G.Pri_be_flg[1],
    (FlagBank *) G.Pri_be_flg[2],
    (FlagBank *) G.Pri_be_flg[3],
    (FlagBank *) G.Pri_be_flg[4],
    (FlagBank *) G.Pri_be_flg[5],
    (FlagBank *) G.Pri_be_flg[6],
    (FlagBank *) G.Pri_be_flg[7],
    (FlagBank *) G.Pri_be_flg[8],
    (FlagBank *) G.Pri_be_flg[9],
    (FlagBank *) G.Pri_be_flg[10],
    (FlagBank *) G.Pri_be_flg[11],
    (FlagBank *) G.Pri_be_flg[12],
    (FlagBank *) G.Pri_be_flg[13],
    (FlagBank *) G.Pri_be_flg[14],
    (FlagBank *) G.Pri_be_flg[15],
    (FlagBank *) G.Zapping_flg,
    (FlagBank *) &G.Rbj_set_flg,
    (FlagBank *) G.Key_flg,
    (FlagBank *) G.Map_c_flg,
    (FlagBank *) &G.Map_i_flg,
    (FlagBank *) G.Item_flg2,
    (FlagBank *) &G.Map_o_flg,
};

u16 gSceByteVarCount = 0;

s32 gRandomItemPlayerKind = -1;

s32 Break_point(SCE_TASK *pSce) {
    pSce->Data += 1;
    return 1;
}

s32 Nop(SCE_TASK *pSce) {
    pSce->Data += 1;
    return 1;
}

s32 Evt_end(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;

    if (Sub_ctr != 0) {
        u8 *D0;
        u8 **D1;

        Sub_ctr--;
        D0 = pSce->Ret_addr[Sub_ctr];
        D1 = &pSce->Stack[Sub_ctr][pSce->Ifel_ctr[Sub_ctr] + 1];
        pSce->Sub_ctr = Sub_ctr;
        pSce->Data = D0;
        pSce->pS_SP = D1;
        return 1;
    }
    pSce->Status = 0;
    return 2;
}

s32 Evt_next(SCE_TASK *pSce) {
    pSce->Data += 1;
    return 2;
}

s32 Evt_chain(SCE_TASK *pSce) {
    Event_init(pSce, pSce->Data[3]);
    return 1;
}

s32 Evt_exec(SCE_TASK *pSce) {
    u32 Task_level = pSce->Data[1];
    u32 Evt_no = pSce->Data[3];

    pSce->Data += 4;
    Event_exec(Task_level, Evt_no);
    return 1;
}

s32 Evt_kill(SCE_TASK *pSce) {
    Sce.Sce_task[pSce->Data[1]].Status = 0;
    pSce->Data += 2;
    return 1;
}

s32 Ifel_ck(SCE_TASK *pSce) {
    u8 *pData = pSce->Data += 4;
    u32 D0 = ((u16 *)pData)[-1];

    pSce->Ifel_ctr[pSce->Sub_ctr]++;
    *pSce->pS_SP++ = pData + D0;
    return 1;
}

s32 Else_ck(SCE_TASK *pSce) {
    pSce->pS_SP--;
    pSce->Data += ((SceOpJump *)pSce->Data)->offset;
    pSce->Ifel_ctr[pSce->Sub_ctr]--;
    return 1;
}

s32 Endif(SCE_TASK *pSce) {
    pSce->pS_SP--;
    pSce->Data += 2;
    pSce->Ifel_ctr[pSce->Sub_ctr]--;
    return 1;
}

s32 Sleep(SCE_TASK *pSce) {
    u8 *pData = pSce->Data++;
    u32 Sub_ctr = pSce->Sub_ctr;

    pSce->Lcnt[Sub_ctr][++pSce->Loop_ctr[Sub_ctr]] = ((u16 *)pData)[1];
    return 1;
}

s32 Sleeping(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;

    if (--pSce->Lcnt[Sub_ctr][pSce->Loop_ctr[Sub_ctr]] == 0) {
        pSce->Data += 3;
        pSce->Loop_ctr[Sub_ctr]--;
    }
    return 2;
}

s32 Wsleep(SCE_TASK *pSce) {
    pSce->Loop_ctr[pSce->Sub_ctr]++;
    pSce->Data++;
    return 1;
}

s32 Wsleeping(SCE_TASK *pSce) {
    if (G.Status_flg & STATUS_VOICE) {
        return 2;
    }
    if (Moji.Mess_flg & MESS_ACTIVE) {
        return 2;
    }
    pSce->Data++;
    pSce->Loop_ctr[pSce->Sub_ctr]--;
    return 2;
}

s32 For(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 Sub_ctr = pSce->Sub_ctr;
    u32 D0;

    if (((s16 *)pData)[2] != 0) {
        u32 Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];

        D0 = ((s16 *)pData)[1];
        pSce->Lcnt[Sub_ctr][Loop_ctr] = ((s16 *)pData)[2];
        pData += 6;
        pSce->Data = pData;
        pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    } else {
        D0 = ((s16 *)pData)[1];
        pSce->Data = pData + D0 + 6;
    }
    return 1;
}

s32 For2(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 Sub_ctr = pSce->Sub_ctr;
    u32 D0;

    if ((&G.F_atari)[pData[5]] != 0) {
        u32 Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];

        D0 = ((s16 *)pData)[1];
        pSce->Lcnt[Sub_ctr][Loop_ctr] = (&G.F_atari)[pData[5]];
        pData += 6;
        pSce->Data = pData;
        pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
        pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
        pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    } else {
        D0 = ((s16 *)pData)[1];
        pSce->Data = pData + D0 + 6;
    }
    return 1;
}

s32 Next(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;
    u32 D0 = pSce->Loop_ctr[Sub_ctr];

    if (--pSce->Lcnt[Sub_ctr][D0] != 0) {
        pSce->Data = pSce->Lstack[Sub_ctr][D0];
    } else {
        pSce->Data += 2;
        pSce->Loop_ctr[Sub_ctr]--;
    }
    return 1;
}

s32 While(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;
    u8 *pData = pSce->Data;
    u32 Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    u32 D0 = ((s16 *)pData)[1];

    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pData += 4;
    pSce->Data = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    if (While_main(pSce, pData, pData[-3]) != 0) {
        return 1;
    }
    pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
    pSce->Loop_ctr[Sub_ctr]--;
    return 1;
}

s32 Ewhile(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;

    pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
    pSce->Loop_ctr[Sub_ctr]--;
    return 1;
}

s32 Do(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;
    u8 *pData = pSce->Data;
    u32 Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    u32 D0 = ((s16 *)pData)[1];

    pData += 4;
    pSce->Data = pData;
    pSce->Lstack[Sub_ctr][Loop_ctr] = pData;
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    return 1;
}

s32 Edwhile(SCE_TASK *pSce) {
    u8 *pData = pSce->Data += 2;
    u32 Sub_ctr = pSce->Sub_ctr;

    if (While_main(pSce, pData, pData[-1]) != 0) {
        pSce->Data = pSce->Lstack[Sub_ctr][pSce->Loop_ctr[Sub_ctr]];
        return 1;
    }
    pSce->Loop_ctr[Sub_ctr]--;
    return 1;
}

s32 While_main(SCE_TASK *pSce, u8 *pData, u8 Ofs) {
    u8 *pCk_end = pData + Ofs;
    u32 D0 = Sce_jmp_tbl[*pData](pSce);
    u32 D1;
    u32 D2;

    pData = pSce->Data;
    while (pData != pCk_end) {
        D1 = *(u16 *)pData;
        pData += 2;
        pSce->Data = pData;
        D2 = Sce_jmp_tbl[*pData](pSce);
        pData = pSce->Data;
        if (D1 != 0) {
            D0 |= D2;
        } else {
            D0 &= D2;
        }
    }
    return D0;
}

s32 Switch(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;
    u8 *pData = pSce->Data;
    u32 D0 = ((u16 *)pData)[1];
    u32 Work_no = pData[1];
    u32 Loop_ctr;
    u32 D1;
    u32 D2;

    pData += 4;
    Loop_ctr = ++pSce->Loop_ctr[Sub_ctr];
    pSce->Lbreak[Sub_ctr][Loop_ctr] = pData + D0;
    pSce->Loop_if_class[Sub_ctr][Loop_ctr] = pSce->Ifel_ctr[Sub_ctr];
    D2 = (&G.F_atari)[Work_no];
    while (1) {
        D1 = *pData;
        if (D1 == 0x15) {
            pData += 2;
            break;
        }
        if (D1 == 0x16) {
            pSce->Loop_ctr[Sub_ctr]--;
            pData += 2;
            break;
        }
        D0 = ((u16 *)pData)[1];
        D1 = ((s16 *)pData)[2];
        pData += 6;
        if (D2 == D1) {
            break;
        }
        pData += D0;
    }
    pSce->Data = pData;
    return 1;
}

s32 Case(SCE_TASK *pSce) {
    pSce->Data += 6;
    return 1;
}

s32 Default(SCE_TASK *pSce) {
    pSce->Data += 2;
    return 1;
}

s32 Eswitch(SCE_TASK *pSce) {
    pSce->Loop_ctr[pSce->Sub_ctr]--;
    pSce->Data += 2;
    return 1;
}

s32 Goto(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;
    u8 *pData = pSce->Data;
    s32 D0 = pData[1];
    s32 D1 = pData[2];
    s32 D2 = ((s16 *)pData)[2];

    pSce->Ifel_ctr[Sub_ctr] = D0;
    pSce->pS_SP = &pSce->Stack[Sub_ctr][D0 + 1];
    pSce->Loop_ctr[Sub_ctr] = D1;
    pSce->Data = pData + D2;
    return 1;
}

/* script: calls event script Data[1]: keeps the address after the op in Ret_addr, goes up a level with no if
   or loop open, and reads on from there. */
s32 Gosub(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 Sub_ctr = pSce->Sub_ctr;
    u32 D0 = pData[1];

    pData += 2;
    pSce->Ret_addr[Sub_ctr++] = pData;
    pSce->Ifel_ctr[Sub_ctr] = -1;
    pSce->Loop_ctr[Sub_ctr] = -1;
    pSce->pS_SP = pSce->Stack[Sub_ctr];
    pData = Sce.pCScd;
    pSce->Data = pData + ((u16 *)pData)[D0];
    pSce->Sub_ctr = Sub_ctr;
    return 1;
}

s32 Return(SCE_TASK *pSce) {
    u32 Sub_ctr = --pSce->Sub_ctr;

    pSce->Data = pSce->Ret_addr[Sub_ctr];
    pSce->pS_SP = &pSce->Stack[Sub_ctr][pSce->Ifel_ctr[Sub_ctr] + 1];
    return 1;
}

s32 Break(SCE_TASK *pSce) {
    u32 Sub_ctr = pSce->Sub_ctr;
    u32 Loop_ctr = pSce->Loop_ctr[Sub_ctr];

    pSce->Data = pSce->Lbreak[Sub_ctr][Loop_ctr];
    pSce->Ifel_ctr[Sub_ctr] = pSce->Loop_if_class[Sub_ctr][Loop_ctr];
    pSce->Loop_ctr[Sub_ctr] = Loop_ctr - 1;
    return 1;
}

s32 Work_copy(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 D0 = pData[1];
    s32 D1 = pData[2];
    s32 D2 = pData[3];

    pData += 4;
    pSce->Data = pData;
    if (D2) {
        *(s16 *)(pData + D1) = (&G.F_atari)[D0];
    } else {
        pData[D1] = (&G.F_atari)[D0];
    }
    return 1;
}

s32 Rbj_reset(SCE_TASK *pSce) {
    Replace_rdt();
    Sce.Rbj_reset_flg = 1;
    pSce->Data += 1;
    return 1;
}

s32 Ck(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 D0 = pData[1];
    s32 D1 = pData[2];
    s32 D2 = pData[3];

    pSce->Data = pData + 4;
    return ((Flg_addr[D0]->bits[D1 >> 5] & (0x80000000U >> (D1 & 0x1F))) != 0) ^
           (D2 == 0);
}

/* script: bit Data[2] of the flags Flg_addr[Data[1]]: Data[3] 0 clears it, 1 sets it, 7 toggles it. */
s32 Set(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 D0 = pData[1];
    s32 D1 = pData[2];
    s32 D2 = pData[3];
    u32 *pFlg;
    u32 Bit;
    s32 D3;

    pSce->Data = pData + 4;
    Bit = 0x80000000U;
    pFlg = &Flg_addr[D0]->bits[D1 >> 5];
    D3 = D1 & 0x1F;
    switch (D2) {
    case 0:
        *pFlg &= ~(Bit >> D3);
        return 1;
    case 1:
        *pFlg |= Bit >> D3;
        return 1;
    case 7:
        *pFlg ^= Bit >> D3;
        return 1;
    }
    return 1;
}

/* script: compares variable Data[2] with the s16 at Data + 4, by Member_cmp's comparisons (Data[3]). */
s32 Cmp(SCE_TASK *pSce) {
    u32 D0 = ((u16 *)pSce->Data)[1];
    s32 D1 = ((s16 *)pSce->Data)[2];
    s32 D2;

    pSce->Data += 6;
    D2 = (&G.F_atari)[D0 >> 8];
    switch (D0 & 0xFF) {
        case 0:
            return D2 == D1;
        case 1:
            return D1 < D2;
        case 2:
            return !(D2 < D1);
        case 3:
            return D2 < D1;
        case 4:
            return !(D1 < D2);
        case 5:
            return D2 != D1;
        case 6:
            return (D2 & D1) != 0;
    }
}

s32 Save(SCE_TASK *pSce) {
    SceOpHalf *op = (SceOpHalf *)pSce->Data;
    s32 id = op->id;
    s32 D0 = op->value;

    pSce->Data += sizeof(SceOpHalf);
    (&G.F_atari)[id] = D0;
    return 1;
}

s32 Copy(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];
    u32 D1 = pSce->Data[2];

    pSce->Data += 3;
    (&G.F_atari)[D0] = (&G.F_atari)[D1];
    return 1;
}

s32 Calc(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 a = pData[2];
    s32 b = pData[3];
    s32 c = ((s16 *)pData)[2];

    pSce->Data = pData + 6;
    Calc_branch(a, &(&G.F_atari)[b], c);
    return 1;
}

s32 Calc2(SCE_TASK *pSce) {
    s32 D0 = pSce->Data[1];
    s32 D1 = pSce->Data[2];
    s32 D2 = (&G.F_atari)[pSce->Data[3]];

    pSce->Data += 4;
    Calc_branch(D0, &G.F_atari + D1, D2);
    return 1;
}

/* *Ans Exp= Num for ops 0-11 (+ - * / % | & ^ ~ << u>> s>>), the script's arithmetic. With
   gSceByteVarCount set, the value goes through byteswap16 both ways and the flag clears. */
void Calc_branch(u32 Exp, s16 *Ans, s32 Num) {
    s16 v;

    if (gSceByteVarCount == 0) {
        switch (Exp) {
            case 0:
                *Ans += Num;
                break;
            case 1:
                *Ans -= Num;
                break;
            case 2:
                *Ans *= Num;
                break;
            case 3:
                *Ans /= Num;
                break;
            case 4:
                *Ans %= Num;
                break;
            case 5:
                *Ans |= Num;
                break;
            case 6:
                *Ans &= Num;
                break;
            case 7:
                *Ans ^= Num;
                break;
            case 8:
                *Ans = ~*Ans;
                break;
            case 9:
                *Ans = (u16) *Ans << Num;
                break;
            case 10:
                *Ans = (u16) *Ans >> Num;
                break;
            case 11:
                *Ans >>= Num;
                break;
        }
    } else {
        v = byteswap16(*Ans);
        switch (Exp) {
            case 0:
                v += Num;
                break;
            case 1:
                v -= Num;
                break;
            case 2:
                v *= Num;
                break;
            case 3:
                v /= Num;
                break;
            case 4:
                v %= Num;
                break;
            case 5:
                v |= Num;
                break;
            case 6:
                v &= Num;
                break;
            case 7:
                v ^= Num;
                break;
            case 8:
                v = ~*Ans;
                break;
            case 9:
                v = (u16) v << Num;
                break;
            case 10:
                v = (u16) v >> Num;
                break;
            case 11:
                v >>= Num;
                break;
        }
        *Ans = byteswap16(v);
        gSceByteVarCount = 0;
    }
}

s32 Sce_rnd(SCE_TASK *pSce) {
    pSce->Data += 1;
    Sce_rnd_set();
    return 1;
}

s32 Cut_chg(SCE_TASK *pSce) {
    G.Status_flg |= STATUS_CUT_LOCKED;
    Cut_chg_main(pSce->Data[1] & 0x7F); /* 8 of the rooms' calls have bit 7, dropped here */
    G.Status_flg |= STATUS_CUT_CHANGED;
    pSce->Data += 2;
    return 1;
}

s32 Cut_old(SCE_TASK *pSce) {
    Cut_chg_main(Sce.Cut_old);
    G.Status_flg = (G.Status_flg | STATUS_CUT_CHANGED) & ~STATUS_CUT_LOCKED;
    pSce->Data += 1;
    return 1;
}

/* Changes the camera cut and keeps the last one in Sce.Cut_old; during a door scene only the numbers change. */
void Cut_chg_main(u32 Cut_no) {
    Sce.Cut_old = G.Cut_no;
    G.Cut_no = Cut_no;
    Main.bg_changed = 1;
    if (!(G.System_flg & SYS_DOOR_SCENE)) {
        Cut_change(Cut_no);
    }
}

s32 Cut_auto(SCE_TASK *pSce) {
    if (pSce->Data[1] == 1) {
        G.Status_flg &= ~STATUS_CUT_LOCKED;
    } else {
        G.Status_flg |= STATUS_CUT_LOCKED;
    }
    pSce->Data += 2;
    return 1;
}

/* script: swaps cuts Data[1] and Data[2] in the room's VCUT records (both Fcut and Tcut, up to an Fcut of
   0xFF), and turns to cut Data[2] when the record in use (Cccut_next) belongs to Data[1] */
s32 Cut_replace(SCE_TASK *pSce) {
    VCUT *pCcut = G.pRoom->pVcut;
    u32 D0 = pSce->Data[1];
    u32 D1 = pSce->Data[2];

    for (; pCcut->Fcut != 0xFF; pCcut++) {
        if (pCcut->Fcut == D0) {
            pCcut->Fcut = D1;
        } else if (pCcut->Fcut == D1) {
            pCcut->Fcut = D0;
        }
        if (pCcut->Tcut == D0) {
            pCcut->Tcut = D1;
        } else if (pCcut->Tcut == D1) {
            pCcut->Tcut = D0;
        }
    }
    if (!(G.System_flg & SYS_DOOR_SCENE) && G.Cccut_next->Fcut == D0) {
        Cut_change(D1);
    }
    pSce->Data += 3;
    return 1;
}

/* script: finds the first VCUT record of cut Data[1], then sets Be_flg of the one Data[2] places after it to
   Data[3]. */
s32 Cut_be_set(SCE_TASK *pSce) {
    VCUT *pCcut = G.pRoom->pVcut;
    u32 D0 = pSce->Data[1];

    while (pCcut->Fcut != D0) {
        pCcut++;
    }
    D0 = pSce->Data[2];
    pCcut += D0;
    pCcut->Be_flg = pSce->Data[3];
    pSce->Data += 4;
    return 1;
}

/* script: shows the room's message Data[2] with flags Data[3]; the u16 at Data + 4 is the upper half of the
   stop flags it sets in G.Stop_flg. */
s32 Message_on(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 D0 = pData[2];
    u32 D1 = pData[3];
    u32 D2 = ((u16 *)pData)[2];

    pSce->Data = pData + 6;
    Mess_set(0, D1 | MESS_ATTR_PLACE_ROOM, D0, D2 << 16);
    G.Stop_flg |= D2 << 16;
    return 1;
}

s32 Aot_set(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];

    if (G.Sce_aot[D0] == NULL) {
        G.nSce_aot++;
    }
    G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
    pSce->Data += 0x14;
    return 1;
}

s32 Aot_set_4p(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];

    if (G.Sce_aot[D0] == NULL) {
        G.nSce_aot++;
    }
    G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
    pSce->Data[3] |= AOT_TYPE_QUAD;
    pSce->Data += 0x1C;
    return 1;
}

s32 Door_aot_set(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];

    if (G.Sce_aot[D0] == NULL) {
        G.nSce_aot++;
    }
    G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
    pSce->Data += 0x20;
    return 1;
}

s32 Door_aot_set_4p(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];

    if (G.Sce_aot[D0] == NULL) {
        G.nSce_aot++;
    }
    G.Sce_aot[D0] = (SCE_AOT *)(pSce->Data + 2);
    pSce->Data[3] |= AOT_TYPE_QUAD;
    pSce->Data += 0x28;
    return 1;
}

/* script: sets area Data[1] to an item. When the item's flag is on (taken), the area is emptied and the room
   object that shows it, Data[0x14], hidden; else that object gets the flags in Data[0x15]. D0 is the
   area's number and then those flags (SCE_ITEM_). */
s32 Item_aot_set(SCE_TASK *pSce) {
    Global *pG = &G;
    u8 *pData = pSce->Data;
    u32 Flg_no = ((u16 *)pData)[9];
    u32 Om_no = pData[0x14];
    u32 D0;
    FlagBank *bits;
    SVECTOR Svec; // never used

    pSce->Data += 0x16;
    D0 = pData[1];
    if (pG->Sce_aot[D0] == NULL) {
        pG->nSce_aot++;
    }
    pG->Sce_aot[D0] = (SCE_AOT *)(pData + 2);
    if (pG->Stage_no >= 4) {
        bits = Flg_addr[0x22];
    } else {
        bits = Flg_addr[8];
    }
    if (Flg_ck(bits->bits, Flg_no) != 0) {
        pG->Sce_aot[D0]->Id = 0;
        if (Om_no < 0x20) {
            pG->Ob_model[Om_no].Be_flg = EM_BE_OM_LEFT_OUT;
            pG->Ob_model[Om_no].Spd.b[1] = 0;
        }
    } else {
        D0 = pData[0x15];
        if (Om_no < 0x20) {
            pG->Ob_model[Om_no].Spd.b[1] = D0;
            if (D0 & SCE_ITEM_NO_OBJECT) {
                pG->Ob_model[Om_no].Be_flg = EM_BE_OM_LEFT_OUT;
            }
        }
    }
    return 1;
}

/* Item_aot_set with a longer record, and AOT_TYPE_QUAD set first in Data[3], the area's Type. */
s32 Item_aot_set_4p(SCE_TASK *pSce) {
    Global *pG = &G;
    u8 *pData = pSce->Data;
    u32 Flg_no = ((u16 *)pData)[13];
    u32 Om_no = pData[0x1C];
    u32 D0;
    FlagBank *bits;
    SVECTOR Svec; // never used

    pData[3] |= AOT_TYPE_QUAD;
    pSce->Data = pData + 0x1E;
    D0 = pData[1];
    if (pG->Sce_aot[D0] == NULL) {
        pG->nSce_aot++;
    }
    pG->Sce_aot[D0] = (SCE_AOT *)(pData + 2);
    if (pG->Stage_no >= 4) {
        bits = Flg_addr[0x22];
    } else {
        bits = Flg_addr[8];
    }
    if (Flg_ck(bits->bits, Flg_no) != 0) {
        pG->Sce_aot[D0]->Id = 0;
        if (Om_no < 0x20) {
            pG->Ob_model[Om_no].Be_flg = EM_BE_OM_LEFT_OUT;
            pG->Ob_model[Om_no].Spd.b[1] = 0;
        }
    } else {
        D0 = pData[0x1D];
        if (Om_no < 0x20) {
            pG->Ob_model[Om_no].Spd.b[1] = D0;
            if (D0 & SCE_ITEM_NO_OBJECT) {
                pG->Ob_model[Om_no].Be_flg = EM_BE_OM_LEFT_OUT;
            }
        }
    }
    return 1;
}

/* script: gives area Data[1] a new type, Data[2], and flags, Data[3] (its AOT_TYPE_QUAD stays), and three s16 from
   Data + 4: behind its points. */
s32 Aot_reset(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    u32 D0 = (s8)pData[1];
    SCE_AOT *pAot = G.Sce_aot[D0];
    u32 D1;
    u32 D2;
    s16 *A0;

    if (pAot != NULL) {
        s32 quad;

        pAot->Id = pData[2];
        D0 = pAot->Type;
        quad = D0 & AOT_TYPE_QUAD;
        pAot->Type = pData[3] | quad;
        if (quad) {
            A0 = (s16 *)&pAot->v[8];
        } else {
            A0 = (s16 *)&pAot->v[4];
        }
        D0 = ((s16 *)pData)[2];
        D1 = ((s16 *)pData)[3];
        D2 = ((s16 *)pData)[4];
        A0[0] = D0;
        A0[1] = D1;
        A0[2] = D2;
    }
    pSce->Data = pData + 10;
    return 1;
}

s32 Aot_on(SCE_TASK *pSce) {
    SCE_AOT *pAot = G.Sce_aot[pSce->Data[1]];
    u16 *A0;

    gSceAtCurrent = pAot;
    if (pAot->Type & AOT_TYPE_QUAD) {
        A0 = &pAot->v[8];
    } else {
        A0 = &pAot->v[4];
    }
    Sce_at_jump_tbl[pAot->Id](A0);
    pSce->Data += 2;
    return 1;
}

/* script: sets up room object Data[1]: its kind, place, turn, hit box, parent matrix and model, and its
   texture animation when Data[3] has one of its top bits. */
s32 Obj_model_set(SCE_TASK *pSce) {
    Global *pG = &G;
    u8 *pData = pSce->Data;
    s32 S0, S1, S2; /* the operand triples, in turn; the last is Oma_set_ofs's */
    s32 S3;
    u32 D0;
    ENEMY_WORK *A0;
    u32 D1;

    S0 = pData[2];
    S1 = pData[6];
    D0 = pData[1];
    S2 = ((u16 *)pData)[4];
    A0 = &pG->Ob_model[D0];
    A0->Id = S0;
    A0->nFloor = S1;
    A0->Type = S2;
    D1 = pData[7];
    if (A0->Be_flg != 0) {
        A0->Be_flg = 0;
    } else {
        A0->Be_flg = (s16)(((u16 *)pData)[5] | EM_BE_ACTIVE);
    }
    if (G.pObj_work_end < A0 + 1) {
        G.pObj_work_end = A0 + 1;
    }
    S0 = ((s16 *)pData)[6];
    S1 = ((s16 *)pData)[7];
    S2 = ((s16 *)pData)[8];
    S3 = ((s16 *)pData)[9];
    A0->Attribute = S0;
    A0->M.t.x = S1;
    A0->M.t.y = S2;
    A0->M.t.z = S3;
    if (S0 & EM_ATTR_OM_STARTS_OFF) {
        A0->Be_flg &= ~EM_BE_ACTIVE;
    }
    S0 = ((s16 *)pData)[10];
    S1 = ((s16 *)pData)[11];
    S2 = ((s16 *)pData)[12];
    A0->Cdir.x = S0;
    A0->Cdir.y = S1;
    A0->Cdir.z = S2;
    S0 = ((s16 *)pData)[13];
    S1 = ((s16 *)pData)[14];
    S2 = ((s16 *)pData)[15];
    A0->Atd[0].Ofs_x = S0;
    A0->Atd[0].Ofs_y = S1;
    A0->Atd[0].Ofs_z = S2;
    S0 = ((s16 *)pData)[16];
    S1 = ((s16 *)pData)[17];
    S2 = ((s16 *)pData)[18];
    A0->anim.w = 1;
    A0->Atd[0].At_w = S0;
    A0->Atd[0].At_h = S1;
    A0->Atd[0].At_d = S2;
    switch (D1 & SUPER_KIND_MASK) {
        case SUPER_WORLD:
            A0->pSuper = &gIdentityMatrix;
            break;
        case SUPER_PLAYER:
            A0->pSuper = &pG->Player.M;
            break;
        case SUPER_ENEMY:
            A0->pSuper = &pG->pEnemy[D1 & SUPER_NO_MASK]->M;
            break;
        case SUPER_OBJECT:
            A0->pSuper = &pG->Ob_model[D1 & SUPER_NO_MASK].Workm;
            break;
    }
    if (pG->pRoom->pOmodel[D0].block.model != NULL) {
        Om_init(D0, &pG->pRoom->pOmodel[D0].block);
    } else {
        A0->Be_flg = 0;
    }
    RotMatrix(&A0->Cdir, &A0->M);
    CompM(A0->pSuper, &A0->M, &A0->Workm);
    S0 = pData[3];
    S1 = pData[4];
    S2 = pData[5];
    if (S0 & CC_CTR_KIND_MASK) {
        CC_PARTS_WORK *pCcp = &gTexAnims.entries[gTexAnims.count];

        pCcp->Cc_ctr = S0;
        pCcp->Cc_wait = S1;
        pCcp->Cc_num = S2;
        pCcp->Cc_cnt = 0;
        pCcp->pOm = A0;
        A0->Free.spl.tex_anim = pCcp;
        gTexAnims.count++;
    } else {
        A0->Free.spl.tex_anim = NULL;
    }
    Oma_set_ofs(A0);
    pSce->Data = pData + 0x26;
    return 1;
}

/* Sets the actor's parent matrix by the mode byte's top bits, and its position and rotation. */
s32 Super_set(SCE_TASK *pSce) {
    Global *pG = &G;
    u8 *pData = pSce->Data;
    ENEMY_WORK *A0 = pSce->pWork;
    u32 D0 = pData[2];
    u32 D1 = pData[3];
    ENEMY_WORK *A1;
    s32 S0, S1, S2;

    switch (D0 & SUPER_KIND_MASK) {
        case SUPER_WORLD:
            A0->pSuper = &gIdentityMatrix;
            break;
        case SUPER_PLAYER:
            if (D1 & SUPER_PART) {
                A1 = (ENEMY_WORK *)&pG->Player;
                A0->pSuper = &A1->pSin_parts_ptr[D1 & SUPER_PART_NO_MASK].Workm;
            } else {
                A0->pSuper = &pG->Player.M;
            }
            break;
        case SUPER_ENEMY:
            if (D1 & SUPER_PART) {
                A1 = pG->pEnemy[D0 - 0x80];
                A0->pSuper = &A1->pSin_parts_ptr[D1 & SUPER_PART_NO_MASK].Workm;
            } else {
                A0->pSuper = &pG->pEnemy[D0 - 0x80]->M;
            }
            break;
        case SUPER_OBJECT:
            A0->pSuper = &pG->Ob_model[D0 - 0xC0].Workm;
            break;
    }
    S0 = ((s16 *)pData)[2];
    S1 = ((s16 *)pData)[3];
    S2 = ((s16 *)pData)[4];
    A0->M.t.x = S0;
    A0->M.t.y = S1;
    A0->M.t.z = S2;
    S0 = ((s16 *)pData)[5];
    S1 = ((s16 *)pData)[6];
    S2 = ((s16 *)pData)[7];
    A0->Cdir.x = S0;
    A0->Cdir.y = S1;
    A0->Cdir.z = S2;
    pSce->Data = pData + 0x10;
    return 1;
}

/* Places the actor at an offset (Data's halfwords 2 to 4) from the matrix the mode byte (Data[2]) picks, as
   Super_set picks it, and turns it by halfwords 5 to 7 in the same frame. */
s32 Super_on(SCE_TASK *pSce) {
    MATRIX Workm;
    MATRIX Workm2;
    SVECTOR Svec;
    SVECTOR Svec2;
    u8 *pData = pSce->Data;
    u32 D0 = pData[2];
    u32 D1 = pData[3];
    MATRIX *pMat;
    ENEMY_WORK *A0;
    s32 S0, S1, S2;

    switch (D0 & SUPER_KIND_MASK) {
        case SUPER_WORLD:
            pMat = &gIdentityMatrix;
            break;
        case SUPER_PLAYER:
            if (D1 & SUPER_PART) {
                A0 = (ENEMY_WORK *)&G.Player;
                pMat = &A0->pSin_parts_ptr[D1 & SUPER_PART_NO_MASK].Workm;
            } else {
                pMat = &G.Player.M;
            }
            break;
        case SUPER_ENEMY:
            if (D1 & SUPER_PART) {
                A0 = G.pEnemy[D0 - 0x80];
                pMat = &A0->pSin_parts_ptr[D1 & SUPER_PART_NO_MASK].Workm;
            } else {
                pMat = &G.pEnemy[D0 - 0x80]->M;
            }
            break;
        case SUPER_OBJECT:
            pMat = &G.Ob_model[D0 - 0xC0].Workm;
            break;
    }
    S0 = ((s16 *)pData)[2];
    S1 = ((s16 *)pData)[3];
    S2 = ((s16 *)pData)[4];
    Workm.t.x = S0;
    Workm.t.y = S1;
    Workm.t.z = S2;
    S0 = ((s16 *)pData)[5];
    S1 = ((s16 *)pData)[6];
    S2 = ((s16 *)pData)[7];
    Svec.x = S0;
    Svec.y = S1;
    Svec.z = S2;
    RotMatrix(&Svec, &Workm);
    CompM(pMat, &Workm, &Workm2);
    A0 = pSce->pWork;
    A0->M.t.x = Workm2.t.x;
    A0->M.t.y = Workm2.t.y;
    A0->M.t.z = Workm2.t.z;
    Svec.x = 1000;
    Svec.y = 0;
    Svec.z = 0;
    ApplyMatrixSV(&Workm2, &Svec, &Svec2);
    Bow_3D(&Svec2, &Svec);
    A0->Cdir.x = Svec.x;
    A0->Cdir.y = Svec.y;
    A0->Cdir.z = Svec.z + 0x400;
    pSce->Data = pData + 0x10;
    return 1;
}

s32 Super_reset(SCE_TASK *pSce) {
    ENEMY_WORK *A0 = pSce->pWork;
    SceOpVec *op = (SceOpVec *)pSce->Data;
    s32 S0, S1, S2;

    A0->pSuper = &gIdentityMatrix;
    A0->M.t.x = A0->Workm.t.x;
    A0->M.t.y = A0->Workm.t.y;
    A0->M.t.z = A0->Workm.t.z;
    S0 = op->x;
    S1 = op->y;
    S2 = op->z;
    A0->Cdir.x = S0;
    A0->Cdir.y = S1;
    A0->Cdir.z = S2;
    pSce->Data = (u8 *)(op + 1);
    return 1;
}

s32 Work_set(SCE_TASK *pSce) {
    s32 *vars = (s32 *)&pSce->Spd_x; /* the twelve speeds, cleared as six words */
    u32 D0;
    s32 D1;

    vars[0] = 0;
    vars[1] = 0;
    vars[2] = 0;
    vars[3] = 0;
    vars[4] = 0;
    vars[5] = 0;
    D0 = pSce->Data[1];
    D1 = (s8)pSce->Data[2];
    pSce->Data += 3;
    switch (D0) {
        case 1:
            pSce->pWork = G.pEnemy[0];
            break;
        case 2:
            pSce->pWork = G.pEnemy[1];
            break;
        case 3:
            pSce->pWork = G.pEnemy[D1 + 2];
            break;
        case 4:
            pSce->pWork = (ENEMY_WORK *)&G.Ob_model[D1];
            break;
        case 5:
            pSce->pWork = pDwork[D1];
            break;
    }
    return 1;
}

/* Sets a field of a part by kind: 0 and 1 its color, 2 and 3 the halves of its Be_flg, 4 to 6 its turn. The game
   lists kinds 2, 3 before 0, 1. */
s32 Parts_set(SCE_TASK *pSce) {
    s8 *pData = (s8 *)pSce->Data;
    u32 D0 = pData[2];
    u32 D1 = pData[3];
    u32 D2 = ((u16 *)pData)[2];
    PARTS_W *pP = &pSce->pWork->pSin_parts_ptr[D0];

    switch (D1) {
        case 2:
            ((u16 *)&pP->Be_flg)[1] = D2;
            break;
        case 3:
            ((u16 *)&pP->Be_flg)[0] = D2;
            break;
        case 0:
            *(s16 *)pP->Poly_rgb.b = D2;
            *(s16 *)&pP->block.prim_color = byteswap16((s16)D2);
            break;
        case 1:
            pP->Poly_rgb.b[2] = D2;
            ((u8 *)&pP->block.prim_color)[2] = D2;
            break;
        case 4:
            pP->Cdir.x = D2;
            break;
        case 5:
            pP->Cdir.y = D2;
            break;
        case 6:
            pP->Cdir.z = D2;
            break;
    }
    pSce->Data += 6;
    return 1;
}

s32 Speed_set(SCE_TASK *pSce) {
    u32 D0 = pSce->Data[1];
    u32 D1 = ((u16 *)pSce->Data)[1];

    pSce->Data += 4;
    *(&pSce->Spd_x + D0) = D1; /* it counts on from Spd_x: Dspd, Aspd and Adspd follow it */
    return 1;
}

s32 Add_speed(SCE_TASK *pSce) {
    ENEMY_WORK *A0 = pSce->pWork;
    u32 S0 = pSce->Spd_x;
    u32 S1 = pSce->Spd_y;
    u32 S2 = pSce->Spd_z;

    A0->M.t.x += S0;
    A0->M.t.y += S1;
    A0->M.t.z += S2;
    S0 = pSce->Dspd_x;
    S1 = pSce->Dspd_y;
    S2 = pSce->Dspd_z;
    A0->Cdir.x += S0;
    A0->Cdir.y += S1;
    A0->Cdir.z += S2;
    pSce->Data++;
    return 1;
}

s32 Add_aspeed(SCE_TASK *pSce) {
    pSce->Spd_x += pSce->Aspd_x;
    pSce->Spd_y += pSce->Aspd_y;
    pSce->Spd_z += pSce->Aspd_z;
    pSce->Dspd_x += pSce->Adspd_x;
    pSce->Dspd_y += pSce->Adspd_y;
    pSce->Dspd_z += pSce->Adspd_z;
    pSce->Data += 1;
    return 1;
}

s32 Pos_set(SCE_TASK *pSce) {
    SceOpVec *op = (SceOpVec *)pSce->Data;
    ENEMY_WORK *pW = pSce->pWork;
    s32 S0 = op->x;
    s32 S1 = op->y;
    s32 S2 = op->z;

    pW->M.t.x = S0;
    pW->M.t.y = S1;
    pW->M.t.z = S2;
    pSce->Data = (u8 *)(op + 1);
    return 1;
}

s32 Dir_set(SCE_TASK *pSce) {
    SceOpVec *op = (SceOpVec *)pSce->Data;
    ENEMY_WORK *pW = pSce->pWork;
    s32 S0 = op->x;
    s32 S1 = op->y;
    s32 S2 = op->z;

    pW->Cdir.x = S0;
    pW->Cdir.y = S1;
    pW->Cdir.z = S2;
    pSce->Data = (u8 *)(op + 1);
    return 1;
}

s32 Member_set(SCE_TASK *pSce) {
    SceOpHalf *op = (SceOpHalf *)pSce->Data;

    Member_set_branch(pSce->pWork, op->id, op->value);
    pSce->Data += 4;
    return 1;
}

s32 Member_set2(SCE_TASK *pSce) {
    Member_set_branch(pSce->pWork, pSce->Data[1], (&G.F_atari)[pSce->Data[2]]);
    pSce->Data += 3;
    return 1;
}

/* The scripts' work variables by id: the fields of an ENEMY_WORK. The game lists id 1 (the half at 0) before
   id 0 (the half at 2): the switch keeps that order so the jump table points the same way. */
void Member_set_branch(ENEMY_WORK *pW, u32 Member, s32 D0) {
    switch (Member) {
        case 1: ((u16 *)&pW->Be_flg)[0] = D0; break;
        case 0: ((u16 *)&pW->Be_flg)[1] = D0; break;
        case 2: pW->Routine_0 = D0; break;
        case 3: pW->Routine_1 = D0; break;
        case 4: pW->Routine_2 = D0; break;
        case 5: pW->Routine_3 = D0; break;
        case 6: pW->Id = D0; break;
        case 7: pW->Type = D0; break;
        case 8: pW->At_obj_no = D0; break;
        case 9: pW->At_sce_no = D0; break;
        case 10: pW->Attribute = D0; break;
        case 11: pW->M.t.x = D0; break;
        case 12: pW->M.t.y = D0; break;
        case 13: pW->M.t.z = D0; break;
        case 14: pW->Cdir.x = D0; break;
        case 15: pW->Cdir.y = D0; break;
        case 16: pW->Cdir.z = D0; break;
        case 17: pW->nFloor = D0; break;
        case 18: pW->Status_flg = D0; break;
        case 19: pW->Ground = D0; break;
        case 20: pW->Dest_x = D0; break;
        case 21: pW->Dest_z = D0; break;
        case 22: pW->Sce_flg = D0; break;
        case 23: pW->Sce_free0 = D0; break;
        case 24: pW->Sce_free1 = D0; break;
        case 25: pW->Sce_free2 = D0; break;
        case 26: pW->Sce_free3 = D0; break;
        case 27: pW->Spd.b[0] = D0; break;
        case 28: pW->Spd.v.x = D0; break;
        case 29: pW->Spd.v.y = D0; break;
        case 30: pW->Spd.v.z = D0; break;
        case 31: pW->anim.b[2] = D0; break;
        case 32: pW->Atd[0].Ofs_x = D0; break;
        case 33: pW->Atd[0].Ofs_y = D0; break;
        case 34: pW->Atd[0].Ofs_z = D0; break;
        case 35: pW->Atd[0].At_w = D0; break;
        case 36: pW->Atd[0].At_h = D0; break;
        case 37: pW->Atd[0].At_d = D0; break;
        case 38: pW->Parts0_pos_y = D0; break;
        case 39: pW->Sca_old_x = D0; break;
        case 40: pW->Sca_old_z = D0; break;
        case 41: ((u16 *)&pW->Free)[0] = D0; break;
        case 42: ((u16 *)&pW->Free)[1] = D0; break;
        case 43: pW->Damage_cnt = D0; break;
    }
}

s32 Member_copy(SCE_TASK *pSce) {
    s8 *pData = (s8 *)pSce->Data;
    u32 D0 = pData[1];
    u32 D1 = pData[2];

    pSce->Data = (u8 *)(pData + 3);
    (&G.F_atari)[D0] = Load_member_branch(pSce->pWork, D1);
    return 1;
}

/* the comparison ops (Data[3]) of a work field (Load_member_branch) against an s16; other ops
   return nothing, as in the game */
s32 Member_cmp(SCE_TASK *pSce) {
    u8 *pData = pSce->Data;
    s32 D0 = ((u16 *)pData)[1];
    s32 D1 = ((s16 *)pData)[2];
    s32 D2;

    pSce->Data = pData + 6;
    D2 = Load_member_branch(pSce->pWork, D0 >> 8);
    switch (D0 & 0xFF) {
        case 0:
            return D2 == D1;
        case 1:
            return D1 < D2;
        case 2:
            return !(D2 < D1);
        case 3:
            return D2 < D1;
        case 4:
            return !(D1 < D2);
        case 5:
            return D2 != D1;
        case 6:
            return (D2 & D1) != 0;
    }
}

/* Returns a field of an object by its number in the script commands, for Member_copy and Member_cmp; any other
   number returns nothing. */
s32 Load_member_branch(ENEMY_WORK *pW, u32 Member) {
    switch (Member) {
        case 1: return ((u16 *)&pW->Be_flg)[0];
        case 0: return ((u16 *)&pW->Be_flg)[1];
        case 2: return pW->Routine_0;
        case 3: return pW->Routine_1;
        case 4: return pW->Routine_2;
        case 5: return pW->Routine_3;
        case 6: return pW->Id;
        case 7: return pW->Type;
        case 8: return pW->At_obj_no;
        case 9: return pW->At_sce_no;
        case 10: return pW->Attribute;
        case 11: return pW->M.t.x;
        case 12: return pW->M.t.y;
        case 13: return pW->M.t.z;
        case 14: return pW->Cdir.x;
        case 15: return pW->Cdir.y;
        case 16: return pW->Cdir.z;
        case 17: return pW->nFloor;
        case 18: return pW->Status_flg;
        case 19: return pW->Ground;
        case 20: return pW->Dest_x;
        case 21: return pW->Dest_z;
        case 22: return pW->Sce_flg;
        case 23: return pW->Sce_free0;
        case 24: return pW->Sce_free1;
        case 25: return pW->Sce_free2;
        case 26: return pW->Sce_free3;
        case 27: return pW->Spd.b[0];
        case 28: return pW->Spd.v.x;
        case 29: return pW->Spd.v.y;
        case 30: return pW->Spd.v.z;
        case 31: return pW->anim.b[2];
        case 32: return pW->Atd[0].Ofs_x;
        case 33: return pW->Atd[0].Ofs_y;
        case 34: return pW->Atd[0].Ofs_z;
        case 35: return pW->Atd[0].At_w;
        case 36: return pW->Atd[0].At_h;
        case 37: return pW->Atd[0].At_d;
        case 38: return pW->Parts0_pos_y;
        case 39: return pW->Sca_old_x;
        case 40: return pW->Sca_old_z;
        case 41: return ((u16 *)&pW->Free)[0];
        case 42: return ((u16 *)&pW->Free)[1];
        case 43: return pW->Damage_cnt;
    }
}

s32 Member_calc(SCE_TASK *pSce) {
    s32 D0 = ((u16 *)pSce->Data)[1];
    s32 D1 = ((s16 *)pSce->Data)[2];

    Calc_branch(D0 >> 8, Load_member_addr_branch(pSce->pWork, D0 & 0xFF), D1);
    pSce->Data += 6;
    return 1;
}

s32 Member_calc2(SCE_TASK *pSce) {
    s16 *var = Load_member_addr_branch(pSce->pWork, pSce->Data[2]);

    Calc_branch(pSce->Data[1], var, (&G.F_atari)[pSce->Data[3]]);
    pSce->Data += 4;
    return 1;
}

/* byte variables count themselves in gSceByteVarCount */
void *Load_member_addr_branch(ENEMY_WORK *pW, u32 Member) {
    switch (Member) {
        case 1: return &((u16 *)&pW->Be_flg)[0];
        case 0: return &((u16 *)&pW->Be_flg)[1];
        case 2: gSceByteVarCount++; return &pW->Routine_0;
        case 3: gSceByteVarCount++; return &pW->Routine_1;
        case 4: gSceByteVarCount++; return &pW->Routine_2;
        case 5: gSceByteVarCount++; return &pW->Routine_3;
        case 6: gSceByteVarCount++; return &pW->Id;
        case 7: return &pW->Type;
        case 8: gSceByteVarCount++; return &pW->At_obj_no;
        case 9: gSceByteVarCount++; return &pW->At_sce_no;
        case 10: return &pW->Attribute;
        case 11: return &pW->M.t.x;
        case 12: return &pW->M.t.y;
        case 13: return &pW->M.t.z;
        case 14: return &pW->Cdir.x;
        case 15: return &pW->Cdir.y;
        case 16: return &pW->Cdir.z;
        case 17: return &pW->nFloor;
        case 18: return &pW->Status_flg;
        case 19: return &pW->Ground;
        case 20: return &pW->Dest_x;
        case 21: return &pW->Dest_z;
        case 22: return &pW->Sce_flg;
        case 23: return &pW->Sce_free0;
        case 24: return &pW->Sce_free1;
        case 25: return &pW->Sce_free2;
        case 26: return &pW->Sce_free3;
        case 27: gSceByteVarCount++; return &pW->Spd.b[0];
        case 28: return &pW->Spd.v.x;
        case 29: return &pW->Spd.v.y;
        case 30: return &pW->Spd.v.z;
        case 31: gSceByteVarCount++; return &pW->anim.b[2];
        case 32: return &pW->Atd[0].Ofs_x;
        case 33: return &pW->Atd[0].Ofs_y;
        case 34: return &pW->Atd[0].Ofs_z;
        case 35: return &pW->Atd[0].At_w;
        case 36: return &pW->Atd[0].At_h;
        case 37: return &pW->Atd[0].At_d;
        case 38: return &pW->Parts0_pos_y;
        case 39: return &pW->Sca_old_x;
        case 40: return &pW->Sca_old_z;
        case 41: return &((u16 *)&pW->Free)[0];
        case 42: return &((u16 *)&pW->Free)[1];
        case 43: gSceByteVarCount++; return &pW->Damage_cnt;
    }
}

s32 Dir_ck(SCE_TASK *pSce) {
    SceOpVec *next = (SceOpVec *)(pSce->Data += sizeof(SceOpVec));

    return Goto00_ck(pSce->pWork, next[-1].x, next[-1].y, next[-1].z) == 0;
}

/* For each item of the room (kind 2 in Sce_aot) reseeds gRandomSeed from gRandomItemSeeds by the
   option nibble, draws a new amount in the range its kind allows and a new item from
   gRandomItemPicks, and gives its object the new model. gRandomSeed is put back at the end. */

/* out = the next number of the sequence at gRandomSeed, range + base, rounded */
#define ROUND_RANDOM(out, range, base)                                                             \
    {                                                                                              \
        s32 r = gRandomSeed * 0x41C64E6D + 0x3039;                                           \
        f32 v;                                                                                     \
        f32 a;                                                                                     \
        f32 frac;                                                                                  \
                                                                                                   \
        gRandomSeed = r;                                                                     \
        v = ((r >> 16) & 0x7FFF) % 32767 / 32767.0 * (range) + (base);                             \
        a = v;                                                                                     \
        if (v < 0.0f) {                                                                            \
            a = -v;                                                                                \
        }                                                                                          \
        frac = a;                                                                                  \
        frac -= (f32) (s32) frac;                                                                  \
        if (frac > 0.5) {                                                                          \
            if (v > 0.0) {                                                                         \
                v = v + (1.0 - frac);                                                              \
            } else {                                                                               \
                v = v - frac;                                                                      \
            }                                                                                      \
        } else if (v >= 0.0) {                                                                     \
            v = v - frac;                                                                          \
        } else {                                                                                   \
            v = v - (1.0 - frac);                                                                  \
        }                                                                                          \
        out = v;                                                                                   \
    }

void item_randomize_room_items(void) {
    Global *pG = &G;
    s32 seen;
    s32 i;
    u32 saved;
    u32 count;
    u32 bank;

    if (pG->Stage_no == 0 || (pG->Stage_no == 1 && pG->Room_no == 0)) {
        return;
    }
    if (pG->Player.Id == 0xE || pG->Player.Id == 0xF) {
        gRandomItemPlayerKind = pG->Player.Id;
        return;
    }
    if (gRandomItemPlayerKind == 0xE || gRandomItemPlayerKind == 0xF) {
        gRandomItemPlayerKind = pG->Player.Id;
        return;
    }
    saved = gRandomSeed;
    count = pG->nSce_aot;
    bank = (u32)pG->Status_flg >> 31;
    gRandomItemPlayerKind = pG->Player.Id;
    for (i = 0, seen = 0; seen < count;) {
        SCE_AOT *p = G.Sce_aot[i++];
        u8 *pick;
        s32 n;
        u32 slot;

        if (p == NULL) {
            continue;
        }
        seen++;
        pick = gRandomItemPicks[0][0];
        if (p->Id != 2) {
            continue;
        }
        gRandomSeed = gRandomItemSeeds[G.options >> 4] * AOT_ITEM(p)->taken_flag * 0x41C64E6D + 0x3039;
        switch (AOT_ITEM(p)->get_id) {
            case ITEM_BOW_GUN_BOLTS:
                ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 36.0, 36.0);
                goto pick1;
            case ITEM_SHOTGUN_SHELLS:
                ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 7.0, 7.0);
                goto pick1;
            case ITEM_H_GUN_BULLETS:
                ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 15.0, 15.0);
                goto pick1;
            case ITEM_M_BULLETS:
                ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 8.0, 8.0);
                goto pick1;
            case ITEM_FLAME_ROUNDS:
                ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 6.0, 6.0);
                goto pick1;
            case ITEM_G_ROUNDS:
                ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 6.0, 6.0);
            pick1:
                ROUND_RANDOM(n, 9.0, 0.0);
                pick = gRandomItemPicks[bank][0] + n * 2;
                if (pick == NULL) {
                    continue;
                }
                if (*pick == ITEM_GREEN_HERB) {
                    AOT_ITEM(p)->count = 1;
                }
                break;
            case ITEM_F_AID_SPRAY:
            case ITEM_GREEN_HERB:
            case ITEM_RED_HERB:
            case ITEM_BLUE_HERB:
                ROUND_RANDOM(n, 7.0, 0.0);
                pick = gRandomItemPicks[bank][1] + n * 2;
                if (pick == NULL) {
                    continue;
                }
                if (*pick == ITEM_H_GUN_BULLETS) {
                    ROUND_RANDOM(*(s16 *)&AOT_ITEM(p)->count, 15.0, 15.0);
                }
                break;
            default:
                continue;
        }
        if (pick == NULL) {
            continue;
        }
        slot = AOT_ITEM(p)->model_no;
        AOT_ITEM(p)->get_id = pick[0];
        if (slot < 0x20) {
            ModelHeader *model = G.Ob_model[slot].block.model;

            if (gRandomItemModels != NULL && model != NULL) {
                Om_init(slot, &gRandomItemModels[pick[1]].block);
            }
        }
    }
    gRandomSeed = saved;
}
