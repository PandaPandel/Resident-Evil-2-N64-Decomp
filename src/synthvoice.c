#include "common.h"
#include "musyx.h"

typedef struct SYNTH_VOICELIST {
    /* 0x0 */ u8 prev; /* previous, or 0xFF */
    /* 0x1 */ u8 next; /* next, or 0xFF */
    /* 0x2 */ u16 user; /* in a list, the free one too */
} SYNTH_VOICELIST;

typedef struct SYNTH_ROOTLIST {
    /* 0x0 */ u16 next;
    /* 0x2 */ u16 prev;
} SYNTH_ROOTLIST;

static s32 vidCurrentId;
static VID_LIST vidList[32];
static VID_LIST *vidRoot;
static VID_LIST *vidFree;
SYNTH_ROOTLIST voicePrioSortRootList[256];
static u8 voiceMusicRunning;
static u8 voiceListInsert;
static u16 voicePrioSortRootListRoot;
static u8 voiceFxRunning;
static SYNTH_VOICELIST voicePrioSortVoices[32];
static SYNTH_VOICELIST voiceList[32];
static u8 voicePrioSortVoicesRoot[256];
static u8 voiceListRoot;

/* The node with this key in the sorted vidRoot list, or NULL. */
static inline VID_LIST *get_vidlist(u32 vid) {
    VID_LIST *vl;

    for (vl = vidRoot; vl != NULL; vl = vl->next) {
        if (vl->vid == vid) {
            return vl;
        }
        if (vid < vl->vid) {
            return NULL;
        }
    }
    return NULL;
}

/* The internal id (root) of the voice with this handle, or -1; vidGetInternalId is just this. */
static inline s32 snd_voice_handle_to_id(s32 handle) {
    VID_LIST *found;

    if (handle != -1) {
        found = get_vidlist(handle);
        if (found != NULL) {
            return found->root;
        }
    }
    return -1;
}

/* Unlinks a record from its handle chain; the chain's last record also gives its vidRoot node
   back to the free list vidFree. */
void vidRemoveVoiceReferences(SYNTH_VOICE *svoice) {
    s32 prev;
    s32 next;

    voiceResetLastStarted(svoice);
    if (svoice->id == -1) {
        return;
    }
    prev = svoice->parent;
    if (prev != -1) {
        synthVoice[(u8)prev].child = svoice->child;
        next = svoice->child;
        if (next != -1) {
            synthVoice[(u8)next].parent = svoice->parent;
        }
    } else if (svoice->child != -1) {
        svoice->vidList->root = svoice->child;
        synthVoice[(u8)svoice->child].parent = prev;
        synthVoice[(u8)svoice->child].vidList = svoice->vidList;
    } else {
        if (svoice->vidList->prev != NULL) {
            svoice->vidList->prev->next = svoice->vidList->next;
        } else {
            vidRoot = svoice->vidList->next;
        }
        if (svoice->vidList->next != NULL) {
            svoice->vidList->next->prev = svoice->vidList->prev;
        }
        svoice->vidList->next = vidFree;
        if (vidFree != NULL) {
            vidFree->prev = svoice->vidList;
        }
        svoice->vidList->prev = NULL;
        vidFree = svoice->vidList;
    }
}

/* The next key from the vidCurrentId counter, skipping -1. */
static inline u32 get_newvid(void) {
    u32 vid;

    do {
        vid = vidCurrentId++;
    } while (vid == -1);
    return vid;
}

/* Takes a free node from vidFree, gives it a key not in use and links it into the sorted
   vidRoot list; returns the key, or -1 when no node is free. */
