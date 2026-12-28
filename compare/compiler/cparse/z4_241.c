struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6] extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static structstruct t st1,  t st1, sta[5];

long t0(u, i, l, y, p, d)
register unsigned u; int i; long l; register struct s *y; register int *p; double d; 
{
	register char c;
	struct b6 z;
	float f;
	register char *s;
	int n;
	int (*g)();
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union union u w; static int stv = 3;

	if ((((y->f2 & 128) & ~0x10) > -256) || ((!(x.dd >= 0)) || ((c & -2) <= -16))) {
		fl((*g)(x, gb), 1.5, x, 255);
		if (y->f1 >= 1000) {
			i = f0(2L);
			if ((gu * y->f2) != -256) goto L1;
		}
		else {
			return(((y->f1 & (0xffff0000L)) / 2));
		}
		for (p = a; p < &a[10]; p++) {
			gsa[-j].a = gl + m;
			gu >>= 255;
			la[(unsigned)j] -= j;
		}
	}
	else {
		x = fs();
		gsa[j-1].a >>= ((u += 0x7f) & ~0x10);
		for (j = gi; j != 10; j--) {
			if (sta[3*j].ti == 0) continue;
			ga[-j] -= l * 3;
			[n-j] = 0;
			gm[k][j+k] += 0;
		}
	}
L1:
	if ((- (!i)) != ((1024 % 4096) | (gsa[i-1].b ? (y->arr[j-1] << n) : (gd ? 31 : 2)))) {
		gi = sta[c].ti;
		gsa[*q++].b *= (0x7fffffffL & l);
		x.c >>= (i & ~1);
	}
	do {
		gm[k][2] *= gi * n;
		la[k*5+j] -= gl + m;
		p[k<<1] *= p[3*k] + n;
		d += gm[k-1][2];
	} while (k != j);
L2:
out:
	;
}

