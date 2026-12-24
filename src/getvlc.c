/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "mpeg2dec.h"

/* MSSG getvlc.h's tables: a code's value and its length, by the next bits. */

VlcCode PMBtab0[8] = {
    { -1, 0 }, { MACROBLOCK_MOTION_FORWARD, 3 }, { MACROBLOCK_PATTERN, 2 }, { MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 1 }, { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 1 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 1 }, { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 1 },
};

VlcCode PMBtab1[8] = {
    { -1, 0 }, { MACROBLOCK_QUANT | MACROBLOCK_INTRA, 6 }, { MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 5 },
    { MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 5 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 5 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 5 }, { MACROBLOCK_INTRA, 5 },
    { MACROBLOCK_INTRA, 5 },
};

VlcCode BMBtab0[16] = {
    { -1, 0 }, { -1, 0 }, { MACROBLOCK_MOTION_FORWARD, 4 }, { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 4 },
    { MACROBLOCK_MOTION_BACKWARD, 3 }, { MACROBLOCK_MOTION_BACKWARD, 3 },
    { MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 3 }, { MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 3 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
};

VlcCode BMBtab1[8] = {
    { -1, 0 }, { MACROBLOCK_QUANT | MACROBLOCK_INTRA, 6 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 6 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 6 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 5 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 5 },
    { MACROBLOCK_INTRA, 5 }, { MACROBLOCK_INTRA, 5 },
};

VlcCode spIMBtab[16] = {
    { -1, 0 }, { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS, 4 }, { MACROBLOCK_QUANT | MACROBLOCK_INTRA, 4 },
    { MACROBLOCK_INTRA, 4 }, { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 2 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 2 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 2 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 2 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 1 },
};

VlcCode spPMBtab0[16] = {
    { -1, 0 }, { -1, 0 }, { MACROBLOCK_MOTION_FORWARD, 4 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD, 4 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 3 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 3 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 3 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 3 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 }, { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 }, { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 2 },
};

VlcCode spPMBtab1[14] = {
    { -1, 0 }, { -1, 0 }, { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 7 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS, 7 }, { MACROBLOCK_PATTERN, 7 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 7 }, { MACROBLOCK_QUANT | MACROBLOCK_INTRA, 7 },
    { MACROBLOCK_INTRA, 7 }, { MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 6 }, { MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG, 6 }, { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG, 6 },
};

VlcCode spBMBtab0[12] = {
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_PATTERN, 6 }, { MACROBLOCK_MOTION_FORWARD, 4 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 4 }, { MACROBLOCK_MOTION_BACKWARD, 3 },
    { MACROBLOCK_MOTION_BACKWARD, 3 }, { MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 3 },
    { MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 3 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD, 2 },
};

VlcCode spBMBtab1[8] = {
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 7 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 7 }, { MACROBLOCK_INTRA, 7 },
    { MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 7 },
};

VlcCode spBMBtab2[16] = {
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_BACKWARD, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_BACKWARD, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 6 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 6 },
    { MACROBLOCK_QUANT | MACROBLOCK_INTRA, 8 }, { MACROBLOCK_QUANT | MACROBLOCK_INTRA, 8 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 8 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_FORWARD | MACROBLOCK_PATTERN, 8 },
    { SPATIAL_TEMPORAL_WEIGHT_CODE_FLAG | MACROBLOCK_QUANT | MACROBLOCK_MOTION_BACKWARD | MACROBLOCK_PATTERN, 9 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 9 },
    { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS, 9 }, { PERMITTED_SPATIAL_TEMPORAL_WEIGHT_CLASS | MACROBLOCK_PATTERN, 9 },
};

VlcCode SNRMBtab[8] = {
    { -1, 0 }, { 0, 3 }, { MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 2 }, { MACROBLOCK_QUANT | MACROBLOCK_PATTERN, 2 },
    { MACROBLOCK_PATTERN, 1 }, { MACROBLOCK_PATTERN, 1 }, { MACROBLOCK_PATTERN, 1 }, { MACROBLOCK_PATTERN, 1 },
};

VlcCode MVtab0[8] = {
    { -1, 0 }, { 3, 3 }, { 2, 2 }, { 2, 2 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 },
};

VlcCode MVtab1[8] = {
    { -1, 0 }, { -1, 0 }, { -1, 0 }, { 7, 6 }, { 6, 6 }, { 5, 6 }, { 4, 5 }, { 4, 5 },
};

VlcCode MVtab2[12] = {
    { 16, 9 }, { 15, 9 }, { 14, 9 }, { 13, 9 }, { 12, 9 }, { 11, 9 }, { 10, 8 }, { 10, 8 },
    { 9, 8 }, { 9, 8 }, { 8, 8 }, { 8, 8 },
};

VlcCode CBPtab0[32] = {
    { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 },
    { 62, 5 }, { 2, 5 }, { 61, 5 }, { 1, 5 }, { 56, 5 }, { 52, 5 }, { 44, 5 }, { 28, 5 },
    { 40, 5 }, { 20, 5 }, { 48, 5 }, { 12, 5 }, { 32, 4 }, { 32, 4 }, { 16, 4 }, { 16, 4 },
    { 8, 4 }, { 8, 4 }, { 4, 4 }, { 4, 4 }, { 60, 3 }, { 60, 3 }, { 60, 3 }, { 60, 3 },
};

VlcCode CBPtab1[64] = {
    { -1, 0 }, { -1, 0 }, { -1, 0 }, { -1, 0 }, { 58, 8 }, { 54, 8 }, { 46, 8 }, { 30, 8 },
    { 57, 8 }, { 53, 8 }, { 45, 8 }, { 29, 8 }, { 38, 8 }, { 26, 8 }, { 37, 8 }, { 25, 8 },
    { 43, 8 }, { 23, 8 }, { 51, 8 }, { 15, 8 }, { 42, 8 }, { 22, 8 }, { 50, 8 }, { 14, 8 },
    { 41, 8 }, { 21, 8 }, { 49, 8 }, { 13, 8 }, { 35, 8 }, { 19, 8 }, { 11, 8 }, { 7, 8 },
    { 34, 7 }, { 34, 7 }, { 18, 7 }, { 18, 7 }, { 10, 7 }, { 10, 7 }, { 6, 7 }, { 6, 7 },
    { 33, 7 }, { 33, 7 }, { 17, 7 }, { 17, 7 }, { 9, 7 }, { 9, 7 }, { 5, 7 }, { 5, 7 },
    { 63, 6 }, { 63, 6 }, { 63, 6 }, { 63, 6 }, { 3, 6 }, { 3, 6 }, { 3, 6 }, { 3, 6 },
    { 36, 6 }, { 36, 6 }, { 36, 6 }, { 36, 6 }, { 24, 6 }, { 24, 6 }, { 24, 6 }, { 24, 6 },
};

VlcCode CBPtab2[8] = {
    { -1, 0 }, { 0, 9 }, { 39, 9 }, { 27, 9 }, { 59, 9 }, { 55, 9 }, { 47, 9 }, { 31, 9 },
};

VlcCode MBAtab1[16] = {
    { -1, 0 }, { -1, 0 }, { 7, 5 }, { 6, 5 }, { 5, 4 }, { 5, 4 }, { 4, 4 }, { 4, 4 },
    { 3, 3 }, { 3, 3 }, { 3, 3 }, { 3, 3 }, { 2, 3 }, { 2, 3 }, { 2, 3 }, { 2, 3 },
};

VlcCode MBAtab2[104] = {
    { 33, 11 }, { 32, 11 }, { 31, 11 }, { 30, 11 }, { 29, 11 }, { 28, 11 }, { 27, 11 }, { 26, 11 },
    { 25, 11 }, { 24, 11 }, { 23, 11 }, { 22, 11 }, { 21, 10 }, { 21, 10 }, { 20, 10 }, { 20, 10 },
    { 19, 10 }, { 19, 10 }, { 18, 10 }, { 18, 10 }, { 17, 10 }, { 17, 10 }, { 16, 10 }, { 16, 10 },
    { 15, 8 }, { 15, 8 }, { 15, 8 }, { 15, 8 }, { 15, 8 }, { 15, 8 }, { 15, 8 }, { 15, 8 },
    { 14, 8 }, { 14, 8 }, { 14, 8 }, { 14, 8 }, { 14, 8 }, { 14, 8 }, { 14, 8 }, { 14, 8 },
    { 13, 8 }, { 13, 8 }, { 13, 8 }, { 13, 8 }, { 13, 8 }, { 13, 8 }, { 13, 8 }, { 13, 8 },
    { 12, 8 }, { 12, 8 }, { 12, 8 }, { 12, 8 }, { 12, 8 }, { 12, 8 }, { 12, 8 }, { 12, 8 },
    { 11, 8 }, { 11, 8 }, { 11, 8 }, { 11, 8 }, { 11, 8 }, { 11, 8 }, { 11, 8 }, { 11, 8 },
    { 10, 8 }, { 10, 8 }, { 10, 8 }, { 10, 8 }, { 10, 8 }, { 10, 8 }, { 10, 8 }, { 10, 8 },
    { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 },
    { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 }, { 9, 7 },
    { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 },
    { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 },
};

