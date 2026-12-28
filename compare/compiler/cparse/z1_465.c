struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

double t0(l, y, c, i, g, f, d)
long l; register struct s *y; register char c; register int i; register int (*g)(); float f; double d; 
{
	struct b6 z;
	register int *p;
	char *s;
	int n;
	register unsigned u;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	while ((l /= w.ul).ul)) {
		v ^= v;
	}
	(*p)++;
	(*g)();
L2:
L1:
	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = ((!i) | 1024); s = gs; j = l; *s++ = i; }
out:
	;
}

static t1(d, u, i, z, s, n)
double d; unsigned u; register int i; struct b6 z; register char *s; int n; 
{
	register int *p;
	register int (*g)();
	long l;
	struct s *y;
	char c;
	float f;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	f--;
	for (k = 0; k != gi; k--) {
		y[k<<1].a += k * n;
		ca[k+n] += gi * n;
		gsa[k].a += gda[k-1];
	}
L1:
L2:
out:
	;
}

