#include "common.h"
#include "game.h"
#include "gfx.h"
#include "main.h"
#include "movie.h"
#include "pad.h"
#include "player.h"

#include "mpeg2dec.h"

volatile s32 gMovieIndex; /* the entry of gMovieTable being played */

/* Asks for movie id: finds its entry in gMovieTable that has the player's bit (MOVIE_CLAIRE under STATUS_CLAIRE,
   else MOVIE_LEON) and sets the flags up, unless a skip is pending and the entry has
   MOVIE_SKIP_WITH_LAST. */
void movie_request(s32 id) {
    u16 mask;
    s32 keep;
    u16 got;

    mask = MOVIE_LEON;
    if (G.Status_flg & STATUS_CLAIRE) {
        mask = MOVIE_CLAIRE;
    }
    gMovieIndex = 0;
    do {
        if (gMovieTable[gMovieIndex].id == id) {
            if (gMovieTable[gMovieIndex].flags & mask) {
                break;
            }
        }
    } while (++gMovieIndex < gMovieCount);
    keep = 0;
    if (gMovieSkipped != 0) {
        if (gMovieTable[gMovieIndex].flags & MOVIE_SKIP_WITH_LAST) {
            keep = 1;
        } else {
            keep = 0;
        }
    }
    if (keep == 0) {
        gMovieSkipped = 0;
        G.System_flg = (G.System_flg | SYS_MOVIE) & ~SYS_MOVIE_STARTED;
        gfx_skip_bg_pass();
        rumble_clear_all();
        gRumbleStopRequested = 1;
    }
}

void movie_finish_restore(void) {
    if (gMovieTable[gMovieIndex].flags & MOVIE_THEN_PICTURE) {
        Bg_set_mode(0, 0);
    }
    if (gMovieTable[gMovieIndex].flags & MOVIE_THEN_BLACK) {
        Bg_set_mode(2, 0);
    }
    if (gMovieTable[gMovieIndex].flags & MOVIE_THEN_WHITE) {
        Bg_set_mode(2, 0xFFFF);
    }
    G.System_flg &= ~SYS_MOVIE_STARTED;
    G.System_flg &= ~SYS_MOVIE;
    if (Flg_ck(G.Common_flg, COMMON_FLG_FADE_IN_AFTER_MOVIE) != 0) {
        Flg_off(G.Common_flg, COMMON_FLG_FADE_IN_AFTER_MOVIE);
        Fade_set(FADE_BLACK, -0x1800, FADE_ALL, 1);
    }
}
