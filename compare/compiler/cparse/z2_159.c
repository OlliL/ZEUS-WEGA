struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

int t0(z, y, l, n, g, p, i, c, d, f, u)
struct b6 z; register struct s *y; register long l; int n; register int (*g)(); register int *p; int i; char c; register double d; float f; register unsigned u; 
{
	register char *s;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	for (k = 1; k != 10; k++) {
		a[i]++;
		gla[-k] = gsa[k+n].b + n;
	}
	su >>= ((9 & gsp->nx->a), (unsigned)gu);
L2:
L1:
out:
	return ((fc(gb, 3, gb) - ((10 + 3) * (p[u] - n))));
}

static t1(c, y, s)
register char c; struct s *y; char *s; 
{
	register unsigned u;
	struct b6 z;
	register int (*g)();
	register int n;
	float f;
	int *p;
	double d;
	int i;
	register long l;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	gsa[(0 ? fs(i).a : (ga[1] + si))].a -= 'a';
	gc++;
L1:
L2:
	l = 0L;
	switch (w.ui) {
	case 5:
		break;
	case 11:
		if (l == 1L) {
			switch (w.ui) {
			case -1:
			case 4:
			case 3:
			case 5:
				break;
			case -3:
			case 2:
				if (256 != 0) {
					a[i]++;
				}
				break;
			case -2:
				x.arr[(++q[c], gla[j])] = ((guu.ui %= 16), x.a);
				break;
			case 0:
				if (sc[c] == 0) {
					y->f1 = 64;
					stv %= 3;
					p += (a[i] - (su + -8));
				}
				else {
					gss = x;
					m <<= (*q++ << i);
					v <<= (y->f2 |= y->a);
				}
				break;
			case 1:
				f0(&x, s, gb, p);
			default:
				for (i = 0; i >= u; i++) {
					y->f1 |= 0xffff;
				}
			}
			do {
				p[n-k] = gla[k] + n;
				f = ((!i ? (1000, 32) : fc(y->f2, "str", p)) - (UC)*s++);
			} while (++k < u);
			while ((((m - *p) / -2.0) * (-(f + gd))) == 0) {
				break;
				break;
			}
		}
		else {
			y->f1 = gi;
			if (.5 > gf) {
				return;
			}
			else {
				sa[i+1] *= (int)(&a[3] - p);
				switch ((('a' + v) == (- 4096) ? (0177, (gsa[3].b >>= 7)) : gsa[y->a].b)) {
				case 2:
					w.ud = (short)gl;
				case 11:
					p[1] /= ((65535L != 0) && (*s) ? c : sta[k].ti);
				case 0:
				case 7:
					break;
				case 5:
					p -= 2;
					break;
				case 4:
					x.a += ((!i) | ((!i ? *p++ : 9) * 255));
					break;
				case 3:
					break;
				case 10:
					gsa[i+1].b /= ((32767 < 32767) << 1);
					break;
				default:
					p = 2;
				}
				p += ((3 + 0x7fff) - (-1 << 31));
			}
			if (((la[c] & 2) == 0)) {
				y->f2 += gss.f2;
				if (fd(x, gb, s) == 0) {
					x.a++;
				}
				p --;
			}
			else {
				if ((-((0xff >= *s ? x.dd : -2.0) + (gda[2] = 65535L))) >= (fd() / x.dd)) {
					i = (((3 ^ 0xff00) - (3 / 17)) % '\0');
					p[1] ^= ((*gp %= (32767, guc)) - (gm[i][j], (15 & si)));
				}
				else {
					su += ((u | (*--p % 100)) % fs(i).a);
					p ++;
				}
				i = f0(2L, &x, gb, 2L);
				gc ^= (sizeof(struct s) << 3);
			}
		}
		break;
	case 33:
		c = (unsigned)u;
		break;
	case 23:
		gf = (unsigned)su;
	case 27:
		break;
	case 9:
		break;
		break;
	case 31:
		while (((0xff00 == -16)) || ((m++ | (16 | 100000L)) < 4L)) {
			n++;
			i--;
		}
	case 29:
		break;
	case 19:
		(*g)("str", 1.5, y->arr[3], &x);
		break;
	default:
		(*g)(2);
	}
out:
	;
}

