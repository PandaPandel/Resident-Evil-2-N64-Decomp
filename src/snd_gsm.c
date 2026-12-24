#include "common.h"
#include "boot_api.h"
#include "musyx.h"
#include "snd.h"

volatile u8 gSndGsmReady = 0; /* volatile: the stream thread reads it */
static GsmSlot gSndGsmSlots[2];
static s32 gSndGsmNextHandle;
static s32 gSndGsmTableAddr;
static s32 gSndGsmDataBase;
static u32 *gSndGsmTable;
static u32 gSndGsmStreamCount;
static s32 gSndGsmBuffers[2];
static s32 gSndGsmFlags;
static OSMesgQueue gSndGsmLock;
static OSMesg gSndGsmLockMsg;

/* the busy slot playing voice id, or -1 */
static inline s32 snd_gsm_find_busy_slot(s32 id) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (gSndGsmSlots[i].state != 0 && gSndGsmSlots[i].handle == id) {
            return i;
        }
    }
    return -1;
}

/* The next gSndGsmNextHandle value (skipping -1) that the other gSndGsmSlots slot does not hold, stored in
   slot's handle. */
s32 snd_gsm_new_handle(s32 slot) {
    u32 i;

    for (;;) {
        for (i = 0; i < 2; i++) {
            if (gSndGsmSlots[i].state != 0 && i != slot && gSndGsmSlots[i].handle == gSndGsmNextHandle) {
                break;
            }
        }
        if (i == 2) {
            break;
        }
        if (++gSndGsmNextHandle == -1) {
            gSndGsmNextHandle = 0;
        }
    }
    gSndGsmSlots[slot].handle = gSndGsmNextHandle;
    if (++gSndGsmNextHandle == -1) {
        gSndGsmNextHandle = 0;
    }
    return gSndGsmSlots[slot].handle;
}

/* Starts stream id in the first free slot (rate 0: taken from the top byte of its table entry);
   returns its handle, or -1. */
s32 snd_gsm_play(u32 id, u32 rate, u8 priority, u8 vol, u8 pan, u8 surround_pan, u8 reverb) {
    GsmSlot *p;
    s32 i;
    s32 size;
    s32 block;

    if (gSndGsmReady != 0 && id < gSndGsmStreamCount) {
        for (i = 0; i < 2; i++) {
            if (gSndGsmSlots[i].state == 0) {
                break;
            }
        }
        if (i != 2) {
            p = &gSndGsmSlots[i];
            osCreateMesgQueue(p->mq, p->mq_msgs, 2);
            if (rate == 0) {
                rate = 0x3E80;
                if ((gSndGsmTable[id] >> 24) == 0) {
                    rate = 0x1F40;
                }
            }
            p->priority = priority;
            p->rate = rate;
            p->vol = vol;
            p->pan = pan;
            p->surround_pan = surround_pan;
            p->reverb = reverb;
            p->buffer_len = (rate * 8 / 30 + 0x9F) / 160 * 160;
            if (gSndGsmFlags & SND_GSM_KEEP_BUFFERS) {
                p->buffer = gSndGsmBuffers[i];
            } else {
                size = sndStreamAllocLength(p->buffer_len);
                block = (s32)salHooks.malloc(size, 0);
                p->buffer = block;
                osInvalDCache((void *)block, size);
            }
            if (p->buffer != 0) {
                osRecvMesg(&gSndGsmLock, NULL, 1);
                snd_gsm_slot_init(p, (gSndGsmTable[id] & 0xFFFFFF) + gSndGsmDataBase, p->buffer, p->buffer_len,
                                     snd_gsm_rom_read);
                if (gSndHalfFrameRate != 0) {
                    p->frames_per_fill <<= 1;
                }
                p->voice = -1;
                p->state = 1;
                osSendMesg(&gSndGsmLock, NULL, 0);
                return snd_gsm_new_handle(i);
            }
        }
    }
    return -1;
}

/* frees a slot's buffer, except when SND_GSM_KEEP_BUFFERS is set */
static inline void snd_gsm_free_buffer(GsmSlot *p) {
    if (!(gSndGsmFlags & SND_GSM_KEEP_BUFFERS)) {
        salHooks.free(p->buffer);
    }
}

/* Stops gSndGsmSlots[slot]: one not started yet (state 1) is freed; a playing one (2) is marked ended
   and goes to state 3, in which snd_gsm_update frees it 4 frames later. */

void snd_gsm_stop_slot(u32 slot) {
    GsmSlot *slots = gSndGsmSlots;
    GsmSlot *p = &slots[slot];

    switch (p->state) {
    case 1:
        p->state = 0;
        snd_gsm_free_buffer(p);
        break;
    case 2:
        osRecvMesg(&gSndGsmLock, NULL, 1);
        snd_gsm_slot_set_ended(p);
        p->state = 3;
        p->stop_timer = 4;
        osSendMesg(&gSndGsmLock, NULL, 0);
        break;
    }
}

