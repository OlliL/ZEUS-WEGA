struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

unsigned t0(l, u)
register long l; unsigned u; 
{
	float f;
	register int (*g)();
	register double d;
	char c;
	int n;
	register char *s;
	struct s *y;
	struct b6 z;
	register int i;
	int *p;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	while ((256 * -8) != 0) {
		p --;
		*q++ %= m;
		while (( for c + (j-- * 256))) {
			if ((da[n] = ((gla[k+2] ^= m) - 65536L)) < (double)w.uc[gu]) goto L2;
			for (j = 1; j < n; j++) {
				gm[k][j-1] -= l * 3;
				gm[k][j+1] -= j;
				ca[(char)j] -= ca[j*2];
				gs[3*j] = gsa[j*2].b + n;
			}
		}
		{ extern int ex1; int i; register char *s; static long l; long j; i = x.a; s = gs; j = l; ga[i] = j; }
	}
L1:
L2:
	m = (((j <<= 4096) >> (-1)), fs(i).a);
	i--;
	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = ((*s) >> 3); s = gs; j = l; l++; }
out:
	return (((i >>= (su, '\n')) - (*p++ | (sta[1].tc / y->f2))));
}

