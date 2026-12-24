/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): assert.c from lib/ultralib, function bodies unchanged. */
#include "ultra_names.h"
#include "assert.h"
#include "os.h"
#include "PRinternal/osint.h"
#include "../lib/ultralib/src/debug/osint_debug.h"

#line 1 "assert.c"
void __assertBreak(void);

void __assert(const char* exp, const char* filename, int line) {
#ifndef _FINALROM
    osSyncPrintf("\nASSERTION FAULT: %s, %d: \"%s\"\n", filename, line, exp);
    __assertBreak; // Doesn't actually do anything, but is needed for matching
#endif
}
