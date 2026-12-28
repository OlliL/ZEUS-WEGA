struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v8544 = 1e10; float v8544f = 1e10;

char t0(y, l, p, c, n, f, u, z, s, g, d)
register struct s *y; register long l; register int *p; register char c; register int n; float f; unsigned u; struct b6 z; char *s; register int (*g)(); register double d; 
{
	register int i;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
	if (((UC)da[0] << 31) < 0) {
		if (((*gp - (15 < 0)) - ((-8 << 31) ^ (s[n]))) != 0) return;
	}
	if (x.b != 0L)
		(*p)--;
	else if ((((x.f2) * -2) == ((guu.ui |= *p++) * gi)) && ((p == 0) || (!(p[1] < si))))
		p -= 2;
	else
		gf -= da[(*gpf)(0L)];
L2:
out:
	;
}

unsigned t1(c, p, y, n, d, s, f, u, g, i, l, z)
char c; int *p; struct s *y; register int n; register double d; register char *s; float f; register unsigned u; int (*g)(); register int i; long l; struct b6 z; 
{
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if (!(((gu += gu)) && (!(y->dd <= 0.0)))) {
		y->f2 = gu;
		if ((gu >= ((u & 1) * (- u))) || ((gd <= 1.5) && ((l) || (!i))))
			guc <<= (gm[*p++][k] ^ i);
		else if (*q++ != 4L)
			v = v;
		else
			y->b++;
		if (((! (-2.0 ? sc[u] : p[1])) ^ *gp)) return;
	}
	for (p = ga; p < &sa[10]; p++) {
		u += gsa[j+n].a;
		gm[(char)j][j] += 0;
	}
L1:
L2:
out:
	return (((s[k+2] != 0) + sta[i-1].ti));
}

