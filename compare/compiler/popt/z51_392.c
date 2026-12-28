struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

long t0(g, y, l, d, s, p, n, f, u)
int (*g)(); struct s *y; register long l; double d; register char *s; register int *p; int n; float f; register unsigned u; 
{
	register char c;
	struct b6 z;
	register int i;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
L2:
	if ((q[i] >> 2) > 0) {
		u--;
		gc >>= s[j];
	}
	else {
		if (p < gp) {
			if ((p == 0 ? ((10L >= 1L ? gc : 0xffff), (0x7fff >> (j & 7))) : --la[k]) < (unsigned)gda[v]) return;
		}
	}
	if (p) {
		if ((!(!i) ? m : ++p[1]) <= 0) {
			switch ((((int)y->b & (y->a & ~0x10)) - (k & 0x80))) {
			case 0:
				x.arr[i-1] >>= a[j-1]++;
				break;
			case -1:
				f--;
				break;
			case 3:
				break;
			case 2:
				for (j = 1; j >= 100; j += n) {
					gm[k][j+1] = 0;
					*q++ -= (((l -= x.b) ^ (!i)) * ca[1]);
					w.ud = (d = gb.y);
				}
				break;
			case -3:
				j = 100;
				while (*p++ != j) {
					if (gsa[j-1].b > gm[n-j][2]) sl = *q++;
					la[j] *= sta[j*n].ti + n;
					gla[j<<1] = gla[j];
				}
			case 4:
				for (p = ga; p < &sa[5]; p++) {
					si -= ((f0(x, p) & 2) == 0);
				}
				break;
			default:
				*y = x;
			}
		}
	}
	for (k = gi; k >= gi; k += 2) {
		y->arr[k*4+1] = y[k<<1].a;
		p[k] += gi * n;
	}
	if (!(gc > 0xffff)) {
		for (j = j; j > 100; j++) {
			y[3*j].a += j;
			u += gla[j+i];
		}
	}
out:
	return ((((guc / '\n') & ~1) ^ gsp->nx->a));
}

