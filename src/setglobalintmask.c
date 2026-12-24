/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): setglobalintmask.c from lib/ultralib, function
   body unchanged. It stands between setfpccsr.s and setintmask.s, which are assembly in the SDK too. */
#include "ultra_names.h"
#include "PR/os_internal.h"

/* setglobalintmask.c */
void __osSetGlobalIntMask(OSHWIntr mask) {
    register u32 saveMask = __osDisableInt();

    __OSGlobalIntMask |= mask;

    __osRestoreInt(saveMask);
}
