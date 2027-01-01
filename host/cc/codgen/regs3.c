/*
 * regs3.c - register variables, temporaries, what the registers hold, the commands F R S T
 */
#include "mfile3"

static void rnassign(NODE *p1, NODE *p2);
static void rnnullp(NODE *p);
static void rnnullcall(void);
static void rnnullall(void);
static void rnnulll(int r);
static void rnnullw(int r);
static void rnnull(int reg, int type);

extern struct tmpent tmptab[];
static char sccsid[] __attribute__((unused)) = "@(#)regs3.c\t1.2  8/28/84 - Zilog Inc";


#define SUBST(from) \
	if ((p->in.left->in.op == REG || p->in.left->in.op == OREG) && p->in.left->tn.rval == from) \
		p->in.left->tn.rval = r; \
	if ((p->in.right->in.op == REG || p->in.right->in.op == OREG) && p->in.right->tn.rval == from) \
		p->in.right->tn.rval = r

/* r4 and r5 hold values that are still needed: move them to other registers (c: the name of the case in the
   message); ZEUS 3.21: a word register is taken again while it is r0 or the other one of the pair */
#define SAVEREGS(c) \
	n = rfind(4, RCPAIR); \
	if (n && n->busy > 0) { \
		if ((r = getreg(RCPAIR, -1, RJAM, p->in.sname)) < 0) \
			cerror(regerr, c, "rr4"); \
		rmode++; \
		if (nsave >= 2) \
			cerror("too many registers to save"); \
		savereg[nsave] = r; \
		saveorig[nsave] = 4; \
		savecls[nsave] = 3; \
		nsave++; \
		rfind(r, RCPAIR)->busy = 1; \
		rmove(r, 4, LONG); \
		SUBST(4); \
	} else { \
		n = rfind(4, RCWORD); \
		if (n && n->busy > 0) { \
			if ((r = getreg(RCWORD, -1, RJAM, p->in.sname)) < 0) \
				cerror(regerr, c, "r4"); \
			for (i = 0; r == 0 || r == 5; ) { \
				if (i++ > 8) \
					cerror(regerr, c, "r4"); \
				t = r; \
				if ((r = getreg(RCWORD, -1, RJAM, p->in.sname)) < 0) \
					cerror(regerr, c, "r4"); \
				rfree(t, SHORT); \
			} \
			if (nsave >= 2) \
				cerror("too many registers to save"); \
			savereg[nsave] = r; \
			saveorig[nsave] = 4; \
			savecls[nsave] = 2; \
			nsave++; \
			rfind(r, RCWORD)->busy = 1; \
			rmove(r, 4, INT); \
			SUBST(4); \
		} \
		n = rfind(5, RCWORD); \
		if (n && n->busy > 0) { \
			if ((r = getreg(RCWORD, -1, RJAM, p->in.sname)) < 0) \
				cerror(regerr, c, "r5"); \
			for (i = 0; r == 0 || r == 4; ) { \
				if (i++ > 8) \
					cerror(regerr, c, "r5"); \
				t = r; \
				if ((r = getreg(RCWORD, -1, RJAM, p->in.sname)) < 0) \
					cerror(regerr, c, "r5"); \
				rfree(t, SHORT); \
			} \
			if (nsave >= 2) \
				cerror("too many registers to save"); \
			savereg[nsave] = r; \
			saveorig[nsave] = 5; \
			savecls[nsave] = 2; \
			nsave++; \
			rfind(r, RCWORD)->busy = 1; \
			rmove(r, 5, INT); \
			SUBST(5); \
		} \
	} \
	rmode = m; \
	rlmode = l


static void rnassign(NODE *p1, NODE *p2);
static void rnnullp(NODE *p);
static void rnnullcall();
static void rnnullall();
static void rnnulll(int r);
static void rnnullw(int r);
static void rnnull(int reg, int type);
static void rnnullt(NODE *p, int type);

