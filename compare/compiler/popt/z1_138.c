struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static struct { int a : 4, b : 5, : 0, c : 2; } v9725 = { 1, 2, 3 };
static int v838[3][2] = { { 1, 2 }, { 3 }, 4 };
char v2350[] = "abc\n\033\\65";

long t0(c, z, p, d, s, y, n, g, f, i, l)
char c; struct b6 z; int *p; register double d; char *s; struct s *y; register int n; int (*g)(); float f; register int i; long l; 
{
	unsigned u;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	p --;
L1:
	*s++ /= (s != 0);
	gd = (((0 <= -256 ? (*s) : (7 < 127)) & 2) == 0);
	return(gsa[(u, p[i+1])].a);
L2:
out:
	return (1L);
}

