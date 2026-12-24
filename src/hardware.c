#include "common.h"
#include "boot_api.h"
#include "musyx.h"
#include "snd.h"
#include "PR/ucode.h"
#include "rsp.h"

/* Up to two pieces of buffer, what snd_hw_get_sample_span fills. */
typedef struct SndSampleSpan {
    /* 0x0 */ u8 *buf;
    /* 0x4 */ u8 *buf2;
    /* 0x8 */ u16 len;
    /* 0xA */ u16 len2;
} SndSampleSpan;

/* One voice's step in a command: where its samples are, how it moves through them, its gains (16.16)
   and what each adds a sample. */
typedef struct SndMixStep {
    /* 0x00 */ s32 gain_left;
    /* 0x04 */ s32 gain_right;
    /* 0x08 */ s32 gain_surround;
    /* 0x0C */ s32 gain_reverb;
    /* 0x10 */ s32 left_delta;
    /* 0x14 */ s32 right_delta;
    /* 0x18 */ s32 surround_delta;
    /* 0x1C */ s32 reverb_delta;
    /* 0x20 */ u16 pos_frac;
    /* 0x22 */ u16 pitch;
    /* 0x24 */ SndSampleSpan span;
    /* 0x30 */ SndSampleSpan loop_span;
    /* 0x3C */ u8 num_blocks;
    /* 0x3D */ u8 loop_num_blocks;
    /* 0x3E */ u8 phase;
    /* 0x3F */ u8 loop_phase;
    /* 0x40 */ union {
        u8 *p;
        s32 w;
        u16 h[2];
    } hdr_or_lens;
    /* 0x44 */ s32 out_buf;
    /* 0x48 */ s16 loop_end;
    /* 0x4A */ s16 loop_start;
    /* 0x4C */ s16 end_pos_frac;
    /* 0x4E */ s16 skip;
} SndMixStep; /* size = 0x50 */

/* One command of the audio list, 192 samples: a 0x10-byte head, then a step per voice. */
typedef struct SndMixList {
    /* 0x00 */ u16 num_steps; /* the steps in use */
    /* 0x02 */ s16 fx_frame;
    /* 0x04 */ s32 stopped_mask;
    /* 0x08 */ void *rsp_state; /* gSndRspWorkBuffer */
    /* 0x0C */ s32 aux_fx; /* gSndAuxFx */
    /* 0x10 */ SndMixStep steps[32];
} SndMixList; /* size = 0xA10 */

/* A doubly linked node like SndCacheBlock, with its 0x100-byte buffer at +8. */
typedef struct SndHeaderCacheBlock {
    /* 0x00 */ struct SndHeaderCacheBlock *next;
    /* 0x04 */ struct SndHeaderCacheBlock *prev;
    /* 0x08 */ u8 *buf;
    /* 0x0C */ s32 key; /* the sample the buffer was filled for */
    /* 0x10 */ u16 busy_frames;
    /* 0x12 */ u8 pad12[0x14 - 0x12];
} SndHeaderCacheBlock; /* size = 0x14 */

static OSTask_t gSndRspTask;
static OSThread gSndAiThread;
static s32 gSndAiThreadStack;
static OSMesgQueue gSndAiQueue;
static OSMesg gSndAiMessages[4]; /* its messages */
static s8 gSndAiEventMsg;
static void *gSndAiBuffers[24]; /* the gSndAiBufferCount audio buffers */
static volatile u8 salAIBufferIndex;
static s32 gSndOutputRate;
static u8 gSndAiHalted;
static u16 gSndAiBufferCount;
static SndHwVoice *gSndHwVoices;
static SndHwVoice *gSndHwVoiceBlock;
static u16 salNumVoices; /* how many voices gSndHwVoices holds */
static u8 gSndMixListIndex;
static s32 gSndTickCountdown;
static s32 gSndTickPeriod;
static u16 gSndMaxVoiceSteps;
static u32 gSndFrameSampleBytes;
static OSMesgQueue gSndDmaQueue;
static OSMesg gSndDmaMessage; /* the queue's one message */
static volatile u8 gSndDmaPending;
static u8 gSndRspTaskPending;
static u16 gSndMaxMixLists;
static SndMixList *gSndCurMixList;
static u16 *gSndCurMixListCount;
static s16 *gSndMixLists[2];
static u16 gSndMixListCounts[2];
static void *gSndRspWorkBuffer;
static s32 gSndAuxFx;
static s32 gSndAuxFxPos;
static void *gSndAuxFxBuffer;
static u32 gSndAuxFxBufferLen;
static SndHeaderCacheBlock *gSndHeaderCacheBlocks;
static u8 *gSndHeaderCacheBuffers;
static s32 gSndHeaderCacheUnused;
static SndHeaderCacheBlock *gSndHeaderCacheUsed; /* the used list */
static SndHeaderCacheBlock *gSndHeaderCacheFree; /* the free list */
static u8 *gSndSampleCacheBuffers;
static SndCacheBlock *gSndSampleCacheBlocks;
static SndCacheBlock *gSndSampleCacheOldest;
static SndCacheBlock *gSndSampleCacheNewest;
static SndCacheBlock *gSndSampleCacheFree;
static u16 gSndNextMixBuffer;
static volatile u16 gSndBuffersToDrain;
static OSMesgQueue gSndLockQueue;
static OSMesg gSndLockMessage; /* its one message */
u16 gSndDmaCmdCount;
s32 gSndDmaCmdEnd;
void (*gSndDmaFrameHook)(void); /* called each frame by snd_handle_irq when set */
void (*gSndFrameHook)(void); /* called each frame while set (snd_gsm_update) */
s32 gSndDmaCmdCacheEnd;
static s32 gSndMixStepEnd;
static s32 gSndMixStepCacheEnd;
u8 gSndHalfFrameRate;
DmaPiece *gSndDmaCmds;
SND_HOOKS salHooks;

u16 gSndCacheBlocksPerVoice[6] = {
    3, 4, 8, 0xC, 0x10, 0,
};

/* The audio output thread: sets up the ring of 0x300-byte buffers, then on each AI event (message 1) hands
   the AI the next one, until message 0xFF ends it. */
void snd_hw_ai_thread(void *arg) {
    u8 *msg;
    u8 done;
    s32 i;

    gSndAiBufferCount = gSndHalfFrameRate != 0 ? 24 : 16;
    if ((u32)gSndOutputRate < 22051) {
        gSndAiBufferCount >>= 1;
    }
    gSndAiBuffers[0] = salHooks.malloc(gSndAiBufferCount * 0x300, 0x80);
    for (i = 1; i < gSndAiBufferCount; i++) {
        gSndAiBuffers[i] = (u8 *)gSndAiBuffers[i - 1] + 0x300;
    }
    done = 0;
    bzero(gSndAiBuffers[0], gSndAiBufferCount * 0x300);
    osWritebackDCache(gSndAiBuffers[0], gSndAiBufferCount * 0x300);
    salAIBufferIndex = 0;
    osAiSetNextBuffer(gSndAiBuffers[0], 0x300);
    do {
        osRecvMesg(&gSndAiQueue, &msg, 1);
        if (gSndAiHalted == 0) {
            switch (*msg) {
                case 1:
                    salAIBufferIndex = (salAIBufferIndex + 1) % gSndAiBufferCount;
                    osAiSetNextBuffer(gSndAiBuffers[salAIBufferIndex], 0x300);
                    break;
                case 0xFF:
                    done = 1;
                    break;
            }
        }
    } while (!done);
}

