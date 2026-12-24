/*
 * The voice decoder: GSM 06.10 full-rate speech, hand-written MIPS assembly.
 *
 * The MORT voice clips (asset 1979) are GSM 06.10 frames: 8 LAR codes (6,6,5,5,4,4,3,3 bits) and
 * four sub-frames of lag, gain, grid, block maximum and 13 RPE pulses. gsm_decode.c reads
 * the bits and calls the routines here. The names are the GSM 06.10 algorithm's (the ETSI
 * recommendation's sections, as libgsm names them), each shown by the spec constants the routine
 * uses:
 *   FAC[mant] = 0x47FF + (mant << 11), the QLB gains 3277/11469/21299/32767, the LARp to rp
 *   breakpoints 11059/20070 then (x >> 2) + 26112, and the de-emphasis 28180.
 *
 * No C compiles to this: values pass in t-registers, the leaf routines build no frame, and the
 * tables are found by "bltzal $zero" (never taken, it only sets ra) and an offset from ra.
 *
 * The decoder's state (a0 in Gsm_Long_Term_Synthesis_Filtering and Gsm_Short_Term_Synthesis_Filter):
 *   0x000  s16 drp[-120..-1], the reconstructed excitation's history
 *   0x0F0  s16 drp[0..39], the sub-frame being built
 *   0x140  s32 v[0..7], the lattice filter's memory
 *   0x164  s16 msr, the de-emphasis memory
 *   0x166  s16 nrp, the last valid lag
 *   0x168  s16 LARpp[2][8], this frame's and the last frame's decoded LARs
 *   0x188  s16 j, which LARpp is this frame's
 */

.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

/* void Gsm_RPE_Decoding(s16 xmaxc, s16 Mc, s16 *xMc, s16 *erp)
 * APCM_quantization_xmaxc_to_exp_mant, APCM_inverse_quantization (in place in xMc) and
 * RPE_grid_positioning (erp[Mc + 3 * i] = xMp[i], the other 27 of 40 zeroed). */
glabel Gsm_RPE_Decoding
    addiu      $at, $a0, -0x7
    bgtz       $at, .Lexp_mant_from_xmaxc
     nop
    addu       $at, $ra, $zero
    bltzal     $zero, gXmaxcExpMantTable
     nop
    addiu      $t7, $ra, gXmaxcExpMantTable - .
    addu       $ra, $at, $zero
    addu       $t7, $t7, $a0
    lb         $at, 0x0($t7)
    nop
    sra        $t0, $at, 4               /* exp */
    andi       $t1, $at, 0x7             /* mant */
    b          .Lexp_mant_done
     nop
.Lexp_mant_from_xmaxc:
    addiu      $t0, $a0, -0x8
    sra        $t0, $t0, 3               /* exp = (xmaxc >> 3) - 1 */
    andi       $t1, $a0, 0x7             /* mant */
.Lexp_mant_done:
    sll        $t4, $t1, 11
    addiu      $t4, $t4, 0x47FF          /* temp1 = FAC[mant] */
    ori        $t2, $zero, 0x6
    subu       $t2, $t2, $t0             /* temp2 = 6 - exp */
    ori        $t3, $zero, 0x1
    addiu      $at, $t2, -0x1
    sllv       $t3, $t3, $at             /* temp3 = 1 << (temp2 - 1) */
    ori        $t6, $zero, 0xD
    addu       $t8, $a2, $zero
.Linverse_quantization:
    lh         $t5, 0x0($t8)
    nop
    sll        $t5, $t5, 13
    addiu      $t5, $t5, -0x7000         /* ((xMc << 1) - 7) << 12 */
    mult       $t5, $t4
    mflo       $t5
    addiu      $t5, $t5, 0x4000
    sra        $t5, $t5, 15
    addu       $t5, $t5, $t3
    srav       $t5, $t5, $t2
    sh         $t5, 0x0($t8)
    addiu      $t6, $t6, -0x1
    bgtz       $t6, .Linverse_quantization
     addiu     $t8, $t8, 0x2
    addu       $t9, $a3, $zero
    ori        $t6, $zero, 0x28
.Lclear_erp:
    sh         $zero, 0x0($t9)
    addiu      $t6, $t6, -0x1
    bgtz       $t6, .Lclear_erp
     addiu     $t9, $t9, 0x2
    addu       $t9, $a3, $a1
    addu       $t9, $t9, $a1             /* &erp[Mc] */
    addu       $t8, $a2, $zero
    ori        $t6, $zero, 0xD
