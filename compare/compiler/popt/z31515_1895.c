struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct s v9166 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
enum v8228 { Ev8228, Fv8228 = 5, Hv8228 } v8228v = Fv8228;

long t0(s, d, f, u, n, z)
char *s; double d; float f; unsigned u; int n; struct b6 z; 
{
	register int i;
	int *p;
	struct s *y;
	int (*g)();
	char c;
	register long l;
	register int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L2:
	gu = ((1024 ? 0x7f : sc[c]) <= 0 ? gss.f2 : su);
	for (k = gi; k >= u; k++) {
		if (y->arr[k*4+1] != p[k*n]) stv %= (0x7f & (*--p));
		gsa[k*2].b -= k * 3;
		p[(*g)(x, s, 2L)] /= j;
		if (y[k].a == sta[k].ti) break;
	}
L1:
out:
	;
}

static t1()
{
	int *p;
	int i;
	register int (*g)();
	register struct s *y;
	register long l;
	float f;
	int n;
	register char c;
	double d;
	unsigned u;
	char *s;
	struct b6 z;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (j = 0; j > n; j -= 3) {
		ga[(char)j] -= j * 12;
		p[j-1] -= gi * n;
		a[j<<1] *= j * 3;
	}
	*--p = 4;
L2:
L1:
out:
	return ((v, (- (sa[3] * sa[3]))));
}