/* The effect snd_hw_build_aux_fx builds. */
typedef struct SndAuxFx {
    /* 0x00 */ void *buf; /* gSndAuxFxBuffer */
    /* 0x04 */ s32 buf_len; /* the buffer's length in samples */
    /* 0x08 */ u16 tap_count;
    /* 0x0A */ u16 feedback_gain;
    /* 0x0C */ s32 tap_delays[8];
    /* 0x2C */ u16 tap_gains[8];
    /* 0x3C */ u8 pad3C[0x40 - 0x3C];
    /* 0x40 */ u16 filter[4];
} SndAuxFx; /* size = 0x48 */

/* Builds the effect from cfg over the buffer gSndAuxFxBuffer and hands it to the audio side. The buffer's
   length is rounded down to whole 192-sample frames and one frame added; the taps' delays are rounded to
   four samples. */
void snd_hw_build_aux_fx(SndAuxFxCfg *cfg) {
    SndAuxFx *fx;
    u32 n;
    s32 bytes;
    u32 i;

    if (gSndAuxFxBuffer != NULL) {
        n = (u32)(cfg->buf_ms * gSndOutputRate) / 1000;
        n = n - n % 192 + 192;
        fx = salHooks.malloc(0x48, 0);
        bytes = n * 2;
        fx->buf = gSndAuxFxBuffer;
        bzero(fx->buf, bytes);
        osWritebackDCache(fx->buf, bytes);
        fx->buf_len = n;
        fx->feedback_gain = cfg->feedback_gain << 8;
        fx->tap_count = cfg->tap_count;
        for (i = 0; i < cfg->tap_count; i++) {
            fx->tap_delays[i] = ((u32)(gSndOutputRate * cfg->tap_delays[i]) / 1000 + 3) & 0xFFFC;
            fx->tap_gains[i] = cfg->tap_gains[i] << 8;
        }
        if (cfg->has_filter == 1) {
            for (i = 0; i < 4; i++) {
                fx->filter[i] = cfg->filter[i];
            }
        } else {
            fx->filter[0] = 0;
            fx->filter[1] = 0;
            fx->filter[2] = 0;
            fx->filter[3] = 0x7FFF;
        }
        osWritebackDCache(fx, sizeof(SndAuxFx));
        hwDisableIrq();
        gSndAuxFxPos = 0;
        gSndAuxFx = (s32)fx;
        hwEnableIrq();
    }
}

/* Takes and clears the voices, then the two lists of commands and the RSP's work buffer. A list holds the
   192-sample commands of one frame at 50 Hz (25 Hz with gSndHalfFrameRate) and a fifth more. */
void snd_hw_init_voices(s32 voices, u32 freq) {
    u16 i;

    salNumVoices = voices;
    gSndHwVoices = gSndHwVoiceBlock = salHooks.malloc(salNumVoices * sizeof(SndHwVoice), 0);
    gSndMixListIndex = 0;
    for (i = 0; i < salNumVoices; i++) {
        gSndHwVoiceBlock[i].state = 0;
        gSndHwVoiceBlock[i].stopped = 0;
        gSndHwVoiceBlock[i].mix_slot = 0xFF;
    }
    if (gSndHalfFrameRate == 0) {
        gSndMaxMixLists = (u32)((f32)freq / 50.0f / 192.0f * 1.2f) + 1;
    } else {
        gSndMaxMixLists = (u32)((f32)freq / 25.0f / 192.0f * 1.2f) + 1;
    }
    gSndMixLists[0] = salHooks.malloc(gSndMaxMixLists * 0xA10, 0);
    gSndMixLists[1] = salHooks.malloc(gSndMaxMixLists * 0xA10, 0);
    gSndMixListCounts[1] = 0;
    gSndMixListCounts[0] = 0;
    gSndRspWorkBuffer = salHooks.malloc(0x298, 0);
    bzero(gSndRspWorkBuffer, 0x298);
    osWritebackDCache(gSndRspWorkBuffer, 0x298);
}

void snd_hw_init_header_cache(s32 count);
void snd_hw_init_sample_cache(u16 count);

/* Sizes the DMA side for freq: the command table, the queue, then the header and sample caches. */
void snd_hw_init_dma(u16 voices, u32 freq, u8 mode) {
    u32 n;

    if (gSndHalfFrameRate == 0) {
        gSndMaxVoiceSteps = voices * ((u16)((f32)freq / 50.0f * 1.2f / 192.0f) + 1);
    } else {
        gSndMaxVoiceSteps = voices * ((u16)((f32)freq / 25.0f * 1.2f / 192.0f) + 1);
    }
    gSndFrameSampleBytes = 0x310;
    n = gSndMaxVoiceSteps * gSndFrameSampleBytes;
    gSndFrameSampleBytes = (f32)n * 0.9f;
    gSndFrameSampleBytes = ((gSndFrameSampleBytes + 0x3F) / 64 * 40 + 0xF) & 0xFFF0;
    gSndDmaCmds = salHooks.malloc(gSndMaxVoiceSteps * 24, 0);
    osCreateMesgQueue(&gSndDmaQueue, &gSndDmaMessage, 1);
    gSndDmaPending = 0;
    snd_hw_init_header_cache(gSndMaxVoiceSteps);
    snd_hw_init_sample_cache(gSndCacheBlocksPerVoice[mode] * voices);
}

/* Fills the audio task gSndRspTask (rspboot, the audio microcode, the command list gSndCurMixList of
   *gSndCurMixListCount commands), writes the list back and starts it through salHooks.start_task. */
void snd_hw_start_rsp_task(void) {
    u16 count;
    u64 *data;

    count = *gSndCurMixListCount;
    data = (u64 *)gSndCurMixList;
    if (count != 0) {
        gSndRspTask.type = 2;
        gSndRspTask.flags = 0;
        gSndRspTask.ucode_boot = (u64 *) rspbootTextStart;
        gSndRspTask.ucode_boot_size = (u8 *)rspbootTextEnd - (u8 *)rspbootTextStart;
        gSndRspTask.ucode = sndMixerTextStart;
        gSndRspTask.ucode_size = 0x1000;
        gSndRspTask.ucode_data = sndMixerDataStart;
        gSndRspTask.ucode_data_size = 0x800;
        gSndRspTask.data_ptr = data;
        gSndRspTask.data_size = count;
        osWritebackDCache(data, count * 0xA10);
        salHooks.start_task(&gSndRspTask);
        gSndRspTaskPending = 1;
    }
}

/* One step of a voice's envelope (env_stage: 0 attack, 1 decay, 2 sustain, 3 release). env_time is in
   16.16 ms, env_length the stage's length in ms: currentVolume slides from env_from to env_to. *done
   clears when the release ends. */
void snd_hw_step_envelope(SndHwVoice *p, u16 rate, u8 *done) {
    f32 t;
    u32 step = (rate * 0x7D00U / gSndOutputRate) << 11;

    if (p->key_on == 0 && p->env_stage != 3) {
        p->env_stage = 3;
        p->env_to = 0.0f;
        p->env_time = 0;
        p->env_from = p->currentVolume;
        p->env_length = p->rTime;
    } else if ((p->env_time >> 16) >= p->env_length) {
        switch (p->env_stage) {
        case 0:
            p->env_stage = 1;
            p->env_time = 0;
            p->env_from = 1.0f;
            p->env_to = p->sLevel;
            p->env_length = p->dTime;
            break;
        case 1:
            p->env_stage = 2;
            p->env_from = p->sLevel;
            p->env_to = p->sLevel;
            p->currentVolume = p->sLevel;
            return;
        case 3:
            *done = 0;
            p->currentVolume = 0.0f;
            return;
        }
    }
    if (p->env_length != 0) {
        t = (f32)p->env_time / (p->env_length * 65536.0f);
    } else {
        t = 1.0f;
    }
    p->env_time += step;
    p->currentVolume = (p->env_to - p->env_from) * t + p->env_from;
}

/* Moves a voice's sample position on by rate * pitch / 4096, wrapping in its loop while the key is held
   (or when nothing follows the loop), else stopping at the sample's last frame. */
void snd_hw_advance_sample_pos(SndHwVoice *p, u16 rate) {
    f64 step = (p->pitch * rate) * 0.000244140625;
    f64 end;
    f64 pos;

    if (p->loopLength != 0 && (p->key_on != 0 || p->tail_length == 0) &&
        (f64)(p->loop + p->loopLength) >= snd_trunc_f64(p->pos)) {
        end = p->loop + p->loopLength;
        if (p->pos + step < end) {
            p->pos += step;
            return;
        }
        step -= end - p->pos;
        step -= snd_trunc_f64(step / p->loopLength) * p->loopLength;
        p->pos = p->loop + step;
        return;
    }
    pos = p->pos + step;
    if (p->length <= pos) {
        pos = p->length - 1;
    }
    p->pos = pos;
}

/* Allocates the header cache: count blocks with a 0x100-byte buffer each, all on the free list. */
void snd_hw_init_header_cache(s32 count) {
    s32 i;

    gSndHeaderCacheBlocks = salHooks.malloc(count * sizeof(SndHeaderCacheBlock), 0);
    gSndHeaderCacheBuffers = salHooks.malloc(count << 8, 0);
    osInvalDCache(gSndHeaderCacheBuffers, count << 8);
    gSndHeaderCacheUsed = 0;
    gSndHeaderCacheFree = gSndHeaderCacheBlocks;
    gSndHeaderCacheBlocks[0].buf = gSndHeaderCacheBuffers;
    gSndHeaderCacheBlocks[0].prev = NULL;
    for (i = 1; i < count; i++) {
        gSndHeaderCacheBlocks[i].prev = &gSndHeaderCacheBlocks[i - 1];
        gSndHeaderCacheBlocks[i].buf = gSndHeaderCacheBuffers + i * 0x100;
        gSndHeaderCacheBlocks[i - 1].next = &gSndHeaderCacheBlocks[i];
    }
    gSndHeaderCacheUnused = 0;
    gSndHeaderCacheBlocks[i - 1].next = NULL;
}

/* The 0x100-byte buffer holding the header of the sample at key: one filled before, else a free one moved
   to the used list, else the first idle used one; a new buffer gets a DMA command. */
u8 *snd_hw_get_sample_header(s32 key) {
    SndHeaderCacheBlock *n;

    for (n = gSndHeaderCacheUsed; n != NULL; n = n->next) {
        if (n->key == key) {
            n->busy_frames = 2;
            return n->buf;
        }
    }
    if (gSndHeaderCacheFree != NULL) {
        n = gSndHeaderCacheFree;
        gSndHeaderCacheFree = n->next;
        if (gSndHeaderCacheFree != NULL) {
            gSndHeaderCacheFree->prev = NULL;
        }
        if (gSndHeaderCacheUsed != NULL) {
            gSndHeaderCacheUsed->prev = n;
        }
        n->next = gSndHeaderCacheUsed;
        gSndHeaderCacheUsed = n;
    } else {
        for (n = gSndHeaderCacheUsed; n != NULL; n = n->next) {
            if (n->busy_frames == 0) {
                break;
            }
        }
    }
    n->busy_frames = 2;
    n->key = key;
    gSndDmaCmdEnd += 0xC;
    gSndDmaCmdCacheEnd = snd_cache_create_dirty(gSndDmaCmdCacheEnd, gSndDmaCmdEnd);
    gSndDmaCmds[gSndDmaCmdCount].devAddr = key;
    gSndDmaCmds[gSndDmaCmdCount].size = 0x100;
    gSndDmaCmds[gSndDmaCmdCount++].dramAddr = n->buf;
    return n->buf;
}

/* Allocates the sample cache: count blocks with a 0x600-byte buffer each, all on the free list. */
void snd_hw_init_sample_cache(u16 count) {
    s32 size;
    SndCacheBlock *nodes;
    s32 i;

    size = count * 0x600;
    gSndSampleCacheBuffers = salHooks.malloc(size, 0);
    osInvalDCache(gSndSampleCacheBuffers, size);
    gSndSampleCacheBlocks = nodes = salHooks.malloc(count * sizeof(SndCacheBlock), 0);
    gSndSampleCacheOldest = NULL;
    gSndSampleCacheNewest = NULL;
    gSndSampleCacheFree = nodes;
    nodes[0].prev_block = NULL;
    nodes[0].buf = gSndSampleCacheBuffers;
    for (i = 1; i < count; i++) {
        nodes[i - 1].next_block = &nodes[i];
        nodes[i].prev_block = &nodes[i - 1];
        nodes[i].buf = gSndSampleCacheBuffers + i * 0x600;
    }
    gSndSampleCacheBlocks[i - 1].next_block = NULL;
}

/* Takes a block from the free list and puts it at the newest end of the used list; when none is free the
   oldest used block moves there instead. */
SndCacheBlock *snd_hw_take_cache_block(s32 tag) {
    SndCacheBlock *n;

    if (gSndSampleCacheFree != NULL) {
        n = gSndSampleCacheFree;
        gSndSampleCacheFree = n->next_block;
        if (gSndSampleCacheFree != NULL) {
            gSndSampleCacheFree->prev_block = NULL;
        }
        if (gSndSampleCacheNewest == NULL) {
            n->next_block = gSndSampleCacheOldest;
            if (gSndSampleCacheOldest != NULL) {
                gSndSampleCacheOldest->prev_block = n;
            }
            gSndSampleCacheOldest = n;
            gSndSampleCacheNewest = n;
        } else {
            n->next_block = NULL;
            n->prev_block = gSndSampleCacheNewest;
            gSndSampleCacheNewest->next_block = n;
            gSndSampleCacheNewest = n;
        }
        return n;
    }
    n = gSndSampleCacheOldest;
    n->next_block->prev_block = NULL;
    gSndSampleCacheOldest = n->next_block;
    gSndSampleCacheNewest->next_block = n;
    n->prev_block = gSndSampleCacheNewest;
    n->next_block = NULL;
    gSndSampleCacheNewest = n;
    return n;
}

/* Finds addr..addr+len of the sample tag in the cache, newest block first: a block filled short is grown and
   a hit becomes the newest. Queues DMA commands for what is missing and gives the one or two pieces in
   address order. */
