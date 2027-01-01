struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(n, f, c, g, p, d, y, z, l, i, s, u)
int n; float f; register char c; register int (*g)(); int *p; double d; register struct s *y; struct b6 z; long l; int i; char *s; unsigned u; 
{
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	(*g)();
L1:
	if ((((gu + 8) < 0) || (gla[1] > (m | l))) && (((u > 0x7fff ? 8 : '\0') > 0) && (!(32767 == 0xffff)))) {
		if ((a[n] == 0) || (++gsp->nx->a > -17))
			n |= *p;
		else if (*s == 0)
			k <<= n;
		else
			x.arr[c] &= 0;
	}
L2:
	if (((p != &a[2] ? c : (*p++ + j)) & ((y->c >= 0) * a[3])) <= 0) return;
out:
	;
}

struct s *t1(l, g, c)
long l; int (*g)(); register char c; 
{
	int i;
	char *s;
	int n;
	struct b6 z;
	register struct s *y;
	int *p;
	register unsigned u;
	float f;
	register double d;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
L2:
	if (w.uc[0] > -256) {
		for (j = 100; j < gi; j += 2) {
			a[j] += l * 3;
			y[j+i].a = ca[j<<1];
			y[j-1].a -= gl + m;
			for (p = ga; p < &a[10]; p++) {
				p --;
			}
		}
		for (i = gi; i > 10; i += n) {
			gda[i+n] -= gla[(unsigned)i];
			gm[-i][2] = gi * n;
			if (gm[k][i] > y->arr[i]) continue;
			gm[i][j] = gl + m;
		}
	}
	else {
		while (!(w.ul < -1L)) {
			if ((!((128 == 0) >= 0)) || (((la[i] ^= gla[2]) - (s[j-1] * l)) == 1L))
				w.ul *= (++l ^ ((- x.a) + (unsigned)x.f2));
			else if ((((ca[i-1] / sc[i-1]) << (-1)), (ga[j] >>= (char)guc)) >= -256)
				j *= *p;
			else
				*q++ = (-1L >> 9);
			si = (*--p);
			p[1] *= (int)(&a[3] - p);
		}
		m = (*q >> n);
	}
out:
	return (y);
}

