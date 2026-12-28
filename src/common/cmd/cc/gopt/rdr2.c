/*
 * rdr2.c - gopt: the readers of the symbol table file and of the intermediate file (../mip/rdr), the leaves of the trees
 */
static char sccsid[] = "@[$]rdr2.c\t1.3  03/04/83 16:01:05 Copr. 1981 Zilog Inc.";
#include "mfile2.h"

extern struct tagent tagtab[];

extern long rdin2();
extern int nglob;
extern long nsymbytes, nasciibytes;
extern int nnumbytes, nmembytes;
extern int nsyms, nnums, nmems;
extern void readsyms();
extern void readtab();
extern void readnums();
extern void readmems();
extern void sortsyms();
extern void mapsym();
extern long gsymbytes, gasciibytes, symbase;
extern int gnumbytes, gnumcount;

#include "../mip/rdr"

/* a leaf of the tree from the file */
void
mapnm(p)
	NODE *p;
{
	if (eflag > 1)
		printf("mapnm, p->op=%d, p->rval=%d\n", p->in.op, p->tn.rval);
	if (p->in.op == NAME && p->tn.rval >= 0)
		mapsym(p);
	else if (p->in.op == ICON)
		p->in.sname = 0;
}

/* the first entries of the symbol table */
void
mkhash()
{
	(symtab = (struct sym *)taballoc(SYMSZ, 0))->nameoff = 0;
	symtab->sflags |= SFGLOBAL;
	symtab->sx14 = 0;
}
