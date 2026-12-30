/*
 * quads2.c - gopt: the quadruples (tree rewriting before them, the list of quads, the tables of constants). Written from /lib/gopt
 * (no source known); names guessed, the callees of other modules by the address (fnXXXX).
 */
static char sccsid[] __attribute__((unused)) = "@[$]quads2.c\t1.8  03/04/83 16:00:29 Copr. 1981 Zilog Inc.";
#include "mfile2.h"
static void asgsimp(NODE *p);
/* host: asgsimp as a function of fwalk (the original passes asgsimp itself) */
static void asgsimp4(NODE *p, int down, int *down1, int *down2)
{
	(void)down; (void)down1; (void)down2;
	asgsimp(p);
}
static void asgop2(NODE *p);
static void fldincr(NODE *p);
static int isload(int t);
static void incaddr(struct qa *v, struct qa *a);
static void fold2(NODE *p);
static void fold1(NODE *p);

int ntl = 0, ctmpoff = 0, nctmp = 0, nctmpuses = 0, nest = 0;

extern char *symtab0;
extern struct ctent ctmp[];

static void fold2(NODE *p), asgop2(NODE *p);

extern int tmpno;
extern int nest;

/*
 * the quads of a tree (names guessed, written from /lib/gopt): the operands of the node become operand structures p1, p2, p3
 * (p3: the result), the quad of the operator is added; the trees of the operands are freed
 */
void genquads(NODE *p)
{
	struct qa s1, s2, s3;
	struct qa *p1, *p2, *p3;
	struct qa s4, s5;
	struct quad *q;
	int kind;
	int star;	/* the structure lies where the left side points to */
	NODE rcopy, lcopy;

	p1 = &s1;
	p2 = &s2;
	p3 = &s3;
	if (eflag > 4)
		fwalk(p, pr, 0);
	if (qflag > 4)
		printf("// genquads op =%d\n", p->in.op);
	nest++;
	star = 0;
	kind = optype(p->in.op);
	if (kind == LTYPE)
		goto done;
	if ((p->in.op == INCR || p->in.op == DECR) && p->in.left->in.op == FLD)
		fldincr(p);
	if (p->in.op == CALL || p->in.op == STCALL || p->in.op == UNARY CALL || p->in.op == UNARY STCALL)
		fold1(p);
	else if (p->in.op == ASSIGN || p->in.op == STASG) {
		star = p->in.op == STASG && p->in.left->in.op == UNARY MUL;
		fold2(p);
	}
	else if (asgop(p->in.op))
		asgop2(p);
	genquads(p->in.left);
	if (kind == BITYPE && p->in.op != SWTCH) {
		if (p->in.op == CALL || p->in.op == STCALL) {
			if (p->in.right->in.op == CM)
				cmwalk(p->in.right);
			else {
				genquads(p->in.right);
				addquad(QSPR, 0L, 0L, 0L);
				if (p->in.right->in.op == STARG) {
					*p1 = *operand(p->in.right->in.left);
					p2->w0 = INT;
					p2->b2 = OAICON;
					p2->w4 = p->in.right->stn.stsize;
					p3->w0 = INT;
					p3->b2 = OAICON;
					p3->w4 = p->in.right->stn.stalign;
					q = addquad(QPARV, p1, p2, p3);
					q->f0 = 1;
				} else {
					*p1 = *operand(p->in.right);
					addquad(QPARV, p1, 0L, 0L);
				}
			}
			addquad(QEPR, 0L, 0L, 0L);
			tfree(p->in.right);
		} else
			genquads(p->in.right);
	}
	p3->w0 = p->in.type;
	p3->b2 = OANONE;
	p3->w4 = 0;
	*p1 = *operand(p->in.left);
	if (kind == BITYPE && p->in.op != SWTCH)
		*p2 = *operand(p->in.right);
	else
		p2 = 0;
	switch (p->in.op) {
	case CALL: case UNARY CALL: case STCALL: case UNARY STCALL:
		p2 = &s2;
		p2->w0 = 0;
		p2->b2 = OANAME;
		p2->w4 = 0;
		if (nest != 1) {
			p3->b2 = OATEMP;
			p3->w4 = nexttmp++;
		}
		break;
	case ASSIGN:
		*p3 = *p1;
		*p1 = *p2;
		p2 = 0;
		break;
	case CM:
		*p1 = *p2;
		p1 = 0;
		break;
	case UNARY MINUS:
		p2 = &s2;
		*p2 = *p1;
		p1->b2 = OAICON;
		p1->w4 = 0;
		p->in.op = 8;
		p3->b2 = OATEMP;
		p3->w4 = nexttmp++;
		break;
	case INCR:
		if (p1->b2 != OATEMP) {
			p3->b2 = OATEMP;
			p3->w4 = nexttmp++;
			q = addquad(QCOPY, p1, 0L, p3);
			if (nest != 1)
				q->f0 = 1;
			s4 = *p3;
		} else
			s4 = *p1;
		incaddr(p1, &s5);
		p3->b2 = OATEMP;
		p3->w4 = nexttmp++;
		addquad(QADD, p1, p2, p3);
		*p2 = *p3;
		*p3 = s5;
		*p1 = *p2;
		addquad(QSTORE, p1, 0L, p3);
		*p3 = s4;
		goto tail;
	case DECR:
		if (p1->b2 != OATEMP) {
			p3->b2 = OATEMP;
			p3->w4 = nexttmp++;
			q = addquad(QCOPY, p1, 0L, p3);
			if (nest != 1)
				q->f0 = 1;
			s4 = *p3;
		} else
			s4 = *p1;
		incaddr(p1, &s5);
		p3->b2 = OATEMP;
		p3->w4 = nexttmp++;
		addquad(QSUB, p1, p2, p3);
		*p2 = *p3;
		*p3 = s5;
		*p1 = *p2;
		addquad(QSTORE, p1, 0L, p3);
		*p3 = s4;
		goto tail;
	case STASG:
		if (star && p1->b2 == OANAME) {		/* a name would be the structure itself */
			p3->b2 = OATEMP;
			p3->w0 = p1->w0;
			p3->w4 = nexttmp++;
			addquad(QCOPY, p1, 0L, p3);
			*p1 = *p3;
		}
		*p3 = *p1;
		p3->w0 = p->in.type;
		*p1 = *p2;
		p2->b2 = OAICON;
		p2->w0 = p->stn.stsize;
		p2->w4 = p->stn.stalign;
		break;
	case STARG:
		goto done;
	case RET:
	case CBRANCH:
		break;
	case SWTCH:
		p2 = &s2;
		*p2 = *operand(p->in.right->in.left);
		*p3 = *operand(p->in.right->in.right);
		break;
	case STLOAD:
		p->in.op = LDPLACE;
		if (p1->b2 == OATEMP && !isload(p1->w4)) {	/* *++q->p = v: the place is the value itself */
			*p3 = *p1;
			goto tail;
		}
		/* FALLTHROUGH */
	default:
		p3->b2 = OATEMP;
		p3->w4 = nexttmp++;
		if (asgop(p->in.op)) {
			addquad(qop[p->in.op - 1], p1, p2, p3);
			if (p->in.op == ASG MUL && (p3->w0 == LONG || p3->w0 == ULONG) && p1->w0 != LONG && p1->w0 != ULONG) {
				*p2 = *p3;	/* the product of two ints is long */
				p3->w0 = p1->w0;
				p3->w4 = nexttmp++;
				addquad(QCONV, p2, 0, p3);
			}
			*p2 = *p3;
			*p3 = *p1;
			*p1 = *p2;
			p2 = 0;
			if (!ISPTR(p3->w0) && p3->b2 == OATEMP)
				p3->w4 -= 1;
		}
	}
	if (qop[p->in.op] == QCALL)
		addquad(qop[p->in.op], p1, p3, p2);
	else
		addquad(qop[p->in.op], p1, p2, p3);
	if (p->in.op == SWTCH) {
		p->in.right->in.right->in.op = FREE;
		p->in.right->in.left->in.op = FREE;
	}
tail:
	lcopy = *p->in.left;
	p->in.left->in.op = FREE;
	if (kind == BITYPE) {
		rcopy = *p->in.right;
		p->in.right->in.op = FREE;
	}
	if (p3 && p3->b2 == OATEMP) {
		if (p->in.op == ASSIGN)
			*p = rcopy;
		else if (asgop(p->in.op) && p->in.op != INCR && p->in.op != DECR && p->in.op != RETURN && p->in.op != CAST && p->in.op != STASG) {
			if (p1->b2 == OATEMP) {
				p->in.op = TMPS;
				p->tn.rval = p1->w4;
			} else
				*p = lcopy;
		} else {
			p->in.op = TMPS;
			p->tn.rval = p3->w4;
		}
	} else if (asgop(p->in.op) || p->in.op == INCR || p->in.op == DECR) {
		p->in.op = p3->b2 == OATEMP ? TEMP : NAME;
		p->tn.rval = p3->w4;
		p->in.type = p3->w0;
		p->in.sname = symtab + p->tn.rval;
	}
done:
	nest--;
}

