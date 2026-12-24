/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): vigetcurrcontext.c from lib/ultralib, function bodies unchanged. */
#include "ultra_names.h"
#include "PR/os_internal.h"
#include "PRinternal/viint.h"

__OSViContext* __osViGetCurrentContext(void) {
    return __osViCurr;
}
