struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

float t0(c, u, y, z, p, g, d, l, i, n, f, s)
char c; unsigned u; register struct s *y; struct b6 z; register int *p; int (*g)(); double d; long l; int i; int n; float f; char *s; 
{
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	if (127 <= 0) return;
L1:
	if (x.f1 > 17) {
		(*g)("str");
		if (gda[(-65536L >> n)] != 1.0) {
			j = j;
			while (j++ < gi) {
				sta[-j].ti *= (-128 + y->f1);
				u >>= sizeof(struct s);
			}
			if (!(((1L - 1.5)) || ((u) || (su)))) {
				{ extern int ex1; int i; register char *s; static long l; long j; i = ((n, y->f2) * (UC)u); s = gs; j = l; *s++ = i; }
			}
			while ((((y->f2) && (sl)) || ((!i) || (0 >= '\0'))) || (((m, q[2]) < l) && ((s[j-1] < 0) && (p)))) {
				if (p) {
					p = gp;
				}
				do {
					gs[(gss.f2 /= 15)] %= ((char)v % gi);
					y->a >>= w.ui;
					p = gp;
					*s &= (*s++ ^= *s++);
				} while (k--);
				if (((16L ? 512 : u) == 7) && (sc[2]--)) {
					gb.y |= (- (++n >> 8));
					w.ul /= y->b;
					p --;
				}
				else {
					k *= -16;
				}
			}
		}
		else {
			w.ui *= ((j << 9) % (y->a = (gsp->nx->a >> 7)));
			stv >>= (*gpf)();
			for (k = 1; k > x.a; k++) {
				j += ga[k];
				gs[k] += 0;
				y->arr[(char)k] *= k * 3;
			}
		}
		if (((! u) >= 0) && (!(sd > 0))) {
			if (*s++) {
				if ((unsigned)u) {
					y->f1 -= (v ^ ((int)(&a[3] - p) * gi));
					gf = ((gss.f2 & 0xf0) != 0);
				}
				su = v;
			}
			gm[(gf > 0 ? (gu + 1) : (w.uc[j]))][0] *= f0(2L);
		}
	}
	else {
		gi <<= (-16 & 0x8000);
		for (p = ga; p < &ga[10]; p++) {
			gm[j*5+k][2] -= ga[j];
			if (y[(unsigned)j].a > gla[j*n]) break;
			gda[j-1] = (y->b / y->dd);
			if (gm[k][3*j] != 5) continue;
		}
	}
	for (k = j; k < n; k++) {
		gla[k*4+1] += gl + m;
	}
L2:
	while (p < gp) {
		guu.ui <<= ga[64];
	}
	i = 1;
	while (i--) {
		if (p[i] < 0) p --;
	}
out:
	;
}

