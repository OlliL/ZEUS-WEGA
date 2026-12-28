struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
float f; char c
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; auto extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v9185[3][2] = { { 1, 2 }, { 3 }, 4 };
int v7449 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);

char t0(n, i, f, u, d)
int n; register int i; float f; register unsigned u; double d; 
{
	struct b6 z;
	char *s;
	struct s *y;
	long l;
	char c;
	register int *p;
	register int (*g)();
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L2:
L1:
	*q = (l * x.b--);
	y->dd += guu.ui;
out:
	;
}

char *t1(f, c, d, s, i, u, y, n, z, g, l)
float f; char c; register double d; register char *s; int i; unsigned u; register struct s *y; register int n; struct b6 z; register int (*g)(); register long l; 
{
	int *p;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char cachar ca[300]; double da[3]; struct s x; union u w; static int stv;

	x. = (1.5 * (1.0 * (gi + 1e10)));
	sta[ga[ca[j]]].ti %= (gb.y * ((256 ^ *gp) * (32 ? w.uc[0] : 3)));
L1:
L2:
	*p = (!(gl) ? (v << 9) : (*s << 24));
out:
	return (s);
}

