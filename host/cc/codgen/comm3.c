/*
 * comm3.c - errors, the tree pool, tree walks, small helpers, memory
 */
#include "mfile3"

extern NODE *lastfree;
static char sccsid[] __attribute__((unused)) = "@(#)comm3.c\t1.2  8/28/84 - Zilog Inc";
char ftitle[256] = { 0 };	/* 16 in the original: a longer name overwrote what stands behind it */
#include "../mip/common.2.5"
