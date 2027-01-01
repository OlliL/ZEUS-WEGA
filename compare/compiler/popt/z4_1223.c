struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char *v9140[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

t0(u, l, f, s, n, i, c, p, z, y, g)
unsigned u; register long l; float f; register char *s; int n; int i; char c; register int *p; struct b6 z; register struct s *y; register int (*g)(); 
{
	double d;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L1:
L2:
	for (j = gi; j != n - 1; j++) {
		p[j*2] = l * 3;
		gm[j*2][j] *= j;
		gm[j<<1][j] = sa[j*4+1] + n;
		a[n-j] += j * n;
	}
	for (k = j; k < 10; k += n) {
		if (p[k*n] > 5) p += sa[3];
		if (la[-k] > n) p --;
		sa[k-1] -= gi * n;
		gsa[(char)k].a = sa[k+1] + n;
	}
out:
	return ((gc * (*s++ | si)));
}

int t1(c, g)
char c; int (*g)(); 
{
	unsigned u;
	register long l;
	register double d;
	struct b6 z;
	struct s *y;
	float f;
	register int n;
	register int i;
	char *s;
	register int *p;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	if ((w.ul != 0) || (!(fd(gb, x, 1.5, p) >= 0))) goto L1;
	if ((((*s <<= n) >> i) ^ (10)) >= (sta[j-1].tc = 1000)) {
		y->c -= ((gc < 0 ? (65535L == 0) : su) * w.ui);
		return((y->nx == y));
		for (j = 100; j >= n; j++) {
			y->arr[-j] -= gi * n;
			*gp -= stv;
			gda[(char)j] *= l * 3;
			for (i = -5; i > gi; i -= 3) {
				if (gda[-i] > 5) break;
				sta[(unsigned)i].ti = l * 3;
				i = 0;
				while (*p++ != i) {
					si += gm[k][(char)i];
					g = f0;
					sta[3*i].ti = gi * n;
				}
				i = 100;
				while (*p++ != i) {
					j += ca[i*2];
					sta[3*i].ti += gi * n;
					sa[i*2] = (int)w.uc[k];
					y->arr[k] /= (guu.ui >> 9);
				}
			}
		}
	}
	else {
		for (k = n; k > gi; k += n) {
			sa[k*4+1] *= gsa[k+n].b + n;
			i = 0;
			while (i < n - 1) {
				m += gla[(unsigned)i];
				gsa[i+j].b -= gl + m;
			}
			*s = (f0(p, p) / 0177);
			guu.ui ^= (((~ 1024) - (gu * 2)) * 0xff);
		}
	}
L1:
	for (i = 0; i != 10; i += n) {
		ga[j] >>= (((f < 0.0) & 0xf0) == 0);
		j--;
	}
	p[i] = (w.ul ? x.c : (-17 | su));
out:
	return (((x.f2) && (p < gp)));
}

