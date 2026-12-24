/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "boot_api.h"
#include "movie.h"
#include "mpeg2dec.h"

/* MSSG global.h's variables. */

u8 scan_zigzag[64] = {
    0, 1, 8, 16, 9, 2, 3, 10,
    17, 24, 32, 25, 18, 11, 4, 5,
    12, 19, 26, 33, 40, 48, 41, 34,
    27, 20, 13, 6, 7, 14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36,
    29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46,
    53, 60, 61, 54, 47, 55, 62, 63,
};

u8 alternate_scan_table[64] = {
    0, 8, 16, 24, 1, 9, 2, 10,
    17, 25, 32, 40, 48, 56, 57, 49,
    41, 33, 26, 18, 3, 11, 4, 12,
    19, 27, 34, 42, 50, 58, 35, 43,
    51, 59, 20, 28, 5, 13, 6, 14,
    21, 29, 36, 44, 52, 60, 37, 45,
    53, 61, 22, 30, 7, 15, 23, 31,
    38, 46, 54, 62, 39, 47, 55, 63,
};

u8 default_intra_quantizer_matrix[64] = {
    8, 16, 19, 22, 26, 27, 29, 34,
    16, 16, 22, 24, 27, 29, 34, 37,
    19, 22, 26, 27, 29, 34, 34, 38,
    22, 22, 26, 27, 29, 34, 37, 40,
    22, 26, 27, 29, 32, 35, 40, 48,
    26, 27, 29, 32, 35, 40, 48, 58,
    26, 27, 29, 34, 38, 46, 56, 69,
    27, 29, 35, 38, 46, 56, 69, 83,
};

u8 Non_Linear_quantizer_scale[32] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 18, 20, 22,
    24, 28, 32, 36, 40, 44, 48, 52, 56, 64, 72, 80, 88, 96, 104, 112,
};

/* YCbCr to RGB, by matrix_coefficients (ISO/IEC 13818-2 table 6-9) */
s32 Inverse_Table_6_9[8][4] = {
    { 117504, 138453, 13954, 34903 },
    { 117504, 138453, 13954, 34903 },
    { 104597, 132201, 25675, 53279 },
    { 104597, 132201, 25675, 53279 },
    { 104448, 132798, 24759, 53109 },
    { 104597, 132201, 25675, 53279 },
    { 104597, 132201, 25675, 53279 },
    { 117579, 136230, 16907, 35559 },
};

/* blocks in a macroblock, by chroma_format - 1 */
s32 Table_6_20[3] = { 6, 8, 12 };

s32 gMovieUnusedWord; /* nothing uses it */
char Error_Text[256];  /* unused */
u8 *backward_reference_frame[3];
u8 *forward_reference_frame[3];
u8 *auxframe[3];
u8 *current_frame[3];
u8 *Clip;
s32 horizontal_size;
s32 vertical_size;
s32 mb_width;
s32 mb_height;
s32 Coded_Picture_Width;
s32 Coded_Picture_Height;
s32 chroma_format;
s32 Chroma_Width;
s32 Chroma_Height;
s32 block_count;
s32 picture_coding_type;
s32 forward_f_code;
s32 backward_f_code;
s32 full_pel_forward_vector;
s32 full_pel_backward_vector;
s32 Fault_Flag;
s32 Verbose_Flag;
s32 progressive_sequence;
s32 f_code_0_0;
s32 f_code_0_1;
s32 f_code_1_0;
s32 f_code_1_1;
s32 intra_dc_precision;
s32 picture_structure;
s32 top_field_first;
s32 frame_pred_frame_dct;
s32 concealment_motion_vectors;
s32 intra_vlc_format;
s32 repeat_first_field;
s32 progressive_frame;
s32 Second_Field;
s32 spatial_temporal_weight_code_table_index;
s32 lower_layer_prediction_horizontal_size;
s32 lower_layer_prediction_vertical_size;
s32 horizontal_subsampling_factor_m;
s32 horizontal_subsampling_factor_n;
s32 vertical_subsampling_factor_m;
s32 vertical_subsampling_factor_n;
s32 lower_layer_temporal_reference;
s32 lower_layer_horizontal_offset;
s32 lower_layer_vertical_offset;
s32 lower_layer_progressive_frame;
s32 lower_layer_deinterlaced_field_select;
u8 *llframe0[3];
u8 *llframe1[3];
s16 *lltmp;
char *Lower_Layer_Picture_Filename; /* unused */
s32 Two_Streams;
s32 gMovieUnused; /* unused */
s32 matrix_coefficients;
s32 System_Stream_Flag;
s32 gMovieNoOutput; /* never set: every picture is shown */
LayerData base;
LayerData enhan;
LayerData *ld;
s32 gMovieFrameNum;

/* MSSG mpeg2dec.c's Initialize_Decoder (the Clip table) and Initialize_Sequence in one, then
   Initialize_Fast_IDCT; no error checks. */
void movie_init_sequence(void) {
    s32 i;
    s32 cc;
    s32 size;

    /* Clip table. FAKE, the do-while: the game has a barrier to sched2 before the call and one after the store
       (without them 6 instructions differ). Without the first, 1024 goes up among the register saves (4 differ);
       without the second, the store sinks below i = -384 (2 differ). */
    do {
        Clip = (u8 *)movie_heap_alloc(1024);

        Clip += 384;
    } while (0);

    for (i = -384; i < 640; i++) {
        Clip[i] = (i < 0) ? 0 : ((i > 255) ? 255 : i);
    }

    /* force MPEG-1 parameters for proper decoder behavior */
    if (!base.MPEG2_Flag) {
        progressive_sequence = 1;
        progressive_frame = 1;
        picture_structure = FRAME_PICTURE;
        frame_pred_frame_dct = 1;
        chroma_format = CHROMA420;
        matrix_coefficients = 5;
    }

    /* round to nearest multiple of coded macroblocks */
    mb_width = (horizontal_size + 15) / 16;
    mb_height = (base.MPEG2_Flag && !progressive_sequence) ? 2 * ((vertical_size + 31) / 32)
                                                                            : (vertical_size + 15) / 16;

    Coded_Picture_Width = 16 * mb_width;
    Coded_Picture_Height = 16 * mb_height;

    Chroma_Width = (chroma_format == CHROMA444) ? Coded_Picture_Width : Coded_Picture_Width >> 1;
    Chroma_Height = (chroma_format != CHROMA420) ? Coded_Picture_Height : Coded_Picture_Height >> 1;

    block_count = Table_6_20[chroma_format - 1];

    for (cc = 0; cc < 3; cc++) {
        if (cc == 0) {
            size = Coded_Picture_Width * Coded_Picture_Height;
        } else {
            size = Chroma_Width * Chroma_Height;
        }

        backward_reference_frame[cc] = movie_heap_alloc(size);
        forward_reference_frame[cc] = movie_heap_alloc(size);
        auxframe[cc] = movie_heap_alloc(size);

        if (base.scalable_mode == SC_SPAT) {
            llframe0[cc] = movie_heap_alloc((lower_layer_prediction_horizontal_size * lower_layer_prediction_vertical_size) / (cc ? 4 : 1));
            llframe1[cc] = movie_heap_alloc((lower_layer_prediction_horizontal_size * lower_layer_prediction_vertical_size) / (cc ? 4 : 1));
        }
    }

    if (base.scalable_mode == SC_SPAT) {
        lltmp = movie_heap_alloc(lower_layer_prediction_horizontal_size * ((lower_layer_prediction_vertical_size * vertical_subsampling_factor_n) / vertical_subsampling_factor_m) * sizeof(s16));
    }

    Initialize_Fast_IDCT();
}

void movie_unused_stub1(void) {

}

void movie_unused_stub2(void) {

}

/* the next picture: decode it, then read the next header (movie_play tests the result) */
s32 movie_decode_next_picture(void) {
    Decode_Picture(gMovieFrameNum);
    gMovieFrameNum++;
    return mpeg_read_headers();
}

void movie_clear_side_borders(u32 *buf) {
    u32 border = (gMovieTable[gMovieIndex].screen_width - gMovieTable[gMovieIndex].width) >> 1;
    u32 y;
    u32 x;

    y = 0;
    while (1) {
        if (y >= gMovieTable[gMovieIndex].height) {
            break;
        }
        for (x = 0; x < border; x++) {
            buf[x] = 0;
            buf[x + border + gMovieTable[gMovieIndex].width] = 0;
        }
        y++;
        buf += gMovieTable[gMovieIndex].screen_width;
    }
}

/* plays the movie: MSSG's Decode_Bitstream/video_sequence loop with the game's frame-buffer
   swap; frames_left counts frames down by two unless it is 0xFF */
void movie_play(s32 mode, s32 hold_frames, u8 frames_left) {
    Initialize_Buffer();
    if (mpeg_read_headers()) {
        movie_init_sequence();
        gMovieFrameNum = 0;
        movie_decode_next_picture();
        if (mode == 1) {
            movie_decode_next_picture();
            gMovieFrameReady = mode;
            gMovieConvertBufferIndex = gMovieShownBufferIndex ^ 1;
            movie_queue_frame_convert(gMovieDecodedPlanes,gMovieFrameBuffers[gMovieShownBufferIndex ^ 1]);
            osRecvMesg(&gMovieRspQueue, NULL, 1);
            if (gMovieBordersCleared[gMovieConvertBufferIndex] == 0) {
                movie_clear_side_borders((u32 *)gMovieFrameBuffers[gMovieConvertBufferIndex]);
                gMovieBordersCleared[gMovieConvertBufferIndex] = mode;
            }
            movie_set_vi_mode();
            osViSwapBuffer((void *) gMovieFrameBuffers[gMovieShownBufferIndex ^ 1]);
        }
        while (movie_decode_next_picture()) {
            movie_update_sound_cues();
            gMovieFrameReady = 1;
            if (gMovieState == 0) {
                gMovieNextState = 4;
            }
            if (!(gMovieTable[gMovieIndex].flags & MOVIE_NO_SKIP) && movie_count_skip_button_held()) {
                gMovieSkipped = 1;
                while (gMovieState != 3) {
                }
                goto end;
            }
            osRecvMesg(&gMovieRspQueue, NULL, 1);
            if (gMovieBordersCleared[gMovieConvertBufferIndex] == 0) {
                movie_clear_side_borders((u32 *)gMovieFrameBuffers[gMovieConvertBufferIndex]);
                gMovieBordersCleared[gMovieConvertBufferIndex] = 1;
            }
            if (frames_left != 0xFF) {
                frames_left -= 2;
                if (frames_left == 0) {
                    goto done;
                }
            }
        }
        gMovieFrameReady = 1;
        movie_set_output_frame(backward_reference_frame);
        osRecvMesg(&gMovieRspQueue, NULL, 1);
        if (mode == 4 && hold_frames == 0) {
            while (gMovieState != 3) {
            }
        }
    done:
        if (hold_frames != 0) {
            gMovieHoldTicks = hold_frames * 2;
            while (gMovieState != 3) {
            }
            while (gMovieState == 3) {
                movie_update_sound_cues();
            }
        }
    }
end:
    biniosim_close(base.Infile);
}

/* MSSG recon.c's form_predictions, without its "invalid motion_type" printfs */
void form_predictions(s32 bx, s32 by, s32 macroblock_type, s32 motion_type, s32 PMV[2][2][2],
                          s32 motion_vertical_field_select[2][2], s32 dmvector[2], s32 stwtype) {
    s32 currentfield;
    u8 **predframe;
    s32 DMV[2][2];
    s32 stwtop, stwbot;

    stwtop = stwtype % 3; /* 0:temporal, 1:(spat+temp)/2, 2:spatial */
    stwbot = stwtype / 3;

    if ((macroblock_type & MACROBLOCK_MOTION_FORWARD) || (picture_coding_type == P_TYPE)) {
        if (picture_structure == FRAME_PICTURE) {
            if ((motion_type == MC_FRAME) || !(macroblock_type & MACROBLOCK_MOTION_FORWARD)) {
                /* frame-based prediction (broken into top and bottom halves
                   for spatial scalability prediction purposes) */
                if (stwtop < 2) {
                    form_prediction(forward_reference_frame, 0, current_frame, 0, Coded_Picture_Width,
                                         Coded_Picture_Width << 1, 16, 8, bx, by, PMV[0][0][0], PMV[0][0][1],
                                         stwtop);
                }

                if (stwbot < 2) {
                    form_prediction(forward_reference_frame, 1, current_frame, 1, Coded_Picture_Width,
                                         Coded_Picture_Width << 1, 16, 8, bx, by, PMV[0][0][0], PMV[0][0][1],
                                         stwbot);
                }
            } else if (motion_type == MC_FIELD) { /* field-based prediction */
                /* top field prediction */
                if (stwtop < 2) {
                    form_prediction(forward_reference_frame, motion_vertical_field_select[0][0],
                                         current_frame, 0, Coded_Picture_Width << 1, Coded_Picture_Width << 1,
                                         16, 8, bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, stwtop);
                }

                /* bottom field prediction */
                if (stwbot < 2) {
                    form_prediction(forward_reference_frame, motion_vertical_field_select[1][0],
                                         current_frame, 1, Coded_Picture_Width << 1, Coded_Picture_Width << 1,
                                         16, 8, bx, by >> 1, PMV[1][0][0], PMV[1][0][1] >> 1, stwbot);
                }
            } else if (motion_type == MC_DMV) { /* dual prime prediction */
                /* calculate derived motion vectors */
                Dual_Prime_Arithmetic(DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);

                if (stwtop < 2) {
                    /* predict top field from top field */
                    form_prediction(forward_reference_frame, 0, current_frame, 0, Coded_Picture_Width << 1,
                                         Coded_Picture_Width << 1, 16, 8, bx, by >> 1, PMV[0][0][0],
                                         PMV[0][0][1] >> 1, 0);

                    /* predict and add to top field from bottom field */
                    form_prediction(forward_reference_frame, 1, current_frame, 0, Coded_Picture_Width << 1,
                                         Coded_Picture_Width << 1, 16, 8, bx, by >> 1, DMV[0][0], DMV[0][1], 1);
                }

                if (stwbot < 2) {
                    /* predict bottom field from bottom field */
                    form_prediction(forward_reference_frame, 1, current_frame, 1, Coded_Picture_Width << 1,
                                         Coded_Picture_Width << 1, 16, 8, bx, by >> 1, PMV[0][0][0],
                                         PMV[0][0][1] >> 1, 0);

                    /* predict and add to bottom field from top field */
                    form_prediction(forward_reference_frame, 0, current_frame, 1, Coded_Picture_Width << 1,
                                         Coded_Picture_Width << 1, 16, 8, bx, by >> 1, DMV[1][0], DMV[1][1], 1);
                }
            }
        } else { /* TOP_FIELD or BOTTOM_FIELD */
            /* field picture */
            currentfield = (picture_structure == BOTTOM_FIELD);

            /* determine which frame to use for prediction */
            if ((picture_coding_type == P_TYPE) && Second_Field
                && (currentfield != motion_vertical_field_select[0][0])) {
                predframe = backward_reference_frame; /* same frame */
            } else {
                predframe = forward_reference_frame; /* previous frame */
            }

            if ((motion_type == MC_FIELD) || !(macroblock_type & MACROBLOCK_MOTION_FORWARD)) {
                /* field-based prediction */
                if (stwtop < 2) {
                    form_prediction(predframe, motion_vertical_field_select[0][0], current_frame, 0,
                                         Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 16, bx, by,
                                         PMV[0][0][0], PMV[0][0][1], stwtop);
                }
            } else if (motion_type == MC_16X8) {
                if (stwtop < 2) {
                    form_prediction(predframe, motion_vertical_field_select[0][0], current_frame, 0,
                                         Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 8, bx, by,
                                         PMV[0][0][0], PMV[0][0][1], stwtop);

                    /* determine which frame to use for lower half prediction */
                    if ((picture_coding_type == P_TYPE) && Second_Field
                        && (currentfield != motion_vertical_field_select[1][0])) {
                        predframe = backward_reference_frame; /* same frame */
                    } else {
                        predframe = forward_reference_frame; /* previous frame */
                    }

                    form_prediction(predframe, motion_vertical_field_select[1][0], current_frame, 0,
                                         Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 8, bx, by + 8,
                                         PMV[1][0][0], PMV[1][0][1], stwtop);
                }
            } else if (motion_type == MC_DMV) { /* dual prime prediction */
                if (Second_Field) {
                    predframe = backward_reference_frame; /* same frame */
                } else {
                    predframe = forward_reference_frame; /* previous frame */
                }

                /* calculate derived motion vectors */
                Dual_Prime_Arithmetic(DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);

                /* predict from field of same parity */
                form_prediction(forward_reference_frame, currentfield, current_frame, 0,
                                     Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 16, bx, by,
                                     PMV[0][0][0], PMV[0][0][1], 0);

                /* predict from field of opposite parity */
                form_prediction(predframe, !currentfield, current_frame, 0, Coded_Picture_Width << 1,
                                     Coded_Picture_Width << 1, 16, 16, bx, by, DMV[0][0], DMV[0][1], 1);
            }
        }

        stwtop = stwbot = 1;
    }

    if (macroblock_type & MACROBLOCK_MOTION_BACKWARD) {
        if (picture_structure == FRAME_PICTURE) {
            if (motion_type == MC_FRAME) {
                /* frame-based prediction */
                if (stwtop < 2) {
                    form_prediction(backward_reference_frame, 0, current_frame, 0, Coded_Picture_Width,
                                         Coded_Picture_Width << 1, 16, 8, bx, by, PMV[0][1][0], PMV[0][1][1],
                                         stwtop);
                }

                if (stwbot < 2) {
                    form_prediction(backward_reference_frame, 1, current_frame, 1, Coded_Picture_Width,
                                         Coded_Picture_Width << 1, 16, 8, bx, by, PMV[0][1][0], PMV[0][1][1],
                                         stwbot);
                }
            } else { /* field-based prediction */
                /* top field prediction */
                if (stwtop < 2) {
                    form_prediction(backward_reference_frame, motion_vertical_field_select[0][1],
                                         current_frame, 0, Coded_Picture_Width << 1, Coded_Picture_Width << 1,
                                         16, 8, bx, by >> 1, PMV[0][1][0], PMV[0][1][1] >> 1, stwtop);
                }

                /* bottom field prediction */
                if (stwbot < 2) {
                    form_prediction(backward_reference_frame, motion_vertical_field_select[1][1],
                                         current_frame, 1, Coded_Picture_Width << 1, Coded_Picture_Width << 1,
                                         16, 8, bx, by >> 1, PMV[1][1][0], PMV[1][1][1] >> 1, stwbot);
                }
            }
        } else { /* TOP_FIELD or BOTTOM_FIELD */
            /* field picture */
            if (motion_type == MC_FIELD) {
                /* field-based prediction */
                form_prediction(backward_reference_frame, motion_vertical_field_select[0][1], current_frame,
                                     0, Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 16, bx, by,
                                     PMV[0][1][0], PMV[0][1][1], stwtop);
            } else if (motion_type == MC_16X8) {
                form_prediction(backward_reference_frame, motion_vertical_field_select[0][1], current_frame,
                                     0, Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 8, bx, by,
                                     PMV[0][1][0], PMV[0][1][1], stwtop);

                form_prediction(backward_reference_frame, motion_vertical_field_select[1][1], current_frame,
                                     0, Coded_Picture_Width << 1, Coded_Picture_Width << 1, 16, 8, bx, by + 8,
                                     PMV[1][1][0], PMV[1][1][1], stwtop);
            }
        }
    }
}

void form_prediction(u8 *src[], s32 sfield, u8 *dst[], s32 dfield, s32 lx, s32 lx2, s32 w, s32 h,
                          s32 x, s32 y, s32 dx, s32 dy, s32 average_flag) {
    /* Y */
    form_component_prediction(src[0] + (sfield ? lx2 >> 1 : 0), dst[0] + (dfield ? lx2 >> 1 : 0),
                         lx, lx2, w, h, x, y, dx, dy, average_flag);

    if (chroma_format != CHROMA444) {
        lx >>= 1;
        lx2 >>= 1;
        w >>= 1;
        x >>= 1;
        dx /= 2;
    }

    if (chroma_format == CHROMA420) {
        h >>= 1;
        y >>= 1;
        dy /= 2;
    }

    /* Cb */
    form_component_prediction(src[1] + (sfield ? lx2 >> 1 : 0), dst[1] + (dfield ? lx2 >> 1 : 0),
                         lx, lx2, w, h, x, y, dx, dy, average_flag);

    /* Cr */
    form_component_prediction(src[2] + (sfield ? lx2 >> 1 : 0), dst[2] + (dfield ? lx2 >> 1 : 0),
                         lx, lx2, w, h, x, y, dx, dy, average_flag);
}

void form_component_prediction(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy,
                          s32 average_flag) {
    s32 xint;
    s32 yint;
    s32 xh;
    s32 yh;
    u8 *s;
    u8 *d;

    /* half pel scaling for integer vectors */
    xint = dx >> 1;
    yint = dy >> 1;

    /* derive half pel flags */
    xh = dx & 1;
    yh = dy & 1;

    s = src + lx * (y + yint) + x + xint;
    d = dst + lx * y + x;

    if (!xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                movie_pred_avg16(s, d, lx2, h);
            } else {
                movie_pred_avg8(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                movie_pred_copy16(s, d, lx2, h);
            } else {
                movie_pred_copy8(s, d, lx2, h);
            }
        }
    } else if (!xh && yh) {
        if (average_flag) {
            if (w != 8) {
                movie_pred_halfy_avg16(s, d, lx, lx2, h);
            } else {
                movie_pred_halfy_avg8(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                movie_pred_halfy16(s, d, lx, lx2, h);
            } else {
                movie_pred_halfy8(s, d, lx, lx2, h);
            }
        }
    } else if (xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                movie_pred_halfx_avg16(s, d, lx2, h);
            } else {
                movie_pred_halfx_avg8(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                movie_pred_halfx16(s, d, lx2, h);
            } else {
                movie_pred_halfx8(s, d, lx2, h);
            }
        }
    } else {
        if (average_flag) {
            if (w != 8) {
                movie_pred_halfxy_avg16(s, d, lx, lx2, h);
            } else {
                movie_pred_halfxy_avg8(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                movie_pred_halfxy16(s, d, lx, lx2, h);
            } else {
                movie_pred_halfxy8(s, d, lx, lx2, h);
            }
        }
    }
}

/* form_component_prediction's copy (MSSG recon.c), w = 16, unrolled as the game has it */
void movie_pred_copy16(u8 *s, u8 *d, s32 lx2, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
        d[5] = s[5];
        d[6] = s[6];
        d[7] = s[7];
        d[8] = s[8];
        d[9] = s[9];
        d[10] = s[10];
        d[11] = s[11];
        d[12] = s[12];
        d[13] = s[13];
        d[14] = s[14];
        d[15] = s[15];
        s += lx2;
        d += lx2;
    }
}

void movie_pred_copy8(u8 *src, u8 *dst, s32 stride, s32 rows) {
    s32 i;

    for (i = 0; i < rows; i++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        src += stride;
        dst += stride;
    }
}

/* the average with the prediction already in d (MSSG's average_flag), w = 16 */
void movie_pred_avg16(u8 *s, u8 *d, s32 lx2, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32) (d[0] + s[0] + 1) >> 1;
        d[1] = (u32) (d[1] + s[1] + 1) >> 1;
        d[2] = (u32) (d[2] + s[2] + 1) >> 1;
        d[3] = (u32) (d[3] + s[3] + 1) >> 1;
        d[4] = (u32) (d[4] + s[4] + 1) >> 1;
        d[5] = (u32) (d[5] + s[5] + 1) >> 1;
        d[6] = (u32) (d[6] + s[6] + 1) >> 1;
        d[7] = (u32) (d[7] + s[7] + 1) >> 1;
        d[8] = (u32) (d[8] + s[8] + 1) >> 1;
        d[9] = (u32) (d[9] + s[9] + 1) >> 1;
        d[10] = (u32) (d[10] + s[10] + 1) >> 1;
        d[11] = (u32) (d[11] + s[11] + 1) >> 1;
        d[12] = (u32) (d[12] + s[12] + 1) >> 1;
        d[13] = (u32) (d[13] + s[13] + 1) >> 1;
        d[14] = (u32) (d[14] + s[14] + 1) >> 1;
        d[15] = (u32) (d[15] + s[15] + 1) >> 1;
        s += lx2;
        d += lx2;
    }
}

/* the same, w = 8 */
void movie_pred_avg8(u8 *s, u8 *d, s32 lx2, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32) (d[0] + s[0] + 1) >> 1;
        d[1] = (u32) (d[1] + s[1] + 1) >> 1;
        d[2] = (u32) (d[2] + s[2] + 1) >> 1;
        d[3] = (u32) (d[3] + s[3] + 1) >> 1;
        d[4] = (u32) (d[4] + s[4] + 1) >> 1;
        d[5] = (u32) (d[5] + s[5] + 1) >> 1;
        d[6] = (u32) (d[6] + s[6] + 1) >> 1;
        d[7] = (u32) (d[7] + s[7] + 1) >> 1;
        s += lx2;
        d += lx2;
    }
}

/* half-pel x, w = 16: each source byte is kept in one of two temporaries in turn */
void movie_pred_halfx16(u8 *src, u8 *dst, s32 lx2, s32 h) {
    s32 j;
    u32 a, b;
    u8 *s = src;
    u8 *d = dst;

    for (j = 0; j < h; j++) {
        a = s[0];
        b = s[1];
        d[0] = (a + b + 1) >> 1;
        a = s[2];
        d[1] = (b + a + 1) >> 1;
        b = s[3];
        d[2] = (a + b + 1) >> 1;
        a = s[4];
        d[3] = (b + a + 1) >> 1;
        b = s[5];
        d[4] = (a + b + 1) >> 1;
        a = s[6];
        d[5] = (b + a + 1) >> 1;
        b = s[7];
        d[6] = (a + b + 1) >> 1;
        a = s[8];
        d[7] = (b + a + 1) >> 1;
        b = s[9];
        d[8] = (a + b + 1) >> 1;
        a = s[10];
        d[9] = (b + a + 1) >> 1;
        b = s[11];
        d[10] = (a + b + 1) >> 1;
        a = s[12];
        d[11] = (b + a + 1) >> 1;
        b = s[13];
        d[12] = (a + b + 1) >> 1;
        a = s[14];
        d[13] = (b + a + 1) >> 1;
        b = s[15];
        d[14] = (a + b + 1) >> 1;
        d[15] = (b + s[16] + 1) >> 1;
        s += lx2;
        d += lx2;
    }
}

/* half-pel x, w = 8 */
void movie_pred_halfx8(u8 *src, u8 *dst, s32 lx2, s32 h) {
    s32 j;
    u32 a, b;
    u8 *s, *d;

    s = src;
    d = dst;
    for (j = 0; j < h; j++) {
        a = s[0];
        b = s[1];
        d[0] = (a + b + 1) >> 1;
        a = s[2];
        d[1] = (b + a + 1) >> 1;
        b = s[3];
        d[2] = (a + b + 1) >> 1;
        a = s[4];
        d[3] = (b + a + 1) >> 1;
        b = s[5];
        d[4] = (a + b + 1) >> 1;
        a = s[6];
        d[5] = (b + a + 1) >> 1;
        b = s[7];
        d[6] = (a + b + 1) >> 1;
        d[7] = (b + s[8] + 1) >> 1;
        s += lx2;
        d += lx2;
    }
}

