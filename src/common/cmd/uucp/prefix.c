static char Sccsid[] = "@[$]prefix.c\t2.1 05/26/84 14:22:31 -Zilog Inc";
	/*  prefix 3.1  10/26/79  11:38:12  */



/*******
 *	prefix(s1, s2)	check s2 for prefix s1
 *	char *s1, *s2;
 *
 *	return 0 - !=
 *	return 1 - == 
 */

prefix(s1, s2)
char *s1, *s2;
{
	char c;

	while ((c = *s1++) == *s2++)
		if (c == '\0')
			return(1);
	return(c == '\0');
}
