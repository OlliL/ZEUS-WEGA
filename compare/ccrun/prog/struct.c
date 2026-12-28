/* ccrun: structures: assignment, by register, by index, as value; return x++. Every test is a program of its own (its names begin with tN), called by main() */

struct t1q { int t1a, t1b, t1c; } t1z[4], t1w; int t1v;
t1main() { t1z[1].t1b = 7; t1w = t1z[1]; t1v = t1w.t1b; printf("%d\n", t1v); return 0; }
struct t2q { int t2a, t2b, t2c; } t2z[4], t2w; int t2v;
t2main() { t2v = t2w.t2b; t2z[1].t2b = 7; t2w = t2z[1]; t2v += t2w.t2b; printf("%d\n", t2v); return 0; }
struct t3q { int t3a, t3b, t3c; } t3z[4], t3w; int t3v;
t3f(t3i) { t3z[t3i + 1] = t3z[t3i]; t3w = t3z[t3i + 1]; t3v = t3w.t3b; }
t3main() { t3z[1].t3b = 7;
t3f(1); printf("%d\n", t3v); return 0; }
struct t4q { int t4a, t4b, t4c; } t4z[4], t4w; int t4v;
t4f(t4i) { t4w = t4z[t4i]; t4v = t4w.t4b; }
t4main() { t4z[1].t4b = 7;
t4f(1); printf("%d\n", t4v); return 0; }
struct t5q { int t5a, t5b, t5c; } t5z[4], t5w; int t5v;
t5f(t5i) { t5z[t5i + 1] = t5z[t5i]; t5v = t5z[2].t5b; }
t5main() { t5z[1].t5b = 7;
t5f(1); printf("%d\n", t5v); return 0; }
struct t6q { int t6a, t6b, t6c; } t6z[4], t6w; int t6v;
t6f(t6p) struct t6q *t6p; { t6w = *t6p; t6p->t6b = 3; t6w = *t6p; t6v = t6w.t6b; }
t6main() { t6z[1].t6b = 7;
t6f(t6z + 1); printf("%d\n", t6v); return 0; }
struct t7q { int t7a, t7b, t7c; } t7z[4], t7w; int t7v;
t7f(t7p) struct t7q *t7p; { t7p[1] = t7p[0]; t7v = t7p[1].t7b; }
t7main() { t7z[1].t7b = 7;
t7f(t7z + 1); printf("%d\n", t7v); return 0; }
struct t8r { int t8f, t8t; }; struct t8d { struct t8r t8o, t8n; } t8a[5], t8b[5];
t8f(t8i, t8x, t8y) { t8a[t8i].t8o.t8f = t8x; t8a[t8i].t8o.t8t = t8y; t8b[t8i + 1].t8n = t8a[t8i].t8o; t8b[t8i] = t8a[t8i]; return t8b[t8i + 1].t8n.t8t + t8b[t8i].t8o.t8f; }
t8main() { printf("%d\n", t8f(2, 3, 4)); return 0; }
long t9g = 5; long t9f() { return t9g++; }
t9main() { printf("%ld ", t9f()); printf("%ld\n", t9g); return 0; }
int t10g = 5;
t10f(t10p) int *t10p; { return t10p[1]++; }
t10main() { int t10a[3]; t10a[1] = 7; printf("%d ", t10f(t10a)); printf("%d\n", t10a[1]); return 0; }
double t11a[3]; double t11f(t11p) double **t11p; { return *(*t11p)++; }
t11main() { double *t11q; t11a[0] = 2.5; t11q = t11a; printf("%g ", t11f(&t11q)); printf("%d\n", t11q - t11a); return 0; }
unsigned char *t12p;
t12f() { return *t12p++ == 'a'; }
t12main() { t12p = (unsigned char *)"ab"; printf("%d", t12f()); printf("%d", t12f()); printf("%d\n", *t12p); return 0; }
struct t13s { int t13a, t13b; } t13v[3]; struct t13s t13f(t13p) struct t13s **t13p; { return *(*t13p)++; }
t13main() { struct t13s *t13q, t13x; t13v[0].t13b = 4; t13q = t13v; t13x = t13f(&t13q); printf("%d %d\n", t13x.t13b, t13q - t13v); return 0; }
char *t14f(t14p, t14e) char *t14p, *t14e; { return t14p < t14e ? t14p++ : t14e--; }
t14main() { char t14b[4]; printf("%d %d\n", t14f(t14b, t14b + 2) - t14b, t14f(t14b + 3, t14b + 2) - t14b); return 0; }
char *t15p;
t15f(t15i) { return t15i ? *t15p++ : *t15p--; }
t15main() { t15p = "abcd"; printf("%d", t15f(1)); printf("%d", t15f(1)); printf("%d", t15f(0)); printf("%c\n", *t15p); return 0; }
struct t16s { int t16a, t16b, t16c; } t16x, t16y, t16sa[4], *t16p, *t16q; struct t16t { long t16l; } t16tx, t16ty, *t16tp; t16sum(t16z, t16k) struct t16s t16z; { return t16z.t16a + 10 * t16z.t16b + 100 * t16z.t16c + t16k; } struct t16s t16ret(t16pp) struct t16s *t16pp; { return *t16pp = t16y; } struct t16s **t16pq;
t16main() { int t16i; t16y.t16a = 1; t16y.t16b = 2; t16y.t16c = 3; t16p = &t16sa[1]; t16q = &t16sa[2]; t16pq = &t16q; t16x = (*t16p = t16y); printf("%d %d ", t16sum(t16x, 0), t16sum(t16sa[1], 0)); t16p->t16a = 4; t16i = (*t16q = *t16p).t16a; printf("%d %d ", t16i, t16sum(t16sa[2], 1000)); t16y.t16c = 5; printf("%d ", t16sum((*t16p = t16y), 7)); printf("%d ", t16sum(*t16p, 0)); t16y.t16a = 6; **t16pq = t16y; printf("%d ", t16sum(t16sa[2], 0)); t16x = t16ret(t16p); printf("%d %d ", t16sum(t16x, 0), t16sum(t16sa[1], 0)); t16y.t16b = 7; *t16p++ = *t16q++ = t16y; printf("%d %d %d %d ", t16sum(t16sa[1], 0), t16sum(t16sa[2], 0), t16p - t16sa, t16q - t16sa); t16ty.t16l = 70000L; t16tp = &t16tx; t16ty = (*t16tp = t16ty); printf("%ld %ld ", t16tx.t16l, (*t16tp = t16ty).t16l + 1); t16i = 2; t16x = t16sa[t16i + 1] = t16sa[t16i - 1]; printf("%d\n", t16sum(t16x, 0)); return 0; }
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
	return 0;
}
