#include "common.h"
#include "gfx.h"
#include "jpeg.h"
#include "main.h"

void jpeg_memset(void *dst, s8 fill, s32 len) {
    s32 i;
    s8 *p;

    i = len - 1;
    if (len != 0) {
        do {
            p = (s8 *) dst + i;
            i -= 1;
            *p = fill;
        } while (i != -1);
    }
}

s32 gJpegHeapUsed;

s32 jpeg_heap_alloc(s32 size) {
    s32 block;

    if (gIsDrawingToFrameBuffer0 != 0) {
        block = gJpegHeapUsed + gBgDepthImage;
    } else {
        block = gJpegHeapUsed + gSecondFramebuffer;
    }
    gJpegHeapUsed += size;
    return block;
}

/*
 * IJG JPEG library v5's system-dependent memory routines, in the game's version: modelled on
 * jmemansi.c, with jpeg_heap_alloc for malloc (it hands out the memory of the depth picture or of the second frame
 * buffer) and nothing ever freed.
 * Copyright (C) 1992-1994, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software, changed: see LICENSES/ijg/CHANGES.
 * For conditions of distribution and use, see the accompanying README file (LICENSES/ijg/README).
 */

/* jpeg_get_small */
GLOBAL void *
jpeg_get_small (j_common_ptr cinfo, size_t sizeofobject)
{
  return (void *) jpeg_heap_alloc(sizeofobject);
}

/* jpeg_free_small */
GLOBAL void
jpeg_free_small (j_common_ptr cinfo, void * object, size_t sizeofobject)
{
}

/* jpeg_get_large */
GLOBAL void FAR *
jpeg_get_large (j_common_ptr cinfo, size_t sizeofobject)
{
  return (void FAR *) jpeg_heap_alloc(sizeofobject);
}

/* jpeg_free_large */
GLOBAL void
jpeg_free_large (j_common_ptr cinfo, void FAR * object, size_t sizeofobject)
{
}

/* jpeg_mem_available */
GLOBAL long
jpeg_mem_available (j_common_ptr cinfo, long min_bytes_needed,
		    long max_bytes_needed, long already_allocated)
{
  return cinfo->mem->max_memory_to_use - already_allocated;
}

/* jpeg_open_backing_store */
GLOBAL void
jpeg_open_backing_store (j_common_ptr cinfo, backing_store_ptr info,
			 long total_bytes_needed)
{
}

#define DEFAULT_MAX_MEM		1000000L /* default: one megabyte */

/* jpeg_mem_init */
GLOBAL long
jpeg_mem_init (j_common_ptr cinfo)
{
  gJpegHeapUsed = 0;	/* empty the game's heap */
  return DEFAULT_MAX_MEM;	/* default for max_memory_to_use */
}

/* jpeg_mem_term */
GLOBAL void
jpeg_mem_term (j_common_ptr cinfo)
{
  /* no work */
}
