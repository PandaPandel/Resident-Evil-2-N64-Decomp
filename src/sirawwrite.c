/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): sirawwrite.c from lib/ultralib, function body
   unchanged. Its assert names the file: __FILE__ is ultralib's, as its
   Makefile compiles it. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/siint.h"
#include "assert.h"
#include "include_asm.h"

/* sirawwrite.c */
#line 1 "sirawwrite.c"

// Adjust line numbers to match assert
#if BUILD_VERSION < VERSION_J
#line 46
#endif

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

s32 __osSiRawWriteIo(u32 devAddr, u32 data) {
    assert((devAddr & 0x3) == 0);

    if (__osSiDeviceBusy()) {
        return -1;
    }

    IO_WRITE(devAddr, data);
    return 0;
}
