static char sccsid[] = "@[$]strings.c\t1.3 11/18/83 14:19:40 - Zilog, Inc";
#include <stdio.h>
#include <s.out.h>
#include <ctype.h>

long	ftell();

/*
 * Strings - extract strings from an object file for whatever
 *
 * Bill Joy UCB 
 * April 22, 1978
 *
 * The algorithm is to look for sequences of "non-junk" characters
 * The variable "minlen" is the minimum length string printed.
 * This helps get rid of garbage.
 * Default minimum string length is 4 characters.
 */

struct	s_exec hdr;

char	*infile = "Standard input";
int	oflg;
int	asdata;
long	offset;
int	minlength = 4;

main(argc, argv)
	int argc;
	char *argv[];
{
	argc--, argv++;
	while (argc > 0 && argv[0][0] == '-') {
		register int i;
		if (argv[0][1] == 0)
			asdata++;
		else for (i = 1; argv[0][i] != 0; i++) switch (argv[0][i]) {

		case 'o':
			oflg++;
			break;

		case 'a':
			asdata++;
			break;

		default:
			if (!isdigit(argv[0][i])) {
				fprintf(stderr, "Usage: strings [ - ] [ -o ] [ -# ] [ file ... ]\n");
				exit(1);
			}
			minlength = argv[0][i] - '0';
			for (i++; isdigit(argv[0][i]); i++)
				minlength = minlength * 10 + argv[0][i] - '0';
			i--;
			break;
		}
		argc--, argv++;
	}
	do {
		if (argc > 0) {
			if (freopen(argv[0], "r", stdin) == NULL) {
				perror(argv[0]);
				exit(1);
			}
			infile = argv[0];
			argc--, argv++;
		}
		fseek(stdin, (long) 0, 0);
		if (asdata ||
		    fread((char *)&hdr, sizeof hdr, 1, stdin) != 1 || 
		    !ismagic(hdr.s_magic)) {
			fseek(stdin, (long) 0, 0);
			find((long) 100000000L);
		} else
			segments();
	} while (argc > 0);
	exit(0);
}

/* the data of each segment: with separate I&D that of the second one */
segments()
{
	struct segt seg;
	long at, off;
	register int n;

	at = sizeof hdr;
	off = at + hdr.s_segt;
	for (n = hdr.s_segt / sizeof seg; n > 0; n--) {
		fseek(stdin, at, 0);
		if (fread((char *)&seg, sizeof seg, 1, stdin) != 1)
			return;
		at += sizeof seg;
		off += seg.sg_code;
		if (seg.sg_data) {
			fseek(stdin, off, 0);
			find((long) seg.sg_data);
		}
		off += seg.sg_data;
	}
}

find(cnt)
	long cnt;
{
	static char buf[BUFSIZ];
	register char *cp;
	register int c, cc;

	cp = buf, cc = 0;
	for (; cnt != 0; cnt--) {
		c = getc(stdin);
		if (c == '\n' || dirt(c) || cnt == 0) {
			if (cp > buf && cp[-1] == '\n')
				--cp;
			*cp++ = 0;
			if (cp > &buf[minlength]) {
				if (oflg)
					printf("%7D ", ftell(stdin) - cc - 1);
				printf("%s\n", buf);
			}
			cp = buf, cc = 0;
		} else {
			if (cp < &buf[sizeof buf - 2])
				*cp++ = c;
			cc++;
		}
		if (ferror(stdin) || feof(stdin))
			break;
	}
}

dirt(c)
	int c;
{

	switch (c) {

	case '\n':
	case '\f':
		return (0);

	case 0177:
		return (1);

	default:
		return (c > 0200 || c < ' ');
	}
}

ismagic(a)
	int a;
{

	switch (a) {

	case N_MAGIC1:
	case N_MAGIC3:
	case N_MAGIC4:
	case S_MAGIC1:
	case S_MAGIC3:
	case S_MAGIC4:
		return (1);
	}
	return (0);
}
