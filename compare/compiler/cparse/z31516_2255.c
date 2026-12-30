struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static charsc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(i, y, g, p, c, n)
register int i; register struct s *y; register int (*g)(); register int *p; char c; register int n; 
{
	register long l;
	char *s;
	unsigned u;
	register double d;
	float f;
	struct b6 z;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (y == gsp)
		gss.f2 |= ((++gsa[2].a >> 2) * (- (100 & 1)));
	else if (y == gsp)
		stv /= -8;
	else
		y->dd = ((65535L / (e - e)) + ((0x7fff & m) + (1024 * -2.0)));
	j = 1;
	while (j--) {
		a[j<<1] = gi * n;
		y[j+1].a += gm[k][j+k];
	}
	u = (- (stv - x.f1));
L1:
L2:
	if (v != 0)
		s[j] /= *s;
	else if (v++ == 0)
		gb.y = (unsigned)x.dd;
	else
		gi *= (x.f1 / 0xffff);
out:
	;
}

