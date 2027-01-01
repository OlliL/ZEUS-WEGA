struct z4 { char c[4]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct z12 { long l[3]; };
extern struct z12 a12, *p12, q12[4], f12();
struct bf { int b0 : 1; int b1 : 5; unsigned b2 : 3; unsigned b3 : 9; int b4 : 6; unsigned b5 : 9; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

struct z4 h0(i, b, f, x, y, c, h, d)
register int i; struct bf b; float f; struct z4 x; register struct z4 *y; register char c; register unsigned char h; register double d;
{
	unsigned long u; register long l;
	register char v0; register char * v1; register long * v2; register double v3;
	struct z4 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	e1 |= (~(~(int)(~fl(l, i))));
	ff1 = ((-(~(ul2 >> 31))) * (double)uc1);
	uc1 = *cp++;
	g3[1].b2 = (double)l;
	g3[1].b2 %= (-(*cp++ == ((-*lp++) <= (~*lp++))));
	*y = m;
	return(q4[(0.0 > d1)]);
}

float h1(f, h, i, l, x, u)
float f; register unsigned char h; register int i; register long l; struct z5 x; unsigned long u;
{
	register struct z5 *y; register char c; register double d; struct bf b;
	register char v0; register unsigned char v1; register double v2; register long v3; register int v4; register unsigned v5; register double v6;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	u %= *ep;
	c1 *= (double)l;
	while ((int)*lp) { e1 = ((((-da[i]) == (d1 * d1)) >> ((~*cp++) == (int)l)) ? (-((int)ul1 >> (uc1 ? a[0] : a[2]))) : (*ep ? (int)(-fl(l, i)) : (int)(65536L ^ 256))); if (g1.b0) break; };
	l ^= (((((double)uc1 - d) > (double)i) ? (~(l << i)) : (long)i) == 10L);
	ul1 |= (~(~(~(-l))));
	i /= (-((int)l ^ j));
	return(((~((l1 - e) <= *dp)) ? ff1 : (da[i] * ((int)ul1 ? (-0.0) : ((long)c * 1.5)))));
}
