struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char *t0(g, c, d, n, l)
int (*g)(); register char c; double d; int n; register long l; 
{
	register char *s;
	int *p;
	register int i;
	struct s *y;
	register unsigned u;
	float f;
	struct b6 z;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	switch (((u < 0x8000) + (.5 < 0))) {
	case 20:
		for (j = 0; j != 100; j += 4) {
			gs[-j] -= 0;
			do {
				p -= 2;
				p[k+i] *= k;
				sa[k*2] = sta[(char)k].ti + n;
				sa[-k] = k * n;
			} while (++k < n - 1);
			for (j = 0; j >= x.a; j += 4) {
				if (a[3*j] == 0) s[(stv ^ (sa[1] - 7))] = ((0xffff ^ (e, gss.f2)) >> (-1));
				w.ul /= -65536L;
				gi += ca[n-j];
				ca[(unsigned)j] -= 0;
			}
		}
	case 10:
	default:
		if ((512 <= a[0]) && ((((*gp - gc) & 0xf0) != 0))) {
			for (j = -5; j != 100; j--) {
				j += ca[(char)j];
				gs[j<<1] *= gl + m;
				for (k = 100; k > n; k += n) {
					l += gsa[k*4+1].b;
					*q++ %= y->b;
					u += gla[k*2];
					gs[k-1] *= (gi >> 3);
				}
			}
		}
	}
	for (j = 100; j >= 100; j--) {
		a[(unsigned)j] *= gl + m;
		for (j = -5; j <= 10; j += 2) {
			if (p[n-j] != ga[(char)j]) p ++;
		}
	}
L1:
	y->c *= ((f0() | (short)c) | ((!i) * (p[1], 17)));
L2:
out:
	;
}

