struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v4947 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
char v5127[] = "abc\n\033\\18";
static int v8232[3][2] = { { 1, 2 }, { 3 }, 4 };

t0(i, l, c, n, s, z, d, u, p, g, f)
register int i; long l; register char c; int n; char *s; struct b6 z; register double d; register unsigned u; int *p; int (*g)(); float f; 
{
	register struct s *y;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
L2:
	x.arr[j] <<= p[1];
out:
	return (f0("str", gs, 2L, (65535L << 7)));
}

struct b6 t1(f, s, d, y, u, i, g, n, p, l, c)
float f; char *s; register double d; struct s *y; unsigned u; int i; register int (*g)(); int n; int *p; register long l; char c; 
{
	struct b6 z;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L1:
	*--p = (h & (u >> 4));
L2:
	return;
	p ++;
	if ((0xff | ((w.uc[n] * x.f2) - (w.ui %= 0x7fff))) != -16) {
		return;
		v %= 15;
		sc[0xffff0000L] = ((y->arr[c] - 9) | (i < 0));
	}
	else {
		p -= 2;
		if (y->arr[x.f1] < 0) {
			gd = (((sd + gf) + x.dd) - (x.dd + (si + 3.14159)));
		}
	}
out:
	;
}

