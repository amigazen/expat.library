/*
 * Prototypes for tokenizer callbacks defined in xmltok_impl_*.c.
 * Required for C90 translation units that take function addresses in static
 * initializers (SAS/C will not accept implicit int for function pointers).
 */

#ifndef XMLTOK_IMPL_DECL_H
#define XMLTOK_IMPL_DECL_H

#include "xmltok.h"

#ifdef XML_DTD
#define XMLTOK_DECLARE_VTABLE(P) \
  int FASTCALL P ## prologTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## contentTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## cdataSectionTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## ignoreSectionTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## attributeValueTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## entityValueTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## sameName(const ENCODING *, const char *, const char *); \
  int FASTCALL P ## nameMatchesAscii(const ENCODING *, const char *, const char *, const char *); \
  int FASTCALL P ## nameLength(const ENCODING *, const char *); \
  const char * FASTCALL P ## skipS(const ENCODING *, const char *); \
  int FASTCALL P ## getAtts(const ENCODING *, const char *, int, ATTRIBUTE *); \
  int FASTCALL P ## charRefNumber(const ENCODING *, const char *); \
  int FASTCALL P ## predefinedEntityName(const ENCODING *, const char *, const char *); \
  void FASTCALL P ## updatePosition(const ENCODING *, const char *, const char *, POSITION *); \
  int FASTCALL P ## isPublicId(const ENCODING *, const char *, const char *, const char **)
#else
#define XMLTOK_DECLARE_VTABLE(P) \
  int FASTCALL P ## prologTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## contentTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## cdataSectionTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## attributeValueTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## entityValueTok(const ENCODING *, const char *, const char *, const char **); \
  int FASTCALL P ## sameName(const ENCODING *, const char *, const char *); \
  int FASTCALL P ## nameMatchesAscii(const ENCODING *, const char *, const char *, const char *); \
  int FASTCALL P ## nameLength(const ENCODING *, const char *); \
  const char * FASTCALL P ## skipS(const ENCODING *, const char *); \
  int FASTCALL P ## getAtts(const ENCODING *, const char *, int, ATTRIBUTE *); \
  int FASTCALL P ## charRefNumber(const ENCODING *, const char *); \
  int FASTCALL P ## predefinedEntityName(const ENCODING *, const char *, const char *); \
  void FASTCALL P ## updatePosition(const ENCODING *, const char *, const char *, POSITION *); \
  int FASTCALL P ## isPublicId(const ENCODING *, const char *, const char *, const char **)
#endif

#endif /* XMLTOK_IMPL_DECL_H */
