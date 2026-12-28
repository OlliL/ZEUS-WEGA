struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v1542 = '\177', v1542b[3] = { 1, 2, 3 }; short v1542s = -5;
static struct { int a : 4, b : 5, : 0, c : 2; } v5931 = { 1, 2, 3 };

struct s *t0(i, s, f)
register int i; register char *s; float f; 
{
	register int (*g)();
	register double d;
	unsigned u;
	register char c;
	struct b6 z;
	register int *p;
	int n;
	long l;
	register struct s *y;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	switch ((((w.ul <= 2L) - (5 ^ 10)) & 0xffff0000L)) {
	case 9:
		do {
			sta[y->f2].ti %= ((ga[u] >>= 32767) << 16);
			if (gs[k+n] == 0) break;
		} while (k--);
	case 11:
		switch ((long)v) {
		case 77:
			if (v > 256) goto L2;
			break;
		case 1000:
			while (*s == 0) {
				if (p) goto L1;
			}
			break;
		case 300:
			(*g)(3, "str", x);
		case 4:
			break;
		case 5:
			if (((512 << 4) & 0x100) != 0) goto out;
		case 32000:
			break;
		}
	default:
		do {
			if (y[i*5+j].a < gs[i*4+1]) break;
			y->arr[3*i] = i * 12;
			la[i*5+j] -= gi * n;
			gla[i+1] -= l * 3;
		} while (--n);
	}
L1:
	for (k = n; k > n; k--) {
		gda[k] = gsa[3*k].b + n;
		gla[k] = ((y->f2 > 0xff) && (!i) ? sizeof(long) : ((gsa[0].a >> 4) | (si - 1000)));
		m = ((*q++) + (guc *= (si >= p[1] ? 100 : x.f2)));
	}
L2:
	i |= ((5 == h ? (gi | 32767) : (-17 | 255)) * 0xffff);
	gb.y /= gb.y;
out:
	;
}

static t1(f, l, c, y, d)
float f; register long l; char c; struct s *y; register double d; 
{
	int i;
	struct b6 z;
	unsigned u;
	int (*g)();
	int *p;
	register int n;
	register char *s;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if (((short)*q++ >> (-1)) < 0) goto L1;
	while (p != &a[2]) {
		j++;
		gl--;
	}
L2:
L1:
	k = gi;
	while (*p++ != k) {
		gsa[k+j].b -= y[k-1].a + n;
		x.a <<= (((!i ? c : 'a') >> 15) & 2);
	}
out:
	return (i);
}

