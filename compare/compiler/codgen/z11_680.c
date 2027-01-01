struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int (*v8719[])() = { f0, 0 };
struct t v283[] = { 'a', 1, { 'b', 2 }, 3 };
char v1110 = '\177', v1110b[3] = { 1, 2, 3 }; short v1110s = -5;

long t0(l, c, s, z, n, g)
long l; register char c; register char *s; struct b6 z; int n; register int (*g)(); 
{
	float f;
	int *p;
	register int i;
	double d;
	unsigned u;
	struct s *y;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if (!(la[k+2])) {
		(*g)();
		if (((4L) || (n != *gp) ? ((9 * x.f2) - fc(x, 3, s, 0x10000L)) : x.a) <= *s++)
			y->f2 = ((x.f2 += (16 << 15)) & *s);
		else if (((x.f1 %= guc) == 31) && ((!(!i)) && (*q++)))
			j += y->f1;
		else
			x.c /= (UC)s[3];
	}
	p -= 2;
	switch (((0.0 == .5 ? 2 : 512) != 7 ? (100000L, (*p++ | 16)) : (y->c))) {
	case 20:
		break;
	case 10:
	default:
		*y = x;
	}
L1:
	for (p = a; p < &sa[n]; p++) {
		gss.f2 <<= v;
		gsa[j*n].b *= gi * n;
		j += gm[3*j][2];
		la[(char)j] -= ca[j-1];
	}
L2:
	v /= su;
out:
	return ((UC)v);
}

long t1(s, f, l, i, c, n, z, u, g)
char *s; float f; register long l; register int i; register char c; register int n; struct b6 z; unsigned u; register int (*g)(); 
{
	register struct s *y;
	int *p;
	double d;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	k = 1;
	while (k++ < 100) {
		gla[k+i] *= p[k*4+1] + n;
	}
	if (!(q[n]++ < 0)) return;
	do {
		si += p[3*j];
		sa[-j] *= j * n;
		si += gm[k][n-j];
		if (y[3*j].a < 0) break;
	} while (*s++);
L1:
	if (4 < 0x8000) {
		if ((q[3], *q)) return;
		if ('\0' < 0xff)
			x.dd *= (-(gd = (y->f1 <= -128)));
		else if (si < 31)
			l /= --w.ul;
		else
			*s++ += (y->c ^= 5);
		return;
	}
	e = (--x.arr[j-1] >> 1);
L2:
out:
	;
}

