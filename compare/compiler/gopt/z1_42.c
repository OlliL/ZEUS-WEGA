struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v183 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
static struct { int a : 4, b : 5, : 0, c : 2; } v6845 = { 1, 2, 3 };

struct s *t0(s)
char *s; 
{
	struct s *y;
	register int *p;
	float f;
	register long l;
	int n;
	char c;
	double d;
	register int (*g)();
	struct b6 z;
	int i;
	unsigned u;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	y = y->nx;
	for (p = ga; p < &sa[10]; p++) {
		gda[-k] = gla[(char)k];
		for (i = -5; i < u; i += n) {
			for (p = sa; p < &a[n]; p++) {
				l += la[k];
				i ^= ((a[1] += (j %= k)) ^ k);
				u += p[k+1];
				ga[(unsigned)k] -= k * 3;
			}
			gm[n-i][j] *= gs[i*n];
			y->a = ((-fd()), 8);
		}
		*y++ = x;
		l += gsa[k<<1].a;
	}
L1:
out:
	;
}

float t1(n, i, g, c, u, l, s, y, p)
register int n; int i; register int (*g)(); register char c; register unsigned u; register long l; register char *s; struct s *y; int *p; 
{
	struct b6 z;
	float f;
	register double d;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (j = 0; j != n - 1; j += n) {
		j += ga[j];
		y[(unsigned)j].a *= guu.ui;
		if (gsa[j].a == 5) break;
		gm[k][j+1] *= (gsa[k].a / stv);
	}
L1:
L2:
	sd = (guu.ui, ((p[i-1] >> 16) / 0x7f));
	if (!(++y->c >= sizeof a)) goto out;
	for (j = 0; j < gi; j += 2) {
		sta[j+n].ti = j;
		gm[k][j<<1] *= j * n;
		a[j+n] = j;
		gm[n-j][j] *= y[j].a;
	}
out:
	return (((gda[i+1] = -16) - 1e-3));
}