.Lgrid_positioning:
    lh         $at, 0x0($t8)
    addiu      $t8, $t8, 0x2
    sh         $at, 0x0($t9)
    addiu      $t6, $t6, -0x1
    bgtz       $t6, .Lgrid_positioning
     addiu     $t9, $t9, 0x6
    jr         $ra
     nop
endlabel Gsm_RPE_Decoding

/* xmaxc 0-7: APCM_quantization_xmaxc_to_exp_mant's result, the exponent (signed) in the high
 * nibble and the mantissa in the low three bits */
dlabel gXmaxcExpMantTable
    .byte 0xC7, 0xD7, 0xE3, 0xE7, 0xF1, 0xF3, 0xF5, 0xF7
enddlabel gXmaxcExpMantTable

/* void Gsm_Long_Term_Synthesis_Filtering(state, s16 Ncr, s16 bcr, s16 *erp)
 * Nr = Ncr when 40 <= Ncr <= 120, else the last valid lag; drp[-120..-1] moves down a sub-frame;
 * drp[k] = erp[k] + gsm_QLB[bcr] * drp[k - Nr]. */
glabel Gsm_Long_Term_Synthesis_Filtering
    lh         $t3, 0x166($a0)
    addiu      $at, $a1, -0x28
    bltz       $at, .Llag_chosen
     nop
    addiu      $at, $at, -0x50
    bgtz       $at, .Llag_chosen
     nop
    addu       $t3, $a1, $zero
.Llag_chosen:
    sh         $t3, 0x166($a0)
    addu       $at, $ra, $zero
    bltzal     $zero, gsm_QLB
     nop
    addiu      $t0, $ra, gsm_QLB - .
    addu       $ra, $at, $zero
    addu       $t0, $t0, $a2
    addu       $t0, $t0, $a2
    lhu        $t0, 0x0($t0)             /* brp = gsm_QLB[bcr] */
    ori        $t2, $zero, 0x77
    addiu      $t5, $a0, 0x0
.Lshift_history:
    lhu        $t4, 0x50($t5)
    addiu      $t2, $t2, -0x1
    sh         $t4, 0x0($t5)
    bgez       $t2, .Lshift_history
     addiu     $t5, $t5, 0x2
    ori        $t2, $zero, 0x27
    addiu      $t6, $a0, 0x0
    addiu      $t5, $a0, 0x0
    subu       $t5, $t5, $t3
    subu       $t5, $t5, $t3
    addu       $t7, $a3, $zero
.Lsynthesis:
    lh         $t1, 0xF0($t5)
    addiu      $t5, $t5, 0x2
    mult       $t1, $t0
    mflo       $t1
    addiu      $t1, $t1, 0x4000
    sra        $t1, $t1, 15
    lh         $at, 0x0($t7)
    addiu      $t7, $t7, 0x2
    addu       $t1, $t1, $at
    sh         $t1, 0xF0($t6)
    addiu      $t6, $t6, 0x2
    bgtz       $t2, .Lsynthesis
     addiu     $t2, $t2, -0x1
    jr         $ra
     nop
endlabel Gsm_Long_Term_Synthesis_Filtering

dlabel gsm_QLB
    .half 3277, 11469, 21299, 32767
enddlabel gsm_QLB

/* Short_term_synthesis_filtering with the decoder's Postprocessing folded in. In: t1 wt, t0 sr,
 * t3 samples - 1, rrp[0..7] packed two to a word in t9 (0, 1), t8 (2, 3), t7 (4, 5), t6 (6, 7),
 * v[0..7] in s0-s7, msr in a3. Each sample runs the 8-stage lattice, then de-emphasis
 * (msr = sri + msr * 28180), upscaling (<< 1, saturated) and truncation to 13 bits (& 0xFFF8). */
glabel Short_term_synthesis_filtering
    lh         $t2, 0x0($t1)
    addiu      $t1, $t1, 0x2
    sll        $t5, $t9, 16
    sra        $t5, $t5, 16
    mult       $s7, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    sra        $t5, $t9, 16
    mult       $s6, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s7, $at, $s6
    sll        $t5, $t8, 16
    sra        $t5, $t5, 16
    mult       $s5, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s6, $at, $s5
    sra        $t5, $t8, 16
    mult       $s4, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s5, $at, $s4
    sll        $t5, $t7, 16
    sra        $t5, $t5, 16
    mult       $s3, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s4, $at, $s3
    sra        $t5, $t7, 16
    mult       $s2, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s3, $at, $s2
    sll        $t5, $t6, 16
    sra        $t5, $t5, 16
    mult       $s1, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s2, $at, $s1
    sra        $t5, $t6, 16
    mult       $s0, $t5
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    subu       $t2, $t2, $at
    mult       $t5, $t2
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $s1, $at, $s0
    addu       $s0, $t2, $zero
    ori        $at, $zero, 0x6E14        /* de-emphasis: 28180 */
    mult       $at, $a3
    mflo       $at
    addiu      $at, $at, 0x4000
    sra        $at, $at, 15
    addu       $t2, $t2, $at
    addu       $a3, $t2, $zero
    sll        $t2, $t2, 1
    sra        $at, $t2, 15
    addiu      $at, $at, 0x1
    sra        $at, $at, 1
    beqz       $at, .Lsaturated
     nop
    bltz       $at, .Lsaturated
     addiu     $t2, $zero, -0x8000
    addiu      $t2, $zero, 0x7FFF