void snd_hw_get_sample_span(SndSampleSpan *out, u32 addr, s32 len, s32 tag) {
    u8 *ptr[2];
    s32 size[2];
    u32 start[2];
    u32 end = addr + len;
    u32 low = addr - 0x600;
    u16 count = 0;
    SndCacheBlock *n;
    SndCacheBlock *next;
    u32 more;
    u32 off;
    u32 want;
    s32 rest;

    for (n = gSndSampleCacheNewest; n != NULL; n = next) {
        next = n->prev_block;
        if (n->tag != tag || n->addr >= end || low >= n->addr) {
            continue;
        }
        if (n->filled != 0x600 && n->addr + n->filled < addr + len) {
            more = addr + len;
            if (more >= n->addr + 0x600) {
                more = 0x600 - n->filled;
            } else {
                more = (more - (n->addr + n->filled) + 0xFF) & ~0xFF;
            }
            gSndDmaCmdEnd += 0xC;
            gSndDmaCmdCacheEnd = snd_cache_create_dirty(gSndDmaCmdCacheEnd, gSndDmaCmdEnd);
            gSndDmaCmds[gSndDmaCmdCount].devAddr = n->addr + n->filled;
            gSndDmaCmds[gSndDmaCmdCount].size = more;
            gSndDmaCmds[gSndDmaCmdCount++].dramAddr = (n->buf + n->filled);
            n->filled += more;
        }
        if (n != gSndSampleCacheNewest) {
            if (n->next_block != NULL) {
                n->next_block->prev_block = n->prev_block;
            }
            if (n->prev_block != NULL) {
                n->prev_block->next_block = n->next_block;
            } else {
                gSndSampleCacheOldest = n->next_block;
            }
            gSndSampleCacheNewest->next_block = n;
            n->prev_block = gSndSampleCacheNewest;
            gSndSampleCacheNewest = n;
            n->next_block = NULL;
        }
        if (addr < n->addr) {
            ptr[count] = n->buf;
            start[count] = n->addr;
            size[count] = len - (n->addr - addr);
            len -= size[count];
            count++;
        } else if (n->addr + n->filled < addr + len) {
            ptr[count] = n->buf + (addr - n->addr);
            start[count] = addr;
            size[count] = n->addr + n->filled - addr;
            len -= size[count];
            addr = n->addr + n->filled;
            count++;
        } else {
            ptr[count] = n->buf + (addr - n->addr);
            start[count] = addr;
            size[count] = len;
            len = 0;
            count++;
            break;
        }
    }
    if (len != 0) {
        off = (addr - tag) % 0x600;
        do {
            n = snd_hw_take_cache_block(tag);
            n->tag = tag;
            n->addr = addr - off;
            want = len + off;
            if (want > 0x600) {
                n->filled = 0x600;
                gSndDmaCmdEnd += 0xC;
                gSndDmaCmdCacheEnd = snd_cache_create_dirty(gSndDmaCmdCacheEnd, gSndDmaCmdEnd);
                gSndDmaCmds[gSndDmaCmdCount].devAddr = n->addr;
                gSndDmaCmds[gSndDmaCmdCount].size = 0x600;
                gSndDmaCmds[gSndDmaCmdCount++].dramAddr = n->buf;
                ptr[count] = n->buf + off;
                start[count] = n->addr + off;
                size[count] = 0x600 - off;
                count++;
                rest = len - 0x600;
                len = rest + off;
                rest = off - 0x600;
                addr -= rest;
            } else {
                n->filled = (want + 0xFF) & ~0xFF;
                gSndDmaCmdEnd += 0xC;
                gSndDmaCmdCacheEnd = snd_cache_create_dirty(gSndDmaCmdCacheEnd, gSndDmaCmdEnd);
                gSndDmaCmds[gSndDmaCmdCount].devAddr = n->addr;
                gSndDmaCmds[gSndDmaCmdCount].size = n->filled;
                gSndDmaCmds[gSndDmaCmdCount++].dramAddr = n->buf;
                ptr[count] = n->buf + off;
                start[count] = n->addr + off;
                size[count] = len;
                count++;
                len = 0;
            }
            off = 0;
        } while (len != 0);
    }
    if (count == 1) {
        out->buf = ptr[0];
        out->len = size[0];
        out->len2 = 0;
    } else if (start[0] < start[1]) {
        out->buf = ptr[0];
        out->buf2 = ptr[1];
        out->len = size[0];
        out->len2 = size[1];
    } else {
        out->buf = ptr[1];
        out->buf2 = ptr[0];
        out->len = size[1];
        out->len2 = size[0];
    }
}

/* Fills the next step of the current command for voice: where the samples for this frame are, in
   one piece or two around the loop, from the cache (snd_hw_get_sample_span) or by address; then the
   gains, the pitch and the voice's next state. HWVOICE_CACHED marks a sample that is read through the cache.
   The u8 casts into u16 phases stay (without: 30 instructions differ), and the goto into the last arm
   (its three lines written twice: 97). */
