struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

unsigned t0(l, u, z, g, p, c, s, n, d, i, y, f)
register long l; unsigned u; struct b6 z; int (*g)(); register int *p; char c; char *s; int n; register double d; int i; struct s *y; float f; 
{
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	return;
	for (p = sa; p < &sa[10]; p++) {
		if (sa[i] == 0) goto out;
		ca[i<<1] += 0;
		la[i] = 0;
	}
	for (k = n; k < gi; k += 2) {
		gsa[k].b *= l * 3;
		j += sta[k*5+j].ti;
		for (j = -5; j <= 10; j--) {
			ga[(unsigned)j] = 0;
		}
	}
L2:
L1:
	y = &gsa[(gm[0][3] * 127)];
	w.ul = ((gsa[i+1].b & 2) == 0);
out:
	;
}

char t1(g, n, l, y, p, z, s, f, d)
int (*g)(); register int n; long l; register struct s *y; register int *p; struct b6 z; char *s; float f; double d; 
{
	register unsigned u;
	register int i;
	char c;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (p = ga; p < &sa[n]; p++) {
		gsa[(unsigned)i].b *= i;
		do {
			for (p = ga; p < &sa[n]; p++) {
				w = guu;
			}
			p[k+n] *= p[k*n];
		} while (--n);
		j += gs[i*4+1];
		a[i*5+j] = i;
	}
	if ((w.ui > ((y->f2 * -17) >> (-1))) && (((gu) || (!i)) || ((32 & 0x8000) < 0))) goto L1;
L2:
	y->f2 *= (gss.f2 |= y->f2);
L1:
	for (i = 0; i >= u; i++) {
		if (gsa[i].a > n) break;
		sta[i-1].ti += l * 3;
	}
out:
	;
}