/* x++: the place a of the value v, which was just read, for the store */
static void incaddr(struct qa *v, struct qa *a)
{
	struct qa p;

	*a = *v;
	if (v->b2 != OATEMP)
		return;
	if (qtail->op != QIDR || qtail->c.w4 != v->w4) {
		a->w4 -= 1;
		return;
	}
	if (qtail->a.b2 == OATEMP) {
		a->w4 = qtail->a.w4;
		return;
	}
	p = qtail->a;			/* through a variable, as (*p)++: loaded for the store */
	a->w4 = nexttmp++;
	addquad(QLOAD, &p, 0L, a);
}

/* f++ of a bit field: f += 1, as a value (f += 1) - 1 */
static void fldincr(NODE *p)
{
	NODE *t;
	int op;

	op = p->in.op;
	if (nest != 1) {
		t = talloc();
		ncopy(t, p);
		p->in.op = op == INCR ? MINUS : PLUS;
		p->in.left = t;
		p->in.right = tcopy(t->in.right);
		p = t;
	}
	p->in.op = op == INCR ? ASG PLUS : ASG MINUS;
}

/* U& of a NAME under a node: drop the U& */
static void fold1(NODE *p)
{
	NODE *q;

	if (p->in.left->in.op == UNARY AND && p->in.left->in.left->in.op == NAME) {
		q = p->in.left;
		p->in.left = q->in.left;
		q->in.op = FREE;
	}
}

/* the stars on the left side are dropped; a node of an address calculation is dropped */
static void fold2(NODE *p)
{
	NODE *q;

	if (p->in.op == STASG && p->in.left->in.op == UNARY MUL) {	/* a structure: the address is an operand of its own */
		q = p->in.left;
		p->in.left = q->in.left;
		q->in.op = FREE;
		return;
	}
	for (q = p->in.left; q->in.op == UNARY MUL; q = q->in.left)
		q->in.op = LDPLACE;
	if (q->in.op == SUBSR || q->in.op == STREF || q->in.op == PLUS || q->in.op == MINUS) {
		q = p->in.left;
		p->in.left = q->in.left;
		q->in.op = FREE;
	} else if (p->in.left->in.op == LDPLACE)
		p->in.left->in.op = STLOAD;
}

/* is the temporary the value of a variable, or read through it only (**p); then the place is loaded */
static int
isload(int t)
{
	struct quad *q;

	for (q = qhead; q; q = q->next)
		if ((q->op == QLOAD || q->op == QIDR) && q->c.b2 == OATEMP && q->c.w4 == t) {
			if (q->a.b2 != OATEMP)
				return 1;
			t = q->a.w4;
			q = qhead;
		}
	return 0;
}

