struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v4455 = '\177', v4455b[3] = { 1, 2, 3 }; short v4455s = -5;
int (*v4192[])() = { f0, 0 };

char *t0(z, n)
struct b6 z; register int n; 
{
	register unsigned u;
	int *p;
	register char *s;
	double d;
	register struct s *y;
	float f;
	register char c;
	int (*g)();
	register long l;
	int i;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	{ extern int ex1; int i; register char *s; static long l; long j; i = (m < 0xffffL); s = gs; j = l; *s++ = i; }
	if (((gsp->nx->a <= -128) && (128 == 64)) || ((ga[k+2] >= 0 ? (*q <= 0 ? 3 : x.f2) : ((y->f1 & 0x80) != 0)) >= 1000)) return;
L1:
	for (i = 100; i >= 10; i--) {
		sta[i+1].ti -= i;
	}
L2:
	k = 1;
	while (k++ < n) {
		j += y->arr[k*5+i];
		gsa[(unsigned)k].b = y->arr[k];
	}
	i = f0(x.c);
out:
	return (s);
}