.Lsaturated:
    andi       $t2, $t2, 0xFFF8
    sh         $t2, 0x0($t0)
    addiu      $t0, $t0, 0x2
    bgtz       $t3, Short_term_synthesis_filtering
     addiu     $t3, $t3, -0x1
    jr         $ra
     nop
endlabel Short_term_synthesis_filtering

/* void Gsm_Short_Term_Synthesis_Filter(state, s16 *wt, s16 *sr)
 * The frame's 160 samples in four parts, each with its own interpolation of the LARs:
 * 0-12, 13-26, 27-39 and 40-159. */
glabel Gsm_Short_Term_Synthesis_Filter
    addiu      $sp, $sp, -0x44
    sw         $ra, 0x0($sp)
    sw         $a0, 0x4($sp)
    sw         $a1, 0x8($sp)
    sw         $a2, 0xC($sp)
    sw         $a3, 0x10($sp)
    sw         $s0, 0x14($sp)
    sw         $s1, 0x18($sp)
    sw         $s2, 0x1C($sp)
    sw         $s3, 0x20($sp)
    sw         $s4, 0x24($sp)
    sw         $s5, 0x28($sp)
    sw         $s6, 0x2C($sp)
    sw         $s7, 0x30($sp)
    addiu      $at, $a0, 0x140
    lw         $s0, 0x0($at)
    lw         $s1, 0x4($at)
    lw         $s2, 0x8($at)
    lw         $s3, 0xC($at)
    lw         $s4, 0x10($at)
    lw         $s5, 0x14($at)
    lw         $s6, 0x18($at)
    lw         $s7, 0x1C($at)
    lh         $a3, 0x164($a0)
    bltzal     $zero, Coefficients_0_12
     nop
    addiu      $t3, $ra, Coefficients_0_12 - .
    bal        interpolate_reflection_coefficients
     nop
    addiu      $t1, $a1, 0x0
    addiu      $t0, $a2, 0x0
    bal        Short_term_synthesis_filtering
     ori       $t3, $zero, 0xC
    bltzal     $zero, Coefficients_13_26
     nop
    addiu      $t3, $ra, Coefficients_13_26 - .
    bal        interpolate_reflection_coefficients
     nop
    addiu      $t1, $a1, 0x1A
    addiu      $t0, $a2, 0x1A
    bal        Short_term_synthesis_filtering
     ori       $t3, $zero, 0xD
    bltzal     $zero, Coefficients_27_39
     nop
    addiu      $t3, $ra, Coefficients_27_39 - .
    bal        interpolate_reflection_coefficients
     nop
    addiu      $t1, $a1, 0x36
    addiu      $t0, $a2, 0x36
    bal        Short_term_synthesis_filtering
     ori       $t3, $zero, 0xC
    bltzal     $zero, LARp_to_rp          /* 40-159: this frame's LARs as they are */
     nop
    addiu      $t3, $ra, LARp_to_rp - .
    bal        interpolate_reflection_coefficients
     nop
    addiu      $t1, $a1, 0x50
    addiu      $t0, $a2, 0x50
    bal        Short_term_synthesis_filtering
     ori       $t3, $zero, 0x77
    addiu      $at, $a0, 0x140
    sw         $s0, 0x0($at)
    sw         $s1, 0x4($at)
    sw         $s2, 0x8($at)
    sw         $s3, 0xC($at)
    sw         $s4, 0x10($at)
    sw         $s5, 0x14($at)
    sw         $s6, 0x18($at)
    sw         $s7, 0x1C($at)
    sh         $a3, 0x164($a0)
    lw         $ra, 0x0($sp)
    lw         $a0, 0x4($sp)
    lw         $a1, 0x8($sp)
    lw         $a2, 0xC($sp)
    lw         $a3, 0x10($sp)
    lw         $s0, 0x14($sp)
    lw         $s1, 0x18($sp)
    lw         $s2, 0x1C($sp)
    lw         $s3, 0x20($sp)
    lw         $s4, 0x24($sp)
    lw         $s5, 0x28($sp)
    lw         $s6, 0x2C($sp)
    lw         $s7, 0x30($sp)
    jr         $ra
     addiu     $sp, $sp, 0x44