/* Sets the levels of playing stream handle, through sndStreamMixParameter when its voice is live. */
s32 snd_gsm_set_levels(s32 handle, u8 vol, u8 pan, u8 surround_pan, u8 reverb) {
    s32 slot;

    if (gSndGsmReady != 0) {
        slot = snd_gsm_find_busy_slot(handle);
        if (slot != -1) {
            osRecvMesg(&gSndGsmLock, NULL, 1);
            if (gSndGsmSlots[slot].voice != -1) {
                sndStreamMixParameter(gSndGsmSlots[slot].voice, vol, pan, surround_pan, reverb);
            }
            gSndGsmSlots[slot].pan = pan;
            gSndGsmSlots[slot].surround_pan = surround_pan;
            gSndGsmSlots[slot].vol = vol;
            osSendMesg(&gSndGsmLock, NULL, 0);
            return 1;
        }
    }
    return 0;
}

/* Each frame (gSndFrameHook): steps both slots, starts a voice when its stream has data, frees the
   buffer when it has ended. */
void snd_gsm_update(void) {
    GsmSlot *p;
    s32 i;

    if (gSndGsmReady != 0) {
        osRecvMesg(&gSndGsmLock, NULL, 1);
        for (i = 0; i < 2; i++) {
            p = &gSndGsmSlots[i];
            if (p->state == 0) {
                continue;
            }
            snd_gsm_slot_fill(p);
            switch (p->state) {
            case 1:
                if (p->stream_state == 2) {
                    p->duration = p->frames_left * 160.0f / (f32)p->rate;
                    p->samples_played = 0;
                    p->state = 2;
                    snd_gsm_slot_set_playing(p);
                    p->voice = sndStreamAlloc(p->priority, p->buffer, p->buffer_len, p->rate,
                                                      p->vol, p->pan, p->surround_pan, p->reverb,
                                                      snd_gsm_stream_fill, i);
                    if (p->voice == -1) {
                        snd_gsm_slot_set_ended(p);
                        snd_gsm_free_buffer(p);
                        p->state = 0;
                    }
                }
                break;
            case 2:
                if (p->stream_state == 4) {
                    p->state = 3;
                    p->stop_timer = 4;
                }
                break;
            case 3:
                if (p->stop_timer == 0) {
                    snd_gsm_free_buffer(p);
                    p->state = 0;
                    break;
                }
                if (p->stop_timer == 2) {
                    sndStreamFree(p->voice);
                    p->voice = -1;
                }
                p->stop_timer--;
                break;
            }
        }
        osSendMesg(&gSndGsmLock, NULL, 0);
    }
}

/* The playback position of handle handle's slot as a fraction (samples_played / rate, 0 unless the slot is
   in state 2); its duration goes to *duration. 0 when no slot holds the handle. */
f32 snd_gsm_get_position(s32 handle, f32 *duration) {
    GsmSlot *p;
    u32 i;
    f32 ratio;

    if (handle != -1) {
        i = 0;
        if (gSndGsmReady != 0) {
            p = gSndGsmSlots;
        next:
            if (p->state == 0 || p->handle != handle) {
                i++;
                p++;
                if (i >= 2) {
                    i = -1;
                } else {
                    goto next;
                }
            }
            handle = i;
            if (handle != -1) {
                osRecvMesg(&gSndGsmLock, NULL, 1);
                if (gSndGsmSlots[handle].state == 2) {
                    ratio = (f32)gSndGsmSlots[handle].samples_played / (f32)gSndGsmSlots[handle].rate;
                } else {
                    ratio = 0.0f;
                }
                *duration = gSndGsmSlots[handle].duration;
                osSendMesg(&gSndGsmLock, NULL, 0);
                return ratio;
            }
        }
    }
    return 0.0f;
}

u8 gSndGsmTableOwned = 0;

/* Opens a stream table: a RAM address (0x8...) is used in place, anything else is opened through
   salHooks's functions and its table read into a block of its own; gSndGsmTableOwned says which. */
