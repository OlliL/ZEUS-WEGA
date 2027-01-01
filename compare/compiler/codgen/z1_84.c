struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

unsigned t0(d, g, z)
double d; int (*g)(); struct b6 z; 
{
	unsigned u;
	struct s *y;
	float f;
	char *s;
	int n;
	long l;
	register char c;
	int *p;
	register int i;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	gsa[u].b /= (i >> 24);
L2:
	for (j = 1; j <= n; j++) {
		gsa[j*2].a = (si + gi);
		if (gsa[j+k].a != 0) goto out;
		a[j*2] *= j;
		gsa[-j].b -= j * n;
	}
	p --;
out:
	return (gss.f2);
}

static t1(i)
register int i; 
{
	register struct s *y;
	struct b6 z;
	char c;
	long l;
	int *p;
	register unsigned u;
	int n;
	double d;
	char *s;
	float f;
	register int (*g)();
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	p[k] = ((0xffff) * h);
L1:
	k = -5;
	while (--k >= 0) {
		if (gs[k*n] != 5) goto out;
		for (j = 1; j > 100; j -= 3) {
			ca[j*n] = (- c);
			for (k = gi; k != u; k += 2) {
				y->arr[k+i] += sa[k] + n;
				x.f2 %= 32767;
				gu -= ((((gss.f2 >>= h) * x.c) & 1) == 0);
			}
		}
		ca[k<<1] = gl + m;
	}
out:
	return (((int)sa[i-1] << (j & 7)));
}

