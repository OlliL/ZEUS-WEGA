/* calc.c: a program of some size, two modules (calc2.c): a calculator with + - * / ( ), names a to z */
#include "calc.h"
long vars[26]; char *lp; int errors, trace; struct op ops[] = { { '+', 1, add }, { '-', 1, sub }, { '*', 2, mul }, { '/', 2, dvd }, { 0, 0, 0 } };
static char line[NLINE]; static struct stat { int lines, bytes; long sum; } st;
long prim() {
	register char c; long v; long expr();
	while (*lp == ' ' || *lp == '\t') lp++;
	c = *lp;
	if (c == '(') { lp++; v = expr(1); if (*lp == ')') lp++; else err("missing )"); return v; }
	if (c == '-') { lp++; return -prim(); }
	if (c >= '0' && c <= '9') { for (v = 0; *lp >= '0' && *lp <= '9'; lp++) v = v * 10 + *lp - '0'; return v; }
	if (c >= 'a' && c <= 'z') { lp++; return vars[c - 'a']; }
	err("value expected"); return 0;
}
long expr(lev) int lev; {
	long v, w; register struct op *o;
	v = prim();
	for (;;) {
		while (*lp == ' ') lp++;
		for (o = ops; o->c; o++) if (o->c == *lp) break;
		if (o->c == 0 || o->lev < lev) return v;
		lp++; w = expr(o->lev + 1); if (trace) tr(o->c, v, w); v = (*o->f)(v, w);
	}
}
main(argc, argv) int argc; char **argv; {
	int c; register int n; long v; extern int optind;
	while ((c = getopt(argc, argv, "tv:")) != -1) switch (c) { case 't': trace++; break; case 'v': vars[25] = 26; break; default: puts("usage: calc [-t] [-v n] [expression ...]"); return 2; }
	if (optind < argc) for (; optind < argc; optind++) { strcpy(line, argv[optind]); one(line); }
	else for (;;) { for (n = 0; n < NLINE - 1 && read(0, line + n, 1) == 1 && line[n] != '\n'; n++) st.bytes++; if (n == 0) break; line[n] = 0; st.lines++; one(line); }
	return errors != 0;
}
one(s) char *s; {
	long v; int as;
	lp = s; as = -1; if (s[0] >= 'a' && s[0] <= 'z' && s[1] == '=') { as = s[0] - 'a'; lp = s + 2; }
	v = expr(1); if (*lp) err("rest of the line"); if (as >= 0) vars[as] = v; st.sum += v; pl(v); return as;
}
