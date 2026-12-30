/*
 * beta2.c - gopt: the beta table (segment 4): every temporary and every alias class gets an entry; the operands of the
 * quads are renumbered to it. Written from /lib/gopt (no source known); names guessed.
 */
static char sccsid[] __attribute__((unused)) = "@[$]beta2.c\t1.5  01/07/83 13:38:14 Copr. 1981 Zilog Inc.";
#include "mfile2.h"


void betainit(void)
{
	struct quad *q;
	struct bt *t;
	int x, y, flag;
	int i;

	betatbl = (struct bt *)tabzalloc(0, 0, 5);
	maxtmp++;
	for (i = 0; i < maxtmp; i++)
		betanew(i);
	nbeta = maxtmp;
	for (q = qhead; q != 0; q = q->next) {
		if (q->c.b2 == OATEMP && ctpos[q->c.w4] == 1) {
			q = delquad(q);
			continue;
		}
		if (q->a.b2 == OATEMP)
			betaset(&q->a);
		if (q->b.b2 == OATEMP)
			betaset(&q->b);
		if (q->c.b2 == OATEMP)
			betaset(&q->c);
		flag = 0;
		switch (q->op) {
		case QADDR:
			flag = 1;
		/* fall through */
		case QINDEX:
			if (q->a.b2 == OABTEMP && betatbl[q->a.w4].isaddr) {
				if (q->b.b2 == OAICON || q->b.b2 == OALCON)
					flag = 1;
			}
		/* fall through */
		case QIDR:
		case QLOAD:
			if (q->a.b2 == OANAME) {
				x = almap(&q->a, q->op == QINDEX ? 3 : q->op);
				y = q->a.w4;
			} else if (q->a.b2 == OABTEMP) {
				x = betatbl[q->a.w4].alias;
				y = betatbl[q->a.w4].sym;
			} else
				continue;
			goto alloc;
		case QADDFLD:
		case QFIELD:
			if (q->a.b2 == OANAME) {
				x = almap(&q->a, q->op);
				y = q->a.w4;
			} else if (q->a.b2 == OABTEMP) {
				x = betatbl[q->a.w4].alias;
				y = betatbl[q->a.w4].sym;
			} else
				continue;
			if (q->a.b2 == OABTEMP && betatbl[q->a.w4].isaddr)
				flag = 1;
			goto alloc;
		case QCOPY:
			if (q->a.b2 != OANAME || !ISPTR(q->a.w0))
				continue;
			x = almap(&q->a, q->op);
			y = q->a.w4;
			goto alloc;
		default:
			if (q->a.b2 == OABTEMP && q->c.b2 == OATEMP) {
				x = betatbl[q->a.w4].alias;
				y = betatbl[q->a.w4].sym;
				goto alloc;
			}
			if (q->b.b2 != OABTEMP || q->c.b2 != OATEMP)
				continue;
			x = betatbl[q->b.w4].alias;
			y = betatbl[q->b.w4].sym;
		}
	alloc:
		t = (struct bt *)tabzalloc((int)sizeof(struct bt), 10, 5);
		t->alias = x;
		t->sym = y;
		t->tempno = q->c.w4;
		t->offset = -1;
		t->bopt = 0;
		t->lpopt = 0;
		t->isaddr = flag;
		t->ptrcopy = 0;
		t->fld = q->op == QFIELD;	/* also the place a bit field is stored in */
		q->c.b2 = OABTEMP;
		q->c.w4 = nbeta;
		nbeta++;
	}
	if (bdebug)
		betaprint();
	nbeta0 = nbeta;
}

void betaset(struct qa *a)
{
	int i;

	for (i = maxtmp; i < nbeta; i++)
		if (betatbl[i].tempno == a->w4) {
			a->b2 = OABTEMP;
			a->w4 = i;
			break;
		}
}

int betanew(int n)
{
	struct bt *t;

	t = (struct bt *)tabzalloc((int)sizeof(struct bt), 10, 5);
	t->bopt = 0;
	t->lpopt = 0;
	t->ptrcopy = 0;
	t->fld = 0;
	t->tempno = n;
	t->offset = -1;
	t->alias = 0;
	t->sym = 0;
	return 1;
}

void betaprint(void)
{
	int i;

	printf("BETA TABLE\n");
	for (i = 0; i < nbeta; i++) {
		printf("// (%d)", i);
		printf("variable = %s, ", ascii + symtab[betatbl[i].sym].nameoff);
		printf("aliaspos = %d, ", betatbl[i].alias);
		printf("tempno = %d, ", betatbl[i].tempno);
		if (!betatbl[i].bopt)
			printf("boptimize = FALSE\n");
		else
			printf("boptimize = TRUE\n");
	}
}

int isvarty(int x)
{
	if (x == 1 || x == 2 || x == 7)
		return 1;
	return 0;
}

int eqopnd(struct qa *a, struct qa *b)
{
	if (a->b2 == b->b2)
		if (a->w4 == b->w4)
			return 1;
	return 0;
}
