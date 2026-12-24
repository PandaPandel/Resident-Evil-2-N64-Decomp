/*
 * A fixed-point matrix library, hand-written MIPS assembly.
 *
 * A matrix is 0x20 bytes: s16 m[3][3] (4.12 fixed point) at 0x0, s32 t[3] at 0x14. The products
 * are 4.12: each sum of three products is shifted right by 12. The 32-bit routines use mult and
 * trapping add, the 64-bit ones dmult and dadd; each returns its destination copied with daddu.
 *
 * No C compiles to this. cc1n64 never emits add/dadd for C arithmetic, and the game's compiled
 * code copies a return value with addu (75 of 75 in matched C).
 */

.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

glabel MulMatrix
    lh         $t4, 0x0($a0)
    lh         $t1, 0x0($a1)
    lh         $t5, 0x2($a0)
    mult       $t4, $t1
    lh         $t2, 0x6($a1)
    mflo       $t9
    lh         $t6, 0x4($a0)
    lh         $t3, 0xC($a1)
    mult       $t5, $t2
    lh         $t7, 0x6($a0)
    lh         $a2, 0x8($a0)
    mflo       $t8
    add        $t8, $t8, $t9
    lh         $a3, 0xA($a0)
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x0($a0)
    lh         $v0, 0xC($a0)
    mult       $a2, $t2
    mflo       $t8
    lh         $v1, 0xE($a0)
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    lh         $at, 0x10($a0)
    add        $t8, $t8, $t9
    mult       $v0, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0x6($a0)
    mult       $v1, $t2
    mflo       $t8
    lh         $t1, 0x2($a1)
    add        $t8, $t8, $t9
    mult       $at, $t3
    mflo       $t9
    lh         $t2, 0x8($a1)
    add        $t8, $t8, $t9
    mult       $t4, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xC($a0)
    mult       $t5, $t2
    mflo       $t8
    lh         $t3, 0xE($a1)
    add        $t8, $t8, $t9
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x2($a0)
    nop
    mult       $a2, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $v0, $t1
    mflo       $t9
    sh         $t8, 0x8($a0)
    lh         $t1, 0x4($a1)
    mult       $v1, $t2
    mflo       $t8
    add        $t8, $t8, $t9
    lh         $t2, 0xA($a1)
    mult       $at, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    lh         $t3, 0x10($a1)
    mult       $t4, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xE($a0)
    mult       $t5, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x4($a0)
    nop
    mult       $a2, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    nop
    add        $t8, $t8, $t9
    mult       $v0, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xA($a0)
    mult       $v1, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $at, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    sh         $t8, 0x10($a0)
    jr         $ra
     daddu     $v0, $a0, $zero
endlabel MulMatrix

glabel ApplyMatrixLV
    lh         $t4, 0x0($a0)
    lw         $t1, 0x0($a1)
    lh         $t5, 0x2($a0)
    dmult      $t4, $t1
    lw         $t2, 0x4($a1)
    mflo       $t9
    lh         $t6, 0x4($a0)
    lw         $t3, 0x8($a1)
    or         $a1, $a2, $zero
    dmult      $t5, $t2
    lh         $t7, 0x6($a0)
    lh         $a2, 0x8($a0)
    mflo       $t8
    dadd       $t8, $t8, $t9
    lh         $a3, 0xA($a0)
    dmult      $t6, $t3
    mflo       $t9
    dadd       $t8, $t8, $t9
    dsra       $t8, $t8, 12
    dmult      $t7, $t1
    mflo       $t9
    sw         $t8, 0x0($a1)
    lh         $v0, 0xC($a0)
    dmult      $a2, $t2
    mflo       $t8
    lh         $v1, 0xE($a0)
    dadd       $t8, $t8, $t9
    dmult      $a3, $t3
    mflo       $t9
    lh         $at, 0x10($a0)
    dadd       $t8, $t8, $t9
    dmult      $v0, $t1
    mflo       $t9
    dsra       $t8, $t8, 12
    sw         $t8, 0x4($a1)
    dmult      $v1, $t2
    mflo       $t8
    nop
    dadd       $t8, $t8, $t9
    dmult      $at, $t3
    mflo       $t9
    dadd       $t8, $t8, $t9
    dsra       $t8, $t8, 12
    sw         $t8, 0x8($a1)
    jr         $ra
     daddu     $v0, $a1, $zero
