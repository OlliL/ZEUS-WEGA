struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v3874 = 1024;
enum v3592 { Ev3592, Fv3592 = 5, Hv3592 } v3592v = Fv3592;
typedef struct v612 { struct v612 *l, *r; } Nv612, *Pv612; Pv612 rv612;

double t0(l, y, s, n, f, c, i, d)
long l; register struct s *y; register char *s; int n; float f; char c; register int i; register double d; 
{
	int *p;
	register int (*g)();
	struct b6 z;
	unsigned u;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (j = n; j < n - 1; j++) {
		l += gsa[j+1].b;
	}
	p = p - 1;
L2:
L1:
	return(((((i ^ -17) & 1) == 0) - 32));
	if (m < 0) {
		for (k = 0; k >= n; k -= 3) {
			for (k = -5; k < x.a; k += 4) {
				i = n;
				while (i--) {
					p[i*n] *= (sta[k].ti ^ stv);
					sa[i<<1] *= (w.ui << 15);
					p -= 2;
					gi += gm[k][i*5+k];
				}
				gla[k*4+1] = gm[n-k][j] + n;
			}
			y[n-k].a = k * 7;
			gda[k+n] -= gi * n;
			*gp += (((sta[c].ti & 1) != 0) - (gss.f2 != 0 ? (i | 256) : (-256 ^ 32767)));
		}
	}
	else {
		if (!((!(*p++)) || ((7 % c) >= -128))) {
			while (((3 > 0177) && (!(sl >= 65536L))) || ((l < y->b) && (!(guc > ca[1])))) {
				*p ^= f0(2L, 0xffff, gb);
				do {
					y->arr[(char)j] = gi * n;
					y->arr[-j] = y[j+k].a + n;
					y->a = ((128 - y->arr[1]) / 7);
				} while (*s++);
				a[2] &= ((-2.0) <= 0 ? (y - gsa) : ((x.f2 >> 15) * (10 != 127 ? '\0' : u)));
			}
			q[(~ (gl ? '\0' : gu))] |= (65535L / -65536L);
			gi <<= (stv = j);
			if (su >= '\0') goto L2;
		}
		else {
			if ((y->nx == y) >= h)
				w.ui &= (gsp->nx->a ^ ca[c]++);
			else if ((unsigned)x.arr[j-1])
				u <<= (((*q++ & 0x4000) != 0) >= 0x7fffffffL);
			else
				gc++;
		}
		x.a--;
	}
out:
	return (.5);
}

