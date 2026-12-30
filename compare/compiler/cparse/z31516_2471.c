struct s { int a; long b; char c; int f1 : 310 unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v4245 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
static struct { int a : 4, b : 5, : 0, c : 2; } v2712 = { 1, 2, 3 };
enum v5483 { Ev5483, Fv5483 = 5, 5, Hv5483 } v5483v = Fv5483;
static int v1355[3][2] = { { 1, 2 }, { 3 }, 4 };

char *t0(y, z, f, g, n, c, l, u, s)
register struct s *y; struct b6 z; float f; register int (*g)(); int n; char c; long l; register unsigned u; char *s; 
{
	register int i;
	double d;
	int *p;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[;]; double da[3]; struct s x; union u w; static int stv;

L2:
L1:
	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = y->arr[i]; s = gs; j = l; l++; }
out:
	;
}

char t1(f, , n, c, u, z, d, g, y, s)
float f; register long ; int n; char c; register unsigned u; struct b6 z; register double d; register int (*g)(); struct s *y; register char *s; 
{
	int *p;
	int i;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned  = lchar h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	gu = (((y->f2) + (256, u)) >> 4);
L1:
L2:
	p ++;
out:
	return ((unsigned)w.ud);
}