/* the table of the temporaries: tmptab[], an entry with a negative key ends the used part */
void
regtabinit(void)
{
	tmptab[0].off = -1;
}

int
tabfind(int key)
{
	register int i;

	for (i = 0; ; ) {
		if (tmptab[i].off < 0 || key == tmptab[i].off)
			break;
		if (++i >= NTMPTAB)
			break;
	}
	return i;
}

void
tabclear(int key)
{
	register int i;

	i = tabfind(key);
	if (tmptab[i].off != key)
		cerror("Switch temp not found in table");
	else
		tmptab[i].done = 0;
}

/* a TEMP node becomes a register or an OREG on the frame */
void
fixtemp(NODE *p)
{
	register int i;
	register struct rs *n;
	register int cls, j;

	if (rflag) {
		if ((i = p->tn.rval) >= 0 && (j = findtemp(i)) >= 0) {
			p->in.op = REG;
			p->tn.lval = 0;
			p->tn.rval = regvar[j].rreg;
			return;
		}
	}
	i = tabfind(p->tn.rval);
	if (tmptab[i].off != p->tn.rval) {
		if (i == NTMPTAB)
			cerror("TEMP table overflow\n");
		tmptab[i].off = p->tn.rval;
		if (p->tn.lval == -1) {
			tmptab[i].inreg = 1;
			cls = rclass(p->in.type, -1);
			tmptab[i].reg = j = getreg(cls, -1, RJAM, 0);
			tmptab[i].cls = cls;
			n = rfind(j, cls);
			n->kind = RKTEMP;
			n->busy = 0;
		} else {
			tmptab[i].inreg = 0;
			tmptab[i].reg = (int)((long)(unsigned)p->stn.stsize + frame0);
		}
		if (i + 1 != NTMPTAB)
			tmptab[i + 1].off = -1;
	}
	tmptab[i].done = p->tn.lval != 0;
	if (tmptab[i].inreg == 1) {
		p->in.op = REG;
		p->tn.lval = 0;
		p->tn.rval = tmptab[i].reg;
	} else {
		p->in.op = OREG;
		p->tn.lval = (long)(unsigned)p->stn.stsize + frame0;
		p->tn.rval = FP;
		p->stn.stsize = 0;
#ifdef SEG
		p->in.sname = symtab0;
#else
		p->in.sname = 0;
#endif
	}
}

/* drop the finished temporaries: the last entry takes the place of a finished one */
void
tmpcleanup(void)
{
	register int i;
	int j;
	struct rs *n;

	for (i = 0; i < NTMPTAB && tmptab[i].off >= 0; i++) {
		if (tmptab[i].done)
			continue;
		if (tmptab[i].inreg == 1) {
			n = rfind(tmptab[i].reg, tmptab[i].cls);
			if (n) {
				n->kind = RKVAR;
				n->busy = 0;
			}
		}
		for (j = i + 1; j < NTMPTAB; j++) {
			if (tmptab[j].off < 0) {
				if (i + 1 == j) {
					tmptab[i].off = -1;
					return;
				}
				j--;
				tmptab[i] = tmptab[j];
				tmptab[j].off = -1;
				i--;
				break;
			}
		}
	}
}

/* a field: the address of the member is added to the address of the structure */
void
fixfld(NODE *p)
{
	register NODE *a, *m;
	register int ismember;

	if (p->in.op == FLD) {
		m = p->in.left;
		ismember = 1;
	} else {
		p->in.op = PLUS;
		a = p->in.left;
		m = a->in.left;
		ismember = 0;
	}
	if (p->in.op != FLD && a->in.op != UNARY AND)
		return;
	if (m->in.op != NAME || m->tn.rval < 0 || (SFISGLOBAL(m->in.sname->sflags)) != 0)
		return;
	m = clocal(m);
	if (m->in.op != UNARY MUL)
		return;
	if (!ismember) {
		m->in.op = FREE;
		a->in.op = FREE;
		p->in.type = INCREF(DECREF((unsigned)m->in.type));
		p->in.left = m->in.left;
	} else
		p->in.left = m;
}

