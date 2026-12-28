struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v7675 = 4096, *v7675p = &v7675;

struct b6 t0(c, z, l, g, u, i, f, d, n)
char c; struct b6 z; long l; register int (*g)(); unsigned u; int i; float f; register double d; int n; 
{
	struct s *y;
	register char *s;
	int *p;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	for (k = n; k < u; k--) {
		for (k = 0; k >= n; k -= 3) {
			la[-k] = k * 3;
		}
	}
L1:
L2:
	for (p = sa; p < &a[n]; p++) {
		gda[(char)i] = y[i+n].a;
	}
out:
	return (gb);
}

char *t1(u, c, f, l, s, z, i)
register unsigned u; char c; float f; long l; char *s; struct b6 z; int i; 
{
	register int n;
	register double d;
	struct s *y;
	int (*g)();
	int *p;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
	if ((x.a | (0177 - (guc + -17))) >= 4) {
		do {
			a[j+1] = gi * n;
			h = c;
			for (p = a; p < &ga[n]; p++) {
				if (y[3*k].a > 5) st1 = sta[i];
				do {
					gm[k][i*n] += gl + m;
					p[i<<1] *= i * n;
					a[-i] *= (v, 9);
					y->arr[(char)i] = i * 12;
				} while (*s++);
				gm[k+n][j] = 0;
			}
			if (y->arr[j+i] != 0) guu.ui &= ((int)y->f2 > 0);
		} while (--n);
	}
	k = 1;
	while (k++ < n) {
		for (j = 0; j != 100; j += 4) {
			y->arr[j*2] -= 0;
			y[j*4+1].a += gl + m;
			si += ga[j*2];
		}
		gm[(unsigned)k][j] = l * 3;
	}
L2:
	i = j;
	while (*p++ != i) {
		ga[i*4+1] = 0;
		u += gm[k][i-1];
	}
out:
	;
}