/* x op= y: x = x op y, the left side copied */
static void asgop2(NODE *p)
{
	NODE *t;
	int op;
	NODE *q;

	op = p->in.op;
	if (op == ASG PLUS || op == ASG MINUS || op == ASG OR || op == ASG AND ||
	    ((p->in.left->in.op == FLD || p->in.left->in.op == UNARY MUL) && asgop(op) && op != INCR && op != DECR && op != RETURN && op != CAST && op != STASG)) {
		q = t = talloc();
		ncopy(q, p);
		p->in.op = ASSIGN;
		t->in.op = t->in.op - 1;
		t->in.left = tcopy(p->in.left);
		fwalk(t->in.left, asgsimp4, 0);	/* the original passes asgsimp and no down: asgsimp() does not use it */
		if (op == ASG MUL && (t->in.type == LONG || t->in.type == ULONG) && p->in.left->in.type != LONG && p->in.left->in.type != ULONG) {	/* the product is long */
			p->in.type = p->in.left->in.type;
			t = mknode(SCONV, t, 0, p->in.type);
		}
		p->in.right = t;
		fold2(p);
	}
}

/* the right side of an assignment operator goes into the node */
static void asgsimp(NODE *p)
{
	NODE *q;

	if (asgop(p->in.op)) {
		q = p->in.left;
		tfree(p->in.right);
		p->in.op = FREE;
		*p = *q;
	}
}

/* the arguments of a call: a comma list is walked, each argument becomes a quad */
void cmwalk(NODE *p)
{
	struct quad *q;
	struct qa s1, s2;
	struct qa *r, *p1, *p2;

	p1 = &s1;
	p2 = &s2;
	if (p->in.op == CM) {
		cmwalk(p->in.right);
		cmwalk(p->in.left);
		if (p->in.left->in.op != CM) {
			addquad(QSPR, 0L, 0L, 0L);
			if (p->in.left->in.op == STARG) {
				r = operand(p->in.left->in.left);
				p1->w0 = INT;
				p1->b2 = OAICON;
				p1->w4 = p->in.left->stn.stsize;
				p2->w0 = INT;
				p2->b2 = OAICON;
				p2->w4 = p->in.left->stn.stalign;
				q = addquad(QPARV, r, p1, p2);
				q->f0 = 1;
			} else {
				r = operand(p->in.left);
				addquad(QPARV, r, 0L, 0L);
			}
		}
		if (p->in.right->in.op == STARG) {
			r = operand(p->in.right->in.left);
			p1->w0 = INT;
			p1->b2 = OAICON;
			p1->w4 = p->in.right->stn.stsize;
			p2->w0 = INT;
			p2->b2 = OAICON;
			p2->w4 = p->in.right->stn.stalign;
			q = addquad(QPARV, r, p1, p2);
			q->f0 = 1;
		} else {
			r = operand(p->in.right);
			addquad(QPARV, r, 0L, 0L);
		}
		if (0)
			goto e1;
	} else {
e1:
		if (optype(p->in.op) != LTYPE)
			genquads(p);
	}
}

/* the operand of a quad for a leaf */
struct qa *operand(NODE *p)
{
	static struct qa opnd;
	struct qa a, b, c;
	int i;

