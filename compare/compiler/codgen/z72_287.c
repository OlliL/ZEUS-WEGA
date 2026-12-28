struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct z16 { int i[8]; };
extern struct z16 a16, *p16, q16[4], f16();
struct z4 { long l[1]; };
extern struct z4 a4, *p4, q4[4], f4();
struct bf { int b0 : 5; unsigned b1 : 16; int b2 : 1; unsigned b3 : 5; int b4 : 2; int b5 : 2; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

long h0(u, b, x, y, f, c, l)
unsigned long u; struct bf b; struct z5 x; register struct z5 *y; float f; register char c; register long l;
{
	register double d; register unsigned char h; register int i;
	register double v0; register unsigned char v1;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	ul1 /= ((int)(-(3L * (long)i)) ? l : (-((8L > l1) ? 65536L : ((long)d + 100000L))));
	g3[1].b3 <<= --j;
	if (((u1 / -d2) * (((-*dp) + (-d1)) * (float)d1))) j--;
	fi(((a[i] ? ff1 : (double)u) != (double)uc1), y[i], u, g1, (~(8L > l)));
	m = y[1];
	ff1 -= (*lp < ((~(l & fl(l, i))) - (int)3L));
	return(*lp++);
}
