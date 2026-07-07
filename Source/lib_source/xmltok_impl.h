/*
Copyright (c) 1998, 1999 Thai Open Source Software Center Ltd
See the file COPYING for copying permission.
*/

#ifndef XMLTOK_IMPL_H
#define XMLTOK_IMPL_H

/*
 * Byte-type constants for asciitab.h / utf8tab.h / latin1tab.h.
 * Use #defines (not enum) so SAS/C accepts them in static initializers.
 */
#define BT_NONXML     0
#define BT_MALFORM    1
#define BT_LT         2
#define BT_AMP        3
#define BT_RSQB       4
#define BT_LEAD2      5
#define BT_LEAD3      6
#define BT_LEAD4      7
#define BT_TRAIL      8
#define BT_CR         9
#define BT_LF        10
#define BT_GT        11
#define BT_QUOT      12
#define BT_APOS      13
#define BT_EQUALS    14
#define BT_QUEST     15
#define BT_EXCL      16
#define BT_SOL       17
#define BT_SEMI      18
#define BT_NUM       19
#define BT_LSQB      20
#define BT_S         21
#define BT_NMSTRT    22
#define BT_COLON     23
#define BT_HEX       24
#define BT_DIGIT     25
#define BT_NAME      26
#define BT_MINUS     27
#define BT_OTHER     28
#define BT_NONASCII  29
#define BT_PERCNT    30
#define BT_LPAR      31
#define BT_RPAR      32
#define BT_AST       33
#define BT_PLUS      34
#define BT_COMMA     35
#define BT_VERBAR    36

/*
 * When a 128-byte asciitab/iasciitab fragment is followed by latin1tab.h or
 * utf8tab.h in the same initializer, define XMLTOK_TABLE_CONTINUE before the
 * first include so the last entry gets a trailing comma (SAS/C cannot join
 * tables with a bare comma line or a leading comma in the second header).
 */
#ifdef XMLTOK_TABLE_CONTINUE
#define XMLTOK_TABLE_TAIL ,
#else
#define XMLTOK_TABLE_TAIL
#endif

#include <stddef.h>

int FASTCALL checkCharRefNumber(int result);

#endif /* XMLTOK_IMPL_H */
