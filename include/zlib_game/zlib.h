/* zlib.h as the game's zlib has it: lib/zlib's (1.0.4) with ZLIB_VERSION "1.0", the string the
   game passes to inflateInit_ (0x80011860). The game's zlib is the "1.0" between 1.0-pre (whose
   zlib.h says "1.0") and 1.0.1, which madler/zlib's history does not hold. */
#ifndef ZLIB_GAME_H
#define ZLIB_GAME_H
#include "../../lib/zlib/zlib.h"
#undef ZLIB_VERSION
#define ZLIB_VERSION "1.0"
/* a variable in this zlib (zutil.c), not the function 1.0.4 makes it */
#undef zlib_version
extern const char *zlib_version;
#endif
