#include "common.h"
#include "boot_api.h"
#include "main.h"
#include "musyx.h"
#include "devmenu.h"
#include "stacks.h"

s32 gDmaInPieces = 1; /* nonzero: DMA in pieces */
u32 gDmaPieceSize = 0x1000; /* the piece size */
s32 gDmaInFlightCount; /* DMAs in flight */
s32 gDmaInFlightMax; /* the most ever in flight */
OSThread gDmaThread; /* dma_thread_main */
DmaJob gDmaJob;
OSMesgQueue gPiManagerQueue; /* the PI manager's */
OSMesg gPiManagerMesgs[8];
OSMesgQueue gDmaReadDoneQueue; /* dma_read_rom waits here for its piece */
OSMesg gDmaReadDoneMesgs[8];
OSMesgQueue gDmaQueue; /* the thread's: the PI says a transfer is done */
OSMesg gDmaMesgs[10];

static OSIoMesg gDmaIoMesg;

/* Starts the job's next piece (gDmaQueue hears when it is done); 0 when none is left. */
s32 dma_job_next_piece(void) {
    if (gDmaJob.num_started < gDmaJob.num_pieces) {
        gDmaJob.num_started++;
        osPiStartDma(&gDmaIoMesg, 0, 0, gDmaJob.pieces[gDmaJob.num_started - 1].devAddr,
                     gDmaJob.pieces[gDmaJob.num_started - 1].dramAddr,
                     gDmaJob.pieces[gDmaJob.num_started - 1].size, &gDmaQueue);
        return 1;
    }
    return 0;
}

/* A thread: waits on gDmaQueue and runs the gDmaJob job a step at a time. */
void dma_thread_main(void *arg) {
    osCreateMesgQueue(&gDmaReadDoneQueue, gDmaReadDoneMesgs, 8);
    osCreateMesgQueue(&gDmaQueue, gDmaMesgs, 10);
    gDmaJob.busy = 0;
    for (;;) {
        osRecvMesg(&gDmaQueue, 0, 1);
        if (gDmaJob.busy != 0) {
            if (!(u8)dma_job_next_piece()) {
                gDmaJob.busy = 0;
                osSendMesg((OSMesgQueue *)gDmaJob.done_queue, 0, 1);
            }
        } else {
            osSendMesg(&gDmaReadDoneQueue, 0, 1);
        }
    }
}

s32 dma_job_start(DmaPiece *pieces, s32 num_pieces, s32 done_queue) {
    if (num_pieces != 0) {
        gDmaJob.pieces = pieces;
        gDmaJob.num_pieces = num_pieces;
        gDmaJob.done_queue = done_queue;
        gDmaJob.num_started = 0;
        gDmaJob.busy = 1;
        dma_job_next_piece();
    }
    return 1;
}

void dma_read_rom(void *dst, s32 rom, s32 size) {
    OSIoMesg mb;
    s32 mask;
    u32 done;
    u32 n;

    mask = __osDisableInt();
    gDmaInFlightCount++;
    if (gDmaInFlightMax < gDmaInFlightCount) {
        gDmaInFlightMax = gDmaInFlightCount;
    }
    __osRestoreInt(mask);
    osWritebackDCache(dst, size);
    done = 0;
    if (gDmaInPieces != 0) {
        do {
            n = size - done;
            if (n > gDmaPieceSize) {
                n = gDmaPieceSize;
            }
            osPiStartDma(&mb, 0, 0, rom + done, (u8 *)dst + done, n, &gDmaQueue);
            osRecvMesg(&gDmaReadDoneQueue, 0, 1);
            done += n;
        } while (done != size);
    } else {
        osPiStartDma(&mb, 0, 0, rom, dst, size, &gDmaQueue);
        osRecvMesg(&gDmaReadDoneQueue, 0, 1);
    }
    osInvalDCache(dst, size);
    osYieldThread();
    mask = __osDisableInt();
    gDmaInFlightCount--;
    __osRestoreInt(mask);
}

/* dma_read_rom(dst, rom, size), arguments in the order the boot loader keeps them. */
void dma_read_rom_args_swapped(s32 rom, void *dst, s32 size) {
    dma_read_rom(dst, rom, size);
}

void dma_start_thread(void) {
    osCreatePiManager(0x96, &gPiManagerQueue, gPiManagerMesgs, 8);
    osCreateThread(&gDmaThread, 9, &dma_thread_main, 0, STACK_TOP(gDmaThreadStack), 0x3C);
    osStartThread(&gDmaThread);
}
