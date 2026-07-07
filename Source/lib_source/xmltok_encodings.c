/*
 * Encoding tables and vtables initialized at runtime for SAS/C compatibility.
 */

#include <expat_config.h>
#include <string.h>

#include "internal.h"
#include "xmltok.h"
#include "xmltok_local.h"
#include "xmltok_impl.h"
#include "xmltok_impl_decl.h"
#include "xmltok_tables.h"
#include "xmltok_encodings.h"

XMLTOK_DECLARE_VTABLE(normal_);
XMLTOK_DECLARE_VTABLE(little2_);
XMLTOK_DECLARE_VTABLE(big2_);

/* Forward declarations for converters and utf8 naming helpers in xmltok.c */
void FASTCALL utf8_toUtf8(const ENCODING *, const char **, const char *, char **, const char *);
void FASTCALL utf8_toUtf16(const ENCODING *, const char **, const char *, unsigned short **, const unsigned short *);
void FASTCALL latin1_toUtf8(const ENCODING *, const char **, const char *, char **, const char *);
void FASTCALL latin1_toUtf16(const ENCODING *, const char **, const char *, unsigned short **, const unsigned short *);
void FASTCALL ascii_toUtf8(const ENCODING *, const char **, const char *, char **, const char *);
void FASTCALL little2_toUtf8(const ENCODING *, const char **, const char *, char **, const char *);
void FASTCALL little2_toUtf16(const ENCODING *, const char **, const char *, unsigned short **, const unsigned short *);
void FASTCALL big2_toUtf8(const ENCODING *, const char **, const char *, char **, const char *);
void FASTCALL big2_toUtf16(const ENCODING *, const char **, const char *, unsigned short **, const unsigned short *);
int FASTCALL utf8_isName2(const ENCODING *, const char *);
int FASTCALL utf8_isName3(const ENCODING *, const char *);
int FASTCALL utf8_isNmstrt2(const ENCODING *, const char *);
int FASTCALL utf8_isNmstrt3(const ENCODING *, const char *);
int FASTCALL utf8_isInvalid2(const ENCODING *, const char *);
int FASTCALL utf8_isInvalid3(const ENCODING *, const char *);
int FASTCALL utf8_isInvalid4(const ENCODING *, const char *);
int FASTCALL utf8_isName4(const ENCODING *, const char *);
int FASTCALL utf8_isNmstrt4(const ENCODING *, const char *);

struct normal_encoding utf8_encoding;
struct normal_encoding internal_utf8_encoding;
struct normal_encoding latin1_encoding;
struct normal_encoding ascii_encoding;
struct normal_encoding little2_encoding;
struct normal_encoding big2_encoding;

#ifdef XML_NS
struct normal_encoding utf8_encoding_ns;
struct normal_encoding internal_utf8_encoding_ns;
struct normal_encoding latin1_encoding_ns;
struct normal_encoding ascii_encoding_ns;
struct normal_encoding little2_encoding_ns;
struct normal_encoding big2_encoding_ns;
#endif

#if BYTEORDER != 4321
struct normal_encoding internal_little2_encoding;
#ifdef XML_NS
struct normal_encoding internal_little2_encoding_ns;
#endif
#endif

#if BYTEORDER != 1234
struct normal_encoding internal_big2_encoding;
#ifdef XML_NS
struct normal_encoding internal_big2_encoding_ns;
#endif
#endif

static int expat_encodings_ready;

static void expat_fill_normal_vtable(ENCODING *enc)
{
  enc->scanners[XML_PROLOG_STATE] = normal_prologTok;
  enc->scanners[XML_CONTENT_STATE] = normal_contentTok;
  enc->scanners[XML_CDATA_SECTION_STATE] = normal_cdataSectionTok;
#ifdef XML_DTD
  enc->scanners[XML_IGNORE_SECTION_STATE] = normal_ignoreSectionTok;
#endif
  enc->literalScanners[XML_ATTRIBUTE_VALUE_LITERAL] = normal_attributeValueTok;
  enc->literalScanners[XML_ENTITY_VALUE_LITERAL] = normal_entityValueTok;
  enc->sameName = normal_sameName;
  enc->nameMatchesAscii = normal_nameMatchesAscii;
  enc->nameLength = normal_nameLength;
  enc->skipS = normal_skipS;
  enc->getAtts = normal_getAtts;
  enc->charRefNumber = normal_charRefNumber;
  enc->predefinedEntityName = normal_predefinedEntityName;
  enc->updatePosition = normal_updatePosition;
  enc->isPublicId = normal_isPublicId;
}

