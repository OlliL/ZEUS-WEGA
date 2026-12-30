/*
 * wrtil2.c - gopt: the quads are made into trees again and written as the intermediate language. Written from /lib/gopt (no source
 * known); names guessed, the callees of other modules by the address (fnXXXX).
 */
static char sccsid[] = "@[$]wrtil2.c\t1.7  03/04/83 16:06:00 Copr. 1981 Zilog Inc.";
#include "mfile2.h"

#define islong(t)	((t) == LONG || (t) == ULONG)


static NODE *pend = 0;
static int flab = 9000;
static int place[MAXTEMP + 1];	/* the offset in the frame of each temporary; -1: none yet */
static int tmpoff = 0;
static int tmplive[NTMPTAB];	/* the temporaries in use (counttemp) */
static int nlive, ndone;

static int treeeq();
static void wrtree();

extern void tfree();
extern NODE *mkleaf();
extern void addrof(), asgfold(), cleartrees();
extern struct quad *qhead;
extern void prtcounts();
extern void cleartrees(), mktree();
/* the bytes of a shared value in the frame; an address has four for scc */
static int
tmpsize(t)
	int t;
{
	return zflag && ISPTR(t) ? 4 : szty(t) * 2;
}

/* the place in the frame of the temporary t; it may be used before its value is computed (a loop entered by a jump) */
static int
tplace(t, type)
	int t, type;
{
	if (place[t] < 0) {
		if (qflag > 2)
			printf("// assigning T%d to offset %d\n", t, tmpoff);
		place[t] = tmpoff;
		tmpoff += tmpsize(type);
	}
	return place[t];
}

/* forward declarations (the functions are in the order of the original) */
int tlfind();
void wrline();

static void freetemps();

/* the quads are written as trees in the intermediate language (names guessed, written from /lib/gopt) */
void
writeil()
{
	struct quad *q;
	NODE *p, *u, *v;
	int i;
	long pos = 0;
	struct sym *regsym[12];

	if (qflag > 1) {
		printf("// writeil : quads to be converted to trees - \n");
		prquads();
		prtcounts();
	}
	for (i = 0; i <= 11; i++)
		regsym[i] = 0;
	tmpoff = 0;
	nlive = 0;
	for (i = 0; i <= MAXTEMP; i++)
		place[i] = -1;
	for (q = qhead; q; q = q->next) {
		lineno = q->pos.line;
		switch (q->op) {
		case QSTART:
			printf("{%d\t%ld\t", nlabsave, frame0);
			pos = ftell(stdout);
			printf("0000\t%d\t\n", nparm);
			wrline(curproc);
			tfree(curproc);
			continue;
		case QEND:
			for (i = 1; i <= 11; i++)
				if (regsym[i] && ((SFISGLOBAL(regsym[i]->sflags)) || regsym[i]->sclass == STATIC))
					printf("S%d\t\n", SFSYMNO(regsym[i]->sflags));
			printf("}\n");
			fseek(stdout, pos, 0);
			printf("%04d", tmpoff);
			fseek(stdout, 0L, 2);
			continue;
		case QBLOCK:
			freetemps();
			printf("[%ld\t%d\t%d\t\n", constbl[q->a.w4], q->b.w4, q->c.w4);
			continue;
		case QEBLOCK:
			printf("]\n");
			continue;
		case QBBLOCK:
			freetemps();
			printf("#%d\t", q->a.w0);
			for (i = q->a.w4; i >= 0; i = edges[i].next) {
				printf("%d\t", edges[i].blk);
				deledge(&q->b.w4, edges[i].blk);
			}
			for (i = q->a.w4; i >= 0; i = edges[i].next)
				if (blks[edges[i].blk]->b.w4 < 0)
					printf("%d\t", edges[i].blk);
			printf("\n");
			continue;
		case QLABEL:
			freetemps();
			printf("L%d\t\n", q->a.w4);
			continue;
		case QJP:
			freetemps();
			printf("B%d\t\n", q->a.w4);
			continue;
		case QCTABLE:
			printf("C %d\t", q->a.w4);
			q = q->next;
			while (q->op == QCASEL) {
				printf("%d\t", q->a.w4);
				q = q->next;
			}
			printf("\n");
			continue;
		case QSPR:
			pend = 0;
			while (q = q->next, q->op != QEPR) {
				if (q->op != QPARV)
					mktree(q);
				else {
					if (q->a.b2 == OABTEMP) {
						q->a.b2 = OATEMP;
						q->a.w4 = betatbl[q->a.w4].tempno;
					}
					if (pend) {
						p = talloc();
						p->in.rall = 0;
						p->in.op = CM;
						p->in.left = pend;
						p->in.right = mkleaf(&q->a);
						if (q->f0) {
							v = talloc();
							v->in.rall = 0;
							v->in.op = STARG;
							v->in.type = q->a.w0;
							v->in.left = p->in.right;
							v->stn.stsize = q->b.w4;
							v->stn.stalign = q->c.w4;
							p->in.right = v;
						}
						pend = p;
					} else {
						pend = mkleaf(&q->a);
						if (q->f0) {
							if (qflag > 4)
								printf("// structure parameter... generating STARG node\n");
							p = talloc();
							p->in.rall = 0;
							p->in.op = STARG;
							p->in.type = q->a.w0;
							p->in.left = pend;
							p->stn.stsize = q->b.w4;
							p->stn.stalign = q->c.w4;
							pend = p;
						}
					}
				}
			}
			continue;
		case QSAVE:
			if (regsym[q->a.w4] == 0)
				continue;
			printf("S%d\t\n", SFSYMNO(regsym[q->a.w4]->sflags));
			regsym[q->a.w4] = 0;
			continue;
		case QREGISTER:
			if (q->a.w4 > 7)
				q->a.w4 -= 7;
			if (q->b.b2 == OANAME) {
				printf("R%d\t%d\t\n", q->a.w4, SFSYMNO(symtab[q->b.w4].sflags));
				regsym[q->a.w4] = symtab + q->b.w4;
			} else if (q->b.b2 == OASTEMP && betatbl[q->b.w4].offset < 0) {
				if (qflag > 2)
					printf("// assigning S%d to offset %d\n", q->a.w4, tmpoff);
				printf("R%d\t%d\t%d\t\n", q->a.w4, -tmpoff, q->b.w0);
				betatbl[q->b.w4].offset = tmpoff;
				tmpoff += tmpsize(q->b.w0);
			} else if (q->b.b2 == OASTEMP)
				printf("R%d\t%d\t%d\t\n", q->a.w4, -betatbl[q->b.w4].offset, q->b.w0);
			else {
				q->b.b2 = OATEMP;
				q->b.w4 = betatbl[q->b.w4].tempno;
				u = mkleaf(&q->b);
				*(ctpos + q->b.w4) += 1;
				printf("R%d\t%d\t%d\t\n", q->a.w4, -u->tn.temp, q->b.w0);
			}
			continue;
		case QRESTORE:
			if (q->b.b2 == OANAME)
				printf("T%d\t\n", SFSYMNO(symtab[q->b.w4].sflags));
			else if (q->b.b2 == OASTEMP && betatbl[q->b.w4].offset < 0) {
				if (qflag > 2)
					printf("// assigning S%d to offset %d\n", q->a.w4, tmpoff);
				printf("T%d\t\n", -tmpoff);
				betatbl[q->b.w4].offset = tmpoff;
				tmpoff += tmpsize(q->b.w0);
			} else if (q->b.b2 == OASTEMP)
				printf("T%d\t\n", -betatbl[q->b.w4].offset);
			else {
				q->b.b2 = OATEMP;
				q->b.w4 = betatbl[q->b.w4].tempno;
				u = mkleaf(&q->b);
				*(ctpos + q->b.w4) += 1;
				printf("T%d\t\n", -u->tn.temp);
			}
			continue;
		default:
			mktree(q);
			continue;
		}
	}
}

/* a quad is added to the tree (names guessed, written from /lib/gopt) */
void
mktree(q)
	struct quad *q;
{
	NODE *p, *n;
	NODE *l, *r, *t;
	int fl;

	if (qflag > 1) {
		printf("// mktree: adding quad to tree\n");
		prquad(q);
	}
	p = talloc();
	p->in.rall = 0;
	p->in.op = qdop[q->op];
	fl = 0;
	if (p->in.op == LDPLACE) {
		p->in.op = UNARY MUL;
		if (q->c.b2 == OABTEMP && q->a.b2 == OABTEMP)
			fl = betatbl[q->a.w4].ptrcopy;
		if (q->a.b2 == OASTEMP)		/* holds a value, as a variable: *(x ? p : q) = v */
			fl = 1;
	}
	if (q->op == QCOPY && q->a.b2 == OANAME && q->c.b2 == OABTEMP && ISPTR(q->a.w0))
		betatbl[q->c.w4].ptrcopy = 1;
	if (q->op == QCALL) {
		q->c = q->b;
		q->b.b2 = OANONE;
	}
	if (q->a.b2 == OABTEMP) {
		q->a.b2 = OATEMP;
		q->a.w4 = betatbl[q->a.w4].tempno;
	} else if (q->a.b2 == OASTEMP && betatbl[q->a.w4].offset < 0) {
		if (qflag > 2)
			printf("// assigning S%d to offset %d\n", q->a.w4, tmpoff);
		betatbl[q->a.w4].offset = tmpoff;
		tmpoff += tmpsize(q->a.w0);
	}
	if (q->b.b2 == OABTEMP) {
		q->b.b2 = OATEMP;
		q->b.w4 = betatbl[q->b.w4].tempno;
	} else if (q->b.b2 == OASTEMP && betatbl[q->b.w4].offset < 0) {
		if (qflag > 2)
			printf("// assigning S%d to offset %d\n", q->b.w4, tmpoff);
		betatbl[q->b.w4].offset = tmpoff;
		tmpoff += tmpsize(q->b.w0);
	}
	if (q->c.b2 == OABTEMP) {
		q->c.b2 = OATEMP;
		q->c.w4 = betatbl[q->c.w4].tempno;
	} else if (q->c.b2 == OASTEMP && betatbl[q->c.w4].offset < 0) {
		if (qflag > 2)
			printf("// assigning S%d to offset %d\n", q->c.w4, tmpoff);
		betatbl[q->c.w4].offset = tmpoff;
		tmpoff += tmpsize(q->c.w0);
	}
	if (p->in.op != DESC) {
		l = mkleaf(&q->a);
		r = q->b.b2 ? mkleaf(&q->b) : 0;
		p->in.left = l;
		if (p->in.op == UNARY MUL)
			p->in.left->tn.w6 = fl;
		p->in.right = r;
	}
	p->in.type = q->c.w0;
	switch (p->in.op) {
	case DESC:
		p->tn.lval = q->a.w4;
		p->tn.rval = q->b.w4;
		break;
	case CALL:
		if (pend == 0)
			p->in.op = p->in.op + 2;
		p->in.right = pend;
		pend = 0;
		addrof(p);
		break;
	case EQ:
		if (BTYPE(q->a.w0) == FLOAT || BTYPE(q->a.w0) == DOUBLE)
			p->in.op = FEQ;
		break;
	case NE:
		if (BTYPE(q->a.w0) == FLOAT || BTYPE(q->a.w0) == DOUBLE)
			p->in.op = FNE;
		break;
	case LT:
		if ((q->a.w0 <= ULONG && q->a.w0 >= UCHAR) || ISPTR(q->a.w0) || ISPTR(q->b.w0))
			p->in.op = ULT;
		else if (BTYPE(q->a.w0) == FLOAT || BTYPE(q->a.w0) == DOUBLE)
			p->in.op = FLT;
		break;
	case LE:
		if ((q->a.w0 <= ULONG && q->a.w0 >= UCHAR) || ISPTR(q->a.w0) || ISPTR(q->b.w0))
			p->in.op = ULE;
		else if (BTYPE(q->a.w0) == FLOAT || BTYPE(q->a.w0) == DOUBLE)
			p->in.op = FLE;
		break;
	case GT:
		if ((q->a.w0 <= ULONG && q->a.w0 >= UCHAR) || ISPTR(q->a.w0) || ISPTR(q->b.w0))
			p->in.op = UGT;
		else if (BTYPE(q->a.w0) == FLOAT || BTYPE(q->a.w0) == DOUBLE)
			p->in.op = FGT;
		break;
	case GE:
		if ((q->a.w0 <= ULONG && q->a.w0 >= UCHAR) || ISPTR(q->a.w0) || ISPTR(q->b.w0))
			p->in.op = UGE;
		else if (BTYPE(q->a.w0) == FLOAT || BTYPE(q->a.w0) == DOUBLE)
			p->in.op = FGE;
		break;
	case MINUS:
		if (q->a.b2 == OAICON && q->a.w4 == 0) {
			p->in.op = UNARY MINUS;
			p->in.left->in.op = FREE;
			p->in.left = p->in.right;
		}
		break;
	case SWTCH:
		n = talloc();
		n->in.rall = 0;
		n->in.op = CM;
		n->in.left = p->in.right;
		n->in.right = mkleaf(&q->c);
		p->in.right = n;
		break;
	case STASG:
		p->stn.stsize = q->b.w0;
		p->stn.stalign = q->b.w4;
		p->in.right = p->in.left;
		p->in.left = mkleaf(&q->c);
		if (p->in.left->in.op == NAME && ISPTR(p->in.left->in.type))	/* the structure itself, not its address */
			p->in.left->in.type = DECREF(p->in.left->in.type);
		else if (p->in.left->in.op == UNARY MUL && !needustar(p)) {	/* the pointer lies there: the structure behind it */
			n = talloc();
			n->in.rall = 0;
			n->in.op = UNARY MUL;
			n->in.type = DECREF(p->in.left->in.type);
			n->in.left = p->in.left;
			p->in.left = n;
		}
		break;
	case ASSIGN:
		p->in.right = p->in.left;
		p->in.left = mkleaf(&q->c);
		asgfold(&p);
		break;
	case CBRANCH:
		cleartrees();
		break;
	}
	if (!asgop(p->in.op) && (q->c.b2 == OASTEMP || q->c.b2 == OATEMP && p->in.op != SWTCH && (ctpos[q->c.w4]-- > 2 || place[q->c.w4] >= 0))) {
		t = talloc();
		t->in.rall = 0;
		t->in.op = ASSIGN;
		t->in.type = p->in.type;
		t->in.right = p;
		p = mkleaf(&q->c);
		if (q->c.b2 == OATEMP)
			*(ctpos + q->c.w4) += 1;
		else
			*(ctneg + q->c.w4) += 1;
		t->in.left = p;
		asgfold(&t);
		wrline(t);
		tfree(t->in.right);
		t->in.op = FREE;
		return;
	}
	if (q->c.b2 == OATEMP && !asgop(p->in.op) && p->in.op != SWTCH) {
		p->in.rall = q->c.w4;
		return;
	}
	if (q->op == QCOPY) {
		if (q->a.b2 == OANAME && q->c.b2 == OATEMP)
			p->tn.w6 = 1;
	} else if (asgop(p->in.op) && q->c.b2 != OASTEMP && needustar(p)) {
		t = talloc();
		t->in.rall = 0;
		t->in.op = UNARY MUL;
		t->in.left = p->in.left;
		t->in.type = DECREF(p->in.left->in.type);
		p->in.type = t->in.type;
		p->in.left = t;
	}
	if (p->in.op == STASG) {
		t = talloc();
		t->in.rall = 0;
		t->in.left = p;
		t->in.op = UNARY MUL;
		t->in.type = p->in.type;
		wrline(t);
		t->in.op = FREE;
	} else
		wrline(p);
	if (p->in.left->in.op != TEMP || !asgop(p->in.op))
		tfree(p);
	else {
		tfree(p->in.right);
		p->in.op = FREE;
	}
}

