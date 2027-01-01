struct z2 { int i[1]; };
extern struct z2 a2, *p2, q2[4], f2();
struct z6 { char c[6]; };
extern struct z6 a6, *p6, q6[4], f6();
struct z7 { char c[7]; };
extern struct z7 a7, *p7, q7[4], f7();
struct bf { unsigned b0 : 2; unsigned b1 : 6; unsigned b2 : 8; int b3 : 13; unsigned b4 : 9; int b5 : 10; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

long h0(d, f, l, c, y, h)
register double d; float f; register long l; register char c; register struct z7 *y; register unsigned char h;
{
	unsigned long u; register int i; struct z7 x; struct bf b;
	register unsigned v0;
	struct z7 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	*p7 = y[i];
	uc1 *= (e1 ? (*ep ? (-*ep) : fc()) : (int)(fi(i, l) ? la[i] : (-10L)));
	*lp *= (e >= (-fa[j]));
	u1 %= g2->bl;
	fd((-(c ? *dp : (double)l)), x, (3 + (d1 <= d1)));
	*y = *p7;
	return(((*lp >> 1) * (int)(-((long)c - *cp++))));
}

struct z6 h1(d, i, x, f, u)
register double d; register int i; struct z6 x; float f; unsigned long u;
{
	struct bf b; register struct z6 *y; register unsigned char h; register long l; register char c;
	register float v0; register long * v1; register unsigned v2; register unsigned v3;
	struct z6 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	q6[i] = y[1];
	k >>= (int)(unsigned long)u1;
	d1 = e1;
	*p6 = *p6;
	return(y[i]);
}
