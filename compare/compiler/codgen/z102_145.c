struct z8 { char c[8]; };
extern struct z8 a8, *p8, q8[4], f8();
struct z34 { int i[17]; };
extern struct z34 a34, *p34, q34[4], f34();
struct z2 { int i[1]; };
extern struct z2 a2, *p2, q2[4], f2();
struct bf { unsigned b0 : 13; unsigned b1 : 2; unsigned b2 : 7; int b3 : 15; int b4 : 14; int b5 : 7; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

float h0(f, i, b, h, c, d, u)
float f; register int i; struct bf b; register unsigned char h; register char c; register double d; unsigned long u;
{
	register struct z2 *y; register long l; struct z2 x;
	register char v0; register float v1; register long * v2; register unsigned v3; register long v4; register long * v5; register float v6;
	struct z2 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	j >>= a[2];
	g2->bl <<= ((~((int)100000L + (int)la[i])) ? (ful(u) < (~(*ep ? l1 : g2->bl))) : (-((~l) == ((unsigned long)u1 << 31))));
	f2((u == g2->bl), *p2++, (*dp == (-(float)d1)), x);
	g2->bl = (~(unsigned long)u1);
	bb.b1 %= g2->b0;
	uc1 *= ((double)i - ff1);
	(*pf)(*p2++);
	return((a[i] ? -d2 : ((((double)uc1 >= d) ? (double)i : f) / ((char)i - (i++ ? (double)i : d)))));
}

long h1(u, d, l, x, i, y, f, h, b)
unsigned long u; register double d; register long l; struct z34 x; register int i; register struct z34 *y; float f; register unsigned char h; struct bf b;
{
	register char c;
	register unsigned char v0; register long v1;
	struct z34 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	g2->bl -= (3L << -1);
	if ((~i)) uc1++;
	*--p34 = *y;
	e = (-((~bb.b2) ? (double)i : (-(c ? (float)d1 : da[i]))));
	l *= u;
	la[i] = (~(la[2] >> j));
	h ^= (g2->bl == (-(65536L >> -1)));
	return(3L);
}
