/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): pigetcmdq.c from lib/ultralib, function bodies unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/piint.h"

OSMesgQueue* osPiGetCmdQueue(void) {
    if (!__osPiDevMgr.active) {
        return NULL;
    } else {
        return __osPiDevMgr.cmdQueue;
    }
}
