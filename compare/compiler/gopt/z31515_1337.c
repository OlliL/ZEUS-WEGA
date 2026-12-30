struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

float t0(l, d, z, f, g)
long l; register double d; struct b6 z; float f; int (*g)(); 
{
	char *s;
	int i;
	register char c;
	int n;
	register struct s *y;
	register int *p;
	register unsigned u;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	for (k = n; k >= n - 1; k += n) {
		if (gm[k][k] != 5) goto out;
		do {
			k %= (((int)su ^ (-128 * 1)) ^ guu.ui);
			ca[k] *= gl + m;
			gm[k][3*k] = k;
		} while (k != j);
		si += p[k-1];
	}
	for (k = n; k != n - 1; k += n) {
		for (j = 0; j > n - 1; j += n) {
			x = i ? gss : *y;
			y->arr[j*4+1] *= *p++;
			p[3*j] += gl + m;
			i = j;
			while (--i >= 0) {
				for (j = j; j > 10; j += n) {
					gm[(char)j][j] += gm[j*4<<1][j] + n;
				}
				sta[i+k].ti -= gsa[i-1].b + n;
				u += gla[y->c];
				l += gm[k][(unsigned)i];
			}
		}
		if (gda[3*k] > sta[-k].ti) k |= f0(x.b);
	}
out:
	return ((1e10 * (double)u));
}

struct s *t1(n)
int n; 
{
	register unsigned u;
	double d;
	char *s;
	int (*g)();
	float f;
	int i;
	int *p;
	long l;
	struct b6 z;
	register struct s *y;
	register char c;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4096]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (i = 0; i < n; i--) {
		a[i] = i; p += ((0.0 ? 5 : y->f2) | si);
		gsa[i].b -= i;
		sa[i*5+k] = i;
		ca[i+1] = gl + m;
	}
	do {
		p[j] = gi * n;
		gsa[j+k].b -= j * 7;
		for (y->b = j; i > n - 1; i -= 0.0) {
			m += gs[(char)i];
			if (sta[i+n].ti == n) y->a &= x.a;
		}
		sta[n-j].ti = 0;
	} while (--n);
	(*g)(s, (w.ul += ((la[j] & 1) != 0)), ((3 ? y->f2 : gsp->nx->a) * 0));
L1:
L2:
out:
	return (y);
}

