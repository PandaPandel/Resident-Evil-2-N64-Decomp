#include "common.h"
#include "boot_api.h"
#include "main.h"

u32 gTopMemAlignMode = 1;

s32 gTopMemFreeEnd;

void topmem_set_align_mode(s32 mode) {
    gTopMemAlignMode = mode;
}

s32 topmem_get_align_mode(void) {
    return gTopMemAlignMode;
}

void topmem_reset(void) {
    gTopMemFreeEnd = gTopMemEnd;
}

/* Takes size off gTopMemFreeEnd and aligns it by the gTopMemAlignMode mode, interrupts off. */
int topmem_alloc(s32 size) {
    s32 mask = __osDisableInt();
    s32 ret;

    gTopMemFreeEnd -= size;
    switch (gTopMemAlignMode) {
        case 1:
            gTopMemFreeEnd &= ~3;
            break;
        case 2:
            gTopMemFreeEnd &= ~7;
            break;
        case 3:
            gTopMemFreeEnd &= ~0xE;
            break;
    }
    ret = gTopMemFreeEnd;
    __osRestoreInt(mask);
    return ret;
}

s32 topmem_get_free_size(void) {
    return gTopMemFreeEnd - gTopMemStart;
}

void topmem_free_nop(s32 block) {

}

extern "C++" { /* the operators have C++'s own names */

void *operator new(size_t size) {
    void *block;
    s32 mask;
    s32 bytes;

    bytes = size;
    mask = osSetIntMask(1);
    if (bytes == 0) {
        bytes = 1;
    }
    block = (void *) topmem_alloc(bytes);
    osSetIntMask(mask);
    return block;
}

void *operator new(size_t size, void *p) {
    return p;
}

void operator delete(void *block) {
    s32 mask;

    mask = osSetIntMask(1);
    if (block != NULL) {
        topmem_free_nop((s32) block);
    }
    osSetIntMask(mask);
}

void *operator new[](size_t size) {
    return operator new(size);
}

void operator delete[](void *block) {
    operator delete(block);
}

} /* extern "C++" */

void topmem_unused_stub(void) {

}
