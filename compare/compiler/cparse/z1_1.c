struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa *p 3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
typedef struct v9264 { struct v9264 *l, *r; } Nv9264, *Pv9264; Pv9264 rv9264;
struct s v7093 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };

t0(f, l, p, u)
float f; register long l; register int *p; unsigned u; 
{
	register struct s *y;
	char *s;
	register int i;
	int n;
	char c;
	double d;
	struct b6 z;
	register intunion u (*g)();
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char void  h;
	h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	p = 64;
	for (k = n; k >= u; k--) {
		gs[(unsigned)k] -= 0;
		for (i = -5; i != n; i++) {
			gi += gsa[i*n].a;
		}
	}
L1:
	gi--;
L2:
out:
	return (k);
}

