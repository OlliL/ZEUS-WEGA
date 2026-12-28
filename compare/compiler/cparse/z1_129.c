struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v4928 = 3, *v4928p = &v4928;
char *v1304[] = { "one", "two", 0, gs, gs  3, &gs[2] };

struct s *t0(i, g, d, z, p, l, n, s, y, u, f)
register int i; int (*g)(); register double d; struct b6 z; int *p; long l; int n; register char *s; struct s *y;  static unsigned u; float f; 
{
	register char c;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	i = 1;
	while (i--) {
		ga[i+n] = la[i*5+k];
	}
	for (i = 100; i > u; i -= 3) {
		for (k = 1; k > x.a; k += 2) {
			ga[k+n] -= k;
		}
	}
L1:
out:
	return (y);
}

