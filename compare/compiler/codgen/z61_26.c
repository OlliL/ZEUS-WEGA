struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct z4 { char c[4]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct bf { int b0 : 2; unsigned b1 : 12; unsigned b2 : 16; unsigned b3 : 8; int b4 : 5; unsigned b5 : 14; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float f1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

h0(b, u, d)
struct bf b; unsigned long u; register double d;
{
	float f; register char c; register struct z5 *y; register long l; struct z5 x; register unsigned char h; register int i;
	register int v0;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	g3[1].b0 = 3;
	*lp++ -= ((((--j ? d : (double)l) == (double)i) * -1) ? ((~(i++ ? g1.bl : *lp)) - ((s[i] ? 65536L : (long)c) != la[i])) : (~(-(~ul1))));
	while (((float)d1 >= (-(double)l))) { e1 = (((3L > (-g1.bl)) ? ((int)d1 ? (double)uc1 : 1.5) : ((int)fl(l, i) ? (-da[i]) : (-*dp))) < fd(d, f)); if ((((int)(~g2->bl) / (~(fc() ? fc() : a[i]))) ? (-(((int)l ? f : d1) / f)) : 1.5)) break; };
	*y = f5(256);
	*y = *p5++;
	ul1 <<= (~8L);
	fi((~(--j ? la[2] : *lp)));
}

unsigned long h1(l, d, x, c, f, y, h, u)
register long l; register double d; struct z3 x; register char c; float f; register struct z3 *y; register unsigned char h; unsigned long u;
{
	struct bf b; register int i;
	register char v0;
	struct z3 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	while ((~*lp)) { g3[1].b4 = ((s[i] / ((-d2 != *dp) * f)) >= f); if ((char)i) break; };
	d1 += f1;
	return(g1.bl);
}
