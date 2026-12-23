static char Sccsid[] = "@[$]lastpart.c\t2.1 05/26/84 14:22:09 -Zilog Inc";
	/*  lastpart 3.1  10/26/79  11:32:46  */



/*******
 *	char *
 *	lastpart(file)	find last part of file name
 *	char *file;
 *
 *	return - pointer to last part
 */

char *
lastpart(file)
char *file;
{
	char *c;

	c = file + strlen(file);
	while (c >= file)
		if (*(--c) == '/')
			break;
	return(++c);
}
