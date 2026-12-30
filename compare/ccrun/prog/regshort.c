/* registers run short: two indexed operands and a long value, a long remainder behind a call (issue #812); structures as arguments (issue #896);
   | and ^ of longs without a free pair (issue #897) */
struct s { int a; long b; char c; } gsa[3];
struct s2 { char a, b; };
struct s4 { int a, b; };
unsigned char guc;
unsigned u;
long lq[6];
double dd[3];
int id[3];

fi(x) { return x; }

ge(q, i, n, p)
	long *q;
	int *p;
{
	if (q[q[i+1]] >= ((gsa[n].b | guc) - *p))
		return 1;
	return 0;
}

mi(q, c, da)
	long *q;
	int *da;
{
	da[fi(1)] *= (q[c] %= u);
}

md(q, c, da)
	long *q;
	double *da;
{
	da[fi(2)] *= (q[c] %= u);
}

bi(lp, p, i, j, y, sp)
	long *lp, y;
	int *p;
	struct s *sp;
{
	if (((sp->b + y) | (lq[i + 1] ^ lp[j])) == (gsa[p[i]].b ^ (y / u)))
		return 1;
	return 0;
}

st(x, y, i)
	struct s4 x;
	struct s2 y;
{
	printf("%d %d %d %d %d\n", x.a, x.b, y.a, y.b, i);
}

main()
{
	struct s4 x;
	struct s2 y;
	int i, p;

	lq[1] = 3;
	lq[3] = 70000;
	lq[2] = 4;
	lq[4] = 70004;
	gsa[1].b = 70000;
	guc = 7;
	p = 3;
	printf("%d %d\n", ge(lq, 0, 1, &p), ge(lq, 1, 1, &p));
	u = 100;
	id[1] = 5;
	dd[2] = 1.5;
	lq[5] = 100007;
	mi(lq, 5, id);
	printf("%d %ld\n", id[1], lq[5]);
	lq[5] = 100009;
	md(lq, 5, dd);
	printf("%d %ld\n", (int) (dd[2] * 2), lq[5]);
	/* 140010 | (74565 ^ 70004) = 144123 = 143431 ^ 70010 / 100 */
	lq[2] = 74565;
	lq[4] = 70004;
	id[1] = 0;
	gsa[0].b = 143431L;
	gsa[2].b = 70000;
	i = bi(lq, id, 1, 4, 70010L, &gsa[2]);
	lq[2] = 74564;
	printf("%d %d\n", i, bi(lq, id, 1, 4, 70010L, &gsa[2]));
	for (i = 0; i < 4; i++) {
		x.a = i;
		x.b = 9 - i;
		y.a = i + 1;
		y.b = i * 2;
		st(x, y, i);
	}
	return 0;
}
