/*
 * rdr2.c - gopt: the readers of the symbol table file and of the intermediate file (../mip/rdr), the leaves of the trees
 */
static char sccsid[] __attribute__((unused)) = "@[$]rdr2.c\t1.3  03/04/83 16:01:05 Copr. 1981 Zilog Inc.";
#include "mfile2.h"

extern int nglob;
extern long nsymbytes, nasciibytes;
extern int nnumbytes, nmembytes;
extern int nsyms, nnums, nmems;
extern struct tagent tagtab[];
extern long gsymbytes, gasciibytes, symbase;
extern int gnumbytes, gnumcount;

#include "../mip/rdr"

/* a leaf of the tree from the file */
void
mapnm(NODE *p)
{

	if (eflag > 1)
		printf("mapnm, p->op=%d, p->rval=%d\n", p->in.op, p->tn.rval);
	if (p->in.op == NAME && p->tn.rval >= 0)
		mapsym(p);
	else if (p->in.op == ICON)
		p->in.sname = 0;
}

void
mkhash(void)
{
	(symtab = (struct sym *)tabzalloc((int)sizeof(struct sym), SYMSZ, 0))->nameoff = 0;
	symtab->sflags |= SFGLOBAL;
	symtab->sx14 = 0;
}
