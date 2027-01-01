/* a comparison of a signed left side with an unsigned right side goes without the sign (issue #893) */
f(a) { unsigned u; u = 40000; if (a <= u) return 1; return 0; }
g(a) unsigned a; { unsigned u; u = 40000; if (a <= u) return 1; return 0; }
h(a) { return a <= 40000; }
char *cp;
p(a) char *a; { char *b; b = (char *)40000; if (a <= b) return 1; return 0; }
m(l) long l; { unsigned long v; v = 3000000000; return l < v; }
main() { printf("%d %d %d %d %d\n", f(300), g(300), h(300), p(300), m(5L)); return 0; }
