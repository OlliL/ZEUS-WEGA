struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

struct s *t0(c, n, z, y, p, i, l, u)
char c; register int n; struct b6 z; register struct s *y; register int *p; register int i; long l; register unsigned u; 
{
	double d;
	int (*g)();
	float f;
	char *s;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	do {
		if (y[3*k].a != 0) goto out;
		gla[-k] = k;
		k = -5;
		while (k < n) {
			gsa[3*k].a *= k * 12;
			*--p ^= guu.ui;
		}
		j += ca[k*n];
	} while (--n);
L1:
	for (p = a; p < &a[10]; p++) {
		ca[j*n] = p[j+1];
		k = 0;
		while (*p++ != k) {
			ca[k] -= gs[n-k];
			for (k = gi; k <= x.a; k -= 3) {
				p[3*k] -= ca[(char)k] + n;
				u += a[k+i];
				y[k*n].a *= gsa[(unsigned)k].a + n;
				gm[k+i][2] = gl + m;
			}
			p[1] &= ((unsigned)d & 0xff);
		}
		gda[j] -= gsa[j].a;
		si += ga[n-j];
	}
	x.arr[(w.uc[0] |= (64 & 0x8000))] |= ++ga[j-1];
	x.f2 = (u + (x.f2 %= (-17 >> 7)));
L2:
out:
	return (y);
}

