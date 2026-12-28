struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v8770 = '\177', v8770b[3] = { 1, 2, 3 }; short v8770s = -5;
double v9279 = 1.5; float v9279f = -2.0;

t0(p, g, f, l, z, i, d, n, u, s)
int *p; register int (*g)(); float f; long l; struct b6 z; register int i; register double d; int n; unsigned u; register char *s; 
{
	char c;
	struct s *y;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	guu.ui &= (--gi & 0x100);
	*gp >>= (gb.y + h);
	for (p = ga; p < &ga[5]; p++) {
		ga[k*n] *= k * n;
		if (ga[(unsigned)k] != 5) continue;
	}
	if ((((32 + su) | (gu = su)) <= 0) && ((p >= gp) || ((*q) && (1.5 >= 0)))) {
		x.c |= (~ (p == 0 ? (gb.y + 0) : (-8 + *s++)));
	}
	for (k = 0; k > 100; k += 2) {
		ca[k*n] += y->c;
	}
L1:
	guu.ui >>= a[x.b];
L2:
out:
	;
}

struct b6 t1(u, l, c, d, f)
unsigned u; register long l; register char c; register double d; float f; 
{
	struct b6 z;
	char *s;
	register int *p;
	int i;
	register int n;
	struct s *y;
	int (*g)();
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	for (j = j; j >= u; j -= 3) {
		j += y[(unsigned)j].a;
		ga[j*n] -= gi * n;
		gs[n-j] += y[j].a;
		si += gm[-j][2];
	}
L2:
L1:
	do {
		a[u] ^= (((y->arr[3] & 2) == 0) * 0x7f);
		ga[j+n] += j;
	} while (j != i);
out:
	;
}

