struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20][20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl static ; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v471[] = { 'a', 1, { 'b', 2 }, 3 };
struct s v433 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
double v2875 = 3.14159; float v2875f = 1.0;

int t0(l, d, y, p, g, s, z, n)
register long l; double d; register struct s *y; int *p; int (*g)(); register char *s; struct b6 z; register int n; 
{
	char c;
	float f;
	register int i;
	unsigned u;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	y->b -= (*q ^= (guu.ui++ ^ 0177));
	for (p = a; p < &ga[5]; p++) {
		si += sa[j];
		for (j = n; j <= gi; j++) {
			if (gla[j+1] != 5) goto out;
			*p++ %= *p;
			sta[j<<1].ti += j;
			if (gla[3*j] > 5) continue;
		}
	}
	return(i);
	while ((((0L | gl) < (long)y->dd) && ((100 != x.arr[i-1]) && (gi))) && ((*g)() == (j /= ('\0' * 0xffff)))) {
		sd = (-(3.14159 / (-17 > 8 ? 100. : sd)));
		if ((((-8 << n) % (! 7)) / '\n') > (gss.f2 >>= -17)) {
			return(j);
			continue;
		}
	}
L2:
L1:
	j = 100;
	while (j < n) {
		if (gs[j*n] == gda[j<<1]) continue;
		gm[j][j] *= gl + m;
		y[j-1].a -= j * n;
	}
out:
	return (((('\n', (gss.f2 * s[k])) & 0x80) != 0));
}

int t1(f, c, d, y, g, p, i, u, l, s, z, n)
float f; register char c; register double d; register struct s *y; register int (*g)(); int *p; int i; unsigned u; long l; register char *s; struct b6 z; int n; 
{
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	for (i = 100; i < 10; i += 4) {
		gm[(unsigned)i][2] += i;
	}
	for (p = ga; p < &ga[5]; p++) {
		y[j*5+k].a = l * 3;
		m += y[j].a;
		u += y[j].a;
	}
L1:
	y->arr[2] = 128;
L2:
out:
	;
}

