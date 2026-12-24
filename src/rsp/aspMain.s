/* aspMain, Nintendo's audio microcode. Both halves equal the ones in Goemon's Great Adventure byte for
 * byte. RE2's sound runs on MusyX's mixer instead (sndMixer.s). No code in the game names it: it was linked
 * and never used. It is the SDK's own binary object, not the game's code, so it is kept as named binaries
 * cut from the ROM by splat, as other N64 decompilations keep their microcode.
 *   .text   0x800233C0, 0xE20 bytes: what the RSP runs.
 *   .data   0x800BD180, 0x2C0 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/aspMain. */

.include "macro.inc"

.section .text, "ax"

glabel aspMainTextStart
.incbin "assets/rsp/aspMain.textbin.bin"
endlabel aspMainTextStart

.globl aspMainTextEnd
aspMainTextEnd:

.section .rodata, "a"

dlabel aspMainDataStart
.incbin "assets/rsp/aspMain.rodatabin.bin"
enddlabel aspMainDataStart

.globl aspMainDataEnd
aspMainDataEnd:
