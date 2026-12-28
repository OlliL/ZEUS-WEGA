struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v8252[] = { 'a', 1, { 'b', 2 }, 3 };
static int v3118[3][2] = { { 1, 2 }, { 3 }, 4 };
struct t v8592[] = { 'a', 1, { 'b', 2 }, 3 };

char *t0(l, d, n, f)
long l; double d; register int n; float f; 
{
	struct b6 z;
	unsigned u;
	char *s;
	register struct s *y;
	register char c;
	int *p;
	int (*g)();
	int i;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	if ((y->c << 4)) goto out;
	y->f2 = (v << 2);
	sc[j] %= (unsigned)*--p;
L2:
L1:
	if (((k < 0) << 7) == 0)
		*q++ %= gsa[k+2].b;
	else if ((x.c != 0 ? (y->dd > 0.0) : ((y->f1 << i) + (17 - u))) != 0)
		y->arr[gb.y] = gsp->nx->a;
	else
		x.arr[2] -= (! ((char)gla[j-1] ^ ++i));
out:
	return (s);
}

static t1(g, p, u, c, l, n, i, z, y, f, s, d)
register int (*g)(); int *p; register unsigned u; register char c; register long l; int n; int i; struct b6 z; register struct s *y; float f; register char *s; double d; 
{
	register int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	if (sta[u].tc == 0) goto L2;
	fl(sizeof(long), x);
L2:
out:
	return (*gp);
}