/* a callback of the walk before the code is generated: members and addresses of names */
void
mapregs(NODE *p)
{
	register NODE *n, *m, *r;

	switch (p->in.op) {
	case SUBSR:
		fixfld(p);
		break;
	case STREF:
		fixfld(p);
		n = p->in.right;
		if (p->in.left->in.op == UNARY AND)
			p->in.left->in.type = p->in.type;
		if (n->in.op == NAME && (n->in.sname->sclass == MOS || n->in.sname->sclass == MOU)) {
			n->in.op = ICON;
			n->tn.lval = n->in.sname->soffset / SZCHAR;
			n->tn.rval = 0;
			n->in.sname = 0;
			n->in.type = INT;
		}
		n = foldadd(p);
		if (n != p) {
			p->in.type = n->in.type;
			p->in.op = n->in.op;
			p->in.sname = n->in.sname;
			p->in.left = n->in.left;
			p->in.right = n->in.right;
			p->tn.lval = n->tn.lval;
			p->tn.rval = n->tn.rval;
			n->in.op = FREE;
		}
		break;
	case UNARY AND:
		m = p->in.left;
		/* a store through the pointer changes the parameter in the frame: the register it came in is no copy from here on */
		if (m->in.op == NAME && m->in.sname && m->in.sname->sclass == PARAM)
			symuse(m->in.sname);
		if ((m->in.op == NAME && m->in.sname != 0 && (SFISGLOBAL(m->in.sname->sflags)) == 0 && m->tn.rval >= 0) ||
		    (m->in.op == OREG && m->tn.lval >= 0)) {
			m = clocal(m);
			if (m->in.op == UNARY MUL) {
				m->in.op = FREE;
				p->in.op = FREE;
				r = m->in.left;
				p->in.type = r->in.type;
				p->in.op = r->in.op;
				p->in.sname = r->in.sname;
				p->in.left = r->in.left;	/* left and right overlay lval and rval */
				p->in.right = r->in.right;
				p->tn.lval = r->tn.lval;
				p->tn.rval = r->tn.rval;
				r->in.op = FREE;
			}
		}
		break;
	}
}

/* the registers that hold the symbol are no longer valid */
void
symuse(struct sym *s)
{
	register struct rs *n, *next;

	for (n = rsuse; n; n = next) {
		next = n->next;
		if (s && s == n->sym) {
			if ((s == fpsym1 || s == fpsym2) && n->off != s->soffset)
				continue;
			/* a register in use has the old value: p = p->next (issue #824) */
			if (n->busy <= 0 || (n->kind != RKTEMP && n->cls != RCVBYTE && n->cls != RCVWORD && n->cls != RCVPAIR && n->cls != RCVFLOAT)) {
				n->off = 0;
				n->sym = 0;
			}
		}
	}
}

/* idle registers go back to the free list (flag 0: only the ones that hold no symbol) */
void
rfreeall(int flag)
{
	register struct rs *n;
	register struct rs *next;

	for (n = rsuse; n; n = next) {
		next = n->next;
		if (n->busy > 0 || n->kind == RKTEMP)
			continue;
		if (n->sym == 0 || flag != 0)
			rsreturn(n->cls, n->reg);
	}
}

/* the status node of the register reg of class cls on the use list */
struct rs *
rfind(int reg, int cls)
{
	register struct rs *n;

	for (n = rsuse; n; n = n->next)
		if (n->reg == reg && n->cls == cls)
			return n;
	return 0;
}