	if (0)
		p = 0;	/* dead: its store of p at the entry is left (the original) */
	switch (p->in.op) {
	case NAME:
		if (p->tn.rval >= 0) {
			opnd.b2 = OANAME;
			opnd.w4 = p->in.sname - symtab;
		nmt:
			opnd.w0 = p->in.type;
			break;
		}
		opnd.b2 = OALABEL;
		opnd.w4 = -p->tn.rval;
		goto nmt;
	case ICON:
		if (p->in.type == DOUBLE || p->in.type == FLOAT) {	/* the 0 of map(): x != 0 */
			opnd.b2 = OAFCON;
			opnd.w4 = dconstlook((double)p->tn.lval);
			opnd.w0 = p->in.type;
			break;
		}
		if (p->tn.lval < 0x7fff && p->tn.lval > -0x7fff) {
			opnd.b2 = OAICON;
			opnd.w4 = p->tn.lval;
		} else {
			opnd.b2 = OALCON;
			opnd.w4 = constlook(p->tn.lval);
		}
		opnd.w0 = p->in.type;
		break;
	case FCON:
		opnd.b2 = OAFCON;
		opnd.w0 = p->in.type;
		opnd.w4 = fconstlook(p);
		break;
	case TEMP:
		opnd.b2 = OASTEMP;
		if (p->in.rall)
			opnd.w4 = p->tn.w6;
		else if ((i = tlookup(p->tn.rval)) >= 0)
			opnd.w4 = ctmp[i].b;
		else {
			opnd.w4 = p->tn.rval + ctmpoff;
			if (nctmp >= 100)
				cerror("exceeded ctmp_no limit\n");
			ctmp[nctmp].a = p->tn.rval;
			ctmp[nctmp].b = opnd.w4;
			nctmp++;
		}
		opnd.w0 = p->in.type;
		if (p->tn.lval < 0)
			tl[ntl++] = opnd.w4;
		if (maxtmp < opnd.w4)
			maxtmp = opnd.w4;
		nctmpuses++;
		break;
	case TMPS:
		opnd.b2 = OATEMP;
		opnd.w0 = p->in.type;
		opnd.w4 = p->tn.rval;
		break;
	case DESC:
		a.b2 = OAICON;
		a.w4 = (int)p->tn.lval;	/* in.left of the original: the same word of the leaf */
		a.w0 = INT;
		b.b2 = OAICON;
		b.w4 = p->tn.rval;
		b.w0 = INT;
		c.b2 = OATEMP;
		c.w4 = nexttmp++;
		c.w0 = p->in.type;
		addquad(QDESC, &a, &b, &c);
		opnd = c;
		break;
	}
	return &opnd;
}

/* the index of x in the table of the temporaries, or -1 */
int tlookup(int x)
{
	int i;

	for (i = 0; i < nctmp; i++)
		if (ctmp[i].a == x)
			return i;
	return -1;
}

/* the index of x in the table of the long constants (entered when not there) */
int constlook(long x)
{
	int i;

	for (i = 0; i < nconst; i++)
		if (constbl[i] == x)
			break;
	if (i == nconst)
		constbl[nconst++] = x;
	if (nconst >= 512)
		cerror("out of space in constbl\n");
	return i;
}

/* the index of the floating constant of p in the table (read from the data file when not there) */
int fconstlook(NODE *p)
{
	int i;
	int *q;
	int got;

	for (i = 0; i < nfconst; i++)
		if (fconsttbl[i].rv == p->tn.rval)
			break;
	if (i == nfconst) {
		fconsttbl[i].rv = p->tn.rval;
		q = fconsttbl[nfconst].d;
		nfconst++;
		fseek(dfile, p->tn.lval, 0);	/* in.left of the original: lval of the leaf */
		got = fscanf(dfile, "\t.word\t%%%x\n\t.word\t%%%x\n\t.word\t%%%x\n\t.word\t%%%x\n", (unsigned *)q, (unsigned *)q + 1, (unsigned *)q + 2, (unsigned *)q + 3);
		(void)got;
	}
	if (nfconst >= 200)
		cerror("out of space in fconstbl\n");
	return i;
}

/* the index of the double constant x in the table (entered when not there; name guessed) */
int dconstlook(double x)
{
	int i;

	for (i = 0; i < nfconst; i++)
		if (fcget(i) == x)
			break;
	if (i == nfconst) {
		fconsttbl[i].rv = 0;
		fcput(nfconst, x);
		nfconst++;
	}
	if (nfconst >= 200)
		cerror("out of space in fconstbl\n");
	return i;
}

/* a new quad at the end of the list (op, the operands a, b, c; 0: none) */
struct quad *addquad(int op, struct qa *a, struct qa *b, struct qa *c)
{
	struct quad *q;