void snd_hw_build_voice_step(SndHwVoice *voice, u16 off, u8 n) {
    u32 start[2];
    u32 count[2];
    u32 size[2];
    u8 state[1];
    SndMixList *mix;
    SndMixStep *step;
    u32 need;
    u32 pos;
    u32 loop;
    u32 end;
    u32 over;
    u32 first;
    f64 whole;
    s32 skip;
    s32 wrap;
    u16 phase0;
    u16 phase1;
    u32 at;
    u32 read;
    u32 at0;
    s32 t;
    u16 pitch;

    mix = &gSndCurMixList[*gSndCurMixListCount];
    gSndMixStepEnd += 0x50;
    step = &mix->steps[mix->num_steps];
    gSndMixStepCacheEnd = snd_cache_create_dirty(gSndMixStepCacheEnd, gSndMixStepEnd);
    need = (u32)(voice->pitch * 0xC0 + 0xFFF) >> 12;
    whole = snd_trunc_f64(voice->pos);
    need += 6;
    pos = whole;
    state[0] = 2;
    read = voice->loopLength;
    end = voice->loop;
    end += read;
    loop = read;
    if (loop != 0 && ((read = voice->key_on) != 0 || voice->tail_length == 0) && end >= pos) {
        if (end >= pos + need) {
            skip = 0;
            wrap = -1;
            start[0] = pos;
            count[0] = need - 6;
            count[1] = 0;
        } else {
            first = voice->loop;
            end -= pos;
            if (first >= pos) {
                start[0] = pos;
                count[0] = voice->loop - pos + voice->loopLength;
                count[1] = 0;
                skip = 0;
                wrap = voice->loop - pos;
            } else {
                over = need - end;
                if (loop < over || over >= pos - first) {
                    skip = pos - first;
                    start[0] = first;
                    wrap = 0;
                    count[0] = voice->loopLength;
                    count[1] = 0;
                } else {
                    skip = 0;
                    wrap = 0;
                    start[0] = pos;
                    count[0] = end;
                    start[1] = voice->loop;
                    count[1] = over - 6;
                }
            }
        }
    } else {
        if (pos + need >= voice->length) {
            skip = 0;
            start[0] = pos;
            wrap = -2;
            count[0] = voice->length - pos + 0x20;
            count[1] = 0;
            state[0] = 0;
        } else {
            skip = 0;
            wrap = -1;
            start[0] = pos;
            count[0] = need - 6;
            count[1] = 0;
        }
    }
    size[0] = count[0] + 6;
    if (count[1] != 0) {
        size[1] = count[1] + 6;
    }
    if (voice->flags & HWVOICE_CACHED) {
        if (voice->compType != 0) {
            if (voice->compType == 3) {
                if (count[1] != 0) {
                    u32 at1;

                    phase1 = (u8)(start[1] & 0x3F);
                    at1 = (start[1] >> 6) * 0x28 + 0x100;
                    snd_hw_get_sample_span(&step->loop_span, voice->addr + at1,
                                         ((((size[1] + (phase1 & 0x1F) + 0x1F) >> 5) + (phase1 >> 5) + 1) >> 1) * 0x28,
                                         voice->addr + 0x100);
                    step->loop_phase = phase1;
                    phase1 &= 0x1F;
                    step->loop_num_blocks = (phase1 + size[1] + 0x1F) >> 5;
                } else {
                    step->loop_span.buf = NULL;
                    step->loop_num_blocks = 0;
                }
                phase0 = (u8)(start[0] & 0x3F);
                at0 = (start[0] >> 6) * 0x28 + 0x100;
                snd_hw_get_sample_span(&step->span, voice->addr + at0,
                                     ((((size[0] + (phase0 & 0x1F) + 0x1F) >> 5) + (phase0 >> 5) + 1) >> 1) * 0x28,
                                     voice->addr + 0x100);
                step->hdr_or_lens.p = snd_hw_get_sample_header(voice->addr);
                goto phase_tail;
            }
        } else {
            if (count[1] != 0) {
                phase1 = (u8)(start[1] & 3);
                snd_hw_get_sample_span(&step->loop_span, voice->addr + (start[1] & 0xFFFC) * 2,
                                     ((phase1 + size[1] + 3) & 0xFFFC) * 2, voice->addr);
                step->hdr_or_lens.h[1] = size[1];
                step->loop_phase = phase1;
            } else {
                step->loop_span.buf = NULL;
                step->hdr_or_lens.h[1] = 0;
            }
            phase0 = (u8)(start[0] & 3);
            snd_hw_get_sample_span(&step->span, voice->addr + (start[0] & 0xFFFC) * 2,
                                 ((phase0 + size[0] + 3) & 0xFFFC) * 2, voice->addr);
            step->hdr_or_lens.h[0] = size[0];
            step->num_blocks = 0;
            step->phase = phase0;
        }
    } else if (voice->compType != 0) {
        if (voice->compType == 3) {
            if (count[1] != 0) {
                u32 at1;

                phase1 = (u8)(start[1] & 0x3F);
                at1 = (start[1] >> 6) * 0x28 + 0x100;
                step->loop_span.buf = (u8 *)(voice->addr + at1);
                step->loop_span.len = ((((size[1] + (phase1 & 0x1F) + 0x1F) >> 5) + (phase1 >> 5) + 1) >> 1) * 0x28;
                step->loop_span.len2 = 0;
                step->loop_phase = phase1;
                phase1 &= 0x1F;
                step->loop_num_blocks = (phase1 + size[1] + 0x1F) >> 5;
            } else {
                step->loop_span.buf = NULL;
                step->loop_num_blocks = 0;
            }
            phase0 = (u8)(start[0] & 0x3F);
            at = (start[0] >> 6) * 0x28 + 0x100;
            step->span.buf = (u8 *)(voice->addr + at);
            step->span.len = ((((size[0] + (phase0 & 0x1F) + 0x1F) >> 5) + (phase0 >> 5) + 1) >> 1) * 0x28;
            step->span.len2 = 0;
            step->hdr_or_lens.p = (u8 *)voice->addr;
        phase_tail:
            step->phase = phase0;
            phase0 &= 0x1F;
            step->num_blocks = (phase0 + size[0] + 0x1F) >> 5;
        }
    } else {
        if (count[1] != 0) {
            phase1 = (u8)(start[1] & 3);
            step->loop_span.buf = (u8 *)(voice->addr + (start[1] & 0xFFFC) * 2);
            step->loop_span.len = ((phase1 + size[1] + 3) & 0xFFFC) * 2;
            step->loop_span.len2 = 0;
            step->hdr_or_lens.h[1] = size[1];
            step->loop_phase = phase1;
        } else {
            step->loop_span.buf = NULL;
            step->hdr_or_lens.h[1] = 0;
        }
        phase0 = (u8)(start[0] & 3);
        step->span.buf = (u8 *)(voice->addr + (start[0] & 0xFFFC) * 2);
        step->span.len = ((phase0 + size[0] + 3) & 0xFFFC) * 2;
        step->span.len2 = 0;
        step->hdr_or_lens.h[0] = size[0];
        step->num_blocks = 0;
        step->phase = phase0;
    }
    step->skip = skip;
    if (wrap == -1) {
        step->loop_end = 0x4000;
    } else {
        if (wrap == -2) {
            step->loop_end = phase0 + count[0];
            step->loop_start = phase0 + count[0] - 0x20;
        } else {
            step->loop_end = phase0 + count[0];
            if (step->loop_span.buf != NULL) {
                step->loop_start = (phase1 + wrap) | 0x8000;
            } else {
                step->loop_start = phase0 + wrap;
            }
        }
    }
    voice->mix_slot = n;
    snd_hw_step_envelope(voice, 0xC0, state);
    if (voice->state == 1) {
        t = voice->volL * voice->currentVolume;
        voice->gain_left = t;
        step->gain_left = t << 16;
        t = voice->volR * voice->currentVolume;
        voice->gain_right = t;
        step->gain_right = t << 16;
        t = voice->volS * voice->currentVolume;
        voice->gain_surround = t;
        step->gain_surround = t << 16;
        t = voice->vol_reverb * voice->currentVolume;
        voice->gain_reverb = t;
        step->gain_reverb = t << 16;
        step->reverb_delta = 0;
        step->surround_delta = 0;
        step->right_delta = 0;
        step->left_delta = 0;
    } else {
        step->gain_left = voice->gain_left << 16;
        step->gain_right = voice->gain_right << 16;
        step->gain_surround = voice->gain_surround << 16;
        step->gain_reverb = voice->gain_reverb << 16;
        t = voice->volL * voice->currentVolume;
        voice->gain_left = t;
        step->left_delta = ((t << 16) - step->gain_left) / 192;
        t = voice->volR * voice->currentVolume;
        voice->gain_right = t;
        step->right_delta = ((t << 16) - step->gain_right) / 192;
        t = voice->volS * voice->currentVolume;
        voice->gain_surround = t;
        step->surround_delta = ((t << 16) - step->gain_surround) / 192;
        t = voice->vol_reverb * voice->currentVolume;
        voice->gain_reverb = t;
        step->reverb_delta = ((t << 16) - step->gain_reverb) / 192;
    }
    step->pitch = voice->pitch;
    pitch = (voice->pos - snd_trunc_f64(voice->pos)) * 65536.0;
    step->pos_frac = pitch;
    step->end_pos_frac = pitch + (voice->pitch << 4) * size[0];
    step->out_buf = 0;
    gSndCurMixList[*gSndCurMixListCount].num_steps++;
    snd_hw_advance_sample_pos(voice, 0xC0);
    voice->state = state[0];
}