s32 snd_gsm_open_table(u32 *file, s32 rom_addr) {
    SND_HOOKS *fn;
    u32 *block;

    if (gSndGsmReady != 0) {
        if (gSndGsmTable != NULL && gSndGsmTableOwned != 0) {
            salHooks.free(gSndGsmTable);
        }
        if (((s32)file & 0xF0000000) != 0x80000000) {
            fn = &salHooks;
            gSndGsmDataBase = gSndGsmTableAddr = fn->rom_to_pi(file);
            block = fn->malloc(4, 0);
            if (block == NULL) {
                return 0;
            }
            snd_dma_read_wait(block, gSndGsmTableAddr, 4);
            gSndGsmStreamCount = *block;
            fn->free(block);
            gSndGsmTable = fn->malloc(gSndGsmStreamCount * 4, 0);
            if (gSndGsmTable == NULL) {
                return 0;
            }
            snd_dma_read_wait(gSndGsmTable, gSndGsmTableAddr + 4, gSndGsmStreamCount * 4);
            gSndGsmTableOwned = 1;
        } else {
            gSndGsmTableAddr = (s32)file;
            gSndGsmDataBase = salHooks.rom_to_pi(rom_addr);
            gSndGsmTable = file + 1;
            gSndGsmStreamCount = *file;
            gSndGsmTableOwned = 0;
        }
        return 1;
    }
    return 0;
}

/* Starts the stream player: both slots cleared, the queue primed; with SND_GSM_KEEP_BUFFERS, two
   buffers allocated through salHooks.malloc. */
void snd_gsm_init(s32 flags) {
    GsmSlot *p;
    s32 i;
    s32 size;

    gSndGsmFlags = flags;
    gSndGsmTable = 0;
    for (i = 0; i < 2; i++) {
        p = &gSndGsmSlots[i];
        snd_gsm_slot_init(p, 0, 0, 0, 0);
        if (gSndHalfFrameRate != 0) {
            p->frames_per_fill <<= 1;
        }
        p->state = 0;
    }
    osCreateMesgQueue(&gSndGsmLock, &gSndGsmLockMsg, 1);
    osSendMesg(&gSndGsmLock, NULL, 0);
    if (gSndGsmFlags & SND_GSM_KEEP_BUFFERS) {
        size = sndStreamAllocLength(0x10E0);
        for (i = 0; i < 2; i++) {
            gSndGsmBuffers[i] = (s32)salHooks.malloc(size, 0);
            osInvalDCache((void *)gSndGsmBuffers[i], size);
        }
    }
    gSndFrameHook = snd_gsm_update;
    gSndGsmReady = 1;
    gSndGsmNextHandle = 0;
}

/* Stops the stream player: both slots stopped and waited for, then the buffers freed. */
void snd_gsm_quit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        snd_gsm_stop_slot(i);
    }
    do {
        for (j = 0; j < 2; j++) {
            if (gSndGsmSlots[j].state != 0) {
                break;
            }
        }
    } while (j != 2);
    gSndGsmReady = 0;
    hwDisableIrq();
    gSndFrameHook = NULL;
    snd_dma_remove_hook();
    hwEnableIrq();
    if (gSndGsmTable != 0 && gSndGsmTableOwned != 0) {
        salHooks.free(gSndGsmTable);
    }
    if (gSndGsmFlags & SND_GSM_KEEP_BUFFERS) {
        for (i = 0; i < 2; i++) {
            salHooks.free(gSndGsmBuffers[i]);
        }
    }
}

s32 snd_gsm_stop(s32 handle) {
    GsmSlot *p;
    u32 i;

    if (handle != -1) {
        i = 0;
        if (gSndGsmReady != 0) {
            p = gSndGsmSlots;
        next:
            if (p->state == 0 || p->handle != handle) {
                i++;
                p++;
                if (i >= 2) {
                    i = -1;
                } else {
                    goto next;
                }
            }
            if (i != -1) {
                snd_gsm_stop_slot(i);
                return 1;
            }
        }
    }
    return 0;
}

/* Returns 1 while the voice that has this handle still plays. */
s32 snd_gsm_is_playing(s32 handle) {
    if (gSndGsmReady != 0) {
        handle = snd_gsm_find_busy_slot(handle);
        if (handle == -1) {
            return 0;
        }
        return gSndGsmSlots[handle].state != 0;
    }
    return 0;
}

/* waits until neither slot is busy; nothing calls it */
void snd_gsm_wait_idle(void) {
    s32 i;

    do {
        for (i = 0; i < 2; i++) {
            if (gSndGsmSlots[i].state != 0) {
                break;
            }
        }
    } while (i != 2);
}

u8 snd_gsm_stream_fill(u16 *buffer1, s32 len1, u16 *buffer2, s32 len2, s32 slot) {
    GsmSlot *p;
    s32 n;

    if (gSndGsmReady != 0) {
        p = &gSndGsmSlots[slot];
        n = len1 + len2;
        snd_gsm_slot_consume(p, n);
        p->samples_played += n;
    }
    return 0;
}

void snd_gsm_rom_read(s32 src, s32 dst, s32 len, void *mq) {
    snd_dma_read_async(dst, src, len);
    osSendMesg(mq, 0, 1);
}
