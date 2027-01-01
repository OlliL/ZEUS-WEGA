struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

unsigned t0(p, c, f, d, z, g, s)
int *p; register char c; float f; double d; struct b6 z; register int (*g)(); register char *s; 
{
	register int n;
	register struct s *y;
	long l;
	int i;
	unsigned u;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L2:
	fl(p);
	while ((10L - y->arr[u])) {
		for (p = ga; p < &ga[5]; p++) {
			gm[n-k][2] = k;
			if (ca[k] == 0) goto out;
			if (y->arr[(char)k] != 5) goto out;
			c++;
		}
		p = p;
		p += *--p;
	}
	x.c &= (gi & 0x80);
L1:
out:
	return ((((256 ^ u) & (y->c |= x.a)) << 24));
}

