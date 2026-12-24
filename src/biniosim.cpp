/* Derived from mpeg2decode 1.2, as the game changed it.
 * Copyright (C) 1996, MPEG Software Simulation Group. All Rights Reserved.
 * Provided "as is", without warranty: the group's full notice is LICENSES/mssg. */
#include "common.h"
#include "boot_api.h"
#include "main.h"
#include "movie.h"
#include "mpeg2dec.h"

s32 gMovieReadPos;       /* where in the file the next read starts */
s32 gMovieReadBuffer;    /* 0x1000 bytes of the movie heap */
s32 gMovieReadBytesLeft; /* unread bytes at the buffer's end */
s32 gMovieBytesLeft;     /* of the file, not yet handed out */
s32 gMovieFrameBuffers[2]; /* gFrameBuffer0 and gSecondFramebuffer (movie_open) */
volatile u8 gMovieShownBufferIndex;
u8 *gMovieDecodedPlanes[3]; /* the frame to show (Y, Cb, Cr), set by movie_set_output_frame */

void biniosim_init(void) {
    s32 *heap = &gMovieReadBuffer;

    gMovieReadPos = 0;
    gMovieReadBytesLeft = 0;
    *heap = movie_heap_alloc(0x1000);
}

void biniosim_refresh_buffer(s32 fd) {
    if (gMovieReadBytesLeft == 0) {
        osInvalDCache((void *)gMovieReadBuffer, 0x1000);
        asset_read_raw(fd, gMovieReadBuffer, gMovieReadPos, 0x1000, 0,
                           "biniosim_refresh_buffer: read error.");
        gMovieReadBytesLeft = 0x1000;
        gMovieReadPos += 0x1000;
    }
}

s32 biniosim_open(s32 file_id) {
    gMovieBytesLeft = asset_get_decoded_size(file_id);
    biniosim_refresh_buffer(file_id);
    return file_id;
}

u32 biniosim_read(s32 fd, u8 **start, u32 n) {
    s32 end;

    if (gMovieReadBytesLeft == 0) {
        biniosim_refresh_buffer(fd);
    }
    end = gMovieReadBuffer + 0x1000;
    *start = (u8 *)(end - gMovieReadBytesLeft);
    gMovieReadBytesLeft -= n;
    if (gMovieBytesLeft < n) {
        n = gMovieBytesLeft;
    }
    gMovieBytesLeft -= n;
    return n;
}

/* closes the stream (movie_play passes base.Infile); a stub here */
s32 biniosim_close(s32 fd) {
    return 0;
}

void movie_fill_buffer64(u64 *dst, u32 size, u32 value) {
    u32 i;

    for (i = 0; i < size / 8; i++) {
        *dst++ = value;
    }
    osWritebackDCacheAll();
}

void movie_set_output_frame(u8 **frame) {
    gMovieDecodedPlanes[0] = frame[0];
    gMovieDecodedPlanes[1] = frame[1];
    gMovieDecodedPlanes[2] = frame[2];
}

void movie_open(s32 file_id) {
    movie_heap_reset();
    biniosim_init();
    ld = &base;
    gMovieFrameBuffers[0] = gFrameBuffer0;
    gMovieFrameBuffers[1] = gSecondFramebuffer;
    base.Infile = biniosim_open(file_id);
    movie_setup_frame_convert(gMovieTable[gMovieIndex].width, gMovieTable[gMovieIndex].height,
                         gMovieTable[gMovieIndex].screen_width, gMovieTable[gMovieIndex].screen_height, 1);
    movie_setup_frame_copy(gMovieTable[gMovieIndex].width, gMovieTable[gMovieIndex].height,
                         gMovieTable[gMovieIndex].screen_width, gMovieTable[gMovieIndex].screen_height, 1);
}

void biniosim_unused_stub(void) {

}

void Initialize_Buffer(void) {
    u8 *end;

    ld->Incnt = 0;
    ld->Bitcnt = 0;
    ld->Bfr = 0;
    end = ld->Rdbfr + 0x800;
    ld->Rdptr = end;
    ld->Rdmax = end;
    Flush_Buffer(0);
}

