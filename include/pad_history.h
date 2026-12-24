#ifndef PAD_HISTORY_H
#define PAD_HISTORY_H

#include "common.h"

/* The controllers' last readings, held by five classes. The game shows what each holds and does, not what it was
   called: these names are ours. */

/* A reading's buttons. */
extern "C++" { /* canon.py wraps a C++ file in extern "C"; a class is outside it */

class PadButtons {
public:
    /* 0x0 */ u16 bits;

    PadButtons() { clear(); }
    PadButtons(u16 b) { bits = b; }
    void clear();
};

/* One reading of a controller. */
class PadSample {
public:
    /* 0x0 */ u8 stick_x;
    /* 0x1 */ u8 stick_y;
    /* 0x2 */ PadButtons buttons;
};

/* A controller's last readings, a ring: the oldest at tail, the next one written at head. */
class PadHistory {
public:
    /* 0x0 */ u32 capacity;
    /* 0x4 */ PadSample *samples;
    /* 0x8 */ u32 tail;
    /* 0xC */ u32 head;

    PadHistory(u32 n) {
        capacity = n;
        samples = new PadSample[n];
        reset();
    }
    void reset();

    /* Adds a reading; a full ring drops its oldest. */
    void push(PadSample e) {
        u32 next = (head + 1) % capacity;

        if (next == tail) {
            tail = (next + 1) % capacity;
        }
        samples[head] = e;
        head = next;
    }

    /* How many readings the ring holds. */
    u32 count() {
        u32 h = head;
        u32 t = tail;

        if (h == t) {
            return 0;
        }
        if (t < h) {
            return h - t;
        }
        return capacity - (t - h);
    }

    /* The reading n before the last one, or NULL when the ring holds fewer. */
    PadSample *peek(u32 n) {
        u32 h;
        u32 k;
        u32 i;

        if (count() < n) {
            return NULL;
        }
        h = head;
        k = n + 1;
        if (h < k) {
            i = capacity - (k - h);
        } else {
            i = h - k;
        }
        return &samples[i];
    }

    /* mask's buttons that were pressed in the reading n before the last one. */
    s32 held(u32 n, s32 mask) {
        PadSample *s = peek(n);
        u16 b;

        if (s != NULL) {
            b = s->buttons.bits & mask;
            return b;
        }
        return 0;
    }

    /* For how many readings, the last one first, a button of mask has been held. */
    s32 count_held(s32 mask) {
        u32 n = 0;

        while (held(n, mask)) {
            n++;
        }
        return n;
    }

    /* The stick in the reading n before the last one. */
    s8 stick_x(u32 n) {
        PadSample *s = peek(n);

        if (s != NULL) {
            return s->stick_x;
        }
        return 0;
    }
    s8 stick_y(u32 n) {
        PadSample *s = peek(n);

        if (s != NULL) {
            return s->stick_y;
        }
        return 0;
    }
};

/* A controller. */
class Pad {
public:
    /* 0x0 */ PadHistory *history;

    Pad();

    /* A button of mask went down with the last reading. */
    bool pressed(s32 mask) {
        s32 p = !history->held(1, mask) && history->held(0, mask);

        return p;
    }
};

/* The four controllers: the object has no data of its own. */
class Pads {
public:
    Pads();
    void push_all(); /* adds each controller's reading to its ring */
    Pad *get(u32 pad_no); /* NULL when that controller is not there */
};

extern Pad *gPadHistories[];
extern Pads *gPadHistoryHandle;

} /* extern "C++" */

#endif
