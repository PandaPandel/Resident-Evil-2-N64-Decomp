#include "zlib.h"
#include "common.h"
#include "game.h"
#include "boot_api.h"
#include "inflater.h"
#include "gfx.h"
#include "main.h"
#include "mpeg2dec.h"
#include "snd.h"
#include "boot.h"

u8 *gAssetDirectory = NULL;    /* the asset files' directory, header and records */
s32 gAssetDirectorySize = 0;
s32 gAssetFileCount = 0;
char *gAssetBuildStamp = "Not Loaded"; /* the text in the directory's header; nothing reads it */
s32 gAssetDirectoryUnused = 0;            /* set to 0 when the directory is loaded; nothing reads it */
BootPair *gAssetEntries = NULL;

s32 gVoiceGsmHandle = -1;
s32 gVoiceUnused[2] = { 0, 0 }; /* nothing uses them */
s32 gVoiceState = 0;
u8 gVoiceVolume = 0;
void (*gVoiceStateHandlers[])(void) = { Xa_control_stop, Xa_control_init, Xa_control_play, Xa_control_end };

u16 *gBitstreamSrc = NULL;
u32 gBitstreamBits = 0;
s32 gBitstreamBitCount = 32;

s32 gAssetRomBase = 0;
u32 gAssetScratchTop = 0;

s32 asset_get_rom_addr(s32 file_id) {
    return gAssetRomBase + gAssetEntries[file_id].offset;
}

/* reads the asset container's directory (overlay table slot 0x43: a 0x28-byte header, whose
   first word counts the 8-byte records after it) */
void asset_load_directory(void) {
    s32 header[0x40];
    OverlayRecord *entry;
    s32 *p;
    s32 size;

    entry = get_overlay_table_entry(0x43);
    p = (s32 *)(((s32)header + 7) & ~7);
    gAssetRomBase = entry->rom;
    dma_read_rom_args_swapped(gAssetRomBase, p, 0x28);
    gAssetFileCount = *p;
    size = gAssetFileCount * 8 + 0x28;
    gAssetDirectorySize = size;
    gAssetDirectory = (u8 *)topmem_alloc(size);
    dma_read_rom_args_swapped(gAssetRomBase, gAssetDirectory, size);
    gAssetDirectoryUnused = 0;
    gAssetEntries = (BootPair *)(gAssetDirectory + 0x28);
    gAssetBuildStamp = gAssetDirectory + 8;
    G.Status_flg &= ~STATUS_VOICE;
}

void Cd_init(void) {
    gVoiceState = 0;
    G.Status_flg &= ~STATUS_VOICE;
}

void Cd_system_control(void) {
    Xa_control();
}


/* plays voice line no at the volume gVoiceVolume * gVoiceUserVolume / 100 */
void Xa_play(u32 mode, u32 no) {
    u16 id;

    if (gCurrentVoiceTable != NULL) {
        G.Status_flg |= STATUS_VOICE;
        gVoiceState = 1;
        id = gCurrentVoiceTable[no];
        if (id & 0x8000) {
            gVoiceGsmHandle = snd_gsm_play(id & 0x7FFF, 8000, 0x7F,
                                              (u32)(gVoiceVolume * gVoiceUserVolume) / 100, 0x3F, 0, 0);
        } else {
            gVoiceGsmHandle = snd_gsm_play(id, 16000, 0x7F,
                                              (u32)(gVoiceVolume * gVoiceUserVolume) / 100, 0x3F, 0, 0);
        }
    }
}

void voice_stop(void) {
    if (snd_gsm_is_playing(gVoiceGsmHandle) & 0xFF) {
        snd_gsm_stop(gVoiceGsmHandle);
    }
    gVoiceState = 3;
}

void Xa_control(void) {
    gVoiceStateHandlers[gVoiceState]();
}

void Xa_control_stop(void) {
    gVoiceState = 0;
    G.Status_flg &= ~STATUS_VOICE;
}

void Xa_control_init(void) {
    gVoiceState = 2;
}

void boot_unused_stub3(void) {

}

void boot_unused_stub4(void) {

}

void Xa_control_play(void) {
    if (!(snd_gsm_is_playing(gVoiceGsmHandle) & 0xFF)) {
        gVoiceState = 3;
    }
}

void Xa_control_end(void) {
    gVoiceState = 0;
    G.Status_flg &= ~STATUS_VOICE;
}

/* a file's decoded size: the second word of the 8-byte trailer after its (even-padded) data */
s32 asset_get_decoded_size(s32 file_id) {
    s32 trailer[2];
    s32 size;
    s32 start;

    size = gAssetEntries[file_id].size;
    start = gAssetRomBase + gAssetEntries[file_id].offset;
    if (size == 0) {
        return 0;
    }
    if (size & 1) {
        size++;
    }
    dma_read_rom_args_swapped(start + size, trailer, 8);
    return trailer[1];
}

/* loads file File_no of the asset container to Address: reads its 8-byte trailer and decodes by the
   trailer's kind (1 stored, 2 RLE, 4 RLE16, 8 a word RLE the ROM never uses, 16 deflate). Returns the
   decoded size. start is made in two steps (in one, after the test: 16 instructions differ). */
s32 Cd_read(u32 File_no, void *Address, u32 Mode, const char *Mess) {
    Inflater inflater;
    u16 trailer[4];
    s32 start;
    s32 size;

    if (File_no == 0xFFFF || File_no == -1 || (size = gAssetEntries[File_no].size) == 0) {
        return 0;
    }
    start = gAssetRomBase;
    if (gAssetEntries[File_no].offset < 0) {
        BOOT_TRAP();
    }
    start += gAssetEntries[File_no].offset;
    if (size & 1) {
        size++;
    }
    dma_read_rom_args_swapped(start + size, trailer, 8);
    switch ((s16)trailer[0]) {
        case 1:
            dma_read_rom_args_swapped(start, Address, size);
            size = gAssetEntries[File_no].size;
            break;
        case 2:
            dma_read_rom_args_swapped(start, (void *)gBgDepthImage, size);
            size = rle_decode_u8(Address, (s8 *)gBgDepthImage);
            break;
        case 4:
            dma_read_rom_args_swapped(start, (void *)gBgDepthImage, size);
            size = rle_decode_u16(Address, (s16 *)gBgDepthImage);
            break;
        case 8:
            dma_read_rom_args_swapped(start, (void *)gBgDepthImage, size);
            size = rle_decode_u32(Address, (s32 *)gBgDepthImage);
            break;
        case 16:
            size = inflater.inflate_all(start, Address, gAssetEntries[File_no].size);
            break;
    }
    return size;
}

s32 asset_load_file_wrapper(s32 file_id, void *dst, s32 Mode, const char *tag) {
    return Cd_read(file_id, dst, Mode, tag);
}

s32 asset_read_raw(s32 file_id, void *dst, s32 offset, s32 len, s32 unused, const char *error) {
    s32 rom;
    s32 size;

    if (file_id == 0xFFFF || file_id == -1) {
        return 0;
    }
    rom = gAssetRomBase;
    size = gAssetEntries[file_id].size;
    if (gAssetEntries[file_id].offset < 0 || size == 0) {
        BOOT_TRAP();
    }
    rom += gAssetEntries[file_id].offset + offset;
    if (size & 1) {
        size++;
    }
    dma_read_rom_args_swapped(rom, dst, len);
    return size;
}

void Cd_seek(void) {

}

void Cd_cdsync_cb(void) {

}

void Cd_ready_cb(void) {

}

void Cd_set_stereo(u32 mode) {

}

void Set_volume(u32 vol) {
    gVoiceVolume = vol;
}

void Change_volume(void) {

}

/* Run-length decoders: a signed count n > 0 copies n items, n < 0 repeats the next item -n
   times, 0 ends; they return the bytes written. */
s32 rle_decode_u8(u8 *dst, s8 *src) {
    u8 *start = dst;
    s8 n;

    do {
        n = *src++;
        if (n > 0) {
            while (n-- != 0) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u8 v = *src++;

            while (n++ != 0) {
                *dst++ = v;
            }
        }
    } while (n != 0);
    return dst - start;
}

s32 rle_decode_u16(u16 *dst, s16 *src) {
    u16 *start = dst;
    s16 n;

    do {
        n = *src++;
        if (n > 0) {
            while (n-- != 0) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            u16 v = *src++;

            while (n++ != 0) {
                *dst++ = v;
            }
        }
    } while (n != 0);
    return (u8 *)dst - (u8 *)start;
}

s32 rle_decode_u32(s32 *dst, s32 *src) {
    s32 *start = dst;
    s32 n;

    do {
        n = *src++;
        if (n > 0) {
            while (n-- != 0) {
                *dst++ = *src++;
            }
        } else if (n < 0) {
            s32 v = *src++;

            while (n++ != 0) {
                *dst++ = v;
            }
        }
    } while (n != 0);
    return (u8 *)dst - (u8 *)start;
}

