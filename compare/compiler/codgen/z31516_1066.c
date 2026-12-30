struct z4 { long l[1]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct bf { unsigned b0 : 7; unsigned b1 : 10; int b2 : 3; int b3 : 4; unsigned b4 : 14; int b5 : 6; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

double h0(l, d, u, f, x, b, i, c, y)
register long l; register double d; unsigned long u; float f; struct z4 x; struct bf b; register int i; register char c; register struct z4 *y;
{
	register unsigned char h;
	register char * v0; register int v1; register long * v2; register double v3; register int v4;
	struct z4 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	if (8L) g3[1].b2--;
	u = ((l1 % ul2) - (3L * la[2]));
	ul1 += ((~(((long)d + 17) << 8)) << 8);
	la[i] |= ((~(~(long)d)) & g1.bl);
	while ((l >> 31)) { uc1 = 3; if (g1.bl) break; };
	if ((i ? (-((-8L) << 16)) : (~(--j ? (-l1) : fl(l, i))))) uc1--;
	if ((-((((int)d1 / (double)i) * f) + e))) *ep--;
	*p4 = (*y = m);
	return((-(-(-(256 / f)))));
}

h1(f, x)
float f; struct z4 x;
{
	unsigned long u; register char c; register double d; register long l; struct bf b; register int i; register unsigned char h; register struct z4 *y;
	register unsigned char v0; register char v1; register double v2; register unsigned v3;
	struct z4 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	k <<= ((long)c >> -1);
	q4[(int)(fl(l, i) << j)] = *y;
}

unsigned long h2(u, b)
unsigned long u; struct bf b;
{
	register unsigned char h; register char c; register struct z3 *y; struct z3 x; register long l; register int i; register double d; float f;
	register double v0; register char * v1; register unsigned char v2;
	struct z3 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	*y++ = *p3;
	a[i] ^= ((((~u1) ? (cp[j] ? ul1 : (long)i) : (k << j)) != 8L) ? ul2 : 8L);
	*ep &= a[2];
	*y++ = a3;
	l += ((-((65536L >> j) & e1)) - (-(-(~100000L))));
	q3[uc1] = *p3;
	f3(g1, (float)d1, bb.b1);
	return(65536L);
}
