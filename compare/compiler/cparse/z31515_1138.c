struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu()(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

t0(p, f, i, y, c, l)
int *p; float f; register int i; struct s *y; char c; register long l; 
{
	register unsigned u;
	char *s;
	struct b6 z;
	double d;
	int n;
	int (*g)();
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv "a" "b" = 3;

	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = p[32767]; s = gs; j = l; ga[i] = j; }
L2:
	p -= 2;
L1:
out:
	return ((guc ^ *--p));
}

static t1(z, s, u)
struct b6 z; register char *s; unsigned u; 
{
	long l; ? 
	register int n;
	register int *p;
	int i;
	register char c;
	float f;
	double d;
	struct s *y;
	register int (*g)();
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L2:
L1:
	for (i = n; i != n; i += 4) {
		do {
			gm[k-1][j] += ga[k*n];
			y[k*n].a = l * 3;
		} while (++k < u);
		if (gm[i*4+1][2] < 0) break;
	}
	da[3] = w.ud;
out:
	return ((gi - (*g)()));
}

