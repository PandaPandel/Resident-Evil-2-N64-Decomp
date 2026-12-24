#include "common.h"
#include "musyx.h"

typedef struct GROUP_DATA {
    /* 0x00 */ s32 nextOff;
    /* 0x04 */ u16 id;
    /* 0x06 */ u16 type;
    /* 0x08 */ s32 macroOff;
    /* 0x0C */ s32 sampleOff;
    /* 0x10 */ s32 curveOff;
    /* 0x14 */ s32 keymapOff;
    /* 0x18 */ s32 layerOff;
    /* 0x1C */ s32 bank_off;
    /* 0x20 */ s32 drum_bank_off;
    /* 0x24 */ s32 chan_setup_off;
} GROUP_DATA;

static s16 gSndGroupStackCount;
static GROUP_DATA *gs[128];
static STREAM_INFO streamInfo[32];

/* The node with this id on the chain that starts first bytes into chunk, or NULL. */
static inline MEM_DATA *GetPoolAddr(POOL_DATA *pool, s32 first, u16 id) {
    MEM_DATA *m = (MEM_DATA *)((u8 *)pool + first);

    while (m->nextOff != -1) {
        if (m->id == id) {
            return m;
        }
        m = (MEM_DATA *)((u8 *)m + m->nextOff);
    }
    return NULL;
}

/* Each puts what a list of ids (0xFFFF ends it) names into the sound data's tables. */
static inline void insert_macros(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->macroOff, *ref);
        if (n != NULL) {
            dataInsertMacro(*ref, n->body);
        }
        ref++;
    }
}

static inline void insert_samples(u16 *ref, s32 samples, SDIR_DATA *sdir) {
    if (dataInsertSDir(sdir, hwTransAddr(samples))) {
        while (*ref != 0xFFFF) {
            dataAddSampleReference(*ref++, sdir);
        }
    }
}

static inline void insert_curves(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->curveOff, *ref);
        if (n != NULL) {
            dataInsertCurve(*ref, n->body);
        }
        ref++;
    }
}

static inline void insert_keymaps(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->keymapOff, *ref);
        if (n != NULL) {
            dataInsertKeymap(*ref, n->body);
        }
        ref++;
    }
}

static inline void insert_layers(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->layerOff, *ref);
        if (n != NULL) {
            dataInsertLayer(*ref, n->layers, n->layer_count);
        }
        ref++;
    }
}

/* Finds the sound set gid on the chain from prj_data and pushes it on the stack gs. Its macros, curves,
   keymaps and layers go into the sound data's tables, each id's data from pool's chains; its samples go in
   from sdir, and its effects when type is 1. Returns 1, or 0 when the sound side is down, the stack full or
   the set not there. */
static inline void insert_fx(u16 gid, u16 *fd) {
    dataInsertFX(gid, (FX_TAB *)(fd + 2), *fd);
}

s32 sndPushGroup(prj_data, gid, samples, sdir, pool)
    GROUP_DATA *prj_data;
    u16 gid;
    s32 samples;
    SDIR_DATA *sdir;
    POOL_DATA *pool;
{
    GROUP_DATA *g;

    if (sndActive != 0 && gSndGroupStackCount < 0x80) {
        g = prj_data;
        while (g->nextOff != -1) {
            if (g->id == gid) {
                gs[gSndGroupStackCount] = g;
                insert_macros((u16 *)((u8 *)g + (g->macroOff + 8)), pool);
                insert_samples((u16 *)((u8 *)g + (g->sampleOff + 8)), samples, sdir);
                insert_curves((u16 *)((u8 *)g + (g->curveOff + 8)), pool);
                insert_keymaps((u16 *)((u8 *)g + (g->keymapOff + 8)), pool);
                insert_layers((u16 *)((u8 *)g + (g->layerOff + 8)), pool);
                if (g->type == 1) {
                    insert_fx(gid, (u16 *)((u8 *)g + (g->bank_off + 8)));
                }
                gSndGroupStackCount++;
                return 1;
            }
            g = (GROUP_DATA *)((u8 *)g + g->nextOff);
        }
    }
    return 0;
}

/* Each takes a list's data out again, the samples last to first. */
static inline void remove_macros(u16 *ref) {
    while (*ref != 0xFFFF) {
        dataRemoveMacro(*ref++);
    }
}

static inline void remove_samples(u16 *first) {
    u16 *ref;

    for (ref = first; *ref != 0xFFFF; ref++) {
    }
    for (ref--; ref >= first; ref--) {
        dataRemoveSampleReference(*ref);
    }
}

