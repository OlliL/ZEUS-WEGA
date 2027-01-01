struct z20 { int i[10]; };
extern struct z20 a20, *p20, q20[4], f20();
struct z16 { int i[8]; };
extern struct z16 a16, *p16, q16[4], f16();
struct z4 { int i[2]; };
extern struct z4 a4, *p4, q4[4], f4();
struct bf { int b0 : 16; int b1 : 10; int b2 : 14; unsigned b3 : 8; unsigned b4 : 3; unsigned b5 : 16; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

float h0(u, i, d, h, c, l, b, f)
unsigned long u; register int i; register double d; register unsigned char h; register char c; register long l; struct bf b; float f;
{
	register struct z16 *y; struct z16 x;
	register long v0; register char * v1; register long v2; register unsigned v3;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	u1 = g2->bl;
	*y = y[1];
	*--p16 = m;
	if (((h * (e * (0 ? (double)u : e))) - ((-(h / 17)) ? *dp : ((~(int)d1) ? 0.0 : fd(d, f))))) h = 1;
	g2->bl -= (int)l1;
	h >>= (la[2] < (65536L | ((long)i * la[i])));
	return((double)i);
}

long h1(l, x, f, u, y, d)
register long l; struct z16 x; float f; unsigned long u; register struct z16 *y; register double d;
{
	register unsigned char h; register char c; register int i; struct bf b;
	register int v0;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	l1 += 3L;
	la[i] /= (-h);
	(*pf)(((-*cp++) ? -d2 : 1.5), q16[i], (fd(d, f) <= (256 ? (double)l : 1.5)), ((g3[i].b2 ? (int)l : a[i]) ? ((long)c >> 31) : k));
	return(((~(i ? ul2 : (long)d)) & ((((long)i >> 8) ^ ((long)i << -1)) & (ul1 >> j))));
}

unsigned long h2(c, i, l, b, d, f, h, y, u)
register char c; register int i; register long l; struct bf b; register double d; float f; register unsigned char h; register struct z16 *y; unsigned long u;
{
	struct z16 x;
	register int v0; register unsigned v1; register long v2;
	struct z16 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	q16[(*cp++ && c)] = m;
	if (ff1) s[j] = 1;
	return((fc() ? (((-0.0) >= (--j ? *dp : d)) ? (~(~l1)) : (ul2 >> 1)) : (-(~l1))));
}
