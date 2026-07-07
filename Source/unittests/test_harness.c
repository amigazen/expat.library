/*
 * Minimal unit-test harness for ExpatTest.
 */

#include <exec/types.h>
#include "test_harness.h"

LONG test_total;
LONG test_passed;
LONG test_failed;
int suite_fail;

void
suite_begin(const char *title, const char *purpose)
{
  test_total++;
  suite_fail = 0;
  printf("TEST %ld: %s\n", test_total, title);
  printf("  Purpose: %s\n", purpose);
}

void
test_fail(const char *message)
{
  if (message && message[0] != '\0')
    printf("  FAIL: %s\n", message);
  suite_fail = 1;
}

void
check_true(const char *label, int condition)
{
  if (condition)
    printf("  PASS: %s\n", label);
  else {
    printf("  FAIL: %s\n", label);
    suite_fail = 1;
  }
}

void
check_long_eq(const char *label, LONG expect, LONG actual)
{
  if (expect == actual)
    printf("  PASS: %s expect=%ld actual=%ld\n", label, expect, actual);
  else {
    printf("  FAIL: %s expect=%ld actual=%ld\n", label, expect, actual);
    suite_fail = 1;
  }
}

void
suite_end(void)
{
  if (suite_fail) {
    test_failed++;
    printf("  RESULT: FAIL\n\n");
  }
  else {
    test_passed++;
    printf("  RESULT: PASS\n\n");
  }
}