endlabel Gsm_Short_Term_Synthesis_Filter

/* For each of the 8 coefficients: t2 = this frame's LAR, t4 = the last frame's, through the
 * interpolation routine in t3 (it ends in LARp_to_rp); the 8 rrp come back packed in t9, t8, t7, t6.
 * GSM 06.10 has no name for this loop; this one says what it does. */
glabel interpolate_reflection_coefficients
    lh         $at, 0x188($a0)
    addiu      $t0, $a0, 0x168
    beqz       $at, .Lj_chosen
     addiu     $t1, $t0, 0x10
    addu       $t0, $t1, $zero
    addiu      $t1, $a0, 0x168
.Lj_chosen:
    addu       $t5, $ra, $zero
    lh         $t2, 0x0($t0)
    jalr       $t3
     lh        $t4, 0x0($t1)
    sll        $t6, $t2, 16
    lh         $t2, 0x2($t0)
    jalr       $t3
     lh        $t4, 0x2($t1)
    or         $t6, $t6, $t2
    lh         $t2, 0x4($t0)
    jalr       $t3
     lh        $t4, 0x4($t1)
    sll        $t7, $t2, 16
    lh         $t2, 0x6($t0)
    jalr       $t3
     lh        $t4, 0x6($t1)
    or         $t7, $t7, $t2
    lh         $t2, 0x8($t0)
    jalr       $t3
     lh        $t4, 0x8($t1)
    sll        $t8, $t2, 16
    lh         $t2, 0xA($t0)
    jalr       $t3
     lh        $t4, 0xA($t1)
    or         $t8, $t8, $t2
    lh         $t2, 0xC($t0)
    jalr       $t3
     lh        $t4, 0xC($t1)
    sll        $t9, $t2, 16
    lh         $t2, 0xE($t0)
    jalr       $t3
     lh        $t4, 0xE($t1)
    addu       $ra, $t5, $zero
    jr         $ra
     or        $t9, $t9, $t2
endlabel interpolate_reflection_coefficients

/* LARp = (LARpp_j >> 2) + (LARpp_j_1 >> 2) + (LARpp_j_1 >> 1) */
glabel Coefficients_0_12
    sra        $t2, $t2, 2
    sra        $t4, $t4, 1
    addu       $t2, $t2, $t4
    sra        $t4, $t4, 1
    b          LARp_to_rp
     addu      $t2, $t2, $t4
endlabel Coefficients_0_12

/* LARp = (LARpp_j_1 >> 1) + (LARpp_j >> 1) */
glabel Coefficients_13_26
    sra        $t2, $t2, 1
    sra        $t4, $t4, 1
    b          LARp_to_rp
     addu      $t2, $t2, $t4
endlabel Coefficients_13_26

/* LARp = (LARpp_j_1 >> 2) + (LARpp_j >> 2) + (LARpp_j >> 1) */
glabel Coefficients_27_39
    sra        $t2, $t2, 1
    sra        $t4, $t4, 2
    addu       $t4, $t4, $t2
    sra        $t2, $t2, 1
    b          LARp_to_rp
     addu      $t2, $t2, $t4
endlabel Coefficients_27_39

/* t2 = rp from LARp in t2: |LARp| < 11059: << 1; < 20070: + 11059; else (>> 2) + 26112; at most
 * 32767, the sign put back; the result as a halfword */
glabel LARp_to_rp
    bgez       $t2, .Lpositive
     addu      $t4, $zero, $zero
    negu       $t2, $t2
    ori        $t4, $zero, 0x1
.Lpositive:
    addiu      $at, $t2, -0x2B33
    bltz       $at, .Lrp_chosen
     sll       $at, $t2, 1
    addiu      $at, $t2, -0x4E66
    bltz       $at, .Lrp_chosen
     addiu     $at, $t2, 0x2B33
    sra        $at, $t2, 2
    addiu      $at, $at, 0x6600
.Lrp_chosen:
    addiu      $t2, $at, -0x7FFF
    blez       $t2, .Lrp_limited
     addu      $t2, $at, $zero
    ori        $t2, $zero, 0x7FFF
.Lrp_limited:
    bnez       $t4, .Lrp_signed
     negu      $t2, $t2
    negu       $t2, $t2
.Lrp_signed:
    jr         $ra
     andi      $t2, $t2, 0xFFFF
endlabel LARp_to_rp
