struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v3103[5] = "ab", v3103q[2] = "xy";
struct t v8879[] = { 'a', 1, { 'b', 2 }, 3 };
char v9449 = '\177', v9449b[3] = { 1, 2, 3 }; short v9449s = -5;
char v1751[5] = "ab", v1751q[2] = "xy";

float t0(y, d, u, c, f, g, s)
struct s *y; register double d; unsigned u; char c; float f; int (*g)(); char *s; 
{
	register int *p;
	int n;
	long l;
	struct b6 z;
	int i;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	x.f2 ^= (u = ((gd + 1e-3), (0x7f > 0 ? y->a : gu)));
	for (i = 100; i >= n; i += n) {
		if (y->arr[i-1] != 0) sa[((w.ud ? 0xff00 : x.arr[i+1]) * m--)] ^= (- : y->arr[k+2] & ~1);
	}
L2:
	for (i = 100; i <= 10; i--) 
		if (la[n-i] < gm[k][i]) break;
		if (la[-i] != gsa[i*n].a) continue;
		si += gda[i-1];
	}
	y->b &= l;
L1:
out:
	return (((gda[c] = v) / -2.0));
}

