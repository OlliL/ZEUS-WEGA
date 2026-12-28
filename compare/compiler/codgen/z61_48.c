struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct z6 { long l[1]; int x; };
extern struct z6 a6, *p6, q6[4], f6();
struct z12 { long l[3]; };
extern struct z12 a12, *p12, q12[4], f12();
struct bf { unsigned b0 : 15; unsigned b1 : 4; unsigned b2 : 3; int b3 : 13; unsigned b4 : 9; int b5 : 6; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float f1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

double h0(u, h, l, i, x, d, f)
unsigned long u; register unsigned char h; register long l; register int i; struct z5 x; register double d; float f;
{
	register char c; register struct z5 *y; struct bf b;
	register unsigned char v0;
	struct z5 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	ul1 /= ((((int)d1 ? (ul2 / i) : (-ful(u))) <= 8L) / ((((int)d1 ? u : k) << j) <= ((-g2->bl) >> j)));
	x = q5[cp[j]];
	fi((((unsigned long)u1 << -1) - *ep), ((u1 ? cp[j] : g2->b4) ? *lp : l), s, (~(~la[i])), 3L);
	while (*ep) { bb.b3 = (int)(~-1L); if ((-(-0.0))) break; };
	k *= (-((~(--j ? -1L : g1.bl)) - (-(h ? (unsigned long)u1 : *lp++))));
	e1 += cp[j];
	a5 = *y;
	return((((-(fd(d, f) - (double)l)) + ((~3L) * (fc() ? -d2 : 0.0))) / ((-(i ? fl(l, i) : ful(u))) / ((17 - i) ? fa[j] : (-1.5)))));
}
