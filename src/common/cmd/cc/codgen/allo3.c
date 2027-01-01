/*
 * allo3.c - allocation of the registers and temporaries of a template
 */
#include "mfile3"

static char sccsid[] = "@(#)allo3.c\t1.3  11/28/84 - Zilog Inc";


static int d2qfree();
static int d2ofree();

/* count the register of an operand as busy; sym and lval are only passed on */
void
rbusy(reg, type, sym, lv)
	register int reg;
	int type;
	struct sym *sym;
	long lv;
{
	register int cls = rclass(type, reg);
	register struct rs *n;
	int l;

	if (cls == RCVWORD || cls == RCVPAIR || cls == RCVFLOAT)
		return;
	for (n = rsuse; n; n = n->next)
		if (n->cls == cls && n->reg == reg) {
			n->busy++;
			return;
		}
	if (cls == RCWORD) {
		if (reg & 1)			/* the long register that holds the word register */
			l = reg - 1;
		else
			l = reg;
		for (n = rsuse; n; n = n->next)
			if (n->cls == RCPAIR && n->reg == l) {
				rsreturn(RCPAIR, l);
				if (getreg(RCWORD, reg, RJAM, 0) != reg)
					cerror("rbusy: register %d not free", reg);
				return;		/* getreg() counted it */
			}
	}
	cerror("rbusy: register to be made busy not found on rslist");
}

/* ---- temporaries ------------------------------------------------------------------------------------ */

/* k words of temporary space for parameters (the area behind the parameters of a call) */
long
freeparm(k)
	register int k;
{
	register long t = tmpoff;

	tmpoff += k << 4;
	if (tmpoff > maxoff)
		cerror("paroff exceeds parmax, %ld, %ld", tmpoff / SZCHAR, maxoff / SZCHAR);
	return t;
}


/*
 * Get the resources of the table entry q for the tree p: the registers (needs bits 0-3: A registers,
 * 4-7: B registers), temporaries in the frame (8-9) and parameter temporaries (10-11), in resc[]. Returns 0
 * when a register is not available.
 */
int
allo(p, q)
	register NODE *p;
	register struct optab *q;
{
	register int need, k, k0;
	register int b;
	register struct rs *s;

	need = q->needs;
	b = need;
	k = 0;

	while (need & NACOUNT) {			/* A registers */
		resc[k].in.op = REG;
		resc[k].in.type = p->in.type;
		resc[k].tn.rval = allocreg(p, need & NAMASK);
		if (resc[k].tn.rval == -1)
			return 0;
		resc[k].tn.lval = 0;
		resc[k].in.sname = 0;
		need -= NAREG;
		k++;
	}
	k0 = k;
	while (b & NACOUNT) {				/* the registers stay busy only for the code of the entry */
		int cls;

		b -= NAREG;
		k0--;
		if (((b & NAMASK) && szty(p->in.type) == 2) || (p->in.op == STASG && p->stn.stsize == 4) ||
		    (dope[p->in.op] & DIVFLG))
			cls = RCPAIR;
		else
			cls = rclass(p->in.type, resc[k0].tn.rval);
		s = rfind(resc[k0].tn.rval, cls);
		if (s)
			s->busy = 0;
	}
	while (need & NBCOUNT) {			/* B registers */
		resc[k].in.op = REG;
		resc[k].in.type = p->in.type;
		resc[k].tn.rval = allocreg(p, need & NBMASK);
		resc[k].tn.lval = 0;
		resc[k].in.sname = 0;
		need -= NBREG;
		k++;
	}
	k0 = k;
	while (b & NBCOUNT) {
		int cls;

		b -= NBREG;
		k0--;
		cls = rclass(p->in.type, resc[k0].tn.rval);
		s = rfind(resc[k0].tn.rval, cls);
		if (s)
			s->busy = 0;
	}
	if (need & NTMASK) {			/* a temporary in the frame */
		resc[k].in.op = OREG;
		resc[k].in.type = p->in.type;
		resc[k].tn.rval = TMPREG;
		resc[k].stn.stsize = 0;
		resc[k].tn.lval = freetemp(TEMPWORDS(p, (need & NTMASK) / NTEMP));
		resc[k].in.sname = fpsym1;
		resc[k].tn.lval = BITOOR(resc[k].tn.lval);
		k++;
	}
	if (need & NPTMASK) {			/* a temporary for parameters */
		resc[k].in.op = OREG;
		resc[k].in.type = p->in.type;
		resc[k].tn.rval = TMPREG;
		resc[k].stn.stsize = 0;
		resc[k].tn.lval = freeparm(PARMWORDS(p, (need & NPTMASK) / NPTEMP));
		resc[k].tn.lval = BITOOR(resc[k].tn.lval);
#ifdef SEG
		resc[k].in.sname = symtab0;
#else
		resc[k].in.sname = 0;
#endif
		k++;
	}
	for (k0 = 0; k0 < k; k0++)
		if (resc[k0].tn.rval < 0)
			return 0;
	nxwork(p, q->nx);
	return 1;
}

