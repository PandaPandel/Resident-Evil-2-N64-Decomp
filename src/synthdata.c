#include "common.h"
#include "musyx.h"

/* The block at + 0xC of a dataSmpSDirs record. */
static s32 gSndMacroFirst;
static u32 gSndMacroBucketIndex;
static SndDataKey gSndMacroKey;
static MAC_SUBTAB *gSndMacroFound;
static SDIR_DATA gSndSampleKey;
static SDIR_DATA *gSndSampleFound;
static SAMPLE_HEADER *gSndSampleParams;
static SndDataKey gSndTableKey;
static s32 *gSndTableFound;
static SndDataKey gSndKeymapKey;
static s32 *gSndKeymapFound;
static LAYER_TAB gSndLayerSetKey;
static LAYER_TAB *gSndLayerSetFound;
static FX_TAB gSndFxKey;
static s32 dataSmpSDirNum;
static SDIR_TAB dataSmpSDirs[8];
static s32 dataCurveNum;
static DATA_TAB dataCurveTab[2048];
static s32 dataKeymapNum;
static DATA_TAB dataKeymapTab[256];
static s32 dataLayerNum;
static LAYER_TAB dataLayerTab[256];
static s32 dataMacTotal;
static MAC_MAINTAB dataMacMainTab[0x200];
static MAC_SUBTAB dataMacSubTabmem[2048];
static s32 dataFXGroupNum;
static FX_GROUP dataFXGroups[128];