	if (qfree) {
		q = qfree;
		qfree = qfree->next;
	} else {
		q = (struct quad *)tabzalloc((int)sizeof(struct quad), 30, 1);
		if (q == 0)	/* the original: 0x7F00FFFF, the -1 of the segment calls */
			return 0;
	}
	normop(a);
	normop(b);
	normop(c);
	q->op = op;
	q->f7 = 0;
	q->f4 = 0;
	q->f6 = 0;
	q->f5 = 0;
	q->f0 = 0;
	if (c == 0) {
		q->c.b2 = OANONE;
		q->c.w0 = 0;
	} else
		q->c = *c;
	q->c.fl = 0;
	if (a == 0) {
		q->a.b2 = OANONE;
		q->a.w0 = 0;
	} else
		q->a = *a;
	if (b == 0) {
		q->b.b2 = OANONE;
		q->b.w0 = 0;
	} else
		q->b = *b;
	q->pos = curpos;
	q->next = 0;
	if (qtail)
		qtail->next = q;
	qtail = q;
	if (q->op == QJP || q->op == QJPC || q->op == QCEND)
		lastq = q;
	if (qflag > 1) {
		printf("// in addquad -- ");
		prquad(q);
	}
	return q;
}

/* a new quad behind the quad where (0: at the head of the list) */
struct quad *insertquad(int op, struct qa *a, struct qa *b, struct qa *c, struct quad *where)
{
	struct quad *q;

	if (qfree) {
		q = qfree;
		qfree = qfree->next;
	} else
		q = (struct quad *)tabzalloc((int)sizeof(struct quad), 30, 1);
	if (op != QREGISTER && op != QRESTORE && op != QSAVE && op != QBBLOCK) {
		normop(a);
		normop(b);
		normop(c);
	}
	q->op = op;
	q->f0 = 0;
	q->f7 = 0;
	q->f4 = 0;
	q->f6 = 0;
	q->f5 = 0;
	if (c == 0) {
		q->c.b2 = OANONE;
		q->c.w0 = 0;
	} else
		q->c = *c;
	q->c.fl = 0;
	if (a == 0) {
		q->a.b2 = OANONE;
		q->a.w0 = 0;
	} else
		q->a = *a;
	if (b == 0) {
		q->b.b2 = OANONE;
		q->b.w0 = 0;
	} else
		q->b = *b;
	q->pos = curpos;
	if (where) {
		q->next = where->next;
		where->next = q;
	} else {
		q->next = qhead;
		qhead = q;
	}
	if (qflag > 2) {
		printf("in insertquad -- ");
		prquad(q);
	}
	return q;
}

/* take a quad out of the list (to the free list); the operands are given back */
struct quad *delquad(struct quad *q)
{
	struct quad *p, *prev = 0;

	if (qflag) {
		printf("// removquad : quad = \n");
		prquad(q);
	}
	if (q->op != QBBLOCK) {
		denorm(&q->a);
		denorm(&q->b);
		denorm(&q->c);
	}
	for (p = qhead; p != q; p = p->next)
		prev = p;
	prev->next = q->next;
	q->next = qfree;
	qfree = q;
	return prev;
}

/* a quad behind the quad b (it leaves its place); the quad in front of its old place */
struct quad *movequad(struct quad *a, struct quad *b)
{
	struct quad *p, *prev = 0;

	for (p = qhead; p != a; p = p->next)
		prev = p;
	prev->next = a->next;
	a->next = b->next;
	b->next = a;
	return prev;
}

/* the quads up to the next QBBLOCK or QEND are taken out */
void delrun(struct quad *q)
{
	struct quad *r;

	r = q->next;
	delquad(q);
	while (r->op != QBBLOCK) {
		if (r->op == QEND)
			return;
		q = r;
		r = q->next;
		delquad(q);
	}
}

/* the use of a temporary of an operand is counted */
void normop(struct qa *a)
{
	int w;

	if (a == 0)
		return;
	if (a->b2 == OATEMP)
		w = a->w4;
	else if (a->b2 == OASTEMP)
		w = -a->w4;
	else if (a->b2 == OABTEMP)
		w = betatbl[a->w4].tempno;
	else
		return;
	if (w > 1000 || w < -1000) {
		cerror("compiler error - out of space in temp_cnt");
		return;
	}
	if (w > 0)
		*(ctpos + w) += 1;
	else
		*(ctneg + -w) += 1;
}

void denorm(struct qa *a)
{
	if (a->b2 == OATEMP)
		*(ctpos + a->w4) -= 1;
	else if (a->b2 == OABTEMP)
		*(ctpos + betatbl[a->w4].tempno) -= 1;
	else if (a->b2 == OASTEMP)
		*(ctneg + a->w4) -= 1;
}

