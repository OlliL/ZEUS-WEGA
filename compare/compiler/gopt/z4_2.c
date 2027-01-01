struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v414 { Ev414, Fv414 = 5, Hv414 } v414v = Fv414;

unsigned t0(n, g, f, z, u, y)
register int n; int (*g)(); float f; struct b6 z; unsigned u; register struct s *y; 
{
	register char *s;
	int *p;
	double d;
	register char c;
	register long l;
	int i;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	for (i = gi; i < n - 1; i += n) {
		la[i+j] += i;
		gsa[i-1].b = gl + m;
	}
	while (((gsa[j].b & 1) != 0) >= 65535L) {
		{  int i; register char *s; static long l; long j; i = w.ui; s = gs; j = l; *s++ = i; }
		while (((x.f1 >> 7) + guc) < 0) {
			f0(3, 2L, x, s);
			switch (u) {
			case 20:
				while ((((double)stv == 3.14159) || (!(u != 0))) || (((*s == 0) || (v < gu)) || ((*s++ <= 0) || (32767 < 17)))) {
					v &= (v ^ (gu >> i));
					m /= *q++;
				}
				break;
			case 10:
				gd = ((4096 ^ 0177) < (gi ^ 31) ? w.ui : (q[j-1] ? ((stv & 1) != 0) : (f, n)));
				break;
			default:
				if (y->a < 7)
					gd = ((gda[2]) || (y->f1 >= 100) ? (fu() | 0) : ((0 * i) - sizeof(long)));
				else if ((((v & sta[3].ti) & 0x8000) * 255) < 0)
					gl &= (unsigned)gs[h];
				else
					j |= (sizeof(struct s) * (gb.y *= (!i)));
			}
			y->arr[((v /= -8) * 0xffff)] &= (*gpf)(1.5, p);
		}
	}
L1:
out:
	return (((-2) + gu));
}

static t1(u, g, n, s, z, p)
unsigned u; register int (*g)(); int n; char *s; struct b6 z; int *p; 
{
	register double d;
	char c;
	float f;
	long l;
	register int i;
	struct s *y;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	do {
		y->dd = si;
		if (y->arr[k*5+j] < gsa[k].a) continue;
		gla[-k] -= gl + m;
	} while (k--);
L2:
L1:
	k = n;
	while (k--) {
		do {
			gsa[k*5+j].a = l * 3;
		} while (l-- > 0);
		if (ga[k*4+1] < sta[-k].ti) break;
		gla[k+1] = gm[k*2][j] + n;
	}
out:
	return ((gc & 0xff));
}

