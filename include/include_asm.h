/* From splat's templates, changed. Copyright (c) 2021 Ethan Roseman, MIT License: LICENSES/splat */
#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#if !defined(M2CTX) && !defined(PERMUTER)

/* The game's own asm holds data words that decode as MIPS IV (movz/movn), so it is assembled as
   MIPS IV, and the C's mode comes back after it. */
#ifndef INCLUDE_ASM
#if INCLUDE_ASM_USE_MACRO_INC
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__( \
        ".section .text\n" \
        "    .set push\n" \
        "    .set noat\n" \
        "    .set noreorder\n" \
        "    .set mips4\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        "    .set pop\n" \
    )
#else
/* KMC's gas 2.6 (libultra, toolchains.txt) has no .set push/pop; canon.py kmc_inline inlines the
   file. KMC's cc1 itself writes .set reorder/at around each function. */
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__( \
        ".section .text\n" \
        "    .set noat\n" \
        "    .set noreorder\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        "    .set reorder\n" \
        "    .set at\n" \
    )
#endif
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME) \
    __asm__( \
        ".section .rodata\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        ".section .text" \
    )
#endif

#if INCLUDE_ASM_USE_MACRO_INC
__asm__(".include \"include/macro.inc\"\n");
#else
__asm__(".include \"include/labels.inc\"\n");
#endif

#else

#ifndef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME)
#endif
#ifndef INCLUDE_RODATA
#define INCLUDE_RODATA(FOLDER, NAME)
#endif

#endif /* !defined(M2CTX) && !defined(PERMUTER) */

#endif /* INCLUDE_ASM_H */
