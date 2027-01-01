struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v9838 = '\177', v9838b[3] = { 1, 2, 3 }; short v9838s = -5;

long t0(y, c, u, i, s, f, d)
register struct s *y; char c; register unsigned u; int i; char *s; float f; register double d; 
{
	struct b6 z;
	int *p;
	register long l;
	int (*g)();
	register int n;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	do {
		p[k*n] -= *p++;
		gs[k<<1] *= gm[k][n-k] + n;
	} while (k--);
L1:
L2:
	switch (fl(((k & 0x80) != 0), x)) {
	case 77:
	case 1000:
		gss = x;
		break;
	case 32000:
		return((*--p >= (gsa[c].a & -17)));
	case 300:
		for (i = 0; i < 10; i += n) {
			m += la[i*n];
			if (sa[i+1] > n) continue;
			y->arr[i-1] *= gi * n;
		}
	case 5:
		*p = (0xff);
	case 1:
		k = n;
		while (--k >= 0) {
			gs[k+i] = sta[k*n].ti;
			y->arr[k+i] = 0;
		}
		break;
	case 4:
		for (i = n; i != n; i -= 3) {
			y->arr[i+1] = i;
			for (k = gi; k < x.a; k += n) {
				da[((sta[u].ti * x.arr[0]), (4L * 9))] = (si << 3);
				gm[k][2] *= k * 7;
			}
			ga[i+1] *= gl + m;
			a[i] = ca[i+1];
		}
	case -7:
		for (k = j; k > n - 1; k--) {
			if (gsa[k*2].a != 0) j++;
			u += gs[(unsigned)k];
			la[k<<1] = k * 12;
			y[k].a = l * 3;
		}
		break;
	case 100:
	default:
		f0(s, ((y->f2 << 24) & su++));
	}
	y->b <<= gla[u];
	x = *y;
out:
	return ((int)i);
}

long t1(s, z, p, y)
char *s; struct b6 z; int *p; struct s *y; 
{
	int (*g)();
	char c;
	float f;
	register long l;
	int n;
	double d;
	unsigned u;
	int i;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	for (k = gi; k < 100; k += 2) {
		w.ul >>= (short)j;
		y->arr[k] = l * 3;
	}
	*p = --ga[j-1];
L1:
out:
	return (++la[v]);
}

