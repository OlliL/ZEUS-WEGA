/* ptest.c: functions of different weight, for prof */
static int depth;
light(n) int n; { return n + 1; }
heavy(n) int n; { register int i, s; s = 0; for (i = 0; i < 4000; i++) s += i & n; return s; }
middle(n) int n; { register int i, s; s = 0; for (i = 0; i < 300; i++) s = light(s); return s + n; }
rec(n) int n; { depth++; return n ? rec(n - 1) + heavy(n) : 0; }
unused() { return depth; }
main() { register int i; for (i = 0; i < 20; i++) { heavy(i); middle(i); } printf("%d\n", rec(12)); return 0; }
