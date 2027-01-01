/*
 * comm3.c - errors, the tree pool, tree walks, small helpers, memory
 */
#include "mfile3"

extern NODE *lastfree;
static char sccsid[] __attribute__((unused)) = "@(#)comm3.c\t1.2  8/28/84 - Zilog Inc";
char ftitle[256] = { 0 };
#include "../mip/common"

int
argsize(NODE *p)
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
callreg(NODE *p)
{
	if (p && (p->in.type == DOUBLE || p->in.type == FLOAT))
		return F0;
	return R2;
}

void branch(int n)
{ /* the jump to label n */
	printf( "\tjpr\tL%d\n", n );
	}

int revrel[] = { EQ, NE, GE, GT, LE, LT, UGE, UGT, ULE, ULT };
/*
 * The allocator of the original: a bump allocator on the break (sbrk), the symbol tables are reserved one behind the other and
 * allocinit() sets the break back. Here one arena replaces the break (malloc of the host uses the break itself); the blocks are
 * rounded to 8 bytes, a multiple of the size of the structures, so that tables stay contiguous.
 */
static char arena[4 << 20] __attribute__((aligned(16)));
static char *endbrk = arena + sizeof arena, *curbrk = arena;

char *
getmem(int n)
{
	register char *p;

	n = (n + 7) & ~7;
	if (curbrk + n >= endbrk)
		cerror("Code generator: out of space\n");
	p = curbrk;
	curbrk += n;
	return p;
}

/* does p point into the arena (a symbol) and not at a number that a node holds in its sname word, a label for instance? */
int
inarena(const void *p)
{
	return (const char *)p >= arena && (const char *)p < arena + sizeof arena;
}

void
allocinit(char *base)
{
	curbrk = base;
}
