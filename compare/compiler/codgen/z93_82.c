struct z300 { int i[150]; };
extern struct z300 a300, *p300, q300[4], f300();
struct z2 { int i[1]; };
extern struct z2 a2, *p2, q2[4], f2();
struct z10 { long l[2]; int x; };
extern struct z10 a10, *p10, q10[4], f10();
struct bf { unsigned b0 : 16; unsigned b1 : 2; unsigned b2 : 2; int b3 : 11; int b4 : 11; int b5 : 12; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

h0(x, b, f, u, i, d)
struct z300 x; struct bf b; float f; unsigned long u; register int i; register double d;
{
	register struct z300 *y; register unsigned char h; register char c; register long l;
	register unsigned char v0; register long * v1; register unsigned v2; register unsigned v3; register float v4; register int v5; register unsigned char v6;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	a[i] %= (((-(bb.b2 * (char)i)) ? d : (-((float)d1 + 1.5))) <= (((-fa[j]) >= (g3[i].b1 ? (double)uc1 : f)) ? (-(0 ? f : (double)i)) : e));
	c1 *= (-(int)d1);
	if (((~(-(long)c)) != (ul1 * k))) uc1--;
	u -= (((3 ? (-j) : (1.5 <= da[i])) ? (((double)uc1 > d1) ? (u << i) : (~g2->bl)) : k) != ((-l) >> 1));
	while ((int)(((~g1.bl) << 16) % ((~--j) + uc1))) { j = ((((-*cp++) ? (ul1 + (int)d1) : (100000L * l1)) >> 8) >= (-g2->bl)); if ((~(((~17) % (~*ep)) ? g2->bl : ful(u)))) break; };
	*lp ^= a[1];
	ul1 &= (3L << -1);
	ul1 -= ((-(-(~(long)d))) / 10L);
}
