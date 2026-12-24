/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): stopthread.c from lib/ultralib, function body
   unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/osint.h"
#include "include_asm.h"

/* stopthread.c */
void osStopThread(OSThread* t) {
    register u32 saveMask = __osDisableInt();
    register u16 state;

    state = (t == NULL) ? OS_STATE_RUNNING: t->state;

    switch (state) {
        case OS_STATE_RUNNING:
            __osRunningThread->state = OS_STATE_STOPPED;
            __osEnqueueAndYield(NULL);
            break;
        case OS_STATE_RUNNABLE:
        case OS_STATE_WAITING:
            t->state = OS_STATE_STOPPED;
            __osDequeueThread(t->queue, t);
            break;
    }

    __osRestoreInt(saveMask);
}
