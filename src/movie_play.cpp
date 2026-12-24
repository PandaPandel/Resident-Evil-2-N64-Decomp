#include "common.h"
#include "boot_api.h"
#include "gfx.h"
#include "main.h"
#include "movie.h"
#include "pad_history.h"
#include "sched.h"
#include "game.h"
#include "mpeg2dec.h"

volatile s32 gMovieFileNum;  /* the file in the movie's list */
volatile s32 gMovieVoiceNum; /* the next of its voice lines */
volatile s32 gMovieSeqNum;   /* and of its sequences */
volatile s32 gMovieSkipped; /* the skip button ended it */
volatile s32 gMovieVoiceHandle;
volatile s32 gMoviePrevVoiceHandle;
volatile s32 gMovieSeqHandle;
s32 gMovieSavedScreenMode;
volatile s32 gMovieBordersCleared[2];
Pad *gMoviePadHistory;

void movie_build_vi_mode(u16 width, u16 height) {
    OSViMode mode;

    mode = *((osTvType == 2) ? &osViModeTable[OS_VI_MPAL_LPN2] : &osViModeTable[OS_VI_NTSC_LPN2]);
    mode.comRegs.width = 0x108;
    mode.fldRegs[0].origin = 0x838;
    mode.fldRegs[1].origin = 0x418;
    mode.comRegs.xScale = 0x1A6;
    mode.fldRegs[0].yScale = 0x300;
    mode.fldRegs[1].yScale = 0x300;
    mode.comRegs.hStart = 0x6802F0;
    mode.fldRegs[0].vStart = 0x7301AD;
    mode.fldRegs[1].vStart = 0x7501AF;
    gViNextMode = mode;
}

void movie_set_vi_mode(void) {
    movie_build_vi_mode(gMovieTable[gMovieIndex].screen_width, gMovieTable[gMovieIndex].screen_height);
    gViMode = gViNextMode;
    osViSetMode(&gViMode);
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    osViSetSpecialFeatures(OS_VI_GAMMA_DITHER_OFF);
    osViSetSpecialFeatures(OS_VI_DIVOT_OFF);
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
}

void movie_get_pad_history(void) {
    gMoviePadHistory = gPadHistoryHandle->get(0);
}

/* For how many readings START has been held. */
s32 movie_count_skip_button_held(void) {
    gPadHistoryHandle->push_all();
    return gMoviePadHistory->history->count_held(START_BUTTON);
}

/* plays the entry's list of movies (gMovieTable[].files, up to 40, -1 ends it); a file that is missing
   becomes file 0x9AF. */
void movie_play_list(void) {
    s32 mode;

    gMovieSavedScreenMode = screen_get_mode();
    gMovieBordersCleared[1] = 0;
    gMovieBordersCleared[0] = 0;
    gBootHeapStart = gBgDepthImage;
    gMovieFileNum = 0;
    gMovieVoiceNum = 0;
    gMovieSeqNum = 0;
    gMovieVoiceHandle = -1;
    gMoviePrevVoiceHandle = -1;
    gMovieSeqHandle = -1;
    gMovieShownBufferIndex = *(s32 *) &gIsDrawingToFrameBuffer0 != 0; /* read as a word here, a byte everywhere else */
    movie_get_pad_history();
    movie_init_rsp_state();
    G.System_flg |= SYS_MOVIE_STARTED;
    do {
        if (gMovieTable[gMovieIndex].files[gMovieFileNum] == -1 ||
            asset_get_decoded_size(gMovieTable[gMovieIndex].files[gMovieFileNum]) == 0) {
            gMovieTable[gMovieIndex].files[gMovieFileNum] = 0x9AF;
            gMovieTable[gMovieIndex].hold_frames[gMovieFileNum] = 0x10;
        }
        movie_open(gMovieTable[gMovieIndex].files[gMovieFileNum]);
        if (gMovieFileNum == 0) {
            mode = 1;
        } else if (gMovieTable[gMovieIndex].files[gMovieFileNum + 1] == -1 || gMovieFileNum + 1 == 40) {
            mode = 4;
        } else {
            mode = 2;
        }
        movie_play(mode, gMovieTable[gMovieIndex].hold_frames[gMovieFileNum],
                             gMovieTable[gMovieIndex].frame_counts[gMovieFileNum]);
        gMovieFileNum++;
    } while (gMovieSkipped == 0 && gMovieTable[gMovieIndex].files[gMovieFileNum] != -1);
    movie_stop_sounds();
    gMovieLastFrameBuffer = gMovieFrameBuffers[gMovieShownBufferIndex];
    movie_finish_restore();
    screen_apply_vi_mode(gMovieSavedScreenMode);
    gMoviePhase = 4;
}
