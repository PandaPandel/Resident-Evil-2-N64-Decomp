/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): getthreadpri.c from lib/ultralib, function body
   unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/osint.h"
#include "include_asm.h"

/* getthreadpri.c */
OSPri osGetThreadPri(OSThread* thread) {
    if (thread == NULL) {
        thread = __osRunningThread;
    }

    return thread->priority;
}
