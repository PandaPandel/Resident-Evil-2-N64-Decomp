/* gspS2DEX2_fifo, Nintendo's S2DEX2 sprite microcode, FIFO build. Its data says "RSP Gfx ucode S2DEX
 * fifo 2.06  Yoshitaka Yasumoto 1998 Nintendo.". gfx.cpp's tasks start with it: it draws the background
 * pictures. It is the SDK's own binary object, not the game's code, so it is kept as named binaries cut from
 * the ROM by splat, as other N64 decompilations keep their microcode.
 *   .text   0x8001B740, 0x18C0 bytes: what the RSP runs.
 *   .data   0x800BB620, 0x390 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspS2DEX2_fifo. */

.include "macro.inc"

.section .text, "ax"

glabel gspS2DEX2_fifoTextStart
.incbin "assets/rsp/gspS2DEX2_fifo.textbin.bin"
endlabel gspS2DEX2_fifoTextStart

.globl gspS2DEX2_fifoTextEnd
gspS2DEX2_fifoTextEnd:

.section .rodata, "a"

dlabel gspS2DEX2_fifoDataStart
.incbin "assets/rsp/gspS2DEX2_fifo.rodatabin.bin"
enddlabel gspS2DEX2_fifoDataStart

.globl gspS2DEX2_fifoDataEnd
gspS2DEX2_fifoDataEnd:
