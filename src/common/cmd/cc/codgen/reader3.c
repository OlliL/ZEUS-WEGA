/*
 * reader3.c - the program and the driver of the code generation: p2init, commands of the intermediate file, order of the trees, stores, conditional branches
 */
#include "mfile3"

#define SCONV	110

extern void allocinit();
extern NODE *argprep();
extern int callflag;
extern void cbranch();
extern char *cnames[];
extern void codgen();
extern void constore();
extern void d12kout();
extern void d3kreset();
extern NODE *deltrees[];
extern void mkdope();
extern void ffld();
extern void fwalk();
extern void init();
extern int lmulflag;
extern void markcall();
extern int deli;
extern int nerrors;
extern int nlabsave;
extern int nparm;
extern int nrecur;
extern int oflag;
extern void prcook();
extern int regA;
extern int regB;
extern int regC;
extern int regD;
extern int regE;
extern int regF;
extern int regG;
extern int regmask;
extern int regtop;
extern void p2compile();
extern void stoarg();
extern void store();
extern void tcheck();
extern void tinit();
static char sccsid[] = "@(#)reader3.c\t1.3  11/28/84 - Zilog Inc";
int fflag = 0;			/* option -F: Fortran, functions with ENTRY points (ZEUS 3.21; the name is a guess) */
char funcname[10] = { 0 };	/* the name of an ENTRY (command N), written by fbegin (the name is a guess) */
char *ferrmsg = "intermediate file format error";	/* (the name is a guess) */
int lmulflag = 0;
int pflag = 0;
int rflag = 0;
int eflag = 0;
int oflag = 0;

long baseoff = 0;
long maxtemp = 0;



#define FREE_	100


/* the relation that is true when the one in the index is false */


static void delstrip();
static void delay2();
static int delay1();
static void parmwalk();

extern char *strcpy(), *strcat();

/* the file base with the suffix; the pass cannot do without it */
static FILE *
openfile(base, suffix)
	char *base, *suffix;
{
	char buf[256];
	FILE *f;

	if (strlen(base) > sizeof buf - 3)
		cerror("file name too long");
	strcat(strcpy(buf, base), suffix);
	f = fopen(buf, "r");
	if (f == 0) {
		fprintf(stderr, "codgen: cannot open %s\n", buf);
		exit(1);
	}
	return f;
}

/* the p2init: the number of the first argument that is no option, or 0 */
int
p2init(argc, argv)
	int argc;
	char **argv;
{
	register int i;
	register char *cp;

	for (i = 1; i < argc; i++) {
		cp = argv[i];
		if (*cp == '-') {
			while (*++cp) {
				switch (*cp) {
				case 'l':
					lflag++;
					break;
				case 'e':
					eflag++;
					break;
				case 'F':
					fflag++;
					break;
				case 'O':
					oflag++;
					break;
				case 'M':
					i++;
					break;
				case 'E':
					setbuf(stdin, ibuf);
					i++;
					stfile = openfile(argv[i], ".S");
					setbuf(stfile, sbuf);
					fread(&stg, 4, 1, stfile);
					stpos = ftell(stfile);
					dfile = openfile(argv[i], ".D");
					setbuf(dfile, dbuf);
					break;
				case 'p':
					pflag++;
					break;
				case 'R':
					rflag++;
					break;
				case 'a':
				case 'f':
				case 'o':
				case 'r':
				case 's':
				case 't':
				case 'u':
				case 'x':
				case 'y':
					break;
				default:
					uerror("bad option: %c", *cp);
				}
			}
		} else
			cerror("invalid command line");
	}
	hdrout();
	mkdope();
	setrew();
	return 0;
}

/* the state of the run */
void
init()
{
	regD = 1;
	fregs = 8;
	ffregs = 4;
	regG = 0;
	regA = 7;
	regB = 0x10;
	regC = 0x13;
	frame0 = 0;
	maxoff = 0;
	maxtemp = 0;
	parmax = 0;
	minreg = REGVLAST;
	maxreg = F7;
	regtop = REGVLAST;
	regmask = (regtop - 1) & ~1;
	regreset(0);
	nparmtab = 0;
	parmtab[nparmtab].sym = 0;
	parmtab[nparmtab].reg = -1;
	regtabinit();
	rsinit();
	rsbuild();
	nftab = 0;
	ftab[0].a = -1;
	ftab[0].b = -1;
}

int
mainp2(argc, argv)
	int argc;
	char *argv[];
{
	register int temp;
	register int c;
	register NODE *p;
	register int n;
	register char *cp;
	register int a, b;
	char ch;

	p2init(argc, argv);
	tinit();
	for (; (c = getchar()) > 0; ) {
		switch (c) {
		case '{':
			init();
			mkhash();
			nlabsave = rdin(10);
			frame0 = rdin(10);
			maxoff = rdin(10) << 3;
			maxoff += frame0 << 3;
			nparm = rdin(10);
			nlcheck();
			if (!rdsym())
				cerror("error in reading symbol table file");
			if (!rddata())
				cerror("error in reading data file");
			continue;
		case '}':
			SETOFF(parmax, ALSTACK);
			SETOFF(maxoff, ALSTACK);
			efcode();
			nlcheck();
			allocinit(symtab);
			continue;
		case '[':
			baseoff = rdin(10);
			regE = rdin(10);
			regF = rdin(10);
			if (rflag) {
				regE = REGVLAST;
				regF = 0x17;
			}
			nlcheck();
			if (baseoff > parmax)
				parmax = baseoff;
			if (minreg > regE)
				minreg = regE;
			if (maxreg > regF)
				maxreg = regF;
			continue;
		case '.':
			/* compile code for an expression */
			rdline();
			endline(1);
			paroff = baseoff;
			tmpoff = 0;
			p = eread();
			p2compile(p);
			continue;
		case 'N':
			/* the name of an ENTRY (ZEUS 3.21, Fortran) */
			if ((ch = getchar()) != '\t')
				cerror(ferrmsg);
			for (cp = funcname; (*cp = getchar()) != '\t'; )
				if (++cp > &funcname[8])
					cerror(ferrmsg);
			*cp = '\0';
			nlcheck();
			continue;
		case 'L':
			temp = rdin(10);
			deflab(temp);
			nlcheck();
			if (nparm <= 0)
				rsfreeall(1);
			if (rflag)
				regreset(1);
			continue;
		case 'B':
			temp = rdin(10);
			branch(temp);
			nlcheck();
			continue;
		case 'F':
			fcmd(rdin(10));
			nlcheck();
			continue;
		case ']':
			nlcheck();
			continue;
		case 'R':
			a = rdin(10);
			b = rdin(10);
			if (b > 0)
				rcmd(a, b, 0);
			else
				rcmd(a, b, (int)rdin(10));
			nlcheck();
			continue;
		case 'S':
			scmd((int)rdin(10));
			nlcheck();
			continue;
		case 'T':
			tcmd((int)rdin(10));
			nlcheck();
			continue;
		case '#':
			while ((ch = getchar()) != '\n')
				;
			continue;
		case 'C':
			while ((ch = getchar()) == ' ')
				continue;
			ungetc(ch, stdin);
			n = rdin(10);
#ifdef SEG
			printf("\t.psec data\n");
#endif
			printf("\t.data\n");
			printf("\t.even\n");
			printf("L%d:\n", n);
			rdin(10);
			while ((ch = getchar()) != '\n') {
				ungetc(ch, stdin);
				n = rdin(10);
				printf("\t.addr\tL%d\n", n);
			}
#ifdef SEG
			printf("\t.psec\n");
			printf("\t.code\n");
#else
			printf("\t.code\n");
#endif
			continue;
		case '/':
			putchar(c);
			while (putchar(getchar()) != '\n')
				;
			continue;
		default:
			cerror(ferrmsg);
		}
	}
	/* EOF */
	while ((ch = getc(dfile)) != -1) {
		ungetc(ch, dfile);
		rddata();
	}
	endrun();
	return nerrors;
}

/* the line of the command `.`: the line number and the name of the file (ZEUS 3.21; the name is a guess) */
rdline()
{
	register char *cp;
	register int c;

	lineno = rdin(10);
	cp = ftitle;
	while ((c = getchar()) != '\n' && c != EOF)
		if (cp < &ftitle[sizeof ftitle - 1])
			*cp++ = c;
	*cp = '\0';
}


#define D3K2F	2


/* a statement of the intermediate file: a function head, a switch, or an expression tree */
void
p2compile(p)
	register NODE *p;
{
	int tag;

	nrecur = 0;
	if (p->in.op == PROC) {
		mapnm(p->in.left);
		fbegin(p->in.left->in.sname);
		fwalk(p->in.right, parminit, 0);
		tfree(p);
		return;
	}
	if (p->in.op == UPROC) {
		mapnm(p->in.left);
		fbegin(p->in.left->in.sname);
		tfree(p);
		return;
	}
	if (p->in.op == SWTCH) {
		if (p->in.left->in.op == TEMP) {
			tag = p->in.left->tn.rval;
			fixtemp(p->in.left);
			if (p->in.left->in.op == REG && findtemp(tag) < 0)
				tabclear(tag);
		} else {
			tag = p->in.left->in.left->tn.rval;
			fixtemp(p->in.left->in.left);
			if (p->in.left->in.left->in.op == REG && findtemp(tag) < 0)
				tabclear(tag);
		}
		gswitch(p);
		tmpcleanup();
		tfree(p);
		return;
	}
	delay(p);
	reclaim(p, RNULL, 0);
	tcheck();
}


/* a statement tree */
void
delay(p)
	register NODE *p;
{
	/* look in all legal places for COMOP's and ++ and -- ops to delay */
	register int i, ret, sz;
	long off;

	sz = ret = 0;
	deli = 0;
	if (p->in.op == RET) {
		switch (p->in.type) {
		case FLOAT:
		case DOUBLE:
		case STRTY:
		case UNIONTY:
			break;
		default:
			ret++;
			sz = szty(p->in.type);
			off = freetemp(sz) / SZCHAR;
		}
	}
	fwalk(p, mapnm, 0);
	walkf(p, mapregs);
	canon2(p);
	/* look for visible COMOPS, and rewrite repeatedly */
	while (delay1(p))
		;

	/* look for visible, delayable ++ and -- */
	deli = 0;
	delay2(p);
	codgen(p, FOREFF);	/* do what is left */
	if (ret && deli) {
		printf("/* delay */\n");
		if (sz == 2) {
#ifdef SEG
			printf("\tldl\t_stkseg+~L1+%ld(fp),rr2\n", off);
#else
			printf("\tldl\t~L1+%ld(fp),rr2\n", off);
#endif
			rfree(R2, LONG);
		} else {
#ifdef SEG
			printf("\tld\t_stkseg+~L1+%ld(fp),r2\n", off);
#else
			printf("\tld\t~L1+%ld(fp),r2\n", off);
#endif
			rfree(R2, INT);
		}
	}
	if (deli > 0)
		for (i = 0; i < deli; i++)
			codgen(deltrees[i], FOREFF);	/* do the rest */
	if (ret && deli) {
		printf("/* delay */\n");
		if (sz == 2)
#ifdef SEG
			printf("\tldl\trr2,_stkseg+~L1+%ld(fp)\n", off);
#else
			printf("\tldl\trr2,~L1+%ld(fp)\n", off);
#endif
		else
#ifdef SEG
			printf("\tld\tr2,_stkseg+~L1+%ld(fp)\n", off);
#else
			printf("\tld\tr2,~L1+%ld(fp)\n", off);
#endif
	}
}

/* look for a COMOP that can be done first: 1 if a rewrite happened */
static int
delay1(p)
	register NODE *p;
{	/* look for COMOPS */
	register int o, ty;
	register NODE *q;

	o = p->in.op;
	ty = optype(o);
	if (ty == LTYPE)
		return 0;
	if (ty == UTYPE)
		return delay1(p->in.left);
	switch (o) {
	case QUEST:
	case ANDAND:
	case OROR:
		/* don't look on RHS */
		return delay1(p->in.left);
	case COMOP:	/* the meat of the routine */
		delay(p->in.left);	/* completely evaluate the LHS */
		/* rewrite the COMOP */
		q = p->in.right;
		ncopy(p, p->in.right);
		q->in.op = FREE;
		return 1;
	}
	return delay1(p->in.left) || delay1(p->in.right);
}

static void
delstrip(p)
	register NODE *p;
{
	register int o;
	register NODE *q;

	o = p->in.op;
	if (o == INCR || o == DECR) {
		p->in.right->in.op = FREE;
		q = p->in.left;
		*p = *p->in.left;
		q->in.op = FREE;
	}
}

static void
delay2(p)
	register NODE *p;
{
	/* look for delayable ++ and -- operators */
	register int o, ty;
	register NODE *q;

	o = p->in.op;
	switch (o) {
	case QUEST:
	case ANDAND:
	case OROR:
	case COMOP:
	case CALL:
	case UNARY CALL:
	case FORTCALL:
	case UNARY FORTCALL:
	case NOT:
	case STCALL:
	case UNARY STCALL:
		/* for the moment, don't delay past a conditional context, or
		   inside of a call */
		return;
	case INCR:
	case DECR:
		if (deli < DELAYS) {
			q = tcopy(p);
			walkf(q->in.left, delstrip);
			walkf(q->in.right, delstrip);
			deltrees[deli++] = q;
			q = p->in.left;
			p->in.right->in.op = FREE;	/* zap constant */
			ncopy(p, q);
			q->in.op = FREE;
		}
		break;
	case CBRANCH:
		return;
	}
	ty = optype(p->in.op);
	if (ty == BITYPE)
		delay2(p->in.right);
	if (ty != LTYPE)
		delay2(p->in.left);
}

/* generate the code for p: stores first, then the tree itself */
void
codgen(p, cookie)
	register NODE *p;
	register int cookie;
{
	/* generate the code for p;
	   order may call codgen recursively */
	/* cookie is used to describe the context */
	for (;;) {
		p = canon(optim(p));
		stotree = NIL;
		store(p);
		lmulflag = 0;
		if (stotree == NIL)
			break;
		/* because it's minimal, can do w.o. stores */
		order(stotree, stocook);
	}
	order(p, cookie);
}

/* print a cookie (debug) */
char *cnames[] = {		/* 0x120 */
	"SANY", "SAREG", "STAREG", "SBREG", "STBREG", "SCC", "SNAME", "SCON", "SFLD", "SOREG", "STARNM", "STARREG",
	"INTEMP", "FORARG", "SWADD", 0
};

void
prcook(cookie)
	register int cookie;
{
	register int i, flag;

	/* print a nice-looking description of cookie */
	if (cookie & SPECIAL) {
		switch (cookie) {
		case SZERO:
			printf("SZERO");
			break;
		case SSCON:
			printf("SSCON");
			break;
		case SICON:
			printf("SICON");
			break;
		default:
			printf("SPECIAL+%%%0.2x", cookie & ~SPECIAL);
		}
		return;
	}
	flag = 0;
	for (i = 0; cnames[i]; i++)
		if (cookie & (1 << i)) {
			if (flag)
				putchar('|');
			flag++;
			printf(cnames[i]);
		}
	printf(" [%%%0.2x]", cookie);
}



/* x = (x *= y) of an x that is no long: the product is long, its low word is stored */
void
lowword(p)
	register NODE *p;
{
	register NODE *q, *r;

	r = p->in.right;
	if (r->in.op != ASG MUL || (r->in.type != LONG && r->in.type != ULONG) || szty(p->in.left->in.type) == 2)
		return;
	q = talloc();
	ncopy(q, r);
	q->in.op = SCONV;
	q->in.left = r;
	q->in.type = p->in.left->in.type;
	p->in.right = q;
	p->in.type = q->in.type;
}

/* generate code for p; cook says in which form the result is wanted */
void
order(p, cook)
	register NODE *p;
	register int cook;
{
	register int o, ty, m;
	register int cookie;
	int m1;
	NODE *p1, *p2;

again:
	cookie = cook;
	rcount();
	p = argprep(p, cookie);
	p = canon(p);
	rallo(p, p->in.rall);
	o = p->in.op;
	ty = optype(o);
	switch (m = p->in.op) {
	case MUL:
	case ASG MUL:
		if (p->in.right->in.op == OREG && p->in.left->in.op == REG)
			p->in.right->in.rall = NOPREF;
	default:
		for (;;) {
			if ((m = match(p, cookie)) == MDONE)
				goto cleanup;
			else if (m == NOMATCH) {
				if (!(cookie = nextcook(p, cookie)))
					goto nomat;
				continue;
			} else
				break;
		}
		break;
	case COMOP:
	case CBRANCH:
	case QUEST:
	case ANDAND:
	case OROR:
	case NOT:
	case UNARY CALL:
	case CALL:
	case UNARY STCALL:
	case STCALL:
	case UNARY FORTCALL:
	case FORTCALL:
	case RET:
		;
	}
	p1 = p->in.left;
	if (ty == BITYPE)
		p2 = p->in.right;
	else
		p2 = 0;
	switch (m) {
	default:
	nomat:
		cerror("no table entry for op %s", opst[p->in.op]);
	case RET:
		p = p->in.left;
		if (p->in.type == FLOAT || p->in.type == DOUBLE) {
			p->in.rall = MUSTDO|F0;
			order(p, INTBREG);
			tfree(p);
			return;
		}
		cook = INTAREG;
		goto again;
	case CBRANCH:
		o = p2->tn.lval;
		cbranch(p1, -1, o);
		p2->in.op = FREE;
		p->in.op = FREE;
		return;
	case COMOP:
		codgen(p1, FOREFF);
		p2->in.rall = p->in.rall;
		codgen(p2, cookie);
		ncopy(p, p2);
		p2->in.op = FREE;
		goto cleanup;
	case QUEST:
		cbranch(p1, -1, m = getlab());
		p2->in.left->in.rall = p->in.rall;
		if (p2->in.type == DOUBLE || p2->in.type == FLOAT)
			codgen(p2->in.left, INTBREG);
		else
			codgen(p2->in.left, INTAREG);
		p2->in.right->in.rall = p2->in.left->tn.rval | MUSTDO;
		reclaim(p2->in.left, RNULL, 0);
		cbgen(0, m1 = getlab(), 'I');
		deflab(m);
		rfreeall(1);
		if (p2->in.type == DOUBLE || p2->in.type == FLOAT)
			codgen(p2->in.right, INTBREG);
		else
			codgen(p2->in.right, INTAREG);
		deflab(m1);
		rnforget();	/* what only one of the two ways has loaded is not known (issue #557) */
		rfreeall(0);
		p->in.op = REG;
		p->tn.lval = 0;
		p->tn.rval = p2->in.right->tn.rval;
		tfree(p2->in.right);	/* the type stays that of the expression: u in x ? u : i, i int, is unsigned */
		p2->in.op = FREE;
		goto cleanup;
	case ANDAND:
	case OROR:
	case NOT:
		cbranch(p, -1, m = getlab());
		p->in.op = CCODES;
		p->bn.label = m;
		order(p, INTAREG);
		goto cleanup;
	case FLD:
		if (p1->in.op == UNARY MUL) {
			offstar(p1->in.left);
			goto again;
		}
	case UNARY MINUS:
		if (o == SCONV && p1->in.op == REG && p1->in.type != FLOAT && szty(p->in.type) == szty(p1->in.type) &&
		    tbytes(p->in.type) == tbytes(p1->in.type)) {	/* nothing to convert, no template */
			p1->in.type = p->in.type;
			ncopy(p, p1);
			p1->in.op = FREE;
			goto cleanup;
		}
		if (p1->in.type == FLOAT || p1->in.type == DOUBLE) {
			order(p1, INTBREG);
			goto again;
		}
		order(p1, INAREG);
		goto again;
	case NAME:
		if (o == REG)
			goto nomat;
		order(p, INTAREG);
		goto again;
	case INIT:
		uerror("illegal initialization: order()");
		return;
	case UNARY FORTCALL:
		p->in.right = 0;
	case FORTCALL:
		o = p->in.op = UNARY FORTCALL;
		if (gencall(p, cookie))
			goto nomat;
		goto cleanup;
	case UNARY CALL:
		p->in.right = 0;
	case CALL:
		o = p->in.op = UNARY CALL;
		if (gencall(p, cookie))
			goto nomat;
		goto cleanup;
	case UNARY STCALL:
		p->in.right = 0;
	case STCALL:
		o = p->in.op = UNARY STCALL;
		if (genscall(p, cookie))
			goto nomat;
		goto cleanup;
	case UNARY MUL:
		if (cook == FOREFF) {
			order(p->in.left, FOREFF);
			p->in.op = FREE;
			return;
		}
#ifdef SEG
		offstar(p);
		if (p->in.op != UNARY MUL)
			goto cleanup;
#else
		offstar(p->in.left);
#endif
		goto again;
	case INCR:
		if (cook & FOREFF) {
			p->in.op = p->in.op == INCR ? ASG PLUS : ASG MINUS;
			goto again;
		}
		p1 = tcopy(p);
		reclaim(p->in.left, RNULL, 0);
		p->in.left = p1;
		p1->in.op = p->in.op == INCR ? ASG PLUS : ASG MINUS;
		p->in.op = p->in.op == INCR ? MINUS : PLUS;
		goto again;
	case STASG:
		if (setstr(p))
			goto again;
		goto nomat;
	case ASG PLUS:
		if (setasop(p))
			goto again;
		p2 = tcopy(p);
		p->in.op = ASSIGN;
		reclaim(p->in.right, RNULL, 0);
		p->in.right = p2;
		lowword(p);
		p = canon(p);
		rallo(p, p->in.rall);
		if (p->in.type == DOUBLE || p->in.type == FLOAT)
			order(p2->in.left, INTBREG);
		else
			order(p2->in.left, INTAREG);
		if (p->in.type == DOUBLE || p->in.type == FLOAT)
			order(p2, INTBREG);
		else
			order(p2, INTAREG);
		goto again;
	case ASSIGN:
		if (setasg(p))
			goto again;
		goto nomat;
	case BITYPE:
		if (setbin(p))
			goto again;
		switch (o) {
		case PLUS:
		case MINUS:
		case MUL:
		case AND:
		case OR:
		case ER:
		case DIV:
		case MOD:
		case LS:
		case RS:
			p->in.op = o + 1;
			goto again;
		}
		goto nomat;
	}

cleanup:
	if (cook & FOREFF) {
		reclaim(p, RNULL, 0);
		return;
	}
	if (p->in.op == FREE)
		return;
	if (tshape(p, cook))
		return;
	if ((m = match(p, cook)) == MDONE)
		return;
	if (lastchance(p, cook))
		goto again;
	goto nomat;
}

