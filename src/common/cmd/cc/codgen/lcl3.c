/*
 * lcl3.c - switch statements
 */
#include "mfile3"

static char sccsid[] = "@(#)lcl3.c\t1.2  8/28/84 - Zilog Inc";
char *swtmperr = "switch tmp cannot be put on rslist";	/* ZEUS 3.21 (the name is a guess) */


#define SCONV	110

#ifdef SEG
static void chk();
#endif

/* the code for a switch: a jump table, or a search with cpir */
#ifdef SEG
void
gswitch(p)
	register NODE *p;
{
	register long n;
	register int dlab, tab;
	register NODE *r, *l;
	int reg, a6, save, t2, tlab, rb, ra, t, cnt;	/* ra: used by the nonsegmented version only */

	l = p->in.left;
	r = p->in.right;
	n = r->in.right->tn.lval;
	tab = r->in.right->tn.rval;
	dlab = -r->in.left->tn.lval;
	if (l->in.op == REG)
		reg = l->tn.rval;
	else
		reg = l->in.left->tn.rval;
	if (l->in.op != SEARCH) {
		mapnm(l->in.left);
		delay(l);
		reclaim(l, RNULL, 0);
		printf("\tcp\t%s,#%ld\n", rnames[reg], n);
		printf("\tjpr\tugt,L%d\n", dlab);
		if (reg == 0) {
			/* r0 cannot index: the value goes to another register (ZEUS 3.21: r0 is taken from the list first) */
			if ((save = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror(swtmperr);
			reg = getreg(RCWORD, -1, RJAM, 0);
			rmove(reg, save, SHORT);
			rfree(save, SHORT);
		}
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
		printf("\trl\t%s,#2\n", rnames[reg]);
		printf("\tldl\tr%s,L%d(%s)\n", rnames[a6], tab, rnames[reg]);
		printf("\tjp\t@r%s\n", rnames[a6]);
	} else if (l->in.op == SEARCH) {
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
		printf("\tldl\tr%s,#L%d\n", rnames[a6], tlab);
		printf("\tld\t%s,#%d\n", rnames[rb], cnt);
		printf("\tcpir\t%s,@r%s,%s,eq\n", rnames[reg], rnames[a6], rnames[rb]);
		printf("\tjpr\tne,L%d\n", dlab);
		printf("\tsll\t%s,#2\n", rnames[rb]);
		printf("\tneg\t%s\n", rnames[rb]);
		printf("\tldl\tr%s,L%d+%d(%s)\n", rnames[a6], tab, (cnt - 1) << 2, rnames[rb]);
		printf("\tjp\t@r%s\n", rnames[a6]);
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
	register long n;
	register int dlab, tab;
	register NODE *r, *l;
	int reg, save, t2, tlab, rb, ra, t, cnt;

	l = p->in.left;
	r = p->in.right;
	n = r->in.right->tn.lval;
	tab = r->in.right->tn.rval;
	dlab = -r->in.left->tn.lval;
	if (l->in.op == REG)
		reg = l->tn.rval;
	else
		reg = l->in.left->tn.rval;
	if (l->in.op != SEARCH) {
		mapnm(l->in.left);
		delay(l);
		reclaim(l, RNULL, 0);
		printf("\tcp\t%s,#%ld\n", rnames[reg], n);
		printf("\tjpr\tugt,L%d\n", dlab);
		if (reg == 0) {
			/* r0 cannot index: the value goes to another register (ZEUS 3.21: r0 is taken from the list first) */
			if ((save = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror(swtmperr);
			reg = getreg(RCWORD, -1, RJAM, 0);
			rmove(reg, save, SHORT);
			rfree(save, SHORT);
		}
		printf("\trl\t%s,#1\n", rnames[reg]);
		printf("\tld\t%s,L%d(%s)\n", rnames[reg], tab, rnames[reg]);
		printf("\tjp\t@%s\n", rnames[reg]);
	} else if (l->in.op == SEARCH) {
		cnt = (int)l->in.right->tn.lval;
		tlab = l->in.right->tn.rval;
		if (reg == 0) {
			if ((t = getreg(RCWORD, reg, RJAM, 0)) == -1)
				cerror(swtmperr);
			reg = getreg(RCWORD, -1, RJAM, 0);
			rmove(reg, t, SHORT);
			rfree(t, SHORT);
		}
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
		rb = getreg(RCWORD, -1, RJAM, 0);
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
		printf("\tld\t%s,#L%d\n", rnames[ra], tlab);
		printf("\tld\t%s,#%d\n", rnames[rb], cnt);
		printf("\tcpir\t%s,@%s,%s,eq\n", rnames[reg], rnames[ra], rnames[rb]);
		printf("\tjpr\tne,L%d\n", dlab);
		printf("\tsll\t%s,#1\n", rnames[rb]);
		printf("\tneg\t%s\n", rnames[rb]);
		printf("\tld\t%s,L%d+%d(%s)\n", rnames[reg], tab, (cnt - 1) * 2, rnames[rb]);
		printf("\tjp\t@%s\n", rnames[reg]);
		rfree(ra, SHORT);
		rfree(rb, SHORT);
		rfree(reg, SHORT);
	}
}
#endif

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

/* the operators whose code depends on the sign of their type */
static int
signop(o)
	register int o;
{
	return o == DIV || o == MOD || o == RS || o == ASG DIV || o == ASG MOD || o == ASG RS;
}

/* the node p after the conversions: names to addresses of their class, conversions of constants */
NODE *
clocal(p)
	register NODE *p;
{
	register int pf, lf;
	register struct sym *s;
	register NODE *r, *l, *q;
	int x;

	l = p->in.left;
	r = p->in.right;
	x = 0;
	switch (p->in.op) {
	case OREG:
		x++;
		goto aut;
	case NAME:
		s = p->in.sname;
		switch (s->sclass) {
		case PARAM:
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
#ifdef SEG
				chk(q);
#endif
			}
			break;
		case AUTO:
		aut:
			/* ZEUS 3.21: an OREG goes the same way (x: it keeps its sname) */
			r = makeblock(REG, 0, 0, PTR|STRTY);
			if (p->in.op == OREG)
				r->tn.lval = p->tn.lval;
			else
				r->tn.lval = s->soffset / SZCHAR;
			r->tn.rval = FP;
			p = member(makeblock(STREF, r, p, 0));
			q = p->in.left;
			if (q->in.op == PLUS) {
				if (q->in.right->in.op == ICON && x == 0)
					q->in.right->in.sname = fpsym1;
#ifdef SEG
				chk(q);
#endif
			}
			break;
		case STATIC:
		case LABEL:
			if ((SFISGLOBAL(s->sflags)) == 1)
				return (NIL);	/* ZEUS 3.21: a null pointer (WEGA: no value) */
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
		else if (pf != lf && signop(l->in.op))	/* (long)(ul / 3) is still an unsigned division */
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
