struct z6 { char c[6]; };
extern struct z6 a6, *p6, q6[4], f6();
struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct z12 { long l[3]; };
extern struct z12 a12, *p12, q12[4], f12();
struct bf { int b0 : 11; unsigned b1 : 12; int b2 : 16; int b3 : 7; int b4 : 4; int b5 : 9; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

char h0(c, y, u, x, d, b)
register char c; register struct z12 *y; unsigned long u; struct z12 x; register double d; struct bf b;
{
	register int i; float f; register unsigned char h; register long l;
	register char v0; register char * v1; register float v2;
	struct z12 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	e1 = ((0.0 > (17 ? e : 0.0)) ? ((((char)i ? 10L : (long)i) + (int)65536L) >> j) : (*cp++ ? g2->bl : ((*cp++ ? 10L : (long)c) >> -1)));
	q12[*cp++] = q12[(int)(-10L)];
	f12(--j, *dp, ((int)(long)c ? ((long)c != 3L) : (e1 ? uc1 : g1.b3)), l, f12(((g2->bl >= fl(l, i)) - (~fc()))));
	m = (i ? m : a12);
	return(cp[j]);
}

long h1(u, d, y, h, l, i, c)
unsigned long u; register double d; register struct z6 *y; register unsigned char h; register long l; register int i; register char c;
{
	struct z6 x; float f; struct bf b;
	register float v0; register long * v1; register unsigned v2; register int v3; register int v4;
	struct z6 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	*lp /= cp[j];
	*lp++ *= (long)i;
	g2->bl %= bb.b4;
	e1 *= (-(((long)i == (a[1] ? *lp++ : (long)c)) ? (~la[i]) : (-(long)c)));
	ul1 /= ((-ul1) - (ul1 << 8));
	u %= (fc() ? (-fl(l, i)) : (long)c);
	(*pf)(-d2, (~(10L << j)));
	if ((-1L / ful(u))) g3[1].b2++;
	return(g2->bl);
}

h2(i, d, l, u, h, x, y)
register int i; register double d; register long l; unsigned long u; register unsigned char h; struct z6 x; register struct z6 *y;
{
	float f; struct bf b; register char c;
	register char v0;
	struct z6 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	y[1] = m;
	*y++ = q6[i];
	q6[a[2]] = *y;
	*ep = (--d2);
}