s32 asset_load_to_scratch_top(u16 file_id) {
    s32 size = asset_get_decoded_size(file_id);

    gAssetScratchTop = (gAssetScratchTop - size) & ~7;
    if (Cd_read(file_id, (void *)gAssetScratchTop, 0, 0) == 0) {
        BOOT_TRAP();
    }
    return size;
}

/* loads composite file file_id into dst: the file (read to gAssetScratchTop, top of memory) is a header
   of two words (little-endian halfwords), a chunk count, then per chunk a halfword: file id (low
   12 bits; 0 = zeros) and repeats - 1 (high 4). Each chunk is loaded 8-aligned and moved down,
   then repeated; returns the end. */
u32 asset_decode_composite(u16 file_id, s32 *dst) {
    u16 *hdr;
    u16 *p;
    s32 n;
    u32 unit;
    s32 *out;
    s32 *src;
    s32 *d;
    u32 reps;
    s32 got;
    s32 i;

    asset_load_to_scratch_top(file_id);
    hdr = (u16 *)gAssetScratchTop;
    out = dst;
    *out++ = hdr[0] | (hdr[1] << 16);
    hdr += 2;
    *out++ = hdr[0] | (hdr[1] << 16);
    hdr += 2;
    p = hdr;
    n = *p++;
    unit = ((u16 *)dst)[2];
    while (n--) {
        u32 id;

        id = *p++;
        reps = (id >> 12) + 1;
        id &= 0xFFF;
        if (id == 0) {
            s32 k = (reps * unit) >> 2;

            while (k--) {
                *out++ = 0;
            }
        } else {
            src = out;
            out = (s32 *)(((s32)out + 7) & ~7);
            got = Cd_read(id, out, 0, 0);
            if (out != src) {
                d = src;
                i = got >> 2;
                while (i--) {
                    *d++ = *out++;
                }
                out = src + (got >> 2);
            } else {
                out = out + (got >> 2);
            }
            if (reps >= 2) {
                i = ((reps - 1) * got) >> 2;
                while (i--) {
                    *out++ = *src++;
                }
            }
        }
    }
    if (gAssetScratchTop < (u32)out) {
        BOOT_TRAP();
    }
    return (u32)out;
}

void bitstream_open(u16 *src) {
    gBitstreamSrc = src;
    gBitstreamBits = *gBitstreamSrc++;
    gBitstreamBits |= *gBitstreamSrc++ << 16;
    gBitstreamBitCount = 32;
}

/* drops n bits of the stream bitstream_open opened, refilling it a halfword at a time */
static inline void bits_skip(s32 n) {
    s32 left = gBitstreamBitCount;
    u32 rest = gBitstreamBits >> n;
    s32 after = left - n;

    gBitstreamBits = rest;
    gBitstreamBitCount = after;
    if (after < 16) {
        u32 next = *gBitstreamSrc++;

        gBitstreamBitCount = left - n + 16;
        gBitstreamBits = rest | (next << after);
    }
}

/* Returns the next n bits of the stream and drops them. */
static inline u32 bits_get(s32 n) {
    u32 bits = gBitstreamBits & ((1 << n) - 1);

    bits_skip(n);
    return bits;
}

/* loads the delta-packed file file_id to dst; returns the end. The file is a bit stream:
   - a count, then that many words, each a 9-bit and a 15-bit half;
   - a 12-bit value and a run list: a count and a step, both in short codes, each step added count times. The value
     has one bit below the word's (a step of 1 is a half);
   - a run list of upper bits for the words the second part wrote: a count, how far on from the last run it
     starts, and which of the three fields (4, 8 and 8 bits) follow. */
