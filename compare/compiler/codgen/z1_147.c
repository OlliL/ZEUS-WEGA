struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v613[] = { 'a', 1, { 'b', 2 }, 3 };
char *v9434[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
static struct { int a : 4, b : 5, : 0, c : 2; } v9696 = { 1, 2, 3 };

long t0(n, z, d, g, l, c, y, s, i, u, f, p)
register int n; struct b6 z; double d; int (*g)(); register long l; char c; register struct s *y; register char *s; register int i; unsigned u; float f; register int *p; 
{
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	h = (((y->f2) - c) & 1);
	i &= (((*--p >> 9) & sizeof(struct s)), ((UC)gsa[u].b & 0x80));
	d++;
L1:
L2:
out:
	return ((unsigned)n);
}

float t1(y, i, g, n, s, d, c, f, p, u)
struct s *y; int i; int (*g)(); register int n; register char *s; register double d; register char c; float f; int *p; unsigned u; 
{
	struct b6 z;
	long l;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	j = (*g)();
L2:
L1:
out:
	;
}

