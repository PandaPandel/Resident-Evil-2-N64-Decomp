/* gspFast3D, Nintendo's Fast3D graphics microcode. Its data says "RSP SW Version: 2.0H, 02-12-97". Which
 * of the SDK's builds it is (fifo, dram or xbus) is not known, so it has the plain name. No code in the game
 * names it: it was linked and never used. It is the SDK's own binary object, not the game's code, so it is
 * kept as named binaries cut from the ROM by splat, as other N64 decompilations keep their microcode.
 *   .text   0x80018B50, 0x1400 bytes: what the RSP runs.
 *   .data   0x800BAA60, 0x800 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspFast3D. */

.include "macro.inc"

.section .text, "ax"

glabel gspFast3DTextStart
.incbin "assets/rsp/gspFast3D.textbin.bin"
endlabel gspFast3DTextStart

.globl gspFast3DTextEnd
gspFast3DTextEnd:

.section .rodata, "a"

dlabel gspFast3DDataStart
.incbin "assets/rsp/gspFast3D.rodatabin.bin"
enddlabel gspFast3DDataStart

.globl gspFast3DDataEnd
gspFast3DDataEnd:
