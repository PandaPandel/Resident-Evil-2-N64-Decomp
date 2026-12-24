/* libultra 2.0D (KMC GCC 2.7.2, toolchains.txt): aisetfreq.c from lib/ultralib, function body
   unchanged. Its rodata is the 2^32 double of the unsigned conversion. */
#include "ultra_names.h"
#include "PR/rcp.h"
#include "PR/ultraerror.h"
#include "PRinternal/osint.h"

// TODO: not sure if this should be here
extern s32 osViClock;

// TODO: this comes from a header
#ident "$Revision: 1.17 $"

/* aisetfreq.c */
s32 osAiSetFrequency(u32 frequency) {
    register unsigned int dacRate;
    register unsigned char bitRate;
    register float f;

    f = osViClock / (float)frequency + .5f;
    dacRate = f;

    if (dacRate < AI_MIN_DAC_RATE) {
        return -1;
    }

    bitRate = dacRate / 66;

    if (bitRate > AI_MAX_BIT_RATE) {
        bitRate = AI_MAX_BIT_RATE;
    }

    IO_WRITE(AI_DACRATE_REG, dacRate - 1);
    IO_WRITE(AI_BITRATE_REG, bitRate - 1);
#if BUILD_VERSION < VERSION_J
    IO_WRITE(AI_CONTROL_REG, AI_CONTROL_DMA_ON);
#endif
    return osViClock / (s32)dacRate;
}
