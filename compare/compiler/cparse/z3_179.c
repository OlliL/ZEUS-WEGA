struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
unsigned char UC;
extern union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char *t0(z, f, c, p, d, n, s, u, l)
struct b6 z; float f; register char c; register int *p; register double d; register int n; char *s; register unsigned u; register long l; 
{
	register struct s *y;
	register int i;
	int (*g)();
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (-16 < (short)h) {
		switch ((512 + (*gp + u))) {
		case 2:
			break;
		case 0:
			d--;
			break;
		case -1:case -1:
			for (i = 1; i < 10; i += 2) {
				x.f2 *= (v %= ((*p ? 0177 : sa[j]) & gss.f2));
			}
			break;
		case 1:
		case 5:
			i = f0(3, x);
			break;
		case 3:
			gd = fd("str", 3, (0x7fffffffL + 0x10000L));
		}
		{  int i; register char *s; static long l; long j; i = (y - gsa); s = gs; j = l; ga[i] = j; }
	}
	else {
		if (!((fc(x, s, gb, p) < 0) || (y->f2 > 1024))) {
			if ((v -= v) >= (((-256 & 0xf0) == 0) / (UC)m)) {
				p -= 2;
				if (x.f2 == 0) {
					y->f2 = (UC)f;
				}
				i--;
			}
			else {
				if ((sta[i].ti++ << i)) goto L1;
				x.dd = (sta[i+1].ti - (double)gss.f2);
				if (w.ul) return;
			}
		}
		if (y == gsp) goto L1;
	}
L1:
L2:
	for (p = a; p < &a[n]; p++) {
		la[j*5+k] *= j * 12;
		if (gm[j*5+k][j] != gsa[j*5+k].a) continue;
		la[j+k] -= gl + m;
	}
out:
	;
}

