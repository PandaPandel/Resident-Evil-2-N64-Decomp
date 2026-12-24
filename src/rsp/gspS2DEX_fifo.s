/* gspS2DEX_fifo, Nintendo's S2DEX sprite microcode, the first generation. Its data says "RSP Gfx ucode
 * S2DEX  1.06 Yoshitaka Yasumoto Nintendo.". No code in the game names it: it was linked and never used. It
 * is the SDK's own binary object, not the game's code, so it is kept as named binaries cut from the ROM by
 * splat, as other N64 decompilations keep their microcode.
 *   .text   0x80019F50, 0x17F0 bytes: what the RSP runs.
 *   .data   0x800BB260, 0x3C0 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspS2DEX_fifo. */

.include "macro.inc"

.section .text, "ax"

glabel gspS2DEX_fifoTextStart
.incbin "assets/rsp/gspS2DEX_fifo.textbin.bin"
endlabel gspS2DEX_fifoTextStart

.globl gspS2DEX_fifoTextEnd
gspS2DEX_fifoTextEnd:

.section .rodata, "a"

dlabel gspS2DEX_fifoDataStart
.incbin "assets/rsp/gspS2DEX_fifo.rodatabin.bin"
enddlabel gspS2DEX_fifoDataStart

.globl gspS2DEX_fifoDataEnd
gspS2DEX_fifoDataEnd:
