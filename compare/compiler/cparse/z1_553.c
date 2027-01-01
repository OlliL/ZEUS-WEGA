struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

long t0(l, y, s, g, u)
long l; register struct s *y; char *s; int (*g)(); register unsigned u; 
{
	register double d;
	int n;
	int *p;
	int i;
	register char c;
	float f;
	struct b6 z;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L2:
L1:
	switch (((sta[c].ti) & 2)) {
	case 9:
		for (i = j; i != u; i--) {
			sa[n-i] -= 0;
			if (gm[i<<1][j] > 0) break;
			gsa[n-i].a = gl + m;
		}
		break;
	case 1:
		for (i = 0; i != n; i++) {
			a[i<<1] += 0;
			gi += sta[(char)i].ti;
		}
		break;
	case 4:
	case 10:
		y->f2 >>= (4 ^ (64 >> (j & 7)));
		break;
	default:
		y->a >>= guu.ui;
		y->a *= (x.a == 0);
	}
	for (i = 1; i < x.a; i++) {
		for (p = ga; p < &ga[10]; p++) {
			la[(unsigned)j] *= j * 3;
			if (gm[j*2][j] != a[j*4+1]) break;
			gsa[-j].b -= gi * n;
		}
		gm[i][j] -= 0;
		gs[i*2] -= gl + m;
		if (sa[i*2] < 5) goto out;
	}
out:
	;
}

t1(c, i, l, z, f, p, n, s, y, g, d)
char c; register int i; long l; struct b6 z; float f; register int *p; int n; char *s; struct s *y; int (*g)(); register double d; 
{
	register unsigned u;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	while ((((-256 + 17) - *p++) <= 0) && ((guu.ui == 0) || ((sl - 1e-3)))) {
		(*g)();
		gsa[(-2 * 0x7fff)] = gss;
		continue;
	}
L1:
L2:
	a[1] -= i;
	for (p = a; p < &ga[n]; p++) {
		gs[3*i] -= (gb.y ^ u);
		a[i*4+1] *= 0;
		y->a >>=>a >>= (((int)y->dd * 100) * ((w.ui & 4) * y->arr[k+2]));
	}
out:
	return (a[k+2]);
}

