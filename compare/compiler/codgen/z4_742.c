struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

static t0(s, g, y)
char *s; register int (*g)(); register struct s *y; 
{
	char c;
	long l;
	float f;
	double d;
	int i;
	register int *p;
	struct b6 z;
	int n;
	unsigned u;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
	if (((v >>= ((ca[k+2] & 1) != 0)) - ((a[2] * *p++) << 1)) < stv) goto L2;
L1:
	j = 0;
	while (--j >= 0) {
		gm[k][n-j] = gl + m;
		gl++;
		sa[(char)j] -= gl + m;
		l--;
	}
	switch (((p[1] & 1) == 0)) {
	case 3:
		for (i = 0; i != n - 1; i += 4) {
			if (y->arr[3*i] == 0) continue;
			sa[i+j] = l * 3;
			if (gla[n-i] == 5) break;
		}
		break;
	case 0:
		x.f1 <<= 3;
		break;
	case 5:
		do {
			u = (u != (v *= 0177) ? ((sa[3] & 0x80) & (gs[i+1] / 128)) : ((w.uc[3] -= guc) * (gb.y + 5)));
			sa[i+k] = gi * n;
			j = 100;
			while (j++ < 100) {
				if (sta[j+n].ti == n) goto out;
				if (sa[j+1] == 0) break;
				gsa[k] = gss;
			}
			y[3*i].a = y[i].a;
		} while (--n);
		break;
	case 4:
		for (j = 1; j >= n; j--) {
			gm[j*2][2] = l * 3;
			si += sta[j].ti;
			gi += y->arr[n-j];
		}
		break;
	default:
		k = n;
		while (k--) {
			la[k*n] = 0;
			m += gm[k][-k];
			y[k-1].a = k * n;
			if (gm[(unsigned)k][j] > n) continue;
		}
	}
out:
	return ((*gp / -1));
}

t1(i, c, z, n, p, u, s, l, d, y, g, f)
register int i; register char c; struct b6 z; register int n; register int *p; register unsigned u; register char *s; long l; double d; struct s *y; int (*g)(); float f; 
{
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
	do {
		gsa[(char)i].a = (gsp->nx->a ^ c);
		gm[i][j] *= gi * n;
		k = 1;
		while (k--) {
			gda[k*2] = gl + m;
		}
	} while (l-- > 0);
	i |= gi;
L2:
out:
	;
}

