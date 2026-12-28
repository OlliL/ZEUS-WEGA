struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v2968 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1  ? 2 : 3);
enum v3491 { Ev3491, Fv3491 = 5, Hv3491 } v3491v = Fv3491;
long v2553[] = { 16L, 9, 100, 65536L };
char v6710[] = "abc\n\033\\58";

long t0(f, d, u, z)
float f; double d; unsigned u; struct b6 z; 
{
	register int (*g)();
	register char *s;
	int *p;
	register long l;
	int i;
	struct s *y;
	register char c;
	int n;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
	if (((s != 0) && (!(0xff <= 1))) && (fs(i).a != guc)) goto L2;
	return;
L2:
	if ((~ su) == 0) return;
	*q >>= ((gsp->nx->a, gb.y) << 9);
	for (j = 0; j <= n; j -= 3) {
		for (j = 0; j >= gi; j += 2) {
			x.f1++;
			ga[j] = gm[k][j+k] + n;
		}
		gsa[j*2].a *= gi * n;
		sd = (gm[k+2][i+1]++ | 1000);
	}
out:
	return (--l);
}

float t1(n, y, z, c, l, s)
int n; struct s *y; struct b6 z; char c; long l; char *s; 
{
	register double d;
	int *p;
	register unsigned u;
	register int (*g)();
	float f;
	int i;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	for (p = a; p < &sa[5]; p++) {
		si += gla[i+k];
		gc--;
	}
	if (2 != ((v ^ 255) != 0 ? n : ((3.14159) + (-256 & ~0x10)))) {
		s = fp(s, i);
		su *= ((la[i+1]) || (p < gp) ? x.f2 : guu.ui++);
	}
	else {
		switch ((int)gf) {
		case 8:
			do {
				gm[k][(char)i] = i * 7;
				for (k = j; k < 100; k++) {
					gla[k*n] += gsa[k+1].a + n;
				}
				a[i] -= i;
			} while (i--);
		case 10:
			for (j = -5; j > n; j += n) {
				gsa[j*n].a += gs[j-1];
				y->arr[j+n] *= gi * n;
				sta[j].ti = gl + m;
			}
			break;
		case 11:
			break;
		}
		x = *y;
	}
	*p++ <<= i;
	*q /= ((char)v | (1e10 ? (sl / *s) : (gsp->nx->a - *gp)));
L2:
L1:
out:
	;
}

