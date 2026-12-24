/*
 * The cartridge's header: what the console reads first. re2_rom.py puts it at the start of the ROM and fills in the
 * two checksum words once the rest is laid out.
 */

.section .data

.word 0x80371240                /* how the cartridge bus is set up */
.word 0x0000000F                /* clock rate */
.word 0x80000480                /* where the boot code jumps: entrypoint */
.word 0x00001444                /* libultra 2.0D */
.word 0, 0                      /* the checksum */
.word 0, 0
.ascii "Resident Evil II    "   /* the game's name, 20 letters */
.word 0
.word 'N'                       /* a cartridge */
.ascii "RE"                     /* the game's code */
.ascii "E"                      /* North America */
.byte 0                         /* version */
