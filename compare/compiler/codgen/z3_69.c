struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
typedef struct v6498 { struct v6498 *l, *r; } Nv6498, *Pv6498; Pv6498 rv6498;
struct s v9710 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
double v4509 = 3.14159; float v4509f = 100.;

char t0(g, z, c, f)
int (*g)(); struct b6 z; char c; float f; 
{
	register unsigned u;
	register double d;
	int n;
	register struct s *y;
	register int *p;
	register int i;
	long l;
	char *s;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L1:
	switch (x.c) {
	case 1:
		if ((y->nx == y) < 10) {
			ca[k] = h;
			break;
			switch (*--p) {
			case 20:
				if (((unsigned)gla[k], gc) <= '\n') {
					p = &a[i-1];
					f++;
				}
				break;
			case 10:
				for (p = a; p < &a[5]; p++) {
					stv >>= ((sizeof a + (x.f1 % -1)) & 4);
					la[3*i] = l * 3;
					gda[n-i] += 0;
				}
				break;
			default:
				gpf = g;
			}
		}
		else {
			while ((!(('\n' ^ x.f2) == 0)) || ((!i) <= 0)) {
				(*g)(2L);
			}
			*--p = w.ui;
			switch (*q) {
			case 'c':
				x.b %= fl(2L, (i %= guc));
				u *= v;
			case 'a':
				while (!((stv-- > ('\n' ^ gu)) && ((-256 < 7) && (la[n] <= x.b)))) {
					sc[gi] -= c;
				}
			case 'x':
				sa[2] |= ((*p++) % 4096);
				f--;
				break;
			case 'b':
				break;
			default:
				if ((~ ((-8 ^ -256) | (~ -2))) <= '\0') goto L2;
			}
		}
	case 5:
		for (k = 0; k > 100; k += 2) {
			d++;
			p[(unsigned)k] = k;
		}
		break;
	case 300:
		if ((('\n' == 0 ? (-e) : x.dd) > 0) || (((512) || (p)) && ((!i) && (4L)))) goto out;
	case 4:
		if ((long)*q++ >= 0) goto out;
		break;
	}
	for (p = a; p < &a[5]; p++) {
		y[i].a = ga[i*n] + n;
	}
L2:
	if (gm[j-1][j-1]-- == 0) goto L2;
out:
	return ((gu ^ ++w.uc[j-1]));
}

struct s *t1(d, i, c, u, z, s, p, l, n, g, f)
register double d; register int i; char c; unsigned u; struct b6 z; register char *s; int *p; register long l; int n; register int (*g)(); float f; 
{
	struct s *y;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	w = guu;
	for (k = gi; k != n; k++) {
		for (j = 0; j != 10; j++) {
			gsa[3*j].a *= gm[k][j*4+1] + n;
			if (p[j+n] > 5) goto out;
		}
		if (gda[k] < 0) continue;
		gi += a[k+j];
	}
out:
	;
}

