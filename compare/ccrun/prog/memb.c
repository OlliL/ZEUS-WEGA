/* structures declared outside and inside of functions: gopt must know the members of each (rdr: the table of the members) */
struct g { int a, b, c; } ga, gb;
struct h { char *p; long l; int k[3]; } ha, hb;
int cnt;

int f0() { ga.b = 1; gb.b = 5; ga = gb; return ga.b; }

int f1(n) int n;
{
	struct l1 { int x, y; char z; } u, v;
	int s;

	u.x = n; u.y = n + 1; u.z = 'a'; v.x = 0; v.y = 0; v.z = 0;
	s = v.x + v.y;
	v = u;
	s += v.x * 100 + v.y;
	return s + v.z;
}

int f2(n) int n;
{
	struct l2 { int q; struct g in; int r; } u, v;
	int s, i;

	s = 0;
	for (i = 0; i < 3; i++) {
		u.q = i; u.in.a = n; u.in.b = n + i; u.in.c = 7; u.r = i * 2;
		s += u.q + u.in.b;
		v = u;
		s += v.in.a + v.in.b + v.r;
		gb = v.in;
		s += gb.b + gb.c;
		ga.c = s;
		ga = gb;
		s += ga.c;
	}
	return s;
}

long f3()
{
	struct l3 { long l; int m; } u, v;
	long t;

	ha.l = 100000L; ha.k[1] = 3; hb.l = 1; hb.k[1] = 9;
	t = hb.l + hb.k[1];
	hb = ha;
	t += hb.l + hb.k[1];
	u.l = t; u.m = 4; v.l = 0; v.m = 1;
	t = v.l + v.m;
	v = u;
	return t + v.l + v.m;
}

main()
{
	printf("%d %d %d %ld\n", f0(), f1(3), f2(5), f3());
	printf("%d %d %d\n", ga.a, ga.b, ga.c);
	exit(0);
}
