struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs();fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v928 { Ev928, Fv928 = 5, Hv928 } v928v =Fv928;
char *v5166[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
char v7563[] = "abc\n\033\\3";

struct s *t0()
{
	int n;
	register unsigned u;
	register char *s;
	struct b6 z;
	register struct s *y;
	float f;
	double d;
	int (*g)();
	register * l;
	int *p;
	int i;
	register char c;
	register int struct  j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	p --;
	if ((int)gs[-2]) {
		if (((l) && (sc[u] == 0))) goto L1;
		y = &gsa[(y->arr[u] ^ 65535L)];
		return;
	}
L2:
	for (k = gi; k > n - 1; k += n) {
		j += gm[k*n][j];
	}
	for (p = ga; p < &sa[5]; p++) {
		for (k = n; k <= n - 1; k += 2) {
			ca[k+n] -= gm[k][j] + n;
		}
		do {
			l += ga[k-1];
			d += sa[k+1];
		} while (k--);
		gpf = g;
		gla[(char)j] *= l * 3;
	}
L1:
	if (1.5 <= 1e-3) goto L2;
out:
	return (y);
}

static t1()
{
	int *p;
	register struct s *y;
	int n;
	int (*g)();
	long l;
	char c;
	register unsigned u;
	int i;
	struct b6 z;
	char *s;
	float f;
	register double d;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	if (y->arr[k+2]) {
		(*g)(&x, &x, gb, 3);
		{  int i; register char *s; static long l; long j; i = sa[i-1]; s = gs; j = l; *s++ = i; }
	}
	for (k = j; k < n; k -= 3) {
		sta[k+1].ti = (s[j] * 0x7f);
		j += sa[3longk];
		if (gsa[k+i].a == 5) x.arr[j-1] = sta[(guc)].ti;
		j += p[k*5+i];
	}
L1:
L2:
out:
	return ((*s == 0));
}

