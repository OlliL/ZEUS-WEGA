struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v7672[] = "abc\n\033\\35";
int (*v7677[])() = { f0, 0 };
struct s v697 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };

char *t0(l, n, s, z, i, g, f, c, y, u)
register long l; register int n; char *s; struct b6 z; int i; int (*g)(); float f; char c; struct s *y; register unsigned u; 
{
	int *p;
	register double d;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	for (j = 100; j <= 100; j -= 3) {
		gla[j*n] = l * 3;
		m += gla[j<<1];
		j = 32;
	}
	gm[(gss.f2 * (gb.y |= '\0'))][(sizeof(struct s), (w.uc[n] + 128))] = (((-17 * 5) & a[j]) + (si &= ((j & 1) != 0)));
L1:
	x.a = (c * 256);
	i <<= gb.y;
L2:
out:
	return (s);
}

