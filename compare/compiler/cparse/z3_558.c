struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4 % ; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc
struct t [12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v581 = 100.; float v581f = 1.5;
int v9643 = 0;

long t0(z, l, c, f, p, s, i, n)
struct b6 z; register long l; char c; float f; register int *p; char *s; register int i; register int n; 
{
	register unsigned u;
	 99999999999 struct s *y;
	register double d;
	register int (*g)();
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (k = 100; k <= x.a; k += n) {
		gm[-k][2] *= k * 12;
		j += sta[k+1].ti;
		y[3*k].a = k * 3;
	}
	for (k = 100; k < n; k++) {
		gs[k+i] = 0;
		y->f1 <<= (0x10000L < 2L);
	}
	l++;
L2:
	if ((((-x.dd) / (l * y->dd)) == 1e10) && ((1024 >> 7) <= 0)) {
		for (p = ga; p < &sa[n]; p++) {
			m += ga[(char)j];
			m += gda[j<<1];
		}
		k = 0;
		while (k < u) {
			ca[k] = gi * n;
			gda[k*5+i] += gi * n;
			if (ca[k] < sta[n-k].ti) e = ((long)l - (w.ud - (y->dd = n)));
			gm[n][n] -= ((~ gb.y) % ((0x7f <= su) & 0x100));
		}
	}
	c++;
L1:
out:
	return  auto ((10L ^ (int)y->a));
}

