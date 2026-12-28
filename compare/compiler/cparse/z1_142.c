struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static struct { int a : 4, b : 5, : 0, c : 2; } v1457 = { 1, 2, 3 };
char *v1894[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
static int v8404[3][2] = { { 1, 2 }, { 3 }, 4 };
static int v6069[3][2] = { { 1, 2 }, { 3 }, 4 };

t0(p, l, y)
int *p; register long l; register struct s *y; 
{
	struct b6 z;
	register int n;
	register char *s;
	register unsigned u;
	float f;
	char c;
	int i;
	register double d;
	int (*g)();
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
L2:
	while (!(((p >= gp) || (p >= gp)) && (9 >= (guc >= 0)))) {
		switch (u) {
		case 39:
			while (!(u--)) {
				if (y == gsp) {
					x = fs(-17);
					sl -= 10L;
					u >>= (y->f2);
				}
				if (sta[v].tc-- >= 0)
					da[k+2] = ((4 == gc) && (1.0 == 1.5) ? x.dd : e);
				else if (((gda[i-1] = (0xffff | *p)), ((gi / 16) * (- *s++))) <= 0x8000)
					p = ga;
				else
					y->b /= gsa[j].b;
			}
		case 35:
			q[((*--p ^ j) >> (-1))] = (x.b - (2L ? (7 >= y->f1 ? -1L : gsa[k+2].b) : sl));
		case 11:
			break;
		case 17:
		}
		if ((((0xff - v), j) == x.arr[1]) || ('\0' <= 0))
			l--;
		else if ((((!i) && (0177)) && ((100, gsp->nx->a) <= (~ *p))) && (((int)y->b == fl(p, 3)) || (p < gp)))
			p --;
		else
			guu.ui <<= -17;
	}
	p ++;
	guc %= sta[n--].tc;
out:
	return (gi);
}

double t1(g, z, l, u, f, i, s, d, p, n, c, y)
int (*g)(); struct b6 z; long l; unsigned u; float f; int i; register char *s; register double d; int *p; register int n; char c; struct s *y; 
{
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	*p = sta[(unsigned)v].ti;
L1:
L2:
	fl();
	y->dd = fd(&x, 0xff00, *q++);
out:
	return (fd(p, gs, "str", gb));
}