/* p1 now holds what p2 holds: copy the symbol and offset in the register file */
static void
rnassign(NODE *p1, NODE *p2)
{
	register struct rs *a, *b;

	if (p1->in.op != REG)
		return;
	a = rfind(p1->tn.rval, rclass(p1->in.type, p1->tn.rval));
	if (a == 0)
		return;
	switch (a->cls) {
	case RCVBYTE:
	case RCVWORD:
	case RCVPAIR:
	case RCVFLOAT:
		return;
	}
	if (a->kind == RKTEMP)
		return;
	if (p2->in.op == REG) {
		b = rfind(p2->tn.rval, rclass(p2->in.type, p2->tn.rval));
		if (b) {
			a->sym = b->sym;
			a->off = b->off;
		} else {
			a->sym = 0;
			a->off = 0;
		}
	} else {
		a->sym = p2->in.sname;
		a->off = p2->tn.lval;
	}
	a->flags &= ~RSCONST;
	a->busy = 0;
}

/* the register of the REG node p no longer holds anything known */
static void
rnnullp(NODE *p)
{
	register struct rs *n;

	if (p->in.op != REG)	/* the rval of a name is no register, that of an OREG is its base */
		return;
	n = rfind(p->tn.rval, rclass(p->in.type, p->tn.rval));
	if (n) {
		n->sym = 0;
		n->busy = 0;
		n->off = 0;
		n->flags &= ~RSCONST;
		n->kind = RKVAR;
	}
}

/* a call destroys r4 .. r7, rr4, rr6 */
static void
rnnullcall(void)
{
	rnnull(4, 4);
	rnnull(5, 4);
	rnnull(6, 4);
	rnnull(7, 4);
	rnnull(4, 5);
	rnnull(6, 5);
}

static void
rnnullall(void)
{
	register int i;

	for (i = R0; i <= R7; i++)
		rnnull(i, 4);
	for (i = R0; i <= R6; i += 2)
		rnnull(i, 5);
}

/* a structure was stored, perhaps over a variable that a register still holds: forget what is known of the
   registers (issue #760). Register variables and temporaries keep their names, what is in use stays in use */
void
rnforget(void)
{
	register struct rs *n;

	for (n = rsuse; n; n = n->next) {
		if (n->kind == RKTEMP || n->cls == RCVBYTE || n->cls == RCVWORD || n->cls == RCVPAIR || n->cls == RCVFLOAT)
			continue;
		n->sym = 0;
		n->off = 0;
		n->flags &= ~RSCONST;
	}
}

static void
rnnulll(int r)
{
	rnnull(r, 5);
	rnnull(r, 4);
	rnnull(r + 1, 4);
}

static void
rnnullw(int r)
{
	rnnull(r, 4);
}

static void
rnnull(int reg, int type)
{
	register struct rs *n;

	n = rfind(reg, rclass(type, reg));
	if (n) {
		n->sym = 0;
		n->busy = 0;
		n->off = 0;
		n->flags &= ~RSCONST;
		n->kind = RKVAR;
	}
}

char *regerr = "regfile: case %s can't free %s";	/* ZEUS 3.21 (the name is a guess) */

