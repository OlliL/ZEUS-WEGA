/*
 * lcl3.c - switch statements
 */
#include "mfile3"

#ifdef OLD_VX
static char sccsid[] = "@(#)lcl3.c\t1.2  8/28/84 - Zilog Inc";
char *swtmperr = "switch tmp cannot be put on rslist";	/* ZEUS 3.21 (the name is a guess) */


#define SCONV	110

#ifdef SEG
static void chk();
#endif
#else
static char sccsid[] = "@[$]lcl3.c\t2.4  10/06/83 10:39:09 Copr. 1981 87wega3.2.";

#ifdef OLD_D3P
#define D3PWORD(t)	((t) == INT || (t) == UNSIGNED || ISPTR(t))
#endif

#define SCONV	110

static void chk();
#endif

#ifdef OLD_D2WS
extern int d2wsw;
#endif
/* the code for a switch: a jump table, or a search with cpir */
#ifdef SEG
void
gswitch(p)
	register NODE *p;
{
#ifndef OLD_VX
	register NODE *x, *y;
#endif
	register long n;
	register int dlab, tab;
#ifdef OLD_VX
	register NODE *r, *l;
	int reg, a6, save, t2, tlab, rb, ra, t, cnt;	/* ra: used by the nonsegmented version only */
#else
	NODE *r, *l;
	int reg, a6, save, t2, ac, tlab, rb, ra, t, cnt;
#endif

	l = p->in.left;
	r = p->in.right;
	n = r->in.right->tn.lval;
	tab = r->in.right->tn.rval;
	dlab = -r->in.left->tn.lval;
#ifdef OLD_VX
	if (l->in.op == REG)
		reg = l->tn.rval;
	else
		reg = l->in.left->tn.rval;
#else
	reg = (l->in.op == REG ? l : l->in.left)->tn.rval;
#endif
	if (l->in.op != SEARCH) {
		mapnm(l->in.left);
		delay(l);
		reclaim(l, RNULL, 0);
		printf("\tcp\t%s,#%ld\n", rnames[reg], n);
		printf("\tjpr\tugt,L%d\n", dlab);
		if (reg == 0) {
#ifdef OLD_D6Z
			/* the scc of ZEUS 3.21: r0 is taken from the list first, so the new register is another one */
			if ((save = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror("switch tmp cannot be put on rslist");
#else
#ifdef OLD_VX
			if ((save = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror(swtmperr);
#else
			save = reg;
#endif
#endif
			reg = getreg(RCWORD, -1, RJAM, 0);
			rmove(reg, save, SHORT);
			rfree(save, SHORT);
		}
#ifdef OLD_D6J
		if ((reg & ~1) != 0)
			a6 = reg & ~1;		/* the old scc: the target into the pair of the value (rr0 is no base) */
		else
#endif
#ifndef OLD_VX
		{
#endif
		a6 = getreg(RCPAIR, -1, RJAM, 0);
		if (reg == a6 || (reg ^ 1) == a6 || a6 == 0) {
			save = a6;
			a6 = getreg(RCPAIR, -1, RJAM, 0);
			if (reg == a6 || (reg ^ 1) == a6 || a6 == 0) {
				t2 = a6;
				a6 = getreg(RCPAIR, -1, RJAM, 0);
				rfree(t2, LONG);
			}
			rfree(save, LONG);
		}
#ifndef OLD_VX
		}
#endif
		printf("\trl\t%s,#2\n", rnames[reg]);
		printf("\tldl\tr%s,L%d(%s)\n", rnames[a6], tab, rnames[reg]);
		printf("\tjp\t@r%s\n", rnames[a6]);
#ifdef OLD_VX
	} else if (l->in.op == SEARCH) {
#else
		return;
	}
	if (l->in.op == SEARCH) {
#endif
		cnt = (int)l->in.right->tn.lval;
		tlab = l->in.right->tn.rval;
		a6 = getreg(RCPAIR, -1, RJAM, 0);
		if (reg == a6 || (reg ^ 1) == a6 || a6 == 0) {
			t = a6;
			a6 = getreg(RCPAIR, -1, RJAM, 0);
			if (reg == a6 || (reg ^ 1) == a6 || a6 == 0) {
				t2 = a6;
				a6 = getreg(RCPAIR, -1, RJAM, 0);
				rfree(t2, LONG);
			}
			rfree(t, LONG);
		}
		rb = getreg(RCWORD, -1, RJAM, 0);
#ifdef OLD_D6T
		/* the old scc: the count neither in the pair of the value (it takes the target) nor in rr0 */
		if (((rb | 1) == (reg | 1) || rb <= 1)) {
			int bad[8], nb = 0;

			while (((rb | 1) == (reg | 1) || rb <= 1) && nb < 8) {
				bad[nb++] = rb;
				rb = getreg(RCWORD, -1, RJAM, 0);
			}
			while (nb > 0)
				rfree(bad[--nb], SHORT);
		}
#else
		if (reg == rb || rb == 0) {
			t = rb;
			rb = getreg(RCWORD, -1, RJAM, 0);
			if (reg == rb || rb == 0) {
				t2 = rb;
				rb = getreg(RCWORD, -1, RJAM, 0);
				rfree(t2, SHORT);
			}
			rfree(t, SHORT);
		}
#endif
		printf("\tldl\tr%s,#L%d\n", rnames[a6], tlab);
		printf("\tld\t%s,#%d\n", rnames[rb], cnt);
		printf("\tcpir\t%s,@r%s,%s,eq\n", rnames[reg], rnames[a6], rnames[rb]);
		printf("\tjpr\tne,L%d\n", dlab);
#ifdef OLD_D6T
		/* the old scc: the targets follow the values (record V); the offset cpir leaves behind the value found,
		 * less that of the second value, times 2, indexes the targets; the target goes to the pair of the value */
		printf("\tld\t%s,#L%d+2\n", rnames[reg], tlab);
		printf("\tsub\t%s,%s\n", rnames[a6 + 1], rnames[reg]);
		printf("\trl\t%s,#1\n", rnames[a6 + 1]);
		printf("\tldl\tr%s,L%d(%s)\n", rnames[reg & ~1], tab, rnames[a6 + 1]);
		printf("\tjp\t@r%s\n", rnames[reg & ~1]);
#else
		printf("\tsll\t%s,#2\n", rnames[rb]);
		printf("\tneg\t%s\n", rnames[rb]);
		printf("\tldl\tr%s,L%d+%d(%s)\n", rnames[a6], tab, (cnt - 1) << 2, rnames[rb]);
		printf("\tjp\t@r%s\n", rnames[a6]);
#endif
		rfree(a6, LONG);
		rfree(rb, SHORT);
		rfree(reg, SHORT);
	}
}
#else
void
gswitch(p)
	register NODE *p;
{
#ifndef OLD_VX
	register NODE *x, *y;
#endif
	register long n;
	register int dlab, tab;
#ifdef OLD_VX
	register NODE *r, *l;
	int reg, save, t2, tlab, rb, ra, t, cnt;
#else
	NODE *r, *l;
	int reg, a6, save, t2, ac, tlab, rb, ra, t, cnt;
#endif
#if defined(OLD_D2T) || defined(OLD_D67S)
	struct rs *tn;
#endif

#ifdef OLD_D2WS
	d2wsw = 1;	/* the registers of the dispatch: rr4 first (getreg) */
#endif
	l = p->in.left;
	r = p->in.right;
	n = r->in.right->tn.lval;
	tab = r->in.right->tn.rval;
	dlab = -r->in.left->tn.lval;
#ifdef OLD_VX
	if (l->in.op == REG)
		reg = l->tn.rval;
	else
		reg = l->in.left->tn.rval;
#else
	reg = (l->in.op == REG ? l : l->in.left)->tn.rval;
#endif
	if (l->in.op != SEARCH) {
		mapnm(l->in.left);
		delay(l);
		reclaim(l, RNULL, 0);
		printf("\tcp\t%s,#%ld\n", rnames[reg], n);
		printf("\tjpr\tugt,L%d\n", dlab);
		if (reg == 0) {
#ifdef OLD_VX
			if ((save = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror(swtmperr);
#else
			save = reg;
#endif
			reg = getreg(RCWORD, -1, RJAM, 0);
			rmove(reg, save, SHORT);
			rfree(save, SHORT);
		}
		printf("\trl\t%s,#1\n", rnames[reg]);
		printf("\tld\t%s,L%d(%s)\n", rnames[reg], tab, rnames[reg]);
		printf("\tjp\t@%s\n", rnames[reg]);
#ifdef OLD_D2WS
		d2wsw = 0;
#endif
#ifdef OLD_VX
	} else if (l->in.op == SEARCH) {
#else
		return;
	}
	if (l->in.op == SEARCH) {
#endif
	cnt = (int)l->in.right->tn.lval;
	tlab = l->in.right->tn.rval;
	if (reg == 0) {
#ifdef OLD_VX
			if ((t = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror(swtmperr);
#else
		t = reg;
#endif
		reg = getreg(RCWORD, -1, RJAM, 0);
		rmove(reg, t, SHORT);
		rfree(t, SHORT);
	}
#if defined(OLD_D2T) || defined(OLD_D67S)
	if ((tn = rfind(reg, RCWORD)) != 0)	/* the register of the switch value is in use here (OLD_D2T frees it in between; v1l
						   OLD_D67S: only when it is still known, so OLD_D67 keeps it, else the dispatch takes rr2) */
		tn->busy++;
#ifdef OLD_D2T
	else
		getreg(RCWORD, reg, RJAM, 0);
#endif
#endif
	ra = getreg(RCWORD, -1, RJAM, 0);
	if (reg == ra || ra == 0) {
		t = ra;
		ra = getreg(RCWORD, -1, RJAM, 0);
		if (reg == ra || ra == 0) {
			t2 = ra;
			ra = getreg(RCWORD, -1, RJAM, 0);
			rfree(t2, SHORT);
		}
		rfree(t, SHORT);
	}
#ifdef OLD_VX
		rb = getreg(RCWORD, -1, RJAM, 0);
		if (reg == rb || rb == 0) {
#else
	rb = getreg(RCWORD, -1, RJAM, 0);
#ifdef OLD_D6R
#define D6RBAD(r)	(reg == (r) || (r) <= 1)	/* v0: the count of cpir in neither half of rr0 */
#else
#define D6RBAD(r)	(reg == (r) || (r) == 0)
#endif
	if (D6RBAD(rb)) {
#endif
		t = rb;
		rb = getreg(RCWORD, -1, RJAM, 0);
#ifdef OLD_VX
			if (reg == rb || rb == 0) {
#else
		if (D6RBAD(rb)) {
#endif
			t2 = rb;
			rb = getreg(RCWORD, -1, RJAM, 0);
			rfree(t2, SHORT);
		}
		rfree(t, SHORT);
	}
	printf("\tld\t%s,#L%d\n", rnames[ra], tlab);
	printf("\tld\t%s,#%d\n", rnames[rb], cnt);
	printf("\tcpir\t%s,@%s,%s,eq\n", rnames[reg], rnames[ra], rnames[rb]);
	printf("\tjpr\tne,L%d\n", dlab);
#ifdef OLD_D6T
	/* v0: the target from the pointer cpir leaves behind the value found (the labels follow the values) */
	printf("\tld\t%s,%d(%s)\n", rnames[reg], (cnt - 1) * 2, rnames[ra]);
#else
	printf("\tsll\t%s,#1\n", rnames[rb]);
	printf("\tneg\t%s\n", rnames[rb]);
	printf("\tld\t%s,L%d+%d(%s)\n", rnames[reg], tab, (cnt - 1) * 2, rnames[rb]);
#endif
	printf("\tjp\t@%s\n", rnames[reg]);
	rfree(ra, SHORT);
	rfree(rb, SHORT);
	rfree(reg, SHORT);
	}
#ifdef OLD_D2WS
	d2wsw = 0;
#endif
}
#endif

#ifdef OLD_VX
#ifdef SEG
/* PLUS(frame register, offset): the offset goes first and takes the pointer type, the register becomes an int */
static void
chk(p)
	register NODE *p;
{
	register NODE *r;

	r = p->in.left;
	p->in.right->in.type = r->in.type;
	p->in.left = p->in.right;
	if (r->in.op != REG)
		cerror("badly formed offset");
	p->in.right = r;
	r->in.type = INT;
}
#endif
#else
#ifdef SEG
/* PLUS(frame register, offset): the offset goes first and takes the pointer type, the register becomes an int */
static void
chk(p)
	register NODE *p;
{
	register NODE *r;

	r = p->in.left;
	p->in.right->in.type = r->in.type;
	p->in.left = p->in.right;
	if (r->in.op != REG)
		cerror("badly formed offset");
	p->in.right = r;
	r->in.type = INT;
}
#else
/* a debugging hook that does nothing */
static void
chk()
{
	register int spare;
}
#endif
#endif

/* the node p after the conversions: names to addresses of their class, conversions of constants */
NODE *
clocal(p)
#ifdef OLD_VX
	register NODE *p;
{
	register int pf, lf;
#else
	NODE *p;
{
	register int o, pf, lf;
#endif
	register struct sym *s;
	register NODE *r, *l, *q;
	int x;

	l = p->in.left;
	r = p->in.right;
#ifdef OLD_VX
	x = 0;
	switch (p->in.op) {
	case OREG:
		x++;
		goto aut;
#else
	switch (o = p->in.op) {
#endif
	case NAME:
		s = p->in.sname;
		switch (s->sclass) {
		case PARAM:
#ifdef OLD_D57
			/* vl: a register parameter is used as memory (its address is taken): remembered for efcode */
			if (!(SFISPMEM(s->sflags)))
				d57off = s->soffset;
#endif
#ifdef OLD_D3K
#ifndef OLD_D3KC
			/* v0: a parameter whose address is taken is not known in its register: it needs its home */
			{
				register struct rs *n;

				for (n = rsuse; n; n = n->next)
					if (n->sym == s)
						n->sym = 0;
			}
#endif
#endif
			r = makeblock(REG, 0, 0, PTR|STRTY);
			r->tn.lval = s->soffset / SZCHAR;
			r->tn.rval = FP;
			p = member(makeblock(STREF, r, p, 0));
			q = p->in.left;
			if (q->in.op == PLUS) {
				if (q->in.right->in.op == ICON) {
					if (SFISPMEM(s->sflags))
						q->in.right->in.sname = fpsym2;
					else
						q->in.right->in.sname = fpsym1;
				}
#ifdef OLD_VX
#ifdef SEG
				chk(q);
#endif
#else
				chk(q);
#endif
			}
			break;
		case AUTO:
#ifdef OLD_VX
		aut:
			/* ZEUS 3.21: an OREG goes the same way (x: it keeps its sname) */
			r = makeblock(REG, 0, 0, PTR|STRTY);
			if (p->in.op == OREG)
				r->tn.lval = p->tn.lval;
			else
#else
			r = makeblock(REG, 0, 0, PTR|STRTY);
#endif
			r->tn.lval = s->soffset / SZCHAR;
			r->tn.rval = FP;
			p = member(makeblock(STREF, r, p, 0));
			q = p->in.left;
			if (q->in.op == PLUS) {
#ifdef OLD_VX
				if (q->in.right->in.op == ICON && x == 0)
					q->in.right->in.sname = fpsym1;
#ifdef SEG
				chk(q);
#endif
#else
				if (q->in.right->in.op == ICON)
					q->in.right->in.sname = fpsym1;
				chk(q);
#endif
			}
			break;
		case STATIC:
		case LABEL:
			if ((SFISGLOBAL(s->sflags)) == 1)
#ifdef OLD_VX
				return (NIL);	/* ZEUS 3.21: a null pointer (WEGA: no value) */
#else
				return;
#endif
			p->tn.lval = 0;
			p->tn.rval = -s->soffset;
			break;
		case REGISTER:
			p->in.op = REG;
			p->tn.lval = 0;
			p->tn.rval = s->sbyte5;
			break;
		case USTATIC:
			break;
		default:
			cerror("lcl: NAME op has illegal class\n");
		}
		break;
	case SCONV:
		pf = p->in.type == FLOAT || p->in.type == DOUBLE;
		lf = l->in.type == FLOAT || l->in.type == DOUBLE;
		if (pf || lf)
			break;
		while (l->in.op == SCONV) {
			if (tbytes(l->in.type) <= tbytes(p->in.type))
				break;
			if (l->in.left->in.type == DOUBLE || l->in.left->in.type == FLOAT)
				break;
			l->in.op = FREE;
			p->in.left = l = l->in.left;
		}
		pf = p->in.type;
		lf = l->in.type;
		{
		long val;

		if (l->in.op == ICON) {
			val = l->tn.lval;
#ifdef SEG
			if (pf == INT && ISPTR(lf)) {
				l->tn.lval = (long)(int)val;
				goto done;
			}
			if (pf == UNSIGNED && ISPTR(lf)) {
				l->tn.lval = val & BITMASK(SZINT);
				goto done;
			}
#endif
			switch (pf) {
			case CHAR:
				l->tn.lval = (long)(char)val;
				break;
			case UCHAR:
				l->tn.lval = val & BITMASK(SZCHAR);
				break;
			case UNSIGNED:
				l->tn.lval = val & BITMASK(SZINT);
				break;
			case INT:
				l->tn.lval = (long)(int)val;
				break;
			}
			l->in.type = pf;
		} else if (l->in.op == MUL && szty(pf) - szty(lf) == 1)
			l->in.type = pf;
		else if (tbytes(pf) != tbytes(lf))
			break;
#ifdef SEG
		else if (ISPTR(pf))
			break;
#endif
		if (tbytes(pf) == tbytes(lf)) {
			l->in.type = p->in.type;
			l->tn.rval = p->tn.rval;
			l->tn.lval = p->tn.lval;
			l->in.sname = p->in.sname;
			p = l;
			goto ret;
		}
		p->in.op = FREE;
		p = l;
		goto ret;
		}
	}
#ifdef SEG
done:
#endif
	if (logop(p->in.op) && r->in.op == ICON && l->in.op == SCONV &&
	    (l->in.left->in.type == CHAR || l->in.left->in.type == UCHAR) && r->tn.lval >= -256 && r->tn.lval <= 255) {
		l->in.op = FREE;
		l = p->in.left = l->in.left;
		p->in.type = r->in.type = l->in.type;
	}
ret:
	return p;
}