/* a name that is not a pointer: its address is taken */
void
addrof(p)
	NODE *p;
{
	NODE *q;

	if (p->in.left->in.op == NAME && !ISPTR(p->in.left->in.type)) {
		q = talloc();
		q->in.rall = 0;
		q->in.op = UNARY AND;
		q->in.left = p->in.left;
		q->in.type = INCREF(p->in.left->in.type);
		p->in.left = q;
	}
}

/* does the tree below p need a star */
int
needustar(p)
	NODE *p;
{
	NODE *q;

	if (p->in.left->in.op == TEMP)
		return 1;
	for (q = p->in.left; q->in.op == UNARY MUL; q = q->in.left)
		;
	if (qflag > 4)
		printf("// needustar: q->su = %d\n", q->tn.w6);
	if (q->in.op == TEMP && q->tn.w6 == 0 || optype(q->in.op) != LTYPE && q->in.op != FLD)
		return 1;
	return 0;
}

/* the leaf node of an operand of a quad */
NODE *
mkleaf(a)
	struct qa *a;
{
	static int ftot = 0;
	static int fflag = 1;
	NODE *q, *r;
	int *d;
	static long pos1;	/* of the first constant (fflag) */
	long pos2, pos3;

	switch (a->b2) {
	case OANAME:
		q = talloc();
		q->in.rall = 0;
		q->in.op = NAME;
		q->in.sname = symtab + a->w4;
		q->in.type = a->w0;
		q->tn.lval = 0;
		q->tn.rval = a->w4;
		break;
	case OALABEL:
		q = talloc();
		q->in.rall = 0;
		q->in.op = NAME;
		q->in.type = a->w0;
		q->tn.rval = -a->w4;
		q->tn.lval = 0;
		break;
	case OAICON:
		q = talloc();
		q->in.rall = 0;
		q->in.op = ICON;
		q->in.type = a->w0;
		q->tn.lval = a->w4;
		break;
	case OALCON:
		q = talloc();
		q->in.rall = 0;
		q->in.op = ICON;
		q->in.type = a->w0;
		q->tn.lval = constbl[a->w4];
		break;
	case OAFCON:
		q = talloc();
		q->in.rall = 0;
		q->in.op = FCON;
		q->in.type = a->w0;
		if (fconsttbl[a->w4].rv == 0) {
			d = (int *)&fconsttbl[a->w4].d;
			fseek(dfile, 0L, 2);
			if (fflag) {
				pos1 = ftell(dfile);
				fprintf(dfile, "0000000\t\n");
				fflag = 0;
			}
			pos2 = ftell(dfile);
			fprintf(dfile, "L%d: \n\t.word\t%%%x\n\t.word\t%%%x\n\t.word\t%%%x\n\t.word\t%%%x\n", flab, d[0], d[1], d[2], d[3]);
			pos3 = ftell(dfile);
			fseek(dfile, pos1, 0);
			ftot += pos3 - pos2;
			fprintf(dfile, "%07.7d", ftot);
			fconsttbl[a->w4].rv = -flab;
			flab++;
		}
		q->tn.rval = fconsttbl[a->w4].rv;
		q->tn.lval = 0;
		break;
	case OASTEMP:
		q = talloc();
		q->in.rall = 0;
		q->in.op = TEMP;
		q->in.type = a->w0;
		q->tn.rval = a->w4;
		q->tn.lval = --ctneg[a->w4];
		if (tlfind(a))
			q->tn.lval = -q->tn.lval;
		q->tn.temp = betatbl[a->w4].offset;
		break;
	case OATEMP:
		for (r = node; r <= &node[TREESZ - 1]; ++r) {
			if (r->in.rall == a->w4 && r->in.op != FREE) {
				if (qflag > 4)
					printf("matched temp %d with op %d\n", a->w4, r->in.op);
				*(ctpos + a->w4) -= 1;
				if (r->in.op == TEMP) {
					q = talloc();
					*q = *r;
					q->tn.lval = ctpos[a->w4];
					r->tn.lval = ctpos[a->w4];
					r = q;
				} else
					r->in.rall = 0;
				return r;
			}
		}
		q = talloc();
		q->in.rall = a->w4;
		q->in.op = TEMP;
		q->in.type = a->w0;
		q->tn.rval = a->w4;
		q->tn.lval = --ctpos[a->w4];
		q->tn.temp = tplace(a->w4, q->in.type);
		break;
	default:
		cerror("cannot recreate tree (%d, %d)", a->b2, a->w4);
	}
	return q;
}

