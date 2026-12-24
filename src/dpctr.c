/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): dpctr.c from lib/ultralib, function body
   unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PR/rcp.h"
#include "include_asm.h"

/* dpctr.c */
void osDpGetCounters(u32* array) {
    *array++ = IO_READ(DPC_CLOCK_REG);
    *array++ = IO_READ(DPC_BUFBUSY_REG);
    *array++ = IO_READ(DPC_PIPEBUSY_REG);
    *array++ = IO_READ(DPC_TMEM_REG);
}
