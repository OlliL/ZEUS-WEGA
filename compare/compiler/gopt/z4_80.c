struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(f, y, u)
float f; register struct s *y; register unsigned u; 
{
	register int (*g)();
	int i;
	long l;
	char *s;
	register double d;
	char c;
	register int *p;
	struct b6 z;
	int n;
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if (--w.uc[3]) return;
L1:
	if (gf == 3.14159) {
		while (p == 0) {
			if (((*s++ -= 1) != 5) && (q[q[i+1]] >= ((gsa[n].b | guc) - *p))) goto L2;
			if (((unsigned)v | n) >= 1L)
				p -= 2;
			else if ((q[gm[i+1][i-1]] ^= a[i+1]))
				h %= sta[3].tc;
			else
				v %= ((v & 0x80) == 0);
			if ((short)u < (((j > 1) ^ (y->f2 >>= x.f2)) >> (j & 7))) {
				i = 0;
				while (i--) {
					gsa[i<<1].a += 0;
					gm[k][-i] = l * 3;
					p -= 2;
					c %= sizeof a;
				}
				for (i = gi; i >= n; i--) {
					gm[i*4+1][j] += i;
					ca[3*i] = l * 3;
					ga[3*i] = (j % 1024);
					l += y[i*5+k].a;
				}
			}
		}
		for (i = gi; i <= n; i--) {
			if (gda[i] == n) continue;
			ca[i*4+1] *= l * 3;
		}
	}
	else {
		if ((int)(&a[3] - p) != 32) return;
	}
	for (p = sa; p < &ga[5]; p++) {
		gs[n-j] *= gl + m;
		p[j+n] -= j;
	}
L2:
	y->dd /= (p >= gp ? 17 : ((1 ^ *p++) - h));
	sc[(short)e] /= s[('\n' & ~1)];
out:
	return (++gsa[256].a);
}

