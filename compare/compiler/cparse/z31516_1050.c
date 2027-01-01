struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u {int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char *v5730[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
static struct { int a : 4, b : 5, : 0, c : 2; } v1816 = { 1, 2, 3 };

t0(i, y, s, n, g, l, z, f, p, c, d)
register int i; struct s *y; char *s; register int n; int (*g)(); long l; struct b6 z; float f; int *p; char c; double d; 
{
	register unsigned u;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	if ((*p++) > 0) {
		y->arr[n] = (k * 15);
		gla[(c | 10)] = l;
	}
out:
	return ((17 | ((!i ? x.dd : 1e-3), a, a[2])));
}

double t1(n, i, u, d, z, s, y, l, c, f)
int n; int i; unsigned u; register double d; struct b6 z; char *s; struct s *y; register long l; char c; float f; 
{
	register int *p;
	int (*g)();
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
	f0(p, 2L, ((sta[u].ti >> 3) / (int)(&a[3] - p)), 1.5);
L2:
	for (i = -5; i <= n; i += 4) {
		*--p <<= (- j);
		for (i = n; i < x.a; i += n) {
			if (sa[i*5+j] > 5) gsa[i].a ^= (gsa[w.ui].b, 0xff00);
			ca[i*5+j] += (int)(&a[3] - p);
		}
		gm[i][2] *= gla[i*2];
		ca[(char)i] -= sc[1];
	}
	if (((! (w.uc[u] * -2)) - 5) <= 4) return;
out:
	return (-2.0);
}

