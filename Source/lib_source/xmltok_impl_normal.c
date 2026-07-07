/*
 * Expat tokenizer callbacks for the normal (UTF-8 / single-byte) encoding path.
 * ANSI C90 translation unit for SAS/C and other hosts that cannot #include
 * xmltok_impl.c into xmltok.c.
 */

#include <expat_config.h>
#include "internal.h"
#include "xmltok.h"
#include "xmltok_local.h"
#include "xmltok_impl.h"
#include "ascii.h"

#define PREFIX(ident) normal_ ## ident

#ifndef XML_MIN_SIZE

#define MINBPC(enc) 1
#define SB_BYTE_TYPE(enc, p) \
  (((struct normal_encoding *)(enc))->type[(unsigned char)*(p)])
#define BYTE_TYPE(enc, p) SB_BYTE_TYPE(enc, p)
#define BYTE_TO_ASCII(enc, p) (*(p))
#define CHAR_MATCHES(enc, p, c) (*(p) == (c))
#define IS_NAME_CHAR(enc, p, n) \
 (AS_NORMAL_ENCODING(enc)->isName ## n(enc, p))
#define IS_NMSTRT_CHAR(enc, p, n) \
 (AS_NORMAL_ENCODING(enc)->isNmstrt ## n(enc, p))
#define IS_INVALID_CHAR(enc, p, n) \
 (AS_NORMAL_ENCODING(enc)->isInvalid ## n(enc, p))
#define IS_NAME_CHAR_MINBPC(enc, p) 0
#define IS_NMSTRT_CHAR_MINBPC(enc, p) 0

#define XMLTOK_IMPL_STATIC
#include "xmltok_impl.c"

#endif /* !XML_MIN_SIZE */
