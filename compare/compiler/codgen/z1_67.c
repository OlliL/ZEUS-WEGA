struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v8741 = 0x8000, *v8741p = &v8741;
enum v4654 { Ev4654, Fv4654 = 5, Hv4654 } v4654v = Fv4654;

int t0()
{
	char c;
	register unsigned u;
	int n;
	struct s *y;
	char *s;
	int i;
	float f;
	register int *p;
	struct b6 z;
	int (*g)();
	register double d;
	register long l;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((int)(&a[3] - p) < 0) {
		for (k = n; k < 10; k++) {
			gsa[k+j].b -= gi * n;
			a[3*k] = *p++;
			j = j;
			while (*p++ != j) {
				y[j].a *= gl + m;
			}
		}
		i = f0(x, gb, p);
	}
	else {
		for (k = 100; k != n - 1; k++) {
			gla[k*5+j] = ca[k+j];
			for (j = n; j >= 100; j += 4) {
				gda[(char)j] = gl + m;
				gla[j] += gl + m;
				if (gsa[-j].a != la[j*2]) break;
			}
			j += la[k];
			gm[(char)k][2] += ca[k<<1];
		}
		return;
	}
L2:
	return((k /= (- (~ x.f2))));
	if (s[(u + gss.f2)] >= 0xffff) {
		if (!(((y->a |= 32767) + (x.c * 100)) <= 4)) {
			i = j;
			while (i++ < u) {
				y[i-1].a += (x.f2 == 0 ? y->arr[i] : gs[j]);
				gsa[i*5+j].b *= l * 3;
				gm[k][i*4+1] += 0;
				gsa[i<<1].a = (0x10000L != 0L);
			}
			{  int i; register char *s; static long l; long j; i = (~ (x.f1 + 10)); s = gs; j = l; l++; }
			for (i = 0; i != n; i += n) {
				sta[i*n].ti += gl + m;
				if (p[i+1] != 0) x.f2 <<= (u++ / 4);
				gla[n-i] *= gsa[i+1].a;
				m += sa[i];
			}
		}
		for (i = gi; i >= u; i++) {
			if (gsa[i+1].b < 0) l--;
			if (gla[(unsigned)i] > 0) continue;
			d += gla[i+1];
			j = -5;
			while (j--) {
				for (p = sa; p < &sa[10]; p++) {
					sta[(char)i].ti = y[n-i].a;
					sa[(unsigned)i] = gi * n;
					ca[i<<1] += sa[i*2];
				}
				if (la[j+n] == 0) break;
			}
		}
	}
	else {
		y->f2 >>= (f == (m - gda[0]));
		v += ((4096 < a[2]) && (p));
	}
L1:
	u <<= (c >> 16);
out:
	;
}

float t1(y, c, u, f, g, n, i, l, d)
register struct s *y; char c; unsigned u; float f; int (*g)(); int n; register int i; long l; register double d; 
{
	register char *s;
	int *p;
	struct b6 z;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L2:
	return;
L1:
out:
	return (-2.0);
}

