#ifndef OVL_ENTRIES_H
#define OVL_ENTRIES_H

#include "common.h"
#include "game.h"

/* The routines the main program's per-kind table points at (Em_move_tbl_set fills G.Em_ov_mtbl, one row
   per overlay slot). Em_bin_load loads the overlay for a kind from the byte tables gEnemyOverlaysSlot0 and
   gEnemyOverlaysSlot1 (indexed by kind - 0x10, read through gEnemyOverlayTable) by get_overlay_table_entry's overlay
   table, so each entry is one overlay's own function: most at the slot's base, four further in. Kinds 0x1E and 0x29
   share em2e's. Row 1 is the same routine in the second slot, in the copy relocated by 0xCB90 (overlays 39-66): a
   linker name only (undefined_syms.txt). */
void Em110(ENEMY_WORK *pEm);
void Em120(ENEMY_WORK *pEm);
void Em121(ENEMY_WORK *pEm);
void Em122(ENEMY_WORK *pEm);
void Em123(ENEMY_WORK *pEm);
void Em124(ENEMY_WORK *pEm);
void Em125(ENEMY_WORK *pEm);
void Em126(ENEMY_WORK *pEm);
void Em127(ENEMY_WORK *pEm);
void Em128(ENEMY_WORK *pEm);
void Em129(ENEMY_WORK *pEm);
void Em12a(ENEMY_WORK *pEm);
void Em12b(ENEMY_WORK *pEm);
void Em12c(ENEMY_WORK *pEm);
void Em12d(ENEMY_WORK *pEm);
void Em12e(ENEMY_WORK *pEm);
void Em12f(ENEMY_WORK *pEm);
void Em130(ENEMY_WORK *pEm);
void Em131(ENEMY_WORK *pEm);
void Em133(ENEMY_WORK *pEm);
void Em134(ENEMY_WORK *pEm);
void Em136(ENEMY_WORK *pEm);
void Em137(ENEMY_WORK *pEm);
void Em138(ENEMY_WORK *pEm);
void Em13a(ENEMY_WORK *pEm);
void Em13b(ENEMY_WORK *pEm);
void Em13e(ENEMY_WORK *pEm);
void Em13f(ENEMY_WORK *pEm);

void Em110_slot1(ENEMY_WORK *);
void Em120_slot1(ENEMY_WORK *);
void Em121_slot1(ENEMY_WORK *);
void Em122_slot1(ENEMY_WORK *);
void Em123_slot1(ENEMY_WORK *);
void Em124_slot1(ENEMY_WORK *);
void Em125_slot1(ENEMY_WORK *);
void Em126_slot1(ENEMY_WORK *);
void Em127_slot1(ENEMY_WORK *);
void Em128_slot1(ENEMY_WORK *);
void Em129_slot1(ENEMY_WORK *);
void Em12a_slot1(ENEMY_WORK *);
void Em12b_slot1(ENEMY_WORK *);
void Em12c_slot1(ENEMY_WORK *);
void Em12d_slot1(ENEMY_WORK *);
void Em12e_slot1(ENEMY_WORK *);
void Em12f_slot1(ENEMY_WORK *);
void Em130_slot1(ENEMY_WORK *);
void Em131_slot1(ENEMY_WORK *);
void Em133_slot1(ENEMY_WORK *);
void Em134_slot1(ENEMY_WORK *);
void Em136_slot1(ENEMY_WORK *);
void Em137_slot1(ENEMY_WORK *);
void Em138_slot1(ENEMY_WORK *);
void Em13a_slot1(ENEMY_WORK *);
void Em13b_slot1(ENEMY_WORK *);
void Em13e_slot1(ENEMY_WORK *);
void Em13f_slot1(ENEMY_WORK *);

#endif
