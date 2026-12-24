#include "common.h"
#include "main.h"

/* The list a C++ link makes of the functions that construct its global objects: one, for G (main.cpp). No code in the
   game reads it. */
void (*gGlobalConstructors[])(void) = { _GLOBAL_I_main };
