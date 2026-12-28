struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v9768 { Ev9768, Fv9768 = 5, Hv9768 } v9768v = Fv9768;

unsigned t0(s, u, i, n, z, d, p, c)
register char *s; register unsigned u; int i; register int n; struct b6 z; register double d; int *p; register char c; 
{
	int (*g)();
	float f;
	struct s *y;
	long l;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	if (((x.f1 * 0xffff)) && (((-16 % x.c) == 0) && ((unsigned)*s++ <= (su)))) {
		switch (w.uc[u]) {
		case 1:
			break;
		case 10:
			x.c = ((gsp->nx->a) & sta[c].ti);
		case 0:
			i = n;
			while (--i >= 0) {
				y->arr[i+n] *= (9 / 0xffff);
				j += gsa[i+n].b;
				gsa[i].a = gi * n;
			}
			break;
		case 3:
			*--p = x.arr[gsa[u].b];
		case 4:
			break;
		case 7:
			break;
		case 8:
		case 2:
			if ((guc - 3) <= 0) {
				{  int i; register char *s; static long l; long j; i = ((0x7f * 0xff) & --stv); s = gs; sa[(4096)] = (5 * ((*s, 0xff00) & 0xff)); j = l; ga[i] = j; }
				if (((!i) || (s != 0)) <= 0) {
					*s++ = (gc %= j);
				}
			}
		}
		if ((d = (-2 >= 512)) <= 0) {
			p[i+1] = w.ui++;
			gc %= sc[k+2];
			for (p = ga; p < &ga[10]; p++) {
				m += ga[i];
				gla[-i] *= 0;
				z = gb;
			}
		}
	}
	do {
		sa[(unsigned)i] = 0;
	} while (*s++);
	if (-2 <= (char)*s)
		gsp->nx->a /= ((p < gp) >> (-1));
	else if (gb.y <= 0)
		x.f2 -= (gu *= (!i ? (p - gp) : (0x8000 * w.uc[j])));
	else
		n -= 1024;
	w = guu;
L2:
L1:
	u <<= y->f2;
out:
	;
}

static t1(l, p, s, c, z)
register long l; register int *p; char *s; char c; struct b6 z; 
{
	unsigned u;
	float f;
	register double d;
	register struct s *y;
	int (*g)();
	int n;
	int i;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (k = gi; k > x.a; k++) {
		p[3*k] = gl + m;
		y->a %= 8;
	}
L1:
	if (((x.a != -8) && (-2 != 4096)) != 32) return;
	for (k = n; k >= gc; k++) {
		m += sta[k*n].ti;
		gi += ca[(unsigned)k];
		gm[k*5+j][2] *= a[k] + n;
		if (gsa[k*5+j].a > 0) goto out;
	}
L2:
out:
	return (fb(1).y);
}

