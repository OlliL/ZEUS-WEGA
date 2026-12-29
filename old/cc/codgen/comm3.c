/*
 * comm3.c - errors, the tree pool, tree walks, small helpers, memory
 */
#include "mfile3"

extern char *sbrk();
extern NODE node[], *lastfree;	/* mfile3 (cparse: common) */
#ifdef OLD_VX
static char sccsid[] = "@(#)comm3.c\t1.2  8/28/84 - Zilog Inc";
#else
static char sccsid[] = "@[$]comm3.c\t2.1  11/15/82 12:48:27 Copr. 1981 87wega3.2.";
char unused6[16] = { 0 };
#endif
char ftitle[16] = { 0 };
#include "../mip/common.2.5"
