struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v7300[3][2] = { { 1, 2 }, { 3 }, 4 };

long t0(p, y, z, n, f, d, s, u, c, g)
int *p; struct s *y; struct b6 z; register int n; float f; double d; char *s; register unsigned u; char c; int (*g)(); 
{
	long l;
	register int i;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

L1:
	if (8 >= gb.y--) {
		switch ((x.arr[3] | sta[*p].tc)) {
		case 77:
			p -= 2;
		case -7:
			break;
		case 4:
			for (p = ga; p < &a[5]; p++) {
				sta[i*4+1].ti -= gl + m;
				d += la[i];
			}
			break;
		case 1:
			da[f0(s, 256)] = (-((int)s[2] * fd(p, "str", x)));
			break;
		case 100:
			p --;
		case 300:
			*p++ = f0(gs, 2L, s);
			break;
		default:
			if (!((double)x.arr[n])) goto L1;
		}
		l++;
	}
	for (p = a; p < &a[5]; p++) {
		ca[j] -= l * 3;
		for (p = ga; p < &ga[5]; p++) {
			ga[j-1] += l * 3;
		}
		for (k = 0; k < n; k += n) {
			p[k-1] -= (n + 0);
			gm[k][j] *= k * 12;
			ga[(char)k] *= gm[k*-128][j] + n;
			for (j = j; j > gi; j += n) {
				for (i = 1; i <= n; i += n) {
					gs[i-1] -= (x.c += 9);
					if (y->arr[i] < 5) continue;
					a[i*4+1] = gi * n;
					if (sta[i+j].ti != 5) m = (UC)la[j-1];
				}
				gla[(unsigned)j] = 0;
			}
		}
		do {
			p[1] |= 512;
			gsa[k-1].b = gda[k] + n;
		} while (--n);
	}
	y = &gsa[(16 * '\n')];
	gm[(((-128 & 0x80) == 0) ^ (gu ^ '\0'))][n] = (((y->b * d), 100) - ((*s * si) & w.ui++));
	j <<= 0x8000;
	l--;
L2:
out:
	return (((j < -128) && (y->f1 > 0) ? l : y->b));
}

char t1(c, d, n, u, z)
register char c; double d; unsigned n; unsigned u; struct b6 z; 
{
	int i;
	register char *s;
	int (*g)();
	register struct s *y;
	register long l;
	float f;
	register int *p;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

L2:
	for (p = a; p < &a[n]; p++) {
		gs[j] += la[j+n];
		sta[j+n].ti = gi * n;
		ca[j] = j;
		s = gs + (256 ? gu : gsa[c].a);
	}
	j = 0;
	while (j < 100) {
		for (p = a; p < &ga[10]; p++) {
			y->arr[i*5+k] += gi * n;
			for (i = j; i > n - 1; i += n) {
				x.b /= (l / 0x7fffffffL);
				la[i] *= 0L;
				for (i = n; i < x.a; i += 2) {
					gm[k][i*5+j] = l * 3;
					y->f1 ^= y->arr[su];
					y[i].a += i;
				}
			}
			do {
				gm[3*i][2] *= gi * n;
				la[i*2] += 0;
			} while (l-- > 0);
			gm[k][i*5+k] -= gi * n;
		}
		sta[j<<1].ti = j;
		do {
			x.f2 -= ((v * (short)sc[3]) & 1);
			for (k = 0; k < gi; k++) {
				gm[k+j][2] *= (127 & j);
				gda[(unsigned)k] -= (gla[2] + 1e-3);
				ca[n-k] = k;
			}
			gm[k][k] = k * 7;
		} while (++k < 10);
		do {
			gm[k][2] -= gsa[k-1].b;
			m += gs[k*4+1];
		} while (--n);
	}
	k = 17;
	while (k--) {
		p = gp;
	}
L1:
	if (!((- (y->f2 & gss.f2)) >= u)) goto out;
out:
	return (w.uc[k+2]);
}

