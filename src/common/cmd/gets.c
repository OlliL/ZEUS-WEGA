/*
 * gets - read one line of the standard input and write it to the standard output (reconstructed from the binary
 * of WEGA 3.1: no source; the standard input unbuffered, so that only the line is read). At the end of the input:
 * exit status 1 without an argument, an empty line with one.
 */
#include	<stdio.h>

static char sccsid[] = "@[$]gets.c\t1.4  06/01/84 12:00:36 - Zilog Inc";

/*
 * gets [ default ]
 *
 *	read a line from standard input, echoing to std output
 *	if an error occurs just return "default"
 *	if no default and error exit abnormally
 */
main(argc, argv)
	int argc;
char *argv[];
{
	char buf[BUFSIZ];

	setbuf(stdin, NULL);
	
	if (gets(buf) == NULL) {
		if (argc == 1)
			exit(1);
		buf[0] = '\0';
	}
	if (argc > 1 && buf[0] == '\0')
		strcpy(buf, argv[1]);
	printf("%s\n", buf);
	exit(0);
}
