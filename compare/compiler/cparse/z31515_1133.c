struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

int t0(i, y)
int i; struct s *y; 
{
	unsigned u;
	struct b6 z;
	char *s;
	long l;
	int (*g)();
	int *p;
	register int n;
	float f;
	double d;
	char c;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L2:
	if (((*q | q[c]) & y->b) <= (gf, (a[c] + 32))) {
		*p *= (((ca[n] - sa[u]) & (x.f2 | 8)) % 64);
		gl++;
		gu = v;
	}
L1:
	for (k = -5; k <= gi; k += 4) {
		y[k-1].a *= l * 3;
		gm[k+j][2] *= gl + m;
		p -= 2;
		if (y[k+n].a == 5) break;
	}
out:
	return (i);
}

struct b6 t1(d, s, f, g, i, y)
register double d; register char *s; float f; int (*g)(); int i; struct s *y; 
{
	int n;
	struct b6 z;
	register int *p;
	unsigned u;
	register long l;
	char c;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	x.f2 >>= (((gss.f2 & 2) == 0));
	do {
		if (ga[(unsigned)i] != 0) break;
		sta[-i].ti *= (sl);
	} while (--n);
L1:
	f0(gs);
L2:
out:
	return (gb);
}

