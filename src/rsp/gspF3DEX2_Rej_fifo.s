/* gspF3DEX2_Rej_fifo, Nintendo's F3DEX2 graphics microcode, the build that rejects a triangle leaving the
 * screen instead of clipping it, FIFO. Its data says "RSP Gfx ucode F3DEX.Rej   fifo 2.06  Yoshitaka
 * Yasumoto 1998 Nintendo.". The game's main list runs on it: gfx.cpp's gfx_build_task1_dl loads it after
 * S2DEX2 (gSPLoadUcode), and gfx_build_task2_dl starts with it. It is the SDK's own binary object, not the
 * game's code, so it is kept as named binaries cut from the ROM by splat, as other N64 decompilations
 * keep their microcode.
 *   .text   0x8001F7C0, 0x1190 bytes: what the RSP runs.
 *   .data   0x800BC5D0, 0x410 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspF3DEX2_Rej_fifo. */

.include "macro.inc"

.section .text, "ax"

glabel gspF3DEX2_Rej_fifoTextStart
.incbin "assets/rsp/gspF3DEX2_Rej_fifo.textbin.bin"
endlabel gspF3DEX2_Rej_fifoTextStart

.globl gspF3DEX2_Rej_fifoTextEnd
gspF3DEX2_Rej_fifoTextEnd:

.section .rodata, "a"

dlabel gspF3DEX2_Rej_fifoDataStart
.incbin "assets/rsp/gspF3DEX2_Rej_fifo.rodatabin.bin"
enddlabel gspF3DEX2_Rej_fifoDataStart

.globl gspF3DEX2_Rej_fifoDataEnd
gspF3DEX2_Rej_fifoDataEnd:
