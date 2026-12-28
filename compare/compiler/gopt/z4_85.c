struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v4287[3][2] = { { 1, 2 }, { 3 }, 4 };
int v9039 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
char *v750[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
typedef struct v8190 { struct v8190 *l, *r; } Nv8190, *Pv8190; Pv8190 rv8190;

int t0(g, c, l, d, u, n, y, p, i)
int (*g)(); char c; long l; double d; register unsigned u; register int n; register struct s *y; int *p; int i; 
{
	register char *s;
	float f;
	struct b6 z;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	e = fd(x);
	gsa[k+2].b <<= ((15 & a[i]) + 15);
	for (j = 1; j <= x.a; j += 4) {
		y[j].a += gl + m;
		j = 0;
		while (--j >= 0) {
			for (k = 100; k <= 10; k += n) {
				if (p[k*2] != 0) goto out;
			}
			l ^= ((u > 0xff) ^ ((*q) & l));
		}
		gsa[j*2].b = j * 7;
		gd = (('\n') >= 0);
	}
	if (h) {
		if (0 <= -16) {
			for (k = gi; k <= x.a; k++) {
				sta[-k].ti -= k * 3;
				ga[(char)k] = k;
				gsa[k*4+1].b = gda[(unsigned)k];
				j = 1;
				while (j++ < n) {
					p[n-j] *= j;
				}
			}
			gsp->nx->a *= (((0x8000 & ~0x10) * (unsigned)l) ^ i);
			if ((ga[31] << 4) == --gsp->nx->a) {
				si ^= p[k];
				sd += (unsigned)f;
				ga[3] = f0((y->f2 & x.c), 2L);
			}
		}
		for (j = 100; j <= 100; j++) {
			gm[k][j+n] *= ca[j<<1];
			gsa[j].b = j * n;
			a[j+i] = l * 3;
			gsa[j<<1].b *= j * 3;
		}
		if ((unsigned)gi >= 0xff) goto L1;
	}
	while ((h, gla[2])) {
		p --;
		if (p < gp) {
			if ((su, (sta[j].ti & ~0x10)) > 512) {
				if (x.f2 >= 0)
					su += ((! c) <= (i / su) ? (gb.y << (-1)) : (*p, (gc - 10)));
				else if ((*q++ != 0x10000L) > 0x7f)
					y->a >>= (!(q[2]));
				else
					d = a[ga[0]];
			}
			gc--;
		}
		else {
			if (!(!(y->c > (c ^ '\0')))) goto L2;
			for (j = -5; j < gi; j++) {
				ga[(unsigned)j] += j * n;
				if (ca[j<<1] < 5) break;
				la[j*2] = gl + m;
				y[3*j].a += gi * n;
			}
		}
		y = (struct s *)0;
	}
L1:
L2:
out:
	return ((31 | v));
}

