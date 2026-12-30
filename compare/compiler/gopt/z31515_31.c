struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static struct { int a : 4, b : 5, : 0, c : 2; } v7330 = { 1, 2, 3 };
static int v5188[3][2] = { { 1, 2 }, { 3 }, 4 };

char *t0(d, l, n, y, p, s)
register double d; long l; register int n; struct s *y; register int *p; register char *s; 
{
	unsigned u;
	float f;
	register int (*g)();
	struct b6 z;
	char c;
	int i;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	for (k = n; k < x.a; k++) {
		y->arr[k+n] += k * 7;
		sa[k*2] -= 0;
	}
	switch ((p[k] ^ (int)(&a[3] - p))) {
	case 0:
		k = (100000L >= (gi / 65535L) ? (w.ui %= (gsa[1].a & gss.f2)) : ((0x7fff / 0177) >> i));
		break;
	case 6:
		if ((0xffff, (y->a / gsa[u].a)) <= 0) {
			if (((1 <= 0 ? gss.f2 : 255) * (32 + v))) goto out;
			if ((*p - i++) == x.arr[0]) {
				while (--sta[1].tc == 0) {
					gl--;
					x.a--;
				}
				break;
			}
			if (!(((gss.f2) && (10 == 0)) || (!(u)))) {
				while (s != 0) {
					f++;
					c = --gc;
					v >>= u;
				}
				if (u > sizeof(long)) {
					*p = (((p - gp) | (gsp->nx->a - 2)) | ((guu.ui / gss.f2) / (1.0 != 100.)));
				}
			}
		}
		else {
			while ((su <= 0) || ((y->f2 > 17) || (((x.b & 0x4000) != 0) <= (unsigned)guu.ui))) {
				{ extern int ex1; int i; register char *s; static long l; long j; i = guu.ui; s = gs; j = l; ga[i] = j; }
				gda[q[i-1]++] = fd(&x, &x, gs, p);
			}
			n++;
		}
		break;
	case 8:
		(*p)--;
		break;
	case 4:
		break;
	case 1:
		x.a--;
	default:
		gm[v][(255 ? gi : (0 * *gp))] <<= ((unsigned)k << 16);
	}
	for (p = a; p < &sa[n]; p++) {
		gda[(unsigned)k] += k;
		ca[k+1] *= gi * n;
		k = j;
		while (--k >= 0) {
			if (gda[k+n] == p[k]) goto out;
			for (p = a; p < &a[10]; p++) {
				gi += ca[j];
			}
			p[k-1] *= gl + m;
		}
		gm[k][3*k] += gs[(char)k];
	}
	do {
		do {
			a[(unsigned)i] -= i;
			gm[(char)i][j] = l * 3;
			gm[n-i][2] = gl + m;
		} while (--n);
		y->f2 = 16;
		y[i+1].a += ca[3*i] + n;
	} while (*s++);
out:
	return (s);
}

