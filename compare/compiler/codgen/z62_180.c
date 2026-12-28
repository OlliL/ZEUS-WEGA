struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

t0(u, f, n, c, y, p, l, z, i, s)
register unsigned u; float f; int n; char c; struct s *y; int *p; long l; struct b6 z; register int i; char *s; 
{
	register int (*g)();
	double d;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	do {
		for (j = n; j >= 10; j += 2) {
			if (gm[(unsigned)j][2] == 0) gb = z;
			if (gm[k][j*5+i] != n) goto out;
		}
		p[j+1] -= l * 3;
	} while (j != i);
	gc -= 17;
	return;
L2:
L1:
out:
	return ((gm[2][1] | guu.ui));
}

static t1(i, p, z, u)
int i; int *p; struct b6 z; unsigned u; 
{
	register long l;
	register char *s;
	struct s *y;
	int n;
	char c;
	register int (*g)();
	double d;
	float f;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	while (sizeof(struct s) != gc) {
		n -= (*gpf)(s, 2L, 1.5);
		for (i = 1; i <= u; i += 2) {
			if (gsa[i*4+1].b == 5) f *= (~ (0177 * (k & x.f1)));
			gsa[i+n].a += gl + m;
		}
	}
L2:
	h |= c;
	*--p += gm[sl][*p];
L1:
out:
	return (*--p);
}