endlabel ApplyMatrixLV

glabel MulMatrix0
    addiu      $sp, $sp, -0x8
    sw         $s1, 0x0($sp)
    lh         $t4, 0x0($a0)
    lh         $t1, 0x0($a1)
    lh         $t5, 0x2($a0)
    daddu      $s1, $a2, $zero
    mult       $t4, $t1
    lh         $t2, 0x6($a1)
    mflo       $t9
    lh         $t6, 0x4($a0)
    lh         $t3, 0xC($a1)
    mult       $t5, $t2
    lh         $t7, 0x6($a0)
    lh         $a2, 0x8($a0)
    mflo       $t8
    add        $t8, $t8, $t9
    lh         $a3, 0xA($a0)
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x0($s1)
    lh         $v0, 0xC($a0)
    mult       $a2, $t2
    mflo       $t8
    lh         $v1, 0xE($a0)
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    lh         $at, 0x10($a0)
    add        $t8, $t8, $t9
    mult       $v0, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0x6($s1)
    mult       $v1, $t2
    mflo       $t8
    lh         $t1, 0x2($a1)
    add        $t8, $t8, $t9
    mult       $at, $t3
    mflo       $t9
    lh         $t2, 0x8($a1)
    add        $t8, $t8, $t9
    mult       $t4, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xC($s1)
    mult       $t5, $t2
    mflo       $t8
    lh         $t3, 0xE($a1)
    add        $t8, $t8, $t9
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x2($s1)
    nop
    mult       $a2, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $v0, $t1
    mflo       $t9
    sh         $t8, 0x8($s1)
    lh         $t1, 0x4($a1)
    mult       $v1, $t2
    mflo       $t8
    add        $t8, $t8, $t9
    lh         $t2, 0xA($a1)
    mult       $at, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    lh         $t3, 0x10($a1)
    mult       $t4, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xE($s1)
    mult       $t5, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x4($s1)
    nop
    mult       $a2, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    nop
    add        $t8, $t8, $t9
    mult       $v0, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xA($s1)
    mult       $v1, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $at, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    sh         $t8, 0x10($s1)
    daddu      $v0, $s1, $zero
    lw         $s1, 0x0($sp)
    jr         $ra
     addiu     $sp, $sp, 0x8
endlabel MulMatrix0

glabel matrix_copy
    lw         $t1, 0x0($a0)
    sw         $t1, 0x0($a1)
    lw         $t1, 0x4($a0)
    sw         $t1, 0x4($a1)
    lw         $t1, 0x8($a0)
    sw         $t1, 0x8($a1)
    lw         $t1, 0xC($a0)
    sw         $t1, 0xC($a1)
    lw         $t1, 0x10($a0)
    sw         $t1, 0x10($a1)
    lw         $t1, 0x14($a0)
    sw         $t1, 0x14($a1)
    lw         $t1, 0x18($a0)
    sw         $t1, 0x18($a1)
    lw         $t1, 0x1C($a0)
    sw         $t1, 0x1C($a1)
    jr         $ra
     daddu     $v0, $a1, $zero
endlabel matrix_copy

glabel matrix_copy_translation
    lw         $t1, 0x14($a0)
    sw         $t1, 0x14($a1)
    lw         $t1, 0x18($a0)
    sw         $t1, 0x18($a1)
    lw         $t1, 0x1C($a0)
    sw         $t1, 0x1C($a1)
    jr         $ra
     daddu     $v0, $a1, $zero
endlabel matrix_copy_translation