/* k words of temporary space in the frame */
long
freetemp(k)
	int k;
{
	register long t = paroff;

	paroff += k * SZINT;
	if (paroff > parmax)
		parmax = paroff;
	if (paroff - baseoff > maxtemp)
		maxtemp = paroff - baseoff;
	return t;
}

/* ---- register classes ------------------------------------------------------------------------------- */

int
rclass(type, reg)
	register int type;
	register int reg;
{
	register int c;

	if (type != FLOAT && type != DOUBLE) {
#ifdef SEG
		if (szty(type) == 2 || type == STRTY || type == UNIONTY)
#else
		if (szty(type) == 2)
#endif
		{
			if (reg > R7)
				c = RCVPAIR;
			else
				c = RCPAIR;
		} else if (reg > R7)
			c = RCVWORD;
		else
			c = RCWORD;
	} else if (reg > F3)
		c = RCVFLOAT;
	else
		c = RCFLOAT;
	return c;
}





/* a register for the result of p; cookie says what the caller wants */
int
allocreg(p, cookie)
	register NODE *p;
	int cookie;
{
	register int want, r, cls;

	if callop(p->in.op)
		want = callreg(p);
	else if ((p->in.rall & MUSTDO) || !(p->in.rall & NOPREF))
		want = p->in.rall & ~MUSTDO;
	else
		want = -1;
	if (p->in.sname == fpsym1)
		fpsym1->soffset = p->tn.lval;
	else if (p->in.sname == fpsym2)
		fpsym2->soffset = p->tn.lval;
	if (((cookie & NAMASK) && szty(p->in.type) == 2) || (p->in.op == STASG && p->stn.stsize == 4) ||
#ifdef SEG
	    p->in.type == STRTY || p->in.type == UNIONTY ||
#endif
	    (dope[p->in.op] & DIVFLG))
		cls = RCPAIR;
	else
		cls = rclass(p->in.type, want);
	r = getreg(cls, want, RJAM, p->in.sname);
	if (r == -1) {
		/* & | ^ of longs: the entry behind this one needs no register (issue #897) */
		if (asgop(p->in.op) && (dope[p->in.op] & BITFLG) && szty(p->in.type) == 2)
			return -1;
		r = freereg(p, want, cookie);
		if (r == -1)
			cerror("register jam");
	}
	return r;
}

#ifndef SEG
/*
 * a pair for a long operand that is read from memory: one half is its base or index register, the other one is free. The load
 * reads the address before it writes the pair (issue #812: words are free, but no pair)
 */
static int
pairshare(p, side, sym)
	NODE *p;
	int side;
	struct sym *sym;
{
	register NODE *q;
	register struct rs *n, *m;
	int i, rv, w[2];

	q = getlr(p, side);
	if (q->in.op == UNARY MUL)
		q = q->in.left;
	if (q->in.op != OREG)
		return -1;
	rv = q->tn.rval;
	w[0] = rv;
	w[1] = -1;
	if (R2TEST(rv)) {
		w[0] = R2UPK1(rv);
		w[1] = R2UPK2(rv);
	}
	for (i = 0; i < 2; i++) {
		if (w[i] < R0 || w[i] > R7)
			continue;
		n = rfind(w[i], RCWORD);
		m = rfind(w[i] ^ 1, RCWORD);
		if (n == 0 || n->busy != 1 || n->kind == RKTEMP || (m && (m->busy > 0 || m->kind == RKTEMP)))
			continue;
		n->busy = 0;
		if ((rv = getreg(RCPAIR, w[i] & ~1, RJAM, sym)) != -1)
			return rv;
		n->busy = 1;	/* the other half is part of something else */
	}
	return -1;
}
#endif

