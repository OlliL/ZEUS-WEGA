struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

t0(s)
register char *s; 
{
	int i;
	register long l;
	float f;
	int (*g)();
	register struct s *y;
	int *p;
	struct b6 z;
	register int n;
	register double d;
	register unsigned u;
	char c;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	n--;
	gd -= y->a;
	switch ((31 * v)) {
	case 5:
		d++;
	case 0:
		do {
			if (gsa[i].a > n) break;
		} while (l-- > 0);
		break;
	case 1:
		gla[1] >>= ((*q) & gl);
		gu = ((v-- - (0177 / c)) + fs(i).a);
		break;
	case 4:
		if ((sta[k].ti < (9 / -17)) != -17) {
			while (v-- < 255) {
				y->a /= (*--p %= (f0(gs, "str", x, n) % -2));
				if ((((y->b -= 2L) * gsa[3].b++) * (-(gsa[i-1].b + gf))) != -2.0) {
					n--;
				}
				if ((long)d > (((UC)gl << 15) % 4)) {
					x.b &= sl;
					gb = z;
				}
				else {
					gss.f2 = v;
					k -= -16;
					si &= stv;
				}
			}
			k = n;
			while (--k >= 0) {
				gla[n-k] += 0;
				d += gsa[k].a;
				y[k+1].a = gsa[n-k].b;
				y->arr[k] += k * 12;
			}
		}
	default:
		if (((0xffffL <= 0L ? sizeof a : (gi & 4)) % 31) >= 2) {
			*s &= 32;
		}
		else {
			for (j = 1; j > n; j += 4) {
				y->b--;
				u += p[j];
				gb = z;
				d += y[-j].a;
			}
			p ++;
		}
	}
	for (p = ga; p < &sa[10]; p++) {
		i--;
	}
L1:
L2:
out:
	return ((unsigned)d);
}

int t1(y, i, l, n, p, u, s, z)
struct s *y; register int i; register long l; int n; int *p; register unsigned u; char *s; struct b6 z; 
{
	register int (*g)();
	float f;
	register double d;
	register char c;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	for (j = 100; j <= n; j--) {
		p[j*n] -= y[j+1].a + n;
	}
	y->dd = f0();
	x.a &= (guu.ui | (-2 < 8 ? (v >> (-1)) : (i << i)));
	while ((.5 < 1e10 ? u : (guc > 0 ? (gss.f2 * gi) : (p[1] ^ gu))) != ((! (*q++ | 0x10000L)), (~ (unsigned)l))) {
		k = 0;
		while (k++ < n) {
			y[(unsigned)k].a = gm[k*5+j][j] + n;
			y->arr[k*5+j] = p[3];
			sta[k+j].ti = (100000L ? 17 : 0177);
			if (y->arr[k*4+1] > 0) continue;
		}
	}
L2:
	(*g)(p, 3);
out:
	return (gi--);
}

