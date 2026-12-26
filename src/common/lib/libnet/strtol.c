/*
 * strtol.c: the number at the beginning of a string; base 0: as in C.
 */

#include <ctype.h>

long
strtol(s, end, base)
register char *s;
char **end;
register base;
{
	register c;
	int neg, any;
	long n;
	char *start;

	start = s;
	while (isspace(*s))
		s++;
	neg = 0;
	if (*s == '-' || *s == '+')
		neg = *s++ == '-';
	if ((base == 0 || base == 16) && *s == '0' && (s[1] == 'x' || s[1] == 'X')) {
		s += 2;
		base = 16;
	} else if (base == 0)
		base = *s == '0' ? 8 : 10;
	n = 0;
	for (any = 0; ; any++, s++) {
		c = *s;
		if (isdigit(c))
			c -= '0';
		else if (isupper(c))
			c -= 'A' - 10;
		else if (islower(c))
			c -= 'a' - 10;
		else
			break;
		if (c >= base)
			break;
		n = n * base + c;
	}
	if (end)
		*end = any ? s : start;
	return(neg ? -n : n);
}
