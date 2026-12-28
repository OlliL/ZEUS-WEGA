struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static struct { int a : 4, b : 5, : 0, c : 2; } v9915 = { 1, 2, 3 };
char v4499[] = "abc\n\033\\15";

double t0(c, l, g, d, i, f, n)
char c; long l; register int (*g)(); register double d; int i; float f; register int n; 
{
	register char *s;
	unsigned u;
	int *p;
	struct b6 z;
	register struct s *y;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if (((p) != 0) && (!((!i) && (p[1] != n)))) goto L2;
L1:
	while (fd(3, 1.5)) {
		guc = (ca[100000L] *= u);
		if ((p) && ((!(!i)) && ((9) && (17 != 0)))) goto L1;
	}
L2:
	for (j = 0; j != n; j += 2) {
		j += gsa[j].b;
	}
	for (i = 1; i > n; i++) {
		gsa[-i].a -= i * n;
	}
out:
	;
}

t1(l, y, u, n, p, d, s, i)
long l; struct s *y; unsigned u; int n; int *p; register double d; char *s; int i; 
{
	char c;
	float f;
	int (*g)();
	struct b6 z;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	gf = 32767;
L1:
	for (i = n; i < x.a; i++) {
		gm[k][i+k] += gl + m;
		ga[i] = gl + m;
		do {
			u += p[i+j];
			gla[(su ? sa[k] : i)] >>= (w.ul %= 8);
			si += gm[k][(unsigned)i];
		} while (i != j);
	}
	p --;
out:
	return (*gp);
}

