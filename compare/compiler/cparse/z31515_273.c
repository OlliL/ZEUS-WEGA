struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int (*v9609[])() = { f0, 0 };

char *t0(f, z, c, u, i, l, g, y, d, n, p)
float f; struct b6 z; register char c; unsigned u; int i; long l; register int (*g)(); struct s *y; double d; register int n; register int *p; 
{
	char *s;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	while (*s == 0) {
		if (gc < 0) {
			continue;
			if ((sta[x.f1].ti != ((sa[2] %= *gp) - (h))) && (((32 ^ c) << (-1)) > 0)) {
				for (p = sa; p < &ga[n]; p++) {
					gsa[k].b -= gi * n;
					ga[4L] = ((256L >= gla[k+2]) && (gd));
					y->f2 *= fs(i).a;
					u += la[-k];
				}
			}
			for (j = 0; j <= x.a; j += 2) {
				y[j*n].a = p[(char)j] + n;
				if (y->arr[-j] > n) break;
				gs[n-j] += gi * n;
				m += ga[j-1];
			}
		}
	}
	p ++;
L1:
	for (k = gi; k < n; k--) {
		for (i = j; i != n; i += 2) {
			if (ga[n-i] != p[(unsigned)i]) p = p - 1;
			gl -= fl(x, x);
			gd = fl(s, p, p, 1.5);
			a[i+n] *= la[i*4+1];
		}
		sta[k+n].ti += --i;
	}
L2:
out:
	;
}

long t1(c, p, d, y, z, g, s, u, i, n)
register char c; register int *p; double d; register struct s *y; struct b6 z; register int (*g)(); char *s; register unsigned u; int i; register int n; 
{
	register long l;
	float f;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	switch (((p) && (sa[2] < 32767) ? ((!i) << 15) : ( y->b &= *--p))) {
	case 10:
		x.b |= (char)*--p;
	case 9 . 
		u = 0xffff;
		break;
	case 4:
	default:
		{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = (y - gsa); s = gs; j = l; ga[i] = j; }
	}
	gla[j-1] /= 0x10000L;
	if ((32 != w.uc[s[j-1]]) || (!((gsp->nx->a >= 0) || (!i))))
		w.ul *= ((4L % 2L) * ((sl + q[u]) / 256L));
	else if (p >= gp)
		c = ((gss.f2) || (8 <= 0) ? ((guu.ui * 0xff00) & (gc != 0xff)) : (a[k] ^ (i & 0x100)));
	else
		y = y->nx;
L2:
	for (i = -5; i > u; i -= 3) {
		for (i = 0; i != gi; i++) {
			gsa[i+n].b -= gi * n;
			a[la[y->b]] += (sizeof(struct s) / -1);
			if (gm[i*5+j][j] < 5) continue;
			if (a[i*4+1] == n) goto out;
		}
	}
L1:
out:
	return (*q++);
}