/* a register that the operand of the result can reuse */
int
freereg(p, r, cookie)
	register NODE *p;
	int r;
	int cookie;
{
	register int ty;
	register int reg;
	register struct sym *sym;
	char side;

	if (cookie & (NASL|NBSL))
		side = 'L';
	else if (cookie & (NASR|NBSR))
		side = 'R';
	else
		return -1;
	ty = p->in.type;
	sym = p->in.sname;
#ifndef SEG
	if (szty(ty) == 2 && optype(p->in.op) == LTYPE && (cookie & (NASL|NASR)) && (reg = pairshare(p, side, sym)) != -1)
		return reg;
#endif
	if (r == -1) {
		if (cookie & (NASL|NASR)) {
			for (reg = R0; reg <= R7; reg++)
				if (usable(p, side, reg) > 0) {
					rfree(reg, ty);
					return getreg(rclass(ty, reg), reg, RJAM, sym);
				}
		} else if (cookie & (NBSL|NBSR)) {
			for (reg = F0; ; reg++) {
				if (reg > F3)
					return -1;
				if (usable(p, side, reg) > 0) {
					rfree(reg, ty);
					return getreg(rclass(ty, reg), reg, RJAM, sym);
				}
			}
		}
		return -1;
	}
	if (usable(p, side, r) <= 0)
		return -1;
	rfree(r, ty);
	return getreg(rclass(ty, r), r, RJAM, sym);
}

/* ---- getting registers ------------------------------------------------------------------------------- */

/* does the operand on side of p already live in register r (or is its long register r - 1)? */
int
usable(p, side, r)
	register NODE *p;
	int side;
	int r;
{
	register int rv;

	p = getlr(p, side);
	if (p->in.op == UNARY MUL)
		p = p->in.left;
	rv = p->tn.rval;
#ifdef SEG
	if (p->in.op == OREG) {
		if (R2TEST(rv))
			return R2UPK1(rv) == r || R2UPK1(rv) + 1 == r || R2UPK2(rv) == r;
		return rv == r || (p->tn.lval == 0 && p->in.sname == 0 && !(p->in.op == OREG && p->stn.stsize < 0) && rv + 1 == r);
	}
	if (p->in.op == REG)
		return rv == r || (szty(p->in.type) == 2 && rv + 1 == r);
	return 0;
#else
	if (p->in.op == OREG)
		return rv == r;
	if (p->in.op == REG)
		return (rv == r && (r != R0 || !ISPTR(p->in.type))) || (szty(p->in.type) == 2 && rv + 1 == r);
	return 0;
#endif
}

/* free the registers an operand node holds */
void
recl2(p)
	register NODE *p;
{
	register int r = p->tn.rval;

	if (p->in.op == REG) {
		rfree(r, p->in.type);
		return;
	}
	if (p->in.op != OREG)
		return;
	if (R2TEST(r)) {			/* base and index register */
		rfree(R2UPK1(r), PTR|INT);
		if (r & 0xFF)
			rfree(R2UPK2(r), INT);
		return;
	}
	if (p->tn.lval != 0 || p->in.sname != 0 || (p->in.op == OREG && p->stn.stsize < 0))
		rfree(r, INT);
	else
		rfree(r, PTR|INT);
}

/* the register is no longer needed by one more operand */
void
rfree(reg, type)
	register int reg;
	register int type;
{
	register struct rs *n;
	register int cls = rclass(type, reg);

#ifdef SEG
	if (reg == FP || reg == R14)
#else
	if (reg == FP)
#endif
		return;
	for (n = rsuse; n; n = n->next)
		if (n->cls == cls && n->reg == reg)
			break;
	if (n && n->busy > 0)
		n->busy--;
}

/* ---- reclaim ------------------------------------------------------------------------------------------- */

/* cookie masks and the shapes of the node that serves them */

/*
 * After the code of an entry was printed: free the registers of the tree and make the result (the node the
 * rewrite names: RLEFT, RRIGHT, RESC1..3) the new tree p.
 */

