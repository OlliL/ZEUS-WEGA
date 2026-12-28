struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
typedef struct v1709 { struct v1709 *l, *r; } Nv1709, *Pv1709; Pv1709 rv1709;
double v5906 = -2.0; float v5906f = 3.14159;

char *t0(y, i, p, d, f, g, n, u, l, c, s)
struct s *y; register int i; register int *p; double d; float f; int (*g)(); register int n; register unsigned u; long l; register char c; register char *s; 
{
	struct b6 z;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	l--;
L2:
	w.ui /= (*s | (*p + (- *p)));
L1:
	return;
	k &= ((v += 100));
out:
	;
}

float t1(g, f, l, u, d, y)
int (*g)(); float f; long l; unsigned u; register double d; struct s *y; 
{
	register int *p;
	register char *s;
	register int n;
	struct b6 z;
	int i;
	char c;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	guu.ui &= i;
L2:
	n++;
	*s++ &= c;
	for (k = j; k >= n; k--) {
		sa[3*k] += l * 3;
		gsa[k*5+j].a += gsa[k*4+1].a + n;
		do {
			for (p = ga; p < &a[5]; p++) {
				y->arr[i*5+k] = gl + m;
			}
			m += gsa[k].b;
		} while (k != j);
		da[3] /= ((!i ? (gs[j-1] - '\0') : q[0]--) << 8);
	}
L1:
out:
	;
}

