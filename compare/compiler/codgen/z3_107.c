struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char *v6344[] = { "one", "two", 0, gs, gs + 3, &gs[2] };
char *v2862[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

double t0()
{
	int i;
	char c;
	char *s;
	register int (*g)();
	register int n;
	struct b6 z;
	double d;
	register unsigned u;
	float f;
	register int *p;
	register long l;
	register struct s *y;
	int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
	switch (u--) {
	case 1:
		if (('\n' > 0x7fff) && (la[2] > 0)) {
			if (-128 <= ((((int)m - (sc[k+2] %= *gp)) & 0x4000) != 0)) {
				if (((su-- + (short)gd) + (guc > 64 ? f0(gb) : -128)) >= 255) goto L1;
			}
			else {
				if ((((u <<= gss.f2) & 2) != 0) > (su & 1)) goto L1;
				p[1] = ((y->arr[u] / (-100.)), (sta[k+2].ti += 1000));
			}
		}
		else {
			e = (fc() | (*q++ << 15));
		}
	case 10:
		h &= (255 | i);
		x.b ^= (((x.f1, -17) * (gss.f2 |= -16)) & ((gl ^ a[n]) % *q++));
		break;
	case 8:
		break;
	case 6:
	case 5:
		i--;
		break;
	case 7:
		z = gb;
		break;
	case 2:
		do {
			gsa[k*5+i].a = gi * n;
			gsa[k].a += gi * n;
			n++;
			for (k = 1; k >= n - 1; k -= 3) {
				gla[(char)k] -= (m <<= gla[i-1]);
				guu.ui |= j;
				if (gla[n-k] < 5) goto out;
				u += gda[k*2];
			}
		} while (l-- > 0);
		break;
	case 9:
		{ extern int ex1; int i; register char *s; static long l; long j; i = x.a; s = gs; j = l; *s++ = i; }
		break;
	case 0:
	case 11:
		x = i ? gss : *y;
	default:
		break;
	}
	for (p = a; p < &sa[n]; p++) {
		gc += (unsigned)da[i+1];
	}
L2:
	if (512 <= (sa[0] | (gf ? 1024 : (w.ud, u)))) {
		if (!(++y->c != 0)) {
			return;
			q[i+1] = 100000L;
		}
		if (*--p >= 0) {
			if (f0(p, 2L)) {
				for (p = ga; p < &sa[10]; p++) {
					gsa[-i].b = gl + m;
					ga[i-1] += (-128 * 5);
				}
				la[i-1] %= fl();
				for (i = 100; i <= n; i -= 3) {
					u = ((gm[i][k+2] < -17) && (*s) ? *s : ('\0' | n));
					y->dd = (double)la[y->arr[i+1]];
					gpf = g;
					*y++ = x;
				}
			}
		}
		q[c] = 2L;
	}
	f0(3, "str", gs, ++stv);
	for (k = 1; k != n; k += 2) {
		if (gm[k][k*n] != n) break;
		do {
			p[i] -= i;
		} while (i--);
	}
out:
	return ((-3.14159));
}

static t1(c, l, i, n, p)
char c; long l; register int i; int n; register int *p; 
{
	float f;
	register double d;
	char *s;
	int (*g)();
	register unsigned u;
	struct s *y;
	struct b6 z;
	int j, k;
	long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	{  int i; register char *s; static long l; long j; i = ((y->f1) + (gu - u)); s = gs; j = l; *s++ = i; }
L1:
L2:
	for (p = a; p < &sa[n]; p++) {
		sta[n-j].ti -= y[(char)j].a;
		if (gsa[j+n].b != 5) goto out;
		u += ga[-j];
	}
out:
	return (i--);
}