void
reclaim(p, rw, cookie)
	register NODE *p;
	register int rw;
	register int cookie;
{
	register int want;
	register NODE *c;
	register NODE **ap;
	register int o;
	NODE *a[6];	/* five results and the end */
	register struct respref *r;	/* in the frame: no register is left */

	o = p->in.op;
	if (rw == RNOP)
		goto done;
	if (o == FREE && rw == RNULL)
		goto done;
	walkf(p, recl2);
	if (rw == RNULL || (cookie & FOREFF)) {
		tfree(p);
		goto done;
	}
	if ((cookie & FORCC) && (rw & RESCC)) {	/* the condition codes */
		tfree(p);
		p->in.op = CCODES;
		p->tn.lval = o;
		p->tn.rval = 0;
		goto done;
	}
	ap = a;
	if (rw & RLEFT)
		*ap++ = getlr(p, 'L');
	if (rw & RRIGHT)
		*ap++ = getlr(p, 'R');
	if (rw & RESC1)
		*ap++ = &resc[0];
	if (rw & RESC2)
		*ap++ = &resc[1];
	if (rw & RESC3)
		*ap++ = &resc[2];
	if (ap == a)
		cerror("illegal reclaim");
	*ap = NIL;
	for (r = respref; r->cform; ++r)
		if (cookie & r->cform)
			for (ap = a; (c = *ap) != NIL; ap++)
				if (tshape(c, r->mform))
					goto found;
	cerror("cannot reclaim");
found:
	if (o == STARG)
		p = p->in.left;
	c->in.type = p->in.type;
	c = tcopy(c);
	tfree(p);
	p->in.op = c->in.op;
	p->tn.lval = c->tn.lval;
	p->tn.rval = c->tn.rval;
	p->in.sname = c->in.sname;
	if (c->in.op == OREG)
		p->stn.stsize = c->stn.stsize;
	c->in.op = FREE;
	if (p->in.op == REG) {
		if (!rtyflg) {
			if (p->in.type == SHORT)
				p->in.type = INT;
			else if (p->in.type == USHORT)
				p->in.type = UNSIGNED;
		}
		if (rw & RESC) {			/* the second register of a long result */
			want = p->tn.rval;
			want++;
			if (!(p->in.rall & MUSTDO))
				p->in.rall = (p->in.rall & NOPREF) | want;
			rfree(p->tn.rval, p->in.type);
			if (getreg(RCWORD, want, RJAM, p->in.sname) != want)
				cerror("reclaim: cannot find register free");
			p->tn.rval = want;
			if (p->in.type == LONG)
				p->in.type = INT;
			else if (p->in.type == ULONG)
				p->in.type = UNSIGNED;
			if (p->in.rall & MUSTDO)
				want = p->in.rall & ~MUSTDO;
		} else if (remin6)
			remin6 = 0;	/* zzzcode() moved the remainder: rr4 holds another value */
		else if (o == MOD || o == ASG MOD) {	/* a long remainder goes to rr4 */
			if (p->in.type == LONG || p->in.type == ULONG) {
				rfree(p->tn.rval, p->in.type);
				if (getreg(RCPAIR, R4, RJAM, 0) != R4)
					cerror("reclaim: cannot find register free");
				p->tn.rval = R4;
				if (!(p->in.rall & MUSTDO))
					p->in.rall = (p->in.rall & NOPREF) | R4;
			}
		}
		if (!(p->in.rall & MUSTDO))
			goto done;
		if (!(rw & RESC)) {
			want = p->in.rall & ~MUSTDO;
			if (want & NOPREF)
				goto done;
		}
		if (want == p->tn.rval)
			goto done;
		rfree(p->tn.rval, p->in.type);
		o = getreg(rclass(p->in.type, want), want, RJAM, p->in.sname);
		if (o != want) {
			/* rr0 is as good as rr2 for a long factor or divisor */
			if (want != R2 || (p->in.type != LONG && p->in.type != ULONG))
				cerror("reclaim dest reg not free");
			if (o != R0) {
				if (o != -1)
					rfree(o, p->in.type);
				if (getreg(RCPAIR, R0, RJAM, p->in.sname) != R0)
					cerror("reclaim dest reg not free");
			}
			want = R0;
		}
		rmove(want, p->tn.rval, p->in.type);
		p->tn.rval = want;
	}
done:
	tmpcleanup();
	rfreeall(0);
}

/* is the register reg with a value of the type used by more than n operands (tcopy() counts too); then no operand may change it */
int
regshared(reg, type, n)
	int reg;
	int type;
	int n;
{
	register struct rs *r;
	register int cls = rclass(type, reg);

	for (r = rsuse; r; r = r->next)
		if (r->cls == cls && r->reg == reg)
			return r->busy > n;
	return 0;
}
