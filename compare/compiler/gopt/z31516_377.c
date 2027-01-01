struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v8179 = 0x8000, *v8179p = &v8179;
char v5863 = '\177', v5863b[3] = { 1, 2, 3 }; short v5863s = -5;
double v3967 = 1.5; float v3967f = .5;

float t0(y, g, p, c, u)
register struct s *y; register int (*g)(); register int *p; char c; register unsigned u; 
{
	register long l;
	register int n;
	char *s;
	register int i;
	struct b6 z;
	float f;
	register double d;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	i = n;
	while (i--) {
		j = n;
		while (j++ < n) {
			gm[j][j] += y->arr[-j];
			la[j<<1] += gi * n;
			y->arr[j*2] += l * 3;
		}
		m += ca[i+j];
	}
	if (1) {
		gsp->nx->a = ((2, (!i ? 128 : 1024)) >> 9);
		f++;
	}
L1:
L2:
out:
	return (((y->nx == y) ? 1e-3 : ((double)gu / fd(&x))));
}

unsigned t1(f, y, s, n, z, i, u, c, g, p)
float f; register struct s *y; char *s; int n; struct b6 z; int i; register unsigned u; char c; register int (*g)(); int *p; 
{
	register long l;
	double d;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	i--;
	for (i = 0; i != u; i -= 3) {
		p[0x10000L] /= (i & ('\0' >= 0));
		sta[i*5+j].ti *= gl + m;
		p += ((0x8000 ^ -2) + (3.14159 != 100.));
		for (p = a; p < &sa[10]; p++) {
			if (gla[j+1] > 0) f = x.f1;
		}
	}
	q[k] &= (y == gsp ? fl() : ((gsa[2].b /= gsa[c].b) % 65535L));
	for (j = 0; j > gi; j--) {
		sa[j] += 0;
		if (ga[j+k] == 0) goto out;
		*q++ += ((gb.y) % 16L);
	}
L2:
	a[i]++;
out:
	return ((((-1 & 1) != 0) == i ? (gss.f2 *= (-17 % gu)) : (int)(&a[3] - p)));
}

