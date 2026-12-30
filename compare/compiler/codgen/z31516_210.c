struct z16 { long l[4]; };
extern struct z16 a16, *p16, q16[4], f16();
struct z4 { long l[1]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct bf { unsigned b0 : 4; int b1 : 4; int b2 : 10; unsigned b3 : 6; unsigned b4 : 14; unsigned b5 : 10; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

unsigned long h0(c, x)
register char c; struct z3 x;
{
	register long l; struct bf b; unsigned long u; register unsigned char h; float f; register int i; register double d; register struct z3 *y;
	register char * v0; register char * v1; register long v2;
	struct z3 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	*lp <<= *ep;
	l = (int)la[2];
	*y = *p3++;
	u = (~((long)i >> i));
	*--p3 = a3;
	return((10L / (da[i] != ((-a[0]) + 1.5))));
}

char h1(x, l, c, b, h, f, y, u, d)
struct z16 x; register long l; register char c; struct bf b; register unsigned char h; float f; register struct z16 *y; unsigned long u; register double d;
{
	register int i;
	register unsigned char v0; register long v1; register float v2; register long * v3; register char * v4; register char * v5;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	u1 = g2->bl;
	e = 1.5;
	return(((-65536L) < (((i ? ea[j] : a[i]) ? (~u) : (a[0] ? *lp++ : g2->bl)) >> -1)));
}

float h2(l, x, i)
register long l; struct z16 x; register int i;
{
	register unsigned char h; register char c; float f; unsigned long u; struct bf b; register struct z16 *y; register double d;
	register double v0; register unsigned v1; register long * v2; register char v3;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	u = (-(((i++ < 256) ? --j : 17) ? ((-*lp) >> 1) : (~(la[2] << j))));
	*y = q16[((f >= f) - *cp++)];
	*lp = ((256 ? (~u) : ((int)(long)i ? (-(long)c) : (unsigned long)u1)) << 8);
	while (((f > *dp) & ((-(-1L + d)) == d))) { g1.b0 = *cp++; if (e) break; };
	g2->bl = ((int)(~(g2->bl >> 31)) ? (long)d : ((int)(*lp++ >> -1) ? 3L : ((~*lp) ^ (unsigned long)u1)));
	return(((int)((~l) / (-1 ? a[2] : a[i])) ? (((la[i] != 100000L) & ((int)l - 256)) ? (-((char)i / da[i])) : f) : ((i++ ? (a[2] ? da[i] : (double)i) : (-ff1)) / (*lp - (-1.5)))));
}
