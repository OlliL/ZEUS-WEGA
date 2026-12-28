struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
long v8237[] = { 128, 0, 256, 4 };
static struct { int a : 4, b : 5, : 0, c : 2; } v7566 = { 1, 2, 3 };
int v5641 = '\0';
enum v224 { Ev224, Fv224 = 5, Hv224 } v224v = Fv224;

struct s *t0(c, n)
register char c; int n; 
{
	register int *p;
	int i;
	struct b6 z;
	struct s *y;
	float f;
	register unsigned u;
	register double d;
	long l;
	register char *s;
	int (*g)();
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	{ extern int ex1; int i; register char *s; static long l; long j; i = (unsigned)l; s = gs; j = l; l++; }
	q[((y->f2 * gss.f2) << 9)] = ((unsigned)su * 0x10000L);
L2:
L1:
	if (guu.ui < -16) {
		z = gb;
		gm[k][k+2] <<= --i;
	}
	for (k = 0; k <= u; k++) {
		la[k-1] = k * n;
	}
	la[2] = (unsigned)da[0x10000L];
out:
	return (y);
}

struct s *t1(c, g, p, s, y, n, l, u, i, d)
char c; int (*g)(); int *p; register char *s; register struct s *y; int n; long l; register unsigned u; int i; register double d; 
{
	float f;
	struct b6 z;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	if ((((8 >> n) == gu) || ((sta[n].ti / d) >= 0)) || (p))
		gc--;
	else if (!(100000L))
		m = (la[1] ^= ((gsp->nx->a, m) + (-128 << n)));
	else
		gla[(fu(1.5, p, p[1]) * (y - gsa))] = q[(j - sl)];
	for (j = 0; j < u; j++) {
		gda[j*n] += gl + m;
		if (gm[k][j<<1] == 5) goto out;
		if (gs[j+1] < a[(unsigned)j]) break;
		p[(unsigned)j] += (255 / 1000);
	}
out:
	return (y);
}