void
nxwork(NODE *p, int nx)
{
	register struct rs *n;
	register int r, t, i, m;
	int l;

	switch (nx) {
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 11:
	case 12:
	case 13:
	case 16:
	case 17:
	case 23:
		break;
	case 8:
	case 9:
		rnassign(getlr(p, 'L'), getlr(p, 'R'));
		break;
	case 10:
		rnassign(getlr(p, 'R'), getlr(p, '1'));
		break;
	case 14:
		rnassign(getlr(p, '1'), getlr(p, 'R'));
		break;
	case 15:
		rnassign(getlr(p, '1'), getlr(p, 'L'));
		break;
	case 18:
		rnnullw(getlr(p, '1')->tn.rval);
		break;
	case 19:
		rnnulll(getlr(p, '1')->tn.rval);
		break;
	case 20:
		rnnullp(getlr(p, '1'));
		break;
	case 21:
		rnnullw(getlr(p, '1')->tn.rval);
		rnnullw(getlr(p, '2')->tn.rval);
		break;
	case 22:
		rnnulll(getlr(p, '1')->tn.rval);
		rnnulll(getlr(p, '2')->tn.rval);
		break;
	case 24:
		rnnullt(getlr(p, 'L'), 4);
		break;
	case 25:
		rnnullt(getlr(p, 'L'), 5);
		break;
	case 26:
		rnnullp(getlr(p, 'L'));
		break;
	case 27:
		rnnullp(getlr(p, 'R'));
		break;
	case 28:
		rnnullp(getlr(p, 'L'));
		rnnullp(getlr(p, 'R'));
		break;
	case 29:
		rnnullt(getlr(p, 'R'), 4);
		rnnullt(getlr(p, 'L'), 4);
		break;
	case 30:
		rnnullw(getlr(p, '1')->tn.rval);
		rnnullt(getlr(p, 'L'), 4);
		break;
	case 31:
		rnnullp(getlr(p, '1'));
		rnnullp(getlr(p, 'L'));
		break;
	case 32:
		rnnullall();
		break;
	case 33:
		nsave = 0;
		if (!usable(p, 'R', 4)) {
			m = rmode;
			l = rlmode;
			rmode = 0;
			rlmode = 0;
			SAVEREGS("A4UW");
		}
		rnnullcall();
		break;
	case 35:		/* ZEUS 3.21 */
		rnnullcall();
		break;
	case 34:
		m = rmode;
		l = rlmode;
		rmode = 0;
		rlmode = 0;
		nsave = 0;
		SAVEREGS("A4UL");
		rnnullcall();
		break;
	case 36:		/* a bit field: the value was shifted in its own register */
		rnnullw(getlr(p, '1')->tn.rval);
		rnnullw(getlr(p, '2')->tn.rval);
		rnnullp(getlr(p, 'R'));
		break;
	case 37:		/* a pointer in memory: the sum was made in the register of the right side */
		rnnullt(getlr(p, 'L'), 5);
		rnnullp(getlr(p, 'R'));
		break;
	default:
		cerror("regfile: illegal register update case\n");
	}
}


/* the register that holds the symbol (and offset), marked busy; -1 if none */
int
symreg(struct sym *s, long off)
{
	register struct rs *n;
	register struct sym *f1, *f2;

	f1 = fpsym1;
	f2 = fpsym2;
	for (n = rsuse; n; n = n->next) {
		if (s == f1 || s == f2) {
			if (n->off == off)
				goto found;
			continue;
		}
		goto chk;
	hit:
		if (s == 0) {
		}
	found:
		n->busy++;
		return n->reg;
	chk:
		if (s == n->sym)
			goto hit;
	}
	return -1;
}

/* the register that can serve for the symbol; -1 if none */
int
regforsym(int reg, struct sym *s, int type, long off)
{
	register int r, cls;

	if (s->sclass == REGISTER) {
		cls = rclass(type, reg);
		r = getreg(cls, reg, RJAM, s);
		if (r == s->sbyte5)
			return r;
		rsreturn(cls, r);
		return -1;
	}
	if (s == fpsym1 || s == fpsym2)
		return symreg(s, off);
	if (type != (int)s->stype || type == STRTY || type == UNIONTY)	/* a register holds a member, never the structure */
		return -1;
	if (reg != -1 && reg != s->sbyte5)
		return -1;
	return symreg(s, 0L);
}

/* a name that lives in a register becomes REG, otherwise an OREG */
void
fixname(NODE *p)
{
	register int r;

	if (p->in.sname == 0)	/* a label, or a fixed address */
		return;
	r = (p->in.rall & MUSTDO) ? p->in.rall & ~MUSTDO : -1;
	r = regforsym(r, p->in.sname, p->in.type, p->in.sname->soffset / SZCHAR);
	if (r >= 0) {
		p->in.op = REG;
		p->tn.rval = r;
		p->tn.lval = 0;
	} else
		oregfix(p);
}

