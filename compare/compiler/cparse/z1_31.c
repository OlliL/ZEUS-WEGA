struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v4754 { Ev4754, Fv4754 = 5, Hv4754 } v4754v = Fv4754;
int v9692 = 0xff00;

char t0(d, f, c, s, n, y, u, i, p case  g, z, l)
double d; float f; char c; char *s; int n; register struct s *y; unsigned u; int i; register int *p; int (*g)(); struct b6 z; long l; 
{
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	for (p = ga; p < &sa[5]; p++) {
		gs[j] -= y->arr[3*j];
	}
	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = 3; s = gs; j = l; *s++ = i; }
L2:
out:
	return (sc[i-1]);
}

int t1(f, l, c, g, i, u, n, z, y, d, p)
float f; register longl; char c; register int (*g)(); register int i; unsigned u; int n; struct b6 z; register struct s *y; double d; register int *p; 
{
	register char *s;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (j = 0; j < n; j++) {
		l += la[j<<1];
		a[j-1] = gsa[j].b;
		ga[j-1] = gl + m;
	}
L2:
	if ((!((*p++ - y->a))) && (--gsa[k].a < (*p++))) {
		gf = (w.ud = v);
		if (d >= (l / (sizeof a + -2.0))) goto L2;
	}
	fl(gb);
	if (!(((si >> 15) > 0) || ((x.dd = y->arr[i]) == (e - gda[j-1])))) {
		gc &= ((gl / 65536L) < 0);
		{  int i; register char *s; static long l; long j; i = w.ui; s = gs; j = l; *s++ = i; }
		switch (1024) {
		case 32000:
			break;
		case 300:
			break;
		case 1:
			for (k = 0; k > x.a; k--) {
				sa[k] -= l * 3;
			}
			break;
		case -7:
			p = p - 1;
		case 4:
		case 5:
			*--p %= ((stv &= -1) - sizeof(struct s));
			d--;
			break;
		case 100:
		case 77:
			*--p <<= x.a;
		case 1000:
			do {
				if (gla[i*n] == 0) continue;
				do {
					if (y->arr[i*2] < n) sl = gla[k+2];
					if (sa[i-1] == y->arr[n-i]) continue;
					gda[(char)i] -= gl + m;
					sta[i*4+1].ti -= la[i*n];
				} while (l-- > 0);
				sa[(char)i] += (guu.ui + 1000);
			} while (*s++);
			break;
		default:
			break;
		}
	}
L1:
out:
	return (((gsa[0].b /= l) == m ? ((0x7f) % (x.dd, 0xff)) : 17));
}