glabel matrix_copy_rotation
    lw         $t1, 0x0($a0)
    sw         $t1, 0x0($a1)
    lw         $t1, 0x4($a0)
    sw         $t1, 0x4($a1)
    lw         $t1, 0x8($a0)
    sw         $t1, 0x8($a1)
    lw         $t1, 0xC($a0)
    sw         $t1, 0xC($a1)
    lw         $t1, 0x10($a0)
    sw         $t1, 0x10($a1)
    jr         $ra
     daddu     $v0, $a1, $zero
endlabel matrix_copy_rotation

glabel CompM
    addiu      $sp, $sp, -0x8
    sw         $s1, 0x0($sp)
    lh         $t4, 0x0($a0)
    lh         $t1, 0x0($a1)
    lh         $t5, 0x2($a0)
    daddu      $s1, $a2, $zero
    mult       $t4, $t1
    lh         $t2, 0x6($a1)
    mflo       $t9
    lh         $t6, 0x4($a0)
    lh         $t3, 0xC($a1)
    mult       $t5, $t2
    lh         $t7, 0x6($a0)
    lh         $a2, 0x8($a0)
    mflo       $t8
    add        $t8, $t8, $t9
    lh         $a3, 0xA($a0)
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x0($s1)
    lh         $v0, 0xC($a0)
    mult       $a2, $t2
    mflo       $t8
    lh         $v1, 0xE($a0)
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    lh         $at, 0x10($a0)
    add        $t8, $t8, $t9
    mult       $v0, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0x6($s1)
    mult       $v1, $t2
    mflo       $t8
    lh         $t1, 0x2($a1)
    add        $t8, $t8, $t9
    mult       $at, $t3
    mflo       $t9
    lh         $t2, 0x8($a1)
    add        $t8, $t8, $t9
    mult       $t4, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xC($s1)
    mult       $t5, $t2
    mflo       $t8
    lh         $t3, 0xE($a1)
    add        $t8, $t8, $t9
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x2($s1)
    nop
    mult       $a2, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $v0, $t1
    mflo       $t9
    sh         $t8, 0x8($s1)
    lh         $t1, 0x4($a1)
    mult       $v1, $t2
    mflo       $t8
    add        $t8, $t8, $t9
    lh         $t2, 0xA($a1)
    mult       $at, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    lh         $t3, 0x10($a1)
    mult       $t4, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xE($s1)
    mult       $t5, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $t6, $t3
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    mult       $t7, $t1
    mflo       $t9
    sh         $t8, 0x4($s1)
    nop
    mult       $a2, $t2
    mflo       $t8
    nop
    add        $t8, $t8, $t9
    mult       $a3, $t3
    mflo       $t9
    nop
    add        $t8, $t8, $t9
    mult       $v0, $t1
    mflo       $t9
    sra        $t8, $t8, 12
    sh         $t8, 0xA($s1)
    mult       $v1, $t2
    mflo       $t8
    lw         $t1, 0x14($a1)
    add        $t8, $t8, $t9
    mult       $at, $t3
    lw         $t2, 0x18($a1)
    mflo       $t9
    add        $t8, $t8, $t9
    sra        $t8, $t8, 12
    dmult      $t4, $t1
    mflo       $t9
    sh         $t8, 0x10($s1)
    lw         $t3, 0x1C($a1)
    dmult      $t5, $t2
    mflo       $t8
    lw         $t4, 0x14($a0)
    daddu      $t8, $t8, $t9
    dmult      $t6, $t3
    mflo       $t9
    daddu      $t8, $t8, $t9
    dsra       $t8, $t8, 12
    dmult      $t7, $t1
    mflo       $t9
    daddu      $t8, $t8, $t4
    sw         $t8, 0x14($s1)
    dmult      $a2, $t2
    mflo       $t8
    daddu      $t8, $t8, $t9
    lw         $t4, 0x18($a0)
    dmult      $a3, $t3
    mflo       $t9
    daddu      $t8, $t8, $t9
    dsra       $t8, $t8, 12
    dmult      $v0, $t1
    mflo       $t9
    daddu      $t8, $t8, $t4
    sw         $t8, 0x18($s1)
    dmult      $v1, $t2
    mflo       $t8
    daddu      $t8, $t8, $t9
    lw         $t4, 0x1C($a0)
    dmult      $at, $t3
    mflo       $t9
    daddu      $t8, $t8, $t9
    dsra       $t8, $t8, 12
    daddu      $t8, $t8, $t4
    sw         $t8, 0x1C($s1)
    daddu      $v0, $s1, $zero
    lw         $s1, 0x0($sp)
    jr         $ra
     addiu     $sp, $sp, 0x8
