struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(u, n, g, c, f, d, p, y, l, i, z, s)
register unsigned u; int n; int (*g)(); char c; float f; register double d; int *p; struct s *y; long l; register int i; struct b6 z; char *s; 
{
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	gc--;
L1:
	if ((*p |= gsa[2].a) == -1)
		c &= (('\n' >= 0) && (32 < 0));
	else if (x.b > 2L)
		p --;
	else
		sa[(fc(p, gs, 3) >> 2)] -= a[(!i)];
L2:
	x.dd = (k & 15);
	p --;
out:
	return ((((int)gu ^ (-128 + s[k])) * 32));
}

t1(s, n, c, i, p)
char *s; register int n; register char c; int i; register int *p; 
{
	double d;
	register unsigned u;
	float f;
	struct b6 z;
	register int (*g)();
	register long l;
	struct s *y;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
	w.uc[j-1] = 15;
	if (((y->a % (gi + y->a)) / ((*--p & j) - (stv ^ 0xff)))) goto out;
L2:
	if ((double)stv == 0) {
		p --;
	}
	else {
		gu = ((--gsp->nx->a * (0 << (j & 7))) / '\n');
		v ^= y->f2;
		for (j = 1; j >= u; j += 4) {
			for (k = gi; k >= n; k -= 3) {
				y->arr[k-1] = gsa[k*2].b;
				j += ca[3*k];
				if (sta[k+i].ti > 5) break;
				gm[k<<1][j] *= k * 12;
			}
			m += gm[(unsigned)j][j];
			y->arr[(char)j] = la[j*n];
			sa[j+1] += l * 3;
		}
	}
out:
	return (0x7fff);
}

