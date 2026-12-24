#include <stdio.h>

static char Sccsid[] = "@[$]fortune.c	1.1  02/24/82 09:18:01 - Zilog Inc";

char line[500];

main()
{
	register int i;
	register long n;
	register char *l;
	register FILE *f;
	long t;
	int seed;

	f = fopen("/usr/games/lib/fortunes", "r");
	if (f == NULL) {
		printf("Memory fault -- core dumped\n");
		exit(1);
	}
	time(&t);
	seed = getpid() + (int)((t>>16) + t);
	srand(seed);
	for (n = 0; (l = fgets(line, 500, f)) != NULL; n += 1)
		;
	n *= rand(); n /= 32767;
	rewind(f);
	for (i = 0; i <= n; i++)
		fgets(line, 500, f);
	fputs(line, stdout);
	return(0);
}
