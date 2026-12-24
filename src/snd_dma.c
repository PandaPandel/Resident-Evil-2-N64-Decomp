#include "common.h"
#include "boot_api.h"
#include "musyx.h"
#include "snd.h"

/* The DMA requests queued for snd_dma_flush_requests (address, ROM offset, size). */
typedef struct {
    s32 ram_addr;
    s32 rom_addr;
    s32 size;
} SndDmaRequest;

static volatile u8 gSndDmaRequestCount; /* the count of requests */
static volatile SndDmaRequest gSndDmaRequests[4];
static u8 gSndDmaRequestsSent;
static OSMesgQueue gSndDmaDoneQueue; /* a message queue */
static OSMesg gSndDmaDoneMessage; /* its one message */

/* Moves the queued requests into the list at gSndDmaCmds. The count's ++ is in the last store
   (in a statement of its own: 45 instructions differ). */
void snd_dma_flush_requests(void) {
    u8 i;

    if (gSndDmaRequestsSent != 0) {
        osSendMesg(&gSndDmaDoneQueue, 0, 0);
    }
    if (gSndDmaRequestCount != 0) {
        for (i = 0; i < gSndDmaRequestCount; i++) {
            gSndDmaCmdEnd += 0xC;
            gSndDmaCmdCacheEnd = snd_cache_create_dirty(gSndDmaCmdCacheEnd, gSndDmaCmdEnd);
            gSndDmaCmds[gSndDmaCmdCount].devAddr = gSndDmaRequests[i].rom_addr;
            gSndDmaCmds[gSndDmaCmdCount].size = gSndDmaRequests[i].size;
            gSndDmaCmds[gSndDmaCmdCount++].dramAddr = (void *) gSndDmaRequests[i].ram_addr;
        }
        gSndDmaRequestCount = 0;
        gSndDmaRequestsSent = 1;
    } else {
        gSndDmaRequestsSent = 0;
    }
}

/* Queues a DMA request for snd_dma_flush_requests (at most 4) and waits for it to be taken. */
void snd_dma_read_wait(s32 ram_addr, s32 rom_addr, s32 size) {
    hwDisableIrq();
    if (gSndDmaFrameHook == NULL) {
        osCreateMesgQueue(&gSndDmaDoneQueue, &gSndDmaDoneMessage, 1);
        gSndDmaRequestCount = 0;
        gSndDmaFrameHook = snd_dma_flush_requests;
    }
    if (gSndDmaRequestCount < 4) {
        gSndDmaRequests[gSndDmaRequestCount].ram_addr = ram_addr;
        gSndDmaRequests[gSndDmaRequestCount].rom_addr = rom_addr;
        gSndDmaRequests[gSndDmaRequestCount].size = (size + 0xF) & ~0xF;
        gSndDmaRequestCount++;
        osInvalDCache((void *)ram_addr, size);
        hwEnableIrq();
        osRecvMesg(&gSndDmaDoneQueue, NULL, 1);
        osYieldThread();
        return;
    }
    hwEnableIrq();
}

void snd_dma_init(void) {
    if (gSndDmaFrameHook == NULL) {
        osCreateMesgQueue(&gSndDmaDoneQueue, &gSndDmaDoneMessage, 1);
        gSndDmaRequestCount = 0;
        gSndDmaFrameHook = snd_dma_flush_requests;
    }
}

void snd_dma_remove_hook(void) {
    gSndDmaFrameHook = NULL;
}

/* snd_dma_read_wait without the wait. */
void snd_dma_read_async(s32 ram_addr, s32 rom_addr, s32 size) {
    hwDisableIrq();
    if (gSndDmaFrameHook == NULL) {
        osCreateMesgQueue(&gSndDmaDoneQueue, &gSndDmaDoneMessage, 1);
        gSndDmaRequestCount = 0;
        gSndDmaFrameHook = snd_dma_flush_requests;
    }
    if (gSndDmaRequestCount < 4) {
        gSndDmaRequests[gSndDmaRequestCount].ram_addr = ram_addr;
        gSndDmaRequests[gSndDmaRequestCount].rom_addr = rom_addr;
        gSndDmaRequests[gSndDmaRequestCount].size = (size + 0xF) & ~0xF;
        gSndDmaRequestCount++;
        osInvalDCache((void *)ram_addr, size);
    }
    hwEnableIrq();
}
