struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v4091 = 1;
char v6227 = '\177', v6227b[3] = { 1, 2, 3 }; short v6227s = -5;
static struct { int a : 4, b : 5, : 0, c : 2; } v9708 = { 1, 2, 3 };
double v939 = 1.0; float v939f = 0.0;

static t0(d, c, p)
register double d; char c; int *p; 
{
	register char *s;
	struct b6 z;
	int (*g)();
	int i;
	register struct s *y;
	register unsigned u;
	register long l;
	float f;
	int n;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	fl(3, p, 2L, "str");
	for (k = 100; k != 10; k += n) {
		if (ca[n-k] != 0) break;
		a[i-1] = (p[-2] %= y->arr[0]);
		j += y->arr[-k];
		gs[k+n] *= gla[-k] + n;
	}
L1:
	for (j = n; j != 10; j--) {
		sa[j<<1] += l * 3;
		y->a <<= (UC)sta[2].tc;
	}
L2:
out:
	return (ga[u]);
}

