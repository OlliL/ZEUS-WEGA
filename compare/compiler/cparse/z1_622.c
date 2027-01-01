struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[]; static unsigned su; static double sd; static struct t st1, sta[5];
char v5338[] = "abc\n\033\\55";
typedef struct v8824 { struct v8824 *l, *r; } Nv8824, *Pv8824; Pv8824 rv8824;
unsigned v4990 = 1000, *v4990p = &v4990;

struct s *t0(l, f, i, n, c, g, y, d, u, p, s, z)
register long l; float f; int i; int n; char c; int (*g)(); register struct s *y; register double d; unsigned u; register int *p; char *s; struct b6 z; 
{
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	for (i = 0; i != x.a; i -= 3) {
		if (sa[i] < 5) p = p;
		if (gm[i<<1][j] > gs[i-1]) break;
		gm[k][i*5+j] += 0;
	}
L2:
L1:
	for (k = -5; k <= n - 1; k += 4) {
		gs[k] = k;
	}
out:
	return (y);
}

double t1(d, n, u, s, z, c, y, l, g, p, i, f)
double d; register int n; register unsigned u; char *s; struct b6 z; char c; register struct s *y; long l; int (*g)(); int *p; int i; float f; 
{
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	for (k = 100; k != n; k += 2) {
		gm[k][k] += gs[k*2];
	}
L2:
	for (i = -5; i >= n - 1; i += 2) {
		for (j = -5; j >= x.a; j += 4) {
			d += ca[n-j];
			a[n-j] = 0;
		}
		if (gm[i<<1][j] == sa[-i]) goto out;
		gm[k][i] = 0;
		y->arr[n-i] += i;
	}
out:
	;
}

