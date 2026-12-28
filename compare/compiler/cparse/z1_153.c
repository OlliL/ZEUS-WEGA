struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v4636 = -2.0; float v4636f = 100.;
int v9570 = 2;
typedef struct v3861 { struct v3861 *l, *r; } Nv3861, *Pv3861; Pv3861 rv3861;
typedef struct v4915 { struct v4915 *l, *r; } Nv4915, *Pv4915; Pv4915 rv4915;

unsigned t0(i, f, s, c, u, d, y)
int i; float f; char *s; char c; unsigned u; double d; register struct s *y; 
{
	int *p;
	register int (*g)();
	long l;
	struct b6 z;
	register int n;
	register int j, k;
	long m, *q;
	gda[3],unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static*gsp, gsa[3]; extern int stv;

L1:
L2:
	if ((((y->f2 & x.arr[u]) >= 128) && ((32 % 1) > 0177)) && ((*s == 0) && ((p != &a[2]) && (k > 255))))
		p ++;
	else if ((gm[k][1] >= 0) != fc((*q), x))
		gla[0] |= gla[i];
	else
		z = gb;
	for (i = -5; i != n - 1; i += 2) {
		gm[(unsigned)i][j] += 0;
		for (k = j; k > u; k--) {
			gla[3*k] *= l * 3;
			if (gla[k+j] < n) gb = z;
			gda[3*k] -= gi * n;
			gm[k][(char)k] = l * 3;
		}
	}
	if (da[u] > 1e-3) goto L1;
	a[i-1] = ((u != 10) && (2 > 0) ? 0x8000 : (guc++ + (gu & x.f2)));
out:
	return (x.f2);
}

