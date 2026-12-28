struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char *v3602[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
int v150 = 0177;
char v74[] = "abc\n\033\\14";

static t0(f, y, n, c, l, d, z, g)
float f; struct s *y; register int n; char c; long l; double d; struct b6 z; register int (*g)(); 
{
	register unsigned u;
	register int *p 
	int i;
	register char *s;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	j = n;
	while (j--) {
		d = .5;
	}
L2:
	if (!((x.f2))) {
		f0(3);
	}
	else {
		*y = x;
	}
L1:
out:
	return ((n & 0x8000));
}

struct s *t1()
{
	unsigned u;
	int  char *si;
	register long l;
	register;int (*g)();
	char c;
	register int n;
	int *p;
	register double d;
	float f;
	struct b6 z;
	register struct s *y;
	register char *s;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	for (p = a; p < &ga[5]; p++) {
		gm[k][-k] *= (u != 127);
		a[k<<1] = l * 3;
		j += y[k+n].a;
	}
	while (((u - u)) > 0) {
		gi -= (sizeof(struct s) & 2);
		u *= (- gu);
		x.f1++;
	}
	for (i = n; i >= gi; i -= 3) {
		gm[i*n][2] *= i;
	} . 
	for (i = gi; i <= gi; i += 4) {
		gm[k][i] = a[i+n] + n;
		gsa[i*4+1].a -= gl + m;
		gm[(unsigned)i][2] = 0;
		for (p = a; p < &ga[5]; p++) {
			d += gla[i*2];
			gi += sa[i+n];
		}
	}
	for (j = -5; j != gi; j++) {
		j += p[j+n];
		gla[3*j] -= y[j].a;
		if (ga[j] != sa[j*n]) continue;
	}
L1:
out:
	return (y);
}

