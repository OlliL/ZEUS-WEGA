struct z16 { long l[4]; };
extern struct z16 a16, *p16, q16[4], f16();
struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct z4 { char c[4]; };
extern struct z4 a4, *p4, q4[4], f4();
struct bf { int b0 : 16; unsigned b1 : 2; unsigned b2 : 6; int b3 : 3; unsigned b4 : 5; unsigned b5 : 13; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float f1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

unsigned long h0(i, l, d, b, c, y)
register int i; register long l; register double d; struct bf b; register char c; register struct z4 *y;
{
	unsigned long u; struct z4 x; float f; register unsigned char h;
	register double v0; register long * v1; register char v2; register char v3; register float v4; register char v5;
	struct z4 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a4 = y[1];
	(*pf)(((bb.b2 ? ea[j] : cp[j]) ? (10L > l1) : i), ((u1 / 3) ? 3L : (-(long)i)), *y, *p4, (-fa[j]));
	fl(ep, (i ? m : a4), ul2, g1.b2, (-(g1.bl - 0.0)));
	l1 >>= (-3L);
	while (bb.b2) { u1 = ((((int)l ? la[i] : (a[2] ? g1.bl : 65536L)) << -1) >= (~l)); if ((~*lp++)) break; };
	if (*lp) h = 0;
	if ((cp[j] + ((((long)d + c) << j) <= l))) bb.b4++;
	g3[i].b0 = (-10L);
	return(((long)c << -1));
}

char h1(d, h, y, x, i, f, b, c)
register double d; register unsigned char h; register struct z16 *y; struct z16 x; register int i; float f; struct bf b; register char c;
{
	unsigned long u; register long l;
	register long v0; register unsigned char v1; register unsigned char v2; register unsigned char v3;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	fl(((*lp >> 16) >= (u >> 1)), ep, ((int)d1 ? (8L + (double)l) : (-e)));
	k %= (~(1.5 > ((65536L >> j) / (u1 ? (double)u : d))));
	g3[i].b5 -= (g3[i].b0 ? (-(-(d - da[i]))) : (((~s[i]) ? ((long)i << 31) : (a[2] ? fl(l, i) : 8L)) * (fc() ? f : d1)));
	*p16 = (i ? m : a16);
	return(cp[j]);
}