/*
 * the conditional operators (?: && ||) and the comma operator are made into jumps; f and t are the labels of the context
 * (0: none); 1 is returned when the tree has changed (names guessed, written from /lib/gopt)
 */
int map(NODE *p, int f, int t)
{
	register int op, kind, res;
	int a, b;

	if (eflag > 4) {
		printf("// map: f = %d, t = %d, p =\n", f, t);
		fwalk(p, pr, 0);
	}
	op = p->in.op;
	kind = optype(op);
	a = 0;
	b = 0;
	if (kind == LTYPE)
		return 0;
	if (kind == UTYPE) {
		if (op == NOT) {
			res = map(p->in.left, t, f);
			if (p->in.left->in.op == FREE)
				p->in.op = FREE;
			if (eflag > 4) {
				printf("// map: FREE NOT\n");
				fwalk(p, pr, 0);
			}
			return res;
		}
		return map(p->in.left, f, t);
	}
	switch (op) {
	case COMOP: {
		NODE *q;

		dotree(p->in.left);
		q = p->in.right;
		ncopy(p, p->in.right);
		q->in.op = FREE;
		return 1;
	}
	case ANDAND:
	case OROR: {
		NODE *n, *n2, *t1, *x;
		int  lab;
		NODE *c, *y;

		if (f == 0) {
			t1 = mktemp2(INT);
			t1->tn.lval = 3;
			if (logop(p->in.left->in.op)) {
				if (p->in.left->in.type == INT)
					n = mknode(ASSIGN, t1, p->in.left, INT);
				else {
					n = mknode(SCONV, p->in.left, 0L, INT);
					n = mknode(ASSIGN, t1, n, INT);
				}
			} else {
				c = bcon(0);
				n = mknode(NE, p->in.left, c, INT);
				n->in.right->in.type = n->in.left->in.type;
				n = mknode(ASSIGN, t1, n, INT);
			}
			n2 = tcopy(t1);
			dotree(n);
			lab = newtmpno();
			x = mknode(NOT, 0L, 0L, INT);
			c = bcon(lab);
			n = mknode(CBRANCH, x, c, 0L);
			t1 = n2;
			t1->tn.lval = 2;
			if (op == OROR) {
				y = c = talloc();
				ncopy(y, t1);
				x->in.left = c;
			} else
				ncopy(x, t1);
			n2 = tcopy(n->in.left);
			dotree(n);
			x = talloc();
			if (logop(p->in.right->in.op)) {
				if (p->in.right->in.type == INT)
					n = mknode(ASSIGN, x, p->in.right, INT);
				else {
					n = mknode(SCONV, p->in.right, 0L, INT);
					n = mknode(ASSIGN, x, n, INT);
				}
			} else {
				c = bcon(0);
				n = mknode(NE, p->in.right, c, INT);
				n->in.right->in.type = n->in.left->in.type;
				n = mknode(ASSIGN, x, n, INT);
			}
			if (op == OROR)
				ncopy(x, n2->in.left);
			else
				ncopy(x, n2);
			x->tn.lval = 1;
			n2 = tcopy(n->in.left);
			dotree(n);
			labquad(lab);
			ncopy(p, n2);
			p->in.left = 0;
			return 1;
		}
		if (op == OROR) {
			lab = (long)t == 0 ? newtmpno() : t;
			if (p->in.left->in.op == NOT) {
				x = p->in.left->in.left;
				p->in.left->in.op = FREE;
			} else
				x = mknode(NOT, p->in.left, 0L, INT);
			c = bcon(lab);
			n = mknode(CBRANCH, x, c, 0L);
			n->in.right->tn.rval = 0;
			dotree(n);
			if ((long)f == 0) {
				x = mknode(NOT, p->in.right, 0L, INT);
				c = bcon(t);
				n = mknode(CBRANCH, x, c, 0L);
				n->in.right->tn.rval = 0;
				dotree(n);
			} else if ((long)t == 0) {
				c = bcon(f);
				n = mknode(CBRANCH, p->in.right, c, 0L);
				n->in.right->tn.rval = 0;
				dotree(n);
				labquad(lab);
			} else
				cerror("map - OROR");
		} else {
			lab = (long)f == 0 ? newtmpno() : f;
			c = bcon(lab);
			n = mknode(CBRANCH, p->in.left, c, 0L);
			n->in.right->tn.rval = 0;
			dotree(n);
			if ((long)f == 0) {
				x = mknode(NOT, p->in.right, 0L, INT);
				c = bcon(t);
				n = mknode(CBRANCH, x, c, 0L);
				n->in.right->tn.rval = 0;
				dotree(n);
				labquad(lab);
			} else if ((long)t == 0) {
				c = bcon(f);
				n = mknode(CBRANCH, p->in.right, c, 0L);
				n->in.right->tn.rval = 0;
				dotree(n);
			} else
				cerror("map - ANDAND");
		}
		p->in.op = FREE;
		return 0;
	}
	case QUEST: {
		int x1, x2;
		NODE *n, *cp, *c;

		x1 = newtmpno();
		x2 = newtmpno();
		c = bcon(x1);
		n = mknode(CBRANCH, p->in.left, c, INT);
		dotree(n);
		n = mktemp2(p->in.right->in.left->in.type);
		n->tn.lval = 2;
		n = mknode(ASSIGN, n, p->in.right->in.left, p->in.right->in.left->in.type);
		cp = tcopy(n->in.left);
		dotree(n);
		jmpquad(x2);
		labquad(x1);
		n = talloc();
		n = mknode(ASSIGN, n, p->in.right->in.right, p->in.right->in.right->in.type);
		ncopy(n->in.left, cp);
		n->in.left->tn.lval = 1;
		cp = tcopy(n->in.left);
		dotree(n);
		labquad(x2);
		p->in.right->in.op = FREE;
		ncopy(p, cp);
		p->in.left = 0;
		return 1;
	}
	case CBRANCH:
		a = (int)p->in.right->tn.lval;	/* in.left of the original: lval of the leaf */
		b = p->in.right->tn.rval;
		break;
	}
	return map(p->in.left, a, b) || map(p->in.right, a, b);
}

/* a new node (names guessed) */
NODE *mknode(int op, NODE *l, NODE *r, int type)
{
	register NODE *p;

	p = talloc();
	p->tn.rval = 0;
	p->in.rall = 0;
	p->tn.w6 = 0;
	p->in.sname = 0;
	p->tn.temp = 0;
	p->in.op = op;
	p->in.left = l;
	p->in.right = r;
	p->in.type = type;
	return p;
}

/* an integer constant */
NODE *bcon(int v)
{
	register NODE *p;

	p = mknode(ICON, 0L, 0L, INT);
	p->tn.lval = v;
	p->tn.rval = 0;
	return p;
}

/* a temporary */
NODE *mktemp2(int type)
{
	register NODE *p;

	p = mknode(TEMP, 0L, 0L, type);
	p->tn.w6 = nctmpuses ? ++maxtmp : 0;
	p->in.rall = -1;
	nctmpuses++;
	ctmpoff++;
	return p;
}

int newtmpno(void)
{
	return tmpno++;
}

/* the quad QLABEL for the number x */
struct quad *labquad(int x)
{
	struct qa s;
	struct qa *p;

	p = &s;
	p->b2 = OAICON;
	p->w0 = INT;
	p->w4 = x;
	return addquad(QLABEL, p, 0L, 0L);
}

struct quad *jmpquad(int x)
{
	struct qa s;
	struct qa *p;

	p = &s;
	p->b2 = OAICON;
	p->w0 = INT;
	p->w4 = x;
	return addquad(QJP, p, 0L, 0L);
}

/* the tree mapped again and again; a comma node without a left side disappears */
void mapall(NODE *p)
{
	while (map(p, 0, 0))
		;
	if (p->in.op == CBRANCH && p->in.left->in.op == FREE) {
		p->in.right->in.op = FREE;
		p->in.op = FREE;
	}
}

int tmpno = 25000;
