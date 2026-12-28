struct z7 { char c[7]; };
extern struct z7 a7, *p7, q7[4], f7();
struct z12 { char c[12]; };
extern struct z12 a12, *p12, q12[4], f12();
struct z300 { char c[300]; };
extern struct z300 a300, *p300, q300[4], f300();
struct bf { int b0 : 11; int b1 : 13; int b2 : 11; unsigned b3 : 7; int b4 : 4; unsigned b5 : 9; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

long h0(d, i, b, h, y)
register double d; register int i; struct bf b; register unsigned char h; register struct z300 *y;
{
	register long l; register char c; struct z300 x; float f; unsigned long u;
	register char * v0; register float v1; register long v2; register double v3; register char * v4; register unsigned char v5;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	la[i] += 3L;
	e /= ((-cp[j]) ? l1 : (((long)d | (~ful(u))) << 1));
	la[i] *= ((~(~c)) ? 65536L : ((-1L / (ful(u) ^ l1)) ^ (-(fl(l, i) % a[i]))));
	fd(&m, (-(int)(long)d));
	c >>= (c ? (int)fl(l, i) : (~((17 >> g2->b0) ? (-ea[j]) : (~g1.b4))));
	*ep += (fi(i, l) ? (-(unsigned long)u1) : ((-(3L + 0)) ^ ((f < fa[j]) ? (-*lp++) : (~(unsigned long)u1))));
	la[i] &= 8L;
	if (((-da[i]) > ((-(*ep ? (double)l : fa[j])) + (-(--j ? da[i] : (float)d1))))) (*g2).b3++;
	return((~(-(*lp | ((long)i * a[0])))));
}
