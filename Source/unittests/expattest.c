/*
 * ExpatTest - standalone unit harness for expat.library on Amiga.
 *
 * Ported from Source/unittests/runtests.c (libcheck) without external deps.
 * Modelled on regexp.library Source/unittests/regtest.c.
 */

#include <exec/types.h>
#include <dos/dos.h>
#include <stdio.h>
#include <string.h>

#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/expat.h>

#include <expat/expat.h>

#include "chardata.h"
#include "test_harness.h"

struct Library *ExpatBase;

static void
xml_failure(XML_Parser parser, const char *file, int line)
{
  char buffer[1024];

  sprintf(buffer,
          "%s (line %ld, column %ld) at %s:%d",
          XML_ErrorString(XML_GetErrorCode(parser)),
          (long)XML_GetCurrentLineNumber(parser),
          (long)XML_GetCurrentColumnNumber(parser),
          file, line);
  test_fail(buffer);
}

#define XML_FAIL(p) xml_failure((p), __FILE__, __LINE__)

static const XML_Char ns_space_sep[] = { ' ', '\0' };

static XML_Parser
parser_create(int use_ns)
{
  XML_Parser parser;

  if (use_ns)
    parser = XML_ParserCreate_MM(NULL, NULL, ns_space_sep);
  else
    parser = XML_ParserCreate(NULL);
  if (!parser)
    test_fail("XML_ParserCreate failed");
  return parser;
}

static void
parser_destroy(XML_Parser parser)
{
  if (parser)
    XML_ParserFree(parser);
}

static void __saveds
accumulate_characters(void *userData, const XML_Char *s, int len)
{
  CharData_AppendXMLChars((CharData *)userData, s, len);
}

static void
run_character_check(XML_Parser parser, char *text, char *expected)
{
  CharData storage;

  CharData_Init(&storage);
  XML_SetUserData(parser, &storage);
  XML_SetCharacterDataHandler(parser, accumulate_characters);
  if (!XML_Parse(parser, text, (int)strlen(text), 1))
    XML_FAIL(parser);
  CharData_CheckXMLChars(&storage, expected);
}

static void __saveds
end_element_event_handler(void *userData, const XML_Char *name)
{
  CharData *storage = (CharData *)userData;

  CharData_AppendString(storage, "/");
  CharData_AppendXMLChars(storage, name, -1);
}

static void
test_nul_byte(void)
{
  XML_Parser parser;
  char text[] = "<doc>\0</doc>";

  parser = parser_create(0);
  if (!parser)
    return;
  if (XML_Parse(parser, text, (int)sizeof(text) - 1, 1))
    test_fail("expected error on embedded NUL");
  else
    check_long_eq("error code", XML_ERROR_INVALID_TOKEN,
                  (LONG)XML_GetErrorCode(parser));
  parser_destroy(parser);
}

static void
test_u0000_charref(void)
{
  XML_Parser parser;
  char *text = "<doc>&#0;</doc>";

  parser = parser_create(0);
  if (!parser)
    return;
  if (XML_Parse(parser, text, (int)strlen(text), 1))
    test_fail("expected error on &#0; char ref");
  else
    check_long_eq("error code", XML_ERROR_BAD_CHAR_REF,
                  (LONG)XML_GetErrorCode(parser));
  parser_destroy(parser);
}

static void
test_bom_utf8(void)
{
  XML_Parser parser;
  char *text = "\357\273\277<e/>";

  parser = parser_create(0);
  if (!parser)
    return;
  check_true("parse UTF-8 BOM document",
             XML_Parse(parser, text, (int)strlen(text), 1) != 0);
  parser_destroy(parser);
}

static void
test_bom_utf16_be(void)
{
  XML_Parser parser;
  char text[] = "\376\377\0<\0e\0/\0>";

  parser = parser_create(0);
  if (!parser)
    return;
  check_true("parse UTF-16 BE BOM document",
             XML_Parse(parser, text, (int)sizeof(text) - 1, 1) != 0);
  parser_destroy(parser);
}

