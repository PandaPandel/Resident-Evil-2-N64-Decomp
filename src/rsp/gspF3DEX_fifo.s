/* gspF3DEX_fifo, Nintendo's F3DEX graphics microcode, the first generation. Its data says "RSP Gfx ucode
 * F3DEX         1.23 Yoshitaka Yasumoto Nintendo.". Both halves equal sm64's lib/PR/f3dex/F3DEX.bin and
 * F3DEX_data.bin byte for byte. No code in the game names it: it was linked and never used. It is the SDK's
 * own binary object, not the game's code, so it is kept as named binaries cut from the ROM by splat, as the
 * other N64 decompilations keep their microcode.
 *   .text   0x8001D000, 0x1430 bytes: what the RSP runs.
 *   .data   0x800BB9B0, 0x800 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspF3DEX_fifo. */

.include "macro.inc"

.section .text, "ax"

glabel gspF3DEX_fifoTextStart
.incbin "assets/rsp/gspF3DEX_fifo.textbin.bin"
endlabel gspF3DEX_fifoTextStart

.globl gspF3DEX_fifoTextEnd
gspF3DEX_fifoTextEnd:

.section .rodata, "a"

dlabel gspF3DEX_fifoDataStart
.incbin "assets/rsp/gspF3DEX_fifo.rodatabin.bin"
enddlabel gspF3DEX_fifoDataStart

.globl gspF3DEX_fifoDataEnd
gspF3DEX_fifoDataEnd:
