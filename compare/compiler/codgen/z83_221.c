struct z16 { int i[8]; };
extern struct z16 a16, *p16, q16[4], f16();
struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct z300 { long l[75]; };
extern struct z300 a300, *p300, q300[4], f300();
struct bf { unsigned b0 : 3; int b1 : 1; int b2 : 13; int b3 : 3; unsigned b4 : 3; int b5 : 7; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

double h0(u, d, i, y, f)
unsigned long u; register double d; register int i; register struct z300 *y; float f;
{
	register long l; register unsigned char h; register char c; struct bf b; struct z300 x;
	register unsigned char v0; register double v1; register char * v2; register unsigned v3; register int v4; register unsigned char v5;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a300 = q300[2];
	g3[i].b1 ^= (-(--j ? u1 : (-fi(i, l))));
	k /= (uc1 % (*dp <= fd(d, f)));
	while (((~((k < (unsigned long)u1) ? (a[0] & g1.b2) : i)) % -1)) { g3[i].b1 = (~(((~*lp) >> 16) < ul2)); if (((-(*dp < fd(d, f))) && (a[1] | (~(-s[i]))))) break; };
	*lp %= (-(-ul1));
	return((((int)(10L % e1) ? f : (-((int)d1 ? d : fd(d, f)))) - ((~(int)d1) ? (-(-(double)l)) : (g3[i].b5 - (da[i] - (double)u)))));
}

unsigned long h1(u, c, d, b, x, l)
unsigned long u; register char c; register double d; struct bf b; struct z5 x; register long l;
{
	float f; register struct z5 *y; register int i; register unsigned char h;
	register int v0; register int v1; register char * v2; register double v3; register unsigned v4; register int v5;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	*y++ = m;
	u += (-(c ? (~l) : 65536L));
	fa[i] += 8L;
	u %= g1.bl;
	*lp |= (-((long)i << 1));
	y[1] = x;
	*lp++ = ((i++ / (fd(d, f) == (fa[j] * d))) ? (((s[i] << g3[i].b1) ? (la[2] / g2->bl) : (~la[2])) << j) : (-1L * (unsigned long)u1));
	*lp++ <<= ((~(~(-10L))) << 31);
	return(((h * ((-fl(l, i)) > (256 ? l : ul1))) ? (j ? (~3L) : (~(*lp << -1))) : (-(long)d)));
}

double h2(h, c, y, f, l)
register unsigned char h; register char c; register struct z5 *y; float f; register long l;
{
	register double d; unsigned long u; struct bf b; register int i; struct z5 x;
	register unsigned char v0; register float v1; register char v2; register unsigned char v3;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	y[1] = *y;
	*y++ = *p5;
	q5[i] = (*y = m);
	ul1 ^= (g2->b5 ? (*lp >> j) : la[2]);
	return(((-((double)uc1 + d1)) + ((*lp++ < (~(unsigned long)u1)) ? ((double)u - (u / (double)i)) : ((a[i] ? (double)i : fa[j]) - (f / ff1)))));
}
