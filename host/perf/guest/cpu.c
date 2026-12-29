/* cpu.c: a test of host/perf: only the CPU, no call of the system; it changes with the compiler and the libraries alone */
char a[2000], b[2000];
int v[500];

main()
{
	register i, j;
	register char *p, *q;
	long l;
	int n;

	l = 0;
	n = 0;
	for (i = 0; i < 1990; i++)
		a[i] = 'a' + i % 26;
	for (j = 0; j < 100; j++) {
		for (p = a, q = b; *q++ = *p++; )
			;
		strcpy(a, b);
		n += strcmp(a, b);
		for (i = 0; i < 500; i++)
			v[i] = i * j + (i >> 2);
		for (i = 0; i < 500; i++)
			l += (long)v[i] * j / (i + 1);
	}
	printf("%d %ld\n", n, l);
	exit(0);
}
