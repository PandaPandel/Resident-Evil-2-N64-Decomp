/* movieCopy16, a program of the game's own that copies a finished movie frame of 16-bit pixels, a few
 * rows at a time. movie_rsp.cpp's gMovieCopyTask16 runs it (movie_queue_frame_copy). It has no data half: its
 * settings are the task's ucode_data, filled in by movie_rsp.cpp.
 *   .text   0x80184760, 0x190 bytes: what the RSP runs.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin entry named rsp/movieCopy16. */

.include "macro.inc"

.section .text, "ax"

glabel movieCopy16TextStart
.incbin "assets/rsp/movieCopy16.textbin.bin"
endlabel movieCopy16TextStart

.globl movieCopy16TextEnd
movieCopy16TextEnd:
