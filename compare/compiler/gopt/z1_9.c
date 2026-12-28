struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v1745 = 1e-3; float v1745f = 3.14159;
typedef struct v7063 { struct v7063 *l, *r; } Nv7063, *Pv7063; Pv7063 rv7063;
static int v4516[3][2] = { { 1, 2 }, { 3 }, 4 };

char t0(n, d, c, y, i)
register int n; register double d; char c; struct s *y; register int i; 
{
	float f;
	struct b6 z;
	register long l;
	int (*g)();
	int *p;
	char *s;
	unsigned u;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	u++;
	if ((((!i) * (!i ? 0 : 5)) - (double)*s++) >= 0.0) goto L1;
L1:
L2:
	for (p = sa; p < &ga[n]; p++) {
		y->arr[(unsigned)j] *= (sta[2].ti * k);
	}
out:
	;
}

t1(i, c, p, f, u, g, s, y, d, n)
int i; char c; register int *p; float f; unsigned u; int (*g)(); char *s; register struct s *y; double d; int n; 
{
	long l;
	struct b6 z;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (i = 100; i <= x.a; i -= 3) {
		if (sta[3*i].ti != sa[i]) continue;
		l += gm[i][2];
		q[3] %= 16L;
	}
L1:
L2:
	for (k = 1; k > n; k += n) {
		d += y->arr[k+n];
	}
out:
	return ((9));
}