static void expat_fill_little2_vtable(ENCODING *enc)
{
  enc->scanners[XML_PROLOG_STATE] = little2_prologTok;
  enc->scanners[XML_CONTENT_STATE] = little2_contentTok;
  enc->scanners[XML_CDATA_SECTION_STATE] = little2_cdataSectionTok;
#ifdef XML_DTD
  enc->scanners[XML_IGNORE_SECTION_STATE] = little2_ignoreSectionTok;
#endif
  enc->literalScanners[XML_ATTRIBUTE_VALUE_LITERAL] = little2_attributeValueTok;
  enc->literalScanners[XML_ENTITY_VALUE_LITERAL] = little2_entityValueTok;
  enc->sameName = little2_sameName;
  enc->nameMatchesAscii = little2_nameMatchesAscii;
  enc->nameLength = little2_nameLength;
  enc->skipS = little2_skipS;
  enc->getAtts = little2_getAtts;
  enc->charRefNumber = little2_charRefNumber;
  enc->predefinedEntityName = little2_predefinedEntityName;
  enc->updatePosition = little2_updatePosition;
  enc->isPublicId = little2_isPublicId;
  enc->utf8Convert = little2_toUtf8;
  enc->utf16Convert = little2_toUtf16;
}

static void expat_fill_big2_vtable(ENCODING *enc)
{
  enc->scanners[XML_PROLOG_STATE] = big2_prologTok;
  enc->scanners[XML_CONTENT_STATE] = big2_contentTok;
  enc->scanners[XML_CDATA_SECTION_STATE] = big2_cdataSectionTok;
#ifdef XML_DTD
  enc->scanners[XML_IGNORE_SECTION_STATE] = big2_ignoreSectionTok;
#endif
  enc->literalScanners[XML_ATTRIBUTE_VALUE_LITERAL] = big2_attributeValueTok;
  enc->literalScanners[XML_ENTITY_VALUE_LITERAL] = big2_entityValueTok;
  enc->sameName = big2_sameName;
  enc->nameMatchesAscii = big2_nameMatchesAscii;
  enc->nameLength = big2_nameLength;
  enc->skipS = big2_skipS;
  enc->getAtts = big2_getAtts;
  enc->charRefNumber = big2_charRefNumber;
  enc->predefinedEntityName = big2_predefinedEntityName;
  enc->updatePosition = big2_updatePosition;
  enc->isPublicId = big2_isPublicId;
  enc->utf8Convert = big2_toUtf8;
  enc->utf16Convert = big2_toUtf16;
}

static void expat_fill_utf8_naming(struct normal_encoding *ne)
{
  ne->isName2 = utf8_isName2;
  ne->isName3 = utf8_isName3;
  ne->isName4 = utf8_isName4;
  ne->isNmstrt2 = utf8_isNmstrt2;
  ne->isNmstrt3 = utf8_isNmstrt3;
  ne->isNmstrt4 = utf8_isNmstrt4;
  ne->isInvalid2 = utf8_isInvalid2;
  ne->isInvalid3 = utf8_isInvalid3;
  ne->isInvalid4 = utf8_isInvalid4;
}

static void expat_init_utf8_encoding(struct normal_encoding *ne,
                                     const unsigned char *type_tab)
{
  ENCODING *enc;

  memcpy(ne->type, type_tab, (size_t)256);
  enc = &ne->enc;
  memset(enc, 0, sizeof(*enc));
  expat_fill_normal_vtable(enc);
  enc->utf8Convert = utf8_toUtf8;
  enc->utf16Convert = utf8_toUtf16;
  enc->minBytesPerChar = 1;
  enc->isUtf8 = 1;
  enc->isUtf16 = 0;
  expat_fill_utf8_naming(ne);
}

