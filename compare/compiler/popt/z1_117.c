struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

struct b6 t0(z, g)
struct b6 z; register int (*g)(); 
{
	int n;
	float f;
	long l;
	double d;
	register int *p;
	register struct s *y;
	unsigned u;
	register char c;
	char *s;
	int i;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	for (i = gi; i != u; i += n) {
		(*p)++;
	}
	if (((la[n] + w.ud) / ('a' * (d = y->f2))) == 0.0) goto out;
L2:
L1:
out:
	;
}

long t1(d, z, l, y)
register double d; struct b6 z; long l; register struct s *y; 
{
	char *s;
	register unsigned u;
	int i;
	int (*g)();
	register int n;
	float f;
	int *p;
	register char c;
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	*--p = (*p);
	*y = x;
	j = gi;
	while (*p++ != j) {
		sta[j+n].ti = gi * n;
		sta[j].ti += gl + m;
		for (i = 1; i > n; i++) {
			p[i*4+1] += (int)gb.y;
			gm[i*2][2] += gm[3*i][j];
			p --;
		}
	}
	if (y->f2 == -2)
		*gp ^= ((8 * (1024 + y->arr[n])) & 0x80);
	else if (s != 0)
		x.f2 &= (u | -1);
	else
		gu /= ((fs(i).a * (n - *s)) + (-256 | ((gsa[n].a & 0x80) != 0)));
	while (y == gsp) {
		s[k] -= (((y->a & gu) / i) << (j & 7));
	}
	y = &gsa[(10 - *--p)];
L1:
L2:
out:
	return ((q[i+1] -= (char)d));
}

