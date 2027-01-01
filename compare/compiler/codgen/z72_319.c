struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

double t0(c, z, p, u, i, f)
register char c; struct b6 z; int *p; register unsigned u; int i; float f; 
{
	double d;
	register char *s;
	long l;
	int n;
	register struct s *y;
	int (*g)();
	register int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	a[(guu.ui - (w.ui & x.c))] &= (~ (ga[i-1] % 128));
	for (k = n; k > u; k++) {
		p[k<<1] = la[k*4+1] + n;
		k = n;
		while (k < 100) {
			gsa[k*2].b += k * n;
			gm[k+1][2] *= 0;
			ca[k] -= a[(unsigned)k] + n;
			p[1] &= ((-gf) != 100. ? 31 : (sizeof(struct s) * (i += 9)));
		}
		a[k-1] = gi * n;
		m += gla[k+n];
	}
L2:
L1:
	for (k = 1; k <= u; k++) {
		y[k<<1].a -= 0;
	}
	i = f0(&x, "str");
out:
	return (fd(x, p));
}

char *t1(n, d, p, i, f, l, g)
int n; double d; int *p; register int i; float f; long l; int (*g)(); 
{
	register char c;
	register struct s *y;
	unsigned u;
	char *s;
	struct b6 z;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
L2:
	if (((sl % 4L) >= 0L) && (guc > 0)) return;
out:
	return (s);
}