/* half-pel x with average_flag, w = 16 */
void movie_pred_halfx_avg16(u8 *src, u8 *dst, s32 lx2, s32 h) {
    s32 j;
    u32 a;
    u32 b;
    u8 *s = src;
    u8 *d = dst;

    for (j = 0; j < h; j++) {
        a = s[0];
        b = s[1];
        d[0] = (d[0] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[2];
        d[1] = (d[1] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[3];
        d[2] = (d[2] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[4];
        d[3] = (d[3] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[5];
        d[4] = (d[4] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[6];
        d[5] = (d[5] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[7];
        d[6] = (d[6] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[8];
        d[7] = (d[7] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[9];
        d[8] = (d[8] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[10];
        d[9] = (d[9] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[11];
        d[10] = (d[10] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[12];
        d[11] = (d[11] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[13];
        d[12] = (d[12] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[14];
        d[13] = (d[13] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[15];
        d[14] = (d[14] + ((a + b + 1) >> 1) + 1) >> 1;
        d[15] = (d[15] + ((b + s[16] + 1) >> 1) + 1) >> 1;
        s += lx2;
        d += lx2;
    }
}

/* half-pel x with average_flag, w = 8 */
void movie_pred_halfx_avg8(u8 *src, u8 *dst, s32 lx2, s32 h) {
    s32 j;
    u32 a;
    u32 b;
    u8 *s;
    u8 *d;

    s = src;
    d = dst;
    for (j = 0; j < h; j++) {
        a = s[0];
        b = s[1];
        d[0] = (d[0] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[2];
        d[1] = (d[1] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[3];
        d[2] = (d[2] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[4];
        d[3] = (d[3] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[5];
        d[4] = (d[4] + ((a + b + 1) >> 1) + 1) >> 1;
        a = s[6];
        d[5] = (d[5] + ((b + a + 1) >> 1) + 1) >> 1;
        b = s[7];
        d[6] = (d[6] + ((a + b + 1) >> 1) + 1) >> 1;
        d[7] = (d[7] + ((b + s[8] + 1) >> 1) + 1) >> 1;
        s += lx2;
        d += lx2;
    }
}

/* MSSG recon.c's recv: the vertical half-pel average, sixteen wide. */
void movie_pred_halfy16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        dp[0] = (u32) (sp[0] + sp2[0] + 1) >> 1;
        dp[1] = (u32) (sp[1] + sp2[1] + 1) >> 1;
        dp[2] = (u32) (sp[2] + sp2[2] + 1) >> 1;
        dp[3] = (u32) (sp[3] + sp2[3] + 1) >> 1;
        dp[4] = (u32) (sp[4] + sp2[4] + 1) >> 1;
        dp[5] = (u32) (sp[5] + sp2[5] + 1) >> 1;
        dp[6] = (u32) (sp[6] + sp2[6] + 1) >> 1;
        dp[7] = (u32) (sp[7] + sp2[7] + 1) >> 1;
        dp[8] = (u32) (sp[8] + sp2[8] + 1) >> 1;
        dp[9] = (u32) (sp[9] + sp2[9] + 1) >> 1;
        dp[10] = (u32) (sp[10] + sp2[10] + 1) >> 1;
        dp[11] = (u32) (sp[11] + sp2[11] + 1) >> 1;
        dp[12] = (u32) (sp[12] + sp2[12] + 1) >> 1;
        dp[13] = (u32) (sp[13] + sp2[13] + 1) >> 1;
        dp[14] = (u32) (sp[14] + sp2[14] + 1) >> 1;
        dp[15] = (u32) (sp[15] + sp2[15] + 1) >> 1;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's recvc: the vertical half-pel average, eight wide. */
void movie_pred_halfy8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        dp[0] = (u32) (sp[0] + sp2[0] + 1) >> 1;
        dp[1] = (u32) (sp[1] + sp2[1] + 1) >> 1;
        dp[2] = (u32) (sp[2] + sp2[2] + 1) >> 1;
        dp[3] = (u32) (sp[3] + sp2[3] + 1) >> 1;
        dp[4] = (u32) (sp[4] + sp2[4] + 1) >> 1;
        dp[5] = (u32) (sp[5] + sp2[5] + 1) >> 1;
        dp[6] = (u32) (sp[6] + sp2[6] + 1) >> 1;
        dp[7] = (u32) (sp[7] + sp2[7] + 1) >> 1;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's recva: recv averaged into d, sixteen wide. */
void movie_pred_halfy_avg16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        dp[0] = (dp[0] + ((u32) (sp[0] + sp2[0] + 1) >> 1) + 1) >> 1;
        dp[1] = (dp[1] + ((u32) (sp[1] + sp2[1] + 1) >> 1) + 1) >> 1;
        dp[2] = (dp[2] + ((u32) (sp[2] + sp2[2] + 1) >> 1) + 1) >> 1;
        dp[3] = (dp[3] + ((u32) (sp[3] + sp2[3] + 1) >> 1) + 1) >> 1;
        dp[4] = (dp[4] + ((u32) (sp[4] + sp2[4] + 1) >> 1) + 1) >> 1;
        dp[5] = (dp[5] + ((u32) (sp[5] + sp2[5] + 1) >> 1) + 1) >> 1;
        dp[6] = (dp[6] + ((u32) (sp[6] + sp2[6] + 1) >> 1) + 1) >> 1;
        dp[7] = (dp[7] + ((u32) (sp[7] + sp2[7] + 1) >> 1) + 1) >> 1;
        dp[8] = (dp[8] + ((u32) (sp[8] + sp2[8] + 1) >> 1) + 1) >> 1;
        dp[9] = (dp[9] + ((u32) (sp[9] + sp2[9] + 1) >> 1) + 1) >> 1;
        dp[10] = (dp[10] + ((u32) (sp[10] + sp2[10] + 1) >> 1) + 1) >> 1;
        dp[11] = (dp[11] + ((u32) (sp[11] + sp2[11] + 1) >> 1) + 1) >> 1;
        dp[12] = (dp[12] + ((u32) (sp[12] + sp2[12] + 1) >> 1) + 1) >> 1;
        dp[13] = (dp[13] + ((u32) (sp[13] + sp2[13] + 1) >> 1) + 1) >> 1;
        dp[14] = (dp[14] + ((u32) (sp[14] + sp2[14] + 1) >> 1) + 1) >> 1;
        dp[15] = (dp[15] + ((u32) (sp[15] + sp2[15] + 1) >> 1) + 1) >> 1;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's recvac: recva, eight wide. */
void movie_pred_halfy_avg8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        dp[0] = (dp[0] + ((u32) (sp[0] + sp2[0] + 1) >> 1) + 1) >> 1;
        dp[1] = (dp[1] + ((u32) (sp[1] + sp2[1] + 1) >> 1) + 1) >> 1;
        dp[2] = (dp[2] + ((u32) (sp[2] + sp2[2] + 1) >> 1) + 1) >> 1;
        dp[3] = (dp[3] + ((u32) (sp[3] + sp2[3] + 1) >> 1) + 1) >> 1;
        dp[4] = (dp[4] + ((u32) (sp[4] + sp2[4] + 1) >> 1) + 1) >> 1;
        dp[5] = (dp[5] + ((u32) (sp[5] + sp2[5] + 1) >> 1) + 1) >> 1;
        dp[6] = (dp[6] + ((u32) (sp[6] + sp2[6] + 1) >> 1) + 1) >> 1;
        dp[7] = (dp[7] + ((u32) (sp[7] + sp2[7] + 1) >> 1) + 1) >> 1;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's rec4: the half-pel average in both directions, sixteen wide. */
void movie_pred_halfxy16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;
    u32 s1;
    u32 s2;
    u32 s3;
    u32 s4;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        s1 = sp[0];
        s3 = sp2[0];
        dp[0] = (s1 + (s2 = sp[1]) + s3 + (s4 = sp2[1]) + 2) >> 2;
        dp[1] = (s2 + (s1 = sp[2]) + s4 + (s3 = sp2[2]) + 2) >> 2;
        dp[2] = (s1 + (s2 = sp[3]) + s3 + (s4 = sp2[3]) + 2) >> 2;
        dp[3] = (s2 + (s1 = sp[4]) + s4 + (s3 = sp2[4]) + 2) >> 2;
        dp[4] = (s1 + (s2 = sp[5]) + s3 + (s4 = sp2[5]) + 2) >> 2;
        dp[5] = (s2 + (s1 = sp[6]) + s4 + (s3 = sp2[6]) + 2) >> 2;
        dp[6] = (s1 + (s2 = sp[7]) + s3 + (s4 = sp2[7]) + 2) >> 2;
        dp[7] = (s2 + (s1 = sp[8]) + s4 + (s3 = sp2[8]) + 2) >> 2;
        dp[8] = (s1 + (s2 = sp[9]) + s3 + (s4 = sp2[9]) + 2) >> 2;
        dp[9] = (s2 + (s1 = sp[10]) + s4 + (s3 = sp2[10]) + 2) >> 2;
        dp[10] = (s1 + (s2 = sp[11]) + s3 + (s4 = sp2[11]) + 2) >> 2;
        dp[11] = (s2 + (s1 = sp[12]) + s4 + (s3 = sp2[12]) + 2) >> 2;
        dp[12] = (s1 + (s2 = sp[13]) + s3 + (s4 = sp2[13]) + 2) >> 2;
        dp[13] = (s2 + (s1 = sp[14]) + s4 + (s3 = sp2[14]) + 2) >> 2;
        dp[14] = (s1 + (s2 = sp[15]) + s3 + (s4 = sp2[15]) + 2) >> 2;
        dp[15] = (s2 + sp[16] + s4 + sp2[16] + 2) >> 2;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's rec4c: the half-pel average in both directions, eight wide. */
void movie_pred_halfxy8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;
    u32 s1;
    u32 s2;
    u32 s3;
    u32 s4;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        s1 = sp[0];
        s3 = sp2[0];
        dp[0] = (s1 + (s2 = sp[1]) + s3 + (s4 = sp2[1]) + 2) >> 2;
        dp[1] = (s2 + (s1 = sp[2]) + s4 + (s3 = sp2[2]) + 2) >> 2;
        dp[2] = (s1 + (s2 = sp[3]) + s3 + (s4 = sp2[3]) + 2) >> 2;
        dp[3] = (s2 + (s1 = sp[4]) + s4 + (s3 = sp2[4]) + 2) >> 2;
        dp[4] = (s1 + (s2 = sp[5]) + s3 + (s4 = sp2[5]) + 2) >> 2;
        dp[5] = (s2 + (s1 = sp[6]) + s4 + (s3 = sp2[6]) + 2) >> 2;
        dp[6] = (s1 + (s2 = sp[7]) + s3 + (s4 = sp2[7]) + 2) >> 2;
        dp[7] = (s2 + sp[8] + s4 + sp2[8] + 2) >> 2;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's rec4a: rec4 averaged into d, sixteen wide. The game keeps each column pair's sum
   + 2 (b) for the next entry instead of MSSG's four-term sums. */
void movie_pred_halfxy_avg16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;
    u32 b;
    u32 s1;
    u32 s2;
    u32 s3;
    u32 s4;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        s1 = sp[0];
        s3 = sp2[0];
        s2 = sp[1];
        s4 = sp2[1];
        b = s2 + s4 + 2;
        dp[0] = (dp[0] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        s1 = sp[2];
        s3 = sp2[2];
        dp[1] = (dp[1] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[3];
        s4 = sp2[3];
        dp[2] = (dp[2] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[4];
        s3 = sp2[4];
        dp[3] = (dp[3] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[5];
        s4 = sp2[5];
        dp[4] = (dp[4] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[6];
        s3 = sp2[6];
        dp[5] = (dp[5] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[7];
        s4 = sp2[7];
        dp[6] = (dp[6] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[8];
        s3 = sp2[8];
        dp[7] = (dp[7] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[9];
        s4 = sp2[9];
        dp[8] = (dp[8] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[10];
        s3 = sp2[10];
        dp[9] = (dp[9] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[11];
        s4 = sp2[11];
        dp[10] = (dp[10] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[12];
        s3 = sp2[12];
        dp[11] = (dp[11] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[13];
        s4 = sp2[13];
        dp[12] = (dp[12] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[14];
        s3 = sp2[14];
        dp[13] = (dp[13] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[15];
        s4 = sp2[15];
        dp[14] = (dp[14] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        dp[15] = (dp[15] + ((b + sp[16] + sp2[16]) >> 2) + 1) >> 1;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}

/* MSSG recon.c's rec4ac: rec4a, eight wide; b works as in movie_pred_halfxy_avg16. */
void movie_pred_halfxy_avg8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h) {
    u8 *dp;
    u8 *sp;
    u8 *sp2;
    s32 j;
    u32 b;
    u32 s1;
    u32 s2;
    u32 s3;
    u32 s4;

    sp = s;
    sp2 = s + lx;
    dp = d;
    for (j = 0; j < h; j++) {
        s1 = sp[0];
        s3 = sp2[0];
        s2 = sp[1];
        s4 = sp2[1];
        b = s2 + s4 + 2;
        dp[0] = (dp[0] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        s1 = sp[2];
        s3 = sp2[2];
        dp[1] = (dp[1] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[3];
        s4 = sp2[3];
        dp[2] = (dp[2] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[4];
        s3 = sp2[4];
        dp[3] = (dp[3] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[5];
        s4 = sp2[5];
        dp[4] = (dp[4] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        s1 = sp[6];
        s3 = sp2[6];
        dp[5] = (dp[5] + ((s1 + s3 + b) >> 2) + 1) >> 1;
        b = s1 + s3 + 2;
        s2 = sp[7];
        s4 = sp2[7];
        dp[6] = (dp[6] + ((s2 + s4 + b) >> 2) + 1) >> 1;
        b = s2 + s4 + 2;
        dp[7] = (dp[7] + ((sp[8] + sp2[8] + b) >> 2) + 1) >> 1;
        sp += lx2;
        sp2 += lx2;
        dp += lx2;
    }
}
