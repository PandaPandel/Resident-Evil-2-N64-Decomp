/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): spsetstat.c from lib/ultralib, function bodies unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PR/rcp.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

void __osSpSetStatus(u32 data) {
    IO_WRITE(SP_STATUS_REG, data);
}
