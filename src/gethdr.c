/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "mpeg2dec.h"

s32 mpeg_read_headers(void) {
    s32 r;

    ld = &base;
    r = Get_Hdr();
    if (Two_Streams != 0) {
        ld = &enhan;
        Get_Hdr();
        ld = &base;
    }
    return r;
}

s32 Get_Hdr(void) {


    for (;;) {
        next_start_code();
        switch (Get_Bits32()) {
        case SEQUENCE_HEADER_CODE:
            sequence_header();
            break;
        case GROUP_START_CODE:
            group_of_pictures_header();
            break;
        case PICTURE_START_CODE:
            picture_header();
            return 1;
        case SEQUENCE_END_CODE:
            return 0;
        }
    }
}

void next_start_code(void) {
    Flush_Buffer(ld->Incnt & 7);
    while (Show_Bits(24) != 1) {
        Flush_Buffer(8);
    }
}

void sequence_header(void) {
    s32 i;

    horizontal_size = Get_Bits(12);
    vertical_size = Get_Bits(12);
    Get_Bits(4);
    Get_Bits(4);
    Get_Bits(18);
    Flush_Buffer(1);
    Get_Bits(10);
    Get_Bits(1);
    if (Get_Bits(1)) {
        for (i = 0; i < 64; i++) {
            ld->intra_quantizer_matrix[scan_zigzag[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ld->intra_quantizer_matrix[i] = default_intra_quantizer_matrix[i];
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < 64; i++) {
            ld->non_intra_quantizer_matrix[scan_zigzag[i]] = Get_Bits(8);
        }
    } else {
        for (i = 0; i < 64; i++) {
            ld->non_intra_quantizer_matrix[i] = 16;
        }
    }
    for (i = 0; i < 64; i++) {
        ld->chroma_intra_quantizer_matrix[i] = ld->intra_quantizer_matrix[i];
        ld->chroma_non_intra_quantizer_matrix[i] = ld->non_intra_quantizer_matrix[i];
    }
    extension_and_user_data();
}

void group_of_pictures_header(void) {
    Get_Bits(1);
    Get_Bits(5);
    Get_Bits(6);
    Flush_Buffer(1);
    Get_Bits(6);
    Get_Bits(6);
    Get_Bits(1);
    Get_Bits(1);
    extension_and_user_data();
}

void picture_header(void) {
    ld->pict_scal = 0;
    Get_Bits(10);
    picture_coding_type = Get_Bits(3);
    Get_Bits(16);
    if (picture_coding_type == P_TYPE || picture_coding_type == B_TYPE) {
        full_pel_forward_vector = Get_Bits(1);
        forward_f_code = Get_Bits(3) - 1;
    }
    if (picture_coding_type == B_TYPE) {
        full_pel_backward_vector = Get_Bits(1);
        backward_f_code = Get_Bits(3) - 1;
    }
    extra_bit_information();
    extension_and_user_data();
}

s32 slice_header(void) {
    s32 ext;
    s32 code;

    ext = (ld->MPEG2_Flag && vertical_size > 2800) ? Get_Bits(3) : 0;
    if (ld->scalable_mode == SC_DP) {
        ld->pri_brk = Get_Bits(7);
    }
    code = Get_Bits(5);
    ld->quantizer_scale = ld->MPEG2_Flag ? (ld->q_scale_type ? Non_Linear_quantizer_scale[code] : code << 1) : code;
    if (Get_Bits(1)) {
        Get_Bits(1);
        Flush_Buffer(7);
        extra_bit_information();
    }
    return ext;
}

void extension_and_user_data(void) {
    u32 code;

    next_start_code();
    while ((code = Show_Bits(32)) == EXTENSION_START_CODE || code == USER_DATA_START_CODE) {
        if (code == EXTENSION_START_CODE) {
            Flush_Buffer32();
            switch (Get_Bits(4)) {
            case SEQUENCE_EXTENSION_ID:
                sequence_extension();
                break;
            case SEQUENCE_DISPLAY_EXTENSION_ID:
                sequence_display_extension();
                break;
            case QUANT_MATRIX_EXTENSION_ID:
                quant_matrix_extension();
                break;
            case SEQUENCE_SCALABLE_EXTENSION_ID:
                sequence_scalable_extension();
                break;
            case PICTURE_DISPLAY_EXTENSION_ID:
                picture_display_extension();
                break;
            case PICTURE_CODING_EXTENSION_ID:
                picture_coding_extension();
                break;
            case PICTURE_SPATIAL_SCALABLE_EXTENSION_ID:
                picture_spatial_scalable_extension();
                break;
            case PICTURE_TEMPORAL_SCALABLE_EXTENSION_ID:
                picture_temporal_scalable_extension();
                break;
            }
        } else {
            Flush_Buffer32();
        }
        next_start_code();
    }
}

void sequence_extension(void) {
    s32 horizontal_size_extension;
    s32 vertical_size_extension;

    ld->MPEG2_Flag = 1;
    ld->scalable_mode = SC_NONE;
    Get_Bits(8);
    progressive_sequence = Get_Bits(1);
    chroma_format = Get_Bits(2);
    horizontal_size_extension = Get_Bits(2);
    vertical_size_extension = Get_Bits(2);
    Get_Bits(0xC);
    Flush_Buffer(1);
    Get_Bits(8);
    Get_Bits(1);
    Get_Bits(2);
    Get_Bits(5);
    horizontal_size = (horizontal_size_extension << 0xC) | (horizontal_size & 0xFFF);
    vertical_size = (vertical_size_extension << 0xC) | (vertical_size & 0xFFF);
}

void sequence_display_extension(void) {
    Get_Bits(3);
    if (Get_Bits(1) != 0) {
        Get_Bits(8);
        Get_Bits(8);
        matrix_coefficients = Get_Bits(8);
    }
    Get_Bits(0xE);
    Flush_Buffer(1);
    Get_Bits(0xE);
}

void quant_matrix_extension(void) {
    s32 i;

    if (Get_Bits(1)) {
        for (i = 0; i < 64; i++) {
            ld->chroma_intra_quantizer_matrix[scan_zigzag[i]] = ld->intra_quantizer_matrix[scan_zigzag[i]] = Get_Bits(8);
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < 64; i++) {
            ld->chroma_non_intra_quantizer_matrix[scan_zigzag[i]] = ld->non_intra_quantizer_matrix[scan_zigzag[i]] = Get_Bits(8);
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < 64; i++) {
            ld->chroma_intra_quantizer_matrix[scan_zigzag[i]] = Get_Bits(8);
        }
    }
    if (Get_Bits(1)) {
        for (i = 0; i < 64; i++) {
            ld->chroma_non_intra_quantizer_matrix[scan_zigzag[i]] = Get_Bits(8);
        }
    }
}

void sequence_scalable_extension(void) {
    ld->scalable_mode = Get_Bits(2) + 1;
    Get_Bits(4);
    if (ld->scalable_mode == SC_SPAT) {
        lower_layer_prediction_horizontal_size = Get_Bits(0xE);
        Flush_Buffer(1);
        lower_layer_prediction_vertical_size = Get_Bits(0xE);
        horizontal_subsampling_factor_m = Get_Bits(5);
        horizontal_subsampling_factor_n = Get_Bits(5);
        vertical_subsampling_factor_m = Get_Bits(5);
        vertical_subsampling_factor_n = Get_Bits(5);
    }
}

void picture_display_extension(void) {
    s32 i;
    s32 n;
    s16 horizontal[3];
    s16 vertical[3];

    if (progressive_sequence) {
        n = 1;
    } else if (picture_structure != FRAME_PICTURE) {
        n = 1;
    } else if (repeat_first_field) {
        n = 3;
    } else {
        n = 2;
    }
    for (i = 0; i < n; i++) {
        horizontal[i] = Get_Bits(16);
        Flush_Buffer(1);
        vertical[i] = Get_Bits(16);
        Flush_Buffer(1);
    }
}

void picture_coding_extension(void) {
    f_code_0_0 = Get_Bits(4) - 1;
    f_code_0_1 = Get_Bits(4) - 1;
    f_code_1_0 = Get_Bits(4) - 1;
    f_code_1_1 = Get_Bits(4) - 1;
    intra_dc_precision = Get_Bits(2);
    picture_structure = Get_Bits(2);
    top_field_first = Get_Bits(1);
    frame_pred_frame_dct = Get_Bits(1);
    concealment_motion_vectors = Get_Bits(1);
    ld->q_scale_type = Get_Bits(1);
    intra_vlc_format = Get_Bits(1);
    ld->alternate_scan = Get_Bits(1);
    repeat_first_field = Get_Bits(1);
    Get_Bits(1);
    progressive_frame = Get_Bits(1);
    if (Get_Bits(1) != 0) {
        Get_Bits(1);
        Get_Bits(3);
        Get_Bits(1);
        Get_Bits(7);
        Get_Bits(8);
    }
}

void picture_spatial_scalable_extension(void) {
    ld->pict_scal = 1;
    lower_layer_temporal_reference = Get_Bits(10);
    Flush_Buffer(1);
    lower_layer_horizontal_offset = Get_Bits(15);
    if (lower_layer_horizontal_offset >= 0x4000) {
        lower_layer_horizontal_offset -= 0x8000;
    }
    Flush_Buffer(1);
    lower_layer_vertical_offset = Get_Bits(15);
    if (lower_layer_vertical_offset >= 0x4000) {
        lower_layer_vertical_offset -= 0x8000;
    }
    spatial_temporal_weight_code_table_index = Get_Bits(2);
    lower_layer_progressive_frame = Get_Bits(1);
    lower_layer_deinterlaced_field_select = Get_Bits(1);
}

void picture_temporal_scalable_extension(void) {

}

/* MSSG gethdr.c's, without its byte count (the game keeps none) */
void extra_bit_information(void) {
    while (Get_Bits1()) {
        Flush_Buffer(8);
    }
}
