struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

int t0(l, y, u, n, z, s)
long l; register struct s *y; unsigned u; register int n; struct b6 z; char * ; 
{
	register int (*g)();
	int i;
	char c;
	register double d;
	register int *p;
	float f;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
	if ((w.ui <<= 16) <= stv) {
		if (y->c == 0177) {
			gsa[2].b -= (j--, (w.ul >>= (-1L & 'a')));
			while ('\0' == w.uc[sizeof(long)]) {
				switch ((long)sc[0x7f]) {
				case 'b':
					v /= gss.f2;
					break;
				case 'x':
				}
				p = gp;
			}
			gss.f2 |= (--u * 8);
			x = i ? gsss: *y;
		}
	}
	else {
		gsa[(*s %= *p)] = gss;
		e -= (((3 - -1) - (x.arr[j-1] * 15)) - ((stv * x.dd) / (ga[i] < 32 ? .5 : 1.0)));
		if (((1024 ? (*p ^ j) : gsp->nx->a)) || (gda[u])) {
			return;
		}
	}
L2:
	j *= (x.c & 4);
out:
	return (((c < 0x7f ? gb.y : (y->a * -2)) >> 7));
}

