/* printf.c: the arguments of the registers and those of the stack put into one row */
#include "tio.h"
#ifndef SEG
#define NR 5
printf(fmt, a1, a2, a3, a4, a5, args) char *fmt; int a1, a2, a3, a4, a5, args; {
#else
#define NR 4
printf(fmt, a1, a2, a3, a4, args) char *fmt; int a1, a2, a3, a4, args; {
#endif
	int row[NR + 6]; register int i;
	row[0] = a1; row[1] = a2; row[2] = a3; row[3] = a4;
#ifndef SEG
	row[4] = a5;
#endif
	for (i = 0; i < 6; i++) row[NR + i] = (&args)[i];
	_doprnt(fmt, row, tiob);
	return tiob[0].flag & TERR;
}
