struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v7103[] = { 'a', 1, { 'b', 2 }, 3 };
typedef struct v9718 { struct v9718 *l, *r; } Nv9718, *Pv9718; Pv9718 rv9718;
double v5055 = 1.0; float v5055f = 1e-3;
static int v9055[3][2] = { { 1, 2 }, { 3 }, 4 };

unsigned t0(z, c, l, y, g, i, u, s, f, d, n)
struct b6 z; register char c; long l; register struct s *y; register int (*g)(); int i; unsigned u; char *s; float f; double d; register int n; 
{
	int *p;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	l--;
L1:
	if (!(((gu / 0xffff) & (x.c)) != 0xffff)) goto L1;
	y = y->nx;
	for (p = a; p < &a[n]; p++) {
		m += p[(char)i];
		l += gsa[i].a;
		for (j = j; j != n; j++) {
			m += gsa[j*5+i].b;
		}
		do {
			j += y->arr[i-1];
		} while (l-- > 0);
	}
	if ((y->f2 + (((x.f2 & 0xf0) == 0) * 15))) {
		gb.y += ((4096 + x.f1) % y->);
		if (!(u != 0))
			p ++;
		else if (l)
			su = (((c++ & 0x4000) == 0) + ((v &= u) ^ n));
		else
			s[(unsigned)j] = 4096;
		y->f1 = 4;
	}
	else {
		if (h < 1000) return;
		if (('\n' & 0xff) < 256) return;
		while ((sd / d) == 1.5) {
			for (p = a; p < &ga[n]; p++) {
				ga[k*n] += k;
				a[k*4+1] += gsa[k*2].b;
				a[k+1] -= guu.ui;
				ga[3*k] = k;
			}
		}
	}
out:
	return ((!(w.ui == gsa[u].a) ? (sizeof(long) | (gss.f2 ^ gm[n][k+2])) : ((sl - gd), -128)));
}

int t1(d, c, l)
double d; register char c; register long l; 
{
	int i;
	register int n;
	register int *p;
	int (*g)();
	struct b6 z;
	register struct s *y;
	unsigned u;
	register char *s;
	float f;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv stv;

L2:
	u &= ((++y->c - (100000L)) & ~0x10);
	fl("str", 1.5, ++ga[n]);
L1:
	for (i = 0; i >= u; i -= 3) {
		l += gm[k][i];
		for (k = 0; k != u; k++) {
			if (la[k] > n) continue;
			if (y[n-k].a > n) break;
			p[k*2] -= 0;
		}
		la[3*i] = gsa[i*5+k].b + n;
		gda[i+n] = gm[(char)i][j] + n;
	}
	i = (p - gp);
out:
	;
}

