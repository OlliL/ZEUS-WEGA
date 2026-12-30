/*
 * wrt3.c - text of the head of a function, its parameters
 */
#include "mfile3"

extern int mcountlab;
extern int structlab;
extern unsigned structsz;
static char sccsid[] __attribute__((unused)) = "@(#)wrt3.c\t1.2  8/28/84 - Zilog Inc";


/* the header of the assembler text */
void
hdrout(void)
{
#ifdef SEG
	printf("\t.seg\n\n");
	printf("\tsp\t\t:= rr14;\n");
	printf("\tfp\t\t:= r15;\n\n");
	printf("\t.psec data\n");
#else
	printf("\tsp\t\t:= r15;\n");
	printf("\tfp\t\t:= r15;\n\n");
#endif
	printf("\t.data\n\n");
}

void
endrun(void)
{
	endline(0);
}

/* with -l: the line directive for a source file with the extension .c */
void
endline(int f)
{
	register int n;
	register char *cp;

	if (lflag) {
		n = strlen(ftitle);
		cp = &ftitle[n];
		if (n && cp[-1] == '"')
			cp--;
		if ((cp - ftitle >= 2 && cp[-1] == 'c' && cp[-2] == '.') || f)
			printf("\t.line\t%d\t%s\t\n", lineno, ftitle);
	}
}

/* a formal parameter of the function: into its register, or noted for the entry code */
void
parminit(NODE *p, int down, int *down1, int *down2)
{
	(void)down;
	(void)down1;
	(void)down2;
	register int n, r, cls, t2, sz;
	register struct rs *q;
	struct sym *s;

	if (p->in.op != NAME)
		return;
	mapsym(p);
	sz = argsize(p);
	s = p->in.sname;
	n = s->sbyte5;
	r = s->stype;
	if (r == FLOAT || r == DOUBLE)
#ifdef SEG
		n -= 6;
#else
		n -= 5;
#endif
	else
		n -= 7;
	if (rflag && s->sclass == REGISTER && regvar[n].sym != s)
		s->sclass = 9;
	if (p->tn.lval < 0 && s->sclass != REGISTER && s->sclass != MOS)
		s->sbyte5 = -p->tn.lval;
	r = s->sbyte5;
	if (p->in.type == STRTY || p->in.type == UNIONTY) {
		if (sz == 1)
			t2 = 4;
		else if (sz == 2)
			t2 = 5;
		else
			t2 = p->in.type;
	} else
		t2 = p->in.type;
	cls = rclass(t2, r);
	if ((s->sclass == PARAM && p->tn.lval < 0) || s->sclass == REGISTER) {
		for (q = rsuse; q; q = q->next)
			if (q->reg == r) {
				q->busy = 0;
				goto got;
			}
		getreg(cls, r, RJAM, s);
		rfree(r, t2);
	got:
		if (s->sclass == REGISTER) {
			if (s->stype == DOUBLE || (s->stype == FLOAT && p->tn.lval < 0))
				printf("\tfldd\t%s,", rnames[r]);
			else if (s->stype == FLOAT)
				printf("\tflds\t%s,", rnames[r]);
			else {
				if (sz == 1)
					printf("\tld\t");
				else if (sz == 2)
					printf("\tldl\tr");
				printf("%s,", rnames[r]);
			}
			if (p->tn.lval < 0) {
				if (sz == 2)
					putchar('r');
				printf("%s\n", rnames[-p->tn.lval]);
				return;
			}
#ifdef SEG
				printf("_stkseg+~L2+%ld(fp)\n", p->tn.lval);
#else
				printf("~L2+%ld(fp)\n", p->tn.lval);
#endif
			return;
		}
		if (s->stype == STRTY) {
			if (sz == 1)
#ifdef SEG
				printf(SHORTL1(s->soffset / SZCHAR) ? "\tld\t|_stkseg+~L1+%ld|(fp),%s\n" : "\tld\t_stkseg+~L1+%ld(fp),%s\n", s->soffset / SZCHAR, rnames[r]);
#else
				printf("\tld\t~L1+%ld(fp),%s\n", s->soffset / SZCHAR, rnames[r]);
#endif
			else if (sz == 2)
#ifdef SEG
				printf(SHORTL1(s->soffset / SZCHAR) ? "\tldl\t|_stkseg+~L1+%ld|(fp),r%s\n" : "\tldl\t_stkseg+~L1+%ld(fp),r%s\n", s->soffset / SZCHAR, rnames[r]);
#else
				printf("\tldl\t~L1+%ld(fp),r%s\n", s->soffset / SZCHAR, rnames[r]);
#endif
			else
				cerror("structure argument too long");
			s->sflags &= ~SFPMEM;
			return;
		}
		if (fflag) {
			/* ZEUS 3.21, -F: the parameters of the current entry */
			if (ftab[nftab - 1].a < 0)
				ftab[nftab - 1].a = nparmtab;
			if (ftab[nftab - 1].b < nparmtab)
				ftab[nftab - 1].b = nparmtab;
		}
		if (nparmtab > 119)
			cerror("rinit: formal parameter array overflow");
		parmtab[nparmtab].reg = s->sbyte5;
		parmtab[nparmtab].sym = s;
		nparmtab++;
		parmtab[nparmtab].sym = 0;
		s->sflags &= ~SFPMEM;
		return;
	}
	if (s->sclass == PARAM && p->tn.lval >= 0)
		s->sflags |= SFPMEM;
	else if (s->sclass != PARAM)
		cerror("illegal class in PROC tree");
}

/* the exit of a function that returns a structure: copy it to the place the caller gave */
void
structretcode(void)
{
	if (structret) {
#ifdef SEG
		printf("\tldl\trr4,#L%d\n", structlab);
		printf("\tld\tr1,#%u\n", structsz);
		printf("\tldir\t@rr4,@r%s,r1\n", rnames[callreg(0)]);
		printf("\tldl\tr%s,#L%d\n", rnames[callreg(0)], structlab);
#else
		printf("\tld\tr4,#L%d\n", structlab);
		printf("\tld\tr1,#%u\n", structsz);
		printf("\tldir\t@r4,@%s,r1\n", rnames[callreg(0)]);
		printf("\tld\t%s,#L%d\n", rnames[callreg(0)], structlab);
#endif
	}
}

/* the head of a function: the label and the jumps to the entry code */
void
fbegin(struct sym *s)
{
	register int t;
	register char *cp, *np;

	endline(0);
	cp = fname;
	*cp++ = '_';
	for (np = ascii + s->nameoff; (*cp++ = *np++); )
		;
	if (!fflag || !nftab) {
		if (s->sclass == EXTDEF)
			printf("/*~~%s:*/\n", ascii + s->nameoff);
#ifdef SEG
		printf("\t.psec\n");
#endif
		printf("\t.code\n");
	}
	/* ZEUS 3.21, -F (Fortran): the further entries of a function share its entry label */
	if (!fflag || !nftab)
		entlab = getlab();
	jlab = getlab();
	if (fflag && *funcname) {
		printf("\t%s::\n", funcname);
		*funcname = '\0';
	}
	if (fflag && nftab) {
		printf("\tjpr\tL%d\n", jlab);
		printf("%s:", fname);
	} else
		printf("\t%s:", fname);
	if (s->sclass == EXTDEF)
		printf(":");
	if (!fflag || !nftab)
		printf("\n\t{\n\n");
	else
		printf("\n\n");
	t = s->stype;
	t = DECREF(t);
	structret = t == STRTY || t == UNIONTY;
	if (structret) {
		structlab = s->sx6;
		structsz = s->ssize / SZINT;
	}
	retlab = getlab();
	if (pflag) {
		mcountlab = s->soffset;
#ifdef SEG
		printf("\tpushl\t@sp,rr2\n\tldl\trr2,#L%d\n", mcountlab);
		printf("\tpushl\t@sp,rr2\n");
		printf("\tcall\tmcount\n\tinc\tfp,#4\n");
		printf("\tpopl\trr2,@sp\n");
#else
		printf("\tpush\t@sp,#L%d\n", mcountlab);
		printf("\tcall\tmcount\n\tinc\tsp,#2\n");
#endif
	}
	if (fflag) {
		/* the entry number in r0 (prolog chooses by it) */
		ftab[nftab].lab = jlab;
		printf("\tld\tr0,#%d\n", nftab++);
		if (nftab >= 20)
			cerror("out of space for fortran entries");
		ftab[nftab].a = -1;
		ftab[nftab].b = -1;
	}
	printf("\tjpr\tL%d\n", entlab);
	printf("L%d:\n", jlab);
}
