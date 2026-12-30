struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char *v3492[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

char t0(f, c, i, p, d, u, y, n, z, l, g, s)
float f; register char c; int i; register int *p; double d; unsigned u; register struct s *y; int n; struct b6 z; register long l; int (*g)(); register char *s; 
{
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	{ extern int ex1; int i; register char *s; static long l; long j; i = x.f1; s = gs; j = l; l++; }
L1:
	x.f1--;
	da[0] = l;
	for (k = gi; k < n; k += n) {
		la[k*5+i] = l * 3;
		l *= (!(p < gp));
		gda[(unsigned)k] = (-da[i]);
		k = *p++;
	}
L2:
out:
	;
}

