/* imageScale, a program of the game's own that scales a picture. movie_rsp.cpp's gImageScaleTask runs it.
 * It has no data half: its settings are the task's ucode_data, filled in by movie_rsp.cpp.
 *   .text   0x80031490, 0x5C0 bytes: what the RSP runs.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin entry named rsp/imageScale. */

.include "macro.inc"

.section .text, "ax"

glabel imageScaleTextStart
.incbin "assets/rsp/imageScale.textbin.bin"
endlabel imageScaleTextStart

.globl imageScaleTextEnd
imageScaleTextEnd:
