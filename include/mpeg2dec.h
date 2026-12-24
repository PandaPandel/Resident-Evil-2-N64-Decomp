/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#ifndef MPEG2DEC_H
#define MPEG2DEC_H

#include "common.h"
#include "boot_api.h"

/* The decoder's numbers. The names are mpeg2decode's own (the MPEG Software Simulation Group's mpeg2dec.h), as far as
   the game's code uses them. */

/* the start codes of the stream */
#define PICTURE_START_CODE   0x100
#define SLICE_START_CODE_MIN 0x101
#define SLICE_START_CODE_MAX 0x1AF
#define USER_DATA_START_CODE 0x1B2
#define SEQUENCE_HEADER_CODE 0x1B3
#define EXTENSION_START_CODE 0x1B5
#define SEQUENCE_END_CODE    0x1B7
#define GROUP_START_CODE     0x1B8

/* what an extension is (after EXTENSION_START_CODE) */
#define SEQUENCE_EXTENSION_ID                  1
#define SEQUENCE_DISPLAY_EXTENSION_ID          2
#define QUANT_MATRIX_EXTENSION_ID              3
#define SEQUENCE_SCALABLE_EXTENSION_ID         5
#define PICTURE_DISPLAY_EXTENSION_ID           7
#define PICTURE_CODING_EXTENSION_ID            8
#define PICTURE_SPATIAL_SCALABLE_EXTENSION_ID  9
#define PICTURE_TEMPORAL_SCALABLE_EXTENSION_ID 10

/* picture_coding_type */
#define I_TYPE 1
#define P_TYPE 2
#define B_TYPE 3
#define D_TYPE 4

/* picture_structure */
#define TOP_FIELD     1
#define BOTTOM_FIELD  2
#define FRAME_PICTURE 3

/* chroma_format */
#define CHROMA420 1
#define CHROMA422 2
#define CHROMA444 3

/* scalable_mode */
#define SC_NONE 0
#define SC_DP   1
#define SC_SPAT 2
#define SC_SNR  3
#define SC_TEMP 4

/* macroblock_type, SNRmb_type */
#define MACROBLOCK_INTRA                        0x01
#define MACROBLOCK_PATTERN                      0x02
#define MACROBLOCK_MOTION_BACKWARD              0x04
#define MACROBLOCK_MOTION_FORWARD               0x08
#define MACROBLOCK_QUANT                        0x10
#define SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG       0x20
#define PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS 0x40

/* motion_type: 2 is MC_FRAME in a frame picture, MC_16X8 in a field */
#define MC_FIELD 1
#define MC_FRAME 2
#define MC_16X8  2
#define MC_DMV   3

/* mv_format */
#define MV_FIELD 0
#define MV_FRAME 1
/* A bit-reader state (ld points at one of two); fields by offset. */
typedef struct LayerData {
    /* 0x000 */ u8 *Rdbfr;   /* the read buffer */
    /* 0x004 */ s32 Infile;
    /* 0x008 */ u8 *Rdptr;   /* the read pointer */
    /* 0x00C */ u32 Bfr;
    /* 0x010 */ s32 Incnt;
    /* 0x014 */ s32 Bitcnt;
    /* 0x018 */ u8 *Rdmax;  /* the end of the current packet */
    /* 0x01C */ s32 intra_quantizer_matrix[64];  /* the four 8x8 quantiser matrices, filled in zig-zag order */
    /* 0x11C */ s32 non_intra_quantizer_matrix[64];
    /* 0x21C */ s32 chroma_intra_quantizer_matrix[64];
    /* 0x31C */ s32 chroma_non_intra_quantizer_matrix[64];
    /* 0x41C */ s32 MPEG2_Flag; /* this and the next six: MSSG's layer_data names */
    /* 0x420 */ s32 scalable_mode;
    /* 0x424 */ s32 q_scale_type;
    /* 0x428 */ s32 alternate_scan;
    /* 0x42C */ s32 pict_scal;
    /* 0x430 */ s32 pri_brk;
    /* 0x434 */ s32 quantizer_scale;
    /* 0x438 */ s16 block[12][64]; /* a macroblock's 8x8 blocks of coefficients */
} LayerData; /* size = 0xA38, the distance between base and enhan */

/* The uninitialised variables, in the order the game has them: the C++ compiler places each where it is first
   declared. */
/* the movie file's reader and the frame shown */
extern s32 gMovieReadPos; /* where in the file the next read starts */
extern s32 gMovieReadBuffer; /* 0x1000 bytes of the movie heap */
extern s32 gMovieReadBytesLeft; /* unread bytes at the buffer's end */
extern s32 gMovieBytesLeft; /* of the file, not yet handed out */
extern s32 gMovieFrameBuffers[2]; /* gFrameBuffer0 and gSecondFramebuffer (movie_open) */
extern volatile u8 gMovieShownBufferIndex;
extern u8 *gMovieDecodedPlanes[3]; /* the frame to show (Y, Cb, Cr), set by movie_set_output_frame */

/* the movie heap */
extern s32 gMovieHeapBanks[1]; /* each bank's start */
extern u32 gMovieHeapUsed; /* bytes used of the current bank */
extern s32 gMovieHeapBank; /* the current bank */

/* the movie list's player */
extern volatile s32 gMovieFileNum; /* the file in the movie's list */
extern volatile s32 gMovieVoiceNum; /* the next of its voice lines */
extern volatile s32 gMovieSeqNum; /* and of its sequences */
extern volatile s32 gMovieSkipped; /* the skip button ended it */
extern volatile s32 gMovieVoiceHandle;
extern volatile s32 gMoviePrevVoiceHandle;
extern volatile s32 gMovieSeqHandle;
extern s32 gMovieSavedScreenMode;
extern volatile s32 gMovieBordersCleared[2];

/* MSSG global.h */
extern s32 gMovieUnusedWord; /* nothing uses it */
extern char Error_Text[256];
extern u8 *backward_reference_frame[3];
extern u8 *forward_reference_frame[3];
extern u8 *auxframe[3];
extern u8 *current_frame[3];
extern u8 *Clip;
extern s32 horizontal_size;
extern s32 vertical_size;
extern s32 mb_width;
extern s32 mb_height;
extern s32 Coded_Picture_Width;
extern s32 Coded_Picture_Height;
extern s32 chroma_format;
extern s32 Chroma_Width;
extern s32 Chroma_Height;
extern s32 block_count;
extern s32 picture_coding_type;
extern s32 forward_f_code;
extern s32 backward_f_code;
extern s32 full_pel_forward_vector;
extern s32 full_pel_backward_vector;
extern s32 Fault_Flag;
extern s32 Verbose_Flag;
extern s32 progressive_sequence;
extern s32 f_code_0_0;
extern s32 f_code_0_1;
extern s32 f_code_1_0;
extern s32 f_code_1_1;
extern s32 intra_dc_precision;
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 frame_pred_frame_dct;
extern s32 concealment_motion_vectors;
extern s32 intra_vlc_format;
extern s32 repeat_first_field;
extern s32 progressive_frame;
extern s32 Second_Field;
extern s32 spatial_temporal_weight_code_table_index;
extern s32 lower_layer_prediction_horizontal_size;
extern s32 lower_layer_prediction_vertical_size;
extern s32 horizontal_subsampling_factor_m;
extern s32 horizontal_subsampling_factor_n;
extern s32 vertical_subsampling_factor_m;
extern s32 vertical_subsampling_factor_n;
extern s32 lower_layer_temporal_reference;
extern s32 lower_layer_horizontal_offset;
extern s32 lower_layer_vertical_offset;
extern s32 lower_layer_progressive_frame;
extern s32 lower_layer_deinterlaced_field_select;
extern u8 *llframe0[3];
extern u8 *llframe1[3];
extern s16 *lltmp;
extern char *Lower_Layer_Picture_Filename;
extern s32 Two_Streams;
extern s32 gMovieUnused;
extern s32 matrix_coefficients;
extern s32 System_Stream_Flag;
extern s32 gMovieNoOutput; /* never set: every picture is shown */
extern LayerData base;
extern LayerData enhan;
extern LayerData *ld;
extern s32 gMovieFrameNum;

/* MSSG idct.c */
extern s16 iclip[1024]; /* a clip table for -512..511 (MSSG idct.c) */
extern s16 *iclp; /* iclip + 512 */

/* A variable-length code table entry: the decoded value and how many bits its code takes. */
typedef struct VlcCode {
    /* 0x0 */ s8 value;
    /* 0x1 */ s8 length;
} VlcCode;

extern VlcCode PMBtab0[];
extern VlcCode PMBtab1[];
extern VlcCode BMBtab0[];
extern VlcCode BMBtab1[];
extern VlcCode spIMBtab[];
extern VlcCode spPMBtab0[];
extern VlcCode spPMBtab1[];
extern VlcCode SNRMBtab[];

void *movie_heap_alloc(u32 size); /* the movie heap's allocator (MSSG's malloc) */

extern u8 scan_zigzag[]; /* the zig-zag scan order */
extern u8 Non_Linear_quantizer_scale[]; /* the non-linear quantiser scale */
extern VlcCode spBMBtab0[];
extern VlcCode spBMBtab1[];
extern VlcCode spBMBtab2[];
extern VlcCode MVtab0[];
extern VlcCode MVtab1[];
extern VlcCode MVtab2[];
extern VlcCode CBPtab0[];
extern VlcCode CBPtab1[];
extern VlcCode CBPtab2[];
extern VlcCode MBAtab1[];
extern VlcCode MBAtab2[];
extern VlcCode DClumtab0[];
extern VlcCode DCchromtab0[]; /* MSSG's DCchromtab0 (Get_Chroma_DC_dct_diff) */
extern VlcCode DCchromtab1[]; /* DCchromtab1 */
extern VlcCode DClumtab1[];

extern u8 default_intra_quantizer_matrix[]; /* the default intra quantiser matrix */

/* An entry (0x112 bytes) of gMovieTable. */
typedef struct MovieEntry {
    /* 0x00 */ u16 id; /* 3: movie_stop_sounds calls sndSilence */
    /* 0x02 */ u16 flags; /* MOVIE_ names in flags.h */
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 screen_width;
    /* 0x0A */ u16 screen_height;
    /* 0x0C */ s16 files[40];  /* the list's movies (file numbers), -1 ends it (movie_play_list) */
    /* 0x5C */ u8 frame_counts[40];  /* each one's frame count, passed to movie_play */
    /* 0x84 */ u8 hold_frames[40];
    /* 0x0AC */ u16 voice_rate;
    /* 0x0AE */ u16 voice_vol;
    /* 0x0B0 */ u8 padB0[0xB2 - 0xB0];
    /* 0x0B2 */ s16 voice_ids[16];
    /* 0x0D2 */ s16 voice_frames[16];
    /* 0x0F2 */ s16 seq_files[4];
    /* 0x0FA */ s16 seq_frames[4];
    /* 0x102 */ s16 seq_subs[4];
    /* 0x10A */ s16 seq_sets[4];
} MovieEntry;

extern volatile s32 gMovieIndex; /* read twice in one expression by movie_set_vi_mode */
extern MovieEntry gMovieTable[];

void Next_Packet(void);
s32 Get_Long(void);
void sequence_extension(void);
void sequence_display_extension(void);
void sequence_scalable_extension(void);
void picture_coding_extension(void);
void picture_temporal_scalable_extension(void);
s32 Get_dmvector(void);
void motion_vectors(s32 PMV[2][2][2], s32 *dmvector, s32 motion_vertical_field_select[2][2], s32 s,
                          s32 motion_vector_count, s32 mv_format, s32 h_r_size, s32 v_r_size, s32 dmv,
                          s32 mvscale);
void motion_vector(s32 *PMV, s32 *dmvector, s32 h_r_size, s32 v_r_size, s32 dmv, s32 mvscale,
                          s32 full_pel_vector);
void Dual_Prime_Arithmetic(s32 DMV[][2], s32 *dmvector, s32 mvx, s32 mvy); /* MSSG motion.c */
extern s32 Table_6_20[3]; /* blocks in a macroblock, by chroma format */
void Initialize_Fast_IDCT(void);
void movie_init_sequence(void);
s32 movie_count_skip_button_held(void);
s32 movie_decode_next_picture(void);
s32 biniosim_close(s32 fd);

void movie_init_rsp_state(void);
void movie_finish_restore(void);
void movie_get_pad_history(void);
void movie_open(s32 file_id);
void movie_play(s32 mode, s32 hold_frames, u8 frames_left);
void mpeg_decode_macroblocks(s32 framenum);
void form_predictions(s32 bx, s32 by, s32 macroblock_type, s32 motion_type, s32 PMV[2][2][2],
                          s32 motion_vertical_field_select[2][2], s32 dmvector[2], s32 stwtype);
void Decode_MPEG1_Intra_Block(s32 comp, s32 dc_dct_pred[]);
void Decode_MPEG1_Non_Intra_Block(s32 comp);
void Decode_MPEG2_Intra_Block(s32 comp, s32 dc_dct_pred[]);
void Decode_MPEG2_Non_Intra_Block(s32 comp);
void Sum_Block(s32 row);
void Add_Block(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag);
s32 movie_play_seq(s32 file_id, s32 set_id, s32 song_id); /* callers pass s16 fields (lh); the body uses them as u16 */
void movie_build_vi_mode(u16 width, u16 height);
void movie_set_vi_mode(void);
/* The integer IDCT's constants: 2048*sqrt(2)*cos(k*pi/16). */
#define W1 2841
#define W2 2676
#define W3 2408
#define W5 1609
#define W6 1108
#define W7 565

void macroblock_modes(s32 *pmacroblock_type, s32 *pstwtype, s32 *pstwclass, s32 *pmotion_type,
                          s32 *pmotion_vector_count, s32 *pmv_format, s32 *pdmv, s32 *pmvscale, s32 *pdct_type);
s32 Get_macroblock_type(void);
s32 Get_I_macroblock_type(void);
s32 Get_P_macroblock_type(void);
s32 Get_B_macroblock_type(void);
s32 Get_D_macroblock_type(void);
s32 Get_I_Spatial_macroblock_type(void);
s32 Get_P_Spatial_macroblock_type(void);
s32 Get_SNRMB_type(void);
void movie_stop_seq(s32 handle);
void movie_stop_sounds(void);
void biniosim_init(void);
s32 biniosim_open(s32 file_id);
void movie_heap_reset(void);
void movie_update_sound_cues(void);
void movie_clear_side_borders(u32 *buf);
u32 Get_Bits32(void);
void next_start_code(void);
void sequence_header(void);
void group_of_pictures_header(void);
void picture_header(void);
s32 slice_header(void);
void quant_matrix_extension(void);
void picture_display_extension(void);
void picture_spatial_scalable_extension(void);
void Clear_Block(s32 n);
s32 Get_B_Spatial_macroblock_type(void);
s32 Get_motion_code(void);
s32 Get_coded_block_pattern(void);
s32 Get_macroblock_address_increment(void);
s32 Get_Luma_DC_dct_diff(void);
s32 Get_Chroma_DC_dct_diff(void);

/* MSSG getblk.c's DCT coefficient table entry */
typedef struct DctCode {
    /* 0x0 */ u8 run;
    /* 0x1 */ u8 level;
    /* 0x2 */ u8 len;
} DctCode;
extern DctCode DCTtabfirst[];
extern DctCode DCTtabnext[];
extern DctCode DCTtab0[];
extern DctCode DCTtab0a[];
extern DctCode DCTtab1[];
extern DctCode DCTtab1a[];
extern DctCode DCTtab2[];
extern DctCode DCTtab3[];
extern DctCode DCTtab4[];
extern DctCode DCTtab5[];
extern DctCode DCTtab6[];

extern u8 alternate_scan_table[]; /* the alternate scan order (scan_zigzag + 64) */
void idctrow(s16 *blk);
void idctcol(s16 *blk);
void Fast_IDCT(s16 *blk);
void decode_motion_vector(s32 *pred, s32 r_size, s32 motion_code, s32 motion_residual, s32 full_pel_vector);

void biniosim_refresh_buffer(s32 fd);
u32 biniosim_read(s32 fd, u8 **start, u32 n);
void Fill_Buffer(void);
void movie_set_output_frame(u8 **frame);
s32 Get_Byte(void);
s32 Get_Word(void);
u32 Show_Bits(s32 n);
u32 Get_Bits1(void);
void Flush_Buffer(s32 n);
void Flush_Buffer32(void);
u32 Get_Bits(s32 n);
s32 mpeg_read_headers(void);
s32 Get_Hdr(void);
void extension_and_user_data(void);
void extra_bit_information(void);
void Decode_Picture(s32 framenum);

/* MSSG recon.c's form_prediction and form_component_prediction; the game's form_component_prediction
   hands each of its eight cases to a routine per block width (8 or 16), below. */
void form_prediction(u8 *src[], s32 sfield, u8 *dst[], s32 dfield, s32 lx, s32 lx2, s32 w, s32 h,
                          s32 x, s32 y, s32 dx, s32 dy, s32 average_flag);
void form_component_prediction(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy,
                          s32 average_flag);
void movie_pred_copy16(u8 *s, u8 *d, s32 lx2, s32 h);
void movie_pred_copy8(u8 *src, u8 *dst, s32 stride, s32 rows);
void movie_pred_avg16(u8 *s, u8 *d, s32 lx2, s32 h);
void movie_pred_avg8(u8 *s, u8 *d, s32 lx2, s32 h);
void movie_pred_halfx16(u8 *src, u8 *dst, s32 lx2, s32 h);
void movie_pred_halfx8(u8 *src, u8 *dst, s32 lx2, s32 h);
void movie_pred_halfx_avg16(u8 *src, u8 *dst, s32 lx2, s32 h);
void movie_pred_halfx_avg8(u8 *src, u8 *dst, s32 lx2, s32 h);
void movie_pred_halfy16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfy8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfy_avg16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfy_avg8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfxy16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfxy8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfxy_avg16(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);
void movie_pred_halfxy_avg8(u8 *s, u8 *d, s32 lx, s32 lx2, s32 h);

#endif
