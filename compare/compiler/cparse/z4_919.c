struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd;struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0() :  extern UC guc; extern struct s gss, *gsp, gsa, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct  st1, sta[5];

char t0(z, i, l, d, f, p, c, u, g, n, y)
struct b6 z; int i; register long l; register double d; float f; register int *p; char c; register unsigned u; int (*g)(); register int n; struct s *y; 
{
	register char *s;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	w.ud -= l;
	x.f2 = (su & 0177);
L1:
	*q++ <<= 65535L;
	p ++;
L2:
out:
	return (((-65536L * 65535L) == 0x7fffffffL ? (*s++ ^= --v) : x.f2.f2));
}

