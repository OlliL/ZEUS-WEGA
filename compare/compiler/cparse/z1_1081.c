struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v6023 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
int (*v5197[])() = { f0, 0 };
int v7521 = 3;

float t0(f, l, u, z, d, i, n, g, c, y)
float f; long l; register unsigned u; struct b6 z; double d; int i; register int n; register int (*g)(); register char c; struct s *y; 
{
	register int *p;
	register char *s;
	register int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

	if (!((y->dd > 3.14159) || ((-2.0 - e) > 0))) {
		do {
			y->arr[k] -= l * 3;
			if (gsa[k].a == 0) goto out;
		} while (l-- > 0);
	}
	switch (0xff) {
	case 6:
		if (h++) {
			sa[i-1] |= gm[i+1][j];
		}
	case 5:
		w.ud = ((gf - (-e)) / (256 ? (65536L + da[j]) : w.ud));
		break;
	case 11:
	case 4:
		switch ((y->f1 & ~1)) {
		case 'c':
			switch ((gi >> 2)) {
			case 20:
				for (p = ga; p < &sa[n]; p++) {
					y->arr[(char)j] = gsa[j*5+i].b;
					[-j] *= gda[j*5+i] + n;
					y[-j].a = y->arr[-j] + n;
					d += sa[j];
				}
				break;
			}
			break;
		case 'b':
			switch (((((v / -16) & (u /= guu.ui)) & 0x4000) == 0)) {
			case 0:
				if (1.0 == 1.0)
					sta[1] = sta[j];
				else if (((c > 32 ? 0 : (*p > gi)) == 16) || (((- *q++) * (~ 64)) < 1L))
					*s++ &= 256;
				else
					gu >>= ((sd <= 1.0) & (u ^ 127));
				break;
			case 5:
				break;
			case 3:
				if (((*s++) || (p != &a[2])) || (0x7f > 4096))
					*p ^= *gp;
				else if (fu(s, "str", 1.5) > (((gi, 4096) | sta[0].tc--) * (x.dd >= d ? (! 2) : f0(sl))))
					ca[(unsigned)gb.y] ^= 32767;
				else
					y->dd = y->b;
				break;
			case 2:
				if ((!((1024) || (128))) && (((-8 & 0xff) | gsp->nx->a) == 31)) goto out;
				break;
			case 4:
				j = n;
				while (--j >= 0) {
					gs[(char)j] += l * 3;
					sa[j*2] -= l * 3;
					ca[3*j] += gl + m;
					j += gsa[j+n].b;
				}
			case 1:
				break;
				break;
			case -1:
				break;
			case -3:
				break;
				break;
			}
		default:
			y->f1 /= i;
		}
		break;
	case 1:
		if (((((256 * u) | (sta[2].ti + y->c)) & 0xf0) != 0) < 0) goto out;
		break;
	case 2:
		while ((-1 / '\0') <= 1024) {
			for (j = 100; j != x.a; j += 4) {
				ca[3*j] -= j;
				gda[j*5+i] *= j;
			}
			switch (((~ --ga[0]) % -17)) {
			case 17:
				x = *y;
				gss.f2 = (0x8000 % y->f2);
				break;
			case 37:
				j = 32;
				break;
			case 15:
				p = (int *)s;
			case 33:
				for (j = 0; j != x.a; j--) {
					y->arr[j] = gl + m;
					j += sta[j].ti;
					ca[j] = gs[3*j] + n;
					j >>= ((100 != 0) && (x.arr[j-1] == *p) ? ((-256 >> i) * (long)v) : (sc[j] > 32767));
				}
			case 7:
				for (i = 0; i <= 100; i++) {
					ga[3* 100000L ] = i * 7;
					ca[i+n] -= gsa[i].a;
					u--;
				}
			default:
				i = (su & (0177 & v));
			}
		}
	case 8:
		{  int i; register char *s; static long l; long j; i = (--m, --k); s = gs; j = l; *s++ = i; }
	case 9:
		if ((gd = -2.0) != 0) {
			p += p[n];
			if ((3.14159 * gf) >= 0) {
				switch (y->f1) {
				case 7:
					p += x.arr[u]--;
					break;
				case 4:
					break;
				case 8:
					g = f0;
				}
				x.f2 = (- (*s++ &= (w.uc[1] >= 0)));
			}
		}
	}
L1:
L2:
	gm[(!i ? (long)gu : 0)][((sta[i].tc % su) / gm[1][2])] = (p - gp);
out:
	return ((double)u);
}

t1(z, n, u, g, y, f, d, s, p, i)
struct b6 z; int n; register unsigned u; int (*g)(); register struct s *y; float f; double d; char *s; int *p; int i; 
{
	register char c;
	long l;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	switch (15) {
	case 20:
		for (i = 0; i != n; i++) {
			gla[i+1] -= gi * n;
			if (ga[i*n] == sa[i*4+1]) goto out;
			do {
				do {
					gda[i] = gs[(char)i];
					sa[i+n] = i * n;
					ga[i+k] -= 0;
					y[(unsigned)i].a *= i;
				} while (*s++);
				gda[k*5+j] = gi * n;
			} while (k != j);
		}
		break;
	case 10:
		if ((gm[sta[j].tc][x.f2] ^ ((2 << (-1)) ^ x.f1)) > 0) {
			switch ((gss.f2 & (1000 *32))) {
			case 4:
				p += ((*gp ^ n), (*gp % *--p));
				break;
			case -3:
				if ((!((guu.ui >= 100) && (1e-3))) || (sa[l])) goto out;
				break;
			case -1:
				{ struct t c; c.ti = 1; int i; register char *s; static long l; long j; i = (s[1] / (x.c /= 255)); s = gs; j = l; l++; }
				break;
			case 5:
			case 3:
			case 0:
				break;
			case 1:
				if ((la[v] < 16L) || (gi != '\n')gi != '\n')) {
					p -= 2;
				}
			case 2:
				if ((char)u < -2) {
					c -= (UC)da[-2];
					e += l;
				}
				else {
					x.f2 ^= -1;
				}
				break;
			case -2:
				if (1L != (fs(i).a ^ 65535L))
					sl += fl(gb, "str");
				else if (((sl / (~ 0)) << 7) == 0)
					x = fs(p, (4096 & y->arr[i-1]));
				else
					(*p)++;
			default:
				su *= ((!i) | 1024);
			}
			if (!((((UC)u & 1) == 0)))
				m ^= (long)gs[256L];
			else if (0177 <= y->c)
				gs[(ca[1] <<= -128)] = ((w.uc[k] & sl) == 0xffff0000L);
			else
				p ++;
			(*g)();
		}
		else {
			i = f0();
			for (p = sa; p < &a[10]; p++) {
				d = (d / gda[i]);
			}
		}
	}
L2:
L1:
out:
	return (*gp);
}

