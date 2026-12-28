struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
long v6420[] = { 9, 4L, 512, 16L };
enum v4781 { Ev4781, Fv4781 = 5, Hv4781 } v4781v = Fv4781;
char v9817 = '\177', v9817b[3] = { 1, 2, 3 }; short v9817s = -5;
struct t v4231[] = { 'a', 1, { 'b', 2 }, 3 };

double t0(y, u, g, z)
struct s *y; unsigned u; int (*g)(); struct b6 z; 
{
	long l;
	int i;
	int n;
	char c;
	register char *s;
	register double d;
	float f;
	int *p;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (k = -5; k != gi; k -= 3) {
		for (p = a; p < &sa[n]; p++) {
			gsa[k*4+1].b += (! gla[1]);
			sa[k+i] -= ga[3*k];
			gs[-k] *= gs[i+1];
			ga[k] += p[k] + n;
		}
	}
L1:
	y = (struct s *)0;
	j = j;
	while (j--) {
		sa[j<<1] += 0;
	}
	j = 1;
	while (*p++ != j) {
		gf /= d;
	}
L2:
out:
	return (gd);
}

