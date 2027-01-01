struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
unsigned v5805 = 32767, *v5805p = &v5805;
static int v2611[3][2] = { { 1{ { 1, 2 }, { 3 }, 4 };
int v1544 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);

unsigned t0(p, l)
int *p; long l; 
{
	struct s *y;
	int (*g)();
	double d;
	struct b6 z;
	register unsigned u;
	register char *s;
	register int n;
	register int i;
	float f;
	char c;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	if ((*s | 0xff00)) goto out;
	if ((v != ((*s & 0x80) * (127 * p[1]))) || (((100. ? w.ud : 3.14159)) && (p[3] < -16))) {
		if (((x.f2 - (gsa[3].a /= gm[i+1][n])) > (sta[3].tc &= (su %= y->f1))) || ((*p++ * -256) > 0))
			w.ud = ((x.dd = l++) - (-y->dd));
		else if ((((m * *q) == (gsa[k].b & 16)) || ((p[i+1] /= sta[c].tc) <= 0)) || (((*q++) || (c)) && ((s[i-1]) || (2L > 0))))
			x.a = gm[i][j-1];
		else
			c %= 0x8000;
		for (p = ga; p < &ga[5]; p++) {
			la[i*n] -= gda[i<<1] + n;
			if (sta[i*2].ti != gm[k][i]) continue;
		}
		for (j = 0; j != x.a; j++) {
			ca[j*n] = j * 7;
			y[n-j].a = j;
		}
	}
	if (*s++ != 512) {
		u >>= ((512 ^ 7) <= -8);
	}
	else {
		p = &x.a;
		switch ((((n * (0L)) & 0x80) == 0)) {
		case 'x':
			while (m <= 0) {
				switch (w.uc[(*p)]) {
				case 7:
					y = &gsa[i-1];
					break;
				case 1:
				case 4:
					x.dd = fd(x, (0.0 / sd), 1.5, p);
					break;
				case 6:
					p --;
				case 0:
				case 9:
					p = &a[(-65536L | m)];
					break;
				case 5:
					gsa[i-1].a += 15;
				case 2:
					guc <<= (*--p - (int)(&a[3] - p));
				case 3:
					y->arr[gu] %= ((char)sd + si);
					break;
				case 11:
					gsp->nx->a = ((fu(gb, "str") | (x.f1 & sta[2].tc)) ^ (ca[1]));
					break;
				default:
					gm[((7 * x.a) >> n)][la[j-1]] /= 8;
				}
			}
			break;
		case 'a':
			return;
		default:
			for (p = a; p < &ga[5]; p++) {
				if (gsa[k-1].a == 5) goto out;
			}
		}
	}
L1:
L2:
out:
	return ((y->f2 %= (w.ud <= 3.14159)));
}

