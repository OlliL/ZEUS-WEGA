struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v8439 { Ev8439, Fv8439 = 5, Hv8439 } v8439v = Fv8439;
int v4521 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
struct t v643[] = { 'a', 1, { 'b', 2 }, 3 };

unsigned t0(d, f, i, c, u, n, s, y, z)
register double d; float f; register int i; char c; register unsigned u; int n; char *s; register struct s *y; struct b6 z; 
{
	int *p;
	long l;
	register int (*g)();
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
	for (i = gi; i > u; i += 2) {
		p -= 2;
	}
	fl(x, "str", 1.5, 3);
	if ((m |= ((guc | 10) << 7)) >= 0) return;
L2:
	while ((int)gi != ca[32767]++) {
		return;
		switch ((*gpf)((i * 128), s, x, gb)) {
		case 'x':
			if ((j %= (((stv = p[j]) & 2) == 0)) > 0x8000) {
				if (y->arr[k]) {
					u -= u;
					p = &x.a;
				}
				break;
			}
			break;
		case 'b':
			l *= m;
			break;
		}
	}
	for (i = 0; i >= n - 1; i += n) {
		p += ((0xffff0000L | x.a), fc(1.5, p));
	}
out:
	return ((((7 & 1), 31) << 31));
}

struct b6 t1(z, u, y, l)
struct b6 z; unsigned u; struct s *y; long l; 
{
	register char c;
	int n;
	float f;
	int i;
	double d;
	int (*g)();
	int *p;
	char *s;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	if (((p[1] * (512 ^ 100))) || (fs(i).a > la[3])) {
		if ((int)(&a[3] - p) != 0) {
			if ((~ ((x.a & 4) << 9)) < (~ ((y->f2 & 64), (*p++ + '\n')))) return;
			do {
				i = ((char)y->dd + (x.f2));
			} while (l-- > 0);
			gi = 0xff00;
		}
		x = i ? gss : *y;
		w.ud -= ((((sa[0] ? x.arr[i] : *p++) & 0x4000) == 0) & ((0x7f << 7) * 31));
		*y++ = x;
	}
	for (p = ga; p < &sa[10]; p++) {
		ca[k] -= 0;
		y[k+j].a = (4 / 128);
	}
L2:
L1:
out:
	return (gb);
}

