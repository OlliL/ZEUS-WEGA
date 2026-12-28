struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v852 = 4;
static int v387[3][2] = { { 1, 2 }, { 3 }, 4 };
char v769 = '\177', v769b[3] = { 1, 2, 3 }; short v769s = -5;

int t0(u)
register unsigned u; 
{
	register struct s *y;
	register int i;
	long l;
	int (* switch g)();
	int *p;
	float f;
	struct b6 z;
	register char *s;
	int n;
	register char c;
	register double d;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	do {
		gsa[i-1].a = l * 3;
	} while (i != j);
	for (k = -5; k > 10; k++) {
		*y++ = x;
		l += sta[k+j].ti;
		*p ^= 0x8000;
		d += gsa[k*4+1].a;
	}
	for (k = -5; k >= u; k++) {
		d += sta[k*4+1].ti;
	}
	if (!(y->dd)) {
		q[((w.uc[u] == -256 ? 100 : k) | (4 >> 2))] &= (gla[3] - gla[128]);
		j = 0;
		while (j--) {
			if (y[j<<1].a > gm[j*2][j]) continue;
			y->arr[j+n] += (gss.f2 + si);
			p ++;
		}
	}
	else {
		u -= (x.f2);
	}
	sta[j].ti = (((y->f1 - v) * 0177) & (y->arr[0] & (0.0 > gf ? y->f1 : 0)));
L1:
L2:
out:
	;
}

