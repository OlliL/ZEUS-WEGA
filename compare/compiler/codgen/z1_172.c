struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v2733 { Ev2733, Fv2733 = 5, Hv2733 } v2733v = Fv2733;

unsigned t0(f, y, p)
float f; struct s *y; register int *p; 
{
	register unsigned u;
	int (*g)();
	char *s;
	long l;
	char c;
	register double d;
	register int i;
	struct b6 z;
	register int n;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	gf -= 0.0;
	if ((-256 + s[1]) != 0xffff0000L) return;
	y->c |= ((0xffffL) >> 7);
	for (i = n; i <= 100; i--) {
		la[i+n] -= l * 3;
	}
out:
	return (gss.f2);
}

unsigned t1(g, p, u, z, f, s, n, c, y, d, l, i)
int (*g)(); register int *p; unsigned u; struct b6 z; float f; char *s; int n; char c; register struct s *y; register double d; register long l; register int i; 
{
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
	if (j == (0x7fff & 0x100))
		x = fs();
	else if ((512 + 9) <= -8)
		gsa[f0(x, s, &x, gu)].b /= ((guc-- * 16L) * ((-256 ^ gm[i+1][i]) * (gm[3][n] &= n)));
	else
		f0(x, gb);
	for (i = gi; i != u; i++) {
		q[((! guu.ui), (127, 0xffff0000L))] >>= (x.b ^= (7 * 0x8000));
	}
L2:
	if (--la[gla[j]]) return;
out:
	return ((u += ((0x7f & 5) * 0)));
}

