#include "common.h"
#include "boot_api.h"
#include "movie.h"

#include "mpeg2dec.h"

/* The movie being played. The counters are volatile: each use in the code reads them again. */
volatile s32 gMoviePhase;
volatile s32 gMovieState;
volatile s32 gMovieNextState;
volatile s32 gMovieWaitCount;
volatile s32 gMovieFrameReady;
volatile s32 gMovieFrameCount;
volatile s32 gMovieHoldTicks;
OSMesgQueue gMovieRspQueue; /* the RSP has finished a movie task */
volatile s32 gMovieRspTaskKind;
volatile s32 gMovieStepCount;
volatile s32 gMovieConvertBufferIndex;
OSMesg gMovieRspQueueMsgs[1];

void movie_init_rsp_state(void) {
    osCreateMesgQueue(&gMovieRspQueue, gMovieRspQueueMsgs, 1);
    gMovieNextState = 0;
    gMovieState = gMovieNextState;
    gMovieRspTaskKind = 0;
    gMovieStepCount = 0;
    gMoviePhase = 3;
}


void movie_frame_step(void) {
    s32 state;

    gMovieState = gMovieNextState;
    state = gMovieState;
    switch (state) {
    case 0:
        gMovieFrameCount = 0;
        gMovieHoldTicks = 0;
        break;
    case 1:
        while (gMovieRspTaskKind != 0) {
        }
        movie_queue_frame_copy(gMovieFrameBuffers[gMovieShownBufferIndex ^ 1],
                               gMovieFrameBuffers[gMovieShownBufferIndex]);
        gMovieWaitCount = 0;
        gMovieNextState = 2;
        gMovieFrameCount++;
        break;
    case 2:
        gMovieWaitCount++;
        gMovieShownBufferIndex ^= 1;
        osViSwapBuffer((void *) gMovieFrameBuffers[gMovieShownBufferIndex]);
        gMovieNextState = 3;
        break;
    case 3:
        gMovieWaitCount = 0;
        if (gMovieHoldTicks != 0) {
            if (movie_count_skip_button_held() != 0) {
                gMovieSkipped = 1;
                gMovieHoldTicks = 0;
            } else {
                if (!(gMovieHoldTicks & 1)) {
                    gMovieFrameCount++;
                }
                gMovieHoldTicks--;
            }
        } else {
            gMovieNextState = 4;
        }
        break;
    case 4:
        gMovieWaitCount++;
        if (gMovieFrameReady != 0) {
            gMovieFrameReady = 0;
            gMovieConvertBufferIndex = gMovieShownBufferIndex ^ 1;
            movie_queue_frame_convert(gMovieDecodedPlanes, gMovieFrameBuffers[gMovieShownBufferIndex ^ 1]);
            gMovieFrameCount++;
            gMovieNextState = 1;
        }
        break;
    }
    gMovieStepCount++;
}

/* Called when the RSP is done: clears the task's kind, after a message to gMovieRspQueue when it was 1
   (movie_queue_frame_convert). One clearing store per case (one for 2 and 4: 7 instructions differ). */
void movie_rsp_task_done(void) {
    switch ((u32)gMovieRspTaskKind) {
    case 1:
        osSendMesg(&gMovieRspQueue, 0, 0);
        gMovieRspTaskKind = 0;
        break;
    case 2:
        gMovieRspTaskKind = 0;
        break;
    case 4:
        gMovieRspTaskKind = 0;
        break;
    }
}
