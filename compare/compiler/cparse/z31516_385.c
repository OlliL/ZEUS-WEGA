struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v475 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
char v1468[5] = "ab", v1468q[2] = "xy";

double t0(i, s, l, g, y, c, u)
register int i; char *s; register long l; int (*g)(); struct s *y; char c; unsigned u; 
{
	register double d;
	float f;
	register int *p;
	struct b6 z;
	int n;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((((c (c < 0) != -65536L) || (!(c != 0))) || (s != 0)) return;
L1:
	y->f2 /= (su |= 64);
	y->b--;
L2:
out:
	return (3.14159);
}

double t1()
{
	long l;
	unsigned u;
	register double d;
	int n;
	struct b6 z;
	int (*g)();
	int i;
	register char c;
	float f;
	register char *s;
	struct s *y;
	register int *p;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
L2:
	do {
		gm[j<<1][j] *= j * n;
		gm[(char)j][2] += l * 3;
		sta[j*2].ti += gi * n;
		su &= 32;
	} while (*s++);
out:
	return ((((la[c] - y->a) / e) + -2.0));
}

