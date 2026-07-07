/*
 * Runtime-built encoding objects for SAS/C (no #included table initializers).
 */

#ifndef XMLTOK_ENCODINGS_H
#define XMLTOK_ENCODINGS_H

#include "xmltok_local.h"

extern struct normal_encoding utf8_encoding;
extern struct normal_encoding internal_utf8_encoding;
extern struct normal_encoding latin1_encoding;
extern struct normal_encoding ascii_encoding;
extern struct normal_encoding little2_encoding;
extern struct normal_encoding big2_encoding;

#ifdef XML_NS
extern struct normal_encoding utf8_encoding_ns;
extern struct normal_encoding internal_utf8_encoding_ns;
extern struct normal_encoding latin1_encoding_ns;
extern struct normal_encoding ascii_encoding_ns;
extern struct normal_encoding little2_encoding_ns;
extern struct normal_encoding big2_encoding_ns;
#endif

#if BYTEORDER != 4321
extern struct normal_encoding internal_little2_encoding;
#ifdef XML_NS
extern struct normal_encoding internal_little2_encoding_ns;
#endif
#endif

#if BYTEORDER != 1234
extern struct normal_encoding internal_big2_encoding;
#ifdef XML_NS
extern struct normal_encoding internal_big2_encoding_ns;
#endif
#endif

void expat_xmltok_init_encodings(void);

#endif /* XMLTOK_ENCODINGS_H */
