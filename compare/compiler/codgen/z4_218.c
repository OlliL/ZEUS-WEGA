struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern unsigned long gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

unsigned t0(s)
char *s; 
{
	struct b6 z;
	long l;
	int (*g)();
	int n;
	double d;
	int *p;
	register struct s *y;
	register int i;
	float f;
	register unsigned u;
	char c;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (k = n; k >= n - 1; k++) {
		gi += gsa[k<<1].b;
		gm[k][2] *= la[k+n];
	}
L1:
L2:
	if ((((100 >> 9)) || ((s[u] < 64) || (127))) && (((l ? sc[c] : 31) * (p[1] /= gu)) >= -16)) {
		(*g)(p, gs, x, f);
		y->dd = (0xff * y->arr[2]);
		gb.y = (!(x.c > 512));
		for (i = 100; i != x.a; i += 2) {
			for (k = 0; k != u; k++) {
				gm[k][k*5+j] -= k * 3;
				sta[k*2].ti -= ga[(unsigned)k] + n;
				if (la[n-k] < n) continue;
				if (gm[k*2][2] == 5) continue;
			}
			gs[n-i] *= i * 12;
			l += gm[3*i][j];
		}
	}
out:
	;
}

