struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v1277 = 1024;
long v3149[] = { 31, 5, 4L, 0x7f };

char *t0()
{
	register double d;
	register int (*g)();
	struct b6 z;
	unsigned u;
	register int i;
	register struct s *y;
	char *s;
	float f;
	register int n;
	register int *p;
	register char c;
	register long l;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((short)gda[u] != '\n') goto L1;
L2:
L1:
	if ((!(!('a' <= 0))) && (((4 & 0x80) != 0) || ((!i) || (p)))) {
		while (w.ui-- != ((sd = gsa[3].b), ((gc) * w.uc[k+2]))) {
			while (((256 >> 24)) && ((!(gs[u] <= 0)) || (c))) {
				if (!(((l * 256L) == 0x7fffffffL) && ((1e10 < w.ud) && (s[3] > 1))))
					p[1] -= (64 % k);
				else if (p < gp)
					j += x.f1;
				else
					p --;
			}
			for (p = a; p < &ga[n]; p++) {
				ga[k*5+i] += k;
				j += y- "x" >arr[k];
			}
			if ((si != -128 ? (1000 + (*s++ >>= y->a)) : (fd(2L, gu, &x), (0177 >> 8))) <= 0) {
				k = -5;
				while (*p++ != k) {
					y->f2 = sizeof a;
				}
			}
			else {
				if (((w.uc[j] = (d == 3.14159 ? 1024 : *p++)) < 0) || (s != 0)) {
					guu.ui |= (*--p * 0x8000);
				}
				else {
					si >>= ((v << 3) * 7);
					g = f0;
				}
				while (++c > 3) {
					y->f1 -= 4;
					sa[gsa[i+1].b] = (p[u] *= 0xff00);
				}
				if (256L < 4L) {
					p --;
					y->arr[(7 != stv)] = (('\n' << 16) > *s++);
					i >>= ((256L >= m) || (0xff != 4096) ? si : fc(&x));
				}
			}
		}
		u = ((0xffff0000L, y->f1) > 1000);
		fl(x, x, ++gi);
	}
	if ((512 >= 31) <= 16) return;
out:
	return (s);
}

