#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "room.h"
#include "effect.h"
#include "gfx.h"
#include "gmath.h"
#include "main.h"
#include "player.h"
#include "title.h"

#include "em_life.h"

void (*Esp_tblj[])(void) = {
    dummy,
    Esp_01,
    Esp_02,
    Esp_03,
    Esp_04,
    Esp_05,
    Esp_06,
    Esp_07,
    Esp_08,
    Esp_09,
    Esp_0a,
    Esp_0b,
    Esp_0c,
    Esp_0d,
    Esp_0e,
    Esp_0f,
    Esp_10,
    Esp_11,
    Esp_12,
    Esp_13,
    Esp_14,
    Esp_15,
    Esp_16,
    Esp_17,
    Esp_18,
    Esp_19,
    Esp_1a,
    Esp_1b,
    Esp_1c,
    Esp_1d,
    Esp_1e,
    Esp_1f,
    Esp_20,
    Esp_21,
    Esp_22,
    Esp_23,
    Esp_24,
    Esp_25,
    Esp_26,
    Esp_27,
    Esp_28,
    Esp_29,
    Esp_2a,
    Esp_2b,
    Esp_2c,
    Esp_2d,
    Esp_2e,
    Esp_2f,
    Esp_30,
    Esp_31,
    Esp_32,
    Esp_33,
    Esp_34,
    Esp_35,
    Esp_36,
    Esp_37,
    Esp_38,
    Esp_39,
    Esp_3a,
    Esp_3b,
    Esp_3c,
    Esp_3d,
    Esp_3e,
    Esp_3f,
    Esp_40,
    Esp_41,
    Esp_42,
    Esp_43,
    Esp_44,
    Esp_45,
    Esp_46,
    Esp_47,
    Esp_48,
    Esp_49,
    Esp_4a,
    Esp_4b,
    Esp_4c,
    Esp_4d,
    Esp_4e,
    Esp_4f,
    Esp_50,
    Esp_51,
    Esp_52,
    Esp_53,
    Esp_54,
    Esp_55,
    Esp_56,
    Esp_57,
    Esp_58,
    Esp_59,
    Esp_5a,
    Esp_5b,
    Esp_5c,
    Esp_5d,
    Esp_5e,
    Esp_5f,
};

u16 gEffectFiles[] = {
    0x1E94, 0x1E95, 0x1E96, 0x1E97, 0x1E98, 0x1E99, 0x1E9A, 0x1E9B, 0x1E9C, 0x1E9D, 0x1E9E, 0x1E9F,
    0x1EA0, 0x1EA1, 0x1EA2, 0x1EA3, 0x1EA4, 0x1EA5, 0x1EA6, 0x1EA7, 0x1EA8, 0x1EA9, 0x1EAA, 0x1EAB,
    0x1EAC, 0x1EAD, 0x1EAE, 0xFFFF, 0x1EAF, 0x1EB0, 0x1EB1, 0x1EB2, 0x1EB3, 0x1EB4, 0x1EB5, 0x1EB6,
    0x1EB7, 0xFFFF, 0x1EB8, 0x1EB9, 0x1EBA, 0x1EBB, 0x1EBC, 0x1EBD, 0x1EBE, 0x1EBF, 0xFFFF, 0x1EC0,
    0x1EC1, 0,
};

ESP_WORK *gCurEffect;
u8 Espid[16];
u32 *pEspdt[64];
u32 *pEspmv[64];
ESP_WORK gEffectSlots[0x60];

/* Ends all effects, forgets every effect file and loads the common ones (gCommonEspIds) at gWorkHeap. */
u8 Esp_init_C(void) {
    u32 D0;

    for (D0 = 96; D0 != 0;) {
        D0--;
        gEffectSlots[D0].Be_flg = 0;
    }
    for (D0 = 16; D0 != 0;) {
        D0--;
        Espid[D0] = 0xFF;
    }
    for (D0 = 64; D0 != 0;) {
        D0--;
        pEspdt[D0] = (u32 *) -1;
        pEspmv[D0] = (u32 *) -1;
    }
    Esp_data_set0(gCommonEspIds, (s32)gWorkHeap, 0);
    return 0;
}

s32 Esp_init_R(void) {
    u32 cnt0;
    u32 cnt1;

    for (cnt0 = 96; cnt0 != 0;) {
        cnt0--;
        gEffectSlots[cnt0].Be_flg = 0;
    }
    for (cnt0 = 8; cnt0 < 16;) {
        cnt1 = Espid[cnt0];
        if (cnt1 == 0xFF) {
            cnt0 = 16;
        } else {
            pEspdt[cnt1] = (u32 *) -1;
            pEspmv[cnt1] = (u32 *) -1;
            Espid[cnt0] = 0xFF;
            cnt0++;
        }
    }
    if (G.pRoom->pEsp_hed == NULL) {
        return 0;
    }
    if (*G.pRoom->pEsp_hed != -1) {
        G.pFree_work = Esp_data_set0(G.pRoom->pEsp_hed, G.pFree_work, 8);
    }
    Esp_data_set1(G.pRoom->pEsp_tim_end, G.pRoom->pEsp_tim);
    return 0;
}

