#include "common.h"
#include "boot.h"

s32 gBootHeapBase;
static s32 gBootHeapTop;
static s32 gBootHeapBaseCopy;
static BootBlock gBootHeapBlocks[128]; /* gBootHeapBlockCount of them */
static s32 gBootHeapEnd; /* the heap's end, as gBootHeapTop */
static s32 gBootHeapBlockCount;

/* boot's allocator, behind zlib's zcalloc/zcfree (zutil.c): blocks taken from a heap
   (gBootHeapTop) and recorded in gBootHeapBlocks, a freed block reused by the next request it fits */
void boot_heap_init(s32 start) {
    gBootHeapBase = start;
    gBootHeapBaseCopy = start;
    gBootHeapBlockCount = 0;
    gBootHeapTop = start;
}

/* a block of size bytes (rounded up to 8 when not a multiple of 4): a freed one it fits, else new heap. */
s32 boot_heap_alloc(s32 size) {
    u32 i;

    if (size & 3) {
        size = (size + 7) & ~7;
    }
    for (i = 0; i < gBootHeapBlockCount; i++) {
        if (gBootHeapBlocks[i].used == 0 && gBootHeapBlocks[i].size >= size) {
            gBootHeapBlocks[i].used = 1;
            if (i == gBootHeapBlockCount - 1) {
                gBootHeapBlocks[i].size = size;
            }
            return gBootHeapBlocks[i].ptr;
        }
    }
    gBootHeapBlocks[gBootHeapBlockCount].ptr = gBootHeapTop;
    gBootHeapBlocks[gBootHeapBlockCount].size = size;
    gBootHeapBlocks[gBootHeapBlockCount].used = 1;
    i = gBootHeapBlockCount++;
    gBootHeapTop += size;
    gBootHeapEnd = gBootHeapTop;
    return gBootHeapBlocks[i].ptr;
}

void boot_heap_free(s32 ptr) {
    u32 i;

    for (i = 0; i < gBootHeapBlockCount; i++) {
        if (ptr == gBootHeapBlocks[i].ptr) {
            gBootHeapBlocks[i].used = 0;
            if (i == gBootHeapBlockCount) { /* never true: the game's own test (count, not count - 1) */
                gBootHeapBlockCount = i - 1;
            }
            return;
        }
    }
}

void boot_unused_stub1(void) {

}
