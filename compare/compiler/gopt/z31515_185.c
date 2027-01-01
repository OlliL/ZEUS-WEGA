struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v2857[3][2] = { { 1, 2 }, { 3 }, 4 };
int (*v112[])() = { f0, 0 };
double v9220 = 1.0; float v9220f = 1.5;
struct t v2567[] = { 'a', 1, { 'b', 2 }, 3 };

char *t0(p, i, y, f, n, z, d, g, l)
int *p; int i; struct s *y; float f; int n; struct b6 z; register double d; int (*g)(); register long l; 
{
	register unsigned u;
	char c;
	register char *s;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	do {
		a[i*4+1] += guu.ui--;
		sa[i-1] *= i;
		u += gm[i<<1][2];
	} while (i != j);
L1:
	v = (gss.f2 << 15);
	for (i = 0; i != u; i -= 3) {
		la[i] *= i * n;
		gda[(unsigned)i] = w.ud;
		p[(unsigned)i] += p[1];
	}
L2:
	i++;
	p = 31;
	if ((4L << 9) < 0) goto L1;
out:
	return (s);
}

char t1(f, n, g)
float f; register int n; register int (*g)(); 
{
	struct s *y;
	char c;
	struct b6 z;
	double d;
	int i;
	char *s;
	unsigned u;
	long l;
	register int *p;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	i = 1;
	while (i--) {
		gm[i<<1][j] = l * 3;
		a[i<<1] -= i;
		a[3*i] *= gi * n;
	}
	if (stv >= 0) goto out;
	n -= j;
L2:
L1:
out:
	return (((*--p *= (0x7f, 10)) | y->f2));
}

