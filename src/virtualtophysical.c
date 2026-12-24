/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): virtualtophysical.c from lib/ultralib, function
   body unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PR/R4300.h"
#include "PRinternal/osint.h"
#include "include_asm.h"

/* virtualtophysical.c */
u32 osVirtualToPhysical(void* addr) {
    if (IS_KSEG0(addr)) {
        return K0_TO_PHYS(addr);
    } else if (IS_KSEG1(addr)) {
        return K1_TO_PHYS(addr);
    } else {
        return __osProbeTLB(addr);
    }
}
