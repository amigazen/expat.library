/*
 * Minimal unit-test harness for ExpatTest (Amiga / SAS/C).
 * Modelled on regexp.library RegTest.
 */

#ifndef EXPAT_TEST_HARNESS_H
#define EXPAT_TEST_HARNESS_H

#include <exec/types.h>
#include <stdio.h>

extern LONG test_total;
extern LONG test_passed;
extern LONG test_failed;
extern int suite_fail;

void suite_begin(const char *title, const char *purpose);
void suite_end(void);
void test_fail(const char *message);
void check_true(const char *label, int condition);
void check_long_eq(const char *label, LONG expect, LONG actual);

#endif /* EXPAT_TEST_HARNESS_H */
