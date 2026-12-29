/* gets as the programs of 05/21/84 to 05/29/84 hold it (ct, the SCCS commands prs, rmchg, admin): an empty line returns NULL */
#include	<stdio.h>

char *
gets(s)
char *s;
{
	register c;
	register char *cs;

	cs = s;
	while ((c = getchar()) != '\n' && c >= 0)
		*cs++ = c;
	if (c=='\n' && cs==s)
		return(NULL);
	if (c<0 && cs==s)
		return(NULL);
	*cs++ = '\0';
	return(s);
}
