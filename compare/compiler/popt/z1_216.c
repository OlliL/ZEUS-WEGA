struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

float t0()
{
	register long l;
	register double d;
	register char *s;
	char c;
	struct b6 z;
	struct s *y;
	unsigned u;
	register int n;
	float f;
	register int *p;
	int (*g)();
	register int i;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	k = gi;
	while (--k >= 0) {
		p -= 2;
		ga[(char)k] = (4 >> 15);
		*q = (((- l) | 0xffffL) - ((la[3] - y->b) ^ gsa[i].a));
	}
L2:
L1:
	c = (su & (gsp->nx->a = (short)gc));
	n++;
	if ((!((p) || (127 > 0xff00))) && (y == gsp)) {
		{  int i; register char *s; static long l; long j; i = (w.ui = (y->f1 << n)); s = gs; j = l; ga[i] = j; }
		for (p = ga; p < &ga[5]; p++) {
			m += gda[j];
			if (sta[3*j].ti < 5) goto out;
			gm[j*5+k][j] += 0;
		}
	}
out:
	return (((i < -16) && (*s <= 0) ? (da[0] - (8 ? f : gd)) : f));
}

int t1(g, y, u, p, c)
register int (*g)(); struct s *y; unsigned u; register int *p; char c; 
{
	struct b6 z;
	register double d;
	int n;
	long l;
	register char *s;
	register int i;
	float f;
	register int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L2:
L1:
	switch ((unsigned)e) {
	case 7:
		gi >>= ((- (gsa[k].a / m)), 0xff);
	case 5:
		if (0xff > gu) {
			break;
			gs[((32767 <= 0 ? 2L : 17) + (c & ~0x10))] = ((256 == v), (!i));
		}
		break;
	case 10:
	case 9:
		if ((da[n] = ((su & 0x80) == 0)))
			p[1] -= (*g)(gs, 3);
		else if ((p != &a[2]) || ((gsa[i+1].b -= l)))
			k += j--;
		else
			gu = gu;
		break;
	case 0:
		switch (((-2, 9) != fc(2L, 2L, &x) ? (c ? 1024 : 0x8000) : (c >= 0 ? v : (-1L ? x.a : *p++)))) {
		case 7:
			if (*s == 0) {
				i = 1;
				while (*p++ != i) {
					gm[3*i][j] *= y[-i].a;
					if (y->arr[i*4+1] > 5) goto out;
					si += sta[(unsigned)i].ti;
					y->a = (++n >> 7);
				}
			}
			else {
				fl(gb, (gss.f2), gb, s);
			}
			break;
		case 2:
			if ((((i ? y->f1 : si) - (1e10 ? sta[i+1].ti : 0x7f)) * (0xffff0000L - (gb.y * -128))) == 0) {
				return(((((gss.f2 > 32767) + u) & 0x4000) != 0));
			}
			break;
		case 6:
			f0(p, "str", 2L);
			break;
		case 0:
			*y = x;
		case 9:
			p ++;
			break;
		case 3:
			do {
				gsa[k*n].a = ga[k*4+1];
				ca[3*k] += 0;
			} while (k--);
			break;
		case 5:
		case 11:
			if (s != 0) goto L2;
			break;
		}
		break;
	case 3:
		if (i != 3) {
			do {
				m += y->arr[i+k];
				y->arr[i+1] = 0;
				ga[i-1] -= 0;
			} while (++i < u);
		}
		break;
	case 11:
		return(j);
	case 1:
	case 4:
		break;
	case 8:
		d--;
	default:
		a[u] >>= gm[2][(unsigned)x.dd];
	}
	gsp->nx->a |= ((k > 17 ? (255 ^ x.f1) : (gb.y > 15)) - x.c);
out:
	return (y->arr[((0x7f & 2) != 0)]);
}