VlcCode DClumtab0[32] = {
    { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 },
    { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 },
    { 0, 3 }, { 0, 3 }, { 0, 3 }, { 0, 3 }, { 3, 3 }, { 3, 3 }, { 3, 3 }, { 3, 3 },
    { 4, 3 }, { 4, 3 }, { 4, 3 }, { 4, 3 }, { 5, 4 }, { 5, 4 }, { 6, 5 }, { -1, 0 },
};

VlcCode DClumtab1[16] = {
    { 7, 6 }, { 7, 6 }, { 7, 6 }, { 7, 6 }, { 7, 6 }, { 7, 6 }, { 7, 6 }, { 7, 6 },
    { 8, 7 }, { 8, 7 }, { 8, 7 }, { 8, 7 }, { 9, 8 }, { 9, 8 }, { 10, 9 }, { 11, 9 },
};

VlcCode DCchromtab0[32] = {
    { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 }, { 0, 2 },
    { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 }, { 1, 2 },
    { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 }, { 2, 2 },
    { 3, 3 }, { 3, 3 }, { 3, 3 }, { 3, 3 }, { 4, 4 }, { 4, 4 }, { 5, 5 }, { -1, 0 },
};

VlcCode DCchromtab1[32] = {
    { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 },
    { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 },
    { 7, 7 }, { 7, 7 }, { 7, 7 }, { 7, 7 }, { 7, 7 }, { 7, 7 }, { 7, 7 }, { 7, 7 },
    { 8, 8 }, { 8, 8 }, { 8, 8 }, { 8, 8 }, { 9, 9 }, { 9, 9 }, { 10, 10 }, { 11, 10 },
};

/* MSSG getvlc.h's DCT coefficient tables: run, level and length, by the next bits. */

DctCode DCTtabfirst[12] = {
    { 0, 2, 4 }, { 2, 1, 4 }, { 1, 1, 3 }, { 1, 1, 3 }, { 0, 1, 1 }, { 0, 1, 1 }, { 0, 1, 1 }, { 0, 1, 1 },
    { 0, 1, 1 }, { 0, 1, 1 }, { 0, 1, 1 }, { 0, 1, 1 },
};