/* a NAME of an automatic variable or a parameter becomes an OREG off the frame pointer */
void
oregfix(NODE *p)
{
	if (p->in.sname == 0)
		return;
	if ((SFISGLOBAL(p->in.sname->sflags)) == 1)
		return;
	if (p->in.op == NAME && p->in.sname->sclass == STATIC)
		return;
	if (p->in.op == NAME && p->tn.rval < 0)
		return;
	p->in.op = OREG;
	p->tn.rval = FP;
	p->tn.lval = p->in.sname->soffset / SZCHAR;
	p->stn.stsize = 0;
	p->in.sname = p->in.sname->sclass == PARAM && ((SFISPMEM(p->in.sname->sflags)) == 1) ? fpsym2 : fpsym1;
}

/* the entry of regvar of the variable s, as rcmd() made it */
static int regvarno(struct sym *s)
{
	if (s->stype == FLOAT || s->stype == DOUBLE)
		return s->sbyte5 - 19 + NREGVW;
	return s->sbyte5 - 7;
}

/* command F: a register variable or a temporary is released */
void
fcmd(int n)
{
	register int i;
	register struct sym *s;

	if (n > 0) {
		s = mapn(n);
		i = regvarno(s);
	} else {
		i = findtemp(-n);
		if (i == -1)
			cerror("Can't find temp to be freed");
	}
	regvar[i].sym = 0;
	regvar[i].rtag = -1;
	regvar[i].rreg = -1;
	regvar[i].rtype = -1;
	if (n > 0)
		s->sclass = regvar[i].rcls;
	regvar[i].rcls = -1;
}

/* the register variables are given up at the end of a function (flag: put the classes back) */
void
regreset(int flag)
{
	register int i;
	register struct sym *s;

#ifdef SEG
	for (i = 0; i < 11; i++) {
#else
	for (i = 0; i < NREGVAR; i++) {
#endif
		s = regvar[i].sym;
		if (flag && s)
			s->sclass = regvar[i].rcls;
		regvar[i].sym = 0;
		regvar[i].rtag = -1;
		regvar[i].rreg = -1;
		regvar[i].rtype = -1;
	}
#ifdef SEG
	for (i = 8; i <= 13; i++)
#else
	for (i = R8; i <= R14; i++)
#endif
		if (rsuse)
			rsreturn(RCANY, i);
	for (i = F4; i <= F7; i++)
		if (rsuse)
			rsreturn(RCANY, i);
}

/* command R: a variable (b > 0: by its tag, else a temporary) is placed in register a */
void
rcmd(int a, int b, int type)
{
	register int i, r, got, tag, cls;
	register struct sym *s;
	register struct sym *old;
	int saved;
	struct rs *n;

	if (b > 0) {
		s = mapn(b);
		type = s->stype;
		tag = -1;
	} else {
		s = 0;
		tag = -b;
	}
	if (type == FLOAT || type == DOUBLE) {
		i = a + NREGVW;
		old = regvar[i].sym;
		regvar[i].sym = s;
		regvar[i].rtag = tag;
		regvar[i].rreg = r = a + 19;
		regvar[i].rtype = type;
		saved = regvar[i].rcls;
		regvar[i].rcls = s ? s->sclass : 0;
		if (b > 0)
			s->sbyte5 = r;
		if (r - 1 < maxreg)
			maxreg = r - 1;
	} else {
		old = regvar[a].sym;
		regvar[a].sym = s;
		regvar[a].rtag = tag;
		regvar[a].rreg = r = a + 7;
		regvar[a].rtype = type;
		saved = regvar[a].rcls;
		regvar[a].rcls = s ? s->sclass : 0;
		if (b > 0)
			s->sbyte5 = r;
		if (r - 1 < minreg)
			minreg = r - 1;
	}
	cls = rclass(type, r);
	got = getreg(cls, r, RJAM, s);
	if (got != r)
		cerror("rvplace: getreg got wrong register");
	n = rfind(got, cls);
	n->busy = 0;
	if (b > 0)
		s->sclass = 4;
	if (old && old != s)
		old->sclass = saved;
}

/* command S: a register variable or a temporary is stored in its memory place */
void
scmd(int n)
{
	register struct sym *s;
	register long off;
	register int j, t, reg;
	int tmp, i;

	if (n > 0) {
		s = mapn(n);
		t = s->stype;
		off = s->soffset;
		reg = s->sbyte5;
		i = regvarno(s);
		if (regvar[i].rcls != STATIC)
			off = off / SZCHAR;
		tmp = s->sclass;
		s->sclass = regvar[i].rcls;
	} else {
		j = findtemp(-n);
		if (j == -1)
			cerror("Can't find temp to be freed");
		t = regvar[j].rtype;
		s = 0;
		off = -n;
		reg = regvar[j].rreg;
	}
	printf("/* rvstore */\n");
#ifdef SEG
	if (ISPTR(t))
		t = LONG;
#endif
	switch (t) {
	case LONG:
	case ULONG:
		printf("\tldl\t");
		memname(s, off);
		printf(",rr%d\n", reg);
		break;
	case FLOAT:
		printf("\tflds\t");
		memname(s, off);
		printf(",f%d\n", reg - 16);
		break;
	case DOUBLE:
		printf("\tfldd\t");
		memname(s, off);
		printf(",f%d\n", reg - 16);
		break;
	default:
		printf("\tld\t");
		memname(s, off);
		printf(",r%d\n", reg);
	}
	if (s)
		s->sclass = tmp;
}

/* command T: a register variable or a temporary is loaded from its memory place */
void
tcmd(int n)
{
	register struct sym *s;
	register long off;
	register int t, j, reg;

	if (n > 0) {
		s = mapn(n);
		t = s->stype;
		off = s->soffset;
		if (s->sclass != STATIC)
			off = off / SZCHAR;
		reg = s->sbyte5;
	} else {
		j = findtemp(-n);
		if (j == -1)
			cerror("Can't find temp to be restored");
		t = regvar[j].rtype;
		s = 0;
		off = -n;
		reg = regvar[j].rreg;
	}
	printf("/* rvrestore */\n");
#ifdef SEG
	if (ISPTR(t))
		t = LONG;
#endif
	switch (t) {
	case LONG:
	case ULONG:
		printf("\tldl\t");
		printf("rr%d,", reg);
		memname(s, off);
		putchar('\n');
		break;
	case FLOAT:
		printf("\tflds\t");
		printf("f%d,", reg - 16);
		memname(s, off);
		putchar('\n');
		break;
	case DOUBLE:
		printf("\tfldd\t");
		printf("f%d,", reg - 16);
		memname(s, off);
		putchar('\n');
		break;
	default:
		printf("\tld\t");
		printf("r%d,", reg);
		memname(s, off);
		putchar('\n');
	}
}

/* the operand of a store or load of a register variable: a name or an address on the frame */
void
memname(struct sym *s, long off)
{

	if (s && (SFISGLOBAL(s->sflags)))
		printf("_%s", ascii + s->nameoff);
	else if (s && s->sclass == STATIC) {
		putchar('L');
		printf("%ld", off);
	} else {
#ifdef SEG
		printf("_stkseg+");
#endif
		printf("~L1+%ld(fp)", off);
	}
}

int
findtemp(int tag)
{
	register int i;

	for (i = 0; i < NREGVAR; i++)
		if (regvar[i].rtag == tag)
			return i;
	return -1;
}

/* the same for the operand p, when it is a register */
static void
rnnullt(NODE *p, int type)
{
	if (p->in.op == REG)
		rnnull(p->tn.rval, type);
}
