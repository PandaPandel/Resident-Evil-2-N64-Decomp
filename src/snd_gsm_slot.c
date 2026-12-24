#include "common.h"
#include "boot_api.h"
#include "snd.h"

/* This file and gsm_decode.c are built with KMC GCC 2.7.2 -O3 and an assembler that leaves the delay
   slots unfilled (toolchains.txt: kmc_g). */

void snd_gsm_slot_init(GsmSlot *slot, s32 src_addr, s32 out_buf, s32 out_len, s32 read_fn) {
    bzero(slot, 0x190);
    slot->nrp = 40;
    slot->src_addr = src_addr;
    slot->out_buf = out_buf;
    slot->out_len = out_len;
    slot->drain_left = 0;
    slot->read_fn = (void (*)(s32, void *, s32, void *)) read_fn;
    osCreateMesgQueue(slot->read_mq, slot->read_msg, 1);
    if ((src_addr == 0) | (read_fn == 0)) {
        slot->stream_state = 0;
    } else {
        slot->stream_state = 1;
    }
    slot->reading = 0;
    slot->header_word1_lo = 0;
    slot->read_left = 0;
    slot->frames_left = 0;
    slot->bit_pos = 0;
    slot->read_pos = 0;
    slot->decode_pos = 0;
    slot->write_pos = 0;
    slot->play_pos = 0;
    slot->frames_per_fill = 2;
}

/* One step of the stream: take a finished read (its first block's header sets the counts), start
   the next read, then fill the ring at out_buf up to frames_per_fill blocks, with silence at the end. */
void snd_gsm_slot_fill(GsmSlot *slot) {
    s32 count = slot->frames_per_fill;
    s32 size;
    s32 base;
    s32 pos;
    u16 left;

    if (slot->reading != 0) {
        if (osRecvMesg(slot->read_mq, NULL, 0) >= 0) {
            if (slot->read_pos == 0) {
                slot->bit_pos = 0x60;
                slot->frames_left = slot->in_ring.w[1] >> 16;
                slot->header_word1_lo = slot->in_ring.w[1];
                slot->read_left = slot->in_ring.w[2] & 0xFFFFFF;
            }
            slot->read_pos += 0x400;
            if ((u32) slot->read_left > 0x100) {
                slot->read_left -= 0x100;
            } else {
                slot->read_left = 0;
            }
            slot->reading = 0;
        }
    }
    if (slot->reading == 0) {
        if (slot->stream_state == 1 || slot->stream_state == 2 || slot->stream_state == 3) {
            u32 v = slot->read_pos;

            if (v - slot->decode_pos <= 0xC00) {
                if (v == 0) {
                    size = 0x400;
                } else {
                    v = slot->read_left;
                    size = 0x400;
                    if (v <= 0x100) {
                        size = v << 2;
                    }
                }
                if (size > 0) {
                    base = slot->src_addr;
                    pos = slot->read_pos;
                    slot->reading = 1;
                    slot->read_fn(base + pos, &slot->in_ring.b[pos & 0xFF8], size, slot->read_mq);
                }
            }
        }
    }
    while ((u32) (slot->write_pos - slot->play_pos) < (u32) (slot->out_len - 0xA0)) {
        if (slot->stream_state != 1 && slot->frames_left == 0) {
            break;
        }
        {
            u32 v = slot->read_pos;

            if (v == 0 || slot->read_left != 0) {
                if (v - slot->decode_pos <= 0x24) {
                    break;
                }
            }
        }
        if (count <= 0) {
            break;
        }
        gsm_decode_ring_frame(slot, (void *) (slot->out_buf + (((u32) slot->write_pos % (u32) slot->out_len) >> 2) * 8));
        left = --slot->frames_left;
        slot->decode_pos = ((u32) slot->bit_pos >> 3) & ~3;
        slot->write_pos += 0xA0;
        if (left == 0) {
            slot->drain_left = slot->out_len;
        }
        count--;
    }
    if (slot->stream_state == 3 || slot->stream_state == 4) {
        if (slot->frames_left == 0) {
            while ((u32) (slot->write_pos - slot->play_pos) < (u32) (slot->out_len - 0xA0) && count > 0) {
                bzero((void *) (slot->out_buf + (((u32) slot->write_pos % (u32) slot->out_len) >> 2) * 8), 0x140);
                count--;
                slot->write_pos += 0xA0;
            }
        }
    }
    if (slot->stream_state == 1) {
        if ((u32) (slot->write_pos - slot->play_pos) >= (u32) (slot->out_len - 0x140)) {
            slot->stream_state = 2;
        }
    }
}

static inline u32 snd_gsm_min(u32 a, u32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

/* Counts down drain_left (state 3 -> 4 at zero) and advances play_pos by samples, at most to write_pos;
   returns how far. The minimum is a helper: the bytes need it. */
u32 snd_gsm_slot_consume(GsmSlot *slot, u32 samples) {
    u32 n;

    if (slot->stream_state != 3) {
        return 0;
    }
    if (slot->drain_left > 0) {
        slot->drain_left -= samples;
        if (slot->drain_left <= 0) {
            slot->stream_state = 4;
            slot->drain_left = 0;
        }
    }
    n = snd_gsm_min(samples, slot->write_pos - slot->play_pos);
    slot->play_pos += n;
    return n;
}

void snd_gsm_slot_set_playing(GsmSlot *slot) {
    if (slot->stream_state == 2) {
        slot->stream_state = 3;
    }
}

void snd_gsm_slot_set_ended(GsmSlot *slot) {
    slot->stream_state = 4;
}
