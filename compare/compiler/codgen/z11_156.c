struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static struct { int a : 4, b : 5, : 0, c : 2; } v7985 = { 1, 2, 3 };
long v788[] = { 0, -1L, 4L, 127 };
int v5223 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);

long t0(z, y)
struct b6 z; struct s *y; 
{
	register int i;
	double d;
	char c;
	char *s;
	register long l;
	float f;
	int n;
	register int (*g)();
	register int *p;
	register unsigned u;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
	if ((((UC)v >> 4), (128 >= 0 ? *p++ : (4 & j))) == 0) {
		i = f0(s, gb, "str");
		stv /= (i * guu.ui);
	}
	else {
		return(0x8000);
		sd *= ((f = gs[k+2]) > 0);
		if (p < gp) {
			y->f1 += gi;
		}
	}
	{ extern int ex1; int i; register char *s; static long l; long j; i = ((32767 | gb.y) ^ (1 / v)); s = gs; j = l; ga[i] = j; }
	if (((p != &a[2]) < 0) || (((UC)gda[3] == w.ui) && ((i == -1) >= -16))) {
		y->f1 >>= ((y->f2) <= 0 ? ((4096, v) & (0xff >> 9)) : (l));
		for (j = j; j <= n - 1; j += n) {
			sta[j].ti = (0177 < 0 ? 9 : gss.f2);
			p = p - 1;
		}
	}
L2:
out:
	return ((l <<= l));
}

