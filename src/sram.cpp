#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "main.h"

OSMesgQueue gSramDmaQueue; /* a transfer is done */
OSMesg gSramDmaQueueMsgs[1];
OSPiHandle gSramPiHandle; /* the cartridge's save memory (sram_init_pi_handle) */

extern OSPiHandle *__osPiTable;

void clear_free_ptr_and_checksum(void) {
    G.pFree = 0;
    G.pBs_check_sum = 0;
}

s32 sram_get_flags(SramHeader *header) {
    sram_read_or_format(header);
    return header->flags;
}

void sram_set_flags(SramHeader *header, s32 flags) {
    sram_read_or_format(header);
    header->flags = flags;
    sram_write_verify((s32 *)header);
}

void sram_init_pi_handle(OSPiHandle *handle);

/* Reads the cart's SRAM (0x08000000) into buf; if the magic word is not there, clears buf, writes
   the cleared block with the magic and reads it back: 1 then, -2 if it did not survive. 0 when the
   magic was there from the start. */
s32 sram_read_or_format(void *dst) {
    s32 *buf = dst;
    OSIoMesg mb;
    s32 mask1;
    s32 mask2;
    s32 mask3;

    sram_init_pi_handle(&gSramPiHandle);
    mask1 = osSetIntMask(1);
    osInvalDCache(buf, 0x8000);
    osSetIntMask(mask1);
    mb.hdr.pri = 0;
    mb.hdr.retQueue = &gSramDmaQueue;
    mb.dramAddr = buf;
    mb.devAddr = 0x08000000;
    mb.size = 0x8000;
    osEPiStartDma(&gSramPiHandle, &mb, 0);
    osRecvMesg(&gSramDmaQueue, gSramDmaQueueMsgs, 1);
    if (*buf != 0x42494F32) {
        bzero(buf, 0x8000);
        *buf = 0x42494F32;
        mask2 = osSetIntMask(1);
        osInvalDCache(buf, 0x8000);
        osSetIntMask(mask2);
        mb.hdr.pri = 0;
        mb.hdr.retQueue = &gSramDmaQueue;
        mb.dramAddr = buf;
        mb.devAddr = 0x08000000;
        mb.size = 0x8000;
        osEPiStartDma(&gSramPiHandle, &mb, 1);
        osRecvMesg(&gSramDmaQueue, gSramDmaQueueMsgs, 1);
        bzero(buf, 0x8000);
        mask3 = osSetIntMask(1);
        osInvalDCache(buf, 0x8000);
        osSetIntMask(mask3);
        mb.hdr.pri = 0;
        mb.hdr.retQueue = &gSramDmaQueue;
        mb.dramAddr = buf;
        mb.devAddr = 0x08000000;
        mb.size = 0x8000;
        osEPiStartDma(&gSramPiHandle, &mb, 0);
        osRecvMesg(&gSramDmaQueue, gSramDmaQueueMsgs, 1);
        if (*buf != 0x42494F32) {
            return -2;
        }
        return 1;
    }
    return 0;
}

/* Writes a magic word at buf, writes the 0x8000 bytes to the cart's SRAM (0x08000000) and reads
   them back; 0 when the magic survived, -2 otherwise. */

s32 sram_write_verify(s32 *buf) {
    OSIoMesg mb;
    s32 mask;

    *buf = 0x42494F32;
    sram_init_pi_handle(&gSramPiHandle);
    mask = osSetIntMask(1);
    osInvalDCache(buf, 0x8000);
    osSetIntMask(mask);
    mb.hdr.pri = 0;
    mb.hdr.retQueue = &gSramDmaQueue;
    mb.dramAddr = buf;
    mb.devAddr = 0x08000000;
    mb.size = 0x8000;
    osEPiStartDma(&gSramPiHandle, &mb, 1);
    osRecvMesg(&gSramDmaQueue, gSramDmaQueueMsgs, 1);
    mb.hdr.pri = 0;
    mb.hdr.retQueue = &gSramDmaQueue;
    mb.dramAddr = buf;
    mb.devAddr = 0x08000000;
    mb.size = 0x8000;
    osEPiStartDma(&gSramPiHandle, &mb, 0);
    osRecvMesg(&gSramDmaQueue, gSramDmaQueueMsgs, 1);
    if (*buf != 0x42494F32) {
        return -2;
    }
    return 0;
}

void sram_init_pi_handle(OSPiHandle *handle) {
    s32 mask;

    if (handle->baseAddress != 0xA8000000) {
        osCreateMesgQueue(&gSramDmaQueue, gSramDmaQueueMsgs, 1);
        handle->type = 3;
        handle->latency = 5;
        handle->pulse = 12;
        handle->pageSize = 13;
        handle->relDuration = 2;
        handle->baseAddress = 0xA8000000;
        handle->domain = 1;
        bzero(&handle->transferInfo, sizeof(handle->transferInfo));
        mask = osSetIntMask(1);
        handle->next = __osPiTable;
        __osPiTable = handle;
        osSetIntMask(mask);
    }
}

/* A checksum of len bytes at data (the saves' sum): two sums over alternate halfwords, the
   1-3 tail bytes added big-endian, each sum's carries folded into the other until none are left. */
u32 save_checksum(u16 *data, s32 len) {
    u32 sum = 0;
    s32 n = len / 4 * 2;
    s32 rem = len % 4;
    u32 a = 0;
    u32 b = 0;
    u32 ha;
    u32 hb;
    s32 i;

    for (i = 0; i < n; i += 2) {
        a += data[i];
        b += data[i + 1];
    }
    if (rem > 0) {
        a += ((u8 *)&data[n])[0] << 8;
    }
    if (rem >= 2) {
        a += ((u8 *)&data[n])[1];
    }
    if (rem == 3) {
        b += ((u8 *)&data[n])[2] << 8;
    }
    for (;;) {
        ha = a >> 16;
        hb = b >> 16;
        if (ha == 0 && hb == 0) {
            break;
        }
        a = (a & 0xFFFF) + hb;
        b = (b & 0xFFFF) + ha;
    }
    sum = (a << 16) + b;
    return sum;
}
