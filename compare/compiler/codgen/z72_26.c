struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v7093 = '\177', v7093b[3] = { 1, 2, 3 }; short v7093s = -5;
long v8168[] = { 32767, -128, 100, -1 };
unsigned v615 = -8, *v615p = &v615;
unsigned v5504 = '\n', *v5504p = &v5504;

double t0(z, c, g, i)
struct b6 z; char c; int (*g)(); int i; 
{
	double d;
	register long l;
	register int *p;
	register unsigned u;
	register struct s *y;
	float f;
	int n;
	register char *s;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	for (p = ga; p < &ga[n]; p++) {
		si += y->arr[i];
		do {
			u += ga[i];
			sa[i+1] -= gi * n;
		} while (i--);
		for (i = 100; i <= u; i += n) {
			j = 0;
			while (j < x.a) {
				for (j = -5; j >= gi; j += n) {
					if (a[j+n] > n) continue;
					gla[(unsigned)j] -= 0;
					z = gb;
					gda[j] = j;
				}
				la[j+1] += gl;
				la[(char)j] += gl + m;
			}
		}
	}
L2:
	ca[*p] ^= ((((! 127) & 0x80) != 0) ^ ((0xff - 4) ^ ca[n]));
	for (k = 0; k < n - 1; k--) {
		sa[-17] &= sa[(gc | v)];
		gla[k] *= 0;
		if (p[k*2] == gm[k][k<<1]) *s++ *= ((*gp * (x.arr[i-1] + u)) ^ (k -= gm[3][j-1]++));
		sta[k*2].ti += gl + m;
	}
out:
	;
}

int t1()
{
	double d;
	register int i;
	char c;
	float f;
	int n;
	unsigned u;
	long l;
	register int *p;
	struct b6 z;
	register struct s *y;
	register int (*g)();
	register char *s;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	gd = fd(gb, gs);
L1:
	for (p = ga; p < &sa[10]; p++) {
		p --;
		sta[k+j].ti -= k * 12;
	}
L2:
	for (j = gi; j < n - 1; j += 2) {
		i = gi;
		while (--i >= 0) {
			la[(char)i] += i;
			gm[n-i][j] = gda[(unsigned)i];
			d += la[(char)i];
		}
		gsa[(char)j].a = j;
		do {
			sta[n-j].ti = l * 3;
		} while (j != i);
		for (p = ga; p < &sa[n]; p++) {
			if (ca[(char)i] == gla[n-i]) ca[c] |= sizeof(struct s);
			si += gs[i*5+j];
			gsp->nx->a %= (((gf >= 0) * 1000) ^ y->f2);
			f = (gl + 100.);
		}
	}
	if (((i >>= (gsa[c].a * y->f2)), (1L ? (2 & 0177) : (unsigned)i)) > 0)
		p -= 2;
	else if ((((gd / -2.0) - (gf * da[3])) + (32767 != 0x8000 ? -2.0 : (gda[j] = 9))) < 0)
		da[((y->f2) * (p[k] |= 64))] = ((8 % 'a'));
	else
		v &= ((16 > -1) || (y->arr[i-1] >= 0));
	l >>= (v != 0xff00 ? (int)(&a[3] - p) : 10L);
out:
	return (0);
}

