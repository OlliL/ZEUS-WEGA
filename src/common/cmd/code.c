static char sccsid[] = "@[$]code.c\t1.4  05/28/84 10:18:40 - Zilog Inc";
/*
 * code: the code of every key typed (hex, with -o octal), in raw mode without echo, until DEL.
 * WEGA's own program (no System III source); written from the binary /usr/bin/code.
 */

#include <stdio.h>
#include <ctype.h>
#include <sgtty.h>

char	*names[] = {
	"null", "soh", "stx", "etx", "eot", "enq", "ack", "bel",
	"bs", "ht", "nl", "vt", "np", "cr", "so", "si",
	"dle", "dc1", "dc2", "dc3", "dc4", "nak", "syn", "etb",
	"can", "em", "sub", "esc", "fs", "gs", "rs", "us",
	"sp"
};

main(argc, argv)
char **argv;
{
	struct sgttyb tty, save;
	int i;
	char c;
	int oflag = 0;

	if (argc > 2 || (argc == 2 && (argv[1][0] != '-' || argv[1][1] != 'o')))
		usage("Usage: code [-o]");
	else if (argc == 2)
		oflag++;
	gtty(0, &tty);
	save = tty;
	tty.sg_flags |= RAW;
	tty.sg_flags &= ~ECHO;
	stty(0, &tty);
	setbuf(stdin, NULL);
	for (c = getc(stdin), c &= 0177, i = c & 0177; c != '\261'; c = getc(stdin), c &= 0177, i = c & 0177) {
		if (isprint(c) && !isspace(c))
			printf(oflag ? "%c\t\t%03o" : "%c\t\t%02x", c, i);
		else if (c == 0177) {
			printf(oflag ? "<del>\t\t177\n\r" : "<del>\t\t7f\n\r");
			break;
		} else if (c != ' ')
			printf(oflag ? "<%s>\t(^%c)\t%03o" : "<%s>\t(^%c)\t%02x", names[i], c | 0100, i);
		else
			printf(oflag ? "<%s>\t(  )\t%03o" : "<%s>\t(  )\t\t%02x", names[i], i);
		printf("\r\n");
	}
	stty(0, &save);
}

usage(s)
char *s;
{
	fprintf(stderr, "%s", s);
	fprintf(stderr, "\n");
	exit(-1);
}
