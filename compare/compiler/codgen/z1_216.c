struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v350 = '\177', v350b[3] = { 1, 2, 3 }; short v350s = -5;
int v1694 = 5;

struct b6 t0(c, f, z, g, u, l, n, i, d, y)
register char c; float f; struct b6 z; int (*g)(); unsigned u; long l; int n; register int i; double d; register struct s *y; 
{
	register int *p;
	char *s;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (++su == 0) {
		if (gi-- > 5) {
			if ((((sc[u] ^ 4), (*gp - 0x7f)) != 0) || (((*q) - sc[i+1]) > 0)) return;
		}
		else {
			return;
			if (((~ (-17 & su)), ((- 7) & -128)) >= 128) return;
			gb = fb(i);
		}
		for (p = ga; p < &sa[5]; p++) {
			y->arr[i-1] = l * 3;
			if (gm[(char)i][j] == la[i*5+j]) goto out;
			si += gs[3*i];
			gm[i*4+1][2] = l * 3;
		}
	}
	else {
		y->a >>= x.a;
	}
L1:
L2:
out:
	return (gb);
}

static t1(d, u, i, s, c)
register double d; unsigned u; register int i; char *s; char c; 
{
	int (*g)();
	register long l;
	struct b6 z;
	register int *p;
	register struct s *y;
	register int n;
	float f;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L2:
	if (((sc[i] <<= (0x8000 != 17)) >> 1) <= 0) {
		i += -17;
	}
	else {
		while (((w.ud, (u >> 2)) > 0) && ((w.ui-- * (0xff00, *p)) <= h)) {
			if ((((4 | *s) & (4096 + 0)) & u--) != ((65535L >= 0x10000L ? (7 | 100) : h), ((y->a), 2))) {
				p -= 2;
				*s++ ^= ((16 >> 4) <= (x.f2 >> 24));
				*s++ |= guc;
			}
			else {
				sa[n] = (x.arr[3] -= (9 != 0 ? v : (i ? v : 8)));
			}
			p += (((1 & 1) != 0) | 0xff00);
			if (y == gsp)
				gb = z;
			else if (!(((u < 0) * (-128 ^ ca[0])) < 0))
				a[3] /= (ga[3] >>= 17);
			else
				gl--;
		}
		switch ((--v % 32)) {
		case 4:
			w = guu;
			break;
		case 2:
			i++;
		case 9:
		case 5:
			while ((127 * 0xff) >= 0) {
				p -= 2;
				ga[(unsigned)u] = (n * c);
				gla[v] >>= ((k > 17 ? (255 ^ x.f1) : (gb.y > 15)) - x.c);
				*gp = a[(y - gsa)];
			}
			break;
		default:
			while (((guu.ui /= sta[i].ti) < 0) || (x.c-- < 0)) {
				w.ui = *p;
				return;
			}
		}
		p[j] -= ((gsa[0x7fff].a & 0xf0) == 0);
		u = (short)gu;
	}
	if (0xff00 >= gsp->nx->a) {
		y->f2 &= (31 % (long)gl);
	}
	else {
		do {
			gm[k][k] = gi * n;
		} while (++k < gi);
		return;
	}
L1:
out:
	return ((~ (UC)y->dd));
}

