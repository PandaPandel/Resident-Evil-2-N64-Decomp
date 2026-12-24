/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): pigetstat.c from lib/ultralib, function bodies unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/piint.h"

u32 osPiGetStatus(void) {
    return IO_READ(PI_STATUS_REG);
}
