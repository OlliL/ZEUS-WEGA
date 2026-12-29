/* the code generator table: table3.nzcc.c (codgen) or table3.szcc.c (scodgen, -DSEG) */
#define TABLE3
#include "mfile3"

static char sccsid[] __attribute__((unused)) = "@(#)table3.c\t1.2  8/28/84 - Zilog Inc";

#ifdef SEG
#include "table3.szcc.c"
#else
#include "table3.nzcc.c"
#endif
