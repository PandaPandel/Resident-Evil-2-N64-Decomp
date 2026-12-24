/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): thread.c from lib/ultralib, function body
   unchanged; its variables (__osThreadTail, __osRunQueue, __osActiveQueue, __osRunningThread,
   __osFaultedThread) live in boot's data. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/osint.h"
#include "include_asm.h"

/* thread.c */
struct __osThreadTail __osThreadTail = { NULL, -1 };
OSThread *__osRunQueue = (OSThread *) &__osThreadTail;
OSThread *__osActiveQueue = (OSThread *) &__osThreadTail;
OSThread *__osRunningThread = NULL;
OSThread *__osFaultedThread = NULL;

void __osDequeueThread(register OSThread** queue, register OSThread* t) {
    register OSThread* pred;
    register OSThread* succ;

    pred = (OSThread*)queue;
    succ = pred->next;

    while (succ != NULL) {
        if (succ == t) {
            pred->next = t->next;
#ifdef _DEBUG
            t->next = NULL;
#endif
            return;
        }
        pred = succ;
        succ = pred->next;
    }
}
