struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char *v6557[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
static struct { int a : 4, b : 5, : 0, c : 2; } v9435 = { 1, 2, 3 };

double t0(g, s, d, u, y)
register int (*g)(); register char *s; double d; unsigned u; register struct s *y; 
{
	int n;
	register long l;
	register int *p;
	struct b6 z;
	char c;
	float f;
	int i;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L1:
	while (((x.arr[2] | 8) & 0x100)) {
		while (((c >= 1) && (!(gsa[c].b))) || (x.f1)) {
			d = (x.dd = gu);
			n--;
		}
		if (4 == 0) {
			x.b += ((y->dd / (sd = y->a)), (m ^ fl(2L, .5, s)));
			switch ((long)v) {
			case 'c':
				j = j;
				gb = z;
			case 'x':
				k /= (x.f1 + ((y->a - p[j]) << 15));
				gsp->nx->a >>= (x.f1);
				break;
			case 'b':
				i = f0(2L, (++i & 0x100));
			case 'a':
			default:
				if ((((sta[k].ti > 128) || (gd == 100.)) || (++gs[k] != -2)) && ((u |= ((y->arr[2] & 0xf0) != 0)))) {
					*s++ &= (sc[*gp] - ((0 & 0x4000) == 0));
					gc ^= (sa[0xff] * s[j]);
				}
				else {
					stv *= (*g)(x, 2L, gb, 1.5);
				}
			}
		}
	}
L2:
out:
	return (fd(s, p));
}

