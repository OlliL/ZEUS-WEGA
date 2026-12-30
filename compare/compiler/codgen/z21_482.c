struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(c, n, l, u)
register char c; register int n; long l; unsigned u; 
{
	float f;
	register int (*g)();
	int *p;
	register struct s *y;
	double d;
	struct b6 z;
	int i;
	char *s;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
L2:
	s[1] = (!(-8 < 0));
out:
	return (ga[15]);
}

unsigned t1(p, f, c, l, z)
int *p; float f; register char c; register long l; struct b6 z; 
{
	register struct s *y;
	double d;
	register int (*g)();
	unsigned u;
	register int n;
	char *s;
	register int i;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	j = gi;
	while (j--) {
		la[j*5+k] = j * n;
		y[j].a = gla[n-j];
		p[(char)j] -= gi * n;
	}
	gd = (((0x7fff | x.b) >> i) % 0xffffL);
	for (i = 0; i > u; i -= 3) {
		sa[i-1] = (*p);
	}
L1:
	gm[(f0() / (gm[3][j] ^ h))][fl()] |= 'a';
	sta[*p++].ti = *gp;
L2:
out:
	;
}

