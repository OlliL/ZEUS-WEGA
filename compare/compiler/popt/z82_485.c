struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

int t0(g, d, s, y, p, c, i, n)
register int (*g)(); register double d; char *s; register struct s *y; register int *p; register char c; register int i; register int n; 
{
	float f;
	long l;
	struct b6 z;
	unsigned u;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	y->c /= (gs[gss.f2]);
L2:
L1:
	q[gsa[i].b] = (short)x.f2;
out:
	return ((i -= v++));
}

struct s *t1(z, f, p, n)
struct b6 z; float f; register int *p; int n; 
{
	register int i;
	long l;
	char c;
	int (*g)();
	register struct s *y;
	unsigned u;
	char *s;
	register double d;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
L2:
	x.a += (guc | (((3 & 2) == 0) % 10));
	return;
	if (*p++ == ((p - gp) ^ ((y->a & x.f2) & 0x8000))) goto L2;
	y->dd = ((0xffffL > la[i+1]) && (gla[j-1]));
out:
	return (y);
}

