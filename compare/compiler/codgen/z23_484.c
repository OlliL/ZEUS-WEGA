struct z300 { int i[150]; };
extern struct z300 a300, *p300, q300[4], f300();
struct z4 { long l[1]; };
extern struct z4 a4, *p4, q4[4], f4();
struct z20 { long l[5]; };
extern struct z20 a20, *p20, q20[4], f20();
struct bf { unsigned b0 : 4; unsigned b1 : 16; unsigned b2 : 2; unsigned b3 : 1; int b4 : 13; unsigned b5 : 4; char bc; long bl; } g1, *g2, g3[3];
extern int e1, e2, *ep, ea[9]; extern long l1, l2, *lp, la[5]; extern unsigned u1; extern unsigned long ul1, ul2; extern char c1, *cp, ca[9]; extern unsigned char uc1; extern double d1, d2, *dp, da[4], fd(); extern float ff1, fa[4]; long fl(); char fc(); int fi(), (*pf)(); unsigned long ful();

float h0(i, y, b, l, x, h)
register int i; register struct z300 *y; struct bf b; register long l; struct z300 x; register unsigned char h;
{
	unsigned long u; register double d; float f; register char c;
	register long * v0; register char v1; register unsigned v2; register int v3;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	u ^= (-(-(*cp++ ? la[2] : (*lp++ << j))));
	m = (*y = m);
	return(-d2);
}

char h1(i, l, h, y, c, f)
register int i; register long l; register unsigned char h; register struct z300 *y; register char c; float f;
{
	unsigned long u; register double d; struct z300 x; struct bf b;
	register char * v0; register long * v1; register double v2;
	struct z300 m; struct bf *bp, bb; long k; double e; int j, a[6]; char s[7];
	bb.b1 &= 3L;
	while ((la[i] >= ul2)) { *ep = bb.b5; if ((*ep & fi(i, l))) break; };
	la[i] |= u;
	d *= (la[2] != ((((unsigned long)u1 >= g1.bl) ? (-1L / fi(i, l)) : (-l1)) - a[0]));
	l <<= ((((a[i] ? (int)l : ea[j]) ? (-l1) : (a[i] ? la[2] : u)) << j) + ((h ? (int)g1.bl : --j) ? ((fd(d, f) > da[i]) ? 17 : 256) : ((-1 >> e1) / s[i])));
	a[i] = (fi(i, l) >> (int)g2->bl);
	m = q300[(-a[1])];
	j <<= (a[2] >= (*lp <= (256 ? (-l) : (~k))));
	return((((k << 1) > (long)i) * (fd(d, f) >= (-(a[0] - (double)i)))));
}
