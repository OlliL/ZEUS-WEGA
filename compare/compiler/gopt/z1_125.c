struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v5101[] = { 'a', 1, { 'b', 2 }, 3 };
int (*v9061[])() = { f0, 0 };

t0(y, i, s, g)
register struct s *y; register int i; register char *s; int (*g)(); 
{
	unsigned u;
	double d;
	register int *p;
	struct b6 z;
	int n;
	float f;
	long l;
	char c;
	register int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	w.uc[2] -= ((su) <= (UC)u);
	for (i = 100; i > x.a; i--) {
		for (p = sa; p < &ga[10]; p++) {
			if (ca[i*5+k] > 0) break;
			if (gm[i][j] == 0) y->f2 %= (gu - u);
		}
		gm[i*2][2] *= 0;
	}
L2:
	x.arr[j] = gm[n][n];
	if (s[ca[u]] >= 0) {
		switch (((gc == -256 ? x.f1 : s[1]) > 17 ? ((*s++ & gi) | (si ^ 3)) : ((w.ui | n) + p[c]))) {
		case -2:
			if ((da[5], 1024) == (j / gi)) {
				if ((((sa[j-1] ^ *gp) * 256L), y->c) <= ((255 != 127) ^ sta[i-1].ti)) {
					stv &= (i % ga[su]);
					y->b--;
					(*p)--;
				}
			}
			else {
				x.b -= (short)gf;
				v |= ((w.uc[3] >= 0), (guc &= (*s == 0)));
				if ((fc() != 2) || ((17 ^ (64 * 255)) != -8)) {
					gc += ('a' * 17);
					n /= f0();
					w.uc[i-1] |= x.c;
				}
			}
			break;
		case 2:
			switch (m) {
			case 32000:
				if (((!(!i)) && (si >= 1)) && (((UC)l & (p[1] % -2)) != 64)) goto L1;
			case 4:
				while (0xffffL) {
					a[j] |= p[j];
					p ++;
					p --;
				}
			case 5:
				p -= 2;
			case -7:
				i = f0(p, s);
			case 300:
				*--p = ((gs[i-1] >= -128 ? -16 : (100 * -16)) / 1024);
			case 100:
				gb.y = *p++;
			case 1000:
				while (((v < (! ga[2])) || ((512 + i) != 0)) && (fc(2L) >= guc)) {
					i -= ((p[k+2] *= (guc % 'a')) - sa[j]);
					f++;
				}
			default:
				si = ((*gp <<= 5) - (0xff <= 0x8000 ? (guu.ui, 255) : 0));
			}
		case -3:
			for (j = 1; j != n - 1; j += n) {
				j = 100;
				while (*p++ != j) {
					gm[j*4+1][j] = j;
					sa[j<<1] = j * 7;
				}
			}
		case 5:
			gi <<= (*gp);
			break;
		case 1:
			if ((((y->c ^ -16) >> 9) | (fc(gb, x, 3) & 4)))
				gsa[j].b = w.ul;
			else if (guu.ui >= 0)
				d++;
			else
				*p <<= p[k];
		case 3:
			if ((gb.y ? 1e-3 : (4L + (e - -2.0))) == 0) {
				x.a ^= (a[c] ^ ((64 & x.f1) >> 2));
			}
		case 0:
			si %= (i > 1000);
			break;
		default:
			l *= (sizeof(struct s), fc(gb, "str", &x, 17));
		}
	}
	else {
		if (-2 != (UC)y->f2) {
			if ((((m = *q++) * (8 | gm[j][1])) - w.ud) >= 1.5)
				p -= 2;
			else if (!((y->arr[i+1] & (x.f1 &= *p))))
				p += ((v - v) * *p++);
			else
				i++;
			switch (((m & sc[2]) <= -1L ? (1 & y->f1) : (unsigned)e)) {
			case -1:
			case -3:
				break;
			case -2:
				break;
			case 0:
			case 3:
				if ((i != 0) || (((0177 & 100) * 0x7f))) {
					p[1] ^= (((gc << 3) | (x.f2, gss.f2)) + (x.c - (4L)));
					l /= gla[v];
					*gp = (((-16 | gm[0][k+2]) + fs(i).a), gu);
				}
				break;
			case 4:
				a[u] >>= x.arr[(y->a >> 16)];
				break;
			case 1:
				if ((*p++ * stv) > y->c) {
					*--p = gi;
				}
				break;
			case 5:
				u--;
			case 2:
				{  int i; register char *s; static long l; long j; i = 17; s = gs; j = l; ga[i] = j; }
			default:
				while (--n > 0) {
					d++;
				}
			}
		}
		else {
			{  int i; register char *s; static long l; long j; i = k; s = gs; j = l; *s++ = i; }
		}
	}
L1:
	for (j = gi; j <= u; j++) {
		n /= *gp;
	}
out:
	return ((((gss.f2, (sa[i] |= 4096)) & 2) == 0));
}

