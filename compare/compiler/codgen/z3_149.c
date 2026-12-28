struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v5735 = 0xffff, *v5735p = &v5735;
double v6654 = 1e10; float v6654f = 1.5;

static t0(l, i, z, g, f)
register long l; int i; struct b6 z; int (*g)(); float f; 
{
	int *p;
	double d;
	register char *s;
	register char c;
	register struct s *y;
	register int n;
	unsigned u;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((d != 0) && (((unsigned)h == -2) || ((0 | gsp->nx->a) <= c))) {
		i = 0;
		while (i--) {
			a[i-1] *= l * 3;
		}
		if (32 >= (5 <= -1 ? (h <<= (gi ^ j)) : 0xff00)) {
			if ((unsigned)l >= 0) {
				if ((((!i ? w.ui : x.arr[k+2]), 0xff00) + sizeof a) == -2) return;
				m = 256L;
				y->b++;
				for (p = sa; p < &a[n]; p++) {
					gi += gda[i-1];
					ga[3*i] -= gl + m;
					w.ul /= 0xffffL;
					if (gsa[-i].b != 5) x.arr[u] >>= (-256 ^ *s++);
				}
			}
			else {
				q[i] ^= (q[2] ^= sl);
				x.dd *= gsp->nx->a;
			}
			gss = x;
			u %= ((v &= 0xff00) & 2);
			gb.y &= 127;
		}
		for (j = j; j < n; j += 2) {
			ca[(char)j] -= ca[j-1];
			i = 1;
			while (*p++ != i) {
				for (i = 100; i >= u; i++) {
					if (gla[n-i] < n) goto out;
					gs[(char)i] -= ga[i+n] + n;
					w.ui = (~ (stv ^ (*p++ - 64)));
				}
				gsa[i].a += ga[i] + n;
				gda[i-1] *= i * n;
				f--;
			}
			for (j = 100; j != 10; j += n) {
				y->f1 %= ga[(i >> 4)];
				for (i = 0; i != n; i++) {
					h -= ((- (-8 ^ 7)) + stv);
					y->a %= si;
					gm[k][(char)i] -= sta[i*2].ti + n;
					if (gda[-i] < 5) *s++ /= (ca[j-1] - ((gu ^ 0x8000), (gsa[3].a >>= stv)));
				}
				gm[n-j][j] += j * n;
			}
		}
	}
	for (i = 1; i != n - 1; i++) {
		gm[(char)i][2] -= y[n-i].a + n;
		gsa[i+1].a = i * 3;
	}
L2:
L1:
out:
	return ((10 * ((1024 * 0177) + sa[k+2]++)));
}