/* find the subtree of p that has to be stored: the result is stotree / stocook */
void
store(p)
	register NODE *p;
{
	register int o, ty;

	/* find a subtree of p which should be stored */
	o = p->in.op;
	ty = optype(o);
	if (ty == LTYPE)
		return;
	switch (o) {
	case UNARY CALL:
	case UNARY FORTCALL:
	case UNARY STCALL:
		callflag++;
		break;
	case UNARY MUL:
		if asgop(p->in.left->in.op)
			stoasg(p->in.left);
		break;
	case CALL:
	case FORTCALL:
	case STCALL:
		store(p->in.left);
		stoarg(p->in.right, o);
		callflag++;
		return;
	case COMOP:
		markcall(p->in.right);
		if (p->in.right->in.su > fregs || p->in.right->in.fsu > ffregs) {
			stotree = p;
			stocook = INTEMP;
		}
		store(p->in.left);
		return;
	case ANDAND:
	case OROR:
	case QUEST:
		markcall(p->in.right);
		if (p->in.right->in.su > fregs || p->in.right->in.fsu > ffregs) {
			stotree = p;
			stocook = INTEMP;
		}
		constore(p->in.left);
		return;
	case NOT:
	case CBRANCH:	/* to prevent complicated expressions on the LHS from being stored */
		constore(p->in.left);
		return;
	case MUL:
	case ASG MUL:
	case DIV:
	case ASG DIV:
	case MOD:
	case ASG MOD:
		/* the long ones are calls of a library function */
		if (p->in.left->in.type == LONG || p->in.left->in.type == ULONG)
			if (lmulflag++) {
				stotree = p;
				stocook = INTEMP;
			}
		break;
	}
	if (ty == UTYPE) {
		store(p->in.left);
		return;
	}
	if asgop(p->in.right->in.op)
		stoasg(p->in.right);
	if (p->in.su > fregs || p->in.fsu > ffregs)	/* must store */
		mkadrs(p);	/* set up stotree and stocook to subtree that must be stored */
	store(p->in.right);
	store(p->in.left);
}

/* store conditional expressions: not inside a conditional context */
void
constore(p)
	register NODE *p;
{
	/* store conditional expressions */
	/* the point is, avoid storing expressions in conditional
	   conditional context, since the evaluation order is predetermined */
	switch (p->in.op) {
	case QUEST:
	case ANDAND:
	case OROR:
		markcall(p->in.right);
	case NOT:
		constore(p->in.left);
		return;
	}
	store(p);
}

/* count the calls below p */
void
markcall(p)
	register NODE *p;
{
	/* mark off calls below the current node */
again:
	switch (p->in.op) {
	case CALL:
	case UNARY CALL:
	case FORTCALL:
	case UNARY FORTCALL:
	case STCALL:
	case UNARY STCALL:
		callflag++;
		return;
	}
	switch optype(p->in.op) {
	case BITYPE:
		markcall(p->in.right);
	case UTYPE:
		p = p->in.left;
		goto again;
	case LTYPE:
		return;
	}
}

/* store the arguments of a call */
void
stoarg(p, calltype)
	register NODE *p;
	int calltype;
{
	/* arrange to store the args */
	if (p->in.op == CM) {
		stoarg(p->in.left, calltype);
		p = p->in.right;
	}
	callflag = 0;
	store(p);
	if (callflag) {	/* prevent two calls from being active at once */
		stotree = p;
		stocook = INTEMP;
		store(p);	/* do again to preserve bottom up nature.... */
	}
}

/* evaluate p for the truth value and jump to true or false; a label < 0 means to fall through */
int negrel[] = { NE, EQ, GT, GE, LT, LE, UGT, UGE, ULT, ULE, FNE, FEQ, FGT, FGE, FLT, FLE };	/* 0x274 */

