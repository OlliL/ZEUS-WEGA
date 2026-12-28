struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v3908[3][2] = { { 1, 2 }, { 3 }, 4 };
unsigned v4291 = 9, *v4291p = &v4291;

char *t0(y, c)
register struct s *y; char c; 
{
	register int i;
	register int *p;
	register double d;
	float f;
	register long l;
	int (*g)();
	char *s;
	register int n;
	struct b6 z;
	unsigned u;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (p = ga; p < &a[10]; p++) {
		gm[k][i] -= gsa[i-1].a + n;
		sa[i*n] *= gl + m;
		si += gda[-i];
		gda[i+j] = l * 3;
	}
L2:
	*--p = (('a' - w.uc[j]) - (gsa[k+2].b ? (w.ui - a[j]) : (UC)u));
	do {
		p += n;
		gda[k<<1] = (q[i] - x.dd);
		if (y->arr[k*n] == n) goto out;
		w.ui = gsp->nx->a;
	} while (*s++);
L1:
out:
	return (s);
}

