struct s { int a; long b; char c; int f1 :  ) 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern  gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5]
char v4154[5] = "ab", v4154q[2] = "xy";
char v3372[] = "abc\n\033\\49";

static t0(f, g, i, n)
float f; int (*g)(); register int i; int n; 
{
	int *p;
	long l;
	struct b6 z;
	register struct s *y;
	char c;
	double d;
	register unsigned u;
	register char *s;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if (fd(s, (-2 * 1.0)) >= sd) {
		k = -5;
		while (--k >= 0) {
			if (gm[k][k+1] != gsa[k<<1].b) goto out;
			gi += gla[k*4+1];
			do {
				stv /= guu.ui;
				p += (y->arr[j-1]-- & 2);
			} while (i != j);
		}
	}
L2:
	for (k = -5; k <= x.a; k += n) {
		d += gda[(char)k];
		for (j = j; j < n - 1; j++) {
			x.dd = (-(-(f = -16)));
			gm[j+1][j] = j * n;
			if (gda[-j] == n) continue;
			w.ui ^= (unsigned)*q++;
		}
		p[k+i] -= gsa[3*k].a;
	}
L1:
	x = i ? gss : *y;
out:
	return ((v != (0177 % u)));
}

float t1(u, c, z, p, s, i, n, y, l)
unsigned u; register char c; struct b6 z; register int *p; register char *s; int i; int n; struct s *y; long l; 
{
	float f;
	int (*g)();
	register double d;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	j = j;
	while (j--) {
		if (p[j*4+1] > 0) p -= 2;
	}
	for (p = sa; p < &ga[5]; p++) {
		if (gm[k+1][j] < 0) p = ga;
	}
L1:
	l %= ((*gp & 0x100) - (q[i-1] <<= (4096 % 65535L)));
out:
	;
}

