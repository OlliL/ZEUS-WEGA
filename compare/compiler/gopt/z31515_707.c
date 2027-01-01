struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

t0(i, g, n, l, c, y, p, u, f)
register int i; int (*g)(); register int n; register long l; register char c; struct s *y; int *p; register unsigned u; float f; 
{
	register char *s;
	struct b6 z;
	register double d;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	for (j = 100; j != n; j--) {
		do {
			m += la[n-j];
			y->arr[j*5+i] = j * n;
			p[j*5+i] = 0;
			gm[k][j*4+1] = ca[j<<1] + n;
		} while (--n);
	}
L2:
	while (p[k+2] == -17) {
		if (l < 10L) {
			a[i]++;
		}
	}
out:
	;
}

