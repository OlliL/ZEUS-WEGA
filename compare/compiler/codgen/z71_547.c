struct z1 { char c[1]; };
extern struct z1 a1, *p1, q1[4], f1();
struct z34 { int i[17]; };
extern struct z34 a34, *p34, q34[4], f34();
struct z8 { int i[4]; };
extern struct z8 a8, *p8, q8[4], f8();
struct bf { int b0 : 14; unsigned b1 : 8; int b2 : 4; int b3 : 7; unsigned b4 : 16; int b5 : 6; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

char h0(b, i, h, y, c, x, l)
struct bf b; register int i; register unsigned char h; register struct z34 *y; register char c; struct z34 x; register long l;
{
	float f; unsigned long u; register double d;
	register char v0;
	struct z34 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	l -= (int)((-(*lp ^ fc())) + (unsigned long)u1);
	ul1 %= (-ful(u));
	ul1 -= 100000L;
	return((((~((long)c << 8)) > ((c ? *lp : fl(l, i)) * *lp++)) ? ((char)i ? (-*cp++) : (((long)c * la[i]) > g1.bl)) : fi(i, l)));
}

unsigned long h1(l, i, c, u, h, d, b)
register long l; register int i; register char c; unsigned long u; register unsigned char h; register double d; struct bf b;
{
	float f; register struct z8 *y; struct z8 x;
	register float v0;
	struct z8 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	fl("abc", bb, a8, a[1], (int)g1.bl);
	y[1] = y[1];
	*y++ = f8((-d2 > (double)i));
	d1 -= 3L;
	*lp++ += (17 < j);
	return(((((~10L) * (-i)) << -1) >> 8));
}
