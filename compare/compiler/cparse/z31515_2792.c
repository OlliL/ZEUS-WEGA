struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v2737[] = { 'a', 1, { 'b', 2 }, 3 };
int v5488 = 256;
long v8426[] = { 128, 3, 3, 2 };
static struct { int a : 4, b : 5, : 0, c : 2; } v5432 = { 1, 2, 3 };

int t0(l, c, d, g, u, y, n, i, s)
register long l; char c; register double d; int (*g)(); register unsigned u; struct s *y; int n; register int i; register char *s; 
{
	float f;
	register int *p;
	struct b6 z;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((fd("str", "str", s) + (fb(1).y / gd)) < 0) goto L1;
	u = (~ ((u * -256), (!i ? w.ui : 0x8000)));
	if ((!(15 <= 0) ? gb.y : (((64 & 0x4000) != 0) ^ (gss.f2 + 64))) == gu) goto out;
L2:
L1:
out:
	return ((*--p -= (! (k >> 7))));
}

int t1(n)
register int n; 
{
	register struct s *y;
	int *p;
	char *s;
	register char c;
	float f;
	register unsigned u;
	long l;
	struct b6 z;
	int i;
	register int (*g)();
	register double d;
	register int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	if (((f0(gb) & 1) & (int)*q))
		s = gs + (y->dd);
	else if ((a[0] - (u != 512 ? 0x7fff : (1024 >> 16))) > 0)
		gb.y |= ((y->f1 & 1) == 0);
	else
		n = gm[127][guc];
L2:
	switch ((((p[1] | a[k]) & (*q, gss.f2)) % 2)) {
	case 'b':
		ca[0xff00] = sc[j]--;
	case 'a':
		if (w.ui >= a[c]) {
			y = y->nx;
			if (*gp == 255)
				su -= (++k >= (int)q[i+1]);
			else if (((p < gp) || (v != (3.14159 >= 0 ? 1024 : gc))) && (gs[x.f1]))
				n++;
			else
				*y++ = x;
			if (si < 512) goto out;
		}
	case 'x':
		break;
	}
L1:
	gc -= (y->arr[7] / 0x7f);
	u = u;
out:
	return (--a[c]);
}

