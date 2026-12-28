/* getenv.c */
extern char **environ;
char *getenv(n) char *n; {
	register char **e, *p, *q;
	for (e = environ; p = *e; e++) { for (q = n; *q && *q == *p; q++) p++; if (*q == 0 && *p == '=') return p + 1; }
	return 0;
}
