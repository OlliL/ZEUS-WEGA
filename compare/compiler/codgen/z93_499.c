struct z4 { long l[1]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z1 { char c[1]; };
extern struct z1 a1, *p1, q1[4], f1();
struct z12 { int i[6]; };
extern struct z12 a12, *p12, q12[4], f12();
struct bf { int b0 : 8; int b1 : 12; int b2 : 1; unsigned b3 : 6; int b4 : 8; unsigned b5 : 2; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

double h0(i, b, f, u, x)
register int i; struct bf b; float f; unsigned long u; struct z12 x;
{
	register struct z12 *y; register double d; register long l; register unsigned char h; register char c;
	register int v0; register double v1;
	struct z12 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	k |= (-(long)c);
	m = *y;
	g2->bl |= ((-((l1 >> 16) / (cp[j] ? *lp++ : 3L))) % ((((double)uc1 != (double)uc1) ? (~ul1) : la[i]) << 8));
	x = q12[i];
	k /= (((-k) + ((-10L) <= (ful(u) - ful(u)))) >> 31);
	*lp &= s[i];
	while ((unsigned long)u1) { u1 = ((((h ? g2->bl : la[2]) | 3L) <= ((s[i] ? k : u) % ((double)u < da[i]))) / (~((-10L) != (~ful(u))))); if ((-d2 > (((a[i] ? fl(l, i) : k) > (-(long)c)) ? (-(-0.0)) : ((-e) * (g1.b0 ? -d2 : (double)uc1))))) break; };
	y[1] = *p12++;
	return(((((int)u ? (f == (double)uc1) : (g1.b0 ? (char)i : cp[j])) ? a[2] : (-(~i))) ? ((-(-i++)) * (double)l) : ((-(f <= (double)uc1)) ? -d2 : (-da[i]))));
}
