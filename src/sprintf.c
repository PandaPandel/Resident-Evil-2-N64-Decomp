/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): sprintf.c from lib/ultralib, sprintf's body
   unchanged. */
#include "ultra_names.h"
#include "xstdio.h"
#include "string.h"
#include "os.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.23 $"

/* sprintf.c */
static void* proutSprintf(void* s, const char* buf, size_t n);

int sprintf(char* s, const char* fmt, ...) {
    int ans;
    va_list ap;
    va_start(ap, fmt);
    ans = _Printf(proutSprintf, s, fmt, ap);
    if (ans >= 0) {
        s[ans] = 0;
    }
    return ans;
}

/* proutSprintf: ultralib's `return (char*)memcpy(s, buf, n) + n;` returns memcpy's result plus n;
   2.0D's adds n to s itself (the game keeps s in $s1 across the call), so its body differs */
static void* proutSprintf(void* s, const char* buf, size_t n) {
    memcpy(s, buf, n);
    return (char*)s + n;
}
