/*
 * comm2.c - gopt: errors, the tree pool, tree walks (../mip/common); a type in words, the memory of the tables
 */
static char sccsid[] = "@[$]comm2.c\t1.1  07/07/82 15:54:49 Copr. 1981 Zilog Inc.";
#include "mfile2.h"

extern NODE *lastfree;
extern char *mkseg(), *ssgbrk(), *sgbrk();
#include "../mip/common"

tprint( t, fp )  TWORD t; FILE *fp; { /* output a nice description of the type of t */

	static char * tnames[] = {
		"undef", "farg", "char", "short", "int", "long", "float", "double", "strty", "unionty", "enumty", "moety",
		"uchar", "ushort", "unsigned", "ulong", "?", "?"
		};

	for(;; t = DECREF(t) ){

		if( ISPTR(t) ) fprintf( fp, "PTR " );
		else if( ISFTN(t) ) fprintf( fp, "FTN " );
		else if( ISARY(t) ) fprintf( fp, "ARY " );
		else {
			if( t > 17 ) t = 17;
			fprintf( fp, tnames[t] );
			return;
			}
		}
	}

/* the areas of the tables: each has a segment of its own (area 1 may move to another one) */
#define NAREA	11
#define STEP	2000
#define SEGMASK	0x7f000000L
static char *arlim[NAREA] = { 0 };	/* end of the memory of the area */
static char *arptr[NAREA] = { 0 };	/* the next free byte */

/* 1: the area a has room for n bytes (even) behind arptr[a]; its memory grows by at least STEP bytes; 0: the system gives no more */
static int
tabroom(n, a)
	unsigned n;
	int a;
{
	unsigned m;
	char *p;

	if (arptr[a] == 0) {
		p = mkseg(0, STEP);
		if ((long)p == -1L)
			return 0;
		arptr[a] = p;
		arlim[a] = p + STEP;
	}
	/* the offsets as longs: a sum over 0xffff is no room */
	if (((long)arptr[a] & 0xffffL) + n < ((long)arlim[a] & 0xffffL))
		return 1;
	m = n > STEP ? n : STEP;
	if ((long)ssgbrk((int)((long)arptr[a] >> 24) & 0x7f, m) == -1L) {
		if (a != 1)
			return 0;
		p = mkseg(0, m);
		if ((long)p == -1L)
			return 0;
		arptr[a] = arlim[a] = p;
	}
	arlim[a] += m;
	return 1;
}

/* n bytes of the area a, cleared (names taballoc, tabfree, tabavail guessed) */
char *
taballoc(n, a)
	unsigned n;
	int a;
{
	register char *p;
	int *q;

	n = (n + 1) & ~1;
	if (!tabroom(n, a))
		cerror("C Optimizer: out of space\n");
	p = arptr[a];
	arptr[a] += n;
	if (arptr[a] > arhigh[a])
		arhigh[a] = arptr[a];
	for (q = (int *)p; q < (int *)arptr[a]; q++)
		*q = 0;
	return p;
}

/* give the memory of the area a back down to p (0: to the start of its segment) */
void
tabfree(a, p)
	int a;
	char *p;
{
	int s1, s2;

	s1 = ((long)arptr[a] >> 24) & 0x7f;
	s2 = ((long)p >> 24) & 0x7f;
	if (p == 0)
		p = (char *)((long)arptr[a] & SEGMASK);
	else if (s1 != s2) {
		if (a != 1)
			cerror("deallocation error in table area %d\n", a);
		else {
			if (qflag)
				printf("// sgbrk(%X)\n", (long)arptr[a] & SEGMASK);
			sgbrk((long)arptr[a] & SEGMASK);
			if (qflag)
				printf("// sgbrk(%X)\n", p);
			sgbrk(p);
			arlim[a] = p;
		}
	}
	arptr[a] = p;
}

/* is there room for n bytes in the area a */
int
tabavail(n, a)
	unsigned n;
	int a;
{
	return tabroom((n + 1) & ~1, a);
}
