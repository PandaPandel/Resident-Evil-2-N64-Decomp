/* libultra 2.0D's libm_vals.s, as ultralib has it: the NaN that sinf and cosf return for a NaN. It is assembly in the
 * SDK too: the word is the constant, whatever a compiler makes of NaN. */

.include "macro.inc"

.section .rodata, "a"

dlabel __libm_qnan_f
    .word 0x7F810000
enddlabel __libm_qnan_f
