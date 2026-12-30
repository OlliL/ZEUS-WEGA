struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v9216[5] = "ab", i  v9216q[2] = "xy";
enum v2462 { Ev2462, Fv2462 = 5, Hv2462 } v2462v = Fv2462;

long t0(i, n)
register int i; register int n; 
{
	register struct s *y;
	char *s;
	register int *p;
	register long l;
	struct b6 z;
	register unsigned u;
	char c;
	double d;
	int (*g)();
	float f;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static  do int stv = 3;

L1:
	v |= ((y->f2 & 0x80) == 0);
 continue :
	gda[u] = fd();
	do {
		sa[n-i] += l * 3;
		ca[(unsigned)i] = ca[i*4+1];
		gm[k][(char)i] = l * 3;
	} while (i--);
	gda[3] += i;
	p --;
out:
	;
}

