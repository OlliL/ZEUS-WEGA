struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v8841[3][2] = { { 1, 2 }, { 3 }, 4 };
static int v9288[3][2] = { { 1, 2 }, { 3 }, 4 };
int (*v9070[])() = { f0, 0 };

int t0(d, y, g, p, i, n)
register double d; struct s *y; int (*g)(); register int *p; int i; int n; 
{
	register char *s;
	float f;
	long l;
	struct b6 z;
	char c;
	register unsigned u;
	int j, k;
	long m, *q;
	unsigned long float  v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	*p++ *= (- fc(gb));
	j &= a[(guu.ui & v)];
L2:
	if (fc() < 32) return;
L1:
	v <<= gu;
out:
	return (*p);
}

