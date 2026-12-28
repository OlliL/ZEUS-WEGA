/*
 * comm3.c - errors, the tree pool, tree walks, small helpers, memory
 */
#include "mfile3"

extern char *sbrk();
extern NODE node[], *lastfree;	/* mfile3 (cparse: common) */
static char sccsid[] = "@(#)comm3.c\t1.2  8/28/84 - Zilog Inc";
char ftitle[256] = { 0 };
#include "../mip/common"

int
argsize(p)
	register NODE *p;
{
	int t;

	if (p->in.op == STARG)
		return (unsigned)p->stn.stsize >> 1;
	if (p->in.op == NAME && (p->in.type == STRTY || p->in.type == UNIONTY))
		return p->in.sname->ssize / SZINT;
	t = p->in.type == FLOAT ? szty(DOUBLE) : szty(p->in.type);
	return t;
}

/* the register of the value of a call: f0 for a float, r2 (rr2) otherwise */
int
callreg(p)
	register NODE *p;
{
	if (p && (p->in.type == DOUBLE || p->in.type == FLOAT))
		return F0;
	return R2;
}

branch( n ) register n; { /* the jump to label n */
	printf( "\tjpr\tL%d\n", n );
	}

int revrel[] = { EQ, NE, GE, GT, LE, LT, UGE, UGT, ULE, ULT };
static char *memtop, *memcur;	/* the hunk of getmem */
static int memfirst = 1;

char *
getmem( n ) register n; { /* n bytes of memory, from a hunk of at least 2000 bytes */
	register char *p;
	int incr;

	if( memfirst ){
		memfirst = 0;
		memcur = memtop = (char *) sbrk( 0 );
		}
	n += 1;
	n &= ~1;
	if( memcur + n >= memtop ){
		if( n > 2000 ) incr = n;
		else incr = 2000;
		if( sbrk( incr ) == -1 ) cerror( "out of space\n" );
		memtop += incr;
		}
	p = memcur;
	memcur += n;
	return( p );
	}

void
allocinit(base)
	char *base;
{
	brk(base);
	memcur = memtop = base;
	memtop--;
}
