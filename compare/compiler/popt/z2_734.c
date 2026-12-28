struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v4963[3][2] = { { 1, 2 }, { 3 }, 4 };
enum v4199 { Ev4199, Fv4199 = 5, Hv4199 } v4199v = Fv4199;

float t0(n, f, d, p, y, c, u, s)
register int n; float f; double d; int *p; struct s *y; char c; unsigned u; char *s; 
{
	register int i;
	struct b6 z;
	int (*g)();
	long l;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	fl((0xff00 & 0x80), p, gs, s);
L1:
L2:
	for (i = gi; i <= 100; i++) {
		k = gi;
		while (k++ < 100) {
			ca[k+j] *= k * 3;
			sa[k*5+j] = gi * n;
		}
		sa[n-i] -= y[i+j].a + n;
		k = 1;
		while (k++ < gi) {
			if (gm[k+i][j] < 0) break;
			ca[k*4+1] += k;
		}
	}
out:
	return ((double)guc);
}

