/*	maketerms.c - make terminal driving tables for nroff
 *
 *
 *	SCCS: @(#)maket.src	1.16
 *
 */


#include "terms.hd"	/* terminal table structure */
#include "stdio.h"
#include <stdlib.h>
#include <stdint.h>

/* maketerms (host only): ../../src/common/cmd/text/roff.d/terms.d/maketerms.c built for the host (hrun of
   ../release/hbin.sh; port rules: ../HANDOFF_wega_disasm.md). The file as WEGA writes it: sbp (an int), the struct
   termtable (9 ints, 240 pointers that hold offsets into the strings, zzz and a byte of padding: 500 bytes), the strings;
   big-endian, 2 bytes for an int and a pointer */
void puttab(FILE *fc, struct termtable *tab);

#ifndef unix
#define tso
#endif

#ifdef tso
#include "tab37.c"
#include "tablp.c"
#include "tabX.c"
#endif

/* host: the tables of the part as WEGA lays out their strings, made by mktabs.py (a codetab entry "\000" is read
   beyond its end into the string behind it). Built with PART1, PART2 and PART3 at once (the Makefile of terms.d runs
   ./maketerms once per part, hrun only sees the name): each run writes all the tables, each part with its own strings */
#ifdef PART1
#include "terms1.c"
#endif
#ifdef PART2
#include "terms2.c"
#endif
#ifdef PART3
#include "terms3.c"
#endif


#define SSIZE 2000	/* string output buffer size */
#ifdef unix
#define mkterm(pname, tname)	file = fopen(#pname,"w"); /* host: #pname (old cpp put the argument into "pname") */ \
				puttab(file, &tname); \
				fclose(file);
#endif
#ifdef tso
#define mkterm(pname, tname)	file = fopen("pname.t","w,BINARY"); \
				puttab(file, &tname); \
				fclose(file);
#endif


char *putstr(char *pt, int cnt);	/* it's down below */	/* host: a prototype */


struct termtable tbuf;	/* terminal structure output buffer */
char sbuf[SSIZE+1];	/* structure string output buffer */	/* host: one more: at the overflow the original writes its 0 behind (issue #575) */
int sbp;		/* string buffer pointer */
FILE *file;		/* file descriptor */


int main(void)
{
#ifdef PART1
	mkterm(tab300, t300)
	mkterm(tab300-12, t30012)
	mkterm(tab300s, t300s)
	mkterm(tab300s-12, t300s12)
	mkterm(tab37, t37)
	mkterm(tab382, t382)
	mkterm(tab4000A, t4000A)
#endif
#ifdef PART2
	mkterm(tab450, t450)
	mkterm(tab450-12, t45012)
	mkterm(tab832, t832)
	mkterm(taba1, ta1)
	mkterm(tablp, tlp)
	mkterm(tabtn300, ttn300)
	mkterm(tabX, tX)
#endif
#ifdef PART3
	mkterm(tab2631, t2631)
	mkterm(tab2631-c, t2631c)
	mkterm(tab2631-e, t2631e)
#endif
	return 0;	/* host: the end of main (WEGA: what r7 holds) */
#ifdef tso
	mkterm(tab37, t37)
	mkterm(tablp, tlp)
	mkterm(tabX, tX)
#endif
}


void puttab(FILE *fc, struct termtable *tab)
{	int i;

	sbp = 0;		/* reset string pointer */

	tbuf.bset = tab->bset;	/* copy values to output structure */
	tbuf.breset = tab->breset;
	tbuf.Hor = tab->Hor;
	tbuf.Vert = tab->Vert;
	tbuf.Newline = tab->Newline;
	tbuf.Char = tab->Char;
	tbuf.Em = tab->Em;
	tbuf.Halfline = tab->Halfline;
	tbuf.Adj = tab->Adj;

	tbuf.twinit = putstr(tab->twinit,0);	/* copy strings and pointers */
	tbuf.twrest = putstr(tab->twrest,0);
	tbuf.twnl = putstr(tab->twnl,0);
	tbuf.hlr = putstr(tab->hlr,0);
	tbuf.hlf = putstr(tab->hlf,0);
	tbuf.flr = putstr(tab->flr,0);
	tbuf.bdon = putstr(tab->bdon,0);
	tbuf.bdoff = putstr(tab->bdoff,0);
	tbuf.iton = putstr(tab->iton,0);
	tbuf.itoff = putstr(tab->itoff,0);
	tbuf.ploton = putstr(tab->ploton,0);
	tbuf.plotoff = putstr(tab->plotoff,0);
	tbuf.up = putstr(tab->up,0);
	tbuf.down = putstr(tab->down,0);
	tbuf.right = putstr(tab->right,0);
	tbuf.left = putstr(tab->left,0);

	for (i=0; i<(256-32); i++)	/* do the same for codetab */

		tbuf.codetab[i] = putstr(tab->codetab[i],2);

	tbuf.zzz = tab->zzz;	/* ??? */

	{	/* host: sbp and tbuf in the layout of WEGA */
		unsigned char b[2 + 500];
		unsigned char *q = b;
		char **pp;
#define P16(v)	(*q++ = (unsigned)(v) >> 8, *q++ = (v))
		P16(sbp);
		P16(tbuf.bset); P16(tbuf.breset); P16(tbuf.Hor); P16(tbuf.Vert); P16(tbuf.Newline);
		P16(tbuf.Char); P16(tbuf.Em); P16(tbuf.Halfline); P16(tbuf.Adj);
		for (pp = &tbuf.twinit; pp <= &tbuf.codetab[256-32-1]; pp++)	/* twinit .. left, codetab: offsets */
			P16((intptr_t)*pp);
		*q++ = tbuf.zzz;
		*q++ = 0;	/* the padding of the struct (tbuf is static) */
		fwrite(b, q - b, 1, fc);
	}
	fwrite((char *)sbuf,sbp,1,fc);
}



char *putstr(char *pt, int cnt)
{	char *p;
	register int i, j, k;

	if (pt == (char *)0) return (0);	/* null pointer */
	for (i=0;  i<sbp;  i++)	{	/* check for string in buffer */

	    for (p=pt,k=cnt,j=i;
		  ((j<sbp) && (sbuf[j]==*p) && ((k-->0) || *p));
		    j++,p++)  ;

	    if ((j<sbp) && !sbuf[j] && !*p)
		return ((char *)(intptr_t)i);	}	/* host: the offset in a pointer (intptr_t) */

	/* not in table now - add it */

	i = sbp;

	for (k=cnt,p=pt;  ((sbp<SSIZE) && ((k-->0) || *p)); p++)

		sbuf[sbp++] = *p;	/* put string */

	sbuf[sbp++] = 0;		/* terminate string */

	if (sbp >= SSIZE)	{

		fputs("? string area overflow\n",stderr);	/* host: stderr (the original passes 23 for the FILE, issue #575) */
		exit(-1);	}

	return ((char *)(intptr_t)i);	/* host: the offset in a pointer (intptr_t) */
}
