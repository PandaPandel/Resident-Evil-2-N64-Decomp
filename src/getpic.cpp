/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "effect.h"
#include "mpeg2dec.h"

/* MSSG getpic.c's Decode_Picture, Update_Picture_Buffers inlined, and the Write_Frame choice
   as if/else, as MSSG writes it */
void Decode_Picture(s32 framenum) {
    s32 cc;
    u8 *tmp;

    if (picture_structure == FRAME_PICTURE && Second_Field) {
        Second_Field = 0;
    }
    for (cc = 0; cc < 3; cc++) {
        if (picture_coding_type == B_TYPE) {
            current_frame[cc] = auxframe[cc];
        } else {
            if (!Second_Field) {
                tmp = forward_reference_frame[cc];
                forward_reference_frame[cc] = backward_reference_frame[cc];
                backward_reference_frame[cc] = tmp;
            }
            current_frame[cc] = backward_reference_frame[cc];
        }
        if (picture_structure == BOTTOM_FIELD) {
            current_frame[cc] += (cc == 0) ? Coded_Picture_Width : Chroma_Width;
        }
    }
    mpeg_decode_macroblocks(framenum);
    if (framenum && (picture_structure == FRAME_PICTURE || Second_Field) && !gMovieNoOutput) {
        if (picture_coding_type == B_TYPE) {
            movie_set_output_frame(auxframe);
        } else {
            movie_set_output_frame(forward_reference_frame);
        }
    }
    if (picture_structure != FRAME_PICTURE) {
        Second_Field = !Second_Field;
    }
}

void mpeg_output_last_frame(void) {
    movie_set_output_frame(backward_reference_frame);
}

/* MSSG getpic.c's macroblock loop in its getMBs form (one function, the slice and macroblock
   steps written inline, data partitioning and SNR scalability kept), with mpeg2decode 1.2's names.
   The game tests a block's pattern bit as (cbp >> n) & 1 (srav, andi), where MSSG writes
   cbp & (1 << n) (sllv, and). */
