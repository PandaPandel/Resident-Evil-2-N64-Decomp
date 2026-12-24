/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): epirawwrite.c from lib/ultralib, function body
   unchanged. */
#include "ultra_names.h"
#include "PRinternal/piint.h"
#include "PR/ultraerror.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/* epirawwrite.c */
s32 __osEPiRawWriteIo(OSPiHandle* pihandle, u32 devAddr, u32 data) {
    register u32 stat;
    register u32 domain;

#ifdef _DEBUG
    if (devAddr & 0x3) {
        __osError(ERR_OSPIRAWWRITEIO, 1, devAddr);
        return -1;
    }
#endif

    EPI_SYNC(pihandle, stat, domain);
    IO_WRITE(pihandle->baseAddress | devAddr, data);

    return 0;
}
