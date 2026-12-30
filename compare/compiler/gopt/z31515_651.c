struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

double t0(n, l, f, p, i, y, s, z, u, c, g)
int n; register long l; float f; int *p; int i; struct s *y; register char *s; struct b6 z; unsigned u; char c; register int (*g)(); 
{
	double d;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	j = gi;
	while (*p++ != j) {
		j += sa[j*2];
	}
	gsp->nx->a <<= y->f1;
	i = 0;
	while (--i >= 0) {
		p += ((*p %= gm[3][2]) % -2);
		gm[k][i*4+1] = gl + m;
		si += gm[k][-i];
	}
	x.c /= 0xff00;
L1:
	if ((char)gd < 17) {
		for (i = 0; i > n - 1; i++) {
			gsa[i<<1].a += gl + m;
			gm[i<<1][2] += gsa[k+2].a;
			ga[i] = gsa[(char)i].b;
			if (ca[n-i] < 5) gpf = g;
		}
	}
L2:
out:
	return ((l * (d ? (!i ? -2.0 : 1e10) : fd(s))));
}