/* Runs every live voice into the current command and closes it: the buffer it fills (kept in its last step),
   the stopped voices' bits, the effect's position, then moves on to the next command. */
void snd_hw_mix_buffer(s32 buffer, u16 off) {
    u16 i;
    u8 n;
    s32 stopped;
    SndMixList *p;
    SndMixList *q;
    u16 *idx;
    u32 base;
    s32 *last;

    n = 0;
    i = 0;
    stopped = 0;
    for (; i < salNumVoices; i++) {
        if (gSndHwVoices[i].stopped != 0) {
            gSndHwVoices[i].stopped = 0;
            stopped |= 1 << gSndHwVoices[i].mix_slot;
        }
        if (gSndHwVoices[i].state != 0) {
            snd_hw_build_voice_step(&gSndHwVoices[i], off, n);
            n++;
        }
    }
    idx = gSndCurMixListCount;
    base = (u32)gSndCurMixList;
    p = (SndMixList *)(*idx * sizeof(SndMixList) + base);
    if (p->num_steps == 0) {
        p->steps[0].span.len = 0;
        q = (SndMixList *)(*idx * sizeof(SndMixList) + base);
    } else {
        q = (SndMixList *)((u8 *)p + (p->num_steps - 1) * sizeof(SndMixStep));
    }
    last = &q->steps[0].out_buf;
    *last = buffer;
    gSndCurMixList[*gSndCurMixListCount].rsp_state = gSndRspWorkBuffer;
    gSndCurMixList[*gSndCurMixListCount].stopped_mask = stopped;
    gSndCurMixList[*gSndCurMixListCount].aux_fx = gSndAuxFx;
    if (gSndAuxFx != 0) {
        gSndCurMixList[*gSndCurMixListCount].fx_frame = gSndAuxFxPos / 192;
        gSndAuxFxPos += 192;
        if (gSndAuxFxPos == ((SndAuxFx *)gSndAuxFx)->buf_len) {
            gSndAuxFxPos = 0;
        }
    }
    (*gSndCurMixListCount)++;
    if (*gSndCurMixListCount < gSndMaxMixLists) {
        gSndMixStepCacheEnd = (s32)gSndCurMixList[*gSndCurMixListCount].steps & ~0xF;
        gSndMixStepEnd = (s32)gSndCurMixList[*gSndCurMixListCount].steps;
        gSndCurMixList[*gSndCurMixListCount].num_steps = 0;
    }
}

/* Every live voice: last_frame_pos takes the last frame_pos, and frame_pos the whole part of pos. */
void snd_hw_save_voice_positions(void) {
    s32 i;

    for (i = 0; i < salNumVoices; i++) {
        if (gSndHwVoices[i].state != 0) {
            gSndHwVoices[i].last_frame_pos = gSndHwVoices[i].frame_pos;
            gSndHwVoices[i].frame_pos = (u32)gSndHwVoices[i].pos;
        }
    }
}

#define STEP(i)                                             if (sndActive != 0) {                      if (--gSndTickCountdown == 0) {                                    gSndTickCountdown = gSndTickPeriod;                                seqHandle();                                 synthHandle();                             }                                                   }                                                       snd_hw_mix_buffer((s32)gSndAiBuffers[i], off);               off += 0xC0;                                            count++;

/* The audio frame. Fills the output buffers from gSndNextMixBuffer up to the one before the AI's current one,
   round the ring and at most gSndMaxMixLists of them; every gSndTickPeriod buffers the sequencer and the
   synth take a tick (STEP). Starts the DMAs the new commands need, then the RSP on the list built in the
   last frame, whose DMAs are done by now. */
void snd_handle_irq(void) {
    s32 mask;
    u16 end;
    u16 start;
    u16 i;
    u16 off;
    u16 count;
    SndHeaderCacheBlock *p;
    s16 *buf;

    if (gSndFrameHook != NULL) {
        gSndFrameHook();
    }
    hwIRQEnterCritical();
    mask = __osDisableInt();
    end = (salAIBufferIndex == 0 ? gSndAiBufferCount : salAIBufferIndex) - 1;
    __osRestoreInt(mask);
    if (sndActive != 0) {
        s3dHandle();
    }
    if (gSndNextMixBuffer != 0xFFFF) {
        if (gSndDmaPending != 0) {
            osRecvMesg(&gSndDmaQueue, NULL, 1);
            gSndDmaPending = 0;
            osYieldThread();
        }
        gSndDmaCmdCount = 0;
        gSndDmaCmdCacheEnd = (s32)gSndDmaCmds & ~0xF;
        gSndDmaCmdEnd = (s32)gSndDmaCmds;
        if (gSndDmaFrameHook != NULL) {
            gSndDmaFrameHook();
        }
        for (p = gSndHeaderCacheUsed; p != NULL; p = p->next) {
            if (p->busy_frames != 0) {
                p->busy_frames--;
            }
        }
        gSndCurMixListCount = &gSndMixListCounts[gSndMixListIndex];
        gSndCurMixList = (SndMixList *)(buf = gSndMixLists[gSndMixListIndex]);
        gSndMixStepCacheEnd = (s32)(buf + 8) & ~0xF;
        gSndMixStepEnd = (s32)(buf + 8);
        *gSndCurMixListCount = 0;
        gSndCurMixList->num_steps = 0;
        if (gSndNextMixBuffer != end) {
            off = 0;
            snd_hw_save_voice_positions();
            count = 0;
            start = gSndNextMixBuffer;
            if (start < end) {
                i = start;
                for (;;) {
                    u16 j;

                    if (count >= gSndMaxMixLists) {
                        break;
                    }
                    j = i++;
                    STEP(j);
                    if (i >= end) {
                        goto done;
                    }
                }
            } else {
                for (i = gSndNextMixBuffer; i < gSndAiBufferCount;) {
                    if (count >= gSndMaxMixLists) {
                        break;
                    }
                    {
                        u16 j = i++;

                    STEP(j);
                    }
                }
                for (i = 0; i < end;) {
                    if (count >= gSndMaxMixLists) {
                        break;
                    }
                    {
                        u16 j = i++;

                    STEP(j);
                    }
                }
            }
        done:
            if (gSndDmaCmdCount != 0) {
                gSndDmaPending = 1;
                salHooks.start_dma(gSndDmaCmds, gSndDmaCmdCount, (s32) &gSndDmaQueue);
            }
            gSndNextMixBuffer = i;
            gSndBuffersToDrain -= count;
        }
        streamCorrectLoops();
        gSndCurMixListCount = &gSndMixListCounts[gSndMixListIndex ^ 1];
        gSndCurMixList = (SndMixList *)gSndMixLists[gSndMixListIndex ^ 1];
        if (gSndRspTaskPending != 0) {
            salHooks.wait_task();
            osYieldThread();
            gSndRspTaskPending = 0;
        }
        snd_hw_start_rsp_task();
        gSndMixListIndex ^= 1;
        if (sndActive != 0) {
            streamHandle();
        }
    } else {
        gSndNextMixBuffer = end;
    }
    hwIRQLeaveCritical();
}

