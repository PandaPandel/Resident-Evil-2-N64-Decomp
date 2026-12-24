#ifndef RSP_H
#define RSP_H

#include "common.h"

/* The RSP programs that are not Nintendo's (src/rsp/); PR/ucode.h and PR/gs2dex.h declare the others. */
extern u64 movieConvert16TextStart[];
extern u64 movieConvert32TextStart[];
extern u64 movieCopy16TextStart[];
extern u64 movieCopy32TextStart[];
extern u64 imageScaleTextStart[];
extern u64 sndMixerTextStart[], sndMixerDataStart[];

#endif