void
cbranch(p, true, false)
	register NODE *p;
	int true, false;
{
	register int o;
	register int lab, flab, tlab;

	/* evaluate p for truth value, and branch to true or false
	   accordingly: label <0 means fall through */
	lab = -1;
	switch (o = p->in.op) {
	case EQ:
	case NE:
	case LE:
	case LT:
	case GE:
	case GT:
	case ULE:
	case ULT:
	case UGE:
	case UGT:
	case FEQ:
	case FNE:
	case FLE:
	case FLT:
	case FGE:
	case FGT:
		if (true < 0) {
			o = p->in.op = negrel[o - EQ];
			true = false;
			false = -1;
		}
		if (p->in.right->in.op == ICON && p->in.right->tn.lval == 0 && p->in.right->in.sname == 0) {
			switch (o) {
			case UGT:
			case ULE:
				o = p->in.op = o == UGT ? NE : EQ;
				break;
			case EQ:
			case NE:
			case LE:
			case LT:
			case GE:
			case GT:
			case FEQ:
			case FNE:
			case FLE:
			case FLT:
			case FGE:
			case FGT:
				break;
			case UGE:
				/* always true; the left side is still evaluated */
				codgen(tcopy(p->in.left), FOREFF);
				cbgen(0, true, 'I');	/* unconditional branch */
				goto uncond;
			case ULT:
				codgen(tcopy(p->in.left), FOREFF);
				goto uncond;
			default:
				goto uncond;
			}
		}
		p->bn.label = true;
		codgen(p, FORCC);
	uncond:
		if (false >= 0)
			cbgen(0, false, 'I');
		reclaim(p, RNULL, 0);
		return;
	case ANDAND:
		lab = false < 0 ? getlab() : false;
		cbranch(p->in.left, -1, lab);
		cbranch(p->in.right, true, false);
		if (false < 0)
			deflab(lab);
		p->in.op = FREE;
		rfreeall(1);
		return;
	case OROR:
		lab = true < 0 ? getlab() : true;
		cbranch(p->in.left, lab, -1);
		cbranch(p->in.right, true, false);
		if (true < 0)
			deflab(lab);
		p->in.op = FREE;
		rfreeall(1);
		return;
	case COMOP:
		codgen(p->in.left, FOREFF);
		p->in.op = FREE;
		cbranch(p->in.right, true, false);
		return;
	case QUEST:
		flab = false < 0 ? getlab() : false;
		tlab = true < 0 ? getlab() : true;
		cbranch(p->in.left, -1, lab = getlab());
		cbranch(p->in.right->in.left, tlab, flab);
		deflab(lab);
		rfreeall(1);
		cbranch(p->in.right->in.right, true, false);
		if (true < 0)
			deflab(tlab);
		if (false < 0)
			deflab(flab);
		rfreeall(1);
		p->in.right->in.op = FREE;
		p->in.op = FREE;
		return;
	case NOT:
		cbranch(p->in.left, false, true);
		p->in.op = FREE;
		return;
	case ICON:
	icon:
		/* a static has no name but the label -rval */
		if (p->tn.lval || p->in.sname || p->tn.rval < 0 && p->in.op == ICON) {
			/* addresses of C objects are never 0 */
			if (true >= 0)
				cbgen(0, true, 'I');
		} else if (false >= 0)
			cbgen(0, false, 'I');
		p->in.op = FREE;
		return;
	case ASSIGN:
		/* WEGA: x = constant: the truth value is known */
		if (p->in.right->in.op == ICON) {
			NODE *c;

			c = tcopy(p->in.right);
			order(p, FOREFF);
			p = c;
			goto icon;
		}
	default: {
		int t;

		t = p->in.type;
		/* get condition codes */
		codgen(p, FORCC);
		if (t == FLOAT || t == DOUBLE) {
			if (true >= 0)
				cbgen(FNE, true, 'I');
			if (false >= 0)
				cbgen(true >= 0 ? 0 : FEQ, false, 'I');
		} else {
			if (true >= 0)
				cbgen(NE, true, 'I');
			if (false >= 0)
				cbgen(true >= 0 ? 0 : EQ, false, 'I');
		}
		reclaim(p, RNULL, 0);
	}
	}
}

void
rcount()
{	/* count recursions */
	if (++nrecur > NRECUR)
		cerror("expression causes compiler loop: try simplifying");
}

/* the fields that are not on the left of an assignment become mask and shift */
void
ffld(p, down, down1, down2)
	NODE *p;
	int down;
	int *down1, *down2;
{
	register NODE *shp;
	register int s, o, v, ty;

	/* look for fields that are not in an lvalue context, and rewrite them... */
	*down1 = asgop(p->in.op);
	*down2 = 0;
	if (down || p->in.op != FLD)
		return;
	ty = szty(p->in.type) == 2 ? LONG : INT;
	v = p->tn.rval;
	s = UPKFSZ(v);
	o = szty(p->in.type) * SZINT - s - UPKFOFF(v);	/* amount to shift */

	/* make & mask part */
	p->in.left->in.type = ty;
	p->in.op = AND;
	p->in.right = talloc();
	p->in.right->in.op = ICON;
	p->in.right->in.rall = NOPREF;
	p->in.right->in.type = ty;
	p->in.right->tn.lval = 1;
	p->in.right->tn.rval = 0;
	p->in.right->in.sname = 0;
	p->in.right->tn.lval <<= s;
	p->in.right->tn.lval--;

	/* now, if a shift is needed, do it */
	if (o != 0) {
		shp = talloc();
		shp->in.op = RS;
		shp->in.rall = NOPREF;
		shp->in.type = ty;
		shp->in.left = p->in.left;
		shp->in.right = talloc();
		shp->in.right->in.op = ICON;
		shp->in.right->in.rall = NOPREF;
		shp->in.right->in.type = ty;
		shp->in.right->tn.rval = 0;
		shp->in.right->tn.lval = o;	/* amount to shift */
		shp->in.right->in.sname = 0;
		p->in.left = shp;
	}
}

/* an indirection of a register plus a constant becomes an OREG */
void
oreg2(p)
	register NODE *p;
{
	register NODE *q;
	register int r;
	register struct sym *cp;
	register NODE *ql, *qr;
	long temp;
	int stw;

	if (p->in.op != UNARY MUL)
		return;
	q = p->in.left;
	if (q->in.op == REG) {
		temp = q->tn.lval;
		r = q->tn.rval;
		stw = 0;
		cp = 0;
	} else {
#ifdef SEG
		if (q->in.op != PLUS)
			return;
#else
		if (q->in.op != PLUS && q->in.op != MINUS)
			return;
#endif
		ql = q->in.left;
		qr = q->in.right;
#ifndef SEG
		if (ql->in.op == REG && qr->in.op == ICON) {
			temp = qr->tn.lval;
			if (q->in.op == MINUS)
				temp = -temp;
			r = ql->tn.rval;
			stw = 0;
			cp = qr->in.sname;
		} else
#endif
#ifdef SEG
		if (ql->in.op == ICON && qr->in.op == REG) {
#else
		if (q->in.op == PLUS && ql->in.op == ICON && qr->in.op == REG) {
#endif
			if (ql->tn.rval < 0) {
#ifdef SEG
				if (ql->in.sname && ql->in.sname->sclass == STATIC && !(SFISGLOBAL(ql->in.sname->sflags)))
#else
				if (ql->in.sname && ql->in.sname->sclass == STATIC && !(SFISGLOBAL(ql->in.sname->sflags)))
#endif
					stw = -ql->in.sname->soffset;
				else
					stw = ql->tn.rval;
			} else
				stw = 0;
			temp = ql->tn.lval;
			r = qr->tn.rval;
			cp = ql->in.sname;
		} else
			return;
	}
	if (notoff(r))
		return;
	p->in.op = OREG;
	p->tn.rval = r;
	p->tn.lval = temp;
	p->stn.stsize = stw;
	p->in.sname = cp;
	tfree(q);
}

/* put p in canonical form: fields, OREG nodes, register need */
NODE *
canon(p)
	register NODE *p;
{
	/* put p in canonical form */
	fwalk(p, ffld, 0);	/* look for field operators */
	walkf(p, oreg2);	/* look for and create OREG nodes */
	walkf(p, mycanon);	/* your own canonicalization routine(s) */
	walkf(p, sucomp);	/* do the Sethi-Ullman computation */
	return p;
}

/* a structure argument is stored through a temporary: STARG becomes an STASG to the stack */
NODE *
argprep(p, cookie)
	register NODE *p;
	register int cookie;
{
	register NODE *copy;
	struct optab fake;

	if (p->in.op == STARG && cookie == INTEMP) {
		copy = tcopy(p->in.left);
		walkf(p->in.left, recl2);
		tfree(p->in.left);
		ncopy(p->in.left = talloc(), p);
		p->in.left->in.op = STASG;
		p->in.left->in.type = INCREF(p->in.left->in.type);
		p->in.left->in.right = copy;
		fake.nx = 0;
		fake.needs = 0x100;
		if (!allo(p, &fake))
			cerror("bad STASG allocation");
		resc[0].in.type = UDECREF(p->in.left->in.type);
		p->in.left->in.left = tcopy(&resc[0]);
		return p->in.left;
	}
	return p;
}
