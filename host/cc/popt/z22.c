/*
 * z22.c -- popt: register tracking and local peephole transformations
 *
 * regs[] describes what each register is known to contain:
 *   regs[0..15]   byte registers (0-7 rl0-rl7, 8-15 rh0-rh7)
 *   regs[16..31]  word registers r0-r14
 *   regs[32..47]  long registers rr0-rr14
 *   regs[48],[49] the two operands of the instruction being looked at
 * Each entry is the operand text of the location the register was loaded
 * from, or "" when unknown.
 */
#include <ctype.h>
#include "z2.h"

static char sccsid[] __attribute__((unused)) = "@(#)z22.c\t1.2  8/27/84 - Zilog Inc";

#define TB	0x00		/* byte */
#define TW	0x10		/* word */
#define TL	0x20		/* long */
#define TQ	0x22		/* quad (only used for names) */


static int conlen;		/* the bytes of conloc */
static int based(char *s, int n);
static int split(char *s, char *base);
static int shared(char *a, int na, char *b, int nb);
static void setmem(char *s, int n);
static void forget(int n);
static void setreg(char *s, int type);
static void makereg(int n, char *buf, int type);
static int dest(struct node *p);
static void killreg(int n, int type);
static void cleargroup(int n, int keep);
static int findslot(char *s, int base);
static int ccinval(char *s);
static char *regprefix(int n, int type);
static void repladdr(struct node *p, int f);
static void savereg(int a, char *s, int b);
static char *findcon(char *p, int t);
static int compare(int cc, char *a, char *b, int type);
static void setcon(char *val, char *loc, int type);
static void setcc(char *s);
static int natural(char *s);
static int adrlen(char *s, int op);
static int toofar(struct node *p);
int ilen(struct node *p);
static int abs_(int n);
void decref(struct node *p);
char *alloc(int n);
void clearreg(void);
void singop(struct node *p);
void dualop(struct node *ap);
int isreg(char *s);
static void redunbr(struct node *p);
int equstr(char *a, char *b);

/*
 * The original: a bump allocator on the break (sbrk), the heap is set back to its start in every pass (main). Here the same from
 * chunks of malloc; heapcore() is the size of the heap in K for the -d statistics ("NK core": it depends on the libc and the
 * place of the break, the corpus does not compare it).
 */
#define CHUNK 65536
static char *chunk[64];
static int nchunk, curchunk;
static char *heapcur, *heaplim;
static long heaptotal;








/* --------------------------------------------------------------- */





























/* --------------------------------------------------------------- */






/* --------------------------------------------------------------- */

int isused(struct node *p, char *reg);




/*
 * rmove: walk the code of the function and keep track of what the
 * registers contain; remove redundant loads, merge instructions into
 * push/pop, replace shifts by cheaper sequences and so on.
 */
void
rmove(void)
{
	register struct node *p, *p1;
	register int r12, r11, r10;
	struct node *tp;
	int ty;
	char b1[LSIZE], b2[LSIZE];
	int t, r;
	char *tc, *rc;

	flag136a = 0;
	p = first.forw;
	while (p) {
		p1 = p->forw;
		switch (p->op) {
		case CJP:
			goto do_cjp;
		case JP:
			goto do_jp;
		case LD:
			goto do_ld;
		case CLR: case COM: case NEG: case EXTS:
			goto do_clr;
		case INC:
			goto do_inc;
		case DEC:
			goto do_dec;
		case TST:
			goto do_tst;
		case SRA:
			goto do_sra;
		case SLA: case SLL:
			goto do_sla;
		case SRL:
			goto do_srl;
		case CP: case BIT:
			goto do_cp;
		case ADD: case SUB: case MUL: case DIV: case SDA: case SDL:
			goto do_arith;
		case AND: case OR:
			goto do_and;
		case CALL:
			goto do_call;
		case PUSH:
			goto do_push;
		case POP:
			goto do_pop;
		case LDA:
			goto do_lda;
		case KCOMMENT:
			goto next;
		default:
			goto reset;

	do_ld:
		dualop(p);
		t = dest(p);
		r12 = findslot(RT1, t);
		if (r12 >= 0 && r12 == isreg(RT2) && p1->op != CJP &&
		    p1->op != EXTS) {
		del:
			p1->back = p->back;
			p->back->forw = p1;
			redunm++;
			nchange++;
			goto next;
		}
		if (equstr(RT1, RT2))
			goto del;
		if (equstr(RT1, "#0") && p->subop != SLDK) {
			if (isreg(RT2) >= 0) {
				if (p->subop != SBYTE)
					p->subop = SLDK;
				goto ld_chk;
			}
			p->op = CLR;
			strcpy(p->code, RT2);
			goto do_clr;
		}
		if (p->subop == SLDK) {
			dualop(p);
			r10 = isreg(RT2);
			if (r10 & 1) {
				r10--;
				makereg(r10, b1, TL);
				setreg(b1, TL);
			} else
				setreg(RT2, TL);
		}
		repladdr(p, 0);
	ld_chk:
		r11 = isreg(RT2);
#ifdef SPOPT
		if (r11 >= 0 && !isused(p, RT2) &&
		    (r11 != 8 || p->back->op != CALL))
			goto del;
#else
		if (r11 >= 0 && !isused(p, RT2))
			goto del;
#endif
		r12 = isreg(RT1);
		ty = dest(p);
		setreg(RT2, ty);
		if (r12 >= 0) {
			if (r11 >= 0) {
				savereg(r11, regs[r12 + ty], ty);
				savereg(r12, RT2, ty);
				if (ty == TL) {
					savereg(r11, regs[r12 + TW], TW);
					savereg(r11 + 1, regs[r12 + TW + 1], TW);
					makereg(r11, b1, TW);
					savereg(r12, b1, TW);
					makereg(r11 + 1, b1, TW);
					savereg(r12 + 1, b1, TW);
				}
			} else
				savereg(r12, RT2, ty);
		} else if (r11 >= 0)
			savereg(r11, RT1, ty);
		else
			setcon(RT1, RT2, dest(p));
		ccinval(RT1);
		goto next;

	do_dec:
		dualop(p);
		r12 = isreg(RT2);
		if (r12 < 0 || p1 == 0 || p1->op != LD)
			goto incfail;
		if (!((equstr(RT1, "#2") && p1->subop == 0) ||
		      (equstr(RT1, "#4") && p1->subop == SLONG)))
			goto incfail;
		dualop(p1);
#ifdef SPOPT
		if (RT2[0] == '@' && isreg(RT2 + 1) == r12 - 1) {
#else
		if (RT2[0] == '@' && r12 == isreg(RT2 + 1)) {
#endif
			if (RT1[0] == '#' && p1->subop == SLONG) {
			redual:
				dualop(p);
				goto disp;
			}
			p->back->forw = p1;
			p1->back = p->back;
			p = p1;
			p1->op = PUSH;
			npushpop++;
			nchange++;
		}
		goto redual;

	incfail:
#ifdef SPOPT
		goto reset;		/* spopt forgets everything at an inc/dec that is not a push/pop */
#else
		goto disp;
#endif

	do_inc:
		dualop(p);
		p1 = p->back;
		r12 = isreg(RT2);
		if (r12 < 0 || p1 == 0 || p1->op != LD)
			goto incfail;
		if (!((equstr(RT1, "#2") && p1->subop == 0) ||
		      (equstr(RT1, "#4") && p1->subop == SLONG)))
			goto incfail;
		dualop(p1);
#ifdef SPOPT
		if (RT1[0] == '@' && r12 != isreg(RT2) &&
		    isreg(RT1 + 1) == r12 - 1) {	/* rr14 is the stack pointer r15 */
#else
		if (RT1[0] == '@' && r12 != isreg(RT2) &&
		    r12 == isreg(RT1 + 1)) {
#endif
			p1->forw = p->forw;
			p->forw->back = p1;
			p = p1;
			p1->op = POP;
			npushpop++;
			nchange++;
		}
		goto redual;

	do_and:
		dualop(p);
		r10 = isreg(RT2);
		if (r10 & 1) {
			r10--;
			makereg(r10, b1, TL);
			setreg(b1, TL);
		} else
			setreg(RT2, TL);

	do_arith:
		dualop(p);
		if (p->op == AND && equstr(RT1, "#0") && p->subop == 0 && p1->op != CJP) {	/* ldk sets no flags */
			p->op = LD;
			p->subop = SLDK;
			goto do_clr;
		}
		if (p->op == OR && equstr(RT1, "#0"))
			goto noop;
		if (p->op != AND)
			goto disp;
		if (equstr(RT1, "#-1") || equstr(RT1, "#%(8)177777") ||
		    equstr(RT1, "#65535"))
			goto noop;
		goto disp;
	noop:
		if (p1->op == CJP)
			goto disp;
		p->back->forw = p1;
		p1->back = p->back;
		goto next;

	disp:
		/* common tail for instructions that change a register */
		switch (p->op) {
		case INC: case DEC: case SRA: case SLA: case SRL: case SLL:
			if (equstr(RT2, conloc))
				conloc[0] = 0;
			break;
		default:
			repladdr(p, 0);
		}
		ccinval(RT1);
		if (p->op == DIV || p->op == MUL) {
			if (p->subop == SLONG) {
				t = dest(p);
				setreg(RT2, t);
				setreg(RT2, TQ);
			} else {
				t = dest(p) + 0x10;
				setreg(RT2, t);
			}
		} else {
			t = dest(p);
			setreg(RT2, t);
		}
		if (p->op == DIV || p->op == MUL)
			ccloc[0] = 0;
		else
			setcc(RT2);
		goto next;

	do_push:
		p1 = p->back;
		dualop(p);
		if (p1->op == LD && p1->subop == p->subop &&
		    isreg(RT1) >= 0 && !isused(p, RT1)) {
			strcpy(b1, RT1);
			strcpy(b2, RT2);
			dualop(p1);
			if (equstr(RT2, b1)) {
				if (p->subop == SLONG && RT1[0] == '#')
					goto push_end;
				strcat(b2, ",");
				p->code = copy(2, b2, RT1);
				t = dest(p);
				r = isreg(b1);
				killreg(r, t);
				p1->back->forw = p;
				p->back = p1->back;
				npushdirect++;
				nchange++;
			}
		push_end:
			dualop(p);
		}
		if (isreg(RT2 + 1) >= 0) {
		kill_all:
			cleargroup(NREGS, 1);
		}
		goto disp;

	do_pop:
		dualop(p);
		if (p1->op == LD && p1->subop == p->subop) {
			strcpy(b1, RT1);
			strcpy(b2, RT2);
			if (isreg(RT1 + 1) >= 0 && !isused(p1, RT2)) {
				dualop(p1);
				if (equstr(RT1, b2)) {
					strcat(RT2, ",");
					p->code = copy(2, RT2, b1);
					t = dest(p);
					r = isreg(b2);
					killreg(r, t);
					p->forw = p1->forw;
					p1->forw->back = p;
					npushdirect++;
					nchange++;
				}
				dualop(p);
			}
		}
		if (isreg(RT1 + 1) >= 0)
			goto kill_all;
		goto disp;

	do_srl:
		dualop(p);
		if (p->subop == SLONG)
			goto disp;
		if (equstr(RT1, "#1")) {
			p->op = RES;
			sprintf(p->code, "%s,#0", RT2);
			p1 = (struct node *)alloc(sizeof (struct node));
			p1->op = RR;
			strcat(RT2, ",#1");
			p1->code = copy(1, RT2, (char *)0);
		shins:
			p1->subop = p->subop;
			p->forw->back = p1;
			p1->forw = p->forw;
			p->forw = p1;
			p1->back = p;
			nshft++;
			nchange++;
			goto redual;
		}
		goto sh8;

	do_sra:
	sh8:
		if (p->op == SRA)
			dualop(p);
		if (p->subop != 0)
			goto disp;
		if (!equstr(RT1, "#8"))
			goto disp;
		r12 = isreg(RT2);
		if (r12 < 0 || r12 >= 8)
			goto disp;
		if (isjump(p->forw))
			goto disp;
		p1 = (struct node *)alloc(sizeof (struct node));
		if (p->op == SRA) {
			p1->code = copy(1, "rX", (char *)0);
			p1->op = EXTS;
			strcpy(p1->code, RT2);
		} else {
			p1->code = copy(1, "rhX", (char *)0);
			p1->op = CLR;
			sprintf(p1->code, "rh%d", r12);
		}
		p->op = LD;
		p->subop = SBYTE;
		p->code = copy(1, "rlX,rhX", (char *)0);
		sprintf(p->code, "rl%d,rh%d", r12, r12);
		goto shins;

	do_sla:
		dualop(p);
		if (p->subop == SLONG)
			goto disp;
		if (equstr(RT1, "#1")) {
			p->op = ADD;
			p->code = copy(1, "rXX,rXX", (char *)0);
			sprintf(p->code, "%s,%s", RT2, RT2);
			nshft++;
			nchange++;
			t = dest(p);
			setreg(RT2, t);
			setcc(RT2);
			goto next;
		}
		if (p->subop != 0)
			goto disp;
		if (!equstr(RT1, "#8"))
			goto disp;
		r12 = isreg(RT2);
		if (r12 < 0 || r12 >= 8)
			goto disp;
		if (isjump(p->forw))
			goto disp;
		p->op = LD;
		p->subop = SBYTE;
		p->code = copy(1, "rhX,rlX", (char *)0);
		sprintf(p->code, "rh%d,rl%d", r12, r12);
		p1 = (struct node *)alloc(sizeof (struct node));
		p1->op = CLR;
		p1->code = copy(1, "rlxx", (char *)0);
		sprintf(p1->code, "rl%d", r12);
		goto shins;

	do_clr:
		singop(p);
		if (p->op == EXTS && p->subop == SLONG) {
			t = dest(p);
			setreg(RT1, t);
			setreg(RT1, TQ);
			goto clr_cc;
		}
		t = dest(p);
		setreg(RT1, t);
	clr_cc:
		if (p->op == CLR) {
			r12 = isreg(RT1);
			if (r12 >= 0) {
				t = dest(p);
				savereg(r12, "#0", t);
				goto next;
			}
			setcon("#0", RT1, dest(p));
			goto next;
		}
		setcc(RT1);
		goto next;

	do_tst:
		singop(p);
		repladdr(p, 0);
		ccinval(RT1);
		if (p->back->subop != p->subop)
			goto next;
		if (!equstr(RT1, ccloc))
			goto next;
		p->back->forw = p1;
		p1->back = p->back;
		p = p->back;
		nrtst++;
		nchange++;
		goto next;

	do_cp:
		dualop(p);
		ccinval(RT1);
		ccinval(RT2);
		if (p->op == CP && (equstr(RT1, "#0") || equstr(RT2, "#0"))) {
			if (!equstr(RT2, "#0"))
				strcpy(RT1, RT2);
			if (p1->op == CJP && (p1->subop == JNE || p1->subop == JEQ) &&
			    p1->forw->op != CJP) {
				p->op = TST;
				RT2[0] = 0;
				p->code = copy(1, RT1, (char *)0);
				nchange++;
				nsaddr++;
				repladdr(p, 0);
				goto cc_clear;
			}
		}
		dualop(p);
		repladdr(p, 1);
	cc_clear:
		ccloc[0] = 0;
		goto next;

	do_cjp:
		if (p->back->op != TST && p->back->op != CP)
			goto cc_clear;
		if (p->back->op == TST) {
			singop(p->back);
			strcpy(RT2, "#0");
		} else
			dualop(p->back);
		ty = dest(p->back);
		tc = findcon(RT1, ty);
		rc = findcon(RT2, ty);
		r12 = compare(p->subop, rc, tc, ty);
		if (r12 == 0) {
			if (p1->op == CJP || p1->op == EXTS) {
				p->back->forw = p1;
				p1->back = p->back;
				tp = p->back;
			} else {
				p->back->back->forw = p1;
				p1->back = p->back->back;
				tp = p->back->back;
			}
			decref(p->ref);
			p = tp;
			goto cjp_chg;
		}
		if (r12 > 0) {
			p->op = JP;
			p->subop = 0;
			p->back->back->forw = p;
			p->back = p->back->back;
			p = p->back;
		cjp_chg:
			nchange++;
		}
		goto cc_clear;

	do_lda:
		dualop(p);
		if (p1->op != LD || p1->subop != 0)
			goto lda_end;
		strcpy(b1, RT1);
		strcpy(b2, RT2);
		dualop(p1);
		if (isreg(RT2) < 0)
			goto lda_mem;
		if (isused(p1, b2))
			goto lda_end;
		if (!equstr(RT1, b2)) {
			if (RT1[0] != '@')
				goto del;
			t = strlen(b2);
			if (strncmp(RT1 + 1, b2, t) != 0)
				goto del;
		}
		if (RT1[0] == '@')
			p->op = LD;
		strcat(RT2, ",");
		p->code = copy(2, RT2, b1);
	lda_done:
		p->forw = p1->forw;
		p1->forw->back = p;
		nlda++;
		nchange++;
	lda_end:
		dualop(p);
		t = dest(p);
		setreg(RT2, t);
		goto next;
	lda_mem:
		if (RT2[0] != '@')
			goto lda_end;
		if (isreg(RT1) < 0)
			goto lda_end;
		t = strlen(b2);
		if (strncmp(RT2 + 1, b2, t) != 0)
			goto lda_end;
		if (isused(p1, b2))
			goto lda_end;
		p->op = LD;
		strcat(b1, ",");
		p->code = copy(2, b1, RT1);
		goto lda_done;

	do_jp:
		redunbr(p);
	reset:
		clearreg();
		goto next;

	do_call:
		flag136a = 1;
		cleargroup(NREGS, 0);
		goto reset;
		}

	next:
		p = p->forw;
	}
}

/* order conditional jumps that skip over a jump so the shorter one is taken */
int
jumpsw(void)
{
	register struct node *p, *p1;
	register int n;
	register struct node *t;
	int count;

	n = 0;
	count = 0;
	for (p = first.forw; p; p = p->forw)
		p->refc = ++n;
	for (p = first.forw; p; p = p1) {
		p1 = p->forw;
		if (p->op == CJP && p1->op == JP && p->ref && p1->ref) {
			if (abs_(p->refc - p->ref->refc) > abs_(p1->refc - p1->ref->refc) &&
			    p->ref != p1->ref) {
				p->subop = revbr[(int)p->subop];
				t = p1->ref;
				p1->ref = p->ref;
				p->ref = t;
				n = p1->labno;
				p1->labno = p->labno;
				p->labno = n;
				nrevbr++;
				count++;
			}
		}
	}
	return count;
}

/* decrement-and-branch-back loops become djnz */
void
shortjump(void)
{
	register struct node *p, *p1, *q;
	register char *s;

	for (p = &first; (p1 = p->forw) != 0; p = p1) {
		dualop(p);
		if (p->op == DEC && equstr(RT1, "#1") &&
		    isreg(p->code) >= 0 &&
		    p1->op == CJP && p1->subop == JNE &&
		    p->refc >= p1->ref->refc) {
			q = p1->ref;
			while (ilen(q) == 0)
				q = q->forw;
			if (q->op == CJP || q->op == TST)
				continue;
			if (toofar(p1))
				continue;
			p->labno = p1->labno;
			p->op = SOB;
			for (s = p->code; *s && *s != ','; s++)
				;
			*s = 0;
			p1->forw->back = p;
			p->forw = p1->forw;
			nsob++;
		}
	}
}

static int
toofar(struct node *p)
{
	register struct node *q;
	int sum, n;

	sum = 0;
	for (q = p->ref; q; q = q->forw) {
		if (q == p)
			break;
		n = ilen(q);
		sum += n;
	}
	if (sum < 256)
		return 0;
	return 1;
}

/* size in bytes of the instruction in node p */
int
ilen(struct node *p)
{
	switch (p->op) {
	case LABEL: case DLABEL: case OBRACE:
	case CODE: case DATA: case WORD: case EVEN:
	case LONG: case COMMENT: case CBRACE: case PSEC: case KCOMMENT:
		return 0;
	case SRA: case SLA: case SDA: case SRL: case SLL: case SDL:
		return 4;
	case BIT: case SET: case RES:
		dualop(p);
		if (isreg(RT1) >= 0)
			return 4;
		return adrlen(RT2, p->subop);
	case RET:
		return 2;
	case LD:
		if (p->subop == SLDK)
			return 2;
		dualop(p);
		if (isreg(RT2) >= 0) {
			if (p->subop == SBYTE && RT1[0] == '#')
				return 2;
			return adrlen(RT1, p->subop);
		}
		if (isreg(RT1) >= 0)
			return adrlen(RT2, p->subop);
		return adrlen(RT2, p->subop) + (p->subop == SLONG ? 4 : 2);
	case CP:
		dualop(p);
		if (isreg(RT2) >= 0)
			return adrlen(RT1, p->subop);
		return adrlen(RT2, p->subop) + 2;
	case LDM:
		dualop(p);
		if (isreg(RT2) < 0)
			return adrlen(RT2, p->subop) + 2;
		return adrlen(RT1, p->subop) + 2;
	case INC: case DEC: case POP: case RL: case RR:
		dualop(p);
		return adrlen(RT2, p->subop);
	case CJP:
	case JP:
#ifdef SPOPT
		if (p->code)
			return adrlen(p->code, p->subop);
		return 6;
#else
		if (p->code == 0)
			return 4;
		return adrlen(p->code, p->subop);
#endif
	}
	dualop(p);
	return adrlen(RT1, p->subop);
}

static int
adrlen(char *s, int op)
{
	register char *p = s;
#ifdef SPOPT
	int r;
#endif

	if (*p == 0)
		return 2;
	if (isreg(p) >= 0)
		return 2;
	while (*p == ' ')
		s = ++p;
	if (*p == '@')
		return 2;
#ifdef SPOPT
	if (*p == '#') {
		if (op == SLONG)
			return 6;
		return 4;
	}
	for (; *p; p++) {
		if (*p == '|')
			return 4;
		if (*p == '(') {	/* x(rrN): a register in the index part is a short address */
			*p = 0;
			r = isreg(s);
			*p = '(';
			if (r >= 0)
				return 4;
			return 6;
		}
	}
	return 6;
#else
	if (*p == '#' && op == SLONG)
		return 6;
	return 4;
#endif
}

static int
abs_(int n)
{
	return n < 0 ? -n : n;
}

int
equop(struct node *ap1, struct node *p2)
{
	register char *a, *b;
	register struct node *p1;

	p1 = ap1;
	if (p1 == 0 || p2 == 0)
		return 0;
	if (p2->op != p1->op || p2->subop != p1->subop || (p1->op > 0 && p1->op < 7))
		return 0;
	a = p1->code;
	b = p2->code;
	if (a == 0 && b == 0)
		return 1;
	if (a && b)
		for (;;) {
			if (*b++ != *a)
				break;
			if (*a++ == 0)
				return 1;
		}
	return 0;
}

void
decref(struct node *p)
{
	if (p == 0)	/* host: a jump without its label (the original counts in the memory at NULL) */
		return;
	if (--p->refc <= 0) {
		nrlab++;
		p->back->forw = p->forw;
		if (p->forw)	/* host: the label is the last of the input */
			p->forw->back = p->back;
	}
}

struct node *
nonlab(struct node *p)
{
	while (p && (p->op == LABEL || p->op == KCOMMENT))
		p = p->forw;
	return p;
}

char *
alloc(int n)
{
	register char *p;

	n = (n + 15) & ~15;		/* the original rounds to 2; the nodes need the alignment of the host */
	if (heapcur + n >= heaplim) {
		if (++curchunk >= nchunk) {
			if (nchunk >= 64 || (chunk[nchunk] = malloc(CHUNK)) == 0) {
				fprintf(stderr, "C Optimizer: out of space\n");
				exit(1);
			}
			nchunk++;
			heaptotal += CHUNK;
		}
		heapcur = chunk[curchunk];
		heaplim = heapcur + CHUNK;
	}
	p = heapcur;
	heapcur += n;
	memset(p, 0, n);		/* memory from the break is zero; the stale bytes of an earlier pass are not reproduced */
	return p;
}

/* the heap is empty again (the start of every pass) */
void
heapreset(void)
{
	if (nchunk == 0) {
		chunk[0] = malloc(CHUNK);
		if (chunk[0] == 0) {
			fprintf(stderr, "C Optimizer: out of space\n");
			exit(1);
		}
		nchunk = 1;
		heaptotal = CHUNK;
	}
	curchunk = 0;
	heapcur = chunk[0];
	heaplim = heapcur + CHUNK;
}

int
heapcore(void)
{
	return (int)((heaptotal + 0x3ff) >> 10);
}

void
clearreg(void)
{
	register int i;
	register char *p;

	p = &regs[0][0];
	for (i = 0; i < NREGS; i++) {
		*p = 0;
		p += 32;
	}
	conloc[0] = 0;
	ccloc[0] = 0;
}

/* is s an operand behind a base register, r4(#2) or rr4(#2), that register n is (part of)? n < 0: any */
static int
based(char *s, int n)
{
	int r;

	if (*s != 'r' || isreg(s) >= 0)
		return 0;
	r = atoi(s[1] == 'r' ? s + 2 : s + 1);
	return n < 0 || n == r || (s[1] == 'r' && n == r + 1);
}

/* regs[a+b] := first operand of s (not when it is register indirect, or too long) */
static void
savereg(int a, char *s, int b)
{
	register char *d, *d0;

	d0 = d = regs[a + b];
	ccinval(s);
	if (based(s, a) || (b >= TL && based(s, a + 1))) {	/* ldl rr2,rr2(#4) */
		*d0 = 0;
		return;
	}
	for (;;) {
		if (d >= d0 + sizeof regs[0]) {
			*d0 = 0;
			return;
		}
		if ((*d++ = *s) == 0)
			break;
		if ((*s == '@' || *s == '(') && s[1] == 'r') {
			*d0 = 0;
			return;
		}
		if (*s++ == ',')
			break;
	}
	*--d = 0;
}

/*
 * The offset in the memory operand s, "sym+off", "off(fp)", "~L1-off(fp)"; the operand without it goes to base (also without
 * the "|" of a short address).
 */
static int
split(char *s, char *base)
{
	int off, seen;

	off = seen = 0;
	while (*s) {
		if (!seen && (isdigit(*s) || ((*s == '+' || *s == '-') && isdigit(s[1])))) {
			seen = 1;
			off = atoi(*s == '+' ? s + 1 : s);
			s++;
			while (isdigit(*s))
				s++;
			continue;
		}
		if (*s == '_' || *s == '~' || isalpha(*s)) {	/* a name with its digits */
			while (*s == '_' || *s == '~' || isalnum(*s))
				*base++ = *s++;
			continue;
		}
		if (*s != '|')
			*base++ = *s;
		s++;
	}
	*base = 0;
	return off;
}

/* do the memory operands a and b with na and nb bytes share a byte? */
static int
shared(char *a, int na, char *b, int nb)
{
	static char ba[LSIZE], bb[LSIZE];
	int oa, ob;

	oa = split(a, ba);
	ob = split(b, bb);
	/* the arguments of a call off(fp), the variables ~L1+off(fp) and the parameters ~L2+off(fp) lie apart */
	return equstr(ba, bb) && oa < ob + nb && ob < oa + na;
}

/* the memory operand s with n bytes changed: forget the registers and the constant that stand for it */
static void
setmem(char *s, int n)
{
	register int i;
	register char *p;

	for (i = 0; i < NREGS; i++) {
		p = regs[i];
		if (*p && *p != '#' && isreg(p) < 0 && (based(p, -1) || shared(s, n, p, i < TW ? 1 : i < TL ? 2 : 4)))
			*p = 0;
	}
	if (conloc[0] && isreg(conloc) < 0 && shared(s, n, conloc, conlen))
		conloc[0] = 0;
}

/* the location s of class `type' was modified: forget what it affects */
static void
setreg(char *s, int type)
{
	register int r;
	register char *p;

	ccinval(s);
	if ((r = isreg(s)) >= 0) {
		killreg(r, type);
		return;
	}
	for (p = s; *p; p++)
		if (*p == '(' || *p == '@') {
			if (p[1] == 'f' && p[2] == 'p')
				break;
			cleargroup(NREGS, 1);
			return;
		}
	setmem(s, type == TB ? 1 : type == TW ? 2 : type == TL ? 4 : 8);
}

/* name of register n of the class `type' */
static void
makereg(int n, char *buf, int type)
{
	*buf++ = 'r';
	if (type == TB) {
		*buf++ = 'l';
		n = n % 8;
	} else if (type == TL)
		*buf++ = 'r';
	else if (type == TQ)
		*buf++ = 'q';
	if (n < 10)
		*buf++ = (char)n + '0';
	else {
		*buf++ = '1';
		*buf++ = (char)(n % 10) + '0';
	}
	*buf = 0;
}

/* register class of the destination of an instruction */
static int
dest(struct node *p)
{
	register int sub;

	sub = p->subop;
	switch (p->op) {
	case EXTS:
		if (sub == 0)
			sub = SLONG;
		else if (sub == SBYTE)	/* extsb sets the whole word */
			sub = 0;
		break;
	case LDA:
#ifdef SPOPT
		sub = SLONG;		/* an address is a segmented (long) address */
#else
		sub = 0;
#endif
	}
	switch (sub) {
	case SBYTE:
		return TB;
	case 0:
		return TW;
	case SLONG:
		return TL;
	}
	return TW;
}

/* no register holds a copy of register n, or of memory behind it, any more */
static void
forget(int n)
{
	register int i, r;
	register char *p;

	for (i = 0; i < NREGS; i++) {
		p = regs[i];
		if (based(p, n))
			*p = 0;
		if (*p != 'r' || (r = isreg(p)) < 0)
			continue;
		if (p[1] == 'h')
			r -= 8;
		if (n >= r && n < r + (p[1] == 'r' ? 2 : p[1] == 'q' ? 4 : 1))
			*p = 0;
	}
}

/* forget register n of class `type', everything that overlaps it and its copies */
static void
killreg(int n, int type)
{
	switch (type) {
	case TB:
		regs[n][0] = 0;
		if (n >= 8)
			n -= 8;
		regs[n + TW][0] = 0;
		if (n & 1)
			regs[n + TL - 1][0] = 0;
		else
			regs[n + TL][0] = 0;
		break;
	case TW:
		regs[n + TW][0] = 0;
		if (n < 8) {
			regs[n][0] = 0;
			regs[n + 8][0] = 0;
		}
		if (n & 1)
			regs[n + TL - 1][0] = 0;
		else
			regs[n + TL][0] = 0;
		break;
	case TL:
	case TQ:
		if (type == TQ)
			n += 2;
		regs[n + TL][0] = 0;
		if (n < 8) {
			regs[n][0] = 0;
			regs[n + 1][0] = 0;
			regs[n + 8][0] = 0;
			regs[n + 9][0] = 0;
		}
		regs[n + TW][0] = 0;
		regs[n + TW + 1][0] = 0;
		break;
	}
	forget(n);
	if (type == TL || type == TQ)
		forget(n + 1);
}

/* forget the first n registers (but keep "#const" ones when keep) */
static void
cleargroup(int n, int keep)
{
	register int i;

	for (i = 0; i < n; i++)
		if (!keep || regs[i][0] != '#')
			regs[i][0] = 0;
	conloc[0] = 0;
}

void
singop(struct node *p)
{
	register char *s, *d;

	s = p->code ? p->code : "";
	d = RT1;
	while ((*d++ = *s++))
		;
	RT2[0] = 0;
}

/*
 * Split the operands of p: RT1 = source (second operand, or the only
 * operand), RT2 = destination (first operand when there are two).
 */
void
dualop(struct node *ap)
{
	register char *s, *d;
	register struct node *p;
	register char *q;

	p = ap;
	s = p->code ? p->code : "";
	d = RT1;
	while (*s && *s != ',')
		*d++ = *s++;
	*d++ = 0;
	d = RT2;
	*d = 0;
	if (*s++ == ',') {
		for (q = RT1; (*d++ = *q++);)
			;
		for (d = RT1; (*d++ = *s++);)
			;
	}
}

static int
findslot(char *s, int base)
{
	register int i;
	register char *p;

	if (*s == 0)
		return -1;
	p = regs[base];
	for (i = 0; i < 15; p += 32, i++)
		if (*p && equstr(p, s))
			return i;
	return -1;
}

/* register number of operand s, or -1 */
int
isreg(char *s)
{
	register char *p;
	register int n;
	int hi;

	hi = -1;
	p = s;
	if (*p != 'r')
		return -1;
	if (p[1] == 'r' || p[1] == 'l' || p[1] == 'h' || p[1] == 'q') {
		if (p[1] == 'h')
			hi = 1;
		p++;
	}
	if ((n = atoi(p + 1)) < 0 || n >= 15)
		return -1;
	if (n < 10) {
		if (isalnum(p[2]) || p[2] == '(')
			return -1;
		if (hi == 1)
			return n + 8;
		return n;
	}
	if (!isalnum(p[3]) && p[3] != '(')
		return n;
	return -1;
}

static int
ccinval(char *s)
{
	if (equstr(s, ccloc))
		ccloc[0] = 0;
	return 0;
}

static char *
regprefix(int n, int type)
{
	static char *pfx[] = { "rh", "rl", "rr", "r" };

	switch (type) {
	case TB:
		return n > 8 ? pfx[0] : pfx[1];
	case TL:
		return pfx[2];
	}
	return pfx[3];
}

/*
 * Replace the operands of p by registers that already hold the same
 * values.  f: also look for the destination.
 */
static void
repladdr(struct node *p, int f)
{
	register int rs;
	register char *d, *s;
	register int op;
	int rd, t;
	char *pfx;
	static char buf1[LSIZE + 1], buf2[LSIZE];

	t = dest(p);
	if (f)
		rd = findslot(RT2, t);
	else
		rd = -1;
	if ((rs = findslot(RT1, t)) < 0 && rd < 0)
		return;
	if (p->subop == SBYTE && (rs >= 8 || rd >= 8))
		return;
	s = RT1;
	d = buf1;
	if (RT2[0]) {
		*d++ = ',';
		while ((*d++ = *s++))
			;
		for (d = buf2, s = RT2; (*d++ = *s++);)
			;
	} else {
		while ((*d++ = *s++))
			;
		buf2[0] = 0;
	}
	if (rs >= 0) {
		if (RT2[0]) {
			if (((op = p->op) == CP || op == BIT || op == SET || op == RES) &&
			    isreg(RT1) < 0)
				return;
			pfx = regprefix(rs, t);
			sprintf(buf1 + 1, "%s%d", pfx, rs);
		} else {
			pfx = regprefix(rs, t);
			sprintf(buf1, "%s%d", pfx, rs);
		}
		if (p->subop == SLDK)
			p->subop = 0;
		nsaddr++;
	}
	if (rd >= 0) {
		pfx = regprefix(rd, t);
		sprintf(buf2, "%s%d", pfx, rd);
		nsaddr++;
	}
	if (RT2[0])
		p->code = copy(2, buf2, buf1);
	else
		p->code = copy(1, buf1, (char *)0);
}

/*
 * Move .data blocks to the front of the function and drop redundant
 * segment switches.
 */
void
movedat(void)
{
#ifdef SPOPT
	/*
	 * Sections are introduced by ".psec [name]" followed by ".code" or ".data". The PSEC node
	 * gets the kind of the following directive in its subop. Every data section moves in front
	 * of the code; then a section header that repeats the previous one is dropped.
	 */
	register struct node *r14, *r13;
	register int cur;
	register struct node *r11, *r10;
	register char *prev;
	struct node hd;

	prev = "";
	hd.forw = 0;
	if (first.forw == 0)
		return;
	r10 = &hd;
	for (r14 = first.forw; r14; r14 = r14->forw) {
		if (r14->op == PSEC && (r14->forw->op == CODE || r14->forw->op == DATA))
			r14->subop = r14->forw->op;
		if (r14->subop != DATA)
			continue;
		for (r13 = r14->forw; r13; r13 = r13->forw) {
			if (r13->op == CODE)
				break;
			if (r13->op == PSEC && (r13->forw->op == CODE || r13->forw->op == DATA))
				r13->subop = r13->forw->op;
		}
		if (r13 == 0)
			break;
		r11 = r14->back;
		r14->back->forw = r13->forw;
		r13->forw->back = r11;
		r13->forw = 0;
		r10->forw = r14;
		r14->back = r10;
		r14 = r11;
		r10 = r13;
	}
	if (hd.forw) {
		r10->forw = first.forw;
		first.forw->back = r10;
		hd.forw->back = &first;
		first.forw = hd.forw;
	}
	cur = -1;
	for (r14 = first.forw; r14; r14 = r14->forw) {
		switch (r14->subop) {
		case CODE:
		case DATA:
			r13 = r14->forw;
			if (r13) {
				if (r13->op == r14->subop)
					r13 = r13->forw;
				if (r13->forw->op == r13->subop &&
				    (r13->subop == CODE || r13->subop == DATA)) {
					r14->back->forw = r13;
					r13->back = r14->back;
					r14 = r13;
				}
			}
			if (r14->subop == cur && equstr(prev, r14->code ? r14->code : "")) {
				if (r14->forw->op == r14->subop)
					r13 = r14->forw->forw;
				else
					r13 = r14->forw;
				r14->back->forw = r13;
				r13->back = r14->back;
				r14 = r14->back;
			} else {
				prev = r14->code ? r14->code : "";
				cur = r14->subop;
			}
		}
	}
#else

	struct node hd;
	register struct node *r1, *r4;
	register int cur;
	register struct node *r6, *r7;

	if (first.forw == 0)
		return;
	r7 = &hd;
	hd.forw = 0;
	for (r1 = first.forw; r1; r1 = r1->forw) {
		if (r1->op != DATA)
			continue;
		for (r4 = r1->forw; r4 && r4->op != CODE; r4 = r4->forw)
			;
		if (r4 == 0)
			break;
		r6 = r1->back;
		if (r4->forw->op == PSEC)
			r4 = r4->forw;
		r1->back->forw = r4->forw;
		r4->forw->back = r6;
		r4->forw = 0;
		r7->forw = r1;
		r1->back = r7;
		r1 = r6;
		r7 = r4;
	}
	if (hd.forw) {
		r7->forw = first.forw;
		first.forw->back = r7;
		hd.forw->back = &first;
		first.forw = hd.forw;
	}
	cur = -1;
	for (r1 = first.forw; r1; r1 = r1->forw) {
		switch (r1->op) {
		case CODE:
		case DATA:
			r4 = r1->forw;
			if (r4) {
				if (r4->op == PSEC)
					r4 = r4->forw;
				if (r4->op == CODE || r4->op == DATA)
					r1->op = r4->op;
			}
			if (cur == r1->op) {
				if (r1->forw->op == PSEC)
					r4 = r1->forw->forw;
				else
					r4 = r1->forw;
				r1->back->forw = r4;
				r4->back = r1->back;
				r1 = r1->back;
			} else
				cur = r1->op;
		}
	}
#endif
}

/*
 * p is a jump; if the target tests a value whose outcome is known here,
 * jump directly to the destination of that test.
 */
static void
redunbr(struct node *p)
{
	register struct node *t;
	register char *a;
	char *b;
	int ty;

	if ((t = p->ref) == 0)
		return;
	t = nonlab(t);
	if (t == 0)
		return;
	if (t->op == TST) {
		singop(t);
		strcpy(RT2, "#0");
	} else if (t->op == CP)
		dualop(t);
	else
		return;
	if (t->forw == 0 || t->forw->op != CJP)
		return;
	ty = dest(t);
	a = findcon(RT1, ty);
	b = findcon(RT2, ty);
	t = t->forw;
	if (compare(t->subop, b, a, ty) <= 0)
		return;
	nredunj++;
	nchange++;
	decref(p->ref);
	p->ref = t->ref;
	p->labno = t->labno;
	p->ref->refc++;
}

/* known value of the operand held in regs[n] */
static char *
findcon(char *p, int t)
{
	register int r;

	if (*p == '#')
		return p;
	r = isreg(p);
	if (r >= 0)
		return regs[r + t];
	if (equstr(p, conloc))
		return conval;
	return p;
}

/*
 * Evaluate the condition cc between the constants a and b (strings
 * "#n" or "#n+sym"): 1 true, 0 false, -1 unknown.
 */
static int
compare(int cc, char *a, char *b, int type)
{
	uint32_t ua;
	int32_t va, vb;

	if (*a++ != '#' || *b++ != '#')
		return -1;
	ua = 0;
	while (*b >= '0' && *b <= '9') {
		ua *= 10;
		ua += *b++ - '0';
	}
	vb = ua;
	ua = 0;
	while (*a >= '0' && *a <= '9') {
		ua *= 10;
		ua += *a++ - '0';
	}
	va = ua;
	if (*a == '+')
		a++;
	if (*b == '+')
		b++;
	for (;;) {
		if (*a++ != *b)
			return -1;
		if (!*b++)
			break;
	}
	if (cc >= 6) {			/* unsigned: made comparable as signed longs */
		if (type == TL) {
			va ^= 0x80000000U;
			vb ^= 0x80000000U;
		} else {
			va &= type == TB ? 0xffL : 0xffffL;
			vb &= type == TB ? 0xffL : 0xffffL;
		}
	} else if (type == TB) {
		va = (signed char)va;
		vb = (signed char)vb;
	} else if (type != TL) {
		va = (short)va;
		vb = (short)vb;
	}
	switch (cc) {
	case 0: return va == vb;
	case 1: return va != vb;
	case 2: return va <= vb;
	case 3: return va >= vb;
	case 4: return va < vb;
	case 5: return va > vb;
	case 6: return va < vb;
	case 7: return va > vb;
	case 8: return va <= vb;
	case 9: return va >= vb;
	}
	return -1;
}

static void
setcon(char *val, char *loc, int type)
{
	register char *l, *v, *d;

	l = loc;
	v = val;
	if (*v == '#' && natural(l) && strlen(l) < sizeof conloc && strlen(v) < sizeof conval) {
		conlen = type == TB ? 1 : type == TW ? 2 : 4;
		for (d = conloc; (*d++ = *l++);)
			;
		for (d = conval; (*d++ = *v++);)
			;
	}
}

int
equstr(char *a, char *b)
{
	for (;;) {
		if (*a++ != *b)
			return 0;
		if (!*b++)
			return 1;
	}
}

static void
setcc(char *s)
{
	register char *q;

	if (!natural(s) || strlen(s) >= sizeof ccloc)
		ccloc[0] = 0;
	else
		for (q = ccloc; (*q++ = *s++);)
			;
}

/* a location that stays the same while registers change */
static int
natural(char *s)
{
	if (*s == '@')
		return 0;
	while (*s++)
		;
	s -= 2;
	if (*s == ')') {
		if (*--s != 'p')
			return 0;
		if (*--s != 'f')
			return 0;
	}
	return 1;
}


/* ZEUS 3.21: is the node a jump (JP, JPX, CJP)? (the name a guess) */
int
isjump(struct node *p)
{
	char op;

	op = p->op;
	if (op == JP || op == JPX || op == CJP)
		return 1;
	return 0;
}
