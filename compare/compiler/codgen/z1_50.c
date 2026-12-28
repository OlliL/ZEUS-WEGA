struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(g, s, n, p, f, d, c, i, u, l, z, y)
int (*g)(); register char *s; register int n; int *p; float f; double d; register char c; int i; unsigned u; long l; struct b6 z; struct s *y; 
{
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	j = 100;
	while (j++ < gi) {
		gsa[y->f2].a |= (!(!i));
	}
L1:
	switch (u) {
	case 6:
		break;
	case 0:
		p = &gm[1][2];
		break;
	case 3:
		break;
	default:
		for (j = 100; j != n - 1; j += 2) {
			y->arr[3*j] = (*g)(gb, 3, p);
			ca[k+2] = (y == gsp);
			gm[j][2] = y->arr[(char)j];
		}
	}
	fl(gb, 1.5);
L2:
out:
	;
}

int t1(p, f, s, y, d, g)
register int *p; float f; char *s; register struct s *y; register double d; int (*g)(); 
{
	register int i;
	char c;
	unsigned u;
	int n;
	struct b6 z;
	register long l;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	p[i] -= (((17, 4) & 0x8000) - ((y->arr[n] ^ 1000), a[2]));
L2:
	for (p = ga; p < &a[5]; p++) {
		if (gla[k+1] != 0) p = p + (!i);
		p[k+1] = y->arr[(char)k] + n;
	}
L1:
	fl(2L, "str", ga[u]);
out:
	return (((512 / 17) & 1));
}

