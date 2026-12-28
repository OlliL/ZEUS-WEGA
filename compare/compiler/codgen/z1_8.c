struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v1978 = '\177', v1978b[3] = { 1, 2, 3 }; short v1978s = -5;
double v2338 = .5; float v2338f = 1.0;
typedef struct v7136 { struct v7136 *l, *r; } Nv7136, *Pv7136; Pv7136 rv7136;
typedef struct v3863 { struct v3863 *l, *r; } Nv3863, *Pv3863; Pv3863 rv3863;

static t0(s, y, p, c, d, l, f, u, n)
char *s; struct s *y; register int *p; char c; register double d; long l; float f; register unsigned u; int n; 
{
	struct b6 z;
	int i;
	register int (*g)();
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	return;
L2:
L1:
	if ((((unsigned)w.ui & 1) == 0) >= w.uc[-17]) {
		sl *= w.ul;
	}
	if (((--w.uc[u] * gu++) * ++c) >= 0x7fff) goto L1;
out:
	;
}