s32 dataInsertKeymap(u16 cid, void *keymapdata) {
    s32 i;
    s32 j;

    hwDisableIrq();
    for (i = 0; i < dataKeymapNum; i++) {
        if (dataKeymapTab[i].id >= cid) {
            break;
        }
    }
    if (i < dataKeymapNum) {
        if (dataKeymapTab[i].id != cid) {
            if (dataKeymapNum >= 0x800) {
                hwEnableIrq();
                return 0;
            }
            for (j = dataKeymapNum - 1; j >= i; j--) {
                dataKeymapTab[j + 1] = dataKeymapTab[j];
            }
            dataKeymapNum++;
        } else {
            dataKeymapTab[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else {
        if (dataKeymapNum >= 0x800) {
            hwEnableIrq();
            return 0;
        }
        dataKeymapNum++;
    }
    dataKeymapTab[i].id = cid;
    dataKeymapTab[i].data = (s32)keymapdata;
    dataKeymapTab[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

/* Drops a reference to dataKeymapTab's record id, removing it at zero; TRUE when removed. */
s32 dataRemoveKeymap(s32 sid) {
    s32 i;
    s32 j;

    hwDisableIrq();
    for (i = 0; i < dataKeymapNum; i++) {
        if (dataKeymapTab[i].id == (u16)sid) {
            break;
        }
    }
    if (i != dataKeymapNum && --dataKeymapTab[i].refCount == 0) {
        for (j = i + 1; j < dataKeymapNum; j++) {
            dataKeymapTab[j - 1] = dataKeymapTab[j];
        }
        dataKeymapNum--;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

s32 dataInsertLayer(u16 cid, void *layerdata, u16 size) {
    s32 i;
    s32 j;

    hwDisableIrq();
    for (i = 0; i < dataLayerNum; i++) {
        if (dataLayerTab[i].id >= cid) {
            break;
        }
    }
    if (i < dataLayerNum) {
        if (dataLayerTab[i].id != cid) {
            if (dataLayerNum >= 0x100) {
                hwEnableIrq();
                return 0;
            }
            for (j = dataLayerNum - 1; j >= i; j--) {
                dataLayerTab[j + 1] = dataLayerTab[j];
            }
            dataLayerNum++;
        } else {
            dataLayerTab[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else {
        if (dataLayerNum >= 0x100) {
            hwEnableIrq();
            return 0;
        }
        dataLayerNum++;
    }
    dataLayerTab[i].id = cid;
    dataLayerTab[i].data = (s32)layerdata;
    dataLayerTab[i].num = size;
    dataLayerTab[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

/* dataRemoveKeymap for the 12-byte dataLayerTab records. */
s32 dataRemoveLayer(s32 sid) {
    s32 i;
    s32 j;

    hwDisableIrq();
    for (i = 0; i < dataLayerNum; i++) {
        if (dataLayerTab[i].id == (u16)sid) {
            break;
        }
    }
    if (i != dataLayerNum && --dataLayerTab[i].refCount == 0) {
        for (j = i + 1; j < dataLayerNum; j++) {
            dataLayerTab[j - 1] = dataLayerTab[j];
        }
        dataLayerNum--;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

s32 dataInsertCurve(u16 cid, void *curvedata) {
    s32 i;
    s32 j;

    hwDisableIrq();
    for (i = 0; i < dataCurveNum; i++) {
        if (dataCurveTab[i].id >= cid) {
            break;
        }
    }
    if (i < dataCurveNum) {
        if (dataCurveTab[i].id != cid) {
            if (dataCurveNum >= 0x800) {
                hwEnableIrq();
                return 0;
            }
            for (j = dataCurveNum - 1; j >= i; j--) {
                dataCurveTab[j + 1] = dataCurveTab[j];
            }
            dataCurveNum++;
        } else {
            hwEnableIrq();
            dataCurveTab[i].refCount++;
            return 0;
        }
    } else {
        if (dataCurveNum >= 0x800) {
            hwEnableIrq();
            return 0;
        }
        dataCurveNum++;
    }
    dataCurveTab[i].id = cid;
    dataCurveTab[i].data = (s32)curvedata;
    dataCurveTab[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

/* dataRemoveKeymap for dataCurveTab. */
s32 dataRemoveCurve(s32 sid) {
    s32 i;
    s32 j;

    hwDisableIrq();
    for (i = 0; i < dataCurveNum; i++) {
        if (dataCurveTab[i].id == (u16)sid) {
            break;
        }
    }
    if (i != dataCurveNum && --dataCurveTab[i].refCount == 0) {
        for (j = i + 1; j < dataCurveNum; j++) {
            dataCurveTab[j - 1] = dataCurveTab[j];
        }
        dataCurveNum--;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

/* Registers table sdir (its samples based at smp_data) in dataSmpSDirs once; at most 8. */
u8 dataInsertSDir(SDIR_DATA *sdir, s32 smp_data) {
    s32 i;
    u16 n;
    u16 k;
    SDIR_DATA *s;

    for (i = 0; i < dataSmpSDirNum; i++) {
        if (dataSmpSDirs[i].data == sdir) {
            break;
        }
    }
    if (i != dataSmpSDirNum) {
        return 1;
    }
    if (i < 8) {
        n = 0;
        for (s = sdir; s->id != 0xFFFF; s++) {
            n++;
        }
        hwDisableIrq();
        dataSmpSDirs[dataSmpSDirNum].data = sdir;
        dataSmpSDirs[dataSmpSDirNum].numSmp = n;
        dataSmpSDirs[dataSmpSDirNum].base = smp_data;
        for (k = 0, s = sdir; k < n; k++, s++) {
            s->ref_cnt = 0;
        }
        dataSmpSDirNum++;
        hwEnableIrq();
        return 1;
    }
    return 0;
}

/* Drops a use of record sid in the first table of dataSmpSDirs that has it; a table left unused is unregistered. */
u8 dataRemoveSampleReference(s32 sid) {
    u32 i;
    s32 j;
    s32 k;
    SDIR_DATA *sdir;
    u8 found = 0;
    u8 any_ref;

    for (i = 0; i < dataSmpSDirNum; i++) {
        any_ref = 0;
        for (sdir = dataSmpSDirs[i].data; sdir->id != 0xFFFF; sdir++) {
            if (sdir->id == (u16)sid) {
                if (--sdir->ref_cnt == 0) {
                    hwRemoveSample(&sdir->header, sdir->offset);
                }
                found = 1;
            }
            if (sdir->ref_cnt != 0) {
                any_ref = 1;
            }
        }
        if (found) {
            if (!any_ref) {
                void *table = dataSmpSDirs[i].data;

                for (j = 0; j < dataSmpSDirNum; j++) {
                    if (dataSmpSDirs[j].data == table) {
                        break;
                    }
                }
                if (j != dataSmpSDirNum) {
                    hwDisableIrq();
                    for (k = j + 1; k < dataSmpSDirNum; k++) {
                        dataSmpSDirs[k - 1] = dataSmpSDirs[k];
                    }
                    dataSmpSDirNum--;
                    hwEnableIrq();
                    return 1;
                }
            }
            return 1;
        }
    }
    return 0;
}

/* Adds a reference to dataMacSubTabmem's record mid (bucket dataMacMainTab[mid >> 6], sorted by id); a new
   id opens a gap, raises every main's first index above it and takes macroaddr. 1 when added. */
s32 dataInsertMacro(u16 mid, void *macroaddr) {
    MAC_MAINTAB *b;
    u32 key;
    u32 main;
    MAC_MAINTAB *table;
    s32 base;
    s32 pos;
    s32 i;

    hwDisableIrq();
    key = mid;
    main = key >> 6;
    table = dataMacMainTab;
    b = table + main;
    if (b->num == 0) {
        pos = base = b->subTabIndex = dataMacTotal;
    } else {
        s32 head = b->num;
        u16 count = head;

        base = b->subTabIndex;
        i = 0;
        if (count != 0) {
            do {
                u16 id = dataMacSubTabmem[base + i].id;

                if (id >= key) {
                    break;
                }
                i++;
            } while (i < count);
            if (i < dataMacMainTab[main].num) {
                pos = base + i;
                if ((u16)dataMacSubTabmem[pos].id == key) {
                    dataMacSubTabmem[pos].refCount++;
                    hwEnableIrq();
                    return 0;
                }
                goto have_at;
            }
        }
        pos = base + i;
    have_at:;
    }
    if (dataMacTotal < 0x800) {
        for (i = 0; i < 0x200; i++) {
            if (base < dataMacMainTab[i].subTabIndex) {
                dataMacMainTab[i].subTabIndex++;
            }
        }
        for (i = dataMacTotal - 1; i >= pos; i--) {
            dataMacSubTabmem[i + 1] = dataMacSubTabmem[i];
        }
        dataMacSubTabmem[pos].refCount = 1;
        dataMacSubTabmem[pos].id = mid;
        dataMacSubTabmem[pos].data = macroaddr;
        dataMacMainTab[main].num++;
        dataMacTotal++;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

/* Drops a reference to dataMacSubTabmem's record (u16)mid (bucket dataMacMainTab[mid >> 6]); at zero removes
   it, shifts the later records down and lowers every main's first index above it. */
s32 dataRemoveMacro(s32 mid) {
    u32 key;
    u32 main;
    u32 head;
    MAC_MAINTAB *b;
    MAC_MAINTAB *table;
    u16 count;
    s32 total;
    s32 base;
    s32 i;
    s32 idx;

    hwDisableIrq();
    key = mid & 0xFFFF;
    main = key >> 6;
    table = dataMacMainTab;
    b = table + main;
    head = b->num;
    count = head;
    total = count;
    if (head != 0) {
        base = b->subTabIndex;
        i = 0;
        if (total != 0) {
            do {
                u16 id = dataMacSubTabmem[base + i].id;

                if (id == key) {
                    break;
                }
                i++;
            } while (i < count);
            idx = base + i;
            if (i < dataMacMainTab[main].num) {
                dataMacSubTabmem[idx].refCount--;
                if (dataMacSubTabmem[idx].refCount == 0) {
                    for (i = idx + 1; i < dataMacTotal; i++) {
                        dataMacSubTabmem[i - 1] = dataMacSubTabmem[i];
                    }
                    for (i = 0; i < 0x200; i++) {
                        if (base < dataMacMainTab[i].subTabIndex) {
                            dataMacMainTab[i].subTabIndex--;
                        }
                    }
                    dataMacMainTab[main].num--;
                    dataMacTotal--;
                }
            }
        }
    }
    hwEnableIrq();
    return 0;
}

/* dataGetLayer's sibling over dataMacSubTabmem (8-byte records), bucketed by dataMacMainTab[mid >> 6]
   {num, subTabIndex}. */
s32 dataGetMacro(mid)
    s16 mid;
{
    s32 bucket;
    u32 first;
    MAC_SUBTAB *p;

    bucket = (u16)mid >> 6;
    gSndMacroBucketIndex = bucket;
    if (dataMacMainTab[bucket].num != 0) {
        first = dataMacMainTab[bucket].subTabIndex;
        gSndMacroKey.id = mid;
        gSndMacroFirst = first;
        gSndMacroFound = p = sndBSearch(&gSndMacroKey, &dataMacSubTabmem[first], dataMacMainTab[bucket].num, 8,
                                              maccmp);
        if (p != NULL) {
            return p->data;
        }
    }
    return 0;
}

/* Looks sid up in each dataSmpSDirs table (0x1C-byte records, smpcmp) and copies the record's parameters
   into newsmp (length the low 24 bits, compType the top byte of its length word); 0 or -1. */
s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp) {
    SDIR_DATA *r;
    s32 i = 0;

    gSndSampleKey.id = sid;
    if (i < dataSmpSDirNum) {
        do {
            gSndSampleFound = r = sndBSearch(&gSndSampleKey, dataSmpSDirs[i].data, dataSmpSDirs[i].numSmp, 0x1C,
                                                  (s32 (*)(void *, void *))smpcmp);
            if (r != NULL) {
                SAMPLE_HEADER *b;

                newsmp->info = r->header.info;
                newsmp->addr = r->addr;
                newsmp->offset = 0;
                gSndSampleParams = b = &r->header;
                newsmp->loop = b->loopOffset;
                newsmp->length = b->length.w & 0xFFFFFF;
                newsmp->loopLength = b->loopLength;
                newsmp->compType = b->length.b[0];
                return 0;
            }
            i++;
        } while (i < dataSmpSDirNum);
    }
    return -1;
}

/* Adds table fx (fxNum records of 12 bytes, vGroup = 31 each) under key gid to dataFXGroups
   unless the key is there or 128 are; the inverse of dataRemoveFX. */

s32 dataInsertFX(u16 gid, FX_TAB *fx, u16 fxNum) {
    s32 i;

    for (i = 0; i < dataFXGroupNum; i++) {
        if (dataFXGroups[i].gid == gid) {
            break;
        }
    }
    if (i != dataFXGroupNum) {
        return 0;
    }
    if (i >= 0x80) {
        return 0;
    }
    hwDisableIrq();
    dataFXGroups[dataFXGroupNum].gid = gid;
    dataFXGroups[dataFXGroupNum].fxNum = fxNum;
    dataFXGroups[dataFXGroupNum].fxTab = fx;
    for (i = 0; i < fxNum; i++) {
        fx->vGroup = 31;
        fx++;
    }
    dataFXGroupNum++;
    hwEnableIrq();
    return 1;
}

/* Removes the table with key gid from dataFXGroups. */
s32 dataRemoveFX(u16 gid) {
    s32 i;
    s32 j;

    for (i = 0; i < dataFXGroupNum; i++) {
        if (dataFXGroups[i].gid == gid) {
            break;
        }
    }
    if (i == dataFXGroupNum) {
        return 0;
    }
    hwDisableIrq();
    for (j = i + 1; j < dataFXGroupNum; j++) {
        dataFXGroups[j - 1] = dataFXGroups[j];
    }
    dataFXGroupNum--;
    hwEnableIrq();
    return 1;
}

/* Finds sdir's dataSmpSDirs entry, then the record sid in it; its first use sets addr to offset plus the
   entry's base and hands it to hwSaveSample; returns 1. */

s32 dataAddSampleReference(u16 sid, SDIR_DATA *sdir) {
    u32 i;
    u32 id;
    void *header;

    for (i = 0; i < dataSmpSDirNum; i++) {
        if (dataSmpSDirs[i].data == sdir) {
            break;
        }
    }
    for (; (id = sdir->id) != 0xFFFF; sdir++) {
        if (id == sid) {
            if (sdir->ref_cnt == 0) {
                header = &sdir->header;
                sdir->addr = sdir->offset + dataSmpSDirs[i].base;
                hwSaveSample(&header, &sdir->addr, i, id);
            }
            sdir->ref_cnt++;
            break;
        }
    }
    return 1;
}

/* Removes sdir's entry from dataSmpSDirs. */
s32 dataRemoveSDir(void *sdir) {
    s32 i;
    s32 j;

    for (i = 0; i < dataSmpSDirNum; i++) {
        if (dataSmpSDirs[i].data == sdir) {
            break;
        }
    }
    if (i == dataSmpSDirNum) {
        return 0;
    }
    hwDisableIrq();
    for (j = i + 1; j < dataSmpSDirNum; j++) {
        dataSmpSDirs[j - 1] = dataSmpSDirs[j];
    }
    dataSmpSDirNum--;
    hwEnableIrq();
    return 1;
}

/* The record keyed cid in dataCurveTab, else 0. */
s32 dataGetCurve(cid)
    s16 cid;
{
    s32 *p;

    gSndTableKey.id = cid;
    gSndTableFound = p = sndBSearch(&gSndTableKey, dataCurveTab, dataCurveNum, 8, curvecmp);
    if (p != NULL) {
        return *p;
    }
    return 0;
}

s32 dataGetKeymap(cid)
    s16 cid;
{
    s32 *p;

    gSndKeymapKey.id = cid;
    gSndKeymapFound = p = sndBSearch(&gSndKeymapKey, dataKeymapTab, dataKeymapNum, 8, curvecmp);
    if (p != NULL) {
        return *p;
    }
    return 0;
}

s32 dataGetLayer(u16 cid, u16 *n) {
    LAYER_TAB *p;

    gSndLayerSetKey.id = cid;
    gSndLayerSetFound = p = sndBSearch(&gSndLayerSetKey, dataLayerTab, dataLayerNum, sizeof(LAYER_TAB),
                                          layercmp);
    if (p != NULL) {
        *n = p->num;
        return gSndLayerSetFound->data;
    }
    return 0;
}

/* The record keyed id in the first of the dataFXGroups tables that has one. */
FX_TAB *dataGetFX(u16 fid) {
    s32 i;
    FX_TAB *ret;

    gSndFxKey.id = fid;
    for (i = 0; i < dataFXGroupNum; i++) {
        ret = sndBSearch(&gSndFxKey, dataFXGroups[i].fxTab, dataFXGroups[i].fxNum, 12, fxcmp);
        if (ret != NULL) {
            return ret;
        }
    }
    return NULL;
}

void dataInit(void) {
    s32 i;

    dataSmpSDirNum = 0;
    dataCurveNum = 0;
    dataKeymapNum = 0;
    dataLayerNum = 0;
    dataFXGroupNum = 0;
    dataMacTotal = 0;
    for (i = 0; i < 0x200; i++) {
        dataMacMainTab[i].num = 0;
        dataMacMainTab[i].subTabIndex = 0;
    }
    hwInitSampleMem();
}

s32 maccmp(void *key, void *entry) {
    return ((DATA_TAB *)key)->id - ((DATA_TAB *)entry)->id;
}

s32 smpcmp(u16 *key, u16 *entry) {
    return *key - *entry;
}

s32 curvecmp(void *key, void *entry) {
    return ((DATA_TAB *)key)->id - ((DATA_TAB *)entry)->id;
}

s32 layercmp(void *key, void *entry) {
    return ((LAYER_TAB *)key)->id - ((LAYER_TAB *)entry)->id;
}

s32 fxcmp(void *key, void *entry) {
    return *(u16 *)key - *(u16 *)entry;
}