void mpeg_decode_macroblocks(s32 framenum) {
    s32 dc_dct_pred[3];
    s32 PMV[2][2][2];
    s32 mv_field_sel[2][2];
    s32 dmvector[2];
    s32 mb_type, stwtype, stwclass, motion_type;
    s32 mv_count, mv_format, dmv, mvscale;
    s32 dct_type;
    s32 SNRmb_type, dummy, SNRdct_type;
    s32 comp;
    s32 MBA, MBAmax, MBAinc, cbp;
    s32 slice_vert_pos_ext;
    u32 code;
    s32 bx, by;
    s32 qs;
    s32 SNRMBA, SNRMBAinc, SNRcbp;

    /* number of macroblocks per picture */
    MBAmax = mb_width * mb_height;

    if (picture_structure != FRAME_PICTURE) {
        MBAmax >>= 1; /* field picture has half as many macroblocks as frame */
    }

    MBA = 0; /* macroblock address */
    MBAinc = 0;

    if (Two_Streams && enhan.scalable_mode == SC_SNR) {
        SNRMBA = 0;
        SNRMBAinc = 0;
    }

    Fault_Flag = 0;

    for (;;) {
        ld = &base;

        if (MBAinc == 0) {
            if (base.scalable_mode == SC_DP && base.pri_brk == 1) {
                ld = &enhan;
            }

            if (!Show_Bits(23) || Fault_Flag) { /* startcode or fault */
            resync: /* if Fault_Flag: resynchronize to next startcode */
                Fault_Flag = 0;
                ld = &base;

                if (MBA >= MBAmax) {
                    return; /* all macroblocks decoded */
                }

                next_start_code();
                code = Show_Bits(32);

                if (code < SLICE_START_CODE_MIN || code > SLICE_START_CODE_MAX) {
                    /* only slice headers are allowed in picture_data */
                    return;
                }

                Flush_Buffer32();

                /* decode slice header (may change quantizer_scale) */
                slice_vert_pos_ext = slice_header();

                if (base.scalable_mode == SC_DP) {
                    ld = &enhan;
                    next_start_code();
                    code = Show_Bits(32);

                    if (code < SLICE_START_CODE_MIN || code > SLICE_START_CODE_MAX) {
                        return;
                    }

                    Flush_Buffer32();

                    /* decode slice header (may change quantizer_scale) */
                    slice_vert_pos_ext = slice_header();

                    if (base.pri_brk != 1) {
                        ld = &base;
                    }
                }

                /* decode macroblock address increment */
                MBAinc = Get_macroblock_address_increment();

                if (Fault_Flag) {
                    goto resync;
                }

                /* set current location */
                MBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * mb_width + MBAinc - 1;
                MBAinc = 1; /* first macroblock in slice: not skipped */

                /* reset all DC coefficient and motion vector predictors */
                dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            } else { /* neither startcode nor fault */
                if (MBA >= MBAmax) {
                    return;
                }

                if (base.scalable_mode == SC_DP && base.pri_brk == 1) {
                    ld = &enhan;
                }

                /* decode macroblock address increment */
                MBAinc = Get_macroblock_address_increment();

                if (Fault_Flag) {
                    goto resync;
                }
            }
        }

        if (MBA >= MBAmax) {
            /* MBAinc points beyond picture dimensions */
            return;
        }

        if (MBAinc == 1) { /* not skipped */
            if (base.scalable_mode == SC_DP) {
                if (base.pri_brk <= 2) {
                    ld = &enhan;
                } else {
                    ld = &base;
                }
            }

            macroblock_modes(&mb_type, &stwtype, &stwclass, &motion_type, &mv_count, &mv_format, &dmv,
                             &mvscale, &dct_type);

            if (Fault_Flag) {
                goto resync;
            }

            if (mb_type & MACROBLOCK_QUANT) {
                qs = Get_Bits(5);

                if (ld->MPEG2_Flag) {
                    ld->quantizer_scale = ld->q_scale_type ? Non_Linear_quantizer_scale[qs] : (qs << 1);
                } else {
                    ld->quantizer_scale = qs;
                }

                if (base.scalable_mode == SC_DP) {
                    /* make sure base.quantizer_scale is valid */
                    base.quantizer_scale = ld->quantizer_scale;
                }
            }

            /* motion vectors */

            /* decode forward motion vectors */
            if ((mb_type & MACROBLOCK_MOTION_FORWARD) || ((mb_type & MACROBLOCK_INTRA) && concealment_motion_vectors)) {
                if (ld->MPEG2_Flag) {
                    motion_vectors(PMV, dmvector, mv_field_sel, 0, mv_count, mv_format, f_code_0_0, f_code_0_1,
                                   dmv, mvscale);
                } else {
                    motion_vector(PMV[0][0], dmvector, forward_f_code, forward_f_code, 0, 0,
                                  full_pel_forward_vector);
                }
            }

            if (Fault_Flag) {
                goto resync;
            }

            /* decode backward motion vectors */
            if (mb_type & MACROBLOCK_MOTION_BACKWARD) {
                if (ld->MPEG2_Flag) {
                    motion_vectors(PMV, dmvector, mv_field_sel, 1, mv_count, mv_format, f_code_1_0, f_code_1_1,
                                   0, mvscale);
                } else {
                    motion_vector(PMV[0][1], dmvector, backward_f_code, backward_f_code, 0, 0,
                                  full_pel_backward_vector);
                }
            }

            if (Fault_Flag) {
                goto resync;
            }

            if ((mb_type & MACROBLOCK_INTRA) && concealment_motion_vectors) {
                Flush_Buffer(1); /* remove marker_bit */
            }

            if (base.scalable_mode == SC_DP && base.pri_brk == 3) {
                ld = &enhan;
            }

            /* macroblock_pattern */
            if (mb_type & MACROBLOCK_PATTERN) {
                cbp = Get_coded_block_pattern();

                if (chroma_format == CHROMA422) {
                    cbp = (cbp << 2) | Get_Bits(2); /* coded_block_pattern_1 */
                } else if (chroma_format == CHROMA444) {
                    cbp = (cbp << 6) | Get_Bits(6); /* coded_block_pattern_2 */
                }
            } else {
                cbp = (mb_type & MACROBLOCK_INTRA) ? (1 << block_count) - 1 : 0;
            }

            if (Fault_Flag) {
                goto resync;
            }

            /* decode blocks */
            for (comp = 0; comp < block_count; comp++) {
                if (base.scalable_mode == SC_DP) {
                    ld = &base;
                }

                Clear_Block(comp);

                if ((cbp >> (block_count - 1 - comp)) & 1) {
                    if (mb_type & MACROBLOCK_INTRA) {
                        if (ld->MPEG2_Flag) {
                            Decode_MPEG2_Intra_Block(comp, dc_dct_pred);
                        } else {
                            Decode_MPEG1_Intra_Block(comp, dc_dct_pred);
                        }
                    } else {
                        if (ld->MPEG2_Flag) {
                            Decode_MPEG2_Non_Intra_Block(comp);
                        } else {
                            Decode_MPEG1_Non_Intra_Block(comp);
                        }
                    }

                    if (Fault_Flag) {
                        goto resync;
                    }
                }
            }

            /* reset intra_dc predictors */
            if (!(mb_type & MACROBLOCK_INTRA)) {
                dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;
            }

            /* reset motion vector predictors */
            if ((mb_type & MACROBLOCK_INTRA) && !concealment_motion_vectors) {
                /* intra mb without concealment motion vectors */
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            }

            if (picture_coding_type == P_TYPE && !(mb_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_INTRA))) {
                /* non-intra mb without forward mv in a P picture */
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;

                /* derive motion_type */
                if (picture_structure == FRAME_PICTURE) {
                    motion_type = MC_FRAME;
                } else {
                    motion_type = MC_FIELD;
                    /* predict from field of same parity */
                    mv_field_sel[0][0] = (picture_structure == BOTTOM_FIELD);
                }
            }

            if (stwclass == 4) {
                /* purely spatially predicted macroblock */
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
                PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
            }
        } else { /* MBAinc != 1: skipped macroblock */
            if (base.scalable_mode == SC_DP) {
                ld = &base;
            }

            for (comp = 0; comp < block_count; comp++) {
                Clear_Block(comp);
            }

            /* reset intra_dc predictors */
            dc_dct_pred[0] = dc_dct_pred[1] = dc_dct_pred[2] = 0;

            /* reset motion vector predictors */
            if (picture_coding_type == P_TYPE) {
                PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
            }

            /* derive motion_type */
            if (picture_structure == FRAME_PICTURE) {
                motion_type = MC_FRAME;
            } else {
                motion_type = MC_FIELD;
                /* predict from field of same parity */
                mv_field_sel[0][0] = mv_field_sel[0][1] = (picture_structure == BOTTOM_FIELD);
            }

            /* skipped I are spatial-only predicted, skipped P and B are temporal-only predicted */
            stwtype = (picture_coding_type == I_TYPE) ? 8 : 0;

            /* clear MACROBLOCK_INTRA */
            mb_type &= ~MACROBLOCK_INTRA;

            cbp = 0; /* no block data */
        }

        SNRcbp = 0;

        if (Two_Streams && enhan.scalable_mode == SC_SNR) {
            ld = &enhan;

            if (SNRMBAinc == 0) {
                if (!Show_Bits(23)) { /* startcode */
                    next_start_code();
                    code = Show_Bits(32);

                    if (code < SLICE_START_CODE_MIN || code > SLICE_START_CODE_MAX) {
                        return;
                    }

                    Flush_Buffer32();
                    slice_vert_pos_ext = slice_header();
                    SNRMBAinc = Get_macroblock_address_increment();
                    SNRMBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * mb_width + SNRMBAinc - 1;
                    SNRMBAinc = 1;
                } else {
                    if (SNRMBA >= MBAmax) {
                        return;
                    }

                    SNRMBAinc = Get_macroblock_address_increment();
                }
            }

            if (SNRMBA != MBA) {
                return;
            }

            if (SNRMBAinc == 1) { /* not skipped */
                macroblock_modes(&SNRmb_type, &dummy, &dummy, &dummy, &dummy, &dummy, &dummy, &dummy,
                                 &SNRdct_type);

                if (SNRmb_type & MACROBLOCK_PATTERN) {
                    dct_type = SNRdct_type;
                }

                if (SNRmb_type & MACROBLOCK_QUANT) {
                    qs = Get_Bits(5);
                    ld->quantizer_scale = ld->q_scale_type ? Non_Linear_quantizer_scale[qs] : qs << 1;
                }

                /* macroblock_pattern */
                if (SNRmb_type & MACROBLOCK_PATTERN) {
                    SNRcbp = Get_coded_block_pattern();

                    if (chroma_format == CHROMA422) {
                        SNRcbp = (SNRcbp << 2) | Get_Bits(2); /* coded_block_pattern_1 */
                    } else if (chroma_format == CHROMA444) {
                        SNRcbp = (SNRcbp << 6) | Get_Bits(6); /* coded_block_pattern_2 */
                    }
                } else {
                    SNRcbp = 0;
                }

                /* decode blocks */
                for (comp = 0; comp < block_count; comp++) {
                    Clear_Block(comp);

                    if ((SNRcbp >> (block_count - 1 - comp)) & 1) {
                        Decode_MPEG2_Non_Intra_Block(comp);
                    }
                }
            } else { /* SNRMBAinc != 1: skipped macroblock */
                for (comp = 0; comp < block_count; comp++) {
                    Clear_Block(comp);
                }
            }

            ld = &base;
        }

        /* pixel coordinates of top left corner of current macroblock */
        bx = 16 * (MBA % mb_width);
        by = 16 * (MBA / mb_width);

        /* motion compensation */
        if (!(mb_type & MACROBLOCK_INTRA)) {
            form_predictions(bx, by, mb_type, motion_type, PMV, mv_field_sel, dmvector, stwtype);
        }

        if (base.scalable_mode == SC_DP) {
            ld = &base;
        }

        /* copy or add block data into picture */
        for (comp = 0; comp < block_count; comp++) {
            if (((cbp | SNRcbp) >> (block_count - 1 - comp)) & 1) {
                if (Two_Streams && enhan.scalable_mode == SC_SNR && ((SNRcbp >> (block_count - 1 - comp)) & 1)) {
                    Sum_Block(comp); /* add SNR enhancement layer block to base layer */
                }

                Fast_IDCT(ld->block[comp]);
                Add_Block(comp, bx, by, dct_type, (mb_type & MACROBLOCK_INTRA) == 0);
            }
        }

        /* advance to next macroblock */
        MBA++;
        MBAinc--;

        if (Two_Streams && enhan.scalable_mode == SC_SNR) {
            SNRMBA++;
            SNRMBAinc--;
        }
    }
}

