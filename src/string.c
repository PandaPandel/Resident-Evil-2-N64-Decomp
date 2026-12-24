/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): string.c from lib/ultralib, function bodies
   unchanged. */
#include "ultra_names.h"
#include "PR/ultratypes.h"
#include "string.h"
#include "include_asm.h"

// TODO: this comes from a header
#ident "$Revision: 1.23 $"

/* string.c */
char* strchr(const char* s, int c) {
    const char ch = c;
    while (*s != ch) {
        if (*s == 0) {
            return NULL;
        }
        s++;
    }
    return (char*)s;
}

size_t strlen(const char* s) {
    const char* sc = s;
    while (*sc != 0) {
        sc++;
    }
    return sc - s;
}

void* memcpy(void* s1, const void* s2, size_t n) {
    char* su1 = (char*)s1;
    const char* su2 = (const char*)s2;
    while (n > 0) {
        *su1 = *su2;
        su1++;
        su2++;
        n--;
    }
    return (void*)s1;
}
