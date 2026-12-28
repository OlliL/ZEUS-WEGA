struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v6499 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
char v2105 = '\177', v2105b[3] = { 1, 2, 3 }; short v2105s = -5;

float t0(g, u, l, p)
register int (*g)(); unsigned u; register long l; register int *p; 
{
	register int n;
	double d;
	register char *s;
	struct b6 z;
	int i;
	char c;
	register struct s *y;
	float f;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	v = (int)gi;
L1:
	k = 100;
	while (k < 10) {
		do {
			gm[j+1][j] = stv;
			m += gm[k][j+n];
			if (a[(char)j] < 0) *s++ <<= s[(1024 ^ 9)];
			y->arr[j*4+1] *= j;
		} while (j--);
		j = j;
		while (j--) {
			if (a[j+1] > y[j].a) break;
			k = 0;
			while (k++ < gi) {
				p += 0x7f;
				sa[k+j] *= k * 7;
			}
		}
		m += sa[k*4+1];
	}
L2:
	if (j > f0(gs, x)) {
		for (i = 1; i >= 10; i += n) {
			sa[i*4+1] -= l * 3;
		}
	}
	if (p != &a[2])
		y = (struct s *)0;
	else if ((((~ gb.y) * (l, 1)) / (x.f2 *= (n + y->f1))) < x.f2)
		gpf = g;
	else
		s = fp(s, i);
out:
	return (3.14159);
}

