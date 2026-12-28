/* ccrun: assignment operators on long, char and indexed operands; stores through pointers of all kinds. Every test is a program of its own (its names begin with tN), called by main() */

struct t1s { int t1g; int t1f : 5; unsigned t1h : 7; } t1b[4], *t1p; int t1a[4], t1x, t1y, t1z;
t1g(t1k) { t1x = t1b[1].t1f; t1b[t1k].t1f = 5; t1y = t1b[1].t1f; }
t1main() { t1b[1].t1f = 2;
t1g(1); printf("%d %d\n", t1x, t1y); return 0; }
struct t2s { int t2g; int t2f : 5; unsigned t2h : 7; } t2b[4], *t2p; int t2a[4], t2x, t2y, t2z;
t2g(t2k) { t2x = t2b[1].t2f; t2b[1].t2f = t2k; t2y = t2b[1].t2f; }
t2main() { t2b[1].t2f = 2;
t2g(7); printf("%d %d\n", t2x, t2y); return 0; }
struct t3s { int t3g; int t3f : 5; unsigned t3h : 7; } t3b[4], *t3p; int t3a[4], t3x, t3y, t3z;
t3g(t3k) { t3p = &t3b[1]; t3x = t3p->t3f; t3b[t3k].t3f = 5; t3y = t3p->t3f; t3p->t3f = 6; t3z = t3b[t3k].t3f; }
t3main() { t3b[1].t3f = 2;
t3g(1); printf("%d %d %d\n", t3x, t3y, t3z); return 0; }
struct t4s { int t4g; int t4f : 5; unsigned t4h : 7; } t4b[4], *t4p; int t4a[4], t4x, t4y, t4z;
t4g(t4k) { t4p = &t4b[1]; t4x = t4p->t4g; t4b[t4k].t4g = 5; t4y = t4p->t4g; t4p->t4g = 6; t4z = t4b[t4k].t4g; }
t4main() { t4b[1].t4g = 2;
t4g(1); printf("%d %d %d\n", t4x, t4y, t4z); return 0; }
struct t5s { int t5g; int t5f : 5; unsigned t5h : 7; } t5b[4], *t5p; int t5a[4], t5x, t5y, t5z;
t5g(t5k) { int t5i; for (t5i = 0; t5i < 3; t5i++) { t5b[t5k].t5f = t5i; t5x += t5b[t5k].t5f * 2; } }
t5main() { t5g(1); printf("%d %d\n", t5x, t5b[1].t5f); return 0; }
struct t6s { int t6g; int t6f : 5; unsigned t6h : 7; } t6b[4], *t6p; int t6a[4], t6x, t6y, t6z;
t6g(t6k) { int t6i; for (t6i = 0; t6i < 3; t6i++) { t6b[t6k].t6g = t6i; t6x += t6b[t6k].t6g * 2; } }
t6main() { t6g(1); printf("%d %d\n", t6x, t6b[1].t6g); return 0; }
struct t7s { int t7g; int t7f : 5; unsigned t7h : 7; } t7b[4], *t7p; int t7a[4], t7x, t7y, t7z;
t7g(t7k) { t7b[t7k].t7f = 3; t7b[t7k].t7h = t7b[t7k].t7f + 1; t7b[t7k].t7f = t7b[t7k].t7h + 1; t7b[t7k].t7h = t7b[t7k].t7f; }
t7main() { t7g(1); printf("%d %d\n", t7b[1].t7f, t7b[1].t7h); return 0; }
struct t8s { int t8g; int t8f : 5; unsigned t8h : 7; } t8b[4], *t8p; int t8a[4], t8x, t8y, t8z;
t8g(t8k) { t8a[t8k] = t8b[t8k].t8f + 1; t8b[t8k].t8f = t8a[t8k] + t8b[t8k].t8f; t8a[t8k + 1] = t8b[t8k].t8f + 1; }
t8main() { t8b[1].t8f = 3;
t8g(1); printf("%d %d %d\n", t8a[1], t8a[2], t8b[1].t8f); return 0; }
struct t9s { int t9g; int t9f : 5; unsigned t9h : 7; } t9b[4], *t9p; int t9a[4], t9x, t9y, t9z;
t9g(t9k, t9q) struct t9s *t9q; { while (t9q->t9f < 9) { t9q->t9f += t9k; t9q->t9h = t9q->t9f; } }
t9main() { t9g(2, &t9b[2]); printf("%d %d\n", t9b[2].t9f, t9b[2].t9h); return 0; }
struct t10s { int t10g; int t10f : 5; unsigned t10h : 7; } t10b[4], *t10p; int t10a[4], t10x, t10y, t10z;
t10g(t10k) { t10b[0] = t10b[t10k]; t10x = t10b[0].t10f; t10b[t10k].t10f = 9; t10b[0] = t10b[t10k]; t10y = t10b[0].t10f; }
t10main() { t10b[1].t10f = 3;
t10g(1); printf("%d %d\n", t10x, t10y); return 0; }
struct t11s { int t11g; int t11f : 5; unsigned t11h : 7; } t11b[4], *t11p; int t11a[4], t11x, t11y, t11z;
t11g(t11k) { t11a[t11k] = 1; t11p = t11b; t11p->t11g = t11k; t11a[t11p->t11g] = 4; return t11a[t11k]; }
t11main() { printf("%d\n", t11g(1)); return 0; }
struct t12s { int t12g; int t12f : 5; unsigned t12h : 7; int t12m; } t12b[4]; int t12a[4]; char t12c[4]; long t12l[4];
t12main() { int t12k; for (t12k = 0; t12k < 4; t12k++) { t12b[t12k].t12f = 3; } printf("%d %d %d %d %d %ld\n", t12b[1].t12f, t12b[1].t12h, t12b[2].t12m, t12a[1], t12c[1], t12l[1]); return 0; }
struct t13s { int t13g; int t13f : 5; unsigned t13h : 7; int t13m; } t13b[4]; int t13a[4]; char t13c[4]; long t13l[4];
t13main() { int t13k; for (t13k = 0; t13k < 4; t13k++) { t13b[t13k].t13f = 3; t13b[t13k].t13h = 9; } printf("%d %d %d %d %d %ld\n", t13b[1].t13f, t13b[1].t13h, t13b[2].t13m, t13a[1], t13c[1], t13l[1]); return 0; }
struct t14s { int t14g; int t14f : 5; unsigned t14h : 7; int t14m; } t14b[4]; int t14a[4]; char t14c[4]; long t14l[4];
t14main() { int t14k; for (t14k = 0; t14k < 4; t14k++) { t14b[t14k].t14m = 3; t14b[t14k].t14g = 9; } printf("%d %d %d %d %d %ld\n", t14b[1].t14f, t14b[1].t14h, t14b[2].t14m, t14a[1], t14c[1], t14l[1]); return 0; }
struct t15s { int t15g; int t15f : 5; unsigned t15h : 7; int t15m; } t15b[4]; int t15a[4]; char t15c[4]; long t15l[4];
t15main() { int t15k; for (t15k = 0; t15k < 4; t15k++) { t15a[t15k] = 3; } printf("%d %d %d %d %d %ld\n", t15b[1].t15f, t15b[1].t15h, t15b[2].t15m, t15a[1], t15c[1], t15l[1]); return 0; }
struct t16s { int t16g; int t16f : 5; unsigned t16h : 7; int t16m; } t16b[4]; int t16a[4]; char t16c[4]; long t16l[4];
t16main() { int t16k; for (t16k = 0; t16k < 4; t16k++) { t16b[t16k].t16f = 3; t16a[t16k] = 4; } printf("%d %d %d %d %d %ld\n", t16b[1].t16f, t16b[1].t16h, t16b[2].t16m, t16a[1], t16c[1], t16l[1]); return 0; }
struct t17s { int t17g; int t17f : 5; unsigned t17h : 7; int t17m; } t17b[4]; int t17a[4]; char t17c[4]; long t17l[4];
t17main() { int t17k; for (t17k = 0; t17k < 4; t17k++) { t17b[t17k].t17m = 3; t17a[t17k] = 4; } printf("%d %d %d %d %d %ld\n", t17b[1].t17f, t17b[1].t17h, t17b[2].t17m, t17a[1], t17c[1], t17l[1]); return 0; }
struct t18s { int t18g; int t18f : 5; unsigned t18h : 7; int t18m; } t18b[4]; int t18a[4]; char t18c[4]; long t18l[4];
t18main() { int t18k; for (t18k = 0; t18k < 4; t18k++) { t18b[t18k].t18f = 3; t18c[t18k] = 4; } printf("%d %d %d %d %d %ld\n", t18b[1].t18f, t18b[1].t18h, t18b[2].t18m, t18a[1], t18c[1], t18l[1]); return 0; }
struct t19s { int t19g; int t19f : 5; unsigned t19h : 7; int t19m; } t19b[4]; int t19a[4]; char t19c[4]; long t19l[4];
t19main() { int t19k; for (t19k = 0; t19k < 4; t19k++) { t19l[t19k] = 3; t19c[t19k] = 4; } printf("%d %d %d %d %d %ld\n", t19b[1].t19f, t19b[1].t19h, t19b[2].t19m, t19a[1], t19c[1], t19l[1]); return 0; }
struct t20s { int t20g; int t20f : 5; unsigned t20h : 7; int t20m; } t20b[4]; int t20a[4]; char t20c[4]; long t20l[4];
t20main() { int t20k; for (t20k = 0; t20k < 4; t20k++) { t20b[t20k].t20f = 3; t20b[t20k].t20h = 9; t20a[t20k] = 7; t20c[t20k] = 5; t20l[t20k] = 6; } printf("%d %d %d %d %d %ld\n", t20b[1].t20f, t20b[1].t20h, t20b[2].t20m, t20a[1], t20c[1], t20l[1]); return 0; }
struct t21s { int t21g; int t21f : 5; unsigned t21h : 7; int t21m; } t21b[4]; int t21a[4]; char t21c[4]; long t21l[4];
t21main() { int t21k; for (t21k = 0; t21k < 4; t21k++) t21a[t21k] = t21k * 3; printf("%d %d %d %d %d %ld\n", t21b[1].t21f, t21b[1].t21h, t21b[2].t21m, t21a[1], t21c[1], t21l[1]); return 0; }
struct t22s { int t22g; int t22f : 5; unsigned t22h : 7; int t22m; } t22b[4]; int t22a[4]; char t22c[4]; long t22l[4];
t22main() { int t22k; for (t22k = 0; t22k < 4; t22k++) t22a[t22k] = t22k * t22k; printf("%d %d %d %d %d %ld\n", t22b[1].t22f, t22b[1].t22h, t22b[2].t22m, t22a[1], t22c[1], t22l[1]); return 0; }
struct t23s { int t23g; int t23f : 5; unsigned t23h : 7; int t23m; } t23b[4]; int t23a[4]; char t23c[4]; long t23l[4];
t23main() { int t23k; for (t23k = 3; t23k >= 0; t23k--) { t23a[t23k] = t23k * 5; t23l[t23k] = t23k; } printf("%d %d %d %d %d %ld\n", t23b[1].t23f, t23b[1].t23h, t23b[2].t23m, t23a[1], t23c[1], t23l[1]); return 0; }
t24f(t24lc) char **t24lc; { register t24nn; t24nn = 0; while (**t24lc >= '0') t24nn = t24nn * 10 + *(*t24lc)++ - '0'; return t24nn; }
t24main() { char *t24p; t24p = "123 x"; printf("%d", t24f(&t24p)); printf("%s\n", t24p); return 0; }
t25f(t25lc) char **t25lc; { return *(*t25lc)++; }
t25main() { char *t25p; t25p = "123 x"; printf("%d", t25f(&t25p)); printf("%s\n", t25p); return 0; }
t26f(t26lc) char **t26lc; { return *++*t26lc; }
t26main() { char *t26p; t26p = "123 x"; printf("%d", t26f(&t26p)); printf("%s\n", t26p); return 0; }
t27f(t27lc) int **t27lc; { int t27n; t27n = 3 + *(*t27lc)++; *(*t27lc)++ = t27n; return t27n; }
t27main() { int t27a[4]; int *t27p; t27a[0] = 5; t27p = t27a; printf("%d ", t27f(&t27p)); printf("%d %d\n", t27p - t27a, t27a[1]); return 0; }
struct t28b { struct t28b *t28n; int t28v; } t28x, t28y, *t28l; t28add(t28lp, t28p, t28q) struct t28b **t28lp, *t28p, *t28q; { *(*t28lp == 0 ? t28lp : (struct t28b **)t28p) = t28q; t28q->t28n = 0; }
t28main() { t28add(&t28l, 0, &t28x); t28add(&t28l, t28l, &t28y); t28y.t28v = 9; printf("%d\n", t28l->t28n->t28v); return 0; }
int t29a, t29b;
t29f(t29x) { *(t29x ? &t29a : &t29b) = t29x + 1; }
t29main() { t29f(0);
t29f(5); printf("%d %d\n", t29a, t29b); return 0; }
struct t30q { char *t30p; int t30n; } t30s[2];
t30f(t30i) { t30s[t30i].t30p++; *t30s[t30i].t30p++ = 'x'; return *t30s[t30i].t30p--; }
t30main() { static char t30t[] = "abcd"; t30s[1].t30p = t30t; printf("%d ", t30f(1)); printf("%s %d\n", t30t, t30s[1].t30p - t30t); return 0; }
int t31a, t31b;
t31f(t31x) { (*(t31x ? &t31a : &t31b))++; *(t31x ? &t31a : &t31b) += 3; return (*(t31x ? &t31a : &t31b))--; }
t31main() { printf("%d ", t31f(0)); printf("%d\n", t31f(5) + t31a * 10 + t31b * 100); return 0; }
int t32a, t32b, *t32p = &t32a;
t32f(t32q) int **t32q; { **t32q = 4; **t32q += 2; (**t32q)++; *t32q = &t32b; **t32q = 5; return **t32q + *t32p; }
t32main() { printf("%d ", t32f(&t32p)); printf("%d %d\n", t32a, t32b); return 0; }
struct t33s { int t33v; struct t33s *t33n; } t33x, t33y;
t33f(t33p, t33q, t33c) struct t33s *t33p, *t33q; { (t33c ? t33p : t33q)->t33v = t33c; (t33c ? t33p : t33q)->t33n = t33p; (t33c ? t33p : t33q)->t33v += 2; return (t33c ? t33p : t33q)->t33n->t33v++; }
t33main() { printf("%d ", t33f(&t33x, &t33y, 3)); printf("%d ", t33f(&t33x, &t33y, 0)); printf("%d %d\n", t33x.t33v, t33y.t33v); return 0; }
char t34s[] = "abc"; char *t34g() { return t34s; }
t34main() { (*t34g())++; *(t34g() + 1) = 'x';
t34g()[2]--; *(char *)(t34s + 2) += 5; printf("%s\n", t34s); return 0; }
struct t35s { char *t35p; } t35x; char t35b[] = "abcd";
t35f(t35q) struct t35s *t35q; { *t35q->t35p = 'x'; *t35q->t35p++; *t35q->t35p += 1; (*t35q->t35p)++; *++t35q->t35p = 'z'; }
t35main() { t35x.t35p = t35b;
t35f(&t35x); printf("%s %d\n", t35b, t35x.t35p - t35b); return 0; }
char t36s[] = "abc"; char *t36g() { return t36s; } char **t36h() { static char *t36t; t36t = t36s + 1; return &t36t; }
t36main() { *t36g() = 'q'; **t36h() = 'r'; *t36g() += 1; printf("%s\n", t36s); return 0; }
struct t37s { struct t37s *t37n; int t37v; } t37x, t37y, *t37p;
t37main() { t37x.t37n = &t37y; *(int *)&t37x.t37v = 5; (t37p = t37x.t37n)->t37v = 6; *(t37p = &t37x)->t37n = t37x; printf("%d %d\n", t37y.t37v, t37x.t37v); return 0; }
char t38b[] = "abcdef", *t38p = t38b, *t38q;
t38f(t38pp) char **t38pp; { *(t38q = *t38pp) = 'x'; *++*t38pp = 'y'; *++*t38pp += 2; *(*t38pp += 1) = 'z'; }
t38main() { t38f(&t38p); printf("%s %d %d\n", t38b, t38p - t38b, t38q - t38b); return 0; }
struct t39s { char *t39p; } t39v, t39w; char t39b[] = "abcdef";
t39f(t39q, t39r) struct t39s *t39q, *t39r; { *(t39r->t39p = t39q->t39p) = 'u'; *(t39q->t39p = t39r->t39p + 1) = 'v'; *++t39r->t39p += 3; }
t39main() { t39v.t39p = t39b;
t39f(&t39v, &t39w); printf("%s %d %d\n", t39b, t39v.t39p - t39b, t39w.t39p - t39b); return 0; }
int t40a[4], *t40p = t40a; int *t40g(t40n) { return t40a + t40n; }
t40main() { *t40g(1) = 3; *t40g(2) = *t40g(1) = 7; *t40g(3) |= 5; (*t40g(3))++; --*t40g(3); **&t40p = 4; printf("%d %d %d %d\n", t40a[0], t40a[1], t40a[2], t40a[3]); return 0; }
main()
{
	t1main();
	t2main();
	t3main();
	t4main();
	t5main();
	t6main();
	t7main();
	t8main();
	t9main();
	t10main();
	t11main();
	t12main();
	t13main();
	t14main();
	t15main();
	t16main();
	t17main();
	t18main();
	t19main();
	t20main();
	t21main();
	t22main();
	t23main();
	t24main();
	t25main();
	t26main();
	t27main();
	t28main();
	t29main();
	t30main();
	t31main();
	t32main();
	t33main();
	t34main();
	t35main();
	t36main();
	t37main();
	t38main();
	t39main();
	t40main();
	return 0;
}
