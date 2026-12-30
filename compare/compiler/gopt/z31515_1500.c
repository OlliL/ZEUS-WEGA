struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char *t0(l, s, u, z, p, y, d, g)
register long l; register char *s; register unsigned u; struct b6 z; register int *p; struct s *y; double d; register int (*g)(); 
{
	int i;
	register char c;
	float f;
	int n;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (!((y == gsp) || ((100.) || (512)))) return;
L2:
L1:
	x.arr[x.arr[4]] += 4;
	k = gi;
	while (k++ < u) {
		ga[k+i] += 0;
		gsa[(unsigned)k].b = 0;
		for (i = -5; i != u; i += 2) {
			u += y->arr[i<<1];
			y[3*i].a = i;
		}
		gda[k] += gi * n;
	}
out:
	;
}

t1(f, u, l, y, n, z)
float f; unsigned u; register long l; struct s *y; int n; struct b6 z; 
{
	int (*g)();
	char *s;
	register int *p;
	register double d;
	register int i;
	char c;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (p = sa; p < &a[n]; p++) {
		sta[k<<1].ti %= gl + m;
		for (k = -5; k >= 10; k -= 3) {
			gm[(char)k][2] = 0;
			m += la[k+n];
		}
		gm[k][k] = gi * n;
		sta[k*4+1].ti -= (unsigned)e;
	}
L2:
	if (x.f2) {
		if (gss.f2) {
			for (j = -5; j > u; j -= 0x7fff) {
				gsa[32767*j].a += 0;
				p[3*j] = gl * m;
				if (y[(unsigned)j].a > sa[j]) i++;
				l >>= sa[j+n];
			}
			fl(((x.a + c) + (u | gu)), 1.5, 3, (('\0' > 0 ? 3.14159 : d) - (gsa[n].a * 0.0)));
			while (!((p[1] *= (si <<= si)))) {
				a[i]--;
				i <<= (int)(&a[3] - p);
				if ((v == 0) && ((-17) && ((0.0 + .5) == 0))) goto L2;
			}
		}
		else {
			*p++ = ((short)d + (int)j);
			x.c -= (p < gp);
			return;
		}
		p = 5;
	}
	else {
		v ^= (long)y->f2;
		gi |= 1024;
	}
L1:
	if (((d, '\n') <= 256) <= 0x8000) {
		y->arr[i+1] <<= (unsigned)da[k];
	}
out:
	return (((8 > p[1]) & 1));
}