static void
test_bom_utf16_le(void)
{
  XML_Parser parser;
  char text[] = "\377\376<\0e\0/\0>\0";

  parser = parser_create(0);
  if (!parser)
    return;
  check_true("parse UTF-16 LE BOM document",
             XML_Parse(parser, text, (int)sizeof(text) - 1, 1) != 0);
  parser_destroy(parser);
}

static void
test_danish_latin1(void)
{
  XML_Parser parser;
  char *text =
      "<?xml version='1.0' encoding='iso-8859-1'?>\n"
      "<e>J\xf8rgen \xe6\xf8\xe5\xc6\xd8\xc5</e>";

  parser = parser_create(0);
  if (!parser)
    return;
  run_character_check(parser, text,
      "J\xC3\xB8rgen \xC3\xA6\xC3\xB8\xC3\xA5\xC3\x86\xC3\x98\xC3\x85");
  parser_destroy(parser);
}

static void
test_french_utf8(void)
{
  XML_Parser parser;
  char *text =
      "<?xml version='1.0' encoding='utf-8'?>\n"
      "<doc>\xC3\xA9</doc>";

  parser = parser_create(0);
  if (!parser)
    return;
  run_character_check(parser, text, "\xC3\xA9");
  parser_destroy(parser);
}

static void
test_illegal_utf8(void)
{
  XML_Parser parser;
  char text[100];
  int i;

  parser = parser_create(0);
  if (!parser)
    return;
  for (i = 128; i <= 255; ++i) {
    sprintf(text, "<e>%ccd</e>", i);
    if (XML_Parse(parser, text, (int)strlen(text), 1)) {
      sprintf(text, "byte 0x%02x should be invalid in UTF-8", i);
      test_fail(text);
      break;
    }
    else if (XML_GetErrorCode(parser) != XML_ERROR_INVALID_TOKEN) {
      test_fail("expected XML_ERROR_INVALID_TOKEN");
      break;
    }
    XML_ParserReset(parser, NULL);
  }
  parser_destroy(parser);
}

static void
test_line_count(void)
{
  XML_Parser parser;
  char *text =
      "<e>\n"
      "  <e/>\n"
      "</e>";

  parser = parser_create(0);
  if (!parser)
    return;
  if (!XML_Parse(parser, text, (int)strlen(text), 1))
    XML_FAIL(parser);
  else
    check_long_eq("line number", 3L,
                  (LONG)XML_GetCurrentLineNumber(parser));
  parser_destroy(parser);
}

static void
test_end_element_events(void)
{
  XML_Parser parser;
  char *text = "<a><b><c/></b><d><f/></d></a>";
  char *expected = "/c/b/f/d/a";
  CharData storage;

  parser = parser_create(0);
  if (!parser)
    return;
  CharData_Init(&storage);
  XML_SetUserData(parser, &storage);
  XML_SetEndElementHandler(parser, end_element_event_handler);
  if (!XML_Parse(parser, text, (int)strlen(text), 1))
    XML_FAIL(parser);
  else
    CharData_CheckString(&storage, expected);
  parser_destroy(parser);
}

static void
test_xmldecl_misplaced(void)
{
  XML_Parser parser;
  char *text =
      "\n"
      "<?xml version='1.0'?>\n"
      "<a>&eee;</a>";

  parser = parser_create(0);
  if (!parser)
    return;
  if (XML_Parse(parser, text, (int)strlen(text), 1))
    test_fail("expected XML_ERROR_MISPLACED_XML_PI");
  else
    check_long_eq("error code", XML_ERROR_MISPLACED_XML_PI,
                  (LONG)XML_GetErrorCode(parser));
  parser_destroy(parser);
}

#define NS_EXPANDED_ELEM "http://expat.sf.net/ e"

