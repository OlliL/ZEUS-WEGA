struct z16 { char c[16]; };
extern struct z16 a16, *p16, q16[4], f16();
struct z34 { char c[34]; };
extern struct z34 a34, *p34, q34[4], f34();
struct z300 { char c[300]; };
extern struct z300 a300, *p300, q300[4], f300();
struct bf { int b0 : 16; int b1 : 1; unsigned b2 : 8; unsigned b3 : 2; unsigned b4 : 13; unsigned b5 : 16; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

long h0(y, l, h, u, i, f, x, b)
register struct z16 *y; register long l; register unsigned char h; unsigned long u; register int i; float f; struct z16 x; struct bf b;
{
	register char c; register double d;
	register int v0; register int v1; register long * v2; register double v3;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	e1 += (((100000L & (10L >> j)) < 100000L) | ((-(ful(u) << -1)) > (~(g1.b2 ? 10L : la[2]))));
	while ((((a[0] ? (8L == g1.bl) : (~g1.b2)) ? (unsigned long)u1 : (~(g1.bl << j))) / la[i])) { i = ((*dp <= ((-(double)l) * (0.0 / (double)l))) ? ((j ? ((double)uc1 == 1.5) : (~j)) ? (-(256 | a[2])) : g2->b5) : 0); if ((-(int)ul2)) break; };
	if ((((int)*lp++ ? ((char)i ? f : ((long)c + fa[j])) : (-(uc1 ? da[i] : f))) + (((l1 == ful(u)) ? ((double)uc1 * (float)d1) : (double)l) / (double)l))) g3[1].b5++;
	return((256 ? *lp++ : (u1 ? (~(~u)) : (-(*ep ? l : ful(u))))));
}

long h1(b, x)
struct bf b; struct z34 x;
{
	register char c; register int i; register unsigned char h; float f; register long l; unsigned long u; register struct z34 *y; register double d;
	register float v0; register char v1; register long * v2; register float v3; register long * v4;
	struct z34 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	f34((~0), (-((int)d1 - 0.0)), ((h ? ul1 : k) < (long)i), s, (*lp++ ^ (long)d));
	if (c) j = 1;
	c1 <<= e1;
	ff1 /= l;
	a34 = q34[((*cp++ ? h : e1) | (la[2] < u))];
	bb.b4 |= ((-u1) ? i : cp[j]);
	return(k);
}

double h2(i, b)
register int i; struct bf b;
{
	register long l; float f; register char c; register struct z34 *y; register unsigned char h; register double d; struct z34 x; unsigned long u;
	register int v0; register char v1; register long v2; register unsigned v3; register unsigned char v4; register float v5;
	struct z34 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a34 = a34;
	while ((int)(~8L)) { c = (((int)(~-1L) ? e1 : (-(g1.bl > ul1))) + ((~g1.b2) & (fi(i, l) ? ((long)c >= 100000L) : (~u1)))); if (fa[j]) break; };
	q34[i] = a34;
	g1.b5 &= ((long)c ^ (((--j + g2->b2) ? ((char)i ? l1 : ful(u)) : (~g1.bl)) << j));
	m = q34[i];
	y[1] = q34[i];
	ul1 %= a[1];
	da[2] *= (double)i;
	return(fa[j]);
}