s32 vidMakeNew(SYNTH_VOICE *svoice) {
    u32 vid;
    VID_LIST *nvl;
    VID_LIST *lvl;
    VID_LIST *vl;

    vid = get_newvid();
    lvl = NULL;
    for (nvl = vidRoot; nvl != NULL; nvl = nvl->next) {
        if (vid < nvl->vid) {
            break;
        }
        if (nvl->vid == vid) {
            vid = get_newvid();
        }
        lvl = nvl;
    }
    vl = vidFree;
    if (vl == NULL) {
        return -1;
    }
    vidFree = vl->next;
    if (vidFree != NULL) {
        vidFree->prev = NULL;
    }
    if (lvl == NULL) {
        vidRoot = vl;
    } else {
        lvl->next = vl;
    }
    vl->prev = lvl;
    vl->next = nvl;
    if (nvl != NULL) {
        nvl->prev = vl;
    }
    vl->vid = vid;
    vl->root = svoice->id;
    svoice->vidList = vl;
    return vid;
}

void voiceRemovePriority(SYNTH_VOICE *svoice) {
    SYNTH_VOICELIST *vps;
    SYNTH_ROOTLIST *rps;

    vps = &voicePrioSortVoices[(u8)svoice->id];
    if (vps->user == 1) {
        if (vps->prev != 0xFF) {
            voicePrioSortVoices[vps->prev].next = vps->next;
        } else {
            voicePrioSortVoicesRoot[svoice->prio] = vps->next;
        }
        if (vps->next != 0xFF) {
            voicePrioSortVoices[vps->next].prev = vps->prev;
        } else if (vps->prev == 0xFF) {
            rps = &voicePrioSortRootList[svoice->prio];
            if (rps->prev != 0xFFFF) {
                voicePrioSortRootList[rps->prev].next = rps->next;
            } else {
                voicePrioSortRootListRoot = rps->next;
            }
            if (rps->next != 0xFFFF) {
                voicePrioSortRootList[rps->next].prev = rps->prev;
            }
        }
        vps->user = 0;
    }
}

/* MusyX's voiceSetPriority: moves the voice to the head of its priority's list, linking that
   priority into the sorted list of priorities when the list was empty. */
void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio) {
    u16 i;
    u16 li;
    SYNTH_VOICELIST *vps;
    u32 v;

    v = (u8)svoice->id;
    vps = &voicePrioSortVoices[v];
    if (vps->user == 1) {
        if (svoice->prio == prio) {
            return;
        }
        voiceRemovePriority(svoice);
    }
    vps->prev = 0xFF;
    vps->user = 1;
    if ((vps->next = voicePrioSortVoicesRoot[prio]) != 0xFF) {
        voicePrioSortVoices[voicePrioSortVoicesRoot[prio]].prev = v;
    } else if (voicePrioSortRootListRoot != 0xFFFF) {
        if (prio >= voicePrioSortRootListRoot) {
            for (i = voicePrioSortRootListRoot; i != 0xFFFF; i = voicePrioSortRootList[i].next) {
                if (i > prio) {
                    break;
                }
                li = i;
            }
            voicePrioSortRootList[li].next = prio;
            voicePrioSortRootList[prio].prev = li;
            voicePrioSortRootList[prio].next = i;
            if (i != 0xFFFF) {
                voicePrioSortRootList[i].prev = prio;
            }
        } else {
            voicePrioSortRootList[prio].next = voicePrioSortRootListRoot;
            voicePrioSortRootList[prio].prev = 0xFFFF;
            voicePrioSortRootList[voicePrioSortRootListRoot].prev = prio;
            voicePrioSortRootListRoot = prio;
        }
    } else {
        voicePrioSortRootList[prio].next = 0xFFFF;
        voicePrioSortRootList[prio].prev = 0xFFFF;
        voicePrioSortRootListRoot = prio;
    }
    voicePrioSortVoicesRoot[prio] = v;
    svoice->prio = prio;
}

/* MusyX's voiceAllocate: picks the voice for a sound. With maxVoices of allocId's voices running it takes one of
   those, else a free voice, else any that may be taken (only of the sound's own kind, music or effect, when that
   kind is at its limit): lowest priority first, never above the sound's own, and the one with the smallest age.
   Returns -1 when there is none. */
