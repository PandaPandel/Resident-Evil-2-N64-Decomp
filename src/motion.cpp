/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "boot_api.h"
#include "gfx.h"
#include "musyx.h"
#include "snd.h"
#include "movie.h"
#include "mpeg2dec.h"

void motion_vectors(s32 PMV[2][2][2], s32 *dmvector, s32 motion_vertical_field_select[2][2], s32 s,
                          s32 motion_vector_count, s32 mv_format, s32 h_r_size, s32 v_r_size, s32 dmv,
                          s32 mvscale) {
    if (motion_vector_count == 1) {
        if (mv_format == 0 && !dmv) {
            motion_vertical_field_select[1][s] = motion_vertical_field_select[0][s] = Get_Bits(1);
        }
        motion_vector(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    } else {
        motion_vertical_field_select[0][s] = Get_Bits(1);
        motion_vector(PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        motion_vertical_field_select[1][s] = Get_Bits(1);
        motion_vector(PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

void motion_vector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale,
                          s32 full_pel_vector) {
    s32 motion_code;
    s32 motion_residual;

    motion_code = Get_motion_code();
    motion_residual = (h_r_size != 0 && motion_code != 0) ? Get_Bits(h_r_size) : 0;
    decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv) {
        dmvector[0] = Get_dmvector();
    }
    motion_code = Get_motion_code();
    motion_residual = (v_r_size != 0 && motion_code != 0) ? Get_Bits(v_r_size) : 0;
    if (mvscale) {
        PMV[1] >>= 1;
    }
    decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale) {
        PMV[1] <<= 1;
    }
    if (dmv) {
        dmvector[1] = Get_dmvector();
    }
}

void decode_motion_vector(s32 *pred, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector) {
    s32 lim;
    s32 vec;

    lim = 16 << r_size;
    vec = full_pel_vector ? (*pred >> 1) : (*pred);
    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_residual + 1;
        if (vec >= lim) {
            vec -= lim + lim;
        }
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_residual + 1;
        if (vec < -lim) {
            vec += lim + lim;
        }
    }
    *pred = full_pel_vector ? (vec << 1) : vec;
}

/* MSSG motion.c's Dual_Prime_Arithmetic, compiled as C++ here */
void Dual_Prime_Arithmetic(s32 DMV[][2], s32 *dmvector, s32 mvx, s32 mvy) {
    if (picture_structure == 3) {
        if (top_field_first) {
            DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[1][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        DMV[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        DMV[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        if (picture_structure == 1) {
            DMV[0][1]--;
        } else {
            DMV[0][1]++;
        }
    }
}

s32 movie_play_seq(s32 file_id, s32 set_id, s32 song_id) {
    s32 r;

    Cd_read(file_id, (void *)((s32)(gWorkHeap + 0x3B807) & ~7), 0, 0);
    snd_push_group(set_id, 8, 1);
    r = sndSeqPlay((u16)set_id, (u16)song_id, (struct ARR *)((s32)(gWorkHeap + 0x3B807) & ~7), NULL);
    sndSeqVolume(Volume_Bgm * 127U / 100, 0, r, 0);
    return r;
}

void movie_stop_seq(s32 handle) {
    sndSeqStop(handle);
    snd_remove_group(8, 1);
}

void movie_update_sound_cues(void) {
    s32 r;

    if ((gMovieFrameCount & ~1) == gMovieTable[gMovieIndex].voice_frames[gMovieVoiceNum]) {
        if (gMoviePrevVoiceHandle != -1) {
            snd_gsm_stop(gMoviePrevVoiceHandle);
        }
        r = snd_gsm_play(gMovieTable[gMovieIndex].voice_ids[gMovieVoiceNum], gMovieTable[gMovieIndex].voice_rate, 0x7F,
                                 (u32)(gMovieTable[gMovieIndex].voice_vol * Volume_Bgm) / 100, 0x3F, 0x3F, 0);
        gMoviePrevVoiceHandle = gMovieVoiceHandle;
        gMovieVoiceHandle = r;
        gMovieVoiceNum++;
    }
    if ((gMovieFrameCount & ~1) == gMovieTable[gMovieIndex].seq_frames[gMovieSeqNum]) {
        if (gMovieSeqHandle != -1) {
            movie_stop_seq(gMovieSeqHandle);
        }
        gMovieSeqHandle = movie_play_seq(gMovieTable[gMovieIndex].seq_files[gMovieSeqNum],
                                         gMovieTable[gMovieIndex].seq_sets[gMovieSeqNum],
                                                 gMovieTable[gMovieIndex].seq_subs[gMovieSeqNum]);
        gMovieSeqNum++;
    }
}

void movie_stop_sounds(void) {
    if (gMovieVoiceHandle != -1) {
        snd_gsm_stop(gMovieVoiceHandle);
        gMovieVoiceHandle = -1;
    }
    if (gMoviePrevVoiceHandle != -1) {
        snd_gsm_stop(gMoviePrevVoiceHandle);
        gMoviePrevVoiceHandle = -1;
    }
    if (gMovieSeqHandle != -1) {
        movie_stop_seq(gMovieSeqHandle);
        gMovieSeqHandle = -1;
    }
    if (gMovieTable[gMovieIndex].id == 3) {
        sndSilence();
    }
}
