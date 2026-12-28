struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

double t0(c, g, f, u, p, n)
register char c; int (*g)(); float f; register unsigned u; register int *p; register int n; 
{
	register double d;
	register char *s;
	long l;
	struct s *y;
	struct b6 z;
	int i;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	switch (512) {
	case 20:
	case 10:
		gu |= (unsigned)w.ud;
		break;
	}
	st1 = sta[i];
	for (j = 100; j < gi; j++) {
		for (j = 0; j != 100; j += 2) {
			y->arr[j] -= (*gpf)();
		}
	}
L1:
out:
	return (da[w.ui]);
}

char t1(c, p, i, n)
char c; int *p; int i; register int n; 
{
	register long l;
	char *s;
	register int (*g)();
	struct b6 z;
	struct s *y;
	float f;
	register double d;
	register unsigned u;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	do {
		gs[j] = ca[n-j];
		u -= (((10 & 0xf0) == 0) >= 0xffffL ? ((p[1], p[k]) ^ *gp) : ((w.ui + 0x8000) >> 1));
		m += gsa[3*j].a;
	} while (--n);
	l -= 0xffff0000L;
	*q >>= (((! gla[k]) * --l) / h);
	i--;
L1:
L2:
out:
	return (((*gpf)(3, "str", &x) | a[-1L]));
}

