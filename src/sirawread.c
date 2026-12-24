/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): sirawread.c and sirawwrite.c from lib/ultralib,
   function bodies unchanged. Their asserts name the file: __FILE__ is
   ultralib's, as its Makefile compiles it. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "assert.h"
#include "PRinternal/siint.h"
#include "include_asm.h"

/* sirawread.c */
#line 1 "sirawread.c"

// Adjust line numbers to match assert
#if BUILD_VERSION < VERSION_J
#line 45
#endif

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

s32 __osSiRawReadIo(u32 devAddr, u32* data) {
    assert((devAddr & 0x3) == 0);
    assert(data != NULL);

    if (__osSiDeviceBusy()) {
        return -1;
    }

    *data = IO_READ(devAddr);
    return 0;
}
