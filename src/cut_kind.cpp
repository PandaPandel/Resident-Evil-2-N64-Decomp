#include "common.h"
#include "boot_api.h"
#include "room.h"

/* One entry of the sorted table gCutKindTable: an id and its kind. */
typedef struct {
    u32 kind : 3;
    u32 id : 29;
} CutKindEntry;

CutKindEntry gCutKindTable[0x1D9];

/* Binary-searches the table for key: its kind, or 5 if it is not there. */
u32 lookup_cut_kind(u32 key) {
    s32 lo;
    s32 hi;
    s32 mid;
    u32 kind;

    lo = -1;
    hi = 0x1D9;
    do {
        mid = (hi + lo) / 2;
        if (gCutKindTable[mid].id >= key) {
            hi = mid;
        } else {
            lo = mid;
        }
    } while (hi - lo >= 2);
    if (key == gCutKindTable[hi].id) {
        kind = gCutKindTable[hi].kind;
    } else {
        kind = 5;
    }
    return kind;
}

/* Reads the table gCutKindTable from file 0xFD6. */
void load_cut_kind_table(void) {
    Cd_read(0xFD6, gCutKindTable, 0, 0);
}
