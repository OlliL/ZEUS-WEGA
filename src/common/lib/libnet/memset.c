/*
 * memset.c
 */

char *
memset(s, c, n)
char *s;
register c;
register unsigned n;
{
	register char *p;

	for (p = s; n; n--)
		*p++ = c;
	return(s);
}
