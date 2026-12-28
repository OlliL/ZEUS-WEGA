struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

float t0(l, u, g, d, z, i, p, c, f)
long l; unsigned u; int (*g)(); double d; struct b6 z; int i; register int *p; char c; float f; 
{
	register int n;
	struct s *y;
	char *s;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (k = j; k <= n - 1; k += 4) {
		for (j = gi; j >= u; j -= 3) {
			ga[j*4+1] -= j;
			l += gsa[(char)j].a;
			gc--;
			y[j+k].a = a[n-j];
		}
		gm[k*2][2] -= 0;
		if (gda[n-k] < n) break;
		x.b = l;
	}
L2:
	if (((1.0 - (double)y->b) < 0) && (p < gp)) {
		if (n <= 8) return;
		sta[((w.ui & 2) == 0)] = sta[j];
		if ((-16 - c++) <= 256) {
			if (((((*gpf)(gda[3], 2L, &x, 9) & 0x4000) == 0) >= 0x8000) || (((! 1000) + 1) <= 0)) {
				{ extern int ex1; int i; register char *s; static long l; long j; i = i; s = gs; j = l; *s++ = i; }
				for (j = j; j > n - 1; j++) {
					gda[-j] += gs[n-j] + n;
					gb.y /= (9 | (~ fu(1.5, 1.5, 2L, &x)));
					if (sa[n-j] < n) goto out;
				}
			}
			else {
				gi--;
				i = f0("str", (7 <= 0 ? fu(p) : (17 ^ 15)), gs);
			}
			for (k = n; k >= u; k += n) {
				for (k = -5; k != gi; k += 4) {
					*--p = 32;
					y[k+1].a += gi * n;
				}
				sta[k*4+1].ti *= 0x7fff;
			}
			sl /= ((v * (v ^ 17)) + ((v * y->f2), (x.f1 * 1000)));
		}
	}
	gpf = g;
L1:
	for (j = 0; j != u; j--) {
		j += gm[j+i][2];
		if (gsa[j+n].b == 5) continue;
	}
out:
	return ((w.ui + gda[i-1]));
}

