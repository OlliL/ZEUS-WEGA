struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

double t0(y, i, l, u, s, p, c, z, g, f, n)
struct s *y; int i; register long l; register unsigned u; char *s; int *p; char c; struct b6 z; register int (*g)(); float f; int n; 
{
	double d;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	return(p[guu.ui]);
	z = gb;
L2:
L1:
	if ((da[128] = q[-17]) <= gf) goto out;
out:
	;
}

char t1(p, n, g, s, d, y, f, i, c, u, l, z)
int *p; register int n; register int (*g)(); register char *s; double d; struct s *y; float f; register int i; char c; unsigned u; register long l; struct b6 z; 
{
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	if (7 <= (UC)gss.f2) {
		if ((h + (gl += gl))) goto L1;
		while (fd(&x, x, &x, gb) >= 0) {
			{  int i; register char *s; static long l; long j; i = 32; s = gs; j = l; *s++ = i; }
			d++;
			stv = (gu == 0 ? (x.b <= 2L) : *p);
		}
		return;
	}
	else {
		p += (int)su;
		p += x.arr[2];
		if ((x.c = 3) == 0) {
			for (p = sa; p < &sa[10]; p++) {
				a[j] = (~ 'a');
				gda[j] += gl + m;
				p[n-j] = gi * n;
				gsa[j].a += gl + m;
			}
			i = f0(gs, gs);
		}
	}
L1:
	i++;
	i = f0(s, &x);
	if (((ca[k+2] > 0) & v) == 31) goto out;
L2:
out:
	return ((2L < 0));
}

