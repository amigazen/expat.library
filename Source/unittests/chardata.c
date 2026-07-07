/*
 * chardata.c - helper routines for ExpatTest (no libcheck dependency).
 */

#include <stdio.h>
#include <string.h>

#include "chardata.h"
#include "test_harness.h"

static int
xmlstrlen(const XML_Char *s)
{
  int len = 0;

  if (s == NULL)
    return 0;
  while (s[len] != 0)
    ++len;
  return len;
}

void
CharData_Init(CharData *storage)
{
  if (storage == NULL)
    return;
  storage->count = -1;
}

void
CharData_AppendString(CharData *storage, const char *s)
{
  int maxchars;
  int len;

  if (storage == NULL || s == NULL)
    return;
  maxchars = (int)(sizeof(storage->data) / sizeof(storage->data[0]));
  len = (int)strlen(s);
  if (storage->count < 0)
    storage->count = 0;
  if ((len + storage->count) > maxchars)
    len = maxchars - storage->count;
  if (len + storage->count < (int)sizeof(storage->data)) {
    memcpy(storage->data + storage->count, s, (size_t)len);
    storage->count += len;
  }
}

void
CharData_AppendXMLChars(CharData *storage, const XML_Char *s, int len)
{
  int maxchars;

  if (storage == NULL || s == NULL)
    return;
  maxchars = (int)(sizeof(storage->data) / sizeof(storage->data[0]));
  if (storage->count < 0)
    storage->count = 0;
  if (len < 0)
    len = xmlstrlen(s);
  if ((len + storage->count) > maxchars)
    len = maxchars - storage->count;
  if (len + storage->count < (int)sizeof(storage->data)) {
    memcpy(storage->data + storage->count, s,
           (size_t)len * sizeof(storage->data[0]));
    storage->count += len;
  }
}

int
CharData_CheckString(CharData *storage, const char *expected)
{
  char buffer[1280];
  int len;
  int count;

  if (storage == NULL || expected == NULL)
    return 0;
  count = (storage->count < 0) ? 0 : storage->count;
  len = (int)strlen(expected);
  if (len != count) {
    if (sizeof(XML_Char) == 1)
      sprintf(buffer,
              "wrong number of data characters: got %d, expected %d:\n%s",
              count, len, storage->data);
    else
      sprintf(buffer,
              "wrong number of data characters: got %d, expected %d",
              count, len);
    test_fail(buffer);
    return 0;
  }
  if (memcmp(expected, storage->data, (size_t)len) != 0) {
    if (count < (int)sizeof(storage->data))
      storage->data[count] = (XML_Char)'\0';
    sprintf(buffer,
            "data mismatch:\n  expected: \"%s\"\n  actual:   \"%s\"",
            expected, (const char *)storage->data);
    test_fail(buffer);
    return 0;
  }
  return 1;
}

int
CharData_CheckXMLChars(CharData *storage, const XML_Char *expected)
{
  char buffer[1024];
  int len;
  int count;

  if (storage == NULL || expected == NULL)
    return 0;
  count = (storage->count < 0) ? 0 : storage->count;
  len = xmlstrlen(expected);
  if (len != count) {
    sprintf(buffer, "wrong number of data characters: got %d, expected %d",
            count, len);
    test_fail(buffer);
    return 0;
  }
  if (memcmp(expected, storage->data,
             (size_t)len * sizeof(storage->data[0])) != 0) {
    if (count < (int)sizeof(storage->data))
      storage->data[count] = (XML_Char)'\0';
    sprintf(buffer,
            "data mismatch:\n  expected: \"%s\"\n  actual:   \"%s\"",
            (const char *)expected, (const char *)storage->data);
    test_fail(buffer);
    return 0;
  }
  return 1;
}
