struct z7 { char c[7]; };
extern struct z7 a7, *p7, q7[4], f7();
struct z10 { char c[10]; };
extern struct z10 a10, *p10, q10[4], f10();
struct z4 { char c[4]; };
extern struct z4 a4, *p4, q4[4], f4();
struct bf { int b0 : 5; int b1 : 7; unsigned b2 : 9; unsigned b3 : 3; unsigned b4 : 9; unsigned b5 : 6; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

struct z7 *h0(i, l, c, u, f, x, d)
register int i; register long l; register char c; unsigned long u; float f; struct z7 x; register double d;
{
	struct bf b; register struct z7 *y; register unsigned char h;
	register char * v0; register char v1; register char v2; register float v3; register double v4; register int v5; register long * v6;
	struct z7 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	(*pf)((-(10L - d)), *p7++);
	f7(d1, *p7++, (int)l);
	l = 3;
	x = m;
	q7[0] = y[i];
	return(y);
}
