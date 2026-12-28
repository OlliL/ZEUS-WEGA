struct z10 { long l[2]; int x; };
extern struct z10 a10, *p10, q10[4], f10();
struct z2 { char c[2]; };
extern struct z2 a2, *p2, q2[4], f2();
struct z12 { char c[12]; };
extern struct z12 a12, *p12, q12[4], f12();
struct bf { unsigned b0 : 7; unsigned b1 : 4; int b2 : 3; unsigned b3 : 14; int b4 : 7; unsigned b5 : 15; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float f1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

float h0(f, u, y, x, d, i, c, b)
float f; unsigned long u; register struct z2 *y; struct z2 x; register double d; register int i; register char c; struct bf b;
{
	register long l; register unsigned char h;
	register int v0; register int v1; register int v2; register unsigned char v3; register char * v4; register int v5;
	struct z2 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	g2->bl *= 8L;
	fl(m, ea[j], (char)i, m);
	x = (*y = m);
	la[i] %= ((~(((char)i ? ul1 : u) | (*lp++ * ul1))) != (((la[i] > -1L) ? (~(unsigned long)u1) : u) / (a[0] ? c : (int)8L)));
	k += ((la[2] << i) << i);
	return(d1);
}

char h1(y, c, i)
register struct z10 *y; register char c; register int i;
{
	register unsigned char h; unsigned long u; struct z10 x; register double d; register long l; float f; struct bf b;
	register unsigned v0; register float v1; register int v2; register long v3; register long v4; register int v5; register char * v6;
	struct z10 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	if (a[2]) c1--;
	m = (i ? m : a10);
	la[i] *= (0.0 <= (3 ? (-(-(double)i)) : ((0.0 / -d2) / ((double)u - (double)l))));
	x = q10[a[i]];
	g2->bl |= 10L;
	return((da[i] <= ((~(int)d1) ? ((la[2] != 65536L) ? fa[j] : (-(float)d1)) : f)));
}

double h2(h, u, y, x, i, f, c, l)
register unsigned char h; unsigned long u; register struct z2 *y; struct z2 x; register int i; float f; register char c; register long l;
{
	struct bf b; register double d;
	register int v0; register char * v1; register char * v2;
	struct z2 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	y[1] = *p2;
	q2[i] = q2[(-(int)10L)];
	a2 = f2(((-65536L) == (a[i] ? (long)i : -1L)));
	bb.b1 |= (ea[j] | a[i]);
	if (((((h ? (int)l : (char)i) ? (u1 ? f : d1) : (double)i) + (-(-fd(d, f)))) > fa[j])) e1--;
	q2[(~(-g3[i].b0))] = (i ? m : a2);
	return(((((-fi(i, l)) ? -1L : (*lp | g2->bl)) < (-(~ul1))) / (-f1)));
}
