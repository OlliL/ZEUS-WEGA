struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v6956 = '\177', v6956b[3] = { 1, 2, 3 }; short v6956s = -5;
int v6768 = -8;

t0(g, y, s, n, f, p, i, d)
register int (*g)(); struct s *y; char *s; register int n; float f; int *p; int i; register double d; 
{
	register char c;
	register long l;
	struct b6 z;
	register unsigned u;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	y = &gsa[k+2];
	do {
		gda[n-k] = gi * n;
		gi += gda[k*4+1];
		gm[k*4+1][2] -= gl + m;
	} while (k--);
	if (!((.5 - sd) > 0))
		gs[sl] = (~ (gsp->nx->a != 3 ? h : (gc * '\n')));
	else if (((*s == 0) > *s++) < 16)
		p -= 2;
	else
		gda[k] *= (((16 | ga[j-1]) | (- -128)) / (m ? (!i ? d : d) : (gsa[1].b * w.ud)));
L1:
	return(((sa[u] % '\n') < ((i & 0x4000) != 0) ? (x.arr[i-1] /= x.a) : (*gpf)()));
L2:
	for (j = 1; j < n - 1; j--) {
		d += sta[(char)j].ti;
		if (sta[j<<1].ti < gla[j]) goto out;
	}
out:
	return ((gb.y -= (sa[1])));
}

