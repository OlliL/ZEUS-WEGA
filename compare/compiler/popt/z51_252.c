struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v7958 = -2, *v7958p = &v7958;
static struct { int a : 4, b : 5, : 0, c : 2; } v1445 = { 1, 2, 3 };

char t0(i, c, n, z, u, f, l, p)
int i; char c; int n; struct b6 z; unsigned u; float f; register long l; register int *p; 
{
	register double d;
	int (*g)();
	register struct s *y;
	char *s;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	switch (((m *= *q) | (m |= (0xff00 + 0x7fffffffL)))) {
	case 0:
		break;
	default:
		if ((y->f1 ^= 256) < (gm[3][n] %= y->arr[w.ui])) {
			if ((++ga[1] - ((u) % 3)) != 32) {
				gpf = g;
			}
			f--;
			if ((((p[1] ^= i) - (gsa[2].a > 64)) == 64) || (p)) goto out;
		}
	}
	fl(3, 1.5);
L2:
	do {
		gm[k][i*2] = (4096 > 0);
	} while (i--);
	for (p = a; p < &ga[5]; p++) {
		if (gm[j*4+1][2] == p[j]) continue;
		gsa[j+n].a = la[j+i] + n;
	}
L1:
	for (k = -5; k < 100; k -= 3) {
		gss.f2 += u;
		sd = (gf = x.c);
		gsa[(char)k].b += gl + m;
		sta[(unsigned)k].ti = gm[k+n][2] + n;
	}
out:
	;
}

