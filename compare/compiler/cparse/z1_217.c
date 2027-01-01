struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v1165 = 1000, *v1165p = &v1165;
char *v5707[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

int t0(y, n, s, p, z, f, u, i, c, d)
struct s *y; register int n; char *s; register int *p; struct b6 z; float f; register unsigned u; register int i; register char c; register double d; 
{
	register long l;
	register int (*g)();
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	if (((-gf) == 0 ? gc : la[u]--) != m--)
		p --;
	else if ((((ca[n] ^ *s) & 100) + sta[5].tc) != 0)
		p --;
	else
		y->dd -= da[(u %= su)];
L1:
out:
	return (sa[(64)]);
}

struct b6 t1(i, u, c, p, y, l, f, g, d, s, z)
int i; unsigned u; char c; register int *p; register struct s *y; register long l; float f; int (*g)(); register double d; char *s; struct b6 z; 
{
	register int n;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	return;
L2:
	gd *= gb.y;
	while (sizeof(long) == 0) {
		do {
			k %= ++j;
			si += gla[i*2];
			gm[i+j][j] -= 0;
		} while (l-- > 0);
	}
	j = -5;
	while (j < gi) {
		k = gi;
		while (k--) {
			x.arr[17] ^= ((ga[3] + (- 100)) - 100);
			gla[(unsigned)k] -= ('\n', 10L);
			k = 0;
			while (*p++ != k) {
				a[k<<1] += ca[k*2];
				for (p = sa; p < &ga[5]; p++) {
					sta[k*n].ti += gl + m;
				}
				d += gs[k<<1];
			}
			gm[k][k] += gi * n;
		}
		if (gsa[-j].a < n) break;
	}
out:
	;
}

