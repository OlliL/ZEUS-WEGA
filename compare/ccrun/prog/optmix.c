/* all types in loops, ?:, switch, structures; generated (issue #818) */
struct s { int v; char w; long x; } st[4];
int g, ar[8]; static int s; long gl;
h(x) { g += x & 15; s ^= g; return (x ^ s) & 1023; }
hh(x) { return (x ^ 5) & 1023; }
f0(a, l, d, b) int a, b; long l; double d;
{
	int c, i, j, k; unsigned u; char ch; long m; double e; float f; struct s t, *p; register int *q;
 c = 3; u = 40000; ch = 5; m = 70000L; e = 2.5; f = 1.5; t = st[2]; p = &st[1]; q = ar; i = j = k = 0;
	for (i = 0; i < 1; i++) {
	l = ((m ^ 20548L) | (21718L + (long) g));
	c -= g;
	if ((gl & l) != ((long) a - gl)) continue;
	}
	if ((int) m == (int) m) {
	p = &t;
	h((p->v << 1));
	if ((t.w ^ s) >= (g ^ p->v)) {
	m -= gl;
	} else {
	for (i = 1; i < 4; i += 2) {
	b = c;
	}
	}
	}
	f = ((double) (b & 63) - d); if (f > 200.0 || f < -200.0) f = 1.5;
	*q = p->v;
	for (i = 3; i >= 0; i--) {
	gl = t.x;
	b = (s * (j >> 5));
	g += ((43 + st[i & 3].v) - u);
	}
	printf("%d %d %d %u %d %ld %ld %d %d %d %d %ld\n", a, b, c, u, ch, l, m, (int) (d * 2), (int) (e * 2), (int) (f * 2), t.v, t.x);
	return ((ar[u & 7] | i) >= a ? g : i);
}
f1(a, l, d, b) int a, b; long l; double d;
{
	int c, i, j, k; unsigned u; char ch; long m; double e; float f; struct s t, *p; int *q;
 c = 3; u = 40000; ch = 5; m = 70000L; e = 2.5; f = 1.5; t = st[2]; p = &st[1]; q = ar; i = j = k = 0;
	l -= (((long) u | (long) s) | gl);
	for (i = 1; i < 7; i += 3) {
	l += (l ^ (t.x & m));
	}
	t.x += ((gl ^ (long) s) + (97009L + l));
	if (((long) b - 59228L) > gl) {
	p->v = (i << 2);
	d = (double) (ch & 63); if (d > 200.0 || d < -200.0) d = 1.5;
	}
	p->v = (c != (st[j & 3].v - st[i & 3].v) ? p->v : i);
	if ((-a != (42 ^ ch) ? g : u) >= (c - st[i & 3].v)) {
	i = 1; do {
	j = 2; do {
	*q = (t.w - b);
	g = (-a & *q);
	u &= *q;
	} while (--j > 0);
	for (j = 1; j < 4; j += 3) {
	c += ((ar[j & 7] & b) - u);
	s -= ((p->v >> 2) & a);
	a += (g | (i - ch));
	}
	for (j = 1; j < 6; j += 2) {
	f = 3.5; if (f > 200.0 || f < -200.0) f = 1.5;
	}
	} while (--i > 0);
	s ^= -s;
	s |= (-b & (int) m);
	} else {
	d = (5.5 + d); if (d > 200.0 || d < -200.0) d = 1.5;
	}
	printf("%d %d %d %u %d %ld %ld %d %d %d %d %ld\n", a, b, c, u, ch, l, m, (int) (d * 2), (int) (e * 2), (int) (f * 2), t.v, t.x);
	return u;
}
f2(a, l, d, b) int a, b; long l; double d;
{
	int c, i, j, k; unsigned u; char ch; long m; double e; float f; struct s t, *p; register int *q;
 c = 3; u = 40000; ch = 5; m = 70000L; e = 2.5; f = 1.5; t = st[2]; p = &st[1]; q = ar; i = j = k = 0;
	if (i && u) {
	b &= (st[k & 3].v - (k + i));
	c |= j;
	} else {
	q = &ar[b & 7];
	for (i = 0; i < 5; i++) {
	a = ((c * a) & (170 * c));
	if (s != a) {
	c = (int) ((long) b ^ gl);
	b = c;
	c |= ((*q * k) - b);
	}
	}
	}
	for (i = 1; i < 4; i += 3) {
	g = ((k & i) * hh(s));
	}
	c += ((c + j) * (u << 4));
	s -= c;
	g = ((ch * 146) >> 5);
	u -= j;
	printf("%d %d %d %u %d %ld %ld %d %d %d %d %ld\n", a, b, c, u, ch, l, m, (int) (d * 2), (int) (e * 2), (int) (f * 2), t.v, t.x);
	return (g - j);
}
main()
{
	int n, i;
	for (i = 0; i < 8; i++) ar[i] = i * 3;
	for (i = 0; i < 4; i++) { st[i].v = i; st[i].w = i + 1; st[i].x = i * 1000L; }
	g = 7; s = 9; gl = 5;
	for (n = 0; n < 2; n++) {
		printf("%d ", f0(n, 100L, 1.5, 4)); printf("%d ", f1(300, 70000L, 2.5, n)); printf("%d ", f2(-5, -3L, 0.5, 8));
		printf("%d %d %ld\n", g, s, gl);
	}
	for (i = 0; i < 8; i++) printf("%d ", ar[i]);
	for (i = 0; i < 4; i++) printf("%d %d %ld ", st[i].v, st[i].w, st[i].x);
	printf("\n");
	return 0;
}