u32 asset_decode_bitpacked(u16 file_id, u32 dst) {
    u32 *out;
    u32 *start;
    u32 *base;
    u32 value;
    s32 n;

    asset_load_to_scratch_top(file_id);
    bitstream_open((u16 *)gAssetScratchTop);
    n = bits_get(8);
    start = out = (u32 *)dst;
    while (n--) {
        *out++ = bits_get(9) | (bits_get(15) << 16);
    }
    base = out;
    value = *out++ = bits_get(12);
    value <<= 1;
    for (;;) {
        u32 code = gBitstreamBits;
        s32 count;
        s32 step;

        if (code & 1) {
            bits_skip(1);
            count = 1;
        } else if (code & 2) {
            bits_skip(2);
            count = 2;
        } else if (code & 4) {
            bits_skip(3);
            count = 3;
        } else if (code & 8) {
            count = bits_get(12) >> 4;
        } else if (code & 0x10) {
            count = bits_get(16) >> 5;
        } else {
            bits_skip(16);
            break;
        }
        code = gBitstreamBits;
        if (code & 1) {
            bits_skip(1);
            step = 2;
        } else if (code & 2) {
            bits_skip(2);
            step = 1;
        } else if (code & 4) {
            bits_skip(3);
            step = 0;
        } else if (code & 8) {
            step = bits_get(8) >> 4;
        } else if (code & 0x10) {
            step = bits_get(14) >> 5;
        } else if (code & 0x20) {
            bits_skip(6);
            step = ~bits_get(2);
        } else {
            bits_skip(7);
            step = bits_get(12) | ~0xFFF;
        }
        value &= ~1;
        while (count--) {
            value += step;
            *out++ = value >> 1;
        }
    }
    for (;;) {
        u32 code = gBitstreamBits;
        s32 count;
        u32 index;
        u32 upper;

        if (code & 1) {
            bits_skip(1);
            count = 1;
        } else if (code & 2) {
            count = bits_get(10) >> 2;
        } else {
            bits_skip(16);
            break;
        }
        code = gBitstreamBits;
        if (code & 1) {
            index = bits_get(5) >> 1;
        } else if (code & 2) {
            index = (bits_get(8) >> 2) + 0x10;
        } else if (code & 4) {
            index = (bits_get(13) >> 3) + 0x50;
        }
        code = bits_get(3); /* which upper bits follow: 12-15, 16-23, 24-31 */
        upper = 0;
        if (code & 1) {
            upper = bits_get(4) << 12;
        }
        if (code & 2) {
            upper |= bits_get(8) << 16;
        }
        if (code & 4) {
            upper |= bits_get(8) << 24;
        }
        base += index;
        while (count--) {
            *base++ |= upper;
        }
        base--;
    }
    *out = (u32)out - (u32)start;
    out++;
    if (gAssetScratchTop < (u32)out) {
        BOOT_TRAP();
    }
    return (u32)out;
}

u32 asset_load_bitpacked(u16 file_id, u32 dst) {
    u32 end;

    if (file_id == 0xFFFF) {
        return dst;
    }
    gAssetScratchTop = gRoomHeap + 0xAF800;
    end = asset_decode_bitpacked(file_id, dst);
    if (gAssetScratchTop < end) {
        BOOT_TRAP();
    }
    return end;
}

u32 asset_load_composite(u16 file_id, u32 dst) {
    u32 end;

    if (file_id == 0xFFFF) {
        return dst;
    }
    gAssetScratchTop = gRoomHeap + 0xAF800;
    end = asset_decode_composite(file_id, (s32 *)dst);
    if (gAssetScratchTop < end) {
        BOOT_TRAP();
    }
    return end;
}

/* loads file id, a list of pairs of file ids, to dest: per pair, a word from the list, a composite file
   (asset_decode_composite) and a asset_decode_bitpacked file, then a table of the offsets of both from dest. */
s32 asset_load_pair_list(s32 id, s32 dest) {
    s32 *second[6];
    s32 *first[6];
    s32 j;
    u16 file = id;
    u32 top;
    s32 *head;
    s32 *out;
    u32 *in;
    s32 n;
    s32 i;
    u32 w;
    s32 d;

    if (file == 0xFFFF) {
        return dest;
    }
    gAssetScratchTop = gRoomHeap + 0xAF800;
    asset_load_to_scratch_top(file);
    head = out = (s32 *)dest;
    top = gAssetScratchTop;
    out++;
    in = (u32 *)gAssetScratchTop;
    *out++ = n = *in++;
    j = 0;
    i = n;
    while (i--) {
        s32 word;
        u32 lo;

        gAssetScratchTop = top;
        w = *in++;
        word = *in++;
        first[j] = out;
        lo = w & 0xFFFF;
        *out = word;
        out = (s32 *)asset_decode_composite((w >> 16) + 0x49B, out + 1);
        second[j] = out;
        out = (s32 *)asset_decode_bitpacked(lo + 0x49B, (u32)out);
        j++;
    }
    d = out - head;
    head[0] = d * 4;
    for (i = 0; i < n; i++) {
        d = first[i] - head;
        *out++ = d * 4;
        d = second[i] - head;
        *out++ = d * 4;
    }
    if (gAssetScratchTop < (u32)out) {
        BOOT_TRAP();
    }
    return (s32)out;
}
