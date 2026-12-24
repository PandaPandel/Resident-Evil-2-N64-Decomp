/* The game's inflater around zlib: a z_stream with an input buffer of its own (Inflater, inflater.h). */
#include "zlib.h"
#include "common.h"
#include "boot_api.h"
#include "inflater.h"
#include "main.h"
#include "monitor.h"
#include "room.h"
#include "sched.h"
#include "boot.h"

/* where the next inflater's memory starts; 0: gBgDepthImage */
volatile s32 gBootHeapStart = 0;

extern "C++" {

Inflater::Inflater() {
    z.zalloc = Z_NULL;
    z.zfree = Z_NULL;
    z.opaque = Z_NULL;
    if (gBootHeapStart == 0) {
        gBootHeapStart = gBgDepthImage;
    }
    boot_heap_init(gBootHeapStart);
    in_buf = (u8 *) boot_heap_alloc(0x8000);
}

Inflater::Inflater(s32 heap) {
    z.zalloc = Z_NULL;
    z.zfree = Z_NULL;
    z.opaque = Z_NULL;
    boot_heap_init(heap);
    in_buf = (u8 *) boot_heap_alloc(0x8000);
}

Inflater::~Inflater() {
    boot_heap_free((s32) in_buf);
}

/* Inflates src_size bytes from the source src into dst and returns how many it wrote; an error traps.
   While the door scene runs it gives the processor up for a frame when asked (gSchedYieldRequested). */
s32 Inflater::inflate_all(s32 src, void *dst, s32 src_size) {
    this->src = src;
    this->dst = (u8 *) dst;
    z.avail_out = 0x8000;
    result = 0;
    z.avail_in = 0;
    stop = 0;
    this->src_size = src_size;
    src_left = src_size;
    z.next_out = this->dst;
    inflateInit(&z);
    for (;;) {
        if (gIsDoorSceneActive != 0 && gSchedYieldRequested > 0) {
            Task_sleep(1);
            gSchedYieldRequested = 0;
        }
        if (stop != 0 || fill_input() == 0) {
            break;
        }
        result = inflate(&z, Z_NO_FLUSH);
        drain_output();
        if (result != 0) {
            break;
        }
    }
    while (stop == 0) {
        result = inflate(&z, Z_FINISH);
        if (drain_output() == 0 || result != 0) {
            break;
        }
    }
    inflateEnd(&z);
    if (stop == 0 && (u32)result < 2) {
        result = 0;
    }
    if (result != 0) {
        BOOT_TRAP();
    }
    return z.total_out;
}

/* Refills the input from the source, 0x8000 bytes at a time: a source address with 0x30000000
   set is read through dma_read_rom_args_swapped, any other is copied; returns avail_in */
s32 Inflater::fill_input() {
    u32 n;

    if (z.avail_in == 0) {
        z.next_in = in_buf;
        if ((u32)src_left > 0x8000) {
            if (src & 0x30000000) {
                dma_read_rom_args_swapped(src, in_buf, 0x8000);
            } else {
                memcpy(in_buf, (u8 *) src, 0x8000);
            }
            z.avail_in = 0x8000;
            src += 0x8000;
            src_left -= 0x8000;
        } else {
            n = src_left;
            if (src & 0x30000000) {
                dma_read_rom_args_swapped(src, in_buf, n + (n & 1));
            } else {
                memcpy(in_buf, (u8 *) src, n + (n & 1));
            }
            z.avail_in = src_left;
            src += src_left;
            src_left = 0;
        }
    }
    return z.avail_in;
}

/* How many bytes zlib wrote since the last call; moves next_out past them */
s32 Inflater::drain_output() {
    s32 drained;

    drained = 0x8000 - z.avail_out;
    if (drained != 0) {
        z.avail_out = 0x8000;
        dst += drained;
        z.next_out = dst;
    }
    return drained;
}

} /* extern "C++" */
