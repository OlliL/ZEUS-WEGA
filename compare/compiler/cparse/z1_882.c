struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned  unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
typedef struct v3068 { struct v3068 *l, *r; } Nv3068, *Pv3068; Pv3068 rv3068;
static struct { int a : 4, b : 5, : 0, c : 2; } v4953 = { 1, 2, 3 };

struct s *t0(y, i, z, c)
register struct s *y; int i; struct b6 z; register char c; 
{
	char *s;
	double d;
	long l;
	float f;
	unsigned u;
	int n;
	register int (*g)();
	int *p;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	c++;
	while (*s == 0) {
		return;
	}
	guu.ui <<= ((l) && (gsa[i+1].b) ? w.ui : sizeof(struct s));
L2:
L1:
	j = 100;
	while (j < 100) {
		gla[j] += sa[j*n];
		a[j<<1] *= (y->a ? 128 : v);
		sa[sta[3].ti] |= (((gda[j] ? 17 : 0xff) * -128) << 2);
		la[j*2] += gi * n;
	}
out:
	;
}

