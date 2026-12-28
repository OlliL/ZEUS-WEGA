struct s { int a, b[7]; }; struct t { char c, d; }; struct u { long l; int e, f; } ; struct s x, *h; struct t tt[3]; struct u uu[3]; int k = 5; long lg;
f(a, s, b, c, d) struct s s; { return a + s.a * 2 + s.b[6] * 3 + b * 4 + c * 5 + d * 6; }
g(t, l, u) struct t t; long l; struct u u; { return t.c + t.d * 2 + (int)l * 3 + (int)u.l * 4 + u.f * 5; }
struct s mk(i) { struct s r; r.a = i; r.b[6] = i + 1; return r; }
add(i, j) { return i + j; }
t1(p, q) register struct s *p, *q; { register int i; i = 2; return f(i * k, *p, i + k, add(k, i), k) + f(k, q[0], add(1, 2), i, 3); }
t2(p) register struct t *p; { register int i; i = 1; tt[i] = *p; tt[i + 1] = p[1]; uu[i] = uu[0]; uu[i + 1] = uu[i]; return g(tt[i], (long)k, uu[i + 1]); }
t3() { struct s a[2]; register int i; for (i = 0; i < 2; i++) a[i] = mk(i + k); return a[0].a + a[1].b[6] + f(1, mk(3), 2, 3, 4); }
t4(p) register struct s *p; { struct s *q; q = p; *q++ = *p++; *q = *p; return (*q = *p).a; }
t5(p) register struct s *p; { register struct s *q; for (q = p + 3; p < q; ) *p++ = x; return q[-1].a; }
t6(p, n) register struct u *p; { uu[n & 1 ? 2 : 1] = *p; lg = uu[2].l; uu[2] = p[n - n]; return (int)lg + uu[2].e; }
main() { struct s v[4]; int i; for (i = 0; i < 4; i++) { v[i] = mk(i); } x = mk(9); tt[0].c = 1; tt[0].d = 2; uu[0].l = 7L; uu[0].e = 8; uu[0].f = 9;
 printf("%d ", t1(v, &v[1])); printf("%d ", t2(tt)); printf("%d ", t3()); printf("%d ", t4(v)); printf("%d %d ", t5(v), v[3].a); printf("%d\n", t6(uu, 1)); return 0; }
