/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): resetglobalintmask.c from lib/ultralib, function
   body unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "include_asm.h"

/* resetglobalintmask.c */
void __osResetGlobalIntMask(OSHWIntr mask) {
    register u32 saveMask = __osDisableInt();

    __OSGlobalIntMask &= ~(mask & ~OS_IM_RCP);

    __osRestoreInt(saveMask);
}
