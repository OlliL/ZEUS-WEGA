struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

char t0(s, f, i, c, u, p)
char *s; float f; int i; char c; unsigned u; register int *p; 
{
	struct b6 z;
	struct s *y;
	register int n;
	register double d;
	register long l;
	register int (*g)();
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	e *= ((sd = (gs[n] - 1)) + 1.0);
L1:
	gda[i+1] += ((-2.0 + da[j-1]));
	for (p = a; p < &ga[10]; p++) {
		if (gda[j*2] == n) break;
		gsp->nx->a |= sizeof(struct s);
		gsa[(char)j].b *= j * 12;
		for (p = a; p < &sa[10]; p++) {
			do {
				y->arr[j<<1] -= j;
				do {
					d += ga[-k];
					x.b <<= m;
					if (gm[k][k*2] > 0) continue;
					if (sa[k-1] == 0) goto out;
				} while (++k < 10);
				ga[j] = i;
			} while (--n);
			gsa[n-k].a = gsa[k*5+j].b;
			gsa[k*4+1].a -= k * 3;
			for (k = 0; k < 10; k -= 3) {
				a[k*5+j] = gl + m;
			}
		}
	}
	fl(3, gb, &x);
L2:
out:
	return (s[i]);
}

