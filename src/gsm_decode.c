/* gsm_decode_frame follows libgsm's gsm_decode.c.
 * Copyright 1992 by Jutta Degener and Carsten Bormann, Technische Universitaet Berlin. See LICENSES/gsm for
 * details. THERE IS ABSOLUTELY NO WARRANTY FOR THIS SOFTWARE. */
#include "common.h"
#include "PR/os_libc.h" /* bzero */
#include "snd.h"


/* Turns eight stream parameters into the next set of fixed-point coefficients
   ((x - offset) << 10, scaled by a Q15 factor, rounded to even), then hands them on. */
void gsm_decode_lar_and_filter(GsmSlot *slot, const s16 *lar_codes, s32 residual, s32 pcm_out) {
    s16 *d = slot->LARpp[slot->j];

    d[0] = ((((lar_codes[0] - 32) << 10) * 0x3333 + 0x4000) >> 15) << 1;
    d[1] = ((((lar_codes[1] - 32) << 10) * 0x3333 + 0x4000) >> 15) << 1;
    d[2] = ((((lar_codes[2] << 10) - 0x5000) * 0x3333 + 0x4000) >> 15) << 1;
    d[3] = ((((lar_codes[3] << 10) - 0x2C00) * 0x3333 + 0x4000) >> 15) << 1;
    d[4] = ((((lar_codes[4] << 10) - 0x20BC) * 0x4B17 + 0x4000) >> 15) << 1;
    d[5] = ((((lar_codes[5] << 10) - 0x1200) * 0x4444 + 0x4000) >> 15) << 1;
    d[6] = (((((lar_codes[6] - 4) << 10) + 0x2AA) * 0x7ADE + 0x4000) >> 15) << 1;
    d[7] = ((((lar_codes[7] << 10) - 0x710) * 0x740C + 0x4000) >> 15) << 1;
    Gsm_Short_Term_Synthesis_Filter(slot, residual, pcm_out);
    slot->j ^= 1;
}

/* Four sub-blocks through Gsm_RPE_Decoding / Gsm_Long_Term_Synthesis_Filtering, then the coefficients. */
inline void gsm_decode_subframes(GsmSlot *slot, const s16 *LARcr, s16 *Ncr, s16 *bcr, s16 *Mcr,
                                 s16 *xmaxcr, u8 *xMcr, s32 s) {
    s16 buf[40];
    s32 i;

    i = 0;
    do {
        Gsm_RPE_Decoding(*xmaxcr, *Mcr, xMcr, buf);
        Gsm_Long_Term_Synthesis_Filtering(slot, *Ncr, *bcr, buf);
        i++;
        bcr++;
        Ncr++;
        xmaxcr++;
        Mcr++;
        xMcr += 0x1A;
    } while (i < 4);
    gsm_decode_lar_and_filter(slot, LARcr, (s32)slot, s);
}

/* libgsm's gsm_decode: unpacks a frame (no magic check; c[0]'s low nibble is the first parameter)
   and decodes it. The four subframes are a loop here, 7 bytes each. */
s32 gsm_decode_frame(GsmSlot *slot, u8 *c, s32 pcm_out) {
    s16 LARc[8];
    s16 Nc[4];
    s16 Mc[4];
    s16 bc[4];
    s16 xmaxc[4];
    s16 xmc[52];
    s32 i;

    LARc[0] = (c[1] >> 6) | ((c[0] & 0xF) << 2);
    LARc[1] = c[1] & 0x3F;
    LARc[2] = c[2] >> 3;
    LARc[3] = (c[3] >> 6) | ((c[2] & 7) << 2);
    LARc[4] = (c[3] >> 2) & 0xF;
    LARc[5] = (c[4] >> 6) | ((c[3] & 3) << 2);
    LARc[6] = (c[4] >> 3) & 7;
    LARc[7] = c[4] & 7;
    for (i = 0; i < 4; i++) {
        Nc[i] = c[i * 7 + 5] >> 1;
        bc[i] = ((c[i * 7 + 5] & 1) << 1) | (c[i * 7 + 6] >> 7);
        Mc[i] = (c[i * 7 + 6] >> 5) & 3;
        xmaxc[i] = (c[i * 7 + 7] >> 7) | ((c[i * 7 + 6] & 0x1F) << 1);
        xmc[i * 13 + 0] = (c[i * 7 + 7] >> 4) & 7;
        xmc[i * 13 + 1] = (c[i * 7 + 7] >> 1) & 7;
        xmc[i * 13 + 2] = ((c[i * 7 + 7] & 1) << 2) | (c[i * 7 + 8] >> 6);
        xmc[i * 13 + 3] = (c[i * 7 + 8] >> 3) & 7;
        xmc[i * 13 + 4] = c[i * 7 + 8] & 7;
        xmc[i * 13 + 5] = c[i * 7 + 9] >> 5;
        xmc[i * 13 + 6] = (c[i * 7 + 9] >> 2) & 7;
        xmc[i * 13 + 7] = (c[i * 7 + 10] >> 7) | ((c[i * 7 + 9] & 3) << 1);
        xmc[i * 13 + 8] = (c[i * 7 + 10] >> 4) & 7;
        xmc[i * 13 + 9] = (c[i * 7 + 10] >> 1) & 7;
        xmc[i * 13 + 10] = ((c[i * 7 + 10] & 1) << 2) | (c[i * 7 + 11] >> 6);
        xmc[i * 13 + 11] = (c[i * 7 + 11] >> 3) & 7;
        xmc[i * 13 + 12] = c[i * 7 + 11] & 7;
    }
    gsm_decode_subframes(slot, LARc, Nc, bc, Mc, xmaxc, (u8 *) xmc, pcm_out);
    return 0;
}

/* gsm_decode with its frame read from the slot's bit ring (gsm_decode_frame reads bytes): a
   count of frames comes first, in a run of frames (run_left) or of silence (silence_left). */
s32 gsm_decode_ring_frame(GsmSlot *slot, s32 pcm_out) {
/* Takes n bits of the ring, low bits first, into dst. */
#define GSM_BITS(dst, n)                                                        \
    if (left > (n)) {                                                           \
        dst = word & ((1 << (n)) - 1);                                          \
        word >>= (n);                                                           \
        left -= (n);                                                            \
    } else {                                                                    \
        dst = word & ((1 << left) - 1);                                         \
        pos += 32;                                                              \
        word = buf[(pos >> 5) & mask];                                          \
        if (left != (n)) {                                                      \
            dst |= (word & ((1 << ((n) - left)) - 1)) << left;                  \
        }                                                                       \
        word >>= (n) - left;                                                    \
        left += 32 - (n);                                                       \
    }
    s16 LARc[8];
    s16 Nc[4];
    s16 Mc[4];
    s16 bc[4];
    s16 xmaxc[4];
    s16 xmc[52];
    s32 i;
    s32 pos = slot->bit_pos;
    u32 *buf = slot->in_ring.w;
    s32 mask = 0x3FF; /* of the ring's words */
    u32 flag;
    s32 left; /* bits left in word */
    u32 word;

    word = buf[(pos >> 5) & mask] >> (pos & 0x1F);
    left = 32 - (pos & 0x1F);

    if (slot->run_left == 0 && slot->silence_left == 0) {
        GSM_BITS(flag, 1);
        if (flag != 0) {
            GSM_BITS(slot->silence_left, 4);
            slot->silence_left++;
        } else {
            GSM_BITS(slot->run_left, 7);
            slot->run_left++;
        }
    }
    if (slot->silence_left != 0) {
        bzero((void *) pcm_out, 0x140);
        slot->silence_left--;
    } else {
        GSM_BITS(LARc[0], 6);
        GSM_BITS(LARc[1], 6);
        GSM_BITS(LARc[2], 5);
        GSM_BITS(LARc[3], 5);
        GSM_BITS(LARc[4], 4);
        GSM_BITS(LARc[5], 4);
        GSM_BITS(LARc[6], 3);
        GSM_BITS(LARc[7], 3);
        for (i = 0; i < 4; i++) {
            GSM_BITS(Nc[i], 7);
            GSM_BITS(bc[i], 2);
            GSM_BITS(Mc[i], 2);
            GSM_BITS(xmaxc[i], 6);
            GSM_BITS(xmc[i * 13 + 0], 3);
            GSM_BITS(xmc[i * 13 + 1], 3);
            GSM_BITS(xmc[i * 13 + 2], 3);
            GSM_BITS(xmc[i * 13 + 3], 3);
            GSM_BITS(xmc[i * 13 + 4], 3);
            GSM_BITS(xmc[i * 13 + 5], 3);
            GSM_BITS(xmc[i * 13 + 6], 3);
            GSM_BITS(xmc[i * 13 + 7], 3);
            GSM_BITS(xmc[i * 13 + 8], 3);
            GSM_BITS(xmc[i * 13 + 9], 3);
            GSM_BITS(xmc[i * 13 + 10], 3);
            GSM_BITS(xmc[i * 13 + 11], 3);
            GSM_BITS(xmc[i * 13 + 12], 3);
        }
        slot->run_left--;
        gsm_decode_subframes(slot, LARc, Nc, bc, Mc, xmaxc, (u8 *) xmc, pcm_out);
    }
    {
        s32 end = (pos & ~0x1F) + 0x20;

        slot->bit_pos = end - left;
    }
    return 0;
}
