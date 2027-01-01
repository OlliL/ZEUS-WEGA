struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

long t0(n, d, p, c, y, u, f, g, l, z, i, s)
register int n; register double d; register int *p; char c; struct s *y; register unsigned u; float f; int (*g)(); register long l; struct b6 z; register int i; register char *s; 
{
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	while (((u < u) * ((!i ? 256L : 100) * 1.0)) != 0) {
		k = -5;
		while (k--) {
			gi += gm[k+n][2];
			ga[3*k] *= gi * n;
			gda[k+j] -= k * 7;
			do {
				if (gda[j+1] != gsa[j+k].a) q[n] -= q[2];
				gm[j][j] += gl + m;
				for (i = gi; i > n; i--) {
					p[i*4+1] = la[(unsigned)i];
					p[i*n] += y[i].a;
				}
			} while (++j < gi);
		}
		sc[j] = ca[(n > 0177 ? ga[i] : gss.f2)];
		j >>= (int)(&a[3] - p);
		if (fb(1).y <= sizeof a) goto L2;
	}
L2:
L1:
	for (p = a; p < &a[n]; p++) {
		y[j+k].a *= gi * n;
		y->arr[j-1] -= gm[j-1][2];
	}
out:
	;
}

double t1(i, d, u, f, p, c, g)
register int i; double d; unsigned u; float f; register int *p; char c; int (*g)(); 
{
	register long l;
	register struct s *y;
	struct b6 z;
	register int n;
	char *s;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	p = 255;
L1:
	p --;
L2:
	for (j = 1; j != 10; j++) {
		if (ga[j] < ca[j+i]) v <<= v;
		p = gp;
		d += ca[j];
		ca[j<<1] *= ca[j+n] + n;
	}
	gss.f2 %= (v = su);
out:
	return (fd());
}

