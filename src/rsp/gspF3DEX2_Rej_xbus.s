/* gspF3DEX2_Rej_xbus, The same as gspF3DEX2_Rej_fifo, XBUS build. Its data says "RSP Gfx ucode F3DEX.Rej
 * xbus 2.06  Yoshitaka Yasumoto 1998 Nintendo.". No code in the game names it: it was linked and never used.
 * It is the SDK's own binary object, not the game's code, so it is kept as named binaries cut from the ROM
 * by splat, as other N64 decompilations keep their microcode.
 *   .text   0x80020950, 0x11A0 bytes: what the RSP runs.
 *   .data   0x800BC9E0, 0x410 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspF3DEX2_Rej_xbus. */

.include "macro.inc"

.section .text, "ax"

glabel gspF3DEX2_Rej_xbusTextStart
.incbin "assets/rsp/gspF3DEX2_Rej_xbus.textbin.bin"
endlabel gspF3DEX2_Rej_xbusTextStart

.globl gspF3DEX2_Rej_xbusTextEnd
gspF3DEX2_Rej_xbusTextEnd:

.section .rodata, "a"

dlabel gspF3DEX2_Rej_xbusDataStart
.incbin "assets/rsp/gspF3DEX2_Rej_xbus.rodatabin.bin"
enddlabel gspF3DEX2_Rej_xbusDataStart

.globl gspF3DEX2_Rej_xbusDataEnd
gspF3DEX2_Rej_xbusDataEnd:
