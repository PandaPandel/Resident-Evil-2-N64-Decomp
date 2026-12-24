/*
 * Declarations from the IJG JPEG library v5: jmorecfg.h, jpeglib.h, jpegint.h and jerror.h, changed.
 * Copyright (C) 1991-1994, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software.
 * For conditions of distribution and use, see the accompanying README file (LICENSES/ijg/README).
 */
#ifndef JPEG_H
#define JPEG_H

#include "common.h"
#include "libc/stddef.h"

/* The IJG JPEG library, version 5 (24-Sep-94), as the main program links it (0x80028380 .. 0x80030FF4).
 * Proven by its functions: compiled from IJG v5's own source with SN64 they match the game's bytes
 * (jpeg_create_decompress, jpeg_read_header, the jdmarker.c readers ...), and its message table
 * ends at JMSG_LASTMSGCODE - 1 = 0x6D, v5's count. The declarations below are v5's jmorecfg.h,
 * jpeglib.h, jpegint.h and jerror.h (decompression side), with the library's functions declared
 * under the names they have here. */

/* jmorecfg.h */
#define BITS_IN_JSAMPLE 8
#define MAX_COMPONENTS 10
typedef unsigned char JSAMPLE;
#define GETJSAMPLE(value) ((int) (value))
#define MAXJSAMPLE 255
#define CENTERJSAMPLE 128
typedef short JCOEF;
typedef unsigned char JOCTET;
#define GETJOCTET(value) (value)
typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef short INT16;
typedef long INT32;
typedef unsigned int JDIMENSION;
#define JPEG_MAX_DIMENSION 65500L
/* The library's functions are global here, so that every one has its own symbol. */
#define METHODDEF
#define LOCAL
#define GLOBAL
#define EXTERN extern
#define FAR
typedef int boolean;
#define FALSE 0
#define TRUE 1
#define MULTIPLIER int
#define FAST_FLOAT float
/* The game's configuration: its jdmaster.c stops with JERR_NOT_COMPILED for multi-scan files
 * and colour quantization, and its jdmainct.c/jdpostct.c have no code for them. */
#define DCT_ISLOW_SUPPORTED
#define DCT_IFAST_SUPPORTED
#define DCT_FLOAT_SUPPORTED
#undef D_ARITH_CODING_SUPPORTED
#undef D_MULTISCAN_FILES_SUPPORTED
#define IDCT_SCALING_SUPPORTED
#undef UPSAMPLE_SCALING_SUPPORTED
#define UPSAMPLE_MERGING_SUPPORTED
#undef QUANT_1PASS_SUPPORTED
#undef QUANT_2PASS_SUPPORTED
#define RGB_RED 0
#define RGB_GREEN 1
#define RGB_BLUE 2
#define RGB_PIXELSIZE 3

/* jpeglib.h */
#define JPEG_LIB_VERSION 50
#define DCTSIZE 8
#define DCTSIZE2 64
#define NUM_QUANT_TBLS 4
#define NUM_HUFF_TBLS 4
#define NUM_ARITH_TBLS 16
#define MAX_COMPS_IN_SCAN 4
#define MAX_SAMP_FACTOR 4
#define MAX_BLOCKS_IN_MCU 10
#define JMETHOD(type, methodname, arglist) type (*methodname) arglist
#define JPP(arglist) arglist

typedef JSAMPLE FAR *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;
typedef JCOEF JBLOCK[DCTSIZE2];
typedef JBLOCK FAR *JBLOCKROW;
typedef JBLOCKROW *JBLOCKARRAY;
typedef JBLOCKARRAY *JBLOCKIMAGE;
typedef JCOEF FAR *JCOEFPTR;

typedef struct {
    /* 0x00 */ UINT16 quantval[DCTSIZE2];
    /* 0x80 */ boolean sent_table;
} JQUANT_TBL;

typedef struct {
    /* 0x000 */ UINT8 bits[17];
    /* 0x011 */ UINT8 huffval[256];
    /* 0x114 */ boolean sent_table;
} JHUFF_TBL;

typedef struct {
    /* 0x00 */ int component_id;
    /* 0x04 */ int component_index;
    /* 0x08 */ int h_samp_factor;
    /* 0x0C */ int v_samp_factor;
    /* 0x10 */ int quant_tbl_no;
    /* 0x14 */ int dc_tbl_no;
    /* 0x18 */ int ac_tbl_no;
    /* 0x1C */ JDIMENSION width_in_blocks;
    /* 0x20 */ JDIMENSION height_in_blocks;
    /* 0x24 */ int DCT_scaled_size;
    /* 0x28 */ JDIMENSION downsampled_width;
    /* 0x2C */ JDIMENSION downsampled_height;
    /* 0x30 */ boolean component_needed;
    /* 0x34 */ int MCU_width;
    /* 0x38 */ int MCU_height;
    /* 0x3C */ int MCU_blocks;
    /* 0x40 */ int MCU_sample_width;
    /* 0x44 */ int last_col_width;
    /* 0x48 */ int last_row_height;
    /* 0x4C */ void *dct_table;
} jpeg_component_info; /* size 0x50 */

typedef enum { JCS_UNKNOWN, JCS_GRAYSCALE, JCS_RGB, JCS_YCbCr, JCS_CMYK, JCS_YCCK } J_COLOR_SPACE;
typedef enum { JDCT_ISLOW, JDCT_IFAST, JDCT_FLOAT } J_DCT_METHOD;
#define JDCT_DEFAULT JDCT_IFAST /* the game's configuration: default_decompress_parms stores 1 */
#define JDCT_FASTEST JDCT_IFAST
typedef enum { JDITHER_NONE, JDITHER_ORDERED, JDITHER_FS } J_DITHER_MODE;

#define jpeg_common_fields                \
    struct jpeg_error_mgr *err;           \
    struct jpeg_memory_mgr *mem;          \
    struct jpeg_progress_mgr *progress;   \
    boolean is_decompressor;              \
    int global_state

struct jpeg_common_struct {
    jpeg_common_fields;
};

typedef struct jpeg_common_struct *j_common_ptr;
typedef struct jpeg_decompress_struct *j_decompress_ptr;

struct jpeg_decompress_struct {
    /* 0x000 */ jpeg_common_fields;
    /* 0x014 */ struct jpeg_source_mgr *src;
    /* 0x018 */ JDIMENSION image_width;
    /* 0x01C */ JDIMENSION image_height;
    /* 0x020 */ int num_components;
    /* 0x024 */ J_COLOR_SPACE jpeg_color_space;
    /* 0x028 */ J_COLOR_SPACE out_color_space;
    /* 0x02C */ unsigned int scale_num, scale_denom;
    /* 0x038 */ double output_gamma;
    /* 0x040 */ boolean raw_data_out;
    /* 0x044 */ boolean quantize_colors;
    /* 0x048 */ boolean two_pass_quantize;
    /* 0x04C */ J_DITHER_MODE dither_mode;
    /* 0x050 */ int desired_number_of_colors;
    /* 0x054 */ J_DCT_METHOD dct_method;
    /* 0x058 */ boolean do_fancy_upsampling;
    /* 0x05C */ JDIMENSION output_width;
    /* 0x060 */ JDIMENSION output_height;
    /* 0x064 */ int out_color_components;
    /* 0x068 */ int output_components;
    /* 0x06C */ int rec_outbuf_height;
    /* 0x070 */ int actual_number_of_colors;
    /* 0x074 */ JSAMPARRAY colormap;
    /* 0x078 */ JDIMENSION output_scanline;
    /* 0x07C */ JQUANT_TBL *quant_tbl_ptrs[NUM_QUANT_TBLS];
    /* 0x08C */ JHUFF_TBL *dc_huff_tbl_ptrs[NUM_HUFF_TBLS];
    /* 0x09C */ JHUFF_TBL *ac_huff_tbl_ptrs[NUM_HUFF_TBLS];
    /* 0x0AC */ int data_precision;
    /* 0x0B0 */ jpeg_component_info *comp_info;
    /* 0x0B4 */ UINT8 arith_dc_L[NUM_ARITH_TBLS];
    /* 0x0C4 */ UINT8 arith_dc_U[NUM_ARITH_TBLS];
    /* 0x0D4 */ UINT8 arith_ac_K[NUM_ARITH_TBLS];
    /* 0x0E4 */ boolean arith_code;
    /* 0x0E8 */ unsigned int restart_interval;
    /* 0x0EC */ boolean saw_JFIF_marker;
    /* 0x0F0 */ UINT8 density_unit;
    /* 0x0F2 */ UINT16 X_density;
    /* 0x0F4 */ UINT16 Y_density;
    /* 0x0F8 */ boolean saw_Adobe_marker;
    /* 0x0FC */ UINT8 Adobe_transform;
    /* 0x100 */ boolean CCIR601_sampling;
    /* 0x104 */ int max_h_samp_factor;
    /* 0x108 */ int max_v_samp_factor;
    /* 0x10C */ int min_DCT_scaled_size;
    /* 0x110 */ JDIMENSION total_iMCU_rows;
    /* 0x114 */ JSAMPLE *sample_range_limit;
    /* 0x118 */ int comps_in_scan;
    /* 0x11C */ jpeg_component_info *cur_comp_info[MAX_COMPS_IN_SCAN];
    /* 0x12C */ JDIMENSION MCUs_per_row;
    /* 0x130 */ JDIMENSION MCU_rows_in_scan;
    /* 0x134 */ int blocks_in_MCU;
    /* 0x138 */ int MCU_membership[MAX_BLOCKS_IN_MCU];
    /* 0x160 */ int unread_marker;
    /* 0x164 */ struct jpeg_decomp_master *master;
    /* 0x168 */ struct jpeg_d_main_controller *main;
    /* 0x16C */ struct jpeg_d_coef_controller *coef;
    /* 0x170 */ struct jpeg_d_post_controller *post;
    /* 0x174 */ struct jpeg_marker_reader *marker;
    /* 0x178 */ struct jpeg_entropy_decoder *entropy;
    /* 0x17C */ struct jpeg_inverse_dct *idct;
    /* 0x180 */ struct jpeg_upsampler *upsample;
    /* 0x184 */ struct jpeg_color_deconverter *cconvert;
    /* 0x188 */ struct jpeg_color_quantizer *cquantize;
}; /* size 0x190 */

struct jpeg_error_mgr {
    /* 0x00 */ JMETHOD(void, error_exit, (j_common_ptr cinfo));
    /* 0x04 */ JMETHOD(void, emit_message, (j_common_ptr cinfo, int msg_level));
    /* 0x08 */ JMETHOD(void, output_message, (j_common_ptr cinfo));
    /* 0x0C */ JMETHOD(void, format_message, (j_common_ptr cinfo, char *buffer));
#define JMSG_LENGTH_MAX 200
    /* 0x10 */ JMETHOD(void, reset_error_mgr, (j_common_ptr cinfo));
    /* 0x14 */ int msg_code;
#define JMSG_STR_PARM_MAX 80
    /* 0x18 */ union {
        int i[8];
        char s[JMSG_STR_PARM_MAX];
    } msg_parm;
    /* 0x68 */ int trace_level;
    /* 0x6C */ long num_warnings;
    /* 0x70 */ const char *const *jpeg_message_table;
    /* 0x74 */ int last_jpeg_message;
    /* 0x78 */ const char *const *addon_message_table;
    /* 0x7C */ int first_addon_message;
    /* 0x80 */ int last_addon_message;
};

struct jpeg_progress_mgr {
    /* 0x00 */ JMETHOD(void, progress_monitor, (j_common_ptr cinfo));
    /* 0x04 */ long pass_counter;
    /* 0x08 */ long pass_limit;
    /* 0x0C */ int completed_passes;
    /* 0x10 */ int total_passes;
};

struct jpeg_source_mgr {
    /* 0x00 */ const JOCTET *next_input_byte;
    /* 0x04 */ size_t bytes_in_buffer;
    /* 0x08 */ JMETHOD(void, init_source, (j_decompress_ptr cinfo));
    /* 0x0C */ JMETHOD(boolean, fill_input_buffer, (j_decompress_ptr cinfo));
    /* 0x10 */ JMETHOD(void, skip_input_data, (j_decompress_ptr cinfo, long num_bytes));
    /* 0x14 */ JMETHOD(boolean, resync_to_restart, (j_decompress_ptr cinfo));
    /* 0x18 */ JMETHOD(void, term_source, (j_decompress_ptr cinfo));
};

#define JPOOL_PERMANENT 0
#define JPOOL_IMAGE 1
#define JPOOL_NUMPOOLS 2

typedef struct jvirt_sarray_control *jvirt_sarray_ptr;
typedef struct jvirt_barray_control *jvirt_barray_ptr;

struct jpeg_memory_mgr {
    /* 0x00 */ JMETHOD(void *, alloc_small, (j_common_ptr cinfo, int pool_id, size_t sizeofobject));
    /* 0x04 */ JMETHOD(void FAR *, alloc_large, (j_common_ptr cinfo, int pool_id, size_t sizeofobject));
    /* 0x08 */ JMETHOD(JSAMPARRAY, alloc_sarray,
                       (j_common_ptr cinfo, int pool_id, JDIMENSION samplesperrow, JDIMENSION numrows));
    /* 0x0C */ JMETHOD(JBLOCKARRAY, alloc_barray,
                       (j_common_ptr cinfo, int pool_id, JDIMENSION blocksperrow, JDIMENSION numrows));
    /* 0x10 */ JMETHOD(jvirt_sarray_ptr, request_virt_sarray,
                       (j_common_ptr cinfo, int pool_id, JDIMENSION samplesperrow, JDIMENSION numrows,
                        JDIMENSION unitheight));
    /* 0x14 */ JMETHOD(jvirt_barray_ptr, request_virt_barray,
                       (j_common_ptr cinfo, int pool_id, JDIMENSION blocksperrow, JDIMENSION numrows,
                        JDIMENSION unitheight));
    /* 0x18 */ JMETHOD(void, realize_virt_arrays, (j_common_ptr cinfo));
    /* 0x1C */ JMETHOD(JSAMPARRAY, access_virt_sarray,
                       (j_common_ptr cinfo, jvirt_sarray_ptr ptr, JDIMENSION start_row, boolean writable));
    /* 0x20 */ JMETHOD(JBLOCKARRAY, access_virt_barray,
                       (j_common_ptr cinfo, jvirt_barray_ptr ptr, JDIMENSION start_row, boolean writable));
    /* 0x24 */ JMETHOD(void, free_pool, (j_common_ptr cinfo, int pool_id));
    /* 0x28 */ JMETHOD(void, self_destruct, (j_common_ptr cinfo));
    /* 0x2C */ long max_memory_to_use;
};

typedef JMETHOD(boolean, jpeg_marker_parser_method, (j_decompress_ptr cinfo));

#define JPEG_HEADER_OK 0
#define JPEG_HEADER_TABLES_ONLY 1
#define JPEG_SUSPENDED 2

#define JPEG_RST0 0xD0
#define JPEG_EOI 0xD9
#define JPEG_APP0 0xE0
#define JPEG_COM 0xFE

/* jpegint.h */
typedef enum {
    JBUF_PASS_THRU,
    JBUF_CRANK_SOURCE,
    JBUF_SAVE_SOURCE,
    JBUF_CRANK_DEST,
    JBUF_SAVE_AND_PASS
} J_BUF_MODE;

#define CSTATE_START 100
#define CSTATE_SCANNING 101
#define CSTATE_RAW_OK 102
#define DSTATE_START 200
#define DSTATE_INHEADER 201
#define DSTATE_READY 202
#define DSTATE_SCANNING 203
#define DSTATE_RAW_OK 204
#define DSTATE_STOPPING 205

struct jpeg_decomp_master {
    JMETHOD(void, prepare_for_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, finish_pass, (j_decompress_ptr cinfo));
    boolean is_last_pass;
    boolean eoi_processed;
};

struct jpeg_d_main_controller {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(void, process_data, (j_decompress_ptr cinfo, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
                                 JDIMENSION out_rows_avail));
    JDIMENSION num_chunks;
};

struct jpeg_d_coef_controller {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(boolean, decompress_data, (j_decompress_ptr cinfo, JSAMPIMAGE output_buf));
};

struct jpeg_d_post_controller {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, J_BUF_MODE pass_mode));
    JMETHOD(void, post_process_data, (j_decompress_ptr cinfo, JSAMPIMAGE input_buf,
                                      JDIMENSION *in_row_group_ctr, JDIMENSION in_row_groups_avail,
                                      JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
                                      JDIMENSION out_rows_avail));
};

struct jpeg_marker_reader {
    JMETHOD(void, reset_marker_reader, (j_decompress_ptr cinfo));
    JMETHOD(int, read_markers, (j_decompress_ptr cinfo));
    jpeg_marker_parser_method read_restart_marker;
    jpeg_marker_parser_method process_COM;
    jpeg_marker_parser_method process_APPn[16];
    boolean saw_SOI;
    boolean saw_SOF;
    int next_restart_num;
    unsigned int discarded_bytes;
};

struct jpeg_entropy_decoder {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    JMETHOD(boolean, decode_mcu, (j_decompress_ptr cinfo, JBLOCKROW *MCU_data));
};

typedef JMETHOD(void, inverse_DCT_method_ptr, (j_decompress_ptr cinfo, jpeg_component_info *compptr,
                                              JCOEFPTR coef_block, JSAMPARRAY output_buf,
                                              JDIMENSION output_col));

struct jpeg_inverse_dct {
    JMETHOD(void, start_input_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, start_output_pass, (j_decompress_ptr cinfo));
    inverse_DCT_method_ptr inverse_DCT[MAX_COMPONENTS];
};

struct jpeg_upsampler {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, upsample, (j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION *in_row_group_ctr,
                             JDIMENSION in_row_groups_avail, JSAMPARRAY output_buf, JDIMENSION *out_row_ctr,
                             JDIMENSION out_rows_avail));
    boolean need_context_rows;
};

struct jpeg_color_deconverter {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo));
    JMETHOD(void, color_convert, (j_decompress_ptr cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row,
                                  JSAMPARRAY output_buf, int num_rows));
};

struct jpeg_color_quantizer {
    JMETHOD(void, start_pass, (j_decompress_ptr cinfo, boolean is_pre_scan));
    JMETHOD(void, color_quantize, (j_decompress_ptr cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf,
                                   int num_rows));
    JMETHOD(void, finish_pass, (j_decompress_ptr cinfo));
};

#undef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#undef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SHIFT_TEMPS
#define RIGHT_SHIFT(x, shft) ((x) >> (shft))

/* jdct.h */
typedef MULTIPLIER ISLOW_MULT_TYPE;
typedef MULTIPLIER IFAST_MULT_TYPE;
#define IFAST_SCALE_BITS 2
typedef FAST_FLOAT FLOAT_MULT_TYPE;
#define IDCT_range_limit(cinfo) ((cinfo)->sample_range_limit + CENTERJSAMPLE)
#define RANGE_MASK (MAXJSAMPLE * 4 + 3)
#define ONE ((INT32) 1)
#define CONST_SCALE (ONE << CONST_BITS)
#define DESCALE(x, n) RIGHT_SHIFT((x) + (ONE << ((n) - 1)), n)
#define MULTIPLY16C16(var, const) ((var) * (const))
#define MULTIPLY16V16(var1, var2) ((var1) * (var2))

/* jinclude.h: the game's memset is jpeg_memset */
#define MEMZERO(target, size) jpeg_memset((void *) (target), 0, (size_t) (size))
/* the compiler copies a constant size inline (prepare_range_limit_table) */
#define MEMCOPY(dest, src, size) memcpy((void *) (dest), (const void *) (src), (size_t) (size))
#define SIZEOF(object) ((size_t) sizeof(object))

/* jerror.h */
typedef enum {
    JMSG_NOMESSAGE, JERR_ARITH_NOTIMPL, JERR_BAD_ALIGN_TYPE, JERR_BAD_ALLOC_CHUNK, JERR_BAD_BUFFER_MODE,
    JERR_BAD_COMPONENT_ID, JERR_BAD_DCTSIZE, JERR_BAD_IN_COLORSPACE, JERR_BAD_J_COLORSPACE, JERR_BAD_LENGTH,
    JERR_BAD_MCU_SIZE, JERR_BAD_POOL_ID, JERR_BAD_PRECISION, JERR_BAD_SAMPLING, JERR_BAD_STATE,
    JERR_BAD_VIRTUAL_ACCESS, JERR_BUFFER_SIZE, JERR_CANT_SUSPEND, JERR_CCIR601_NOTIMPL, JERR_COMPONENT_COUNT,
    JERR_CONVERSION_NOTIMPL, JERR_DAC_INDEX, JERR_DAC_VALUE, JERR_DHT_COUNTS, JERR_DHT_INDEX, JERR_DQT_INDEX,
    JERR_EMPTY_IMAGE, JERR_EMS_READ, JERR_EMS_WRITE, JERR_EOI_EXPECTED, JERR_FILE_READ, JERR_FILE_WRITE,
    JERR_FRACT_SAMPLE_NOTIMPL, JERR_HUFF_CLEN_OVERFLOW, JERR_HUFF_MISSING_CODE, JERR_IMAGE_TOO_BIG,
    JERR_INPUT_EMPTY, JERR_INPUT_EOF, JERR_JFIF_MAJOR, JERR_NOTIMPL, JERR_NOT_COMPILED, JERR_NO_BACKING_STORE,
    JERR_NO_HUFF_TABLE, JERR_NO_IMAGE, JERR_NO_QUANT_TABLE, JERR_NO_SOI, JERR_OUT_OF_MEMORY,
    JERR_QUANT_COMPONENTS, JERR_QUANT_FEW_COLORS, JERR_QUANT_MANY_COLORS, JERR_SOF_DUPLICATE, JERR_SOF_NO_SOS,
    JERR_SOF_UNSUPPORTED, JERR_SOI_DUPLICATE, JERR_SOS_NO_SOF, JERR_TFILE_CREATE, JERR_TFILE_READ,
    JERR_TFILE_SEEK, JERR_TFILE_WRITE, JERR_TOO_LITTLE_DATA, JERR_UNKNOWN_MARKER, JERR_VIRTUAL_BUG,
    JERR_WIDTH_OVERFLOW, JERR_XMS_READ, JERR_XMS_WRITE, JMSG_COPYRIGHT, JMSG_VERSION, JTRC_16BIT_TABLES,
    JTRC_ADOBE, JTRC_APP0, JTRC_APP14, JTRC_DAC, JTRC_DHT, JTRC_DQT, JTRC_DRI, JTRC_EMS_CLOSE, JTRC_EMS_OPEN,
    JTRC_EOI, JTRC_HUFFBITS, JTRC_JFIF, JTRC_JFIF_BADTHUMBNAILSIZE, JTRC_JFIF_MINOR, JTRC_JFIF_THUMBNAIL,
    JTRC_MISC_MARKER, JTRC_PARMLESS_MARKER, JTRC_QUANTVALS, JTRC_QUANT_3_NCOLORS, JTRC_QUANT_NCOLORS,
    JTRC_QUANT_SELECTED, JTRC_RECOVERY_ACTION, JTRC_RST, JTRC_SMOOTH_NOTIMPL, JTRC_SOF, JTRC_SOF_COMPONENT,
    JTRC_SOI, JTRC_SOS, JTRC_SOS_COMPONENT, JTRC_TFILE_CLOSE, JTRC_TFILE_OPEN, JTRC_UNKNOWN_IDS,
    JTRC_XMS_CLOSE, JTRC_XMS_OPEN, JWRN_ADOBE_XFORM, JWRN_EXTRANEOUS_DATA, JWRN_HIT_MARKER,
    JWRN_HUFF_BAD_CODE, JWRN_JPEG_EOF, JWRN_MUST_RESYNC, JWRN_NOT_SEQUENTIAL, JWRN_TOO_MUCH_DATA,
    JMSG_LASTMSGCODE
} J_MESSAGE_CODE;

#define ERREXIT(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->error_exit)((j_common_ptr) (cinfo)))
#define ERREXIT1(cinfo, code, p1)                                  \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), \
     (*(cinfo)->err->error_exit)((j_common_ptr) (cinfo)))
#define ERREXIT2(cinfo, code, p1, p2)                                                          \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1),                       \
     (cinfo)->err->msg_parm.i[1] = (p2), (*(cinfo)->err->error_exit)((j_common_ptr) (cinfo)))
#define ERREXIT3(cinfo, code, p1, p2, p3)                                                      \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1),                       \
     (cinfo)->err->msg_parm.i[1] = (p2), (cinfo)->err->msg_parm.i[2] = (p3),                    \
     (*(cinfo)->err->error_exit)((j_common_ptr) (cinfo)))
#define MAKESTMT(stuff) do { stuff } while (0)
#define WARNMS(cinfo, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), -1))
#define WARNMS1(cinfo, code, p1)                                    \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), \
     (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), -1))
#define WARNMS2(cinfo, code, p1, p2)                                                           \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1),                       \
     (cinfo)->err->msg_parm.i[1] = (p2), (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), -1))
#define TRACEMS(cinfo, lvl, code) \
    ((cinfo)->err->msg_code = (code), (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), (lvl)))
#define TRACEMS1(cinfo, lvl, code, p1)                              \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1), \
     (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), (lvl)))
#define TRACEMS2(cinfo, lvl, code, p1, p2)                                                     \
    ((cinfo)->err->msg_code = (code), (cinfo)->err->msg_parm.i[0] = (p1),                       \
     (cinfo)->err->msg_parm.i[1] = (p2), (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), (lvl)))
#define TRACEMS3(cinfo, lvl, code, p1, p2, p3)                                                 \
    MAKESTMT(int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); \
             (cinfo)->err->msg_code = (code);                                                  \
             (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), (lvl));)
#define TRACEMS4(cinfo, lvl, code, p1, p2, p3, p4)                                             \
    MAKESTMT(int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); \
             _mp[3] = (p4); (cinfo)->err->msg_code = (code);                                   \
             (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), (lvl));)
#define TRACEMS8(cinfo, lvl, code, p1, p2, p3, p4, p5, p6, p7, p8)                             \
    MAKESTMT(int *_mp = (cinfo)->err->msg_parm.i; _mp[0] = (p1); _mp[1] = (p2); _mp[2] = (p3); \
             _mp[3] = (p4); _mp[4] = (p5); _mp[5] = (p6); _mp[6] = (p7); _mp[7] = (p8);        \
             (cinfo)->err->msg_code = (code);                                                  \
             (*(cinfo)->err->emit_message)((j_common_ptr) (cinfo), (lvl));)

/* jmemsys.h */
#define MAX_ALLOC_CHUNK 1000000000L
#define TEMP_NAME_LENGTH 64

typedef struct backing_store_struct *backing_store_ptr;

typedef struct backing_store_struct {
    JMETHOD(void, read_backing_store, (j_common_ptr cinfo, backing_store_ptr info, void FAR *buffer_address,
                                       long file_offset, long byte_count));
    JMETHOD(void, write_backing_store, (j_common_ptr cinfo, backing_store_ptr info, void FAR *buffer_address,
                                        long file_offset, long byte_count));
    JMETHOD(void, close_backing_store, (j_common_ptr cinfo, backing_store_ptr info));
    /* IJG's FILE *temp_file is not here: the game's jvirt_sarray_control is 0x74 bytes, not 0x78
     * (request_virt_sarray allocates 0x74) */
    char temp_name[TEMP_NAME_LENGTH];
} backing_store_info;

/* The library's functions, by their IJG v5 names (in address order) */
void jpeg_abort(j_common_ptr cinfo);
void jpeg_destroy(j_common_ptr cinfo);
JQUANT_TBL *jpeg_alloc_quant_table(j_common_ptr cinfo);
JHUFF_TBL *jpeg_alloc_huff_table(j_common_ptr cinfo);
void jpeg_create_decompress(j_decompress_ptr cinfo);
void jpeg_destroy_decompress(j_decompress_ptr cinfo);
void jpeg_set_marker_processor(j_decompress_ptr cinfo, int marker_code,
                          jpeg_marker_parser_method routine);
void default_decompress_parms(j_decompress_ptr cinfo);
int jpeg_read_header(j_decompress_ptr cinfo, boolean require_image);
void jpeg_start_decompress(j_decompress_ptr cinfo);
JDIMENSION jpeg_read_scanlines(j_decompress_ptr cinfo, JSAMPARRAY scanlines,
                                JDIMENSION max_lines);
JDIMENSION jpeg_read_raw_data(j_decompress_ptr cinfo, JSAMPIMAGE data,
                                JDIMENSION max_lines);
