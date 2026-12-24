/* zlib 1.0.4's zutil.c as the game built it (toolchains.txt: zutil), altered: calloc and free are boot's allocator;
   zlib_version is a variable, as in 1.0-pre, not the function zlibVersion; z_error, the zmem functions and the
   allocators of other compilers are left out; boot_unused_stub2, an empty function, is added. */
/* zutil.c -- target dependent utility functions for the compression library
 * Copyright (C) 1995-1996 Jean-loup Gailly.
 * For conditions of distribution and use, see copyright notice in zlib.h (LICENSES/zlib)
 */
#include <string.h>
#include "zlib.h"
#include "common.h"
#include "boot_api.h"
#include "boot.h"

const char *zlib_version = ZLIB_VERSION;

const char *z_errmsg[10] = {
    "need dictionary",      /* Z_NEED_DICT       2  */
    "stream end",           /* Z_STREAM_END      1  */
    "",                     /* Z_OK              0  */
    "file error",           /* Z_ERRNO         (-1) */
    "stream error",         /* Z_STREAM_ERROR  (-2) */
    "data error",           /* Z_DATA_ERROR    (-3) */
    "insufficient memory",  /* Z_MEM_ERROR     (-4) */
    "buffer error",         /* Z_BUF_ERROR     (-5) */
    "incompatible version", /* Z_VERSION_ERROR (-6) */
    "",
};

void boot_unused_stub2(void) {

}

void *zcalloc(void *opaque, unsigned items, unsigned size) {
    if (opaque) {
        items += size - size; /* make compiler happy */
    }
    return (void *)boot_heap_alloc(items * size);
}

void zcfree(s32 opaque, s32 ptr) {
    boot_heap_free(ptr);
}
