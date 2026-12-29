char sccsid[] = "@[$]vtzset.c	1.1  07/24/82 03:47:12 - Zilog Inc";

/*
 * vtzset - program the function keys of the VTZ terminal
 *
 *	vtzset file
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */
#include <stdio.h>
#include <sgtty.h>

#define LINE	18

char tmpname[] = "/tmp/vtzXXXXXX";

char *term;
char line[LINE];
int flags;
int fd;
FILE *in, *out;
struct sgttyb tty;

char *getenv();

main(argc, argv)
int argc;
char **argv;
{
	char c;

	if (argc < 2) {
		fprintf(stderr, "Usage: vtzset file\n");
		exit(1);
	}
	if ((in = fopen(argv[1], "r")) == NULL) {
		fprintf(stderr, "cannot open %s\n", argv[1]);
		exit(2);
	}
	term = getenv("TERM");
	if (strcmp(term, "vz") && strcmp(term, "vtz") && strcmp(term, "mcz-2/60") && strcmp(term, "vtz-2/10")) {
		fprintf(stderr, "incorrect terminal type\n");
		exit(3);
	}
	mktemp(tmpname);
	if ((fd = creat(tmpname, 0666)) < 0) {
		fprintf(stderr, "cannot create temp file\n");
		exit(4);
	}
	close(fd);
	out = fopen(tmpname, "w");
	fputc(033, out);
	fputc('=', out);
	fputc(033, out);
	fputc('[', out);
	fputc('?', out);
	fputc('1', out);
	fputc('h', out);
	if (keys() == 0) {
		fflush(out);
		fclose(out);
		out = fopen(tmpname, "r");
		if (isatty(1)) {
			gtty(1, &tty);
			flags = tty.sg_flags;
			tty.sg_flags |= RAW;
			stty(1, &tty);
		}
		while ((c = getc(out)) != EOF)
			if (putchar(c) != c) {
				fprintf(stderr, "i/o error\n");
				break;
			}
		if (isatty(1)) {
			tty.sg_flags = flags;
			stty(1, &tty);
		}
		fprintf(stderr, "terminal setup completed\n");
	} else
		fclose(out);
	unlink(tmpname);
}

/* the lines of the file: a key, blanks, the sequence */
keys()
{
	int i, j;
	int unused[2];
	char key[LINE], seq[LINE];

	while (fgets(line, LINE, in) != NULL) {
		for (i = 0, j = 0; i < LINE; i++, j++)
			if ((key[j] = line[i]) == ' ')
				break;
		key[j] = '\0';
		if (j > 5) {
			fprintf(stderr, "%s is an invalid key\n", key);
			return(-1);
		}
		if (putkey(key) < 0)
			return(-1);
		while (line[j] == ' ')
			j++;
		for (i = j, j = 0; i < LINE; i++, j++)
			if ((seq[j] = line[i]) == '\n')
				break;
		if (j > 12) {
			fprintf(stderr, "sequence for %s is too long\n", key);
			return(-1);
		}
		if (putseq(seq, j, key) < 0)
			return(-1);
	}
	return(0);
}

putkey(key)
char *key;
{
	char code[2];
	int bad;

	code[0] = code[1] = '\0';
	bad = 0;
	switch (*key) {
	case 'p':
		if (key[1] = 'f') {
			if (key[2] == '1')
				code[0] = 'A';
			else if (key[2] == '2')
				code[0] = 'B';
			else if (key[2] == '3')
				code[0] = 'C';
			else if (key[2] == '4')
				code[0] = 'D';
			else
				bad = 1;
		}
		break;
	case 'e':
		if (strcmp(key, "enter") == 0)
			code[0] = 'H';
		else
			bad = 1;
		break;
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		code[0] = *key;
		break;
	case '-':
		code[0] = 'E';
		break;
	case ',':
		code[0] = 'F';
		break;
	case '.':
		code[0] = 'G';
		break;
	case 'u':
	case 'd':
	case 'l':
	case 'r':
	case 'U':
	case 'D':
	case 'L':
	case 'R':
		code[0] = '~';
		code[1] = *key;
		break;
	case '^':
		code[0] = '^';
		switch (key[1]) {
		case 'u':
		case 'd':
		case 'l':
		case 'r':
		case 'U':
		case 'D':
		case 'L':
		case 'R':
			code[0] = '^';
			code[1] = key[1];
			break;
		default:
			bad = 1;
		}
		break;
	default:
		bad = 1;
	}
	if (bad) {
		fprintf(stderr, "%s is an invalid key\n", key);
		return(-1);
	}
	fputc(033, out);
	fputc('[', out);
	fputc('=', out);
	fputc(code[0], out);
	if (code[1])
		fputc(code[1], out);
	return(0);
}

putseq(seq, n, key)
char *seq;
int n;
char *key;
{
	int i;
	char buf[12];
	char c;

	i = length(seq, n);
	if (i <= 0) {
		fprintf(stderr, "error in decoding %s\n", line);
		return(-1);
	}
	if (i > 6) {
		fprintf(stderr, "sequence for %s is too long\n", key);
		return(-1);
	}
	fputc(i + '0', out);
	for (i = 0; i < n; i++) {
		if (seq[i] == '\\') {
			switch (seq[i + 1]) {
			case 'n':
				c = '\n';
				break;
			case 'r':
				c = '\r';
				break;
			case ' ':
				c = ' ';
				break;
			case 'e':
				c = 033;
				break;
			case 't':
				c = '\t';
				break;
			case '\\':
				c = '\\';
				break;
			default:
				fprintf(stderr, "invalid escape in %s\n", line);
				return(-1);
			}
			fputc(c, out);
			i++;
		} else if (seq[i] == '^') {
			fputc(seq[i + 1] & 037, out);
			i++;
		} else
			fputc(seq[i], out);
	}
	return(0);
}

/* the characters the key will send */
length(seq, n)
char *seq;
int n;
{
	int i, len;

	for (i = 0, len = 0; i < n; i++, len++)
		if (seq[i] == '\\') {
			len--;
			if (seq[i + 1] == '\\')
				len++;
		} else if (seq[i] == '^') {
			len--;
			if (seq[i + 1] == '^')
				len++;
		}
	return(len);
}