/* is the operand in the list of the temporaries that have to be kept */
int
tlfind(a)
	struct qa *a;
{
	int i;

	for (i = 0; i < ntl; i++)
		if (a->w4 == tl[i])
			return 1;
	return 0;
}

/* the trees that hold a temporary with a count are written (assignments to the temporaries), the others are checked */
void
cleartrees()
{
	NODE *p, *n1, *n2;

	for (p = node; p <= &node[TREESZ - 1]; ++p) {
		if (p->in.op != FREE && p->in.op != TEMP && p->in.rall > 0 && ctpos[p->in.rall] > 0) {
			if (qflag > 2)
				printf("cleartrees: emitting tree\n");
			n1 = talloc();
			n1->in.rall = 0;
			n1->in.op = ASSIGN;
			n1->in.type = p->in.type;
			n1->in.right = p;
			n2 = talloc();
			n2->in.rall = 0;
			n2->in.op = TEMP;
			n2->in.type = n1->in.type;
			n2->tn.rval = p->in.rall;
			n2->tn.lval = ctpos[p->in.rall];
			n1->in.left = n2;
			n2->tn.temp = tplace(p->in.rall, n2->in.type);
			n2->in.rall = p->in.rall;
			wrline(n1);
			tfree(n1->in.right);
			n1->in.op = FREE;
		}
	}
}