boolean jpeg_finish_decompress(j_decompress_ptr cinfo);
void jpeg_abort_decompress(j_decompress_ptr cinfo);
void init_source(j_decompress_ptr cinfo);
boolean fill_input_buffer(j_decompress_ptr cinfo);
void skip_input_data(j_decompress_ptr cinfo, long num_bytes);
void term_source(j_decompress_ptr cinfo);
boolean jpeg_resync_to_restart(j_decompress_ptr cinfo);
void jinit_marker_reader(j_decompress_ptr cinfo);
void jpeg_calc_output_dimensions(j_decompress_ptr cinfo);
void jinit_master_decompress(j_decompress_ptr cinfo);
void start_input_pass(j_decompress_ptr cinfo); /* jddctmgr.c */
boolean decode_mcu(j_decompress_ptr cinfo, JBLOCKROW *MCU_data); /* jdhuff.c */
void jpeg_idct_float(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                          JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_ifast(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                          JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_4x4(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                          JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_2x2(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                          JSAMPARRAY output_buf, JDIMENSION output_col);
void jpeg_idct_1x1(j_decompress_ptr cinfo, jpeg_component_info *compptr, JCOEFPTR coef_block,
                          JSAMPARRAY output_buf, JDIMENSION output_col);
void error_exit(j_common_ptr cinfo);
void output_message(j_common_ptr cinfo);
void emit_message(j_common_ptr cinfo, int msg_level);
void format_message(j_common_ptr cinfo, char *buffer);
void reset_error_mgr(j_common_ptr cinfo);
struct jpeg_error_mgr *jpeg_std_error(struct jpeg_error_mgr *err);
void jpeg_memset(void *dst, s8 fill, s32 len);                  /* memset */
void *jpeg_get_small(j_common_ptr cinfo, size_t sizeofobject);
void jpeg_free_small(j_common_ptr cinfo, void *object, size_t sizeofobject);
void FAR *jpeg_get_large(j_common_ptr cinfo, size_t sizeofobject);
void jpeg_free_large(j_common_ptr cinfo, void FAR *object, size_t sizeofobject);
long jpeg_mem_available(j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed,
                          long already_allocated);
void jpeg_open_backing_store(j_common_ptr cinfo, backing_store_ptr info,
                          long total_bytes_needed);
long jpeg_mem_init(j_common_ptr cinfo);
void jpeg_mem_term(j_common_ptr cinfo);
void jinit_memory_mgr(j_common_ptr cinfo);
long jdiv_round_up(long a, long b);
long jround_up(long a, long b);
void jcopy_sample_rows(JSAMPARRAY input_array, int source_row, JSAMPARRAY output_array,
                          int dest_row, int num_rows, JDIMENSION num_cols);
void jcopy_block_row(JBLOCKROW input_row, JBLOCKROW output_row,
                          JDIMENSION num_blocks);
void jzero_far(void FAR *target, size_t bytestozero);

extern const char *const jpeg_std_message_table[];

void jpeg_stdio_src(j_decompress_ptr cinfo, s32 infile);

/* cdjpeg.h: djpeg's output module (the game's one is at jinit_write_bmp) */
typedef struct djpeg_dest_struct *djpeg_dest_ptr;

struct djpeg_dest_struct {
    JMETHOD(void, start_output, (j_decompress_ptr cinfo, djpeg_dest_ptr dinfo));
    JMETHOD(void, put_pixel_rows, (j_decompress_ptr cinfo, djpeg_dest_ptr dinfo, JDIMENSION rows_supplied));
    JMETHOD(void, finish_output, (j_decompress_ptr cinfo, djpeg_dest_ptr dinfo));
    void *output_file; /* the game's output buffer */
    JSAMPARRAY buffer;
    JDIMENSION buffer_height;
};

/* cdjpeg.h's progress monitor: jinit_write_bmp counts its pass in total_extra_passes (+0x18) */
struct cdjpeg_progress_mgr {
    struct jpeg_progress_mgr pub; /* fields known to JPEG library */
    int completed_extra_passes;   /* extra passes completed */
    int total_extra_passes;       /* total extra */
    int percent_done;
};

typedef struct cdjpeg_progress_mgr *cd_progress_ptr;

/* finish_output_bmp hands the decoded image to the game: */
extern s32 gJpegOutputEnabled; /* nonzero: copy it */

#define JMSG_FIRSTADDONCODE 1000
#define JMSG_LASTADDONCODE 0x413

extern const char *const addon_message_table[]; /* cdjpeg_message_table */

s32 jpeg_getc(j_decompress_ptr cinfo);     /* jpeg_getc: reads the next byte */
boolean COM_handler(j_decompress_ptr cinfo);
djpeg_dest_ptr jinit_write_bmp(j_decompress_ptr cinfo, boolean is_pgm); /* jinit_write_* */

/* djpeg.c */
s32 jpeg_decode_to_buffer(void *output_file, s32 input_file);

#endif
