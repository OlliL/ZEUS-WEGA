struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v4372 { Ev4372, Fv4372 = 5, Hv4372 } v4372v = Fv4372;
static struct { int a : 4, b : 5, : 0, c : 2; } v3990 = { 1, 2, 3 };
char *v1375[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

char t0(y, f, l, c, i)
register struct s *y; float f; long l; char c; int i; 
{
	unsigned u;
	register char *s;
	register double d;
	int n;
	register int (*g)();
	int *p;
	struct b6 z;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	f++;
	(*g)(2L, x);
L2:
L1:
	(*g)(gb, gs, 3, gs);
out:
	;
}

struct s *t1(s, c, u, p, g, n, f, l, d)
char *s; register char c; unsigned u; register int *p; register int (*g)(); int n; float f; register long l; double d; 
{
	register int i;
	struct b6 z;
	register struct s *y;
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	if (-8) {
		if (((int)m + ((short)sta[n].tc - x.arr[i])) == (~ *p++)) goto L2;
		do {
			u += gda[n-k];
		} while (k--);
		while (p[x.c] != (- 10)) {
			c = 0xffff;
			if ((y->f1 >= 0x8000 ? ((sc[n] ^ '\n') * (unsigned)v) : (unsigned)l) < 0) goto L1;
		}
	}
L2:
L1:
	while ((32767 > 2) || ((((x.f2 & 0x4000) == 0) - ++gsa[3].a) > (v ? *p++ : u))) {
		break;
		for (p = sa; p < &sa[5]; p++) {
			a[j*4+1] = gi * n;
			gm[j*n][2] -= gm[j<<1][2] + n;
		}
	}
out:
	return (y);
}

