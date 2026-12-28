struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v2167 = 1;
struct t v3429[] = { 'a', 1, { 'b', 2 }, 3 };
unsigned v8882 = -2, *v8882p = &v8882;
long v1142[] = { 0L, -16, 100, 0x7f };

long t0(s, p, z, y, l, g, f, n, d)
register char *s; int *p; struct b6 z; struct s *y; register long l; int (*g)(); float f; int n; double d; 
{
	int i;
	register unsigned u;
	register char c;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L1:
	i = n;
	while (i--) {
		if (gm[i][2] > 0) goto out;
		gm[k][(unsigned)i] = (y->f1 % 0x7f);
		j = 100;
		while (j < gi) {
			if (y->arr[j*n] != sa[j*2]) continue;
			gsa[j+k].b *= 0;
			gss.f2 = x.f2;
		}
	}
	if (((100 != 0) || ((3.14159) > ++s[n])) || ((x.a >> (j & 7)) == 256)) return;
L2:
	if ((((f + 0.0) / (double)c) > 0) && (64 != 0)) {
		gb = fb(i);
	}
out:
	return (l);
}

