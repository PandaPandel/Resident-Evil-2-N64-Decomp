#ifndef ULTRA_NAMES_H
#define ULTRA_NAMES_H

/* libultra 2.0D: the names and defines its files expect. Included first by every kmc file
   (toolchains.txt); BUILD_VERSION, _FINALROM and __MIPSEB__ come from the kmc toolchain's -D. */
#define BUILD_VERSION_STRING "2.0D"
#define _MIPS_SZLONG 32
#define F3DEX_GBI 1
#define _MIPSEB 1

/* functions */
#define __osMapTLBRdb osMapTLBRdb
#define osPiRawStartDma __osPiRawStartDma


#endif
