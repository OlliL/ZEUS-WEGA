static char sccsid[] = "@[$]/as/as/ssymtab.c\t1.4  07/31/84 11:51:45 Copr. 1981 Zilog Inc.";

/*
 * ssymtab - the symbol tables of the user symbols
 *
 * They live in three segments that grow by ssgbrk: the symbol table (segment 7, the
 * entries of struct sym, addressed by their offset), the information table (8, the
 * values) and the name table (9).  The first 0x36 bytes of each segment are not
 * used, and an index is the offset in the segment less 0x36, so that 0 means
 * "no symbol".  hashtab holds the first symbol of the chain of each hash value, blkstack
 * the list of the local symbols of each block level.
 */
#include "cas.h"

int blklevel = 1;			/* nesting level of { } */
unsigned stoff = 2;			/* used part of the segments, and their size */
unsigned stlim = 0x400;
unsigned itoff = 2;
unsigned itlim = 0x400;
unsigned ntoff = 2;
unsigned nmlim = 0x400;

unsigned hashtab[1000];
unsigned blkstack[10];


/* room for n bytes in the symbol table */
struct sym *
stalloc(n)
int n;
{
	register struct sym *p;
	register int seg;
	char *base;

	if (stoff + n > stlim) {
		base = stable;
		seg = *(char *)&base & 0xF;
		if (ssgbrk(seg, 0x400) == -1L) {
			perror("symtab");
			done(-1);
		}
		stlim += 0x400;
	}
	p = (struct sym *)(stable + stoff);
	stoff += n;
	return (p);
}

/* room for n bytes in the information table */
struct sym *
italloc(n)
int n;
{
	register struct sym *p;
	register int seg;
	char *base;

	if (itoff + n > itlim) {
		base = itable;
		seg = *(char *)&base & 0xF;
		if (ssgbrk(seg, 0x400) == -1L) {
			perror("infotab");
			done(-1);
		}
		itlim += 0x400;
	}
	p = (struct sym *)(itable + itoff);
	itoff += n;
	return (p);
}

/* a copy of the string in the name table */
char *
namalloc(s)
char *s;
{
	register char *p;
	register int seg;
	char *base;

	if (strlen(s) + ntoff + 1 > nmlim) {
		base = ntable;
		seg = *(char *)&base & 0xF;
		if (ssgbrk(seg, 0x400) == -1L) {
			perror("namtab");
			done(-1);
		}
		nmlim += 0x400;
	}
	p = (ntable + ntoff);
	strcpy(p, s);
	ntoff += strlen(s) + 1;
	return (p);
}

/* the entry of a symbol table index */
struct sym *
stabp(idx)
int idx;
{
	if (idx)
		return ((struct sym *)(stable + (unsigned)idx));
	return (0);
}

/* the entry of the information table */
struct sym *
itabp(idx)
int idx;
{
	if (idx)
		return ((struct sym *)(itable + (unsigned)idx));
	return (0);
}

/* enter a name that is not in the table yet; returns the index of the new entry */
stenter(name, mode)
char *name;
unsigned char mode;
{
	register int h;
	register struct sym *p;
	register struct sym *p2;

	if (*name != 0) {
		h = hash(1000, name);
		if (hashtab[h] == 0L && (mode & 6) != 6) {
			p = stalloc(10);
			p->s_2 = (long)namalloc(name);
			p->s_type = 0;
			p->s_7 = 0;
			p->s_8 = 0;
			hashtab[h] = ((char *)p - stable);
			goto ret;
		}
	} else {
		p = stalloc(10);
		p->s_2 = 0;
		p->s_type = 0;
		p->s_7 = 0;
		p->s_8 = 0;
		return (((char *)p - stable));
	}
	p2 = stalloc(16);
	p2->s_2 = (long)namalloc(name);
	p2->s_type = 0;
	p2->s_8 = 0;
	if (hashtab[h] != 0L) {
		p2->s_14 = hashtab[h];
		p2->s_7 = 8;
	}
	if ((mode & 6) == 6) {
		p2->s_10 = blkstack[blklevel - 1];
		blkstack[blklevel - 1] = ((char *)p2 - stable);
		p2->s_7 = p2->s_7 | 6;
		p2->s_12 = blklevel;
	}
	hashtab[h] = ((char *)p2 - stable);
ret:
	return (hashtab[h]);
}

/* set the type and the kind of a symbol and give it an entry in the information table */
setsym(idx, type, kind)
int idx;
unsigned char type;
unsigned char kind;
{
	register struct sym *sp;

	sp = stabp(idx);
	sp->s_type = type;
	sp->s_7 = sp->s_7 | kind;
	switch (type) {
	case 1:
	case 3:
	case 4:
		sp->s_8 = (char *)italloc(6) - itable;
		break;
	case 2:
		sp->s_8 = (char *)italloc(12) - itable;
		break;
	}
}

/* the index of the symbol with this name, or 0 */
stlook(name, mode)
char *name;
unsigned char mode;
{
	register int i;
	register int h;
	register struct sym *p;
	register struct sym *q;

	h = hash(1000, name);
	i = hashtab[h];
	for (p = stabp(i); p != 0; p = stabp(i)) {
		if (strcmp(name, p->s_name) == 0)
			return (i);
		if ((p->s_7 & 8) == 8) {
			q = p;
			i = q->s_14;
		} else
			i = 0;
	}
	return (0);
}

/* { */
blkopen()
{
	if (blklevel == 10)
		error(2, "Nesting too deep\n");
	else
		blklevel++;
}

/* }: the local symbols of the block are taken out of the hash chains */
blkclose()
{
	register struct sym *sp;
	register struct sym *q;
	register int h;
	register int i;
	unsigned n;
	unsigned a;
	unsigned b;

	if (blklevel == 1) {		/* the level of the file itself */
		error(2, "No block to close\n");
		return;
	}
	blklevel--;
	if (blkstack[blklevel] != 0L) {
		n = blkstack[blklevel];
		blkstack[blklevel] = 0;
		while (n != 0L) {
			sp = stabp(n);
			a = 0;
			b = 0;
			if ((sp->s_7 & 6) == 6) {
				q = sp;
				a = q->s_10;
				sp->s_10 = 0;
			}
			if ((sp->s_7 & 8) == 8) {
				q = sp;
				b = q->s_14;
				sp->s_14 = 0;
			}
			h = hash(1000, sp->s_name);
			i = hashtab[h];
			if (i == n)
				hashtab[h] = b;
			else {
				while (i != n) {
					q = stabp(i);
					i = q->s_14;
				}
				q->s_14 = b;
			}
			n = a;
		}
	}
}
