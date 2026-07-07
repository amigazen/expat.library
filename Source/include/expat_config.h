/*
**  Amiga configuration header for Expat build.
**
**  This file provides the small set of configuration defines expected by the
**  upstream Expat sources when compiling on platforms without a generated
**  "expat_config.h" from autoconf/cmake.
*/

#ifndef EXPAT_CONFIG_H
#define EXPAT_CONFIG_H

/* 68k Amiga is big-endian. */
#ifndef BYTEORDER
#define BYTEORDER 4321
#endif

/*
** SAS/C provides memmove() in <string.h> (and the NDK headers declare it).
** Defining HAVE_MEMMOVE prevents Expat's portability layer from erroring out.
*/
#ifndef HAVE_MEMMOVE
#define HAVE_MEMMOVE 1
#endif

#endif /* EXPAT_CONFIG_H */
