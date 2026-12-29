/* bd: hexadecimal byte dump (WEGA, no System III source; reconstructed from /bin/bd) */
#include <stdio.h>

main(argc, argv)
int argc;
char **argv;
{
	FILE *fp;
	int i, j;
	long addr;
	int buf[16];
	int c;

	if (argc == 1)
		fp = stdin;
	else if ((fp = fopen(*++argv, "r")) == NULL) {
		printf("can't open file %s\n", *argv);
		exit(1);
	}
	i = 0;
	addr = 0;
	printf("\n");
	while ((c = getc(fp)) != EOF) {
		if (i == 0)
			printf("%4lx  ", addr);
		buf[i] = c;
		printf(" %02x", c);
		if (++i == 16) {
			text(buf, i);
			i = 0;
			addr += 16;
		}
	}
	if (i > 0) {
		for (j = i; j < 16; j++)
			printf("   ");
		text(buf, i);
	}
	printf("\n");
	exit(0);
}

text(buf, n)
int *buf;
{
	register int j;

	printf("\t*");
	for (j = 0; j < n; j++)
		putchar(buf[j] >= ' ' && buf[j] < 0177 ? buf[j] : '.');
	printf("*\n");
}
