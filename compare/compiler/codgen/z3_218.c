struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v5330[3][2] = { { 1, 2 }, { 3 }, 4 };

static t0()
{
	register struct s *y;
	register int (*g)();
	register int *p;
	long l;
	register int i;
	struct b6 z;
	register unsigned u;
	register char *s;
	int n;
	float f;
	double d;
	register char c;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	if (w.ul--) {
		if ((- (((u % y->a) & 1) != 0)) <= 0x7f)
			p = &i2;
		else if (!((fb(1).y % (*s <= '\n'))))
			*--p >>= ga[j];
		else
			*gp = (((256L & 0x80) != 0) ? ((sc[2]++ & 0x80) != 0) : ((k, u) << 1));
		s = gs + ('\0' | (x.c, 512));
		guu.ui = (sta[gsp->nx->a].ti ^ u++);
	}
	for (k = 100; k >= n - 1; k += 4) {
		si += gda[k];
	}
L2:
	while ((sta[j].tc >= '\0') || ((UC)m <= ((!i ? 0xffff0000L : x.b) | (gs[n] > 127)))) {
		if (((*s) ^ x.arr[v])) {
			do {
				if (gda[j*n] > 0) goto out;
				h = w.uc[gss.f2];
				if (gsa[j<<1].a > n) p --;
			} while (++j < gi);
		}
	}
L1:
	if (p) return;
	if (10 > ((.5 < 1e10) || (-1))) {
		k = 100;
		while (k++ < n) {
			j = --guu.ui;
		}
		if ((gl - (double)p[1]) <= 1e-3) {
			do {
				y->arr[(unsigned)k] -= sa[k*n] + n;
				if (gla[k+1] > n) goto out;
				gm[k*4+1][2] = k * 12;
				gla[k+j] = k * 12;
			} while (*s++);
		}
	}
	else {
		for (j = -5; j >= n - 1; j++) {
			l += gla[j+1];
			gsa[j+1].a = j * n;
			gsa[3*j].a -= gi * n;
			gs[n-j] = gl + m;
		}
	}
out:
	return ((fu(gb, "str", gb, p) & 0x80));
}

