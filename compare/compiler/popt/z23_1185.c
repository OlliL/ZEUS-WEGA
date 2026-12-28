struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v14 = 0x8000;

float t0(z, i, n, p, y, l, g)
struct b6 z; register int i; register int n; int *p; struct s *y; register long l; int (*g)(); 
{
	register char c;
	register unsigned u;
	float f;
	char *s;
	register double d;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	switch (9) {
	case 25:
		break;
	case 13:
		p ++;
	case 7:
		while (s != 0) {
			if (s != 0)
				u ^= (((unsigned)i & (i * gu)) & (sta[k].ti | sa[0]));
			else if (gu)
				j /= sa[(65536L - *q++)];
			else
				sl += q[y->f1];
			while ((x.arr[i+1] <= (++w.ui & 2)) && (sizeof(long) != 0)) {
				if ((UC)q[x.c] >= 0) {
					s[(-128, (p[k] % 0L))] += gc;
					gd = (gsa[i].a - (gsa[k+2].b ^= 0x10000L));
				}
			}
			if ((f != 0.0) || ((0xff - (5 - n)) <= 4))
				gss.f2 = ((1e10) * ((x.f2 <<= v) << 15));
			else if (*s == 0)
				x.f2 = v;
			else
				gm[u][(! (su + 0xffff))] = ((ca[i] & 0xf0) == 0);
		}
		break;
	case 27:
		break;
	case 35:
		gla[(0xffff - (guu.ui * 1))] = ((1e-3 > -2.0) - y->b);
	case 5:
		if ((*s > 0) || ((x.c) || (!(p != &a[2])))) {
			switch (sa[(!i)]) {
			case 'a':
				for (p = ga; p < &ga[10]; p++) {
					p[(e >= 1.0 ? (2 + v) : (unsigned)sta[u].tc)] >>= ((gsa[k+2].b) & ((!i) << 8));
					u += x.f2;
					sta[(!i ? (*q++ * 0L) : (p < gp))].tc = h;
				}
			case 'b':
				if ((p < gp) && ((short)j < 127))
					*q %= *q++;
				else if (*q++ >= 0x7fffffffL)
					x.f1 |= ((u == 0 ? (x.f1 & s[0]) : 0x7f) - stv);
				else
					gc ^= (sta[1].ti == -128 ? x.f1 : ((k ^ x.arr[u]) & (100 / 256)));
			case 'c':
				h -= 0x8000;
			}
		}
		else {
			if ((*s == 0) || ((m) < -2)) goto L1;
			if (s != 0)
				x.f1--;
			else if (!(((gs[i+1]) || (gi >= 0)) && ((double)gla[i] > 1e-3)))
				*p++ = i;
			else
				(*p)++;
			{  int i; register char *s; static long l; long j; i = (- i); s = gs; j = l; *s++ = i; }
		}
		break;
	case 23:
		break;
		break;
	case 17:
		for (j = gi; j <= 100; j++) {
			u <<= -8;
			for (i = 0; i != n - 1; i += 4) {
				sta[i*5+k].ti += (64 + y->c);
				i = ((0xffff + y->f1) <= 1024);
				gm[k][i*2] -= gl + m;
				sta[-i].ti += sa[3*i] + n;
			}
		}
		break;
	}
	for (i = j; i >= n; i--) {
		sa[i] *= i * 7;
		if (gm[-i][2] < 0) goto out;
		sta[i*4+1].ti = gl + m;
	}
	if (a[u] >= 0) {
		if ((!(-1))) goto L1;
	}
	p[(gss.f2)] -= (!(w.ul != 0x10000L));
	do {
		a[i*4+1] = 0;
	} while (--n);
L2:
L1:
out:
	return ((x.dd + (double)*q++));
}

