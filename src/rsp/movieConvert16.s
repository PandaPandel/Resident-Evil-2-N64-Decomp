/* movieConvert16, a program of the game's own that turns the movie player's decoded frames into 16-bit
 * pixels. movie_rsp.cpp's gMovieConvertTask16 runs it. It has no data half: its settings are the task's
 * ucode_data, filled in by movie_rsp.cpp.
 *   .text   0x80183FE0, 0x410 bytes: what the RSP runs.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin entry named rsp/movieConvert16. */

.include "macro.inc"

.section .text, "ax"

glabel movieConvert16TextStart
.incbin "assets/rsp/movieConvert16.textbin.bin"
endlabel movieConvert16TextStart

.globl movieConvert16TextEnd
movieConvert16TextEnd:
