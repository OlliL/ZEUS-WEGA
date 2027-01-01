struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
typedef struct v7584 { struct v7584 *l, *r; } Nv7584, *Pv7584; Pv7584 rv7584;
int (*v7838[])() = { f0, 0 };

char *t0()
{
	struct b6 z;
	float f;
	int *p;
	char *s;
	register int n;
	int i;
	unsigned u;
	double d;
	register int (*g)();
	char c;
	long l;
	struct s *y;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L2:
	for (j = -5; j >= n; j--) {
		y->arr[j*5+i] = gl + m;
	}
	return;
	gd = da[k+2];
L1:
out:
	;
}