static inline void remove_curves(u16 *ref) {
    while (*ref != 0xFFFF) {
        dataRemoveCurve(*ref++);
    }
}

static inline void remove_keymaps(u16 *ref) {
    while (*ref != 0xFFFF) {
        dataRemoveKeymap(*ref++);
    }
}

static inline void remove_layers(u16 *ref) {
    while (*ref != 0xFFFF) {
        dataRemoveLayer(*ref++);
    }
}

/* Pops the newest set off gs's stack and takes its macros, samples (last to first), curves, keymaps and
   layers out of the sound data's tables, and its effects when type is 1; returns 1 (0 when the sound side
   is down or the stack empty). */
s32 sndPopGroup(void) {
    GROUP_DATA *g;

    if (sndActive != 0 && gSndGroupStackCount != 0) {
        g = gs[--gSndGroupStackCount];
        remove_macros((u16 *)((u8 *)g + (g->macroOff + 8)));
        remove_samples((u16 *)((u8 *)g + (g->sampleOff + 8)));
        remove_curves((u16 *)((u8 *)g + (g->curveOff + 8)));
        remove_keymaps((u16 *)((u8 *)g + (g->keymapOff + 8)));
        remove_layers((u16 *)((u8 *)g + (g->layerOff + 8)));
        if (g->type == 1) {
            dataRemoveFX(g->id);
        }
        return 1;
    }
    return 0;
}

s32 snd_unused_stub1(void) {
    return 0;
}

/* Starts song sid of the sound set sgid (one of type 0), with the channel setup the set holds for it;
   returns the sequence's handle, or -1. */
s32 sndSeqPlay(s32 sgid, s32 sid, ARR *arrfile, SND_PLAYPARA *para) {
    GROUP_DATA *g;
    u16 *midiSetup;
    u16 c;
    void *norm;
    void *drum;
    s32 i;
    s32 seqId;

    if (sndActive != 0) {
        for (i = 0; i < gSndGroupStackCount; i++) {
            g = gs[i];
            if (g->id == (sgid & 0xFFFF)) {
                if (g->type != 0) {
                    return -1;
                }
                midiSetup = (u16 *)((u8 *)g + (g->chan_setup_off + 8));
                norm = (u8 *)g + (g->bank_off + 8);
                drum = (u8 *)g + (g->drum_bank_off + 8);
                for (c = *midiSetup; c != 0xFFFF; c = *midiSetup) {
                    if (c == (sid & 0xFFFF)) {
                        hwDisableIrq();
                        seqId = seqStartPlay(norm, drum, (MIDISETUP *)midiSetup, arrfile, para);
                        hwEnableIrq();
                        return seqId;
                    }
                    midiSetup += 0x42;
                }
                break;
            }
        }
    }
    return -1;
}

void dataInitStack(void) {
    gSndGroupStackCount = 0;
}

/* sndSeqPlay, leaving the interrupts alone when irq_call is set. */
s32 seqPlaySong(s32 sgid, s32 sid, ARR *arrfile, SND_PLAYPARA *para, u8 irq_call) {
    s32 i;
    s32 seqId;
    u16 *midiSetup;
    GROUP_DATA *g;
    void *norm;
    void *drum;

    if (sndActive != 0) {
        for (i = 0; i < gSndGroupStackCount; i++) {
            g = gs[i];
            if (g->id == (u16)sgid) {
                if (g->type != 0) {
                    return -1;
                }
                midiSetup = (u16 *)((u8 *)g + (g->chan_setup_off + 8));
                norm = (u8 *)g + (g->bank_off + 8);
                drum = (u8 *)g + (g->drum_bank_off + 8);
                while (*midiSetup != 0xFFFF) {
                    if (*midiSetup == (u16)sid) {
                        if (irq_call) {
                            seqId = seqStartPlay(norm, drum, (MIDISETUP *)midiSetup, arrfile, para);
                        } else {
                            hwDisableIrq();
                            seqId = seqStartPlay(norm, drum, (MIDISETUP *)midiSetup, arrfile, para);
                            hwEnableIrq();
                        }
                        return seqId;
                    }
                    midiSetup = (u16 *)((u8 *)midiSetup + 0x84);
                }
                return -1;
            }
        }
    }
    return -1;
}

void InsertCurves(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->curveOff, *ref);
        if (n != NULL) {
            dataInsertCurve(*ref, n->body);
        }
        ref++;
    }
}

void InsertKeymaps(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->keymapOff, *ref);
        if (n != NULL) {
            dataInsertKeymap(*ref, n->body);
        }
        ref++;
    }
}

