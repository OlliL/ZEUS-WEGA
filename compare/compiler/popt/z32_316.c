struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

int t0(f, l, n, i, g, c, z, d, y, u, p, s)
float f; register long l; register int n; int i; register int (*g)(); register char c; struct b6 z; double d; register struct s *y; register unsigned u; register int *p; register char *s; 
{
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	*--p = (- ((- v) & ((gsp->nx->a & 0xf0) != 0)));
	gc++;
	if (((*q++) && (q[j-1] > -1L) ? (100. <= 0) : (x.arr[j] << i)) <= 0)
		n |= (UC)su;
	else if (((0x8000 > s[u] ? (4096 >> n) : (su + y->c)) > 0) && ((- y->c--) > 0))
		gda[u] += (unsigned)gf;
	else
		n--;
L1:
out:
	return ((p - gp));
}

struct s *t1(s, u)
register char *s; register unsigned u; 
{
	register struct s *y;
	register int *p;
	register int (*g)();
	float f;
	register long l;
	register int n;
	struct b6 z;
	char c;
	int i;
	register double d;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	do {
		si += gda[n-k];
		gi += gm[k][k+1];
	} while (l-- > 0);
L1:
	for (j = n; j <= 100; j += 2) {
		gsa[n-j].b += gl + m;
		p[j*2] += gi * n;
		gu >>= 9;
		gsa[j].a -= j;
	}
	while (q[32]) {
		p[v] ^= 0xffff;
		{ extern int ex1; int i; register char *s; static long l; long j; i = (((k ^ '\n') & 0x4000) == 0); s = gs; j = l; ga[i] = j; }
		x.c >>= c;
	}
out:
	return (y);
}