static void expat_init_latin1_encoding(struct normal_encoding *ne,
                                       const unsigned char *type_tab)
{
  ENCODING *enc;

  memcpy(ne->type, type_tab, (size_t)256);
  enc = &ne->enc;
  memset(enc, 0, sizeof(*enc));
  expat_fill_normal_vtable(enc);
  enc->utf8Convert = latin1_toUtf8;
  enc->utf16Convert = latin1_toUtf16;
  enc->minBytesPerChar = 1;
  enc->isUtf8 = 0;
  enc->isUtf16 = 0;
}

static void expat_init_ascii_encoding(struct normal_encoding *ne,
                                      const unsigned char *type_tab)
{
  ENCODING *enc;

  memcpy(ne->type, type_tab, (size_t)256);
  enc = &ne->enc;
  memset(enc, 0, sizeof(*enc));
  expat_fill_normal_vtable(enc);
  enc->utf8Convert = ascii_toUtf8;
  enc->utf16Convert = latin1_toUtf16;
  enc->minBytesPerChar = 1;
  enc->isUtf8 = 1;
  enc->isUtf16 = 0;
}

static void expat_init_utf16_encoding(struct normal_encoding *ne,
                                      const unsigned char *type_tab,
                                      int use_little2,
                                      int is_utf16)
{
  ENCODING *enc;

  memcpy(ne->type, type_tab, (size_t)256);
  enc = &ne->enc;
  memset(enc, 0, sizeof(*enc));
  if (use_little2)
    expat_fill_little2_vtable(enc);
  else
    expat_fill_big2_vtable(enc);
  enc->minBytesPerChar = 2;
  enc->isUtf8 = 0;
  enc->isUtf16 = (char)is_utf16;
}

void expat_xmltok_init_encodings(void)
{
  if (expat_encodings_ready)
    return;
  expat_encodings_ready = 1;

  expat_init_utf8_encoding(&utf8_encoding, expat_utf8_ns_type);
  expat_init_utf8_encoding(&internal_utf8_encoding, expat_internal_utf8_ns_type);

#ifdef XML_NS
  expat_init_utf8_encoding(&utf8_encoding_ns, expat_utf8_type);
  expat_init_utf8_encoding(&internal_utf8_encoding_ns, expat_internal_utf8_type);
#endif

  expat_init_latin1_encoding(&latin1_encoding, expat_latin1_ns_type);
#ifdef XML_NS
  expat_init_latin1_encoding(&latin1_encoding_ns, expat_latin1_type);
#endif

  expat_init_ascii_encoding(&ascii_encoding, expat_ascii_ns_type);
#ifdef XML_NS
  expat_init_ascii_encoding(&ascii_encoding_ns, expat_ascii_type);
#endif

#if BYTEORDER == 1234
  expat_init_utf16_encoding(&little2_encoding, expat_latin1_ns_type, 1, 1);
#else
  expat_init_utf16_encoding(&little2_encoding, expat_latin1_ns_type, 1, 0);
#endif
#ifdef XML_NS
#if BYTEORDER == 1234
  expat_init_utf16_encoding(&little2_encoding_ns, expat_latin1_type, 1, 1);
#else
  expat_init_utf16_encoding(&little2_encoding_ns, expat_latin1_type, 1, 0);
#endif
#endif

#if BYTEORDER == 4321
  expat_init_utf16_encoding(&big2_encoding, expat_latin1_ns_type, 0, 1);
#else
  expat_init_utf16_encoding(&big2_encoding, expat_latin1_ns_type, 0, 0);
#endif
#ifdef XML_NS
#if BYTEORDER == 4321
  expat_init_utf16_encoding(&big2_encoding_ns, expat_latin1_type, 0, 1);
#else
  expat_init_utf16_encoding(&big2_encoding_ns, expat_latin1_type, 0, 0);
#endif
#endif

#if BYTEORDER != 4321
  expat_init_utf16_encoding(&internal_little2_encoding,
                            expat_internal_latin1_ns_type, 1, 1);
#ifdef XML_NS
  expat_init_utf16_encoding(&internal_little2_encoding_ns,
                            expat_internal_latin1_type, 1, 1);
#endif
#endif

#if BYTEORDER != 1234
  expat_init_utf16_encoding(&internal_big2_encoding,
                            expat_internal_latin1_ns_type, 0, 1);
#ifdef XML_NS
  expat_init_utf16_encoding(&internal_big2_encoding_ns,
                            expat_internal_latin1_type, 0, 1);
#endif
#endif
}
