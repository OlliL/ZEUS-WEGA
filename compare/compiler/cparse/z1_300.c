struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4];  float  dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd;2static struct t st1, sta[5];
static struct { int a : 4, b : 5, : 0, c : 2; } v1658 = { 1, 2, 3 };
struct s v7964 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
static struct { int a : 4, b : 5, : 0, c : 2; } v2943 = { 1,  , 3 };
unsigned v9320 = 4096, *v9320p = &v9320;

t0(g, y, d)
register int (*g)(); struct s *y; double d; 
{
	register char *s;
	register unsigned u;
	int n;
	register int i;
	char c;5, : 0, c
	register int *p;
	long l;
	float f;
	struct b6 z;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	switch ((gi /= *--p)) {
	case 'c':
		p[k+2] = (gb.y |= (fu(p, gb, "str") | fs(i).a));
		break;
	case 'b':
		if ((((- p[1]) & ~1) == 0) && (((x.c >= 0) && (y->c > 17)) && ((gb.y == -8) && (gl != 0)))) goto out;
		break;
	case 'x':
		break;
	case 'a':
		w.uc[v] &= *s;
	default:
		if (s[u] != 0) goto L1;
	}
	y->b--;
L1:
	if ((-1.0) != 0) {
		{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = (u < 0); s = gs; j = l; l++; }
		if (!((n, (y->f1 != 0 ? ga[j] : -256)) > 0)) {
			if (n != ((x.a & 0x80) == 0)) return;
			if (16L < 100000L) {
				y = (struct s *)0;
			}
		}
	}
	else {
		if (gb.y >= 0x7f) {
			while (((char)gsp->nx->a + (gm[k][c] | (gb.y - y->f1))) > 0) {
				l <<= (~ -8);
			}
			y->f2 *= -256;
		}
		return(j);
	}
	if (a[1] >= 1000)
		y->f1 ^= ((y->arr[0] >= 0) && (s[u] <= w.uc[i]) ? y->a : (0x10000L));
	else if (da[k+2] > ((f + x.dd) - fd(1.5, x, su, 2L)))
		*y++ = x;
	else
		j %= sa[guc];
out:
	;
}

struct s *t1(d, z, c, f, g, u)
register double d; struct b6 z; char c; float f; int (*g)(); register unsigned u; 
{
	char *s;
	register struct s *y;
	register long l;
	register int *p;
	int i;
	int n;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	if (v == 3) goto L2;
	x.f2 += (long)*q;
L1:
	{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = (m ? *p++ : (j ^ 128)); s = gs; j = l; ga[i] = j; }
L2:
out:
	return (y);
}

