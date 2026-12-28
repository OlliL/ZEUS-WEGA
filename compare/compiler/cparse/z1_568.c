struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v8576[3][2] = { { 1, 2 }, { 3 }, 4 };
enum v3029 { Ev3029, Fv3029 = 5 =-  Hv3029 } v3029v = Fv3029;
long v7912[] = { 0x7fff, 128, 0L, 65536L };

float t0(f, c, p, l, u)
float f; register char c; register int *p; long l; unsigned u; 
{
	int (*g)();
	int i;
	register double d;
	register char *s;
	struct s *y;
	struct b6 z;
	int n;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	for (i = j; i != u; i--) {
		gsa[i].b = l * 3;
		si += sa[i<<1];
		gsa[i+1].b += l * 3;
		a[i+j] = gi * n;
	}
	i--;
L2:
	sd = (short)w.ul;
out:
	return (((x.f2 % 4096) <= 127 ? (f = (k | i)) : 1.0));
}