static char *
ns_simple_text(void)
{
  return "<foo:e xmlns:foo='http://expat.sf.net/'></foo:e>";
}

static char *
ns_triplet_text(void)
{
  return "<foo:e xmlns:foo='http://expat.sf.net/' bar:a='12'\n"
         "       xmlns:bar='http://expat.sf.net/'></foo:e>";
}

static void
ns_parse_ok(XML_Parser parser, char *text, const char *step)
{
  printf("  step: %s\n", step);
  check_true(step, XML_Parse(parser, text, (int)strlen(text), 1) != 0);
}

static void
test_ns_parser_create(void)
{
  XML_Parser parser;

  printf("  step: XML_ParserCreate_MM\n");
  parser = parser_create(1);
  if (!parser)
    return;
  printf("  step: XML_ParserFree\n");
  parser_destroy(parser);
}

static void
test_ns_parse_plain(void)
{
  XML_Parser parser;
  char *text;

  parser = parser_create(1);
  if (!parser)
    return;
  text = ns_simple_text();
  ns_parse_ok(parser, text, "XML_Parse simple namespaced document");
  parser_destroy(parser);
}

static void
test_ns_triplet_flag_no_handlers(void)
{
  XML_Parser parser;
  char *text;

  parser = parser_create(1);
  if (!parser)
    return;
  printf("  step: XML_SetReturnNSTriplet\n");
  XML_SetReturnNSTriplet(parser, 1);
  text = ns_triplet_text();
  ns_parse_ok(parser, text, "XML_Parse triplet document without handlers");
  parser_destroy(parser);
}

static void __saveds
ns_start_record(void *userData, const XML_Char *name, const XML_Char **atts)
{
  CharData *storage = (CharData *)userData;

  (void)atts;
  if (!storage)
    return;
  CharData_AppendString(storage, "start:");
  if (name)
    CharData_AppendXMLChars(storage, name, -1);
}

static void __saveds
ns_end_record(void *userData, const XML_Char *name)
{
  CharData *storage = (CharData *)userData;

  if (!storage || !name)
    return;
  CharData_AppendString(storage, "|end:");
  CharData_AppendXMLChars(storage, name, -1);
}

static void
test_ns_handlers_no_triplet(void)
{
  XML_Parser parser;
  char *text;
  CharData storage;

  parser = parser_create(1);
  if (!parser)
    return;
  CharData_Init(&storage);
  printf("  step: XML_SetUserData\n");
  XML_SetUserData(parser, &storage);
  printf("  step: XML_SetStartElementHandler\n");
  XML_SetStartElementHandler(parser, ns_start_record);
  printf("  step: XML_SetEndElementHandler\n");
  XML_SetEndElementHandler(parser, ns_end_record);
  text = ns_triplet_text();
  ns_parse_ok(parser, text, "XML_Parse with element handlers (no triplets)");
  CharData_CheckString(&storage,
      "start:" NS_EXPANDED_ELEM "|end:" NS_EXPANDED_ELEM);
  parser_destroy(parser);
}

static void __saveds
triplet_start_checker(void *userData, const XML_Char *name,
                      const XML_Char **atts)
{
  CharData *storage = (CharData *)userData;

  if (!storage)
    return;
  CharData_AppendString(storage, "start:");
  if (name)
    CharData_AppendXMLChars(storage, name, -1);
  if (atts && atts[0]) {
    CharData_AppendString(storage, "|attr:");
    CharData_AppendXMLChars(storage, atts[0], -1);
  }
}

static void __saveds
triplet_end_checker(void *userData, const XML_Char *name)
{
  CharData *storage = (CharData *)userData;

  if (!storage || !name)
    return;
  CharData_AppendString(storage, "|end:");
  CharData_AppendXMLChars(storage, name, -1);
}

