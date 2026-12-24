#ifndef COMMON_H
#define COMMON_H

/* The N64 SDK's basic types, as ultratypes.h has them. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef float f32;
typedef double f64;

/* These are ultratypes.h's types, so its guard is taken: libultra's headers (PR/gbi.h for the
   display lists) can then be included after this one. */
#define _ULTRATYPES_H_
/* the game's display lists are F3DEX2's (G_GEOMETRYMODE 0xD9, G_SETOTHERMODE_L 0xE2):
   include "PR/mbi.h" for the GBI macros (it defines _SHIFTL and includes gbi.h) */
#define F3DEX_GBI_2

#ifndef NULL
#define NULL 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

/* SN64 files are assembled by a modern gas (asn64 reproduced), with splat's macro.inc; KMC files
   (libultra, toolchains.txt) by KMC's own gas 2.6, which takes labels.inc (the build passes 0). */
#ifndef INCLUDE_ASM_USE_MACRO_INC
#define INCLUDE_ASM_USE_MACRO_INC 1
#endif
#include "include_asm.h"

#endif
