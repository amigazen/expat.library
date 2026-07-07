/*
 * Internal tokenizer structures shared by xmltok.c and xmltok_impl_*.c.
 */

#ifndef XMLTOK_LOCAL_H
#define XMLTOK_LOCAL_H

#include "xmltok.h"

struct normal_encoding {
  ENCODING enc;
  unsigned char type[256];
#ifdef XML_MIN_SIZE
  int (EXPAT_MCALL *byteType)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isNameMin)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isNmstrtMin)(const ENCODING *, const char *);
  int (EXPAT_MCALL *byteToAscii)(const ENCODING *, const char *);
  int (EXPAT_MCALL *charMatches)(const ENCODING *, const char *, int);
#endif
  int (EXPAT_MCALL *isName2)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isName3)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isName4)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isNmstrt2)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isNmstrt3)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isNmstrt4)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isInvalid2)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isInvalid3)(const ENCODING *, const char *);
  int (EXPAT_MCALL *isInvalid4)(const ENCODING *, const char *);
};

#define AS_NORMAL_ENCODING(enc)   ((const struct normal_encoding *)(enc))

#ifdef XML_MIN_SIZE
#define STANDARD_VTABLE(E) \
 E ## byteType, \
 E ## isNameMin, \
 E ## isNmstrtMin, \
 E ## byteToAscii, \
 E ## charMatches,
#else
#define STANDARD_VTABLE(E)
#endif

#define NORMAL_VTABLE(E) \
 E ## isName2, \
 E ## isName3, \
 E ## isName4, \
 E ## isNmstrt2, \
 E ## isNmstrt3, \
 E ## isNmstrt4, \
 E ## isInvalid2, \
 E ## isInvalid3, \
 E ## isInvalid4

#endif /* XMLTOK_LOCAL_H */
