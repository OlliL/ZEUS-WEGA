struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int (*v3860[])() = { f0, 0 };
long v5707[] = { '\n', 255, 100, 2 };
static struct { int a : 4, b : 5, : 0, c : 2; } v4195 = { 1, 2, 3 };

double t0(i)
int i; 
{
	register double d;
	char *s;
	register struct s *y;
	int n;
	long l;
	unsigned u;
	float f;
	struct b6 z;
	register char c;
	int (*g)();
	register int *p;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	i = 0;
	while (i--) {
		if (gsa[i].a != 5) break;
		gm[k][i-1] = (100. ? 0xff : stv);
	}
L1:
	gi -= ((x.c ^= (1024 == -256)) & (0xff ^ f0(gs)));
L2:
	for (i = gi; i <= 10; i += 2) {
		ga[i+1] -= i;
		gm[i][j] = i * 7;
	}
out:
	return (.5);
}

int t1(f, i, l, n, c, g, d)
float f; register int i; long l; int n; register char c; int (*g)(); double d; 
{
	struct s *y;
	register int *p;
	struct b6 z;
	unsigned u;
	char *s;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	do {
		gsa[0].b += (UC)gsa[2].a;
		l += gm[k*n][j];
	} while (l-- > 0);
L2:
	return((ca[c] * k));
	guu.ui ^= (((guu.ui += i) & (p[1])) + *gp);
	gi -= sa[-2];
out:
	;
}

