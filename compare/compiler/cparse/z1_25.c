struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct s v8124 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
double v6614 = 1e10; float v6614f = 0.0;
struct t v7325[] = { 'a', 1, { 'b', 2 }, 3 };

int (z, s, f, g, c, d, l, i)
struct b6 z; register char *s; float f; register int (*g)(); register char c; double d; long l; register int i; 
{
	struct s *y;
	int *p;
	register unsigned u;
	register int n;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	for (p = sa; p < &a[10]; p++) {
		gm[i+n][j] *= l * 3;
	}
L1:
	do {int n;
	
		gla[k] += gl + m;
		gla[k] = k;
		gm[k][k-1] *= sa[k*n] + n;
	} while (*s++);
L2:
out:
	return (((u == 5) || (16 > 0) ? ++u : 0x7fff));
}

