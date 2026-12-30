struct z12 { int i[6]; };
extern struct z12 a12, *p12, q12[4], f12();
struct z8 { int i[4]; };
extern struct z8 a8, *p8, q8[4], f8();
struct z2 { int i[1]; };
extern struct z2 a2, *p2, q2[4], f2();
struct bf { unsigned b0 : 2; unsigned b1 : 15; int b2 : 7; unsigned b3 : 13; int b4 : 11; int b5 : 12; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

h0(u, c, y, h, x, i, d)
unsigned long u; register char c; register struct z2 *y; register unsigned char h; struct z2 x; register int i; register double d;
{
	struct bf b; float f; register long l;
	register int v0;
	struct z2 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	l += ((-la[i]) ^ g1.bl);
	f -= (int)65536L;
	*lp = (~(-(~(a[i] ? (long)d : *lp++))));
	while ((-(((c ? (float)d1 : 1.5) < fa[j]) ? ((~fi(i, l)) ? (c ? g1.bl : 100000L) : (~3L)) : ((ful(u) >> 31) >> j)))) { s[j] = ((-(*lp++ << j)) > u); if ((~(((*lp++ >> -1) >> 8) >> -1))) break; };
	*ep += (float)d1;
	*p2 = *p2++;
	if (((~fi(i, l)) * ((-(10L & (unsigned long)u1)) != (i ? (0 ? 65536L : *lp) : (*lp & uc1))))) i++;
	*p2 = m;
}