/* between two statements: the nodes of the temporaries that have no more uses */
static void
freetemps()
{
	NODE *p;

	cleartrees();
	for (p = node; p <= &node[TREESZ - 1]; ++p)
		if (p->in.op == TEMP && (p->in.rall <= 0 || ctpos[p->in.rall] <= 0))
			p->in.op = FREE;
}

/* the temporary at the place key of the frame is written, last: with no more uses. codgen keeps the ones in use in a table of NTMPTAB entries, a finished one up to the
   end of the line, and has no way back when it is full; this pass has one: cc goes on without it */
static void
counttemp(key, last)
	int key, last;
{
	register int i;

	for (i = 0; i < nlive && tmplive[i] != key; i++)
		;
	if (i == nlive) {
		if (nlive + ndone >= NTMPTAB - 1)
			cerror("too many temporaries in use");
		tmplive[nlive++] = key;
	}
	if (last) {
		tmplive[i] = tmplive[--nlive];
		ndone++;
	}
}

/* the line and the tree */
void
wrline(p)
	NODE *p;
{
	if (p->in.op != FREE) {
		putchar('.');
		printf("%d\t%s\n", lineno, ftitle);
		ndone = 0;
		wrtree(p);
	}
}

/* the tree in the form of the intermediate language */
static void
wrtree(p)
	register NODE *p;
{
	register int kind;

	kind = optype(p->in.op);
	printf("%d\t", p->in.op);
	if (kind == LTYPE) {
		printf("%ld", p->tn.lval);
		putchar('\t');
	}
	if (kind != BITYPE) {
		if (p->in.op == ICON)
			printf("0\t");
		else if (p->in.op == NAME && p->tn.rval >= 0)
			printf("%d\t", SFSYMNO(p->in.sname->sflags));
		else if (p->in.op == TEMP)
			printf("%d\t", p->tn.temp);
		/* rval overlays in.right: the original prints the segment word of the node it points to (node[] is in its
		   segment 8: 0x8800); the link of today puts node[] elsewhere (issue #350) */
		else if (kind != LTYPE && p->in.right >= node && p->in.right < &node[TREESZ])
			printf("%d\t", -30720);
		else
			printf("%d\t", p->tn.rval);
	}
	if (p->in.op == TEMP) {
		printf("%d\t", p->tn.temp);
		counttemp(p->tn.temp, p->tn.lval == 0);
	}
	printf("%0.2o\t", p->in.type);
	switch (p->in.op) {
	case STCALL:
	case UNARY STCALL:
		printf("%ld", p->in.left->in.sname->ssize);
		printf("\t%d\t\n", p->tn.w6 << 3);
		break;
	case STASG:
	case STARG:
		printf("%d", p->stn.stsize << 3);
		printf("\t%d\t\n", p->stn.stalign << 3);
		break;
	default:
		putchar('\n');
	}
	if (kind != LTYPE)
		wrtree(p->in.left);
	if (kind == BITYPE)
		wrtree(p->in.right);
}

/* are the two trees equal */
static int
treeeq(p, q)
	register NODE *p, *q;
{
	register int op;

	op = p->in.op;
	if (op != q->in.op)
		return 0;
	switch (optype(op)) {
	case LTYPE:
		return p->tn.rval == q->tn.rval && (p->in.op == TEMP || p->tn.lval == q->tn.lval);
	case BITYPE:
		if (!treeeq(p->in.right, q->in.right))
			return 0;
	case UTYPE:
		return treeeq(p->in.left, q->in.left);
	}
}

/* x = x op y becomes x op= y */
void
asgfold(pp)
	NODE **pp;
{
	int op;
	NODE *l, *rl, *p, *a, *b;

	p = *pp;
	op = p->in.right->in.op;
	l = p->in.left;
	/* x = (int) (x * i): the product of two ints is long; as x *= i it needs no conversion */
	if (op == SCONV && l->in.op != FLD && p->in.right->in.type == l->in.type) {
		rl = p->in.right->in.left;
		if (rl->in.op == MUL && islong(rl->in.type) && !islong(l->in.type) && treeeq(l, rl->in.left)) {
			p->in.right->in.op = FREE;
			p->in.right = rl;
			op = MUL;
		}
	}
	if (op == PLUS || op == MINUS || op == MUL || op == DIV) {
		rl = p->in.right->in.left;
		if (treeeq(l, rl)) {
			for (a = l, b = rl; a->in.op == UNARY MUL && b->in.op == UNARY MUL; a = a->in.left, b = b->in.left)
				;
			if (a->in.op == TEMP && b->in.op == TEMP && a->tn.w6)	/* for needustar() */
				b->tn.w6 = a->tn.w6;
			p->in.op = FREE;
			if (l != rl)	/* a bit field: both sides are one node */
				l->in.op = FREE;
			p = p->in.right;
			p->in.op = p->in.op + 1;
			*pp = p;
		}
	}
}

/* the counts of the temporaries (debug) */
void
prtcounts()
{
	int i;

	printf("// TEMP COUNTS: temp number, temp count, stmp count\n\n");
	for (i = 0; i <= MAXTEMP; i++)
		if (ctpos[i] || ctneg[i])
			printf("// (%d)\t%d\t%d\n", i, ctpos[i], ctneg[i]);
}
