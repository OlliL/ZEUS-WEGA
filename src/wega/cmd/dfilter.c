/*
 * dfilter: the underlines (_ BS x) and the bold print (x BS x BS x BS x BS x) of nroff, after col, as the control
 * sequences of the printer: default K6313/K6314 or EPSON LX86, -1 K6311/K6312, -2 another one (dfilter.1).
 * No source in WEGA 3.1: written from the binary; the names of the globals and functions from its symbol table.
 */

#include <stdio.h>

int	sizes[3][2][2] = {
	{ { 3, 3 }, { 4, 4 } },
	{ { 11, 11 }, { 5, 5 } },
	{ { 5, 5 }, { 5, 5 } },
};
char	str[3][2][2][20] = {
	{ { "\033G\200", "\033H\200" }, { "\033-1\200", "\033-0\200" } },
	{ { "\033[1m\200\033[3 K\200", "\033[0m\200\033[0 K\200" }, { "\033[4m\200", "\033[0m\200" } },
	{ { "\033[1m\200", "\033[0m\200" }, { "\033[4m\200", "\033[0m\200" } },
};
int	ptype = 0;
int	mode = 0;

main(argc, argv)
int argc;
char *argv[];
{
	int prev, c;
	int i;

	if (argc > 2) {
		printf("Usage: dfilter[ -n]\n");
		printf("       with 'n' = 0, 1 or 2\n");
		printf("       n = 0  : K6313/14 (default)\n");
		printf("       n = 1  : K6311/12\n");
		printf("       n = 2  : as desired\n");
		exit(1);
	}
	if (argc == 2) {
		if (*argv[1] == '-') {
			c = argv[1][1];
			if (c < '0' || c > '2' || argv[1][2])
				goto bad;
			ptype = c - '0';
		} else {
bad:
			printf("bad option %s\n", argv[1]);
			exit(1);
		}
	}
	prev = EOF;		/* the character that waits for a backspace; EOF: none */
	while ((c = getchar()) != EOF) {
		if (c == '\b') {
			c = getchar();
			if (mode == 0) {
				if (prev == c) {
					for (i = 0; i < 4; i++)
						c = getchar();
					mode = 1;
				} else
					mode = 2;
				switchmode(0);
				putchar(c);
			}
			continue;
		}
		if (mode == 0) {
			if (prev != EOF)
				putchar(prev);
			prev = c;
			continue;
		}
		if (mode != 0) {
			prev = c;
			c = getchar();
			if (c != '\b') {
				switchmode(1);
				mode = 0;
				putchar(prev);
				prev = c;
			} else {
				c = getchar();
				if (prev == c) {
					if (mode == 2) {
						switchmode(1);
						mode = 1;
						switchmode(0);
					}
					for (i = 0; i < 4; i++)
						c = getchar();
					putchar(c);
				} else {
					if (mode == 1) {
						switchmode(1);
						mode = 2;
						switchmode(0);
					}
					putchar(c);
				}
			}
			continue;
		}
	}
	if (mode != 0)
		switchmode(1);
	else if (prev != EOF)
		putchar(prev);
	exit(0);
}

switchmode(on)
int on;
{
	int i;

	for (i = 0; i < sizes[ptype][mode-1][on]; i++)
		putchar(str[ptype][mode-1][on][i]);
}