void InsertLayers(u16 *ref, POOL_DATA *pool) {
    MEM_DATA *n;

    while (*ref != 0xFFFF) {
        n = GetPoolAddr(pool, pool->layerOff, *ref);
        if (n != NULL) {
            dataInsertLayer(*ref, n->layers, n->layer_count);
        }
        ref++;
    }
}

void InsertSamples(u16 *ref, s32 samples, s32 sdir) {
    if (dataInsertSDir((SDIR_DATA *)sdir, hwTransAddr(samples))) {
        while (*ref != 0xFFFF) {
            dataAddSampleReference(*ref++, (SDIR_DATA *)sdir);
        }
    }
}

void InsertFXTab(s32 gid, u16 *fd) {
    dataInsertFX(gid, (FX_TAB *)(fd + 2), *fd);
}

void RemoveFXTab(s32 gid) {
    dataRemoveFX(gid);
}

/* Each frame: hands every stream's callback the part of its ring played since the last call, in two pieces
   when the position has wrapped round, and flushes what the callback filled. */
void streamHandle(void) {
    STREAM_INFO *si;
    s32 i;
    u32 cpos;
    u32 pos;

    for (i = 0; i < gSndVoiceCount; i++) {
        si = &streamInfo[i];
        if (si->state == 1) {
            cpos = hwGetPos(i);
            pos = si->last;
            if (pos != cpos) {
                if (pos < cpos) {
                    if (si->updateFunction(si->buffer + pos, cpos - pos, NULL, 0, si->user)) {
                        hwFlushStream(si->buffer + si->last, cpos - si->last);
                    }
                } else if (si->updateFunction(si->buffer + pos, si->size - pos, si->buffer, cpos, si->user)) {
                    hwFlushStream(si->buffer + si->last, si->size - si->last);
                    hwFlushStream(si->buffer, cpos);
                }
            }
            si->last = cpos;
        }
    }
}

/* Blocks a voice for the ring of size samples at buffer and starts it, looping; returns the voice, or -1.
   K&R: its callers pass the u8s unmasked and it masks them at each use. */
s32 sndStreamAlloc(prio, buffer, size, frq, vol, pan, span, fxvol, updateFunction, user)
    u8 prio;
    u16 *buffer;
    s32 size;
    u32 frq;
    u8 vol;
    u8 pan;
    u8 span;
    u8 fxvol;
    u8 (*updateFunction)(u16 *, s32, u16 *, s32, s32);
    s32 user;
{
    SAMPLE_INFO newsmp;
    u32 rate;
    s32 id;

    if (sndActive != 0) {
        hwDisableIrq();
        id = voiceBlock(prio);
        if (id != -1) {
            streamInfo[id].buffer = buffer;
            streamInfo[id].size = size;
            streamInfo[id].updateFunction = updateFunction;
            streamInfo[id].last = 0;
            streamInfo[id].state = 1;
            streamInfo[id].user = user;
            newsmp.info = frq | 0x400000;
            newsmp.addr = (s32)buffer;
            newsmp.offset = 0;
            newsmp.length = size;
            newsmp.loop = 0;
            newsmp.loopLength = size;
            newsmp.compType = 0;
            hwInitSamplePlayback(id, &newsmp, 1);
            rate = (f32)frq / gSndSynthRate * 4096.0f;
            hwSetPitch(id, rate & 0xFFFF);
            hwSetVolume(id, vol << 16, pan << 16, span << 16, fxvol << 16);
            hwStart(id);
        }
        hwEnableIrq();
        return id;
    }
    return -1;
}

s32 sndStreamAllocLength(s32 num) {
    return (num + 4) * 2;
}

void sndStreamFree(s32 stid) {
    if (sndActive != 0) {
        hwDisableIrq();
        if (streamInfo[stid].state == 1) {
            streamInfo[stid].state = 0;
            voiceUnblock(stid);
        }
        hwEnableIrq();
    }
}

void sndStreamMixParameter(s32 stid, u8 vol, u8 pan, u8 span, u8 fxvol) {
    if (sndActive != 0 && stid != -1) {
        hwDisableIrq();
        hwSetVolume(stid, vol << 16, pan << 16, span << 16, fxvol << 16);
        hwEnableIrq();
    }
}

void streamInit(void) {
    s32 i;

    for (i = 0; i < gSndVoiceCount; i++) {
        streamInfo[i].state = 0;
    }
}

void streamCorrectLoops(void) {
    s32 i;

    for (i = 0; i < gSndVoiceCount; i++) {
        if (streamInfo[i].state == 1) {
            snd_hw_write_guard_samples(streamInfo[i].buffer, streamInfo[i].size);
        }
    }
}
