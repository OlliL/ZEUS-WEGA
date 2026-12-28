/*
 * comm3.c - errors, the tree pool, tree walks, small helpers, memory
 */
#include "mfile3"

extern char *sbrk();
extern NODE node[], *lastfree;	/* mfile3 (cparse: common) */
static char sccsid[] = "@(#)comm3.c\t1.2  8/28/84 - Zilog Inc";
char ftitle[256] = { 0 };
#include "../mip/common.2.5"
