struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v5323 = 31, *v5323p = &v5323;
int (*v5772[])() = { f0, 0 };
char *v2328[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

struct b6 t0(f, n, p, c, y)
float f; register int n; int *p; char c; struct s *y; 
{
	register double d;
	char *s;
	struct b6 z;
	long l;
	int i;
	unsigned u;
	register int (*g)();
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	switch ((fl(2L) & (w.ul + (c > 0)))) {
	case 'x':
		while ((gu ^ gi) > 16) {
			y->c = (*--p & (*gp & 0x8000));
			if ((*q++ += 0L) != 0) {
				*p = stv;
			}
			for (p = sa; p < &ga[n]; p++) {
				j = (((k + u) >> 8) ^ sa[i-1]--);
				v /= 8;
				y[k].a *= gi * n;
				u += gs[k*4+1];
			}
		}
	default:
		y = (struct s *)0;
	}
out:
	return (gb);
}

float t1(f, d, i, y, z)
float f; double d; int i; struct s *y; struct b6 z; 
{
	register int *p;
	unsigned u;
	long l;
	char *s;
	int n;
	char c;
	register int (*g)();
	register int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	{ extern int ex1; int i; register char *s; static long l; long j; i = ((unsigned)f % 1000); s = gs; j = l; l++; }
L2:
	while (!(((4 + su) ^ (f == 0 ? 4096 : y->arr[n])) > (gc / 8))) {
		y->dd = -2.0;
		f0(*gp);
	}
	gda[(*s > 0x7f ? a[k+2] : 17)] = ((0x7fffffffL * m) >> 15);
out:
	return ((fl(4L, &x, 2L) - ((double)m * .5)));
}

