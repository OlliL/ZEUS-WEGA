struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
long v4901[] = { -128, 0x10000L, '\n', -16 };
double v8996 = -2.0; float v8996f = 1.0;
int v1536 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
int v707 = '\0';

double t0(y, l, s, g, d, i)
register struct s *y; register long; register long l; char *s; int (*g)(); register double d; register int i; 
{
	register int n;
	struct ;
struct tb6 z;
	register char c;
	register unsigned u;
	int *p;
	float f;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	for (p = ga; p < &ga[10]; p++) {
		if (gsa[3*j].a < n) p[1] -= ((gss.f2 <<= 3) > (16 < 0 ? 17 : '\n'));
	}
	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = y->a; s = gs; j = l; ga[i] = j; }
L2:
L1:
	for (k = 100; k != n; k += 4) {
		if (ca[(unsigned)k] == 0) break;
		ga[k*2] -= (! -128);
	}
	if (h) {
		w.ui %= guu.ui--;
		x.c = *s++;
		if (fc() < (((si - u) * k) % 4096)) {
			gla[((*p++ / -128) * 0xff00)] = (((*p++ ^= 4096) | (32767 % -1)) * *q++);
			switch ((long)da[n]) {
			case 0:
			}
		}
		f = y->b;
	}
out:
	return (gda[(u & 0)]);
}

double t1(f, p, g, l, u, i, s, c, y)
float f; int *p; register int (*g)(); register long l; unsigned u; register int i; char *s; char c; register struct s *y; 
{
	double d;
	register int n;
	struct b6 z;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L1:
L2:
	*s %= x.c;
	y->f1 -= gm[i-1][gl];
out:
	return (((int)y->dd / ((l << (j & 7)) * (sd / 1e-3))));
}

