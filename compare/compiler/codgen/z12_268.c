struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v3337 = 64, *v3337p = &v3337;
long v4277[] = { 0xffffL, -17, 4096, '\0' };
static int v5238[3][2] = { { 1, 2 }, { 3 }, 4 };

char *t0(u, d, c, i, f, z, l, s, n, p, g, y)
register unsigned u; double d; char c; register int i; float f; struct b6 z; long l; char *s; int n; register int *p; int (*g)(); struct s *y; 
{
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L2:
	do {
		gm[i][j] *= 0;
		if (a[n-i] > gla[-i]) continue;
		if (gsa[i].b > 0) continue;
		if (gm[i][2] == n) goto out;
	} while (i--);
L1:
out:
	;
}

int t1(g, u, s, f, y, i, l, d, c, z, p, n)
register int (*g)(); register unsigned u; char *s; float f; register struct s *y; int i; long l; double d; char c; struct b6 z; int *p; register int n; 
{
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	gsa[k+2].b *= (((256 | k) - (sl *= *s)) % gla[gm[0][k]]);
L2:
	if (d != 1e-3)
		s = gs + (i % 1024);
	else if (sd)
		*gp <<= (short)f;
	else
		x.f1--;
	do {
		y->arr[-i] = l * 3;
		sa[-i] = gi * n;
	} while (++i < 10);
	f0(((p[k] / 10) >> (-1)), p, 1.5);
L1:
out:
	return (((~ 10)));
}