// MSSG macroblock_modes; motion_type has no "= 0" here: the game leaves it unset when no motion bits are coded.
/* which prediction weights a macroblock uses, by its code (ISO/IEC 13818-2 table 7-20), and their class */
static u8 stwc_table[3][4] = {
    { 6, 3, 7, 4 },
    { 2, 1, 5, 4 },
    { 2, 5, 7, 4 },
};
static u8 stwclass_table[9] = { 0, 1, 2, 1, 1, 2, 3, 3, 4 };

void macroblock_modes(s32 *pmacroblock_type, s32 *pstwtype, s32 *pstwclass, s32 *pmotion_type,
                          s32 *pmotion_vector_count, s32 *pmv_format, s32 *pdmv, s32 *pmvscale, s32 *pdct_type) {
    s32 macroblock_type;
    s32 stwtype, stwcode, stwclass;
    s32 motion_type;
    s32 motion_vector_count, mv_format, dmv, mvscale;
    s32 dct_type;

    macroblock_type = Get_macroblock_type();
    if (Fault_Flag) {
        return;
    }
    if (macroblock_type & SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG) {
        if (spatial_temporal_weight_code_table_index == 0) {
            stwtype = 4;
        } else {
            stwcode = Get_Bits(2);
            stwtype = stwc_table[spatial_temporal_weight_code_table_index - 1][stwcode];
        }
    } else {
        stwtype = (macroblock_type & PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS) ? 8 : 0;
    }
    stwclass = stwclass_table[stwtype];
    if (macroblock_type & (MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD)) {
        if (picture_structure == FRAME_PICTURE) {
            motion_type = frame_pred_frame_dct ? MC_FRAME : Get_Bits(2);
        } else {
            motion_type = Get_Bits(2);
        }
    } else if ((macroblock_type & MACROBLOCK_INTRA) && concealment_motion_vectors) {
        motion_type = (picture_structure == FRAME_PICTURE) ? MC_FRAME : MC_FIELD;
    }
    if (picture_structure == FRAME_PICTURE) {
        motion_vector_count = (motion_type == MC_FIELD && stwclass < 2) ? 2 : 1;
        mv_format = (motion_type == MC_FRAME) ? MV_FRAME : MV_FIELD;
    } else {
        motion_vector_count = (motion_type == MC_16X8) ? 2 : 1;
        mv_format = MV_FIELD;
    }
    dmv = (motion_type == MC_DMV);
    mvscale = ((mv_format == MV_FIELD) && (picture_structure == FRAME_PICTURE));
    dct_type = (picture_structure == FRAME_PICTURE) && (!frame_pred_frame_dct) &&
                       (macroblock_type & (MACROBLOCK_PATTERN | MACROBLOCK_INTRA))
                   ? Get_Bits(1)
                   : 0;
    *pmacroblock_type = macroblock_type;
    *pstwtype = stwtype;
    *pstwclass = stwclass;
    *pmotion_type = motion_type;
    *pmotion_vector_count = motion_vector_count;
    *pmv_format = mv_format;
    *pdmv = dmv;
    *pmvscale = mvscale;
    *pdct_type = dct_type;
}

