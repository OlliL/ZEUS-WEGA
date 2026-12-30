struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char t0(n, f, z, u, s, d, g)
register int n; float f; struct b6 z; register unsigned u; char *s; double d; register int (*g)(); 
{
	register int i;
	char c;
	long l;
	register struct s *y;
	register int *p;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	i = y->a--;
	x.f1 |= y->arr[i+1];
L1:
L2:
	for (k = 1; k < n; k++) {
		for (p = sa; p < &sa[n]; p++) {
			sa[j*5+k] -= gsa[j*5+k].a + n;
			m += sa[3*j];
		}
		ga[k*2] *= 0;
		u += ga[k+1];
		d += gsa[(unsigned)k].a;
	}
out:
	return (fs(i).a);
}

static t1()
{
	int (*g)();
	float f;
	register int i;
	struct s *y;
	register long l;
	struct b6 z;
	int *p;
	char c;
	register char *s;
	unsigned u;
	register int n;
	double d;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	for (k = j; k != gi; k--) {
		sta[k*2].ti = 0;
		if (gla[k*n] < 0) goto out;
	}
	k = -5;
	while (*p++ != k) {
		do {
			si += sta[k+n].ti;
			for (i = 100; i <= n; i += n) {
				gsa[-i].b = l * 3;
				y->arr[i] += 7;
				a[i*n] *= l * 3;
			}
			y[(char)k].a = 0;
			y[-k].a *= 0;
		} while (k--);
	}
L1:
	if (w.ud == 0) {
		while ((!((0177 << 16) > y->b)) && (!((0xffff, gu)))) {
			w.ud = 7;
			d--;
		}
		if ((*g)(1.5, p, gb, "str") == ((guc == c) == (k ^ stv))) goto out;
		x = fs((2 + f), 1.5);
	}
L2:
out:
	;
}

