/* sndMixer, the sound mixer's program, from Factor 5's MusyX. hardware.c gives it to each sound task (gSndRspTask).
 * hardware.c also holds its name, "N64 RSP mixer V1.1".
 *   .text   0x800B26A0, 0xF40 bytes: what the RSP runs.
 *   .data   0x80136AF0, 0x230 bytes: what it finds in its data memory.
 * The .bin files are written by splat (assets/ is not in git): the yaml's textbin and rodatabin entries named rsp/sndMixer. */

.include "macro.inc"

.section .text, "ax"

glabel sndMixerTextStart
.incbin "assets/rsp/sndMixer.textbin.bin"
endlabel sndMixerTextStart

.globl sndMixerTextEnd
sndMixerTextEnd:

.section .rodata, "a"

dlabel sndMixerDataStart
.incbin "assets/rsp/sndMixer.rodatabin.bin"
enddlabel sndMixerDataStart

.globl sndMixerDataEnd
sndMixerDataEnd:
