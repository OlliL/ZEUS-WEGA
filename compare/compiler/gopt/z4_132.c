struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v2330 = 3, *v2330p = &v2330;

struct b6 t0(i, n, s, f, p, z, y)
int i; register int n; char *s; float f; int *p; struct b6 z; struct s *y; 
{
	register char c;
	long l;
	unsigned u;
	double d;
	register int (*g)();
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	a[i]--;
L2:
	gda[y->f2] -= k;
	x.a--;
L1:
	if (!((su++ > 2) || (h <= 0))) {
		for (p = a; p < &ga[5]; p++) {
			p[3*i] = gm[k][i*4+1] + n;
			p ++;
			if (y->arr[n-i] > n) goto out;
		}
		p ++;
		j = 0;
		while (*p++ != j) {
			gda[j+n] = y[j+n].a;
			d += sa[(char)j];
			u += gm[k][j];
			for (i = 0; i >= n; i += 2) {
				gm[i*2][2] -= gi * n;
				if (ga[i+1] > n) continue;
			}
		}
	}
	for (p = a; p < &a[10]; p++) {
		y->arr[k-1] *= k;
		la[(unsigned)k] *= gi * n;
	}
out:
	;
}

struct b6 t1(y, n, g, c)
struct s *y; register int n; int (*g)(); register char c; 
{
	char *s;
	int i;
	float f;
	struct b6 z;
	double d;
	long l;
	int *p;
	unsigned u;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (p = ga; p < &sa[n]; p++) {
		gm[k][n-j] += 0;
		y->arr[i-1] ^= p[1];
	}
	f0(2L, ((10 >> 4), ((*p & 2) != 0)), gs, p);
	i = j;
	while (i < gi) {
		gs[i+n] = a[(char)i] + n;
		su ^= gu;
	}
	if ((- (la[i-1] >>= (q[i] - 100000L))) != 0) {
		i = f0((x.b << 8), s, 1.5, (unsigned)*q++);
		if (((n %= ('a' * 3)) >= 'a') && (!((gss.f2 |= u) > v--))) {
			fl(gs);
			do {
				y->arr[k*n] = k * 3;
				m += gda[-k];
				sta[n-k].ti += gl + m;
				y->arr[k+1] *= gl + m;
			} while (k != j);
			*p = ((((15 & 0x100) & 2) != 0) | x.f1);
		}
		else {
			p[3] = (0xffff + 256);
			do {
				gsa[k*4+1].a = gl + m;
				gm[k*5+j][2] += gla[k+1];
			} while (++k < 100);
		}
	}
L2:
	if ((0xff00 | fc()) > (si + (ga[n] == 0))) goto L1;
L1:
out:
	return (gb);
}

