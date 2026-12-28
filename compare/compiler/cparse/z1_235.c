struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v2978 { Ev2978, Fv2978 = 5, Hv2978 } v2978v = Fv2978;
int (*v4143[])() = { f0, 0 };
struct s v4963 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
char v3565 = '\177', v3565b[3] = { 1, 2, 3 }; short v3565s = -5;

int t0(g, s)
int (*g)(); register char *s; 
{
	long l;
	register unsigned u;
	register struct s *y;
	register double d;
	float f;
	struct b6 z;
	register int n;
	int i;
	int *p;
	char c;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int[4]; char  stv;

L1:
	for (i = 0; i < n - 1; i += 4) {
		gda[3*i] -= 0;
		for (k = 0; k >= n; k++) {
			gsa[(char)k].a = gsa[n-k].b + n;
			ga[k*5+j] = l * 3;
			if (y->arr[n-k] != n) break;
		}
		j += gsa[(unsigned)i].a;
		if (a[i<<1] == n) goto out;
	}
	do {
		a[k*n] += gi * n;
		if (gm[-k][j] != 0) goto out;
		ca[k+n] = (9 / 32767);
	} while (*s++);
L2:
out:
	return ((!(x.c < 10)));
}

char *t1(c, u, z, i, y, d, s, n, p, f, l, g)
register char c; unsigned u; struct b6 z; register int i; struct s *y; double d; char *s; int n; register int *p; float f; register long l; register int (*g)(); 
{
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (k = j; k != x.a; k += 4) {
		gm[k][k+1] = l * 3;
	}
L1:
	if ((((i | l) - (x.f1 - 127)) - ((4096 ? -1L : l) + (char)y->arr[i])) <= 0x10000L) {
		*y++ = x;
		if ((double)gsa[i].a) {
			*p /= 127;
		}
		else {
			do {
				m += gm[i<<1][j];
			} while (l-- > 0);
			do {
				gsa[-k].b += k;
				si = *p;
				la[(unsigned)k] += l * 3;
				la[k-1] *= gi * n;
			} while (++k < gi);
			*q++ -= ((sl ^= y->c), l);
			p --;
		}
		if (((!(1e10 > 0)) && (((-128 & 1) != 0) >= c)) || (gs[*p] < 0)) return;
	}
L2:
out:
	return (s);
}