static void
test_ns_triplet_handlers(void)
{
  XML_Parser parser;
  char *text;
  CharData storage;

  parser = parser_create(1);
  if (!parser)
    return;
  CharData_Init(&storage);
  printf("  step: XML_SetReturnNSTriplet\n");
  XML_SetReturnNSTriplet(parser, 1);
  printf("  step: XML_SetUserData\n");
  XML_SetUserData(parser, &storage);
  printf("  step: XML_SetStartElementHandler\n");
  XML_SetStartElementHandler(parser, triplet_start_checker);
  printf("  step: XML_SetEndElementHandler\n");
  XML_SetEndElementHandler(parser, triplet_end_checker);
  text = ns_triplet_text();
  ns_parse_ok(parser, text, "XML_Parse with triplet handlers");
  CharData_CheckString(&storage,
      "start:http://expat.sf.net/ e foo"
      "|attr:http://expat.sf.net/ a bar"
      "|end:http://expat.sf.net/ e foo");
  parser_destroy(parser);
}

static void
test_expat_version(void)
{
  const XML_LChar *version;

  version = XML_ExpatVersion();
  check_true("XML_ExpatVersion() non-NULL", version != NULL);
  if (version)
    printf("  INFO: Expat version string \"%s\"\n", version);
}

static void
run_suite(void (*fn)(void), const char *title, const char *purpose)
{
  suite_begin(title, purpose);
  fn();
  suite_end();
}

int
main(void)
{
  printf("ExpatTest - expat.library unit harness\n");
  printf("Public API via proto/expat.h (runtime OpenLibrary)\n\n");

  ExpatBase = OpenLibrary("expat.library", 0L);
  if (!ExpatBase) {
    printf("FAIL: Cannot open expat.library\n");
    return 20;
  }

  run_suite(test_expat_version, "Expat version",
            "XML_ExpatVersion() returns a version string");
  run_suite(test_nul_byte, "NUL byte in document",
            "Embedded NUL in element content is invalid");
  run_suite(test_u0000_charref, "NUL char reference",
            "&#0; must be rejected");
  run_suite(test_bom_utf8, "UTF-8 BOM",
            "Document with UTF-8 byte-order mark parses");
  run_suite(test_bom_utf16_be, "UTF-16 BE BOM",
            "UTF-16 big-endian BOM document parses");
  run_suite(test_bom_utf16_le, "UTF-16 LE BOM",
            "UTF-16 little-endian BOM document parses");
  run_suite(test_danish_latin1, "ISO-8859-1 characters",
            "Latin-1 input is converted to UTF-8 in handlers");
  run_suite(test_french_utf8, "UTF-8 characters",
            "UTF-8 document character data");
  run_suite(test_illegal_utf8, "Illegal UTF-8 bytes",
            "Bytes 0x80-0xFF before ASCII must not parse as UTF-8");
  run_suite(test_line_count, "Line numbers",
            "XML_GetCurrentLineNumber after multiline document");
  run_suite(test_end_element_events, "End element events",
            "End-element handler call order");
  run_suite(test_xmldecl_misplaced, "Misplaced XML declaration",
            "XML decl after content start is rejected");
  run_suite(test_ns_parser_create, "NS parser create",
            "XML_ParserCreate_MM then XML_ParserFree");
  run_suite(test_ns_parse_plain, "NS parse plain",
            "Parse simple namespaced document, no handlers");
  run_suite(test_ns_triplet_flag_no_handlers, "NS triplet flag only",
            "XML_SetReturnNSTriplet then parse without handlers");
  run_suite(test_ns_handlers_no_triplet, "NS element handlers",
            "Start/end handlers on namespaced document, no triplets");
  run_suite(test_ns_triplet_handlers, "NS triplet handlers",
            "XML_SetReturnNSTriplet with start/end element handlers");

  CloseLibrary(ExpatBase);

  printf("Summary: %ld suites, %ld passed, %ld failed\n",
         test_total, test_passed, test_failed);

  return (test_failed > 0) ? 10 : 0;
}
