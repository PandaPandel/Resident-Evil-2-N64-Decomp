/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): yieldthread.c from lib/ultralib, function body
   unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/osint.h"
#include "include_asm.h"

/* yieldthread.c */
void osYieldThread(void) {
    register u32 saveMask = __osDisableInt();

    __osRunningThread->state = OS_STATE_RUNNABLE;
    __osEnqueueAndYield(&__osRunQueue);
    __osRestoreInt(saveMask);
}
