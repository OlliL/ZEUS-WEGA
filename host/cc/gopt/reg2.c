/*
 * reg2.c - gopt: the registers for the variables of a function (-O3, -O5). Written new for 3.3: the register allocation of the
 * original lost loads and saves at the labels.
 */
static char sccsid[] __attribute__((unused)) = "@[$]reg2.c\t3.3 ZEUS/WEGA";
#include "mfile2.h"

extern struct quad *qhead;
extern char *priv;

/*
 * The registers r8 .. r14 and f4 .. f7 for the variables and the temporaries of the loops (issue #818).
 *
 * codgen knows a register variable from the command R (QREGISTER) to the next label, which ends all of them; T (QRESTORE) loads
 * it, S (QSAVE) stores it and leaves it in its register, F (QFREE) ends it. So the function is taken as REGIONS: the quads from one label
 * to the next. A variable has in a region one register or none, from its first quad to its last. What differs between the two sides of a
 * jump is put right at the jump: the old variable is saved when its value is still needed, the new one is loaded.
 * Only private variables (findpriv) come into question: no call, no pointer and no signal reaches them.
 */
#define NCOL	12	/* 1 .. 7: r8 .. r14, 8 .. 11: f4 .. f7 */
#define MAXCAND	100
#define MAXREGN	400
#define MAXLP	100

#define UMENT	1	/* the bits of a variable in a region: it is named */
#define UGEN	2	/* read before it is set */
#define ULIVE	4	/* its value on entry is needed */
#define USET	8	/* set */

struct cand {
	int	kind, no;	/* OANAME: symtab[no]; OASTEMP: the temporary no */
	unsigned type;
	int	size;		/* 1, 2: r8 .. r14 and pairs; 0: a floating register */
	int	color;		/* the register it has, 0: none yet */
	int	set;		/* it is changed */
	int	bad;
	char	*u;		/* the bits, for each region */
	char	*x;		/* for each exit: it is set before it */
};
struct exit {			/* a way out of a region */
	struct quad *before;	/* saves and loads come behind this quad */
	struct quad *jump;	/* the jump, 0: into the next region */
	int	from, to;
	int	kind;		/* 0: the only way, 1: another way goes on, 2: a switch */
};
struct span { int lo, hi; };	/* a loop: the regions lo .. hi */

static int tysize(unsigned t);

static struct cand *cands;
static int ncand;
static struct exit *exits;
static int nexit;
static struct span *spans;
static int nspan;
static struct quad **heads;	/* the first quad of each region: the loads come behind it */
static int nregn;
static char *bind[NCOL];	/* bind[c][r]: the variable (its number + 1) in the register c in the region r */
static char *hload[NCOL];	/* it is loaded at the head of the region */

/* the operands of the quad q are no operands: the edges of a block, its number */
static int noopnds(struct quad *q)
{
	return q->op == QBBLOCK || q->op == QBLOCK || q->op == QEBLOCK;
}

/* the candidate the operand p names, 0: none */
static struct cand *findcand(struct qa *p, int enter)
{
	struct cand *c;
	unsigned t;
	int size;

	if (p->b2 == OANAME) {
		if (!priv[p->w4])
			return 0;
		t = symtab[p->w4].stype;
	} else if (p->b2 == OASTEMP)
		t = p->w0;
	else
		return 0;
	for (c = cands; c < &cands[ncand]; c++)
		if (c->no == p->w4 && c->kind == p->b2) {
			if (c->kind == OASTEMP && tysize(t) != tysize(c->type))
				c->bad = 1;
			return c;
		}
	if (!enter || (size = tysize(t)) < 0 || ncand >= MAXCAND)
		return 0;
	c = &cands[ncand++];
	c->kind = p->b2;
	c->no = p->w4;
	c->type = t;
	c->size = size;
	c->color = c->set = c->bad = 0;
	return c;
}

/* the registers a value of the type t takes: 1, 2 (a pair), 0 a floating one, -1: it can be in none (r8 .. r14 have no bytes) */
static int tysize(unsigned t)
{
	if (ISPTR(t))
		return zflag ? 2 : 1;
	switch (t) {
	case INT:
	case UNSIGNED:
	case SHORT:
	case USHORT:
	case ENUMTY:
	case MOETY:
		return 1;
	case LONG:
	case ULONG:
		return 2;
	case FLOAT:
	case DOUBLE:
		return 0;
	}
	return -1;
}

static int regnof(int lab)
{
	int i;

	for (i = 0; i < nregn; i++)
		if (heads[i]->op == QLABEL && heads[i]->a.w4 == lab)
			return i;
	return -1;
}

static int addexit(struct quad *before, struct quad *jump, int from, int to, int kind)
{
	struct exit *e;

	if (to < 0 || !tabavail(14, 9))
		return 0;
	tabzalloc((int)sizeof(struct exit), 14, 9);
	e = &exits[nexit++];
	e->before = before;
	e->jump = jump;
	e->from = from;
	e->to = to;
	e->kind = kind;
	return 1;
}

/* the regions and the ways between them; 0: too many, or a jump to an unknown label */
static int findregions(void)
{
	struct quad *q, *prev, *last, *sw;
	int r, dead;

	nregn = nexit = 0;
	heads = (struct quad **)tabzalloc(MAXREGN * (int)sizeof(struct quad *), MAXREGN * 4, 9);
	for (q = qhead; q->next != 0 && (q->next->op == QBLOCK || q->next->op == QBBLOCK); q = q->next)
		;
	heads[nregn++] = q;
	for (; q != 0; q = q->next)
		if (q->op == QLABEL) {
			if (nregn >= MAXREGN)
				return 0;
			heads[nregn++] = q;
		}
	exits = (struct exit *)tabzalloc(0, 0, 9);
	r = 0;
	dead = 0;
	sw = 0;
	last = prev = heads[0];
	for (q = prev->next; q != 0; prev = q, q = q->next) {
		switch (q->op) {
		case QBLOCK:
		case QEBLOCK:
		case QBBLOCK:
			continue;
		case QLABEL:
			r++;
			if (!dead)
				addexit(last, (struct quad *)0, r - 1, r, 0);
			dead = 0;
			break;
		case QJP:
			if (!dead && !addexit(prev, q, r, regnof(q->a.w4), 0))
				return 0;
			dead = 1;
			break;
		case QJPC:
			if (!addexit(prev, q, r, regnof(q->b.w4), 1))
				return 0;
			break;
		case QCASE:
		case QCTABLE:
			if (sw == 0)
				sw = prev;
			break;
		case QCASEL:
			if (!addexit(sw, q, r, regnof(q->a.w4), 2))
				return 0;
			break;
		case QCEND:
			sw = 0;
			dead = 1;
			break;
		}
		last = q;
	}
	return 1;
}

/* the operand p of a quad in the region r is read (set: written) */
static void mention(struct qa *p, int r, int set)
{
	struct cand *c;

	c = findcand(p, 0);
	if (c == 0)
		return;
	if (set)
		c->set = 1;
	if (!set && !(c->u[r] & USET))
		c->u[r] |= UGEN;
	if (set)
		c->u[r] |= USET;
	c->u[r] |= UMENT;
}

/* the candidates that are set in the region r before its exit i */
static void markexit(int i, int r)
{
	struct cand *c;

	for (c = cands; c < &cands[ncand]; c++)
		c->x[i] = (c->u[r] & USET) != 0;
}

/* what every region does to the candidates, and where their values are needed */
static void findlive(void)
{
	struct quad *q;
	struct cand *c;
	struct exit *e;
	int r, i, again, n, dead;

	for (q = qhead; q != 0; q = q->next) {
		if (noopnds(q))
			continue;
		findcand(&q->a, 1);
		findcand(&q->b, 1);
		findcand(&q->c, 1);
	}
	/* the tables must fit into the rest of the segment: else fewer candidates */
	while (ncand > 0 && ((n = nregn + nexit + 4) > 20000 ||
	    (long)ncand * n + 2L * NCOL * (nregn + 2) + (MAXLP + 1) * 4 > 60000L ||
	    !tabavail((unsigned)(ncand * n + 2 * NCOL * (nregn + 2) + (MAXLP + 1) * 4), 9)))
		ncand--;
	for (c = cands; c < &cands[ncand]; c++) {
		c->u = tabzalloc(nregn, nregn, 9);
		c->x = tabzalloc(nexit + 1, nexit + 1, 9);
	}
	r = i = dead = 0;
	for (q = heads[0]; q != 0; q = q->next) {
		if (q->op == QLABEL && q != heads[0]) {
			for (; i < nexit && exits[i].from == r; i++)
				markexit(i, r);
			r++;
			dead = 0;
		}
		if (q->op == QADDR || dead || noopnds(q))
			continue;
		mention(&q->a, r, 0);
		if (q->op == QCALL)
			mention(&q->b, r, 1);
		else {
			mention(&q->b, r, 0);
			mention(&q->c, r, 1);
		}
		for (; i < nexit && exits[i].jump == q; i++)
			markexit(i, r);
		dead = q->op == QJP;
	}
	for (c = cands; c < &cands[ncand]; c++) {
		for (r = 0; r < nregn; r++)
			if (c->u[r] & UGEN)
				c->u[r] |= ULIVE;
		again = 1;
		while (again) {
			again = 0;
			for (n = nexit; --n >= 0; ) {
				e = &exits[n];
				if ((c->u[e->to] & ULIVE) && !(c->u[e->from] & ULIVE) && !c->x[n]) {
					c->u[e->from] |= ULIVE;
					again = 1;
				}
			}
		}
	}
}

/* the loops: the regions between a jump back and its label, the small ones first; at last the whole function */
static void findspans(void)
{
	struct exit *e;
	struct span *s, *t, x;
	int i;

	spans = (struct span *)tabzalloc((MAXLP + 1) * (int)sizeof(struct span), (MAXLP + 1) * 4, 9);
	nspan = 0;
	for (e = exits; e < &exits[nexit]; e++) {
		if (e->to > e->from)
			continue;
		for (s = spans; s < &spans[nspan]; s++)
			if (s->lo == e->to)
				break;
		if (s == &spans[nspan]) {
			if (nspan >= MAXLP)
				continue;
			nspan++;
			s->lo = e->to;
			s->hi = e->from;
		} else if (e->from > s->hi)
			s->hi = e->from;
	}
	for (i = 1; i < nspan; i++)
		for (s = &spans[i]; s > spans; s--) {
			t = s - 1;
			if (t->hi - t->lo <= s->hi - s->lo)
				break;
			x = *t;
			*t = *s;
			*s = x;
		}
	spans[nspan].lo = 0;
	spans[nspan++].hi = nregn - 1;
}

/* how often the candidate c is used in the span s, a loop in it counts eight times */
static long weight(struct cand *c, struct span *s)
{
	struct quad *q;
	struct span *t;
	long n, w;
	int r;

	n = 0;
	for (r = s->lo; r <= s->hi; r++) {
		if (!(c->u[r] & UMENT))
			continue;
		w = 0;
		for (q = heads[r]->next; q != 0 && q->op != QLABEL; q = q->next)
			if (!noopnds(q))
				w += (q->a.b2 == c->kind && q->a.w4 == c->no) + (q->b.b2 == c->kind && q->b.w4 == c->no) + (q->c.b2 == c->kind && q->c.w4 == c->no);
		for (t = spans; t < &spans[nspan - 1]; t++)
			if (t != s && t->lo >= s->lo && t->hi <= s->hi && r >= t->lo && r <= t->hi && w < 100000L)
				w *= 8;
		n += w;
	}
	return n;
}

/* the candidate c gets the register k in the span s; 0: it is taken there */
static int place(struct cand *c, int k, struct span *s)
{
	int r, id, pass;

	id = c - cands + 1;
	for (pass = 0; pass < 2; pass++)
		for (r = s->lo; r <= s->hi; r++) {
			if (!(c->u[r] & (UMENT|ULIVE)) || bind[k][r] == id)
				continue;
			if (pass) {
				bind[k][r] = id;
				if (c->size == 2)
					bind[k + 1][r] = -1;
			} else if (bind[k][r] || (c->size == 2 && bind[k + 1][r]))
				return 0;
		}
	c->color = k;
	return 1;
}

/* the registers for the candidates in the span s, the one with the most uses first */
static void colorspan(struct span *s, int flag)
{
	struct cand *c, *best;
	long w[MAXCAND], max;
	int i, k, lo, step;

	for (i = 0; i < ncand; i++) {
		c = &cands[i];
		w[i] = 0;
		if (c->bad)
			continue;
		if (c->kind == OASTEMP) {	/* it has no place it could be saved in: all its life or nothing */
			for (k = 0; k < nregn; k++)
				if ((k < s->lo || k > s->hi) && (c->u[k] & (UMENT|ULIVE)))
					break;
			if (k < nregn)
				continue;
		}
		w[i] = weight(c, s);
	}
	for (;;) {
		max = flag ? 3 : 2;	/* a load and a save beside the loop, or the save of the register itself */
		best = 0;
		for (i = 0; i < ncand; i++)
			if (w[i] > max) {
				max = w[i];
				best = &cands[i];
			}
		if (best == 0)
			return;
		c = best;
		w[c - cands] = 0;
		if (c->color) {
			place(c, c->color, s);
			continue;
		}
		if (c->size == 0) {
			k = 11;
			lo = 8;
		} else {
			k = c->size == 2 ? 5 : zflag ? 6 : 7;
			lo = 1;
		}
		step = c->size == 2 ? 2 : 1;
		for (; k >= lo; k -= step)
			if (place(c, k, s))
				break;
	}
}

static struct quad *regquad(int op, int k, struct cand *c, struct quad *p)
{
	struct qa a, b;

	a.b2 = OAICON;
	a.w4 = k;
	a.w0 = INT;
	b.b2 = c->kind;
	b.w4 = c->no;
	b.w0 = c->type;
	return insertquad(op, &a, &b, (struct qa *)0, p);
}

/* the way e can load the candidate c into the register k */
static int canload(struct exit *e, int k, struct cand *c)
{
	if (e->kind == 0)
		return 1;
	return e->kind == 1 && bind[k][e->from] == 0 && (c->size != 2 || bind[k + 1][e->from] == 0);
}

/* the quads: a register is made known in every region, saves and loads stand at the ways between them */
static void putregs(void)
{
	struct exit *e;
	struct cand *c;
	struct quad *p;
	int k, r, id, n;

	for (k = 1; k < NCOL; k++)
		for (r = 0; r < nregn; r++) {
			if ((id = bind[k][r]) <= 0)
				continue;
			if (r == 0)
				hload[k][r] = 1;
			for (e = exits; e < &exits[nexit]; e++)
				if (e->to == r && bind[k][e->from] != id && !canload(e, k, &cands[id - 1]))
					hload[k][r] = 1;
		}
	for (n = nexit; --n >= 0; ) {
		e = &exits[n];
		p = e->before;
		for (k = 1; k < NCOL; k++) {
			if ((id = bind[k][e->from]) <= 0)
				continue;
			c = &cands[id - 1];
			if (c->set && c->kind == OANAME && (c->u[e->to] & ULIVE) && (bind[k][e->to] != id || hload[k][e->to]))
				p = regquad(QSAVE, k, c, p);
		}
		if (e->kind == 0)	/* the registers are free for the loads */
			for (k = 1; k < NCOL; k++)
				if ((id = bind[k][e->from]) > 0 && bind[k][e->to] != id)
					p = regquad(QFREE, k, &cands[id - 1], p);
		for (k = 1; k < NCOL; k++) {
			if ((id = bind[k][e->to]) <= 0 || bind[k][e->from] == id || hload[k][e->to])
				continue;
			c = &cands[id - 1];
			if (!(c->u[e->to] & ULIVE) || c->kind != OANAME)
				continue;
			p = regquad(QREGISTER, k, c, p);
			p = regquad(QRESTORE, k, c, p);
			if (e->kind)
				regquad(QFREE, k, c, e->jump);
		}
	}
	for (r = 0; r < nregn; r++) {
		p = heads[r];
		for (k = 1; k < NCOL; k++) {
			if ((id = bind[k][r]) <= 0)
				continue;
			c = &cands[id - 1];
			p = regquad(QREGISTER, k, c, p);
			if (hload[k][r] && c->kind == OANAME && (c->u[r] & ULIVE))
				p = regquad(QRESTORE, k, c, p);
		}
	}
}

/* the registers for the function */
void optimize(void)
{
	int k, i;

	findpriv();	/* clears the area 9 */
	cands = (struct cand *)tabzalloc(MAXCAND * (int)sizeof(struct cand), MAXCAND * 22, 9);
	ncand = 0;
	if (!findregions())
		return;
	findlive();
	if (ncand == 0)
		return;
	for (k = 1; k < NCOL; k++) {
		bind[k] = tabzalloc(nregn, nregn, 9);
		hload[k] = tabzalloc(nregn, nregn, 9);
	}
	findspans();
	for (i = 0; i < nspan; i++)
		colorspan(&spans[i], i == nspan - 1);
	putregs();
	if (rdebug) {
		printf("// quads after register allocation\n");
		prquads();
	}
}
