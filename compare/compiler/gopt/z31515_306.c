struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

float t0(n, p, z, u, f, d, g, i, s, y, c)
int n; register int *p; struct b6 z; unsigned u; float f; double d; int (*g)(); int i; char *s; struct s *y; register char c; 
{
	register long l;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	while ((y->a ? (3.14159 * (y->dd / da[c])) : (fd(p, p) - (double)sc[u]))) {
		p[1] += k;
		y->b %= (2L ^ ((ga[j] * gb.y) | (100 == 0x7fff)));
		gb.y += ((gi-- & 2) * (j ^ (3 / gss.f2)));
		if ((((i | gss.f2) << 1) / 255) > 0) {
			c++;
		}
		else {
			if (!(*gp >= 0))
				stv &= (UC)j;
			else if (!(!(p == 0)))
				v ^= ((p[1] & (0x7f * *s++)) >> 3);
			else
				st1 = sta[i];
			if (p) {
				sc[k] -= (! ((u ^ h) / (x.f2 ^ 16)));
				continue;
				if (((('\n' << 31) | gm[c][3]) * (a[u] &= (c ^ n))) != 0) goto L2;
			}
			else {
				while ((((da[i+1] = -17) - (double)gl) * ((m >= 0 ? x.dd : 1e-3) - gda[c]))) {
					guc -= ((su % (gi & u)) & 2);
					gl ^= y->b;
				}
				s[j-1] = ((v ^= -128) < 0 ? si : (-2 == 0xff));
				if (p != &a[2]) {
					y->b++;
				}
				else {
					f = l;
					w.ui <<= *gp;
				}
			}
			i = f0(gs, x, 3, 3);
		}
	}
L1:
	for (k = gi; k > gi; k -= 3) {
		ca[n-k] = k * 7;
	}
out:
	return ((fl() / (double)x.f2));
}

