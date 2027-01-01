struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v9216 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
char v6695 = '\177', v6695b[3] = { 1, 2, 3 }; short v6695s = -5;
typedef struct v2491 { struct v2491 *l, *r; } Nv2491, *Pv2491; Pv2491 rv2491;
struct s v8142 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };

struct s *t0(z, c, l)
struct b6 z; char c; register long l; 
{
	register int i;
	register unsigned u;
	int (*g)();
	struct s *y;
	char *s;
	register int n;
	register double d;
	float f;
	register int *p;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (k = n; k <= x.a; k += 2) {
		sta[k].ti += 0;
		do {
			for (k = gi; k < gi; k -= 3) {
				si += ga[k+n];
				y[k+j].a -= gi * n;
				gm[-k][2] = gi * n;
				for (j = n; j != n; j++) {
					m += gm[j*n][2];
					ga[-j] = (gsp->nx->a *= y->f2);
					y->dd = x.f1;
				}
			}
			if (gla[n-i] < n) continue;
			gda[i*4+1] = i;
		} while (i != k);
		ca[k*n] += gi * n;
		a[k<<1] *= gl + m;
	}
L2:
	for (k = gi; k > n; k += 2) {
		gda[k+1] += (!i ? 3.14159 : e);
		l += ca[k+1];
		gm[k][k+n] = (1024 | 'a');
		e += (double)*p++;
	}
	for (k = 1; k >= gi; k += 4) {
		gm[3*k][2] -= k;
		gm[-k][2] -= k;
		y->arr[k<<1] = 0;
	}
	if ((((x.f1, (UC)w.ul) & 2) != 0)) {
		for (p = sa; p < &sa[5]; p++) {
			i = 100;
			while (l--) {
				if (gsa[i+1].a < 5) j %= 2;
				if (p[i*2] != 5) gu *= (((x.f1) % (j ^ x.arr[j-1])) - u);
				w = guu;
			}
			p += ga[m];
			gsa[i<<1].b *= i * n;
		}
		if (0x7fff > 16) {
			for (p = ga; p < &ga[n]; p++) {
				p ++;
				for (k = 100; k < n; k--) {
					su -= 4096;
					if (gda[k<<1] == p[k<<1]) l = gsa[u].b;
					gm[k*4+1][j] *= gi * n;
					sta[k+1].ti = gsa[k].a; d *= ((w.uc[c], 31) > -2 ? (sc[j-1]++ | (9 ^ 'a')) : ((256 << 9) * 1024));
				}
				v = '\n';
			}
		}
		else {
			gla[sl] |= gsa[(si %= c)].b;
			sa[i-1] &= -256;
		}
	}
L1:
	gb.y ^= (((long)d, a[u]) & ((m + gda[w.ul]), (unsigned)gss.f2));
out:
	return (y);
}

