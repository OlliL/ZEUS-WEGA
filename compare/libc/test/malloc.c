/* malloc(3): blocks filled to their end, of every size around the units by which the arena grows (issue #815) */
#include <stdio.h>
char *malloc(), *realloc();
int bad;

round(n) unsigned n; {
	static unsigned size[6]; static char *p[6];
	register int i; register unsigned k;

	size[0] = 100; size[1] = n; size[2] = 50; size[3] = 1362; size[4] = n; size[5] = 1362;
	for (i = 0; i < 6; i++) {
		if ((p[i] = malloc(size[i])) == NULL) { printf("no memory at %u WRONG\n", n); bad++; exit(1); }
		for (k = 0; k < size[i]; k++) p[i][k] = i + n;
	}
	for (i = 0; i < 6; i++) for (k = 0; k < size[i]; k++) if (p[i][k] != (char)(i + n)) { printf("block %d of %u WRONG\n", i, n); bad++; break; }
	for (i = 0; i < 6; i++) free(p[i]);
}

main(argc, argv) char **argv; {
	register unsigned n; int s;

	if (argc > 1) { round((unsigned)atoi(argv[1])); exit(bad); }
	for (n = 900; n < 6200; n += n % 1024 >= 996 || n % 1024 < 24 ? 2 : 92) {		/* each in a process of its own: a fresh arena */
		fflush(stdout);
		if (fork() == 0) { round(n); exit(bad); }
		wait(&s); if (s) { printf("%u: status %x WRONG\n", n, s); bad++; }
	}
	for (n = 1300; n < 1400; n += 2) round(n);
	printf("result: %d wrong\n", bad);
	return 0;
}
