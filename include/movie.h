#ifndef MOVIE_H
#define MOVIE_H

/* The movies' side the rest of the game sees. */

#include "common.h"
#include "boot_api.h"
#include "game.h"

/* movie_play.cpp */
void movie_play_list(void);

/* movie_request.cpp */
void movie_request(s32 id);

/* movie_frame.cpp */
/* volatile: each use in the code reads them again */
extern volatile s32 gMoviePhase;
extern volatile s32 gMovieState; /* spun on until 3 */
extern volatile s32 gMovieNextState;
extern volatile s32 gMovieWaitCount;
extern volatile s32 gMovieFrameReady;
extern volatile s32 gMovieFrameCount;
extern volatile s32 gMovieHoldTicks;
extern OSMesgQueue gMovieRspQueue; /* the RSP has finished a movie task */
extern volatile s32 gMovieRspTaskKind;
extern volatile s32 gMovieStepCount;
extern volatile s32 gMovieConvertBufferIndex;
void movie_frame_step(void);
void movie_rsp_task_done(void);

/* movie_rsp.cpp */
void movie_queue_frame_convert(u8 **frame, s32 offset);
void movie_queue_frame_copy(s32 src, s32 dst);
void movie_setup_frame_copy(u32 width, u32 height, u32 stride, s32 dst_height, s32 fmt);
void bg_scale_image_rsp(u8 *src, void *dst, u32 srcw, u32 srch, u32 dstw, u32 dsth, s32 pitch);
void movie_setup_frame_convert(u32 width, u32 height, u32 stride, u32 screen_h, s32 fmt);

/* movie_table.c */
extern s32 gMovieCount; /* how many entries gMovieTable has */

#endif
