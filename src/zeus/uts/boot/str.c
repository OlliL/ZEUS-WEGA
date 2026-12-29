/*
 * the string functions of the boot program (ZEUS 3.21)
 */
char	strwstr[] = "@[$]str.c		Rev : 1.2	06/28/84 17:44:24";

char *
strcpy(s1, s2)
register char *s1, *s2;
{
	register char *os1;

	os1 = s1;
	while (*s1++ = *s2++)
		;
	return(os1);
}

char *
strcat(s1, s2)
register char *s1, *s2;
{
	register char *os1;

	os1 = s1;
	while (*s1++)
		;
	--s1;
	while (*s1++ = *s2++)
		;
	return(os1);
}

strcmp(s1, s2)
register char *s1, *s2;
{
	while (*s1 == *s2++)
		if (*s1++ == '\0')
			return(0);
	return(*s1 - *--s2);
}
