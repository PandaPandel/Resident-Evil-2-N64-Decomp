/* movieCopy32, the same as movieCopy16 for 32-bit pixels. movie_rsp.cpp's gMovieCopyTask32 runs it. It has
 * no data half: its settings are the task's ucode_data, filled in by movie_rsp.cpp.
 *   .text   0x801848F0, 0x150 bytes: what the RSP runs.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin entry named rsp/movieCopy32. */

.include "macro.inc"

.section .text, "ax"

glabel movieCopy32TextStart
.incbin "assets/rsp/movieCopy32.textbin.bin"
endlabel movieCopy32TextStart

.globl movieCopy32TextEnd
movieCopy32TextEnd:
