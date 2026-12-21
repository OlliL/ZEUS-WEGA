/*	suftabmake.c  -  make suftab data file for nroff	*/
/* Host only: ../../src/common/cmd/text/roff.d/suftabmake.c built for the host (hrun of ../release/hbin.sh; port rules:
   ../HANDOFF_wega_disasm.md): the table of contents as the ints of WEGA (2 bytes, big-endian) */


#include "suftab.c"
#include "stdio.h"
#include <stdlib.h>
#include <stdint.h>

char *suftab_sccsid = sccsid;	/* host: the version string of suftab.c used (static there) */
void error(char *spt) __attribute__((noreturn));
#define yes 1
#define no 0


#define deftoc(table, exists)	if (exists) {suftoc[suflet++] = filepos; \
					     filepos += sizeof(table);	} \
				    else suftoc[suflet++] = 0;

#define puttab(table)	if (!fwrite(table,sizeof(table),1,fp)) \
				error("? error writting suftab\n");


int16_t suftoc[26];		/* table of contents for all letters */	/* host: the int of WEGA */
int filepos = 26*2;	/* current position in suftab */	/* host: the size of an int of WEGA */
int suflet = 0;		/* current letter offset */
int nothing;


int main(void)
{	FILE *fp;		/* file descriptor */
	unsigned char toc[2*26];	/* host: suftoc big-endian */
	int i;

	deftoc(sufa, yes)
	deftoc(nothing, no)	/* no b */
	deftoc(sufc, yes)
	deftoc(sufd, yes)
	deftoc(sufe, yes)
	deftoc(suff, yes)
	deftoc(sufg, yes)
	deftoc(sufh, yes)
	deftoc(sufi, yes)
	deftoc(nothing, no)	/* no j */
	deftoc(sufk, yes)
	deftoc(sufl, yes)
	deftoc(sufm, yes)
	deftoc(sufn, yes)
	deftoc(sufo, yes)
	deftoc(sufp, yes)
	deftoc(nothing, no)	/* no q */
	deftoc(sufr, yes)
	deftoc(sufs, yes)
	deftoc(suft, yes)
	deftoc(nothing, no)	/* no u */
	deftoc(nothing, no)	/* no v */
	deftoc(nothing, no)	/* no w */
	deftoc(nothing, no)	/* no x */
	deftoc(sufy, yes)
	deftoc(nothing, no)	/* no z */


/* produce output file */


#ifdef unix
	if ((fp = fopen("suftab","w")) == NULL)
#endif
#ifdef ibm
	if ((fp = fopen("suftab","w,BINARY")) == NULL)
#endif
		error("? can't create suftab\n");

	for (i = 0; i < 26; i++) {	/* host: big-endian */
		toc[2*i] = (uint16_t)suftoc[i] >> 8;
		toc[2*i+1] = suftoc[i];
	}
	if (!fwrite(toc,sizeof(toc),1,fp))
		error("? can't write suftab\n");

	puttab(sufa);
	puttab(sufc);
	puttab(sufd);
	puttab(sufe);
	puttab(suff);
	puttab(sufg);
	puttab(sufh);
	puttab(sufi);
	puttab(sufk);
	puttab(sufl);
	puttab(sufm);
	puttab(sufn);
	puttab(sufo);
	puttab(sufp);
	puttab(sufr);
	puttab(sufs);
	puttab(suft);
	puttab(sufy);

	fclose(fp);
	return 0;	/* host: the end of main (WEGA: what r7 holds) */
}

void error(char *spt)
{	register char *p;
	for (p=spt; (*p && putc(*p,stderr)); p++) ;
	exit(-1);
}