s32 Esp_data_set0(void *list, u32 addr, s32 first) {
    u32 cnt0 = 0;
    u32 id;
    u32 addres;
    u32 D0;
    u32 D1;
    u16 lo;

    do {
        id = Espid[cnt0 + first] = ((u8 *) list)[cnt0];
        if (id == 0xFF) {
            return addr;
        }
        cnt0++;
        addr = (addr + 7) & ~7;
        addres = addr;
        pEspmv[id] = (u32 *) addres;
        addr += Cd_read(gEffectFiles[id], (void *) addr, 1, "EFF");
        pEspdt[id] = (u32 *) addres;
        D0 = byteswap32(*(u32 *) addres);
        D1 = D0 >> 16;
        lo = D0;
        pEspmv[id] = (u32 *) (addres + (lo * 2 + D1 + 2) * 4);
    } while (cnt0 < 8);
    return (addr + 7) & ~7;
}

/* Each loaded effect file's sprites: their v counted from the smallest one. */
void Esp_data_set1(u32 *plong, u32 *ptr) {
    u32 D0;
    u32 D1;
    s16 *data;
    SPRITEGp *pSpgp;
    u32 min;

    for (D0 = 0; D0 < 16; D0++) {
        if (D0 >= 8 && Espid[D0] == 0xFF) {
            break;
        }
        data = (s16 *) pEspdt[Espid[D0]];
        min = 0x7FFFFFFF;
        pSpgp = (SPRITEGp *) ((u8 *) data + ((s16) byteswap16(*data) * 8 + 8));
        D1 = (u32) byteswap32(*(s32 *) data) >> 16;
        do {
            D1--;
            min = pSpgp->V < min ? pSpgp->V : min;
            pSpgp++;
        } while (D1 != 0);
        pSpgp = (SPRITEGp *) ((u8 *) data + ((s16) byteswap16(*data) * 8 + 8));
        D1 = (u32) byteswap32(*(s32 *) data) >> 16;
        do {
            D1--;
            pSpgp->V -= min;
            pSpgp++;
        } while (D1 != 0);
    }
}

/* What the parts of one effect share: an ESP_WORK's 0x64 bytes from Be_flg on, copied whole to each further part. */
typedef struct ESPECT_BASE {
    /* 0x00 */ s32 data[0x19];
} ESPECT_BASE;

/* The record at pMoveseq into the effect's first 0x18 bytes, its halfwords swapped. */
#define effect_load_record(pEsp) \
    { \
        *(s32 *)&(pEsp)->Routine0 = *(s32 *)&(pEsp)->pMoveseq->Routine0; \
        (pEsp)->Transx = byteswap16((pEsp)->pMoveseq->Transx); \
        (pEsp)->Transy = byteswap16((pEsp)->pMoveseq->Transy); \
        *(s32 *)&(pEsp)->Add_x = *(s32 *)&(pEsp)->pMoveseq->Add_x; \
        (pEsp)->Speed_x = byteswap16((pEsp)->pMoveseq->Speed_x); \
        (pEsp)->Speed_y = byteswap16((pEsp)->pMoveseq->Speed_y); \
        (pEsp)->Speed_z = byteswap16((pEsp)->pMoveseq->Speed_z); \
        (pEsp)->Free3 = byteswap16((pEsp)->pMoveseq->Free3); \
        (pEsp)->Free4 = byteswap16((pEsp)->pMoveseq->Free4); \
        (pEsp)->Free5 = byteswap16((pEsp)->pMoveseq->Free5); \
    }

/* Starts an effect: id bytes in bit pick its tables, the first free entry from the top takes the
   first record and each further record takes the next free one. Returns the first entry's index.
   The two gotos stay in the five of them (a loop that breaks and tests pEsp after it: 31 instructions differ). */
s32 Esp_call(u32 bit, s16 dir_y, MATRIX *pmat, SVECTOR *svec) {
    u32 id = bit >> 24;
    s16 *pAddr;
    u32 tp;
    s16 *pU16;
    s16 *pAddr2;
    u32 nmvgp;
    u32 nseq;
    u32 wk;
    u32 cnt;
    u32 b_wk;
    ESP_WORK *pEsp;

    if (!(G.options & OPTION_VIOLENCE_MASK)) {
        if (id == 0 || id == 8 || id == 9 || id == 0x1F || id == 0x26) {
            return;
        }
    }
    pAddr = (s16 *)pEspmv[id];
    tp = (u8)(bit >> 16);
    pAddr += (s16)byteswap16(pAddr[tp & 7]) * 2;
    wk = 96;
    nmvgp = (s16)byteswap16(*pAddr);
    pAddr += 2;
    pU16 = (s16 *)pEspdt[id];
    nseq = (s16)byteswap16(*pU16) * 4 + 4;
    while (wk != 0) {
        wk--;
        if (gEffectSlots[wk].Be_flg == 0) {
            pEsp = &gEffectSlots[wk];
            goto found;
        }
    }
    return -1;
found:
    pEsp->Be_flg = ESP_BE_START;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    *(s32 *)&pEsp->Id = byteswap32((tp << 16) | id);
    *(s16 *)&pEsp->Anm_time = byteswap16(((u8 *)pU16)[10]);
    pEsp->DirY = dir_y;
    *(s32 *)&pEsp->Mov_x = 0;
    b_wk = wk;
    *(s32 *)&pEsp->Mov_z = byteswap32(byteswap16(pU16[3]) << 16);
    if (svec != NULL) {
        *(s32 *)&pEsp->Hot_x = ((s32 *)svec)[0];
        *(s32 *)&pEsp->Hot_z = ((s32 *)svec)[1];
    } else {
        *(s32 *)&pEsp->Hot_x = 0;
        *(s32 *)&pEsp->Hot_z = 0;
    }
    pEsp->Clut = pU16[2] + (tp >> 3) * 64;
    *(s32 *)&pEsp->Pos[0] = 0;
    pEsp->Pos[2] = 0;
    pEsp->Mag = bit;
    *(s32 *)&pEsp->Old_z = 0x100;
    *(s32 *)&pEsp->Old_x = 0;
    *(s32 *)&pEsp->Cdir_x = 0;
    *(s32 *)&pEsp->Cdir_z = 0;
    *(MATRIX *)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
    pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
    pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 2);
    nmvgp--;
    effect_load_record(pEsp);
    while (nmvgp != 0) {
        while (wk != 0) {
            wk--;
            if (gEffectSlots[wk].Be_flg == 0) {
                pEsp = &gEffectSlots[wk];
                goto found2;
            }
        }
        return -2;
found2:
        pEsp->Be_flg = ESP_BE_START;
        pEsp->Padd0 = 0;
        *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&gEffectSlots[b_wk].Be_flg;
        pEsp->Wk_no = b_wk;
        pAddr2 = pAddr;
        cnt = nmvgp;
        do {
            cnt--;
            pAddr2 += (s16)byteswap16(*pAddr2) * 12 + 2;
        } while (cnt != 0);
        pAddr2 += 2;
        pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
        nmvgp--;
        effect_load_record(pEsp);
    }
    return b_wk;
}

/* Esp_call with a second vector: each entry takes dsv's three halfwords as its rotation (Cdir_x to Cdir_z). */
s32 Esp_call3D(u32 bit, s16 dir_y, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv) {
    u32 id = bit >> 24;
    s16 *pAddr = (s16 *)pEspmv[id];
    u32 tp = (u8)(bit >> 16);
    s16 *pU16;
    s16 *pAddr2;
    u32 nmvgp;
    u32 nseq;
    u32 wk;
    u32 cnt;
    u32 b_wk;
    ESP_WORK *pEsp;

    pAddr += (s16)byteswap16(pAddr[tp & 7]) * 2;
    wk = 96;
    nmvgp = (s16)byteswap16(*pAddr);
    pAddr += 2;
    pU16 = (s16 *)pEspdt[id];
    nseq = (s16)byteswap16(*pU16) * 4 + 4;
    while (wk != 0) {
        wk--;
        if (gEffectSlots[wk].Be_flg == 0) {
            pEsp = &gEffectSlots[wk];
            goto found;
        }
    }
    return -1;
found:
    pEsp->Be_flg = ESP_BE_START;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    *(s32 *)&pEsp->Id = byteswap32((tp << 16) | id);
    b_wk = wk;
    *(s16 *)&pEsp->Anm_time = byteswap16(((u8 *)pU16)[10]);
    pEsp->DirY = dir_y;
    *(s32 *)&pEsp->Mov_x = 0;
    *(s32 *)&pEsp->Mov_z = byteswap32(byteswap16(pU16[3]) << 16);
    if (svec != NULL) {
        *(s32 *)&pEsp->Hot_x = ((s32 *)svec)[0];
        *(s32 *)&pEsp->Hot_z = ((s32 *)svec)[1];
    } else {
        *(s32 *)&pEsp->Hot_x = 0;
        *(s32 *)&pEsp->Hot_z = 0;
    }
    pEsp->Clut = pU16[2] + (tp >> 3) * 64;
    *(s32 *)&pEsp->Old_z = 0x100;
    *(s32 *)&pEsp->Pos[0] = 0;
    pEsp->Pos[2] = 0;
    pEsp->Mag = bit;
    *(s32 *)&pEsp->Old_x = 0;
    *(s32 *)&pEsp->Cdir_x = 0;
    *(s32 *)&pEsp->Cdir_z = 0;
    *(MATRIX *)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
    pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
    pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 2);
    nmvgp--;
    effect_load_record(pEsp);
    *(s32 *)&pEsp->Cdir_x = ((s32 *)dsv)[0];
    pEsp->Cdir_z = dsv->z;
    while (nmvgp != 0) {
        while (wk != 0) {
            wk--;
            if (gEffectSlots[wk].Be_flg == 0) {
                pEsp = &gEffectSlots[wk];
                goto found2;
            }
        }
        return -2;
found2:
        pEsp->Be_flg = ESP_BE_START;
        pEsp->Padd0 = 0;
        *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&gEffectSlots[b_wk].Be_flg;
        pEsp->Wk_no = b_wk;
        pAddr2 = pAddr;
        cnt = nmvgp;
        do {
            cnt--;
            pAddr2 += (s16)byteswap16(*pAddr2) * 12 + 2;
        } while (cnt != 0);
        pAddr2 += 2;
        pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
        nmvgp--;
        effect_load_record(pEsp);
        *(s32 *)&pEsp->Cdir_x = ((s32 *)dsv)[0];
        pEsp->Cdir_z = dsv->z;
    }
    return b_wk;
}

/* Esp_call3D with Id2 (the low byte) and the heading (the high half) packed into dir_y_id2. */
s32 Esp_call3D2(u32 bit, u32 dir_y_id2, MATRIX *pmat, SVECTOR *svec, SVECTOR *dsv) {
    u32 id = bit >> 24;
    s16 *pAddr = (s16 *)pEspmv[id];
    u32 tp = (u8)(bit >> 16);
    s16 *pU16;
    s16 *pAddr2;
    u32 nmvgp;
    u32 nseq;
    u32 wk;
    u32 cnt;
    u32 b_wk;
    ESP_WORK *pEsp;

    pAddr += (s16)byteswap16(pAddr[tp & 7]) * 2;
    wk = 96;
    nmvgp = (s16)byteswap16(*pAddr);
    pAddr += 2;
    pU16 = (s16 *)pEspdt[id];
    nseq = (s16)byteswap16(*pU16) * 4 + 4;
    while (wk != 0) {
        wk--;
        if (gEffectSlots[wk].Be_flg == 0) {
            pEsp = &gEffectSlots[wk];
            goto found;
        }
    }
    return -1;
found:
    pEsp->Be_flg = ESP_BE_START;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    *(s32 *)&pEsp->Id = byteswap32(id + ((dir_y_id2 << 8) & 0xFFFF) + (tp << 16));
    b_wk = wk;
    *(s16 *)&pEsp->Anm_time = byteswap16(((u8 *)pU16)[10]);
    pEsp->DirY = dir_y_id2 >> 16;
    *(s32 *)&pEsp->Mov_x = 0;
    *(s32 *)&pEsp->Mov_z = byteswap32(byteswap16(pU16[3]) << 16);
    if (svec != NULL) {
        *(s32 *)&pEsp->Hot_x = ((s32 *)svec)[0];
        *(s32 *)&pEsp->Hot_z = ((s32 *)svec)[1];
    } else {
        *(s32 *)&pEsp->Hot_x = 0;
        *(s32 *)&pEsp->Hot_z = 0;
    }
    pEsp->Clut = pU16[2] + (tp >> 3) * 64;
    *(s32 *)&pEsp->Old_z = 0x100;
    *(s32 *)&pEsp->Pos[0] = 0;
    pEsp->Pos[2] = 0;
    pEsp->Mag = bit;
    *(s32 *)&pEsp->Old_x = 0;
    *(s32 *)&pEsp->Cdir_x = 0;
    *(s32 *)&pEsp->Cdir_z = 0;
    *(MATRIX *)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
    pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
    pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 2);
    nmvgp--;
    effect_load_record(pEsp);
    *(s32 *)&pEsp->Cdir_x = ((s32 *)dsv)[0];
    pEsp->Cdir_z = dsv->z;
    while (nmvgp != 0) {
        while (wk != 0) {
            wk--;
            if (gEffectSlots[wk].Be_flg == 0) {
                pEsp = &gEffectSlots[wk];
                goto found2;
            }
        }
        return -2;
found2:
        pEsp->Be_flg = ESP_BE_START;
        pEsp->Padd0 = 0;
        *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&gEffectSlots[b_wk].Be_flg;
        pEsp->Wk_no = b_wk;
        pAddr2 = pAddr;
        cnt = nmvgp;
        do {
            cnt--;
            pAddr2 += (s16)byteswap16(*pAddr2) * 12 + 2;
        } while (cnt != 0);
        pAddr2 += 2;
        pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
        nmvgp--;
        effect_load_record(pEsp);
        *(s32 *)&pEsp->Cdir_x = ((s32 *)dsv)[0];
        pEsp->Cdir_z = dsv->z;
    }
    return b_wk;
}

/* Esp_call3D2 without the second vector; its walk reads the record counts unswapped. */
s32 Esp_call2(u32 bit, u32 dir_y_id2, MATRIX *pmat, SVECTOR *svec) {
    u32 id = bit >> 24;
    s16 *pAddr = (s16 *)pEspmv[id];
    u32 tp = (u8)(bit >> 16);
    s16 *pU16;
    s16 *pAddr2;
    u32 nmvgp;
    u32 nseq;
    u32 wk;
    u32 cont;
    u32 b_wk;
    ESP_WORK *pEsp;

    pAddr += (s16)byteswap16(pAddr[tp & 7]) * 2;
    wk = 96;
    nmvgp = (s16)byteswap16(*pAddr);
    pAddr += 2;
    pU16 = (s16 *)pEspdt[id];
    nseq = (s16)byteswap16(*pU16) * 4 + 4;
    while (wk != 0) {
        wk--;
        if (gEffectSlots[wk].Be_flg == 0) {
            pEsp = &gEffectSlots[wk];
            goto found;
        }
    }
    return -1;
found:
    pEsp->Be_flg = ESP_BE_START;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    *(s32 *)&pEsp->Id = byteswap32(id + ((dir_y_id2 << 8) & 0xFFFF) + (tp << 16));
    b_wk = wk;
    *(s16 *)&pEsp->Anm_time = byteswap16(((u8 *)pU16)[10]);
    pEsp->DirY = dir_y_id2 >> 16;
    *(s32 *)&pEsp->Mov_x = 0;
    *(s32 *)&pEsp->Mov_z = byteswap32(byteswap16(pU16[3]) << 16);
    if (svec != NULL) {
        *(s32 *)&pEsp->Hot_x = ((s32 *)svec)[0];
        *(s32 *)&pEsp->Hot_z = ((s32 *)svec)[1];
    } else {
        *(s32 *)&pEsp->Hot_x = 0;
        *(s32 *)&pEsp->Hot_z = 0;
    }
    pEsp->Clut = pU16[2] + (tp >> 3) * 64;
    *(s32 *)&pEsp->Old_z = 0x100;
    *(s32 *)&pEsp->Pos[0] = 0;
    pEsp->Pos[2] = 0;
    pEsp->Mag = bit;
    *(s32 *)&pEsp->Old_x = 0;
    *(s32 *)&pEsp->Cdir_x = 0;
    *(s32 *)&pEsp->Cdir_z = 0;
    *(MATRIX *)pEsp->m = *pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
    pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
    pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 2);
    nmvgp--;
    effect_load_record(pEsp);
    while (nmvgp != 0) {
        while (wk != 0) {
            wk--;
            if (gEffectSlots[wk].Be_flg == 0) {
                pEsp = &gEffectSlots[wk];
                goto found2;
            }
        }
        return -2;
found2:
        pEsp->Be_flg = ESP_BE_START;
        pEsp->Padd0 = 0;
        *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&gEffectSlots[b_wk].Be_flg;
        pEsp->Wk_no = b_wk;
        pAddr2 = pAddr;
        cont = nmvgp;
        do {
            cont--;
            pAddr2 += (u16)*pAddr2 * 12 + 2;
        } while (cont != 0);
        pAddr2 += 2;
        pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
        nmvgp--;
        effect_load_record(pEsp);
    }
    return b_wk;
}

/* Esp_call without the first checks: entries marked ESP_BE_NEW. */
s32 Esp_call3(u32 bit, s16 dir_y, MATRIX *pmat, SVECTOR *svec) {
    u32 id = bit >> 24;
    s16 *pAddr = (s16 *)pEspmv[id];
    u32 tp = (u8)(bit >> 16);
    s16 *pU16;
    s16 *pAddr2;
    u32 nmvgp;
    u32 nseq;
    u32 wk;
    u32 cont;
    u32 b_wk;
    ESP_WORK *pEsp;

    pAddr += (s16)byteswap16(pAddr[tp & 7]) * 2;
    wk = 96;
    nmvgp = (s16)byteswap16(*pAddr);
    pAddr += 2;
    pU16 = (s16 *)pEspdt[id];
    nseq = (s16)byteswap16(*pU16) * 4 + 4;
    while (wk != 0) {
        wk--;
        if (gEffectSlots[wk].Be_flg == 0) {
            pEsp = &gEffectSlots[wk];
            goto found;
        }
    }
    return -1;
found:
    pEsp->Be_flg = ESP_BE_NEW;
    pEsp->Wk_no = 0;
    pEsp->Padd0 = 0;
    *(s32 *)&pEsp->Id = byteswap32((tp << 16) | id);
    b_wk = wk;
    *(s16 *)&pEsp->Anm_time = byteswap16(((u8 *)pU16)[10]);
    pEsp->DirY = dir_y;
    *(s32 *)&pEsp->Mov_x = 0;
    *(s32 *)&pEsp->Mov_z = byteswap32(byteswap16(pU16[3]) << 16);
    if (svec != NULL) {
        *(s32 *)&pEsp->Hot_x = ((s32 *)svec)[0];
        *(s32 *)&pEsp->Hot_z = ((s32 *)svec)[1];
    } else {
        *(s32 *)&pEsp->Hot_x = 0;
        *(s32 *)&pEsp->Hot_z = 0;
    }
    pEsp->Clut = pU16[2] + (tp >> 3) * 64;
    *(s32 *)&pEsp->Old_z = 0x100;
    *(s32 *)&pEsp->Pos[0] = 0;
    pEsp->Pos[2] = 0;
    pEsp->Mag = bit;
    *(s32 *)&pEsp->Old_x = 0;
    *(s32 *)&pEsp->Cdir_x = 0;
    *(s32 *)&pEsp->Cdir_z = 0;
    *(MATRIX *)pEsp->m = *(MATRIX *)pmat;
    pEsp->pMat = pmat;
    pEsp->pAnmseq = (SSEQUENCE *)(pU16 + 4);
    pEsp->pSprg = (SPRITEGp *)(pU16 + nseq);
    pEsp->pMoveseq = (MSEQUENCE *)(pAddr + 2);
    nmvgp--;
    effect_load_record(pEsp);
    while (nmvgp != 0) {
        while (wk != 0) {
            wk--;
            if (gEffectSlots[wk].Be_flg == 0) {
                pEsp = &gEffectSlots[wk];
                goto found2;
            }
        }
        return -2;
found2:
        pEsp->Be_flg = ESP_BE_NEW;
        pEsp->Padd0 = 0;
        *(ESPECT_BASE *)&pEsp->Be_flg = *(ESPECT_BASE *)&gEffectSlots[b_wk].Be_flg;
        pEsp->Wk_no = b_wk;
        pAddr2 = pAddr;
        cont = nmvgp;
        do {
            cont--;
            pAddr2 += (s16)byteswap16(*pAddr2) * 12 + 2;
        } while (cont != 0);
        pAddr2 += 2;
        pEsp->pMoveseq = (MSEQUENCE *)pAddr2;
        nmvgp--;
        effect_load_record(pEsp);
    }
    return b_wk;
}

u8 Esp_kill(u8 id, u8 tp, MATRIX *pmat) {
    u32 wk_no;

    if (pmat != 0) {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp &&
                gEffectSlots[wk_no].pMat == pmat) {
                gEffectSlots[wk_no].Be_flg = gEffectSlots[wk_no].Routine0 = gEffectSlots[wk_no].Routine1 = 0;
            }
        }
    } else {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp) {
                gEffectSlots[wk_no].Be_flg = gEffectSlots[wk_no].Routine0 = gEffectSlots[wk_no].Routine1 = 0;
            }
        }
    }
    return 0;
}

/* Ends every effect whose Id2 is id2; returns 0. */
u8 Esp_kill2(u32 id2) {
    ESP_WORK *pEsp_end = &gEffectSlots[95];
    ESP_WORK *pEsp = gEffectSlots - 1;

    do {
        pEsp++;
        if (pEsp->Id2 == id2) {
            pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = 0;
        }
    } while (pEsp != pEsp_end);
    return 0;
}

/* Ends every effect but those of Id 0 and those of Id 5 with Type 2 or 3. */
void Esp_die(void) {
    u32 flg;
    ESP_WORK *pEsp_end = &gEffectSlots[95];
    ESP_WORK *pEsp = gEffectSlots - 1;

    do {
        pEsp++;
        flg = 1;
        if (pEsp->Id == 0) {
            flg = 0;
        } else if (pEsp->Id == 5) {
            if (pEsp->Type == 2) {
                flg = 0;
            }
            if (pEsp->Type == 3) {
                flg = 0;
            }
        }
        if (flg) {
            pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = 0;
        }
    } while (pEsp != pEsp_end);
}

/* Ends all 96 effects. */
void effect_kill_all(void) {
    ESP_WORK *pEsp_end = &gEffectSlots[95];
    ESP_WORK *pEsp = gEffectSlots - 1;

    do {
        pEsp++;
        pEsp->Be_flg = pEsp->Routine0 = pEsp->Routine1 = 0;
    } while (pEsp != pEsp_end);
}

u8 Esp_ctrl(u8 id, u8 tp, u16 rtn, MATRIX *pmat) {
    u32 wk_no;

    if (pmat != 0) {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp &&
                gEffectSlots[wk_no].pMat == pmat) {
                gEffectSlots[wk_no].Routine0 = rtn;
            }
        }
    } else {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp) {
                gEffectSlots[wk_no].Routine0 = rtn;
            }
        }
    }
    return 0;
}

u8 Esp_ctrl2(u16 wk_no, u16 rtn) {
    gEffectSlots[wk_no].Routine0 = rtn;
    return 0;
}

u8 Esp_ctrl3(u8 id, u8 tp, u16 magx, u16 sinx, MATRIX *pmat) {
    u32 wk_no;

    if (pmat != 0) {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp &&
                gEffectSlots[wk_no].pMat == pmat) {
                gEffectSlots[wk_no].Transx = magx;
                gEffectSlots[wk_no].Free2 = sinx;
            }
        }
    } else {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp) {
                gEffectSlots[wk_no].Transx = magx;
                gEffectSlots[wk_no].Free2 = sinx;
            }
        }
    }
    return 0;
}

u8 Esp_ctrl4(u8 id, u8 tp, u16 magy, u16 siny, MATRIX *pmat) {
    u32 wk_no;

    if (pmat != 0) {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp &&
                gEffectSlots[wk_no].pMat == pmat) {
                gEffectSlots[wk_no].Transy = magy;
                gEffectSlots[wk_no].Free3 = siny;
            }
        }
    } else {
        for (wk_no = 0; wk_no < 96; wk_no++) {
            if (gEffectSlots[wk_no].Id == id && gEffectSlots[wk_no].Type == tp) {
                gEffectSlots[wk_no].Transy = magy;
                gEffectSlots[wk_no].Free3 = siny;
            }
        }
    }
    return 0;
}

/* Each frame: runs every effect's Routine0 handler, first ending the ones whose first part (Wk_no) is gone; then
   starts the new ones (ESP_BE_NEW) and moves each a step (effect_step). Under STOP_EFFECTS
   only Ids 0x15, 0x16, 0x1A, 0x1C and 0x28 go on. */
void Esp_move(void) {
    ESP_WORK *pEsp_st = gEffectSlots;
    ESP_WORK *pEsp_ed = &gEffectSlots[0x60];

    if (G.Stop_flg & STOP_EFFECTS) {
        gCurEffect = pEsp_st;
        do {
            if (gCurEffect->Id == 0x1A || gCurEffect->Id == 0x1C || gCurEffect->Id == 0x28 || gCurEffect->Id == 0x15 ||
                gCurEffect->Id == 0x16) {
                if (gCurEffect->Be_flg & ESP_BE_ACTIVE) {
                    if (gCurEffect->Wk_no != 0 && gEffectSlots[gCurEffect->Wk_no].Be_flg == 0) {
                        gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
                    }
                    Esp_tblj[gCurEffect->Routine0]();
                }
            }
            gCurEffect++;
        } while (gCurEffect < pEsp_ed);
        gCurEffect = pEsp_st;
        do {
            if (gCurEffect->Id == 0x1A || gCurEffect->Id == 0x1C || gCurEffect->Id == 0x28 || gCurEffect->Id == 0x15 ||
                gCurEffect->Id == 0x16) {
                if (gCurEffect->Be_flg & ESP_BE_NEW) {
                    gCurEffect->Be_flg = ESP_BE_START;
                    Esp_tblj[gCurEffect->Routine0]();
                }
                if (gCurEffect->Be_flg & ESP_BE_ACTIVE) {
                    effect_step(0);
                }
            }
            gCurEffect++;
        } while (gCurEffect < pEsp_ed);
    } else {
        gCurEffect = pEsp_st;
        do {
            if (gCurEffect->Be_flg & ESP_BE_ACTIVE) {
                if (gCurEffect->Wk_no != 0 && gEffectSlots[gCurEffect->Wk_no].Be_flg == 0) {
                    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
                }
                Esp_tblj[gCurEffect->Routine0]();
            }
            gCurEffect++;
        } while (gCurEffect < pEsp_ed);
        gCurEffect = pEsp_st;
        do {
            if (gCurEffect->Be_flg & ESP_BE_NEW) {
                gCurEffect->Be_flg = ESP_BE_START;
                Esp_tblj[gCurEffect->Routine0]();
            }
            if (gCurEffect->Be_flg & ESP_BE_ACTIVE) {
                effect_step(0);
            }
            gCurEffect++;
        } while (gCurEffect < pEsp_ed);
    }
}

void effect_step(s32 run_state) {
    SSEQUENCE *pAnm;

    if (run_state != 0) {
        Esp_tblj[gCurEffect->Routine0]();
    }
    if (gCurEffect->Id == 4 && gCurEffect->Type == 0x1D) {
        effect_set_point_light(0xFF, 0xFF, 0xC8);
    }
    Esp_pos();
    Esp_tblj[gCurEffect->Routine1]();
    if (gCurEffect->Be_flg & ESP_BE_MOVE) {
        gCurEffect->Mov_x += gCurEffect->Speed_x;
        gCurEffect->Mov_y += gCurEffect->Speed_y;
        gCurEffect->Mov_z += gCurEffect->Speed_z;
        gCurEffect->Speed_x += gCurEffect->Add_x;
        gCurEffect->Speed_y += gCurEffect->Add_y;
        gCurEffect->Speed_z += gCurEffect->Add_z;
    }
    if (gCurEffect->Be_flg & ESP_BE_ANIM) {
        if (gCurEffect->Anm_time == 0) {
            gCurEffect->Anm_cnt += gCurEffect->Be_flg & ESP_BE_ANIM;
            pAnm = &gCurEffect->pAnmseq[gCurEffect->Anm_cnt];
            if (pAnm->Time == 0) {
                if (pAnm->pGp == 0) {
                    gCurEffect->Be_flg = gCurEffect->Routine0 = gCurEffect->Routine1 = 0;
                }
            } else if (pAnm->Time == 0xFF) {
                gCurEffect->Anm_cnt = pAnm->pGp;
                pAnm = gCurEffect->pAnmseq;
                pAnm += gCurEffect->Anm_cnt;
            }
            gCurEffect->Anm_time = pAnm->Time;
        }
        gCurEffect->Anm_time--;
    }
}

/* The effect's place, Pos (the last one kept in Old_x to Old_z): its motion Mov turned by DirY, plus its offset Hot
   in the matrix; with ESP_BE_LOCAL_MOVE both are in the matrix's frame. ESP_BE_FOLLOW takes the matrix anew from pMat
   each time. */
void Esp_pos(void) {
    MATRIX m;
    SVECTOR v;
    Vec3i out;

    if (gCurEffect->Be_flg & ESP_BE_FOLLOW) {
        /* the fields are flat here (m[3][3], a pad, t[3]); the copy is through a matrix cast */
        *(MATRIX *) gCurEffect->m = *(MATRIX *) gCurEffect->pMat;
    }
    m = gIdentityMatrix;
    /* x and y copied as one word */
    *(s32 *) &gCurEffect->Old_x = *(s32 *) gCurEffect->Pos;
    gCurEffect->Old_z = gCurEffect->Pos[2];
    if (gCurEffect->Be_flg & ESP_BE_LOCAL_MOVE) {
        ApplyMatrix(&m, (SVECTOR *) &gCurEffect->Mov_x, &out);
        v.x = out.x + gCurEffect->Hot_x;
        v.y = out.y + gCurEffect->Hot_y;
        v.z = out.z + gCurEffect->Hot_z;
        ApplyMatrix((MATRIX *) gCurEffect->m, &v, &out);
        gCurEffect->Pos[0] = gCurEffect->t[0] + out.x;
        gCurEffect->Pos[1] = gCurEffect->t[1] + out.y;
        gCurEffect->Pos[2] = gCurEffect->t[2] + out.z;
    } else {
        RotMatrixY(gCurEffect->DirY, &m);
        ApplyMatrix(&m, (SVECTOR *) &gCurEffect->Mov_x, &out);
        gCurEffect->Pos[0] = out.x;
        gCurEffect->Pos[1] = out.y;
        gCurEffect->Pos[2] = out.z;
        ApplyMatrix((MATRIX *) gCurEffect->m, (SVECTOR *) &gCurEffect->Hot_x, &out);
        gCurEffect->Pos[0] += gCurEffect->t[0] + out.x;
        gCurEffect->Pos[1] += gCurEffect->t[1] + out.y;
        gCurEffect->Pos[2] += gCurEffect->t[2] + out.z;
    }
}

void copy_colors_swap_channels(u16 *dst, u16 *src, s32 n) {
    u16 c;

    if (G.blood_color == gTitleBloodColors[0]) {
        for (; n != 0; n--) {
            c = *--src;
            *--dst = (c >> 10) | ((c << 10) & ~0x7FF) | (c & 0x7C1);
        }
    } else if (G.blood_color == gTitleBloodColors[1]) {
        for (; n != 0; n--) {
            c = *--src;
            *--dst = (c >> 5) | ((c << 5) & 0x7C0) | (c & 0x3F);
        }
    } else {
        for (; n != 0; n--) {
            src--;
            dst--;
            *dst = *src;
        }
    }
}

/* copies size bytes of halfwords from src to dst, last first; kinds 0, 8, 9, 0x1F and 0x26 go
   through copy_colors_swap_channels instead (from the ends) */
void effect_copy_texels(u16 *dst, u16 *src, u32 size, s32 pic_size, s32 kind) {
    size >>= 1;
    dst += size;
    src += size;
    if (kind == 0 || kind == 8 || kind == 9 || kind == 0x1F || kind == 0x26) {
        copy_colors_swap_channels(dst, src, size);
        return;
    }
    for (; size != 0; size--) {
        src--;
        dst--;
        *dst = *src;
    }
}
