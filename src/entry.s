/*
 * The boot segment's first object, hand-written MIPS assembly.
 *
 * entrypoint: the stack at the top of 4 MB (0x803FFFF0), boot's bss cleared
 * (gBootHeapBase..rspbootTextStart) and a second range that is empty in this build, gp = 0, then
 * main (boot_main), and a break should main return.
 * Then four helpers, the first three for cop0:
 * - set WatchLo ($18) to a0 and clear WatchHi ($19);
 * - read Count ($9);
 * - write Count ($9);
 * - a spin loop.
 *
 * No C compiles to this: C cannot set sp, and cc1n64 never emits cop0 moves.
 */

.include "macro.inc"

.set noat
.set noreorder
.set gp=64

.section .text, "ax"

glabel entrypoint
    lui        $sp, (0x803FFFF0 >> 16)
    ori        $sp, $sp, (0x803FFFF0 & 0xFFFF)
    lui        $t0, %hi(gBootHeapBase)
    addiu      $t0, $t0, %lo(gBootHeapBase)
    lui        $t1, %hi(rspbootTextStart)
    addiu      $t1, $t1, %lo(rspbootTextStart)
    beq        $t0, $t1, .L800004B0_boot
     nop
  .L800004A0_boot:
    addiu      $t0, $t0, 0x4
    sltu       $at, $t0, $t1
    bnez       $at, .L800004A0_boot
     sw        $zero, -0x4($t0)
  .L800004B0_boot:
    lui        $t0, %hi(gBootHeapBase)
    addiu      $t0, $t0, %lo(gBootHeapBase)
    lui        $t1, %hi(gBootHeapBase)
    addiu      $t1, $t1, %lo(gBootHeapBase)
    beq        $t0, $t1, .L800004D8_boot
     nop
  .L800004C8_boot:
    addiu      $t0, $t0, 0x4
    sltu       $at, $t0, $t1
    bnez       $at, .L800004C8_boot
     sw        $zero, -0x4($t0)
  .L800004D8_boot:
    lui        $gp, (0x0 >> 16)
    addiu      $gp, $gp, 0x0
    jal        boot_main
     nop
    break      1, 2
endlabel entrypoint
    nop

glabel boot_set_watchpoint
    mtc0       $a0, $18
    mtc0       $zero, $19
    jr         $ra
     nop
endlabel boot_set_watchpoint

glabel boot_get_count
    mfc0       $v0, $9
    jr         $ra
     nop
endlabel boot_get_count

glabel boot_set_count
    mtc0       $a0, $9
    jr         $ra
     nop
endlabel boot_set_count

glabel boot_idle_loop
    b          boot_idle_loop
     daddiu    $a0, $a0, 0x1
endlabel boot_idle_loop
