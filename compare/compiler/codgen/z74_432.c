struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct z20 { char c[20]; };
extern struct z20 a20, *p20, q20[4], f20();
struct z3 { char c[3]; };
extern struct z3 a3, *p3, q3[4], f3();
struct bf { int b0 : 4; int b1 : 14; int b2 : 14; int b3 : 15; int b4 : 3; unsigned b5 : 8; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

h0(i, h, x, d, c, b, f, l, u)
register int i; register unsigned char h; struct z20 x; register double d; register char c; struct bf b; float f; register long l; unsigned long u;
{
	register struct z20 *y;
	register int v0; register unsigned v1; register int v2; register char * v3; register char * v4; register unsigned v5; register double v6;
	struct z20 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	if ((-l)) u1 = 1;
	if ((g1.b0 ? fl(l, i) : (((-u) % l1) >> 1))) g3[1].b3 = 0;
	ff1 /= (-fa[j]);
	while (256) { g1.b1 = ((-(-(double)uc1)) < (-((~ea[j]) + (double)l))); if ((fl(l, i) - k)) break; };
	*lp <<= (~(((~(long)c) / (-*lp++)) << 16));
	if ((g1.b0 ? (((-*dp) < (3 ? 0.0 : da[i])) ? (~(g1.bl | l)) : ((e1 ? u : fl(l, i)) % (~-1L))) : *lp)) s[j] = 1;
}

struct z3 *h1(x, c, f, u, d, l, b, h)
struct z3 x; register char c; float f; unsigned long u; register double d; register long l; struct bf b; register unsigned char h;
{
	register int i; register struct z3 *y;
	register unsigned v0; register char v1; register double v2; register int v3;
	struct z3 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	uc1 %= ((((double)l < (da[i] - da[i])) ? (~(*dp > fa[j])) : ((l & g1.bl) >= ((long)i / 65536L))) < (((~ful(u)) % (int)g1.bl) > (-(~g2->bl))));
	fd((-(-ff1)), g1, ((-l) >> i), (double)l);
	if ((((ful(u) > (l >> -1)) ? (~(~ul1)) : ((-g2->bl) >> -1)) << j)) a[i]--;
	if ((float)d1) s[j] = 0;
	if (k) g3[i].b5--;
	return(y);
}