void Fill_Buffer(void) {
    s32 n = biniosim_read(ld->Infile, &ld->Rdbfr, 0x800);

    ld->Rdptr = ld->Rdbfr;
    if (System_Stream_Flag != 0) {
        ld->Rdmax -= 0x800;
    }
    if (n < 0x800) {
        if (n < 0) {
            n = 0;
        }
        while (n & 3) {
            ld->Rdbfr[n++] = 0;
        }
        while (n < 0x800) {
            ld->Rdbfr[n++] = 0;
            ld->Rdbfr[n++] = 0;
            ld->Rdbfr[n++] = 1;
            ld->Rdbfr[n++] = 0xB7;
        }
    }
}

s32 Get_Byte(void) {
    while (ld->Rdptr >= ld->Rdbfr + 0x800) {
        biniosim_read(ld->Infile, &ld->Rdbfr, 0x800);
        ld->Rdptr -= 0x800;
        ld->Rdmax -= 0x800;
    }
    return *ld->Rdptr++;
}

s32 Get_Word(void) {
    s32 hi = Get_Byte();

    return (hi << 8) | Get_Byte();
}

s32 Get_Long(void) {
    s32 hi = Get_Word();

    return (hi << 16) | Get_Word();
}

void Next_Packet(void) {
    u32 code;
    s32 l;

    for (;;) {
        code = Get_Long();
        switch (code) {
        case 0x1BA:
            ld->Rdptr += 8;
            break;
        case 0x1E0:
            ld->Rdmax = ld->Rdptr + Get_Word();
            do {
                code = Get_Byte();
            } while (code == 0xFF);
            if (code >= 0x40) {
                ld->Rdptr++;
                code = Get_Byte();
            }
            if (code >= 0x30) {
                ld->Rdptr += 9;
            } else if (code >= 0x20) {
                ld->Rdptr += 4;
            }
            return;
        case 0x1B9:
            l = 0;
            while (l < 2048) {
                ld->Rdbfr[l++] = 0;
                ld->Rdbfr[l++] = 0;
                ld->Rdbfr[l++] = 1;
                ld->Rdbfr[l++] = 0xB7;
            }
            ld->Rdptr = ld->Rdbfr;
            ld->Rdmax = ld->Rdbfr + 2048;
            return;
        default:
            if (code >= 0x1BB) {
                code = Get_Word();
                ld->Rdptr += code;
            }
            break;
        }
    }
}

u32 Show_Bits(s32 n) {
    return ld->Bfr >> (32 - n);
}

u32 Get_Bits1(void) {
    return Get_Bits(1);
}

void Flush_Buffer(s32 n) {
    s32 incnt;

    ld->Bfr <<= n;
    incnt = ld->Incnt -= n;
    if (incnt <= 24) {
        if (System_Stream_Flag && ld->Rdptr >= ld->Rdmax - 4) {
            do {
                if (ld->Rdptr >= ld->Rdmax) {
                    Next_Packet();
                }
                ld->Bfr |= Get_Byte() << (24 - incnt);
                incnt += 8;
            } while (incnt <= 24);
        } else if (ld->Rdptr < ld->Rdbfr + 2044) {
            do {
                ld->Bfr |= *ld->Rdptr++ << (24 - incnt);
                incnt += 8;
            } while (incnt <= 24);
        } else {
            do {
                if (ld->Rdptr >= ld->Rdbfr + 2048) {
                    Fill_Buffer();
                }
                ld->Bfr |= *ld->Rdptr++ << (24 - incnt);
                incnt += 8;
            } while (incnt <= 24);
        }
        ld->Incnt = incnt;
    }
}

void Flush_Buffer32(void) {
    s32 incnt;

    ld->Bfr = 0;
    incnt = ld->Incnt;
    incnt -= 32;
    if (System_Stream_Flag && ld->Rdptr >= ld->Rdmax - 4) {
        while (incnt <= 24) {
            if (ld->Rdptr >= ld->Rdmax) {
                Next_Packet();
            }
            ld->Bfr |= Get_Byte() << (24 - incnt);
            incnt += 8;
        }
    } else {
        while (incnt <= 24) {
            if (ld->Rdptr >= ld->Rdbfr + 2048) {
                Fill_Buffer();
            }
            ld->Bfr |= *ld->Rdptr++ << (24 - incnt);
            incnt += 8;
        }
    }
    ld->Incnt = incnt;
}

u32 Get_Bits(s32 n) {
    u32 v = Show_Bits(n);

    Flush_Buffer(n);
    return v;
}

/* MSSG getbits.c */
u32 Get_Bits32(void) {
    u32 l;

    l = Show_Bits(32);
    Flush_Buffer32();
    return l;
}
