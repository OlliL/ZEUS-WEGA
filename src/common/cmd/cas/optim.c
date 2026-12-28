static char sccsid[] = "@[$]/as/as/optim.c\t1.2 07/31/84 11:50:16 - Zilog Inc";

/*
 * optim - the length of the jpr and callr instructions
 *
 * Called at the end of the first pass for every section and subsection (main).  The entries
 * of the undecided jpr (struct jent, chained by j_10, the newest first, jn of them) are
 * resolved by iteration: jtab[i].jr_0 is the distance of entry i (0: surely short, 0x1004:
 * long).  An entry that becomes long grows by 2 bytes (4 with segments), which changes the
 * distances of the entries that jump over it (jgrow); the entries are made long until
 * nothing changes.  Then jadj[i] is the growth of all entries up to i, which moves the
 * symbols (jsymadj) and the location counter.
 */
#include "cas.h"

struct jrec {				/* 6 bytes: an entry */
	int	jr_0;			/* its distance */
	unsigned jr_1;			/* the place of its symbol */
	int	jr_2;			/* the jump goes forward (1), back (-1), or its length is known (0) */
};

struct jrec *jtab;			/* jn records */
unsigned jsize = 0;			/* the size of its segment */
unsigned jn;				/* number of entries */
static int toofar();
struct jent *jlist;			/* the newest entry */
int *jadj;
int jarea;				/* the section and subsection */

optim(sub, sec)
int sub;
int sec;
{
	jn = lcaux[sec][sub].la_0;
	jlist = (struct jent *)itabp(lcaux[sec][(unsigned)sub].la_1);
	if (jn == 0)
		return (0);
	if (jn > jsize) {
		if (jn > 0xFFFF / sizeof(struct jrec) || (jtab = (struct jrec *)mkseg(0, jn * sizeof(struct jrec))) == (struct jrec *)-1L) {
			perror("jump optimization");
			done(-1);
		}
		jsize = jn;
	}
	jarea = (sec << 8) | sub;
	jinit();
	jiter();
	jsum();
	jsymadj(sub, sec);
	lcaux[sec][sub].la_0 = 0;
	lcaux[sec][sub].la_1 = 0;
	lctab[sec][sub] += (unsigned)jadj[jn - 1];
}

/* the first distances */
jinit()
{
	register int i;
	register struct jent *p;
	register struct jrec *r;

	p = jlist;
	for (i = 0; p != 0; i++) {
		r = &jtab[i];
		r->jr_0 = jdist(p, i);
		r->jr_2 = 0;
		if (p->j_12 == 0 && r->jr_0 != 0) {
			r->jr_1 = symval(p->j_4);
			r->jr_2 = r->jr_1 < (unsigned)p->j_2 ? -1 : 1;
		}
		p = (struct jent *)itabp(p->j_10);
	}
}

/* entry n, at loc, became long: the jumps over it get longer, those of older entries forward and of newer ones back */
jgrow(n, loc)
int n;
unsigned loc;
{
	register struct jrec *r;
	register int i;
	register int len;

	len = segmode ? 4 : 2;
	r = jtab;
	for (i = 0; i < jn; i++, r++) {
		if (r->jr_2 < 0) {
			if (i < n && r->jr_1 <= loc)
				r->jr_0 -= len;
		} else if (r->jr_2 > 0) {
			if (i > n && r->jr_1 > loc)
				r->jr_0 += len;
		}
	}
}

/*
 * The distance of entry ip (the i-th of the chain) to its symbol, and with all the entries
 * between made long.  0x1004 and j_12 = 1: surely long (no symbol of this subsection, or too far); 0: short
 * in both cases; otherwise the distance now.
 */
jdist(ip, i)
struct jent *ip;
int i;
{
	register unsigned n;
	register unsigned m;
	register int k;
	register int d1;
	register int d2;
	long v;
	struct sym *sp;

	sp = stabp(ip->j_4);
	if (sp->s_type != 1 || (sp->s_7 & 6) == 0 || itabp(sp->s_8)->s_0 != jarea) {
		ip->j_12 = 1;
		return (0x1004);
	}
	m = sp->s_0;
	n = jn - i - 1;
	v = symval(ip->j_4);
	d1 = v + ip->j_6 - (unsigned)ip->j_2;
	if (m > n) {
		k = m - n - 1;
		if (segmode)
			d2 = v + ip->j_6 + (unsigned)(k << 2) - (unsigned)ip->j_2;
		else
			d2 = v + ip->j_6 + (unsigned)(k + k) - (unsigned)ip->j_2;
	} else {
		k = n - m;
		if (segmode)
			d2 = v + ip->j_6 - (unsigned)(k << 2) - (unsigned)ip->j_2;
		else
			d2 = v + ip->j_6 - (unsigned)(k + k) - (unsigned)ip->j_2;
	}
	switch (ip->j_13) {
	case 0x51:
		if (d1 > 256 || d1 < -254) {
			ip->j_12 = 1;
			d1 = 0x1004;
		} else if (d2 <= 256 && d2 >= -254)
			d1 = 0;
		break;
	case 0x52:
		if (d1 > 4098 || d1 < -4092) {
			ip->j_12 = 1;
			d1 = 0x1004;
		} else if (d2 <= 4098 && d2 >= -4092)
			d1 = 0;
		break;
	}
	return (d1);
}

/* make the entries long that are out of range, and change the distances that depend on them */
jiter()
{
	register int i;
	register int changed;
	register int pass;
	register struct jent *q;

	pass = 0;
	do {
		changed = 0;
		q = jlist;
		for (i = 0; i < jn; i++) {
			if ((q->j_12 == 0 || pass == 0) && toofar(jtab[i].jr_0, q->j_13)) {
				changed = 1;
				q->j_12 = 1;
				jgrow(i, q->j_2);
			}
			q = (struct jent *)itabp(q->j_10);
		}
		pass++;
	} while (changed);
}

/* is the distance d too far for a jr (or calr)? */
static int
toofar(d, tok)
register int d;
int tok;
{
	if (tok == 0x51)
		return (d > 256 || d < -254);
	return (d > 4098 || d < -4092);
}

/* jadj[i]: the growth of the entries 0 ... i */
jsum()
{
	register int sum;
	register int i;
	register struct jent *p;

	jadj = (int *)jtab;
	p = jlist;
	sum = 0;
	for (i = jn - 1; i >= 0; i--) {
		if (p->j_12) {
			if (segmode)
				jadj[i] = 4;
			else
				jadj[i] = 2;
		} else
			jadj[i] = 0;
		p = (struct jent *)itabp(p->j_10);
	}
	for (i = 0; i < jn; i++) {
		jadj[i] += sum;
		sum = jadj[i];
	}
}

/* move the labels of the section behind the entries that became long */
jsymadj(sub, sec)
int sub;
int sec;
{
	register struct sym *sp;
	register struct sym *ip;
	unsigned i;

	for (i = 2; i < stoff; ) {
		sp = (struct sym *)(stable + i);
		if (sp->s_type == 1 && (sp->s_7 & 1) == 1 && sp->s_0 != 0) {
			ip = itabp(sp->s_8);
			if (((unsigned)ip->s_0 >> 8) == sec && (ip->s_0 & 0xFF) == sub)
				ip->s_2 += (unsigned)jadj[sp->s_0 - 1];
		}
		if ((sp->s_7 & 6) == 6 || (sp->s_7 & 8) == 8)
			i += 16;
		else
			i += 10;
	}
}