const u8 gSndMixerName[] = "N64 RSP mixer V1.1"; /* sndMixer.s */

/* Sets the sound side up for *freq: the voices, their buffers, the frame's length. */
void snd_hw_init_synth(u32 *freq, u16 voices, u16 buffer, u8 mode) {
    u32 t;
    u32 n;
    f32 f;
    u8 i;
    u8 *p;
    u32 v;

    if (voices > 0x20) {
        voices = 0x20;
    }
    gSndRspTaskPending = 0;
    snd_hw_init_voices(voices, *freq);
    snd_hw_init_dma(voices, *freq, mode);
    t = *freq;
    if (buffer != 0) {
        n = t * buffer / 1000;
        gSndAuxFx = 0;
        n = n / 192 * 192 + 192;
        gSndAuxFxBufferLen = n;
        gSndAuxFxBuffer = salHooks.malloc(n * 2, 0);
    } else {
        gSndAuxFxBuffer = NULL;
    }
    gSndNextMixBuffer = 0xFFFF;
    gSndDmaFrameHook = NULL;
    gSndFrameHook = 0;
    salHooks.set_callback(snd_handle_irq);
    f = *freq;
    f = f / 60.0f;
    gSndTickPeriod = (u32)(f / 192.0f + 0.5f);
    i = 0;
    gSndTickCountdown = gSndTickPeriod;
    gSndTickSamples = gSndTickPeriod * 192;
    v = *freq;
    p = gSndDriverInfo;
    p[5] = 0x10;
    p[4] = 1;
    *(u32 *)gSndDriverInfo = v;
    for (; gSndMixerName[i] != 0; i++) {
        p[0x106 + i] = gSndMixerName[i];
    }
    gSndDriverInfo[0x106 + i] = 0;
}

/* Sound start-up: the AI event queue, the frequency, the audio thread, then snd_hw_init_synth with the blocks of
   sample cache a voice gets (SND_INIT_CACHE_); SND_INIT_HALF_FRAME_RATE sets gSndHalfFrameRate. */
void hwInitIrq(void);

s32 hwInit(s32 *freq, u16 voices, u16 aux_buffer_ms, s32 flags) {
    s32 stack;
    u8 mode;

    gSndAiHalted = 0;
    hwInitIrq();
    gSndHalfFrameRate = ((u32)flags >> 20) & 1;
    gSndAiEventMsg = 1;
    osCreateMesgQueue(&gSndAiQueue, gSndAiMessages, 4);
    osSetEventMesg(6, &gSndAiQueue, &gSndAiEventMsg); /* OS_EVENT_AI */
    *freq = gSndOutputRate = osAiSetFrequency(*freq);
    // cast to return an s32: the thread's stack is kept as a number
    stack = (s32)salHooks.malloc(0x400, 0x80);
    gSndAiThreadStack = stack;
    osCreateThread(&gSndAiThread, 0, snd_hw_ai_thread, NULL, (void *)(stack + 0x400), 0x7A);
    osStartThread(&gSndAiThread);
    if (flags & SND_INIT_CACHE_8) {
        mode = 2;
    } else if (flags & SND_INIT_CACHE_12) {
        mode = 3;
    } else if (flags & SND_INIT_CACHE_16) {
        mode = 4;
    } else if (flags & SND_INIT_CACHE_3) {
        mode = 0;
    } else {
        mode = 1;
    }
    snd_hw_init_synth(freq, voices, aux_buffer_ms, mode);
    return 0;
}

void snd_hw_wait_rsp_task(void);

/* Stops the sound side: waits until snd_handle_irq has filled as many buffers as the ring holds
   (gSndBuffersToDrain), then frees everything hwInit took, ends the thread through the AI queue, and frees its
   stack. */
void hwExit(void) {
    u8 msg;

    if (sndActive != 0) {
        gSndBuffersToDrain = gSndAiBufferCount;
        while ((s16)gSndBuffersToDrain > 0) {
        }
        salHooks.clear_callback(snd_handle_irq);
        if (gSndRspTaskPending != 0) {
            salHooks.wait_task();
            osYieldThread();
            gSndRspTaskPending = 0;
        }
        if (gSndAuxFx != 0) {
            snd_hw_wait_rsp_task();
            salHooks.free((void *)gSndAuxFx);
            gSndAuxFx = 0;
        }
        if (gSndAuxFxBuffer != NULL) {
            salHooks.free(gSndAuxFxBuffer);
        }
        while (gSndDmaPending != 0) {
        }
        salHooks.free(gSndDmaCmds);
        salHooks.free(gSndHeaderCacheBuffers);
        salHooks.free(gSndHeaderCacheBlocks);
        salHooks.free(gSndSampleCacheBlocks);
        salHooks.free(gSndSampleCacheBuffers);
        salHooks.free(gSndMixLists[0]);
        salHooks.free(gSndMixLists[1]);
        salHooks.free(gSndHwVoiceBlock);
        salHooks.free(gSndRspWorkBuffer);
        msg = 0xFF;
        osSendMesg(&gSndAiQueue, &msg, 1);
        salHooks.free(gSndAiBuffers[0]);
        salHooks.free((void *)gSndAiThreadStack);
    }
}

/* hwExit without the thread (snd_hw_init_no_thread started none). */
void snd_hw_exit_no_thread(void) {
    if (sndActive != 0) {
        gSndBuffersToDrain = gSndAiBufferCount;
        while ((s16)gSndBuffersToDrain > 0) {
        }
        salHooks.clear_callback(snd_handle_irq);
        if (gSndRspTaskPending != 0) {
            salHooks.wait_task();
            osYieldThread();
            gSndRspTaskPending = 0;
        }
        if (gSndAuxFx != 0) {
            snd_hw_wait_rsp_task();
            salHooks.free((void *)gSndAuxFx);
            gSndAuxFx = 0;
        }
        if (gSndAuxFxBuffer != NULL) {
            salHooks.free(gSndAuxFxBuffer);
        }
        while (gSndDmaPending != 0) {
        }
        salHooks.free(gSndDmaCmds);
        salHooks.free(gSndHeaderCacheBuffers);
        salHooks.free(gSndHeaderCacheBlocks);
        salHooks.free(gSndSampleCacheBlocks);
        salHooks.free(gSndSampleCacheBuffers);
        salHooks.free(gSndMixLists[0]);
        salHooks.free(gSndMixLists[1]);
        salHooks.free(gSndHwVoiceBlock);
        salHooks.free(gSndRspWorkBuffer);
    }
}

/* Resets a voice and sets it to play sample. tail_length is what follows the loop, 0 when under ten samples;
   HWVOICE_CACHED marks a sample outside RDRAM, read through the cache. */

