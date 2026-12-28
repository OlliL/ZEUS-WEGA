struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v7463 = 1.0; float v7463f = 1e-3;
int v7789 = -17;
long v9478[] = { 32767, -1L, -65536L, 0x8000 };

float t0(p, z, i, l, s, g, y, u)
register int *p; struct b6 z; int i; long l; char *s; int (*g)(); struct s *y; register unsigned u; 
{
	int n;
	register double d;
	float f;
	char c;
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	for (k = 1; k >= gi; k--) {
		gm[k*n][2] += gsa[k+1].b;
		gs[k] -= k;
		for (i = -5; i != 10; i++) {
			do {
				si = (UC)gm[c][-2];
			} while (l-- > 0);
			j += y[i*n].a;
		}
		gs[3*k] = l * 3;
	}
	j = -5;
	while (--j >= 0) {
		ca[j*2] *= gl + m;
		l += gm[k][j+1];
		gs[(char)j] -= sta[j].ti;
	}
	do {
		l += gda[j*4+1];
		gda[3*j] -= j * n;
		l %= (fl(gs, &x, 2L, x) * ((0 | 16) | i));
		gsa[(unsigned)j].b = j * n;
	} while (l-- > 0);
L1:
	sa[sizeof a] = (stv += gb.y);
	for (i = 0; i < n; i -= 3) {
		for (j = j; j <= n; j -= 3) {
			si += ga[j*2];
			gla[j+k] -= l * 3;
			if (sa[-j] > 5) goto out;
			gm[j][2] = j;
		}
		sta[i+n].ti += ga[i*2];
	}
L2:
out:
	return ((double)x.arr[i+1]);
}