void Clear_Block(s32 n) {
    u64 *p = (u64 *) ld->block[n];

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
}

void Sum_Block(s32 row) {
    u16 *dst = (u16 *) base.block[row];
    u16 *src = (u16 *) enhan.block[row];
    s32 i;

    for (i = 0; i < 64; i++) {
        *dst++ += *src++;
    }
}

/* MSSG getpic.c's Add_Block; the inner loops unrolled by hand, so iincr is the whole stride */
void Add_Block(s32 comp, s32 bx, s32 by, s32 dct_type, s32 addflag) {
    s32 cc;
    s32 i;
    s32 iincr;
    u8 *rfp;
    s16 *bp;
    u8 *clp;

    clp = Clip;
    if (!addflag) {
        clp += 128;
    }

    /* derive color component index */
    cc = (comp < 4) ? 0 : (comp & 1) + 1;

    if (cc == 0) {
        /* luminance */
        if (picture_structure == FRAME_PICTURE) {
            if (dct_type) {
                /* field DCT coding */
                rfp = current_frame[0] + Coded_Picture_Width * (by + ((comp & 2) >> 1)) + bx + ((comp & 1) << 3);
                iincr = Coded_Picture_Width << 1;
            } else {
                /* frame DCT coding */
                rfp = current_frame[0] + Coded_Picture_Width * (by + ((comp & 2) << 2)) + bx + ((comp & 1) << 3);
                iincr = Coded_Picture_Width;
            }
        } else {
            /* field picture */
            rfp = current_frame[0] + (Coded_Picture_Width << 1) * (by + ((comp & 2) << 2)) + bx + ((comp & 1) << 3);
            iincr = Coded_Picture_Width << 1;
        }
    } else {
        /* chrominance */

        /* scale coordinates */
        if (chroma_format != CHROMA444) {
            bx >>= 1;
        }
        if (chroma_format == CHROMA420) {
            by >>= 1;
        }
        if (picture_structure == FRAME_PICTURE) {
            if (dct_type && chroma_format != CHROMA420) {
                /* field DCT coding */
                rfp = current_frame[cc] + Chroma_Width * (by + ((comp & 2) >> 1)) + bx + (comp & 8);
                iincr = Chroma_Width << 1;
            } else {
                /* frame DCT coding */
                rfp = current_frame[cc] + Chroma_Width * (by + ((comp & 2) << 2)) + bx + (comp & 8);
                iincr = Chroma_Width;
            }
        } else {
            /* field picture */
            rfp = current_frame[cc] + (Chroma_Width << 1) * (by + ((comp & 2) << 2)) + bx + (comp & 8);
            iincr = Chroma_Width << 1;
        }
    }

    bp = ld->block[comp];

    if (addflag) {
        for (i = 0; i < 8; i++) {
            rfp[0] = clp[bp[0] + rfp[0]];
            rfp[1] = clp[bp[1] + rfp[1]];
            rfp[2] = clp[bp[2] + rfp[2]];
            rfp[3] = clp[bp[3] + rfp[3]];
            rfp[4] = clp[bp[4] + rfp[4]];
            rfp[5] = clp[bp[5] + rfp[5]];
            rfp[6] = clp[bp[6] + rfp[6]];
            rfp[7] = clp[bp[7] + rfp[7]];
            rfp += iincr;
            bp += 8;
        }
    } else {
        for (i = 0; i < 8; i++) {
            rfp[0] = clp[bp[0]];
            rfp[1] = clp[bp[1]];
            rfp[2] = clp[bp[2]];
            rfp[3] = clp[bp[3]];
            rfp[4] = clp[bp[4]];
            rfp[5] = clp[bp[5]];
            rfp[6] = clp[bp[6]];
            rfp[7] = clp[bp[7]];
            rfp += iincr;
            bp += 8;
        }
    }
}