void hwInitSamplePlayback(s32 voice, SAMPLE_INFO *sample, s32 reset_adsr) {
    SndHwVoice *p;
    SndHwVoice *q;

    p = &gSndHwVoices[(u16) voice];
    p->pitch = 0x1000;
    p->state = 0;
    p->flags = 0;
    p->key_on = 1;
    p->gain_left = 0;
    p->gain_right = 0;
    p->gain_surround = 0;
    p->gain_reverb = 0;
    p->volL = 0;
    p->volR = 0;
    p->volS = 0;
    p->vol_reverb = 0;
    if ((u8) reset_adsr) {
        gSndHwVoices[voice].aTime = 0;
        gSndHwVoices[voice].dTime = 0;
        gSndHwVoices[voice].sLevel = 1.0f;
        gSndHwVoices[voice].rTime = 0x14;
    }
    gSndHwVoices[voice].addr = sample->addr;
    gSndHwVoices[voice].pos = sample->offset;
    gSndHwVoices[voice].frame_pos = gSndHwVoices[voice].last_frame_pos = sample->offset;
    gSndHwVoices[voice].length = sample->length;
    gSndHwVoices[voice].loop = sample->loop;
    gSndHwVoices[voice].loopLength = sample->loopLength;
    gSndHwVoices[voice].compType = sample->compType;
    q = (SndHwVoice *) (voice * sizeof(SndHwVoice) + (u32) gSndHwVoices);
    if (q->loopLength == 0 || (q->tail_length = q->length - (q->loop + q->loopLength)) < 10) {
        q->tail_length = 0;
    }
    if ((sample->addr & 0xF0000000) != 0x80000000) {
        gSndHwVoices[voice].flags |= HWVOICE_CACHED;
    }
}

extern s32 hwIrqLevel;

void hwDisableIrq(void) {
    if (hwIrqLevel == 0) {
        osRecvMesg(&gSndLockQueue, 0, 1);
    }
    hwIrqLevel += 1;
}

s32 hwEnableIrq(void) {
    s32 level;

    level = hwIrqLevel;
    if (level > 0) {
        level -= 1;
        hwIrqLevel = level;
        if (level == 0) {
            level = osSendMesg(&gSndLockQueue, 0, 0);
        }
    }
    return level;
}

void hwIRQEnterCritical(void) {
    osRecvMesg(&gSndLockQueue, 0, 1);
}

void hwIRQLeaveCritical(void) {
    osSendMesg(&gSndLockQueue, 0, 0);
}

void snd_hw_wait_rsp_task(void) {
    if (gSndRspTaskPending != 0) {
        salHooks.wait_task();
        osYieldThread();
        gSndRspTaskPending = 0;
    }
}

void hwInitIrq(void) {
    osCreateMesgQueue(&gSndLockQueue, &gSndLockMessage, 1);
    osSendMesg(&gSndLockQueue, 0, 0);
}

/* hwInit without the thread and the AI queue. */
s32 snd_hw_init_no_thread(s32 *freq, u16 voices, u16 aux_buffer_ms, s32 flags) {
    u8 mode;

    hwInitIrq();
    *freq = gSndOutputRate = osAiSetFrequency(*freq);
    if (flags & SND_INIT_CACHE_8) {
        mode = 2;
    } else if (flags & SND_INIT_CACHE_12) {
        mode = 3;
    } else if (flags & SND_INIT_CACHE_16) {
        mode = 4;
    } else if (flags & SND_INIT_CACHE_3) {
        mode = 0;
    } else {
        mode = 1;
    }
    snd_hw_init_synth(freq, voices, aux_buffer_ms, mode);
    return 0;
}

s32 hwIsActive(s32 voice) {
    return gSndHwVoices[voice].state != 0;
}

s32 hwGlobalActivity(void) {
    return 0;
}

void snd_hw_set_quick_release(s32 voice, u8 release_now) {
    SndHwVoice *p;

    gSndHwVoices[voice].rTime = 20;
    p = &gSndHwVoices[voice];
    if (release_now) {
        p->env_stage = 3;
        p->env_to = 0.0f;
        p->env_time = 0;
        p->env_from = p->currentVolume;
        p->env_length = p->rTime;
    }
}

void hwSetADSR(s32 voice, u16 *adsr) {
    gSndHwVoices[voice].aTime = adsr[0];
    gSndHwVoices[voice].dTime = adsr[1];
    gSndHwVoices[voice].sLevel = (f32)adsr[2] * 0.000244140625;
    gSndHwVoices[voice].rTime = adsr[3];
}

void hwStart(s32 voice) {
    SndHwVoice *p = &gSndHwVoices[(u16)voice];

    p->env_stage = 0;
    p->env_time = 0;
    p->env_from = 0;
    p->currentVolume = 0;
    p->env_to = 1.0f;
    p->state = 1;
    p->env_length = p->aTime;
}

void hwKeyOff(s32 voice) {
    gSndHwVoices[voice].key_on = 0;
}

void snd_hw_unused_stub(void) {

}

void hwSetPitch(s32 voice, s32 pitch) {
    if ((u16)pitch < 0x2001U) {
        gSndHwVoices[voice].pitch = pitch;
        return;
    }
    gSndHwVoices[voice].pitch = 0x2000;
}

void hwSetVolume(s32 voice, s32 vol, s32 pan, s32 surround_pan, s32 reverb) {
    SndHwVoice *p = &gSndHwVoices[voice];

    salCalcVolume(&p->volR, &p->volL, vol, pan, surround_pan, &p->volS, reverb, &p->vol_reverb);
}

void hwBreak(s32 voice) {
    if (gSndHwVoices[voice].state != 0) {
        gSndHwVoices[voice].state = 0;
        gSndHwVoices[voice].stopped = 1;
    }
}

void hwRelease(s32 voice) {
    SndHwVoice *p;

    if (gSndHwVoices[voice].state != 0) {
        p = &gSndHwVoices[voice];
        p->rTime = 20;
        if (p->key_on != 0) {
            p->key_on = 0;
            return;
        }
        p->env_stage = 3;
        p->env_to = 0.0f;
        p->env_time = 0;
        p->env_from = p->currentVolume;
        p->env_length = p->rTime;
    }
}

void hwOff(s32 voice) {
    gSndHwVoices[voice].state = 0;
}

void snd_hw_set_aux_fx(SndAuxFxCfg *cfg) {
    snd_hw_build_aux_fx(cfg);
}

void snd_hw_remove_aux_fx(void) {
    if (gSndAuxFx != 0) {
        snd_hw_wait_rsp_task();
        salHooks.free(gSndAuxFx);
        gSndAuxFx = 0;
    }
}

s32 hwGetPos(s32 voice) {
    return gSndHwVoices[voice].last_frame_pos;
}

void hwFlushStream(u16 *samples, s32 num_samples) {
    osWritebackDCache(samples, num_samples * 2);
}

void snd_hw_write_guard_samples(u16 *ring, s32 ring_len) {
    u16 *p = (u16 *)(ring_len * 2 + (s32)ring);

    p[0] = ring[0];
    p[1] = ring[1];
    p[2] = ring[2];
    p[3] = ring[3];
    osWritebackDCache(p, 8);
}

s32 hwTransAddr(s32 samples) {
    s32 segment;
    s32 addr;

    addr = samples;
    segment = addr & 0xFF000000;
    if ((segment != 0x80000000) && (segment != 0xB0000000)) {
        addr = salHooks.rom_to_pi((void *) addr);
    }
    return addr;
}

void hwInitSampleMem(void) {

}

void hwSaveSample(void) {

}

void hwRemoveSample(void) {

}

void hwFrameDone(void) {

}

void snd_hw_halt_output(void) {
    gSndAiHalted = 1;
}

s32 hwIrqLevel = 0;