s32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag) {
    s32 count;
    s32 voice;
    s32 i;
    u16 p;
    u8 type_alloc;
    u32 num;
    SYNTH_VOICE *sv;
    SYNTH_VOICELIST *sfv;

    if (synthIdleWaitActive == 0) {
        if (fxFlag) {
            u32 running = voiceFxRunning;
            u32 limit = gSndMaxFxVoices;

            type_alloc = 0;
            if (running >= limit) {
                type_alloc = limit < gSndVoiceCount;
            }
            num = limit;
        } else {
            u32 running = voiceMusicRunning;
            u32 limit = gSndMaxMusicVoices;

            type_alloc = 0;
            if (running >= limit) {
                type_alloc = limit < gSndVoiceCount;
            }
            num = limit;
        }
        count = 0;
        if (maxVoices < num) {
            voice = -1;
            for (p = voicePrioSortRootListRoot; p != 0xFFFF && priority >= p && voice == -1; p = voicePrioSortRootList[p].next) {
                for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                    sv = &synthVoice[i];
                    if (sv->block != 0 || sv->allocId != allocId) {
                        continue;
                    }
                    count++;
                    if (type_alloc && sv->fxFlag != fxFlag) {
                        continue;
                    }
                    if (sv->cFlags & VOICE_STARTING) {
                        continue;
                    }
                    if (voice != -1) {
                        if ((u32)sv->age < synthVoice[voice].age) {
                            voice = i;
                        }
                    } else {
                        voice = i;
                    }
                }
            }
            if (count >= maxVoices) {
                goto found;
            }
            for (; p != 0xFFFF; p = voicePrioSortRootList[p].next) {
                if (count >= maxVoices) {
                    goto found;
                }
                for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                    sv = &synthVoice[i];
                    if (sv->block == 0 && sv->allocId == allocId) {
                        count++;
                    }
                }
            }
            if (count >= maxVoices) {
                goto found;
            }
        }
        voice = -1;
        if (voiceListRoot != 0xFF && !type_alloc) {
            voice = voiceListRoot;
        } else {
            if (priority < voicePrioSortRootListRoot) {
                return -1;
            }
            p = voicePrioSortRootListRoot;
            for (; p != 0xFFFF && priority >= p && voice == -1; p = voicePrioSortRootList[p].next) {
                for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                    SYNTH_VOICE *cand = &synthVoice[i];

                    if (cand->block != 0) {
                        continue;
                    }
                    if (type_alloc && cand->fxFlag != fxFlag) {
                        continue;
                    }
                    if (cand->cFlags & VOICE_STARTING) {
                        continue;
                    }
                    if (voice != -1) {
                        if ((u32)synthVoice[voice].age > cand->age) {
                            voice = i;
                        }
                    } else {
                        voice = i;
                    }
                }
            }
            if (voice == -1) {
                return -1;
            }
        }
        if (priority < synthVoice[voice].prio) {
            return -1;
        }
found:
        if (voice != -1) {
            if (voiceList[voice].user == 1) {
                sfv = &voiceList[voice];
                i = sfv->prev;
                if (i != 0xFF) {
                    voiceList[i].next = sfv->next;
                } else {
                    voiceListRoot = sfv->next;
                }
                i = sfv->next;
                if (i != 0xFF) {
                    voiceList[i].prev = sfv->prev;
                }
                if (voice == voiceListInsert) {
                    voiceListInsert = sfv->prev;
                }
                sfv->user = 0;
            } else if (synthVoice[voice].fxFlag != 0) {
                voiceFxRunning--;
            } else {
                voiceMusicRunning--;
            }
            if (fxFlag) {
                voiceFxRunning++;
            } else {
                voiceMusicRunning++;
            }
            return voice;
        }
    }
    return -1;
}

/* Gives the voice back: links it in at the end of the free list (voiceListInsert) and clears its id. */
void voiceFree(SYNTH_VOICE *svoice) {
    s32 i;
    SYNTH_VOICELIST *sfv;

    voiceRemovePriority(svoice);
    i = (u8)svoice->id;
    svoice->addr = 0;
    svoice->prio = 0;
    sfv = &voiceList[i];
    if (sfv->user == 0) {
        sfv->user = 1;
        if (voiceListRoot != 0xFF) {
            sfv->next = 0xFF;
            sfv->prev = voiceListInsert;
            voiceList[voiceListInsert].next = i;
        } else {
            sfv->next = 0xFF;
            sfv->prev = 0xFF;
            voiceListRoot = i;
        }
        voiceListInsert = i;
        if (svoice->fxFlag != 0) {
            voiceFxRunning--;
        } else {
            voiceMusicRunning--;
        }
    }
    svoice->id = -1;
}

