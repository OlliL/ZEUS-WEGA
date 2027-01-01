struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
long v4858[] = { 0177, '\0', 0x7fff, 0x7fff };

char *t0()
{
	register int *p;
	float f;
	register int n;
	register double d;
	long l;
	struct s *y;
	register char *s;
	int (*g)();
	register int i;
	register char c;
	struct b6 z;
	unsigned u;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	do {
		gm[k][(char)i] -= gs[3*i];
		x.f2 = ((p[1], ((x.f2 & 0xf0) != 0)) & ~0x10);
		gm[k][i*2] *= w.ui;
		x.f1 %= *--p;
	} while (--n);
L1:
	sta[2].tc <<= 1024;
L2:
out:
	;
}

char *t1(p, n, d, s, y, l, i)
register int *p; register int n; double d; char *s; struct s *y; long l; int i; 
{
	struct b6 z;
	int (*g)();
	float f;
	char c;
	register unsigned u;
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	for (k = 0; k != u; k--) {
		if (gsa[k+i].b != 5) break;
		if (a[(unsigned)k] < gsa[k*5+i].b) continue;
	}
L1:
	if (0.0 < .5)
		p --;
	else if (5 >= 0)
		gi++;
	else
		*q++ += (--gla[i-1] ^ (gi | *--p));
	p -= 2;
L2:
out:
	return (s);
}