DctCode DCTtabnext[12] = {
    { 0, 2, 4 }, { 2, 1, 4 }, { 1, 1, 3 }, { 1, 1, 3 }, { 64, 0, 2 }, { 64, 0, 2 }, { 64, 0, 2 }, { 64, 0, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
};

DctCode DCTtab0[60] = {
    { 65, 0, 6 }, { 65, 0, 6 }, { 65, 0, 6 }, { 65, 0, 6 }, { 2, 2, 7 }, { 2, 2, 7 }, { 9, 1, 7 }, { 9, 1, 7 },
    { 0, 4, 7 }, { 0, 4, 7 }, { 8, 1, 7 }, { 8, 1, 7 }, { 7, 1, 6 }, { 7, 1, 6 }, { 7, 1, 6 }, { 7, 1, 6 },
    { 6, 1, 6 }, { 6, 1, 6 }, { 6, 1, 6 }, { 6, 1, 6 }, { 1, 2, 6 }, { 1, 2, 6 }, { 1, 2, 6 }, { 1, 2, 6 },
    { 5, 1, 6 }, { 5, 1, 6 }, { 5, 1, 6 }, { 5, 1, 6 }, { 13, 1, 8 }, { 0, 6, 8 }, { 12, 1, 8 }, { 11, 1, 8 },
    { 3, 2, 8 }, { 1, 3, 8 }, { 0, 5, 8 }, { 10, 1, 8 }, { 0, 3, 5 }, { 0, 3, 5 }, { 0, 3, 5 }, { 0, 3, 5 },
    { 0, 3, 5 }, { 0, 3, 5 }, { 0, 3, 5 }, { 0, 3, 5 }, { 4, 1, 5 }, { 4, 1, 5 }, { 4, 1, 5 }, { 4, 1, 5 },
    { 4, 1, 5 }, { 4, 1, 5 }, { 4, 1, 5 }, { 4, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 },
    { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 },
};

DctCode DCTtab0a[252] = {
    { 65, 0, 6 }, { 65, 0, 6 }, { 65, 0, 6 }, { 65, 0, 6 }, { 7, 1, 7 }, { 7, 1, 7 }, { 8, 1, 7 }, { 8, 1, 7 },
    { 6, 1, 7 }, { 6, 1, 7 }, { 2, 2, 7 }, { 2, 2, 7 }, { 0, 7, 6 }, { 0, 7, 6 }, { 0, 7, 6 }, { 0, 7, 6 },
    { 0, 6, 6 }, { 0, 6, 6 }, { 0, 6, 6 }, { 0, 6, 6 }, { 4, 1, 6 }, { 4, 1, 6 }, { 4, 1, 6 }, { 4, 1, 6 },
    { 5, 1, 6 }, { 5, 1, 6 }, { 5, 1, 6 }, { 5, 1, 6 }, { 1, 5, 8 }, { 11, 1, 8 }, { 0, 11, 8 }, { 0, 10, 8 },
    { 13, 1, 8 }, { 12, 1, 8 }, { 3, 2, 8 }, { 1, 4, 8 }, { 2, 1, 5 }, { 2, 1, 5 }, { 2, 1, 5 }, { 2, 1, 5 },
    { 2, 1, 5 }, { 2, 1, 5 }, { 2, 1, 5 }, { 2, 1, 5 }, { 1, 2, 5 }, { 1, 2, 5 }, { 1, 2, 5 }, { 1, 2, 5 },
    { 1, 2, 5 }, { 1, 2, 5 }, { 1, 2, 5 }, { 1, 2, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 },
    { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 3, 1, 5 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 },
    { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 },
    { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 },
    { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 },
    { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 1, 1, 3 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 },
    { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 },
    { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 64, 0, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 },
    { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 },
    { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 3, 4 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 },
    { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 1, 2 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 },
    { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 },
    { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 },
    { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 },
    { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 2, 3 }, { 0, 4, 5 }, { 0, 4, 5 }, { 0, 4, 5 }, { 0, 4, 5 },
    { 0, 4, 5 }, { 0, 4, 5 }, { 0, 4, 5 }, { 0, 4, 5 }, { 0, 5, 5 }, { 0, 5, 5 }, { 0, 5, 5 }, { 0, 5, 5 },
    { 0, 5, 5 }, { 0, 5, 5 }, { 0, 5, 5 }, { 0, 5, 5 }, { 9, 1, 7 }, { 9, 1, 7 }, { 1, 3, 7 }, { 1, 3, 7 },
    { 10, 1, 7 }, { 10, 1, 7 }, { 0, 8, 7 }, { 0, 8, 7 }, { 0, 9, 7 }, { 0, 9, 7 }, { 0, 12, 8 }, { 0, 13, 8 },
    { 2, 3, 8 }, { 4, 2, 8 }, { 0, 14, 8 }, { 0, 15, 8 },
};

DctCode DCTtab1[8] = {
    { 16, 1, 10 }, { 5, 2, 10 }, { 0, 7, 10 }, { 2, 3, 10 }, { 1, 4, 10 }, { 15, 1, 10 }, { 14, 1, 10 }, { 4, 2, 10 },
};

DctCode DCTtab1a[8] = {
    { 5, 2, 9 }, { 5, 2, 9 }, { 14, 1, 9 }, { 14, 1, 9 }, { 2, 4, 10 }, { 16, 1, 10 }, { 15, 1, 9 }, { 15, 1, 9 },
};

DctCode DCTtab2[16] = {
    { 0, 11, 12 }, { 8, 2, 12 }, { 4, 3, 12 }, { 0, 10, 12 }, { 2, 4, 12 }, { 7, 2, 12 }, { 21, 1, 12 }, { 20, 1, 12 },
    { 0, 9, 12 }, { 19, 1, 12 }, { 18, 1, 12 }, { 1, 5, 12 }, { 3, 3, 12 }, { 0, 8, 12 }, { 6, 2, 12 }, { 17, 1, 12 },
};

DctCode DCTtab3[16] = {
    { 10, 2, 13 }, { 9, 2, 13 }, { 5, 3, 13 }, { 3, 4, 13 }, { 2, 5, 13 }, { 1, 7, 13 }, { 1, 6, 13 }, { 0, 15, 13 },
    { 0, 14, 13 }, { 0, 13, 13 }, { 0, 12, 13 }, { 26, 1, 13 }, { 25, 1, 13 }, { 24, 1, 13 }, { 23, 1, 13 }, { 22, 1, 13 },
};

DctCode DCTtab4[16] = {
    { 0, 31, 14 }, { 0, 30, 14 }, { 0, 29, 14 }, { 0, 28, 14 }, { 0, 27, 14 }, { 0, 26, 14 }, { 0, 25, 14 }, { 0, 24, 14 },
    { 0, 23, 14 }, { 0, 22, 14 }, { 0, 21, 14 }, { 0, 20, 14 }, { 0, 19, 14 }, { 0, 18, 14 }, { 0, 17, 14 }, { 0, 16, 14 },
};

DctCode DCTtab5[16] = {
    { 0, 40, 15 }, { 0, 39, 15 }, { 0, 38, 15 }, { 0, 37, 15 }, { 0, 36, 15 }, { 0, 35, 15 }, { 0, 34, 15 }, { 0, 33, 15 },
    { 0, 32, 15 }, { 1, 14, 15 }, { 1, 13, 15 }, { 1, 12, 15 }, { 1, 11, 15 }, { 1, 10, 15 }, { 1, 9, 15 }, { 1, 8, 15 },
};

DctCode DCTtab6[16] = {
    { 1, 18, 16 }, { 1, 17, 16 }, { 1, 16, 16 }, { 1, 15, 16 }, { 6, 3, 16 }, { 16, 2, 16 }, { 15, 2, 16 }, { 14, 2, 16 },
    { 13, 2, 16 }, { 12, 2, 16 }, { 11, 2, 16 }, { 31, 1, 16 }, { 30, 1, 16 }, { 29, 1, 16 }, { 28, 1, 16 }, { 27, 1, 16 },
};

s32 Get_macroblock_type(void) {
    s32 macroblock_type;

    if (ld->scalable_mode == SC_SNR) {
        macroblock_type = Get_SNRMB_type();
    } else {
        switch (picture_coding_type) {
        case I_TYPE:
            macroblock_type = ld->pict_scal ? Get_I_Spatial_macroblock_type() : Get_I_macroblock_type();
            break;
        case P_TYPE:
            macroblock_type = ld->pict_scal ? Get_P_Spatial_macroblock_type() : Get_P_macroblock_type();
            break;
        case B_TYPE:
            macroblock_type = ld->pict_scal ? Get_B_Spatial_macroblock_type() : Get_B_macroblock_type();
            break;
        case D_TYPE:
            macroblock_type = Get_D_macroblock_type();
            break;
        }
    }
    return macroblock_type;
}

s32 Get_I_macroblock_type(void) {
    if (Get_Bits1()) {
        return MACROBLOCK_INTRA;
    }
    if (Get_Bits1()) {
        return MACROBLOCK_QUANT | MACROBLOCK_INTRA;
    }
    Fault_Flag = 1;
    return MACROBLOCK_QUANT | MACROBLOCK_INTRA;
}

s32 Get_P_macroblock_type(void) {
    s32 bits = Show_Bits(6);
    VlcCode *table;

    if (bits >= 8) {
        bits >>= 3;
        table = PMBtab0;
    } else if (bits != 0) {
        table = PMBtab1;
    } else {
        goto bad;
    }
    Flush_Buffer(table[bits].length);
    return table[bits].value;
bad:
    Fault_Flag = 1;
    return 0;
}

s32 Get_B_macroblock_type(void) {
    s32 bits = Show_Bits(6);
    VlcCode *table;

    if (bits >= 8) {
        bits >>= 2;
        table = BMBtab0;
    } else if (bits != 0) {
        table = BMBtab1;
    } else {
        goto bad;
    }
    Flush_Buffer(table[bits].length);
    return table[bits].value;
bad:
    Fault_Flag = 1;
    return 0;
}

s32 Get_D_macroblock_type(void) {
    if (Get_Bits1() == 0) {
        Fault_Flag = 1;
    }
    return MACROBLOCK_INTRA;
}

s32 Get_I_Spatial_macroblock_type(void) {
    s32 bits = Show_Bits(4);
    s32 value;

    if (bits != 0) {
        Flush_Buffer(spIMBtab[bits].length);
        value = spIMBtab[bits].value;
    } else {
        Fault_Flag = 1;
        value = 0;
    }
    return value;
}

s32 Get_P_Spatial_macroblock_type(void) {
    s32 bits = Show_Bits(7);
    VlcCode *table;

    if (bits < 2) {
        Fault_Flag = 1;
        return 0;
    }
    if (bits < 16) {
        table = spPMBtab1;
    } else {
        bits >>= 3;
        table = spPMBtab0;
    }
    Flush_Buffer(table[bits].length);
    return table[bits].value;
}

s32 Get_B_Spatial_macroblock_type(void) {
    s32 code = Show_Bits(9);
    VlcCode *e;

    if (code >= 64) {
        e = &spBMBtab0[code >> 5];
    } else if (code >= 16) {
        e = &spBMBtab1[code >> 2];
    } else if (code >= 8) {
        e = &spBMBtab2[code];
    } else {
        Fault_Flag = 1;
        return 0;
    }
    Flush_Buffer(e->length);
    return e->value;
}

s32 Get_SNRMB_type(void) {
    s32 bits = Show_Bits(3);
    s32 value;

    if (bits != 0) {
        Flush_Buffer(SNRMBtab[bits].length);
        value = SNRMBtab[bits].value;
    } else {
        Fault_Flag = 1;
        value = 0;
    }
    return value;
}

s32 Get_motion_code(void) {
    s32 code;

    if (Get_Bits1()) {
        return 0;
    }
    if ((code = Show_Bits(9)) >= 64) {
        code >>= 6;
        Flush_Buffer(MVtab0[code].length);
        return Get_Bits1() ? -MVtab0[code].value : MVtab0[code].value;
    }
    if (code >= 24) {
        code >>= 3;
        Flush_Buffer(MVtab1[code].length);
        return Get_Bits1() ? -MVtab1[code].value : MVtab1[code].value;
    }
    if ((code -= 12) < 0) {
        Fault_Flag = 1;
        return 0;
    }
    Flush_Buffer(MVtab2[code].length);
    return Get_Bits1() ? -MVtab2[code].value : MVtab2[code].value;
}

s32 Get_dmvector(void) {
    if (!Get_Bits(1)) {
        return 0;
    }
    return Get_Bits(1) ? -1 : 1;
}

s32 Get_coded_block_pattern(void) {
    s32 code = Show_Bits(9);
    VlcCode *table;

    if (code >= 128) {
        code >>= 4;
        table = CBPtab0;
    } else if (code >= 8) {
        code >>= 1;
        table = CBPtab1;
    } else if (code > 0) {
        table = CBPtab2;
    } else {
        goto error;
    }
    Flush_Buffer(table[code].length);
    return table[code].value;
error:
    Fault_Flag = 1;
    return 0;
}

s32 Get_macroblock_address_increment(void) {
    s32 code;
    s32 val;

    val = 0;
    while ((code = Show_Bits(11)) < 24) {
        if (code != 15) {
            if (code == 8) {
                val += 33;
            } else {
                Fault_Flag = 1;
                return 1;
            }
        }
        Flush_Buffer(11);
    }
    if (code >= 1024) {
        Flush_Buffer(1);
        return val + 1;
    }
    if (code >= 128) {
        code >>= 6;
        Flush_Buffer(MBAtab1[code].length);
        return val + MBAtab1[code].value;
    }
    code -= 24;
    Flush_Buffer(MBAtab2[code].length);
    return val + MBAtab2[code].value;
}

s32 Get_Luma_DC_dct_diff(void) {
    s32 code;
    s32 size;
    s32 dct_diff;

    code = Show_Bits(5);
    if (code < 31) {
        size = DClumtab0[code].value;
        Flush_Buffer(DClumtab0[code].length);
    } else {
        code = Show_Bits(9) - 0x1F0;
        size = DClumtab1[code].value;
        Flush_Buffer(DClumtab1[code].length);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = Get_Bits(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff -= (1 << size) - 1;
        }
    }
    return dct_diff;
}

s32 Get_Chroma_DC_dct_diff(void) {
    s32 code;
    s32 size;
    s32 dct_diff;

    code = Show_Bits(5);
    if (code < 31) {
        size = DCchromtab0[code].value;
        Flush_Buffer(DCchromtab0[code].length);
    } else {
        code = Show_Bits(10) - 0x3E0;
        size = DCchromtab1[code].value;
        Flush_Buffer(DCchromtab1[code].length);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = Get_Bits(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff -= (1 << size) - 1;
        }
    }
    return dct_diff;
}
