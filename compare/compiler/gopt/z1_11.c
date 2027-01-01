struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char t0(z, y, d)
struct b6 z; struct s *y; register double d; 
{
	register long l;
	int *p;
	char c;
	register char *s;
	register int n;
	int (*g)();
	float f;
	register int i;
	register unsigned u;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (((! 5) ^ ((y->arr[k+2] + k) & ~1)) != 0) goto L1;
L1:
	{  int i; register char *s; static long l; long j; i = (!i); s = gs; j = l; l++; }
L2:
	if (!(((unsigned)y->c / 1024) < ((y->a |= 64) & (stv + gss.f2)))) {
		for (p = a; p < &a[10]; p++) {
			gm[k][k+j] = l * 3;
		}
		{  int i; register char *s; static long l; long j; i = (char)sc[i]; s = gs; j = l; *s++ = i; }
		*p &= i;
	}
	else {
		for (k = n; k <= n; k += 2) {
			j += gla[k+n];
			*s++ %= sc[y->a];
		}
		for (i = 0; i != 10; i += n) {
			*s++ &= x.c;
			if (gda[(unsigned)i] < 0) break;
			u += gm[i][2];
			a[i] = i * 7;
		}
		if (((! (*s++ / 1)), '\n') >= 0) goto out;
	}
	j = 1;
	while (--j >= 0) {
		m += ca[j*n];
		gm[-j][j] = gsa[(char)j].b + n;
		ga[(unsigned)j] -= gla[j+n] + n;
	}
out:
	return ((gc * 7));
}

