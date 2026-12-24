/* movieConvert32, the same as movieConvert16 for 32-bit pixels. movie_rsp.cpp's gMovieConvertTask32 runs
 * it. It has no data half: its settings are the task's ucode_data, filled in by movie_rsp.cpp.
 *   .text   0x801843F0, 0x370 bytes: what the RSP runs.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin entry named rsp/movieConvert32. */

.include "macro.inc"

.section .text, "ax"

glabel movieConvert32TextStart
.incbin "assets/rsp/movieConvert32.textbin.bin"
endlabel movieConvert32TextStart

.globl movieConvert32TextEnd
movieConvert32TextEnd:
