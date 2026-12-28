struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct z6 { char c[6]; };
extern struct z6 a6, *p6, q6[4], f6();
struct z7 { char c[7]; };
extern struct z7 a7, *p7, q7[4], f7();
struct bf { int b0 : 2; int b1 : 8; int b2 : 1; unsigned b3 : 1; unsigned b4 : 9; unsigned b5 : 8; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float f1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

long h0(x, u, l, b, d)
struct z7 x; unsigned long u; register long l; struct bf b; register double d;
{
	register unsigned char h; register char c; register struct z7 *y; float f; register int i;
	register char * v0; register int v1; register float v2; register long * v3; register char * v4; register long v5;
	struct z7 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	q7[i] = y[1];
	c *= (~10L);
	*lp++ *= (int)((e1 ? (int)l : (*dp <= (double)l)) ? ((-*lp++) >> -1) : (long)d);
	u = (char)i;
	u %= (17 ? (bb.b4 ? ((~g2->bl) >> 16) : ul1) : ((s[i] * (-*cp++)) ? 100000L : ((la[2] >= k) ? (65536L & fl(l, i)) : g1.bl)));
	return(100000L);
}

char h1(d, y, l, h)
register double d; register struct z6 *y; register long l; register unsigned char h;
{
	struct z6 x; register int i; struct bf b; float f; unsigned long u; register char c;
	register double v0; register float v1; register long v2;
	struct z6 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	bb.b1 = ((~((~*lp) >= (-1 ? *lp++ : la[i]))) >> (int)(-k));
	la[i] >>= (long)d;
	k -= (~(l >> j));
	q6[(int)3L] = y[1];
	*lp /= (g2->b3 ? (((ul2 - k) >> -1) ^ ((int)(long)c ^ (char)i)) : (((ea[j] ? g2->bl : g1.bl) << -1) * (-(-g2->bl))));
	la[i] >>= *lp++;
	f1 = (-1 ? (-(~(long)i)) : (3 ? ((e1 < c) ? ((long)d * (unsigned long)u1) : l1) : ((~(int)d1) ? (g2->bl << 8) : (-g2->bl))));
	while (((~(-1L / (-la[2]))) >> -1)) { h = (((-da[i]) == (a[i] ? ((double)u - f) : (--j ? fa[j] : 1.5))) ? bb.b0 : (-(~(-j)))); if (((8L ^ l1) << 31)) break; };
	return((~(((-(double)l) == d) ? e1 : (int)(256 ? 65536L : ul1))));
}

h2(c, y, x, d, f, l, i)
register char c; register struct z5 *y; struct z5 x; register double d; float f; register long l; register int i;
{
	register unsigned char h; struct bf b; unsigned long u;
	register int v0; register int v1; register long * v2;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	l &= (bb.b3 ? (-(long)c) : (-(-(-*lp))));
	g1.b0 /= e;
	g2->bl >>= e1;
	if (h) g1.b2 = 1;
}
