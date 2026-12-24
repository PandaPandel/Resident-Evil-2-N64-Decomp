#include "common.h"
#include "main.h"
#include "mpeg2dec.h"

/* A heap of 0x25800-byte banks. */
s32 gMovieHeapBanks[1]; /* each bank's start */
u32 gMovieHeapUsed;     /* bytes used of the current bank */
s32 gMovieHeapBank;     /* the current bank */

void *movie_heap_alloc(u32 size) {
    s32 ptr;

    if (size & 0x3F) {
        size = (size + 0x40) & ~0xBF;
    }
    if (size + gMovieHeapUsed > 0x25800) {
        gMovieHeapUsed = 0;
        gMovieHeapBank++;
    }
    ptr = gMovieHeapBanks[gMovieHeapBank] + gMovieHeapUsed;
    gMovieHeapUsed += size;
    return (void *) ptr; /* the bank bases are kept as words (movie_heap_reset rounds them) */
}

void movie_heap_unused_stub(void) {

}

/* the heap reset: no bytes used, bank 0 at gDepthBuffer, each bank base rounded up to 64 */
void movie_heap_reset(void) {
    s32 base;
    s32 r;
    u32 i;

    gMovieHeapUsed = 0;
    gMovieHeapBank = 0;
    gMovieHeapBanks[0] = gDepthBuffer;
    for (i = 0; i < 1; i++) {
        base = gMovieHeapBanks[i];
        r = base & 0x3F;

        if (r != 0) {
            base += 0x40 - r;
        }
        gMovieHeapBanks[i] = base;
    }
}