void synthInitAllocationAids(void) {
    u32 i;
    u32 j;
    SYNTH_VOICELIST *e;

    for (j = 0; j < gSndVoiceCount;) {
        e = &voiceList[j];
        e->prev = j - 1;
        e->next = j + 1;
        e->user = 1;
        j++;
    }
    voiceList[0].prev = 0xFF;
    voiceList[gSndVoiceCount - 1].next = 0xFF;
    voiceListRoot = 0;
    voiceListInsert = gSndVoiceCount - 1;
    for (i = 0; i < gSndVoiceCount; i++) {
        voicePrioSortVoices[i].user = 0;
    }
    for (i = 0; i < 0x100; i++) {
        voicePrioSortVoicesRoot[i] = 0xFF;
    }
    voicePrioSortRootListRoot = 0xFFFF;
    voiceFxRunning = 0;
    voiceMusicRunning = 0;
}

s32 voiceBlock(u8 prio) {
    s32 voice;

    voice = voiceAllocate(prio, 0xFF, 0xFFFF, 1);
    if (voice != -1) {
        synthVoice[voice].block = 1;
        synthVoice[voice].fxFlag = 1;
        vidRemoveVoiceReferences(&synthVoice[voice]);
        synthVoice[voice].id = voice | ~0xFF;
        if ((u8)hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].addr = 0;
        voiceSetPriority(&synthVoice[voice], prio);
    }
    return voice;
}

s32 voiceKillSound(s32 voiceid) {
    s32 ret = -1;
    s32 next_voiceid;
    u8 i;

    if (sndActive != 0) {
        for (voiceid = snd_voice_handle_to_id(voiceid); voiceid != -1; voiceid = next_voiceid) {
            i = voiceid;
            next_voiceid = synthVoice[i].child;
            if (synthVoice[i].id == voiceid) {
                if (synthVoice[i].addr != 0) {
                    vidRemoveVoiceReferences(&synthVoice[i]);
                    synthVoice[i].cFlags &= ~(VOICE_BREAK_FIRST | VOICE_STARTING);
                    synthVoice[i].age = 0;
                    voiceFree(&synthVoice[i]);
                }
                hwRelease(i);
                ret = 0;
            }
        }
    }
    return ret;
}

void synthKillAllVoices(u8 musiconly) {
    s32 i;

    for (i = 0; i < gSndVoiceCount; i++) {
        if (synthVoice[i].addr != 0) {
            if (musiconly && synthVoice[i].fxFlag != 0) {
                continue;
            }
            vidRemoveVoiceReferences(&synthVoice[i]);
            synthVoice[i].age = 0;
            synthVoice[i].cFlags &= ~(VOICE_BREAK_FIRST | VOICE_STARTING);
            voiceFree(&synthVoice[i]);
            synthVoice[i].addr = 0;
            synthVoice[i].cFlags &= ~(VOICE_BREAK_FIRST | VOICE_STARTING);
        }
        hwRelease(i);
    }
}

void vidInit(void) {
    VID_LIST *lvl;
    VID_LIST *p;
    s32 i;

    lvl = NULL;
    vidCurrentId = 0;
    vidRoot = 0;
    vidFree = vidList;
    for (i = 0, p = vidList; i < 32; i++, p++) {
        p->prev = lvl;
        if (lvl != NULL) {
            lvl->next = p;
        }
        lvl = p;
    }
    lvl->next = NULL;
}

s32 vidGetInternalId(s32 vid) {
    return snd_voice_handle_to_id(vid);
}

void voiceUnblock(s32 voice) {
    if (voice != -1) {
        if ((u8)hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].id = voice;
        voiceFree(&synthVoice[voice]);
        synthVoice[voice].block = 0;
    }
}
