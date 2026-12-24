/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): spgetstat.c from lib/ultralib, function body
   unchanged. sqrtf follows it: gu/sqrtf.s, source in sqrtf.s. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PR/rcp.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/* spgetstat.c */
u32 __osSpGetStatus(void) {
    return IO_READ(SP_STATUS_REG);
}
