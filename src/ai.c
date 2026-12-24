/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): ai.c from lib/ultralib, function body unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PR/rcp.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/* ai.c */
s32 __osAiDeviceBusy(void) {
    register s32 status = IO_READ(AI_STATUS_REG);

    if (status & AI_STATUS_FIFO_FULL) {
        return TRUE;
    } else {
        return FALSE;
    }
}
