struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v8685 = 2;
int v5878 = 10;
enum v8944 { Ev8944, Fv8944 = 5, Hv8944 } v8944v = Fv8944;

static t0(d, s, l, n, f, g, i, y, u)
double d; char *s; long l; int n; float f; int (*g)(); int i; register struct s *y; unsigned u; 
{
	char c;
	int *p;
	struct b6 z;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	(*g)((sta[i+1].ti | (32767 >> 8)), 1.5, 2L);
L1:
	if ((y == gsp) == (si %= ((y->a & 0x4000) == 0))) {
		if (!(((*q++ /= c) - (256L ^ -1L)))) return;
		gl++;
	}
	do {
		la[j-1] = sta[n-j].ti;
		gs[j] = l * 3;
		gda[j*2] = 0;
	} while (++j < n);
L2:
	while ((((x.f2 ? k : y->a) & 1000) << 9) < h) {
		for (k = 100; k >= gi; k++) {
			j = 100;
			while (j++ < n - 1) {
				sa[j] = j;
			}
			m += gsa[k*2].b;
		}
		if (((double)y->b != 0) || ((fu(1.5) <= 31) || ((!i) || (gda[c] > 0)))) goto out;
		s = gs + gb.y--;
	}
	return;
out:
	;
}

