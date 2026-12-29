static char sccsid[] = "@[$]getNAME.c\t1.1  11/01/82 08:20:48 - Zilog Inc";
/* Copyright (c) 1979 Regents of the University of California */
#ifdef V6
#include <retrofit.h>
#endif
#include <stdio.h>

main(argc, argv)
	int argc;
	char *argv[];
{

	argc--, argv++;
	while (argc > 0)
		getfrom(*argv++), argc--;
	exit(0);
}

/*
 * a page packed by pack (name.z) comes through pcat
 */
getfrom(name)
	char *name;
{
	FILE *in, *popen();
	char com[BUFSIZ];
	int n;

	n = strlen(name);
	if (n > 2 && strcmp(name + n - 2, ".z") == 0) {
		sprintf(com, "/usr/bin/pcat %s", name);
		in = popen(com, "r");
	} else {
		n = 0;
		in = fopen(name, "r");
	}
	if (in == NULL) {
		perror(name);
		exit(1);
	}
	getpage(in);
	if (n > 2) {
		while (fgets(com, sizeof com, in) != NULL)
			;		/* pcat complains when nobody reads the rest */
		pclose(in);
	} else
		fclose(in);
}

getpage(in)
	FILE *in;
{
	char headbuf[BUFSIZ];
	char linbuf[BUFSIZ];
	int i = 0;

	for (;;) {
		if (fgets(headbuf, sizeof headbuf, in) == NULL)
			return;
		if (headbuf[0] != '.')
			continue;
		if (headbuf[1] == 'T' && headbuf[2] == 'H')
			break;
		if (headbuf[1] == 't' && headbuf[2] == 'h')
			break;
	}
	for (;;) {
		if (fgets(linbuf, sizeof linbuf, in) == NULL)
			return;
		if (linbuf[0] != '.')
			continue;
		if (linbuf[1] == 'S' && linbuf[2] == 'H' ||
		    linbuf[1] == 's' && linbuf[2] == 'h')
			break;
	}
	if (!isname(&linbuf[3]))	/* the page has no NAME in front */
		return;
	trimln(headbuf);
	printf("%s\t", headbuf);
	for (;;) {
		if (fgets(linbuf, sizeof linbuf, in) == NULL)
			break;
		if (linbuf[0] == '.') {
			if (linbuf[1] == 'S' && linbuf[2] == 'H')
				break;
			if (linbuf[1] == 's' && linbuf[2] == 'h')
				break;
		}
		trimln(linbuf);
		if (i != 0)
			printf(" ");
		i++;
		printf("%s", linbuf);
	}
	printf("\n");
}

/*
 * is it the heading NAME, also in quotes?
 */
isname(cp)
	register char *cp;
{

	while (*cp == ' ' || *cp == '\t' || *cp == '"')
		cp++;
	return (strncmp(cp, "NAME", 4) == 0 && (cp[4] == '\n' ||
	    cp[4] == '"' || cp[4] == ' ' || cp[4] == '\t' || cp[4] == 0));
}

trimln(cp)
	register char *cp;
{

	while (*cp)
		cp++;
	if (*--cp == '\n')
		*cp = 0;
}
