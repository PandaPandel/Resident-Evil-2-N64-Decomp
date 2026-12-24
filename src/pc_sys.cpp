#include "common.h"
#include "game.h"
#include "draw.h"
#include "main.h"
#include "monitor.h"
#include "pad.h"
#include "player.h"
#include "snd.h"

SP_WORK Init_work_tbl[] = {
    { 0, 0, 255, 88, 0x0, 0x1E, 0, 3, 0, 0x80, 0 },
    { 0, 0, 24, 24, 0x10, 0x20, 0, 2, 0, 0x40, 0 },
    { 0, 0, 8, 10, 0xE0, 0xA, 0, 4, 2, 0x80, 0 },
    { 12, 10, 252, 139, 0x0, 0x75, 0, 6, 0, 0x80, 0 },
    { 16, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 21, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 31, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 41, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 51, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 61, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 71, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 81, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 91, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 101, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 111, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 121, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 16, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 24, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 32, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 40, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 48, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 56, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 64, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 72, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 80, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 88, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 96, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 104, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 112, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 120, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 128, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 136, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 144, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 152, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 160, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 168, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 176, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 184, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 192, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 200, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 208, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 216, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 224, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 232, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 240, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
    { 248, 131, 8, 10, 0x0, 0x0, 0, 5, 2, 0x80, 0 },
};

COM_WORK *pCom_work;
TexImageHeader gPcScreenTim;

/* The task for a computer in the room: stops the game's task and runs Computer200 or Computer613, by Window_no,
   every frame until Computer_exit ends the task. What comes after the loop is for a Window_no with neither. */
void Windows(void) {
    Task_suspend(0);
    Fade_off(0);
    gStickAsDpadStack = (gStickAsDpadStack << 1) | 1;
    while (1) {
        switch (G.Window_no & 3) {
            case 0:
                Computer200();
                break;
            case 1:
                Computer613();
                break;
            default:
                goto done;
        }
        Task_sleep(1);
    }
done:
    gStickAsDpadStack <<= 1; /* sic: the other screens shift their bit back out (>>= 1) */
    Task_signal(0);
    Main.vsync_wait = 2;
    Task_exit();
}

s32 Keyboard(void);
s32 Get_moji_code(u8 Moji);
s32 pc_delay_loop(void);
void Console_put(u8 Moji);

/* One frame of the on-screen keyboard. nMoji counts the keys typed into In_buf, Moji_code is
   the key pressed this frame. Length = 0 asks a question (Flg picks which); otherwise Length is the
   length of a line of text (Flg = 0 shows it, else stars). Returns 1 when the answer is in.
   (Without the gotos, the answer's end after both switches: 111 instructions differ.) */
s32 Keyboard_Input(u32 Length, u32 Flg) {
    COM_WORK *pCom = pCom_work;
    u32 Mend = 0;
    u32 i;
    s32 c;

    if (Keyboard() != 0) {
        pCom->Key_input_flg = 1;
        if (pCom->Moji_code == 1) {
            pCom->nMoji = 0;
            goto enter;
        }
        if (Length == 0) {
            switch (Flg) {
                case 0:
                    pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
                    if (pCom->Moji_code == 0x1A) {
                        pCom->nMoji = 1;
                        Console_put('Y');
                    } else if (pCom->Moji_code == 0xF) {
                        pCom->nMoji = 1;
                        Console_put('N');
                    } else {
                        return 0;
                    }
                    break;
                case 1:
                    pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
                    if (pCom->Moji_code == 2) {
                        pCom->nMoji = 1;
                        Console_put('A');
                    } else if (pCom->Moji_code == 3) {
                        pCom->nMoji = 1;
                        Console_put('B');
                    } else if (pCom->Moji_code == 4) {
                        pCom->nMoji = 1;
                        Console_put('C');
                    } else if (pCom->Moji_code == 5) {
                        pCom->nMoji = 1;
                        Console_put('D');
                    } else {
                        return 0;
                    }
                    break;
                case 2:
                    pCom->nMoji = 1;
                    goto enter;
                default:
                    return 0;
            }
            goto enter;
        }
        switch (pCom->Moji_code) {
            case 0x1C:
            enter:
                Cprint(0, "]", &Mend);
                for (i = 0; i < pCom->nMoji; i++) {
                    pCom->In_buf[i] = Get_moji_code(pCom->In_buf[i]);
                }
                pCom->In_buf[i] = 0;
                pCom->nMoji = 0;
                return 1;
            case 0x1D:
                if (pCom->nMoji != 0) {
                    pCom->Cx--;
                    pCom->nMoji--;
                    Console_put(' ');
                }
                return 0;
            default:
                if (pCom->nMoji < Length) {
                    c = '*';
                    if (Flg == 0) {
                        c = (u8)Get_moji_code(pCom->Moji_code);
                    }
                    Console_put(c);
                    pCom->In_buf[pCom->nMoji] = pCom->Moji_code;
                    pCom->Cx++;
                    pCom->nMoji++;
                    break;
                }
                return 0;
        }
    }
    return 0;
}

/* Shows or hides the keyboard (Sp_work[0]) and its cursor (Sp_work[1]): the keyboard at the place Init_work_tbl
   gives it plus (48, 142), W by H; the cursor on the first key. */
void Keyboard_set(u32 Be_flg, u32 W, u32 H, u32 Col) {
    COM_WORK *pCom = pCom_work;
    SP_WORK *pSp = &pCom->Sp_work[0];

    pSp->Col = Col;
    pSp->Be_flg = Be_flg;
    pSp->Pos_x = Init_work_tbl[0].Pos_x + 48;
    pSp->Pos_y = Init_work_tbl[0].Pos_y + 142;
    pSp->W = W;
    pSp->H = H;
    pSp++;
    pSp->Be_flg = Be_flg;
    pCom->Kx = 1;
    pCom->Ky = 0;
    pCom->Key_input_flg = 0;
}

/* Moves the cursor (Kx, Ky) on the keys, places its sprite (Sp_work[1]) on it and returns the key pressed. */
s32 Keyboard(void) {
    COM_WORK *pCom = pCom_work;
    u32 Key_flg = 0;

    Pad_rep_set(PADD_UP | PADD_RIGHT | PADD_DOWN | PADD_LEFT, 0xA02);
    if (G.System_flg & SYS_KEY_REPEAT) {
        if (G.Padd1 & PADD_UP) {
            pCom->Ky--;
            Key_flg = 1;
            if (pCom->Kx == 9 && pCom->Ky == 1) {
                pCom->Ky = 0;
            }
            if (pCom->Ky < 0) {
                pCom->Ky = 2;
            }
        }
        if (G.Padd1 & PADD_DOWN) {
            Key_flg = 1;
            if (++pCom->Ky >= 3) {
                pCom->Ky = 0;
            }
        }
        if (G.Padd1 & PADD_LEFT) {
            Key_flg = 1;
            if (--pCom->Kx < 0) {
                pCom->Kx = 9;
            }
        }
        if (G.Padd1 & PADD_RIGHT) {
            Key_flg = 1;
            if (++pCom->Kx >= 10) {
                pCom->Kx = 0;
            }
        }
        if (Key_flg != 0) {
            Snd_se_stad(0x02100000, NULL);
        }
    }
    pCom->Kcursor_disp += pCom->Kcursor_add;
    if (pCom->Kcursor_disp == 0x60 || pCom->Kcursor_disp == 0x40) {
        pCom->Kcursor_add *= -1;
    }
    pCom->Sp_work[1].Col = pCom->Kcursor_disp;
    pCom->Sp_work[1].W = 0x18;
    pCom->Sp_work[1].Pos_x = pCom->Kx * 24 + 0x34;
    pCom->Sp_work[1].Pos_y = pCom->Ky * 24 + 0x9A;
    pCom->Sp_work[1].U = pCom->Kx * 24 + 4;
    pCom->Sp_work[1].V = pCom->Ky * 24 + 0x2A - pCom->Key_input_flg;
    pCom->Sp_work[1].H = 0x17 - pCom->Key_input_flg;
    if (pCom->Kx == 9 && pCom->Ky > 0) {
        pCom->Sp_work[1].Pos_y = 0xB2;
        pCom->Sp_work[1].V = 0x42 - pCom->Key_input_flg;
        pCom->Sp_work[1].H = 0x2F - pCom->Key_input_flg;
    }
    pCom->Key_input_flg = 0;
    if (G.Key_trg & KEY_OK) {
        Snd_se_stad(0x02090000, NULL);
        pCom->Moji_code = pCom->Kx + pCom->Ky * 10;
        if (pCom->Moji_code == 9) {
            pCom->Moji_code = 0x1E;
        }
        if (pCom->Moji_code < 9) {
            pCom->Moji_code++;
        }
        if (pCom->Moji_code == 0x13) {
            pCom->Moji_code = 0x1D;
        }
        if (pCom->Moji_code >= 0x14) {
            pCom->Moji_code--;
        }
        pCom->Cursor_disp = 0x10;
    } else {
        pCom->Moji_code = 0;
    }
    if (G.Key_trg & KEY_CANCEL) {
        pCom->Moji_code = 1;
    }
    return pCom->Moji_code;
}

/* Opens or closes a window frame, with its sound: Up_key_rtn 1 and 2 open and close the keyboard's, 3 and 4
   the console's, going on as 5 to 8. Returns 1 while it moves; then 0, with Up_key_rtn back at 0. */
s32 Wframe_in_out(void) {
    switch (G.Up_key_rtn) {
        case 1:
            Snd_se_stad(0x02060000, NULL);
        case 5:
            G.Up_wnd_rtn = 0;
            G.Up_key_rtn = 5;
            if (Wframe_move(0x30, 0x8E, 0xF7, 0x57)) {
                return 1;
            }
            Keyboard_set(1, 0xF7, 0x57, 0x80);
            break;
        case 2:
            Snd_se_stad(0x02070000, NULL);
        case 6:
            Keyboard_set(0, 0, 0, 0x80);
            G.Up_wnd_rtn = 1;
            G.Up_key_rtn = 6;
            if (Wframe_move(0x30, 0x8E, 0xF7, 0x57)) {
                return 1;
            }
            break;
        case 3:
            Snd_se_stad(0x02060000, NULL);
        case 7:
            G.Up_wnd_rtn = 0;
            G.Up_key_rtn = 7;
            if (Wframe_move(0x10, 0x15, 0xF0, 0x78)) {
                return 1;
            }
            break;
        case 4:
            Snd_se_stad(0x02070000, NULL);
        case 8:
            G.Up_wnd_rtn = 1;
            G.Up_key_rtn = 8;
            if (Wframe_move(0x10, 0x15, 0xF0, 0x78)) {
                return 1;
            }
            break;
    }
    G.Up_key_rtn = 0;
    return 0;
}

/* the box (X, Y)-(X2, Y2) as four lines in this frame's packets. The last loop drew them on the PlayStation. */
void Wframe_set(u32 X, u32 Y, u32 X2, u32 Y2) {
    COM_WORK *pCom = pCom_work;
    LINE_F2 *pLine = pCom->Line_work[G.Cbuf_id];
    s32 i;
    s32 code = -0x100;

    for (i = 3; i >= 0; i--) {
        pLine[i].col.w = code;
    }
    pLine[0].x0 = X;
    pLine[0].x1 = X2;
    pLine[1].x0 = X;
    pLine[1].x1 = X2;
    pLine[2].x0 = X;
    pLine[2].x1 = X;
    pLine[3].x0 = X2;
    pLine[3].x1 = X2;
    pLine[0].y0 = Y;
    pLine[0].y1 = Y;
    pLine[1].y0 = Y2;
    pLine[1].y1 = Y2;
    pLine[2].y0 = Y;
    pLine[2].y1 = Y2;
    pLine[3].y0 = Y;
    pLine[3].y1 = Y2;
    for (i = 3; i >= 0; i--) {
    }
}

/* Grows (Up_wnd_rtn 0) or shrinks (1) the box at (X, Y) by a twelfth of W, H per frame: 1 while it moves, 0
   once done. Any other Up_wnd_rtn returns no value. */
s32 Wframe_move(u32 X, u32 Y, u32 W, u32 H) {
    COM_WORK *pCom = pCom_work;

    switch (G.Up_wnd_rtn) {
        case 0:
            if (pCom->Key_timer < 13) {
                Wframe_set(X, Y, X + pCom->Key_timer * (W / 12), Y + pCom->Key_timer * (H / 12));
                pCom->Key_timer++;
                return 1;
            }
            pCom->Key_timer = 0;
            G.Up_wnd_rtn = 0;
            return 0;
        case 1:
            if (pCom->Key_timer >= 13) {
                pCom->Key_timer = 0;
                G.Up_wnd_rtn = 0;
                return 0;
            }
            Wframe_set(X, Y, X + W - (pCom->Key_timer * W) / 12, Y + H - (pCom->Key_timer * H) / 12);
            pCom->Key_timer++;
            return 1;
    }
}

/* The character of a key of the on-screen keyboard; key 2 is 'A'. */
s32 Get_moji_code(u8 Moji) {
    return Moji + 0x3F;
}

void Console_roll_up(void);

/* Prints pMess one character per Speed frames: ']' is a new line, "[nnn" a pause of nnn frames, "^nn"
   moves the column back, "|n" sets the attribute. Sets *Mend when the string has ended. */
s32 Cprint(u32 Speed, u8 *pMess, u32 *Mend) {
    COM_WORK *pCom = pCom_work;
    u8 Ret_flg;
    u8 *pBuf;

    if (*Mend != 0) {
        return 0;
    }
    if (pCom->pMess_start != pMess) {
        pCom->pMess_start = pMess;
        pCom->pMess = pMess;
        pCom->Wait = 1;
    }
    if (--pCom->Wait != 0) {
        return 0;
    }
    pCom->Wait = Speed;
    Ret_flg = 0;
    while (*pCom->pMess != 0) {
        switch (*pCom->pMess) {
            case ']':
                pCom->Cx = 0;
                pCom->Cy++;
                break;
            case '[':
                Ret_flg = 1;
                pCom->Wait = (*++pCom->pMess - '0') * 100;
                pCom->Wait += (*++pCom->pMess - '0') * 10;
                pCom->Wait += *++pCom->pMess - '0';
                pCom->pMess++;
                return 0;
            case '^':
                pCom->Cx -= (*++pCom->pMess - '0') * 10 + (*++pCom->pMess - '0');
                break;
            case '|':
                pCom->Ccol = *++pCom->pMess - '0';
                break;
            default:
                Ret_flg = 1;
                pBuf = &pCom->Con_buf[pCom->Cy][pCom->Cx];
                *pBuf = *pCom->pMess;
                pBuf = &pCom->Con_col_buf[pCom->Cy][pCom->Cx];
                *pBuf = pCom->Ccol;
                pCom->Cursor_disp = 0x10;
                pCom->Cx++;
                break;
        }
        if (pCom->Cx >= 30) {
            pCom->Cx = 0;
            pCom->Cy++;
        }
        if (pCom->Cy >= 12) {
            pCom->Cy--;
            Console_roll_up();
        }
        Snd_se_stad(0x02100000, NULL);
        pCom->pMess++;
        if (Speed != 0 && Ret_flg != 0) {
            return 0;
        }
    }
    pCom->pMess_start = NULL;
    *Mend = 1;
    return 1;
}

void Console_put(u8 Moji) {
    COM_WORK *pCom = pCom_work;

    pCom->Con_buf[pCom->Cy][pCom->Cx] = Moji;
}

void Console_roll_up(void) {
    COM_WORK *pCom = pCom_work;
    u32 i;

    for (i = 0; i < 11; i++) {
        Memcpy(pCom->Con_buf[i], pCom->Con_buf[i + 1], 30);
        Memcpy(pCom->Con_col_buf[i], pCom->Con_col_buf[i + 1], 30);
    }
    for (i = 0; i < 30; i++) {
        pCom->Con_buf[11][i] = ' ';
        pCom->Con_col_buf[11][i] = 0;
    }
}

void Console_clr(void) {
    u32 i;
    COM_WORK *pCom = pCom_work;
    u8 *pCon = pCom->Con_buf[0];
    u8 *pCol = pCom->Con_col_buf[0];

    for (i = 0; i < 12 * 30; i++) {
        *pCon++ = ' ';
        *pCol++ = 0;
    }
    pCom->Ccol = 0;
    pCom->Cy = 0;
    pCom->Cx = 0;
}

/* Fills one glyph per cell from the text and attribute grids, then places the text cursor (Sp_work[2]).
   (pSp in the loop's test instead of pNext: 2 instructions differ.) */
void Console_trans(u32 Be_flg) {
    COM_WORK *pCom;
    u8 *pCon;
    u8 *pCol;
    SP_WORK *pSp;
    SP_WORK *pNext;
    u16 Uv;
    u32 c;

    prim_reset_state_cache();
    pCom = pCom_work;
    pCon = pCom->Con_buf[0];
    pCol = pCom->Con_col_buf[0];
    pNext = pSp = &pCom->Sp_work[4];
    do {
        pNext++;
        Uv = *pCon++ - 0x20;
        c = Uv;
        Uv = (c >> 5) * 0xA00 | (c & 0x1F) * 8;
        *(s32 *)&pSp->W = 0x8000A;
        *(s32 *)&pSp->U = byteswap32(Uv) + (*pCol++ << 5);
        pSp->Be_flg = Be_flg;
        pSp++;
    } while (pNext < &pCom->Sp_work[4 + 12 * 30]);
    pCom->Sp_work[2].Pos_x = pCom->Cx * 8 + 0x10;
    pCom->Sp_work[2].Pos_y = pCom->Cy * 10 + 0x15;
    pCom->Cursor_disp = (pCom->Cursor_disp + 1) & 0x1F;
    pCom->Sp_work[2].Clut = pCom->Ccol;
    pCom->Sp_work[2].Be_flg = Be_flg != 0 ? pCom->Cursor_disp & 0x10 : 0;
    pCom->Sp_work[3].Be_flg = Be_flg;
}

/* Writes one sprite for each of the first nPacket entries of Sp_work whose Be_flg is set and draws it; the text
   cursor's (Sp_work[2]) is only kept, and drawn last when its Be_flg is set. */
void Sprite_Trans(u32 nPacket) {
    COM_WORK *pCom;
    SPRT *pP;
    SP_WORK *pSp;
    SP_WORK *pSp_end;
    SPRT saved;

    prim_reset_state_cache();
    pCom = pCom_work;
    pP = pCom->Packet[G.Cbuf_id];
    pSp = pCom->Sp_work;
    pSp_end = pSp + nPacket;
    do {
        if (pSp->Be_flg != 0) {
            pP->col.w = (pSp->Semi << 24) + 0x64000000 + pSp->Col + (pSp->Col << 8) + (pSp->Col << 16);
            *(s32 *)&pP->x = *(s32 *)&pSp->Pos_x;
            *(s32 *)&pP->w = *(s32 *)&pSp->W;
            *(s32 *)&pP->u = *(s32 *)&pSp->U;
            if (pSp->Semi != 0) {
                pP->col.c.code = PRIM_BLEND_SEMITRANS;
            } else {
                pP->col.c.code = 0;
            }
            pP->tex = &gPcScreenTim;
            if (pSp == &pCom->Sp_work[2]) {
                saved = *pP;
            } else {
                G.task1_gdl = prim_draw_sprt(G.task1_gdl, pP, 0, 0);
            }
            pP++;
        }
        pSp++;
    } while (pSp < pSp_end);
    if (pCom->Sp_work[2].Be_flg != 0) {
        G.task1_gdl = prim_draw_sprt(G.task1_gdl, &saved, 0, 0);
    }
    pc_delay_loop();
}
void Set_sp_work(SP_WORK *pSp, SP_WORK *pSw) {
    *(s32 *)&pSp->Pos_x = *(s32 *)&pSw->Pos_x;
    *(s32 *)&pSp->W = *(s32 *)&pSw->W;
    *(s32 *)&pSp->U = *(s32 *)&pSw->U + pSw->Clut;
    *(s32 *)&pSp->Pri = (pSw->Pri << 24) + (pSw->Semi << 16) + (pSw->Col << 8) + pSw->Be_flg;
}

/* A loop of 8 turns that does nothing. It is an s32 that
   returns nothing (as a void function here: 1 instruction differs). */
s32 pc_delay_loop(void) {
    s32 i;

    for (i = 8; i != 0; i--) {
    }
}
