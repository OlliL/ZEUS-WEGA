struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
enum v8320 { Ev8320, Fv8320 = 5, Hv8320 } v8320v = Fv8320;
static int v1374[3][2] = { { 1, 2 }, { 3 }, 4 };
char v624[] = "abc\n\033\\7";
struct s v7137 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };

t0(p, c, i, u, s, f, l, y, n, z)
register int *p; char c; register int i; register unsigned u; char *s; float f; register long l; struct s *y; int n; struct b6 z; 
{
	double d;
	register int (*g)();
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	switch ((((u >>= y->f2) % -2) << 2)) {
	case 8:
		f0("str", gb, 3);
		break;
	case 0:
		su = y->f2;
	case 1:
		break;
	case 10:
		if ((gu >> 2) < 0) {
			(*g)();
		}
		else {
			p --;
		}
		break;
	case 11:
		while (((m * l) | ((y->nx == y) >> 9)) > l--) {
			i = f0(gs);
			for (j = 0; j >= 100; j -= 3) {
				if (ga[j-1] < gla[j*n]) continue;
				sa[j*4+1] *= gsa[j*4+1].b + n;
				gsa[(char)j].b += j;
				d--;
			}
		}
		break;
	case 4:
		break;
	case 3:
	case 9:
		for (j = 0; j > n; j++) {
			u += y->arr[3*j];
		}
		break;
	case 5:
		break;
	case 7:
		if (!((*s == 0) <= 3)) {
			f--;
			for (j = -5; j > n - 1; j -= 3) {
				a[j+k] += gl + m;
				la[n-j] = l * 3;
				gm[(char)j][2] -= gi * n;
				gm[k][j+1] += j * 3;
			}
		}
	default:
		if (y->arr[0] <= 512)
			v -= (*s++ * -1);
		else if ((((-2 > 3) || (e != y->dd)) && (fu(gb, sta[i-1].ti, 2L) < 256)) || ('\n' == ((x.f1 * sta[i-1].ti) & (y->f1 | y->f2))))
			e = fd(s, gb, 1.5);
		else
			sd = (double)m;
	}
	gss.f2 += ((unsigned)f * 64);
L1:
	gc <<= (w.ui >> n);
	gpf = g;
	for (i = 0; i >= 100; i -= 3) {
		for (p = a; p < &ga[n]; p++) {
			do {
				if (gsa[k].a == 5) v = y->f2;
				gsa[(char)k].b -= sta[k-1].ti;
			} while (k--);
		}
		gi += gla[-i];
		gs[3*i] = i * 12;
	}
	c = (sizeof a - ((v ^ -1) + sa[c]));
L2:
out:
	return (gi);
}

struct s *t1(c, s, y, z, p, u, d, n, g)
register char c; char *s; register struct s *y; struct b6 z; int *p; register unsigned u; double d; register int n; int (*g)(); 
{
	float f;
	int i;
	long l;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	w.ud = (w.ud = (unsigned)j);
	while (1e10 <= 0) {
		gi++;
		gl++;
		if (fl((u / '\0')) > 0)
			m -= ((da[1]) * 256L);
		else if (((32767 >> 2) ? y->a : (int)la[c]) > (char)h)
			*s *= sizeof(long);
		else
			d -= ((x.dd = l) + ((*g)(16, w.ud, 2L) + gd));
		gs[n] = c;
	}
L2:
	for (p = ga; p < &sa[10]; p++) {
		for (i = 0; i >= n; i += n) {
			a[(char)i] = ga[3*i] + n;
			y->arr[i+n] -= l * 3;
			u += gm[i][j];
			do {
				l += gm[i*n][j];
			} while (*s++);
		}
		do {
			gm[j][2] *= gda[j*2];
		} while (j--);
		gla[j] -= j * n;
		gi += a[j*4+1];
	}
	if (((su - (v |= 17)) > (((x.f2) & 0x80) == 0)) && ((0x7f) < 0)) return;
	p -= 2;
out:
	return (y);
}

