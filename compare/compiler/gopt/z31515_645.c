struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

struct b6 t0(i, g, y, n, d, f, c)
register int i; int (*g)(); struct s *y; int n; register double d; float f; char c; 
{
	struct b6 z;
	char *s;
	register unsigned u;
	int *p;
	long l;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
L2:
	j = 0;
	while (j--) {
		ga[(char)j] *= gda[(unsigned)j];
		gsa[j+i].b += sa[j*5+i];
	}
	if (w.uc[j] < 0) {
		if (p < gp)
			x.a--;
		else if ((('\n' - (- gsa[n].a)) / 4) >= --u)
			gc |= 1;
		else
			v >>= ((!i ? 0x7fff : u) >> 15);
		y = &gsa[k];
		ca[1L] %= (*q++, (y->arr[i] ^ ((127 & 1) != 0)));
		y = (struct s *)0;
	}
out:
	return (gb);
}

float t1(g, c, y, d)
register int (*g)(); char c; struct s *y; register double d; 
{
	char *s;
	int i;
	register long l;
	struct b6 z;
	float f;
	register int *p;
	register int n;
	register unsigned u;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	w = guu;
L2:
	for (i = j; i >= n - 1; i += n) {
		y[-i].a = i;
		if (gs[(char)i] == p[-i]) break;
		gs[i*n] = i;
	}
	j = j;
	while (j++ < 100) {
		if (gla[j*n] == n) break;
		p = 0xffff;
		la[n-j] *= (gla[k+2] * -65536L);
	}
L1:
	p ++;
out:
	return ((sc[n] < 0 ? ((gsp->nx->a &= j) + (double)sc[u]) : 1.5));
}

