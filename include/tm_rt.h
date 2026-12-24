#ifndef TM_RT_H
#define TM_RT_H

/* Included by 17 of the game's source files: each has this string, which nothing reads, as the first of its
   constants. The compiler writes a static inline's strings where the inline is defined, called or not, and no file
   calls this one. */
#include "boot_api.h"

// FAKE: only the string survives, so the function's name, arguments and test are a guess from its text
static inline void tm_rt_check(u32 a, u32 b) {
    if (a != b) {
        osSyncPrintf("TM_RT: Warning: %x vs %x\n", a, b);
    }
}

#endif
