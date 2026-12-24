#include "common.h"
#include "boot_api.h"
#include "gfx.h"
#include "main.h"
#include "musyx.h"
#include "sched.h"

s32 rom_to_pi_addr(s32 rom_addr);
void *heap_alloc(s32 size, u16 tag);
void heap_free(void *block);

SND_HOOKS gHeapSndHooks = {
    sched_set_slot4_task,
    sched_wait_slot4_done,
    (s32 (*)(void (*)(void)))sched_set_slot4_callback,
    sched_clear_slot4_callback,
    dma_job_start,
    rom_to_pi_addr,
    heap_alloc,
    heap_free,
};

HeapBlock *gHeapFirstBlock;

s32 rom_to_pi_addr(s32 rom_addr) {
    return (rom_addr & 0x0FFFFFFF) | 0xB0000000;
}

/* Takes a block of size bytes (rounded up to 16) from the heap at gHeapFirstBlock: the last free
   block big enough, split when at least 0x20 bytes would be left. With none free, it stops the game. */
void *heap_alloc(s32 size, u16 tag) {
    HeapBlock *ret = NULL;
    HeapBlock *found;
    HeapBlock *b;
    HeapBlock *rest;
    s32 mask;
    u32 have;

    if (size != 0) {
        mask = __osDisableInt();
        size = (size + 15) & ~15;
        b = gHeapFirstBlock;
        found = ret;
        while (!(b->state & HEAP_END)) {
            if ((b->state & HEAP_FREE) && (u32) b->size >= size) {
                found = b;
            }
            b = (HeapBlock *) ((u8 *) b + b->size + 0x10);
        }
        if (found != NULL) {
            ret = found + 1;
            have = found->size;
            found->state = HEAP_USED;
            found->tag = tag;
            if (size != have) {
                rest = (HeapBlock *) ((u8 *) ret + size);
                if (have - size >= 0x20) {
                    rest->state = HEAP_FREE;
                    rest->size = found->size - size - 0x10;
                    found->size = size;
                }
            }
        } else {
            __osRestoreInt(mask);
            __asm__ volatile("break 1,7");
        }
        __osRestoreInt(mask);
    }
    return ret;
}

/* Would free block, the header of a block of the heap at gHeapFirstBlock, and merge it with its free neighbours.
   But the callers pass what heap_alloc returned, the address after the header, so no block ever compares equal and
   nothing is freed. */
void heap_free(void *block) {
    HeapBlock *b = gHeapFirstBlock;
    HeapBlock *prev = NULL;
    HeapBlock *next;

    while (!(b->state & HEAP_END)) {
        next = (HeapBlock *)((u8 *)b + b->size + 0x10);
        if ((b->state & HEAP_USED) && block == b) {
            b->state = HEAP_FREE;
            if (next->state & HEAP_FREE) {
                b->size += 0x10 + next->size;
            }
            if (prev != NULL && (prev->state & HEAP_FREE)) {
                prev->size += 0x10 + b->size;
            }
            return;
        }
        prev = b;
        b = next;
    }
}

/* Makes the heap at gHeapFirstBlock: one free block of size - 0x20, then the end block. */
void heap_init(HeapBlock *heap, s32 size) {
    HeapBlock *end;

    gHeapFirstBlock = heap;
    heap->state = HEAP_FREE;
    heap->tag = 0;
    heap->size = size - 0x20;
    end = (HeapBlock *)((u8 *)heap + size);
    end[-1].state = HEAP_END;
    end[-1].tag = 0;
    end[-1].size = 0;
}

void heap_init_for_sound(void) {
    s32 *p = &gSndHeap;

    *p = topmem_alloc(0x50000);
    heap_init((void *)*p, 0x50000);
    sndSetHooks(&gHeapSndHooks);
}
