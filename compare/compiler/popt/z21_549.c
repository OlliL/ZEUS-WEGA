struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

unsigned t0(g, f)
register int (*g)(); float f; 
{
	register int i;
	unsigned u;
	char c;
	struct s *y;
	char *s;
	register int *p;
	long l;
	register int n;
	struct b6 z;
	register double d;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	{ extern int ex1; int i; register char *s; static long l; long j; i = guu.ui; s = gs; j = l; *s++ = i; }
L1:
L2:
	n ^= ((unsigned)x.dd / ((0xff00 ? 4096 : *p++) >> (-1)));
	k = 0;
	while (k++ < gi) {
		gm[3*k][j] *= k * 12;
		*--p = (long)p[2];
		if (p[k*4+1] < 5) continue;
	}
out:
	return (((((u & 0x4000) == 0) & 0x8000) ^ 16));
}

struct b6 t1(f, l, u, p, n)
float f; register long l; register unsigned u; register int *p; register int n; 
{
	char c;
	int i;
	struct b6 z;
	double d;
	register int (*g)();
	struct s *y;
	char *s;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	{ extern int ex1; int i; register char *s; static long l; long j; i = (gsp->nx->a &= gss.f2); s = gs; j = l; ga[i] = j; }
L2:
	do {
		gm[k][k] = 0;
		if (y->arr[-k] > n) continue;
		gsa[n-k].b *= k * 12;
		gla[k+j] = gl + m;
	} while (l-- > 0);
	if (c) goto L2;
	if (((short)x.b != (0 == 0177) ? 512 : *--p) == ga[3]) {
		if (((i <= 0) || (x.f2 > 0) ? ((*q & 0x4000) == 0) : ((gss.f2 ^ y->c) * (gf != gd))) < 0xffff0000L) {
			if (gsa[p[1]].a > (int)gda[0xffffL])
				gsa[3].a = ((y->f2 & 0x80) != 0);
			else if ((v % 1) > 2)
				x.arr[u] = (j &= ((16 - 0xff00) % (u * v)));
			else
				v -= (x.f2 * 10);
		}
		x.a = (*p++ - *p++);
		if ((!(a[j] <= x.arr[c])) || ((4096 != 0 ? u : *s) <= 0)) {
			return;
		}
		else {
			while ((y == gsp) && (((gf = 32767) / gda[u]))) {
				if (fd(3) != 1e10)
					p += (y->c * p[3]);
				else if (m >= 0)
					gi--;
				else
					x.arr[y->a] = i++;
				p ++;
				if ((p) || ((3.14159 / (100. - f)) > 3.14159)) {
					f++;
					w = guu;
				}
			}
			while (('\0' == 0) || ((gf < 0))) {
				i = 0;
				while (i++ < gi) {
					if (gsa[i*2].b == p[i*2]) continue;
					*gp -= ((*s++ <= 512) + ((ga[2] & 7) * (gsa[j-1].a & 4096)));
					x.dd = 0.0;
				}
				for (j = 1; j <= u; j += 2) {
					y->b |= y->b++;
				}
			}
		}
	}
	else {
		if (y->dd <= -2.0) {
			p[1] -= (UC)w.uc[0x10000L];
			return;
		}
		f++;
	}
L1:
out:
	return (gb);
}

