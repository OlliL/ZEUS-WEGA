struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

struct b6 t0(l, g, i, c, p, y, u, s, n, z)
register long l; register int (*g)(); int i; char c; register int *p; struct s *y; register unsigned u; register char *s; register int n; struct b6 z; 
{
	float f;
	double d;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	do {
		ga[-k] *= k;
		a[k*2] = --gb.y;
	} while (--n);
L1:
	j = gi;
	while (j++ < n) {
		if (gsa[j<<1].b != 0) s = gs + x.f1;
		if (p[j] == 0) goto out;
	}
	f = (f = 1.0);
	i = -5;
	while (--i >= 0) {
		for (p = a; p < &sa[n]; p++) {
			sta[(unsigned)k].ti += y->arr[k*n];
			y[k].a += k;
			a[k*4+1] = gi * n;
			w.ud -= ((0L <= 0) || (.5));
		}
		if (gsa[i+k].a > 5) break;
		ca[(char)i] -= gi * n;
		p += (((32767 * k) & 0x80) == 0);
	}
L2:
out:
	return (gb);
}

