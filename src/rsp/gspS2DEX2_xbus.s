/* gspS2DEX2_xbus, Nintendo's S2DEX2 sprite microcode, XBUS build. Its data says "RSP Gfx ucode S2DEX
 * xbus 2.06  Yoshitaka Yasumoto 1998 Nintendo.". No code in the game names it: it was linked and never used.
 * It is the SDK's own binary object, not the game's code, so it is kept as named binaries cut from the ROM
 * by splat, as other N64 decompilations keep their microcode.
 *   .text   0x80021AF0, 0x18D0 bytes: what the RSP runs.
 *   .data   0x800BCDF0, 0x390 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/gspS2DEX2_xbus. */

.include "macro.inc"

.section .text, "ax"

glabel gspS2DEX2_xbusTextStart
.incbin "assets/rsp/gspS2DEX2_xbus.textbin.bin"
endlabel gspS2DEX2_xbusTextStart

.globl gspS2DEX2_xbusTextEnd
gspS2DEX2_xbusTextEnd:

.section .rodata, "a"

dlabel gspS2DEX2_xbusDataStart
.incbin "assets/rsp/gspS2DEX2_xbus.rodatabin.bin"
enddlabel gspS2DEX2_xbusDataStart

.globl gspS2DEX2_xbusDataEnd
gspS2DEX2_xbusDataEnd:
