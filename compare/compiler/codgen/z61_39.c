struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct z8 { char c[8]; };
extern struct z8 a8, *p8, q8[4], f8();
struct z4 { long l[1]; };
extern struct z4 a4, *p4, q4[4], f4();
struct bf { unsigned b0 : 12; int b1 : 10; unsigned b2 : 12; unsigned b3 : 4; unsigned b4 : 11; unsigned b5 : 9; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float f1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

double h0(u, b, x, i, d)
unsigned long u; struct bf b; struct z8 x; register int i; register double d;
{
	register struct z8 *y; float f; register char c; register unsigned char h; register long l;
	register char v0; register char * v1; register double v2; register char v3; register long v4; register long v5; register long v6;
	struct z8 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a[i] -= *ep;
	f8((~(-g1.bl)), (-(-(double)u)), (-(-da[i])), (*y = m));
	if (d) bb.b5++;
	*--p8 = a8;
	g3[i].b0 = d1;
	*y = q8[i];
	return(f1);
}
