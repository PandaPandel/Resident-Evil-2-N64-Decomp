/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "mpeg2dec.h"

/* MSSG getblk.c, with Show_Bits/Flush_Buffer/Get_Bits1 expanded on a local copy of the bit buffer */
void Decode_MPEG1_Intra_Block(s32 comp, s32 dc_dct_pred[]) {
    s32 val;
    s32 i;
    s32 j;
    s32 sign;
    u32 code;
    DctCode *tab;
    s16 *bp;
    s32 incnt;
    u32 bfr;

    bp = ld->block[comp];

    /* decode DC coefficients */
    if (comp < 4) {
        bp[0] = (dc_dct_pred[0] += Get_Luma_DC_dct_diff()) << 3;
    } else if (comp == 4) {
        bp[0] = (dc_dct_pred[1] += Get_Chroma_DC_dct_diff()) << 3;
    } else {
        bp[0] = (dc_dct_pred[2] += Get_Chroma_DC_dct_diff()) << 3;
    }

    if (Fault_Flag) {
        return;
    }

    incnt = ld->Incnt;
    bfr = ld->Bfr;

    /* decode AC coefficients */
    for (i = 1;; i++) {
        code = bfr >> 16;
        if (code >= 16384) {
            tab = &DCTtabnext[(code >> 12) - 4];
        } else if (code >= 1024) {
            tab = &DCTtab0[(code >> 8) - 4];
        } else if (code >= 512) {
            tab = &DCTtab1[(code >> 6) - 8];
        } else if (code >= 256) {
            tab = &DCTtab2[(code >> 4) - 16];
        } else if (code >= 128) {
            tab = &DCTtab3[(code >> 3) - 16];
        } else if (code >= 64) {
            tab = &DCTtab4[(code >> 2) - 16];
        } else if (code >= 32) {
            tab = &DCTtab5[(code >> 1) - 16];
        } else if (code >= 16) {
            tab = &DCTtab6[code - 16];
        } else {
            Fault_Flag = 1;
            return;
        }

        bfr <<= tab->len;
        incnt -= tab->len;
        if (incnt <= 24) {
            if (System_Stream_Flag && ld->Rdptr >= ld->Rdmax - 4) {
                do {
                    if (ld->Rdptr >= ld->Rdmax) {
                        Next_Packet();
                    }
                    bfr |= Get_Byte() << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            } else if (ld->Rdptr < ld->Rdbfr + 2044) {
                do {
                    bfr |= *ld->Rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            } else {
                do {
                    if (ld->Rdptr >= ld->Rdbfr + 2048) {
                        Fill_Buffer();
                    }
                    bfr |= *ld->Rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            }
        }

        if (tab->run == 64) { /* end_of_block */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            return;
        }

        if (tab->run == 65) { /* escape */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            i += Get_Bits(6);

            val = Get_Bits(8);
            if (val == 0) {
                val = Get_Bits(8);
            } else if (val == 128) {
                val = Get_Bits(8) - 256;
            } else if (val > 128) {
                val -= 256;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }
            incnt = ld->Incnt;
            bfr = ld->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = bfr >> 31;
            bfr <<= 1;
            incnt--;
        }

        j = scan_zigzag[i];
        val = (val * ld->quantizer_scale * ld->intra_quantizer_matrix[j]) >> 3;

        /* mismatch control ('oddification') */
        val = (val - 1) | 1;

        bp[j] = sign ? -val : val;
    }
}

/* MSSG getblk.c's next function; here the read pointer is a local as well */
void Decode_MPEG1_Non_Intra_Block(s32 comp) {
    s32 val;
    s32 i;
    s32 j;
    s32 sign;
    u32 code;
    DctCode *tab;
    s16 *bp;
    s32 incnt;
    u32 bfr;
    u8 *rdptr;

    bp = ld->block[comp];
    incnt = ld->Incnt;
    bfr = ld->Bfr;
    rdptr = ld->Rdptr;

    /* decode AC coefficients */
    for (i = 0;; i++) {
        code = bfr >> 16;
        if (code >= 16384) {
            if (i == 0) {
                tab = &DCTtabfirst[(code >> 12) - 4];
            } else {
                tab = &DCTtabnext[(code >> 12) - 4];
            }
        } else if (code >= 1024) {
            tab = &DCTtab0[(code >> 8) - 4];
        } else if (code >= 512) {
            tab = &DCTtab1[(code >> 6) - 8];
        } else if (code >= 256) {
            tab = &DCTtab2[(code >> 4) - 16];
        } else if (code >= 128) {
            tab = &DCTtab3[(code >> 3) - 16];
        } else if (code >= 64) {
            tab = &DCTtab4[(code >> 2) - 16];
        } else if (code >= 32) {
            tab = &DCTtab5[(code >> 1) - 16];
        } else if (code >= 16) {
            tab = &DCTtab6[code - 16];
        } else {
            Fault_Flag = 1;
            return;
        }

        bfr <<= tab->len;
        incnt -= tab->len;
        if (incnt <= 24) {
            if (System_Stream_Flag && rdptr >= ld->Rdmax - 4) {
                ld->Rdptr = rdptr;
                do {
                    if (ld->Rdptr >= ld->Rdmax) {
                        Next_Packet();
                    }
                    bfr |= Get_Byte() << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
                rdptr = ld->Rdptr;
            } else if (rdptr < ld->Rdbfr + 2044) {
                do {
                    bfr |= *rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            } else {
                do {
                    if (rdptr >= ld->Rdbfr + 2048) {
                        Fill_Buffer();
                        rdptr = ld->Rdptr;
                    }
                    bfr |= *rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            }
        }

        if (tab->run == 64) { /* end_of_block */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            ld->Rdptr = rdptr;
            return;
        }

        if (tab->run == 65) { /* escape */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            ld->Rdptr = rdptr;
            i += Get_Bits(6);

            val = Get_Bits(8);
            if (val == 0) {
                val = Get_Bits(8);
            } else if (val == 128) {
                val = Get_Bits(8) - 256;
            } else if (val > 128) {
                val -= 256;
            }

            if ((sign = (val < 0))) {
                val = -val;
            }
            incnt = ld->Incnt;
            bfr = ld->Bfr;
            rdptr = ld->Rdptr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = bfr >> 31;
            bfr <<= 1;
            incnt--;
        }

        j = scan_zigzag[i];
        val = (((val << 1) + 1) * ld->quantizer_scale * ld->non_intra_quantizer_matrix[j]) >> 4;

        /* mismatch control ('oddification') */
        val = (val - 1) | 1;

        bp[j] = sign ? -val : val;
    }
}

/* MSSG getblk.c's Decode_MPEG2_Intra_Block, the bit buffer in locals; no system-stream refill */
void Decode_MPEG2_Intra_Block(s32 comp, s32 dc_dct_pred[]) {
    s32 val;
    s32 i;
    s32 j;
    s32 sign;
    s32 nc;
    u32 code;
    DctCode *tab;
    s16 *bp;
    s32 *qmat;
    LayerData *ld1;
    s32 incnt;
    u32 bfr;

    /* with data partitioning, data always goes to base layer */
    ld1 = (ld->scalable_mode == SC_DP) ? &base : ld;
    bp = ld1->block[comp];

    if (base.scalable_mode == SC_DP) {
        if (base.pri_brk < 64) {
            ld = &enhan;
        } else {
            ld = &base;
        }
    }

    qmat = (comp < 4 || chroma_format == CHROMA420) ? ld1->intra_quantizer_matrix : ld1->chroma_intra_quantizer_matrix;

    /* decode DC coefficients (MSSG's cc = (comp<4) ? 0 : (comp&1)+1, tested directly) */
    if (comp < 4) {
        val = (dc_dct_pred[0] += Get_Luma_DC_dct_diff());
    } else if (!(comp & 1)) {
        val = (dc_dct_pred[1] += Get_Chroma_DC_dct_diff());
    } else {
        val = (dc_dct_pred[2] += Get_Chroma_DC_dct_diff());
    }

    if (Fault_Flag) {
        return;
    }

    bp[0] = val << (3 - intra_dc_precision);

    nc = 0;

    incnt = ld->Incnt;
    bfr = ld->Bfr;

    /* decode AC coefficients */
    for (i = 1;; i++) {
        code = bfr >> 16;
        if (code >= 16384 && !intra_vlc_format) {
            tab = &DCTtabnext[(code >> 12) - 4];
        } else if (code >= 1024) {
            if (intra_vlc_format) {
                tab = &DCTtab0a[(code >> 8) - 4];
            } else {
                tab = &DCTtab0[(code >> 8) - 4];
            }
        } else if (code >= 512) {
            if (intra_vlc_format) {
                tab = &DCTtab1a[(code >> 6) - 8];
            } else {
                tab = &DCTtab1[(code >> 6) - 8];
            }
        } else if (code >= 256) {
            tab = &DCTtab2[(code >> 4) - 16];
        } else if (code >= 128) {
            tab = &DCTtab3[(code >> 3) - 16];
        } else if (code >= 64) {
            tab = &DCTtab4[(code >> 2) - 16];
        } else if (code >= 32) {
            tab = &DCTtab5[(code >> 1) - 16];
        } else if (code >= 16) {
            tab = &DCTtab6[code - 16];
        } else {
            Fault_Flag = 1;
            return;
        }

        bfr <<= tab->len;
        incnt -= tab->len;
        if (incnt <= 24) {
            if (ld->Rdptr < ld->Rdbfr + 2044) {
                do {
                    bfr |= *ld->Rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            } else {
                do {
                    if (ld->Rdptr >= ld->Rdbfr + 2048) {
                        Fill_Buffer();
                    }
                    bfr |= *ld->Rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            }
        }

        if (tab->run == 64) { /* end_of_block */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            return;
        }

        if (tab->run == 65) { /* escape */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            i += Get_Bits(6);

            val = Get_Bits(12);
            if ((val & 2047) == 0) {
                Fault_Flag = 1;
                return;
            }
            if ((sign = (val >= 2048))) {
                val = 4096 - val;
            }
            incnt = ld->Incnt;
            bfr = ld->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = bfr >> 31;
            bfr <<= 1;
            incnt--;
        }

        j = (ld1->alternate_scan ? alternate_scan_table : scan_zigzag)[i];
        val = (val * ld1->quantizer_scale * qmat[j]) >> 4;
        bp[j] = sign ? -val : val;
        nc++;

        if (base.scalable_mode == SC_DP && nc == base.pri_brk - 63) {
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            ld = &enhan;
            incnt = ld->Incnt;
            bfr = ld->Bfr;
        }
    }
}

/* MSSG getblk.c's Decode_MPEG2_Non_Intra_Block, the bit buffer in locals; no system-stream refill */
void Decode_MPEG2_Non_Intra_Block(s32 comp) {
    s32 val;
    s32 i;
    s32 j;
    s32 sign;
    s32 nc;
    u32 code;
    DctCode *tab;
    s16 *bp;
    s32 *qmat;
    LayerData *ld1;
    s32 incnt;
    u32 bfr;

    /* with data partitioning, data always goes to base layer */
    ld1 = (ld->scalable_mode == SC_DP) ? &base : ld;
    bp = ld1->block[comp];

    if (base.scalable_mode == SC_DP) {
        if (base.pri_brk < 64) {
            ld = &enhan;
        } else {
            ld = &base;
        }
    }

    qmat = (comp < 4 || chroma_format == CHROMA420) ? ld1->non_intra_quantizer_matrix
                                                    : ld1->chroma_non_intra_quantizer_matrix;

    nc = 0;

    incnt = ld->Incnt;
    bfr = ld->Bfr;

    /* decode AC coefficients */
    for (i = 0;; i++) {
        code = bfr >> 16;
        if (code >= 16384) {
            if (i == 0) {
                tab = &DCTtabfirst[(code >> 12) - 4];
            } else {
                tab = &DCTtabnext[(code >> 12) - 4];
            }
        } else if (code >= 1024) {
            tab = &DCTtab0[(code >> 8) - 4];
        } else if (code >= 512) {
            tab = &DCTtab1[(code >> 6) - 8];
        } else if (code >= 256) {
            tab = &DCTtab2[(code >> 4) - 16];
        } else if (code >= 128) {
            tab = &DCTtab3[(code >> 3) - 16];
        } else if (code >= 64) {
            tab = &DCTtab4[(code >> 2) - 16];
        } else if (code >= 32) {
            tab = &DCTtab5[(code >> 1) - 16];
        } else if (code >= 16) {
            tab = &DCTtab6[code - 16];
        } else {
            Fault_Flag = 1;
            return;
        }

        bfr <<= tab->len;
        incnt -= tab->len;
        if (incnt <= 24) {
            if (ld->Rdptr < ld->Rdbfr + 2044) {
                do {
                    bfr |= *ld->Rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            } else {
                do {
                    if (ld->Rdptr >= ld->Rdbfr + 2048) {
                        Fill_Buffer();
                    }
                    bfr |= *ld->Rdptr++ << (24 - incnt);
                    incnt += 8;
                } while (incnt <= 24);
            }
        }

        if (tab->run == 64) { /* end_of_block */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            return;
        }

        if (tab->run == 65) { /* escape */
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            i += Get_Bits(6);

            val = Get_Bits(12);
            if ((val & 2047) == 0) {
                Fault_Flag = 1;
                return;
            }
            if ((sign = (val >= 2048))) {
                val = 4096 - val;
            }
            incnt = ld->Incnt;
            bfr = ld->Bfr;
        } else {
            i += tab->run;
            val = tab->level;
            sign = bfr >> 31;
            bfr <<= 1;
            incnt--;
        }

        j = (ld1->alternate_scan ? alternate_scan_table : scan_zigzag)[i];
        val = (((val << 1) + 1) * ld1->quantizer_scale * qmat[j]) >> 5;
        bp[j] = sign ? -val : val;
        nc++;

        if (base.scalable_mode == SC_DP && nc == base.pri_brk - 63) {
            ld->Incnt = incnt;
            ld->Bfr = bfr;
            ld = &enhan;
            incnt = ld->Incnt;
            bfr = ld->Bfr;
        }
    }
}
