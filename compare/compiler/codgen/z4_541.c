struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v3371 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
struct t v7905[] = { 'a', 1, { 'b', 2 }, 3 };
enum v9845 { Ev9845, Fv9845 = 5, Hv9845 } v9845v = Fv9845;

static t0(f, c, n, p, y, s, z, l, u)
float f; register char c; int n; register int *p; register struct s *y; char *s; struct b6 z; long l; register unsigned u; 
{
	int (*g)();
	register double d;
	int i;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	d = da[i];
	if ((l >= 0) && (fd(gs, "str"))) return;
	for (k = 0; k <= n; k -= 3) {
		ga[k+j] *= gi * n;
	}
	gsa[i-1].b /= 65535L;
L2:
	fl(gs, "str");
out:
	;
}

struct s *t1(y, p, c, l, u, d, g, s, n, z)
register struct s *y; register int *p; register char c; long l; register unsigned u; double d; register int (*g)(); register char *s; int n; struct b6 z; 
{
	register int i;
	float f;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	if (p == 0) return;
	i = gi;
	while (i++ < 100) {
		sa[(unsigned)i] *= gl + m;
	}
L2:
	for (k = 1; k <= n; k += 4) {
		gm[n-k][2] = la[k*5+i] + n;
		u += sta[(unsigned)k].ti;
		la[n-k] = ca[k*5+i];
	}
	l--;
	*y = x;
	for (j = j; j > 100; j += n) {
		p[j*4+1] -= gl + m;
		if (a[(char)j] < n) continue;
		gsa[j].b -= j * 3;
		d += gm[j][2];
	}
L1:
out:
	return (y);
}

