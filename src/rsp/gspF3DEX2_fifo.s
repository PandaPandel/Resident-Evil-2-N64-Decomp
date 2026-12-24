/* gspF3DEX2_fifo, Nintendo's F3DEX2 graphics microcode, FIFO build. Its data says "RSP Gfx ucode F3DEX
 * fifo 2.06  Yoshitaka Yasumoto 1998 Nintendo.". No code in the game names it: it was linked and never used.
 * It is the SDK's own binary object, not the game's code, so it is kept as named binaries cut from the ROM
 * by splat, as other N64 decompilations keep their microcode.
 *   .text   0x8001E430, 0x1390 bytes: what the RSP runs.
 *   .data   0x800BC1B0, 0x420 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspF3DEX2_fifo. */

.include "macro.inc"

.section .text, "ax"

glabel gspF3DEX2_fifoTextStart
.incbin "assets/rsp/gspF3DEX2_fifo.textbin.bin"
endlabel gspF3DEX2_fifoTextStart

.globl gspF3DEX2_fifoTextEnd
gspF3DEX2_fifoTextEnd:

.section .rodata, "a"

dlabel gspF3DEX2_fifoDataStart
.incbin "assets/rsp/gspF3DEX2_fifo.rodatabin.bin"
enddlabel gspF3DEX2_fifoDataStart

.globl gspF3DEX2_fifoDataEnd
gspF3DEX2_fifoDataEnd:
