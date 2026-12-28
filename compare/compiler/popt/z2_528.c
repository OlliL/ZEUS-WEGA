struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char t0(y)
struct s *y; 
{
	register double d;
	float f;
	struct b6 z;
	register long l;
	int (*g)();
	unsigned u;
	register int i;
	char c;
	register int *p;
	register char *s;
	int n;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	{  int i; register char *s; static long l; long j; i = ((x.f2 & 2) == 0); s = gs; j = l; l++; }
	m &= gl;
L2:
L1:
out:
	return ((((k % 32767) * 31) << 16));
}

double t1(z, u, n, l, f, i, p, g, s)
struct b6 z; unsigned u; int n; register long l; float f; int i; register int *p; int (*g)(); char *s; 
{
	char c;
	double d;
	struct s *y;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	ga[(i << 7)] = gi;
	if ((((y->a != 32767) >> 8) >> n) < 0) return;
L1:
	return(((ga[1] & j) & y->f2));
out:
	;
}

