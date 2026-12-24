#include "common.h"
#include "boot_api.h"
#include "main.h"
#include "pad_history.h"
#include "sched.h"

Pad *gPadHistories[4];

Pads *gPadHistoryHandle;

extern "C++" {

Pad::Pad() {
    history = new PadHistory(300);
}

Pads::Pads() {
    s32 i;

    for (i = 0; i < 4; i++) {
        gPadHistories[i] = new Pad;
    }
}

void Pads::push_all() {
    s32 i;

    for (i = 0; i < 4; i++) {
        Pad *pad = gPadHistories[i];
        PadSample e;

        e.stick_x = gContPads[i].stick_x;
        e.stick_y = gContPads[i].stick_y;
        e.buttons = gContPads[i].button;
        pad->history->push(e);
    }
}

Pad *Pads::get(u32 pad_no) {
    if (pad_no >= 5) {
        return NULL;
    }
    if ((gContBitPattern >> pad_no) & 1) {
        return gPadHistories[pad_no];
    }
    return NULL;
}

void PadHistory::reset() {
    tail = 0;
    head = 0;
}

void PadButtons::clear() {
    bits = 0;
}

} /* extern "C++" */
