struct z6 { long l[1]; int x; };
extern struct z6 a6, *p6, q6[4], f6();
struct z2 { int i[1]; };
extern struct z2 a2, *p2, q2[4], f2();
struct z5 { char c[5]; };
extern struct z5 a5, *p5, q5[4], f5();
struct bf { int b0 : 1; unsigned b1 : 4; unsigned b2 : 9; unsigned b3 : 8; unsigned b4 : 3; unsigned b5 : 10; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

float h0(u, c, b, d, h, i, l, f)
unsigned long u; register char c; struct bf b; register double d; register unsigned char h; register int i; register long l; float f;
{
	register struct z2 *y; struct z2 x;
	register float v0; register char v1;
	struct z2 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	g2->bl = ((((u1 ? l1 : la[i]) >> 1) * ((k <= l) ? (u1 ? (int)d1 : --j) : a[1])) >> 31);
	while ((-(0.0 == ((-a[1]) ? 1.5 : (uc1 ? d1 : -d2))))) { bb.b1 = 256; if (la[i]) break; };
	*--p2 = *p2++;
	u += bb.b0;
	while ((((-l) >= ((~*lp) >> 1)) ? a[i] : (a[1] ? (ff1 > ff1) : ((-65536L) != (~fl(l, i)))))) { uc1 = ((3L * (3L - (*lp >> 16))) != (k + fc())); if ((int)(*lp++ + ((int)l ? (8L + 3L) : ((long)c / k)))) break; };
	uc1 &= (-(((d < fa[j]) ? ul2 : (long)i) + (((unsigned long)u1 >> 8) % (ul1 >> 8))));
	*p2 = q2[(-bb.b0)];
	k += (~fl(l, i));
	return(((int)(ul2 / (*ep ? la[2] : *lp++)) / d1));
}
