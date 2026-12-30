struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v5315 = '\177', v5315b[3] = { 1, 2, 3 }; short v5315s = -5;
char v4105[] = "abc\n\033\\38";

float t0(f, u, n, s, l, y, i, c, d, g, p, z)
float f; register unsigned u; int n; char *s; long l; struct s *y; register int i; char c; double d; register int (*g)(); int *p; struct b6 z; 
{
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	switch (((f ? (x.dd - da[j-1]) : 1e10), x.arr[n]++)) {
	case 4:
		if (((((-2 < gss.f2) & 0x4000) != 0) + (1 ^ a[i+1])) > y->f2) {
			while (gda[i+1]) {
				break;
			}
		}
		else {
			if (!(((~ j) | 16) <= 32767)) {
				sta[gu].tc /= 128;
			}
			while (((a[n]) & 127) < 0) {
				while (w.ud == 100.) {
					da[a[1024]] = sl;
					y = &gsa[(k >= 0 ? *gp : 256)];
				}
				gf = ((unsigned)l | (int)gsa[u].b);
				return;
			}
		}
		break;
	case -1:
		break;
	case 5:
		d++;
		break;
	case 0:
		break;
	case 2:
		gl &= (65536L << n);
		break;
	case 1:
		h %= *s;
		break;
	case -3:
		i = f0(2L, gb);
		break;
	case 3:
		while (gi) {
			{ extern int ex1; int i; register char *s; static long l; long j; i = gsp->nx->a; s = gs; j = l; l++; }
		}
	default:
		while (0xff00) {
			if (((p != &a[2]) / (u <= x.f2 ? gf : x.dd)) <= 1e-3) goto out;
		}
	}
	k = 0;
	while (*p++ != k) {
		gsa[n-k].b = k * 7;
		ga[k*2] -= l * 3;
		sta[(char)k].ti *= gi * n;
	}
L1:
	if ((fu(gb) ? (u % 64) : m) > 0) {
		while ((s != 0) || ((!(*q)) || (guu.ui > -1))) {
			i = 100;
			while (i--) {
				gla[i] = gm[-i][j] + n;
				gm[i][2] *= (x.f2 / -128);
				a[i*n] = sa[i+n];
			}
			do {
				gi += sta[j].ti;
				sta[-j].ti *= l * 3;
				x = *y;
			} while (j != i);
			i = n;
			while (i++ < u) {
				gi += y->arr[i*5+j];
				if (ga[i] != 0) goto out;
				sta[i+1].ti -= i;
				l += y->arr[i*2];
			}
		}
	}
	v <<= ((unsigned)c >> (j & 7));
	*p |= 17;
L2:
	i = f0(sl, 2L, "str", &x);
out:
	return ((-1.5));
}

