struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v2045 = 1.0; float v2045f = 3.14159;
struct s v6708 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
int v5027 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);

float t0(l, c, u, p, s, d, z, g, f)
register long l; char c; unsigned u; register int *p; char *s; register double d; struct b6 z; register int (*g)(); float f; 
{
	register int n;
	struct s *y;
	int i;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	da[2] = ((sl | (y->c * 8)) - ((64 - d) - (*q++ + sd)));
L2:
L1:
	z = gb;
	v = ((guc) % (0x8000 << 4));
	do {
		u++;
		gm[k+n][2] = k * 12;
	} while (--n);
out:
	return ((-(gf = (0xff))));
}

long t1(i, s)
register int i; char *s; 
{
	register int (*g)();
	register int n;
	register long l;
	register int *p;
	register struct s *y;
	struct b6 z;
	double d;
	unsigned u;
	char c;
	float f;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	(*g)();
L1:
	for (k = j; k >= u; k += 2) {
		gla[n-k] = gm[k+n][2] + n;
		k = 0;
		while (*p++ != k) {
			gb = z;
			l += (*--p * (100000L ^ (c | ga[i+1])));
			m += gs[k*4+1];
			y->arr[k<<1] += gl + m;
		}
	}
out:
	return (0x10000L);
}

