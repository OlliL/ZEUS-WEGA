struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];

struct s *t0(u, g, z, d, c, l)
unsigned u; int (*g)(); struct b6 z; double d; register char c; long l; 
{
	int *p;
	register int n;
	float f;
	int i;
	char *s;
	struct s *y;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((((sta[1].tc, x.f1) + (-128 - i)) & (- h)) < 0177) {
		gc ^= ((8 << 24) & 0xff);
		switch ((v >> 2)) {
		case 29:
		case 3:
			if (x.f2)
				l %= fl(s, "str", gb, &x);
			else if (p != &a[2])
				p += (*--p);
			else
				si = (((i *= 0x7fff) ^ (s[k] & *s++)) * 32);
		case 7:
			break;
		case 25:
			switch (((1000 & ((u & 0x4000) != 0)) | (y->a &= --gsa[2].a))) {
			case 9:
				e = (ga[i+1] & s[j]);
				break;
			case 0:
				break;
			case 7:
				break;
			case 8:
				break;
			case 11:
				gi--;
			case 3:
				if (!((++sc[j-1] << 9) <= 0))
					gda[i] = (stv |= (unsigned)w.uc[1]);
				else if ((f * gf) <= ((-(1.5 - w.ud)) + (-(k / 3.14159))))
					p = gp;
				else
					u++;
				break;
			case 6:
				if (((int)x.f2) && (('a' * c) > (~ ((la[2] & 2) == 0)))) {
					*p >>= ((- gb.y) ^ (ga[j-1] != w.ui ? (u &= 64) : y->f1));
					u--;
					*q -= 0L;
				}
			case 10:
				switch ((((*gp) & gsa[1].a) + (gd >= 0))) {
				case 'c':
					j &= (*p++);
					break;
				}
			case 1:
				for (i = n; i > 10; i--) {
					if (a[i*4+1] == n) continue;
					gsa[i].a = y->arr[n-i] + n;
					j += y->arr[i*4+1];
					p[i] |= i;
				}
			case 5:
				do {
					gs[k<<1] = l * 3;
				} while (++k < 10);
			}
		case 31:
			while (h++) {
				p -= 2;
				if (guc <= 0) {
					gc += ((h + y->f1) & (*gp * (char)u));
				}
				else {
					gu &= ((d <= -2.0) && (0x7fffffffL > 0));
					j++;
				}
			}
		case 33:
			for (j = -5; j > 10; j += n) {
				gi += p[j+i];
			}
			break;
		case 37:
			su = 128;
		}
		x.c = (++gc | (sa[k] *= (short)gla[0]));
	}
	else {
		for (p = ga; p < &ga[n]; p++) {
			y->c ^= 5;
			gsa[(char)k].a -= i++;
			y->arr[-k] = sta[k].ti + n;
		}
		f0(x, gb);
	}
	x.b = *q;
L2:
L1:
	for (p = a; p < &sa[n]; p++) {
		gsa[n-j].b += gl + m;
		l += ca[j-1];
	}
out:
	return (y);
}

static t1(p, z, i, s, n, g, f, c, l, u, y)
register int *p; struct b6 z; register int i; char *s; register int n; register int (*g)(); float f; register char c; register long l; unsigned u; register struct s *y; 
{
	double d;
	register int j, k;
	register long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv;

	if (f0())
		x = *y;
	else if (*s++ < 1000)
		c += (n << 15);
	else
		x.f1 -= (h > 0177);
L1:
	ga[j] ^= ((4L) || (y->b >= 0xffff0000L) ? ((u ? i : s[1]) | (255 + gss.f2)) : (u & ('\0' - gsa[0].a)));
L2:
	fl(gs);
	if (16L > (m++ * fl(2L, gb, 2L, "str"))) {
		if (gs[2] > '\n') return;
		k = n;
		while (k < n) {
			d += y[k+n].a;
			y[k<<1].a = 0;
			y->arr[k*4+1] -= gi * n;
			sta[k].ti = gl + m;
		}
	}
	for (i = 1; i != n; i -= 3) {
		y->arr[3*i] = gl + m;
	}
out:
	;
}

