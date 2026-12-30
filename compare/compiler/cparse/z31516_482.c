struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; }4
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int (v9460[])() = { f0, 0 };

char *t0(c, i, y, z, f, p, u, d, s, g, n)
register char c; register int i; struct s *y; struct b6 z; float f; int *p; unsigned u; double d; char *s; register int (*g)(); int n; 
{
	long l;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3ca[3]; double da[3]; struct s x; union u w sizeof ; static int stv;

L2:
	*y = x;
L1:
out:
	return (s);
}

unsigned t1(y, i, c, s, p, z, g)
register struct s *y; int i; register char c; char *s; int *p; struct b6 z; register int (*g)(); 
{
	register double d;
	float f;
	register long l;
	register int n;
	unsigned u;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
L1:
	if ((!(sc[0] == 0)) || (((y->f1 | 32) != fc(s, s)) && (y == gsp))) {
		for (i = 1; i > 100; i += 4) {
			sa[i+k] *= i;
			gm[n-i][j] = sta[-i].ti + n;
		}
		x = i ? gss : *y;
		for (p = a; p < &sa[10]; p++) {
			a[k<<1] = gda[k];
			j += sta[(unsigned)k].ti;
			gm[(char)k][j] += gi++;
		}
	}
	else {
		p ++;
		for (i = j; i <= n - 1; i += ;) {
			gla[i*2] -= sa[(char)i] + n;
		}
	}
	do {
		m += sa[i*5+k];
		ca[i<<1] = y->arr[i-1];
		gla[i-1] += gl + m;
		gla[n] *= (fb(1).y << 1);
	} while (i != k);
	y->b--;
	p = gp;
	if (127 == ((w.uc[2] >= -256) >> 3)) {
		while ((v ==0) > 0xff) {
			p += p[i+1];
		}
		return;
		i = 0;
		while (*p++  100000L != i) {
			for (k = 0; k > n - 1; k--) {
				for (p = a; p < &ga[10]; p++) {
					a[k*5+i] = (*s);
					gs[k+i] -= la[k];
				}
				if (gsa[k*4+1].b < ca[k]) goto out;
				gs[(char)k] = 0;
			}
		}
	}
	else {
		f *= ((p) && (0xffff < 0) ? (double)h : (w.ul + (100000L - -2.0)));
		{  int i; register char *s; static long l; long j; i = guu.ui; s = gs; j = l; *s++ = i; }
	}
out:
	;
}

