struct z4 { int i[2]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z34 { int i[17]; };
extern struct z34 a34, *p34, q34[4], f34();
struct z6 { int i[3]; };
extern struct z6 a6, *p6, q6[4], f6();
struct bf { unsigned b0 : 4; unsigned b1 : 1; int b2 : 4; unsigned b3 : 6; int b4 : 10; unsigned b5 : 5; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

char h0(u, b, d, x, c)
unsigned long u; struct bf b; register double d; struct z34 x; register char c;
{
	register long l; register struct z34 *y; register int i; float f; register unsigned char h;
	register double v0; register int v1;
	struct z34 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a34 = a34;
	*lp += (int)ul2;
	*--p34 = *p34++;
	return(bb.b4);
}

float h1(x, l, h, y, u, i)
struct z4 x; register long l; register unsigned char h; register struct z4 *y; unsigned long u; register int i;
{
	register double d; float f; register char c; struct bf b;
	register char v0; register float v1; register unsigned char v2; register long v3; register int v4; register unsigned char v5;
	struct z4 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	fd((-(a[i] + -d2)), ((100000L <= 8L) ? d : (double)l), m, *y, a[i]);
	d1 += (-(-(-(fc() ? da[i] : f))));
	q4[i] = *p4++;
	u &= bb.b1;
	*--p4 = q4[3];
	m = (*y = m);
	return((uc1 - (((-d1) < (uc1 * (double)uc1)) ? ((-17) ? (a[2] ? 1.5 : da[i]) : (-d1)) : (3 / (0 ? fd(d, f) : (float)d1)))));
}

long h2(y, f, h, x)
register struct z4 *y; float f; register unsigned char h; struct z4 x;
{
	register long l; register double d; unsigned long u; register char c; register int i; struct bf b;
	register char v0; register int v1;
	struct z4 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	x = q4[((int)u ? (-(int)d1) : (~s[i]))];
	if ((-1 ? fa[j] : (-(-(s[i] ? ff1 : fa[j]))))) i--;
	y[1] = q4[i];
	uc1 |= (la[i] * (~ful(u)));
	fi(((c ? d : fd(d, f)) - ((int)d1 ? (double)u : 0.0)), (0 ? (-i) : (int)l));
	(*pf)(g1, (int)(k / ful(u)), ((long)i / (-fd(d, f))));
	fl(g3[i].b3, f, (100000L << 1));
	return((-(-(-(~8L)))));
}
