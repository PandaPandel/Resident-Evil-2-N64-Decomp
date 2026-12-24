/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): si.c from lib/ultralib, function body unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/siint.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/* si.c */
int __osSiDeviceBusy(void) {
    register u32 stat = IO_READ(SI_STATUS_REG);

    if (stat & (SI_STATUS_DMA_BUSY | SI_STATUS_RD_BUSY)) {
        return TRUE;
    } else {
        return FALSE;
    }
}
