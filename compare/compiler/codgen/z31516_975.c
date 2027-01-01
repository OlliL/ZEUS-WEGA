struct z12 { int i[6]; };
extern struct z12 a12, *p12, q12[4], f12();
struct z300 { char c[300]; };
extern struct z300 a300, *p300, q300[4], f300();
struct z1 { char c[1]; };
extern struct z1 a1, *p1, q1[4], f1();
struct bf { unsigned b0 : 16; int b1 : 14; unsigned b2 : 9; unsigned b3 : 4; int b4 : 11; int b5 : 7; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

struct z300 *h0(x)
struct z300 x;
{
	register long l; register char c; register unsigned char h; register double d; unsigned long u; float f; register struct z300 *y; register int i; struct bf b;
	register unsigned v0; register long * v1; register float v2; register int v3; register unsigned char v4;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	(*g2).b5 += (-((long)i + *cp++));
	if ((((fd(d, f) < (17 + *dp)) ? ((-l1) << -1) : ((long)c << j)) != (((3 ? --j : g1.b1) ? (long)c : (g1.bl / 3L)) - ul1))) i = 1;
	if ((double)u) g3[1].b0++;
	*y = a300;
	k -= ul1;
	*--p300 = q300[2];
	while (((-10L) >> j)) { a[i] = (int)l; if ((k | ((int)d1 ? s[i] : ((int)l / -1)))) break; };
	da[2] = (~(((-l1) > ((long)i & *lp++)) ? ((-10L) << -1) : (~(-8L))));
	return(y);
}

struct z300 h1()

{
	struct z300 x; register int i; register struct z300 *y; register unsigned char h; register long l; register double d; float f; register char c; unsigned long u; struct bf b;
	register long v0; register double v1; register int v2; register unsigned char v3; register int v4; register int v5;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a300 = x;
	ff1 *= ((-(-(-i++))) ? (((-(double)u) * (fi(i, l) ? (double)l : f)) * 1.5) : (((~c) ? (ul2 / 1.5) : (j ? (double)l : fa[j])) / *dp));
	fd((-(-0.0)), (*y = m), ((100000L == ful(u)) ? (i++ ? ul1 : k) : (ea[j] ? 10L : la[i])));
	x = m;
	*--p300 = q300[((uc1 && g1.b2) ? *ep : (~a[2]))];
	k >>= ((fl(l, i) - (-(~(long)c))) >> 1);
	(*pf)((g1.b2 ? (-la[i]) : (-k)), g1, ((double)i + (-da[i])), cp[j], x);
	fl(x);
	return(m);
}

long h2(x, b)
struct z12 x; struct bf b;
{
	register struct z12 *y; register char c; register int i; register unsigned char h; float f; register double d; unsigned long u; register long l;
	register float v0; register float v1; register float v2; register unsigned char v3; register double v4;
	struct z12 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	fd(bb, y[1]);
	u = 17;
	*y = *p12++;
	if ((double)u) c--;
	return((~(~ful(u))));
}
