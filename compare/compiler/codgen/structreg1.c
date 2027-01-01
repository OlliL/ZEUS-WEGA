struct s { int a, b[7]; }; struct s x, y, t[4], *h; int k, out[8];
struct l { struct l *p; int v; int w[4]; } m, n;
pr(s, i) char *s; { printf("%s=%d ", s, i); }
stale(p) register struct s *p; { register int n; n = 1; k = t[1].a; t[n] = *p; return t[1].a; }
stal2() { register struct s *p; p = &y; k = x.a; *(&x) = *p; return x.a + k; }
self() { m.p = &n; n.p = &m; m.v = 1; n.v = 2; m = *m.p; return m.p->v * 10 + m.v; }
byval(a, s, b) struct s s; { return a * 100 + s.a * 10 + b + s.b[6]; }
arg(p) register struct s *p; { register int i; i = 1; return byval(i + 1, *p, i + 2) + byval(k, t[i], x.a); }
struct s ret(p) register struct s *p; { return *p; }
loop() { register struct s *p; register int n; n = 0; for (p = h; p; p = 0) { t[n] = *p; n++; } return t[0].a; }
idx(i, j) { t[i + 1] = t[j]; return t[i + 1].a; }
struct q { char *c; int n; }; struct f { int c, i; char *p; struct q raw, can; } ff;
canon(tp) register struct f *tp; { register int i; for (i = 0; i < 1; i++) tp->can = tp->raw; return tp->can.n; }
two(p, q) register struct s *p, *q; { register int i; i = 2; t[i] = *p; t[i + 1] = *q; p[1] = *q; return t[2].a * 10 + t[3].a; }
main() { int i; struct s z; x.a = 3; y.a = 4; for (i = 0; i < 7; i++) x.b[i] = y.b[i] = i; t[0] = x; t[1] = y; k = 0;
 t[1].a = 9; pr("stale", stale(&x)); pr("k", k); pr("stal2", stal2()); x.a = 5; pr("self", self());
 pr("arg", arg(&y)); z = ret(&y); pr("ret", z.a + z.b[6]); h = &y; pr("loop", loop()); t[3].a = 8; pr("idx", idx(1, 3));
 ff.raw.n = 77; pr("canon", canon(&ff)); { struct s u[2]; u[0].a = 1; y.a = 6; pr("two", two(u, &y)); pr("u1", u[1].a); }
 printf("\n"); return 0; }
