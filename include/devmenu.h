#ifndef DEVMENU_H
#define DEVMENU_H

/* The developer menu's header, in C++: the class cDevMenuUI and a list template, cFixedList_, with its three uses
   (a list of submenu functions, of variable pointers and of character pointers). Six of the game's source files
   include it. No menu is left in the game: only the messages of these inlines are, which the compiler writes where
   an inline is defined. Four of the six are certain (gfx.cpp, room_pr2.cpp, game.cpp, st_sub04.cpp). The other two
   stand between files with no constants of their own, so game_thread.cpp could be monitor.cpp, pad_history.cpp or
   oba.c, and dma.cpp could be joint.cpp, topmem.cpp or status.cpp. */
#include "boot_api.h"

// FAKE: only the strings survive, so what the functions do around them is a guess
static inline void dev_menu_add_failed(int list) {
    if (list == 0) {
        osSyncPrintf("cFixedList_ tSubMenuFxn add failed.\n");
    } else if (list == 1) {
        osSyncPrintf("cFixedList_ tVptr add failed.\n");
    } else {
        osSyncPrintf("cFixedList_ tCptr add failed.\n");
    }
}

static inline const char *dev_menu_state_name(int state) {
    return state == 0 ? "cDevMenuUI_State_Working" : "cDevMenuUI_State_Selecting";
}

#endif