endlabel CompM

glabel ApplyMatrixSV
    lh         $t4, 0x0($a0)
    lh         $t1, 0x0($a1)
    lh         $t5, 0x2($a0)
    dmult      $t4, $t1
    lh         $t2, 0x2($a1)
    mflo       $t9
    lh         $t6, 0x4($a0)
    lh         $t3, 0x4($a1)
    or         $a1, $a2, $zero
    dmult      $t5, $t2
    lh         $t7, 0x6($a0)
    lh         $a2, 0x8($a0)
    mflo       $t8
    dadd       $t8, $t8, $t9
    lh         $a3, 0xA($a0)
    dmult      $t6, $t3
    mflo       $t9
    dadd       $t8, $t8, $t9
    dsra       $t8, $t8, 12
    dmult      $t7, $t1
    mflo       $t9
    sh         $t8, 0x0($a1)
    lh         $v0, 0xC($a0)
    dmult      $a2, $t2
    mflo       $t8
    lh         $v1, 0xE($a0)
    dadd       $t8, $t8, $t9
    dmult      $a3, $t3
    mflo       $t9
    lh         $at, 0x10($a0)
    dadd       $t8, $t8, $t9
    dmult      $v0, $t1
    mflo       $t9
    dsra       $t8, $t8, 12
    sh         $t8, 0x2($a1)
    dmult      $v1, $t2
    mflo       $t8
    nop
    dadd       $t8, $t8, $t9
    dmult      $at, $t3
    mflo       $t9
    dadd       $t8, $t8, $t9
    dsra       $t8, $t8, 12
    sh         $t8, 0x4($a1)
    jr         $ra
     daddu     $v0, $a1, $zero
endlabel ApplyMatrixSV

glabel ApplyMatrix
    lh         $t4, 0x0($a0)
    lh         $t1, 0x0($a1)
    lh         $t5, 0x2($a0)
    dmult      $t4, $t1
    lh         $t2, 0x2($a1)
    mflo       $t9
    lh         $t6, 0x4($a0)
    lh         $t3, 0x4($a1)
    or         $a1, $a2, $zero
    dmult      $t5, $t2
    lh         $t7, 0x6($a0)
    lh         $a2, 0x8($a0)
    mflo       $t8
    dadd       $t8, $t8, $t9
    lh         $a3, 0xA($a0)
    dmult      $t6, $t3
    mflo       $t9
    dadd       $t8, $t8, $t9
    dsra       $t8, $t8, 12
    dmult      $t7, $t1
    mflo       $t9
    sw         $t8, 0x0($a1)
    lh         $v0, 0xC($a0)
    dmult      $a2, $t2
    mflo       $t8
    lh         $v1, 0xE($a0)
    dadd       $t8, $t8, $t9
    dmult      $a3, $t3
    mflo       $t9
    lh         $at, 0x10($a0)
    dadd       $t8, $t8, $t9
    dmult      $v0, $t1
    mflo       $t9
    dsra       $t8, $t8, 12
    sw         $t8, 0x4($a1)
    dmult      $v1, $t2
    mflo       $t8
    nop
    dadd       $t8, $t8, $t9
    dmult      $at, $t3
    mflo       $t9
    dadd       $t8, $t8, $t9
    dsra       $t8, $t8, 12
    sw         $t8, 0x8($a1)
    jr         $ra
     daddu     $v0, $a1, $zero
endlabel ApplyMatrix
    nop
