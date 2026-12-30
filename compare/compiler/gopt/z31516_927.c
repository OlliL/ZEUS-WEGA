struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct s v1598 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
char *v9644[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
char v2352[] = "abc\n\033\\66";

char t0(n, z, l)
register int n; struct b6 z; register long l; 
{
	int i;
	float f;
	register double d;
	char c;
	register struct s *y;
	register int (*g)();
	register int *p;
	register unsigned u;
	char *s;
	int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	if (0x7fff <= p[i-1]) {
		w = guu;
	}
	else {
		while (fd(s, x, gs, x)) {
			switch (((*gp) * (9, fu(s)))) {
			case 20:
				for (i = -5; i < u; i++) {
					if (gla[i*2] == n) break;
					e /= e;
					ca[i+n] -= y->arr[i];
					l += y[n-i].a;
				}
				break;
			case 10:
				if ((w.ui << 8) > 0) {
					e = -2.0;
					k -= (*gpf)(s, x);
					z = gb;
				}
				else {
					w.ul *= m;
				}
				break;
			default:
				switch ((char)x.b) {
				case 4:
					gl >>= (gc | sl);
					break;
				case 2:
					p = y->arr;
					break;
				case 3:
					p --;
				}
			}
		}
		y->b--;
	}
	while (1024 != 0) {
		w.ul = --su;
	}
	while (((fc(x, 0177, 1024) & 0x80) ^ gu) <= (sizeof(long) << 3)) {
		f--;
		fl(gb, &x, p);
	}
	while ((l - e) < 0) {
		do {
			gm[j][2] -= gi * n;
			a[i]--;
		} while (++j < 100);
		gd -= y->b;
	}
	for (k = 0; k < n; k += 4) {
		if (la[k*5+j] < 5) break;
		gsa[k+n].b = gs[k] + n;
		sta[k<<1].ti = 0;
	}
L2:
L1:
out:
	return (sta[*s].tc);
}

