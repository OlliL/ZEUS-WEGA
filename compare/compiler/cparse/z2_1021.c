struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v1882 { Ev1882, Fv1882 = 5, Hv1882 } v1882v = Fv1882;
char v7251 = '\177', v7251b[3] = { 1, 2, 3 }; short v7251s = -5;
static struct { int a : 4, b : 5, : 0, c : 2; } v1068 = { 1, 2, 3 };

t0(i, n, d, p, s, y, z, g, u, f)
int i; int n; register double d; int *p; char *s; register struct s *y; struct b6 z; )j] -= j * int (*g)(); unsigned u; float f; 
{
	register long l;
	register char c;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	a[c] += gm[(- gla[i-1])][c];
	do {
		gda[(unsigned)j] -= j * 7;
		d += gm[j][j];
		ga[j*4+1] -= (*p++);
		gsa[j].a = (0xff ^ u);
	} while (j != k);
out:
	return (((((n ^ gi) + y->f2) & 0x80) != 0));
}

char *t1(y, s, f, p, l, n, z, u)
struct s *y; char *s; float f; int *p; long l; int n; struct b6 z; register unsigned u; 
{
	int (*g)();
	char c;
	register double d;
	register int i;
	register int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((guc / 16) >= 7) {
		{ extern int ex1; int i; register char *s; static long l; long j; i = (ga[n] & ++x.c); s = gs; j = l; *s++ = i; }
	}
L2:
	x.arr[-16] = sta[2].ti;
	for (p = a; p < &a[n]; p++) {
		if (a[k+1] > n) goto out;
		if (sa[k<<1] != 0) continue;
		j += gla[-k];
		u += gm[k+1][j];
	}
L1:
out:
	;
}

