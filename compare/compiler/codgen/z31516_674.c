struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
double v12 = 3.14159; float v12f = 1e10;
char v5569 = '\177', v5569b[3] = { 1, 2, 3 }; short v5569s = -5;
static int v4318[3][2] = { { 1, 2 }, { 3 }, 4 };

unsigned t0(d, s, g)
double d; char *s; register int (*g)(); 
{
	register struct s *y;
	register int i;
	char c;
	float f;
	struct b6 z;
	unsigned u;
	int n;
	register long l;
	int *p;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

L1:
L2:
	for (p = ga; p < &sa[5]; p++) {
		gsa[k*5+j].a += l * 3;
	}
	for (i = -5; i > u; i -= 3) {
		u += gsa[i*4+1].a;
		gi += y[i+k].a;
		gsp->nx->a += (gm[3][k+2], gi);
		if (y->arr[(unsigned)i] != 5) break;
	}
out:
	;
}

char *t1(y, f, p)
struct s *y; float f; register int *p; 
{
	double d;
	float n;
	struct b6 z;
	int (*g)();
	register char c;
	register double u;
	register int i;
	register long l;
	register char *s;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv; x.a--;

L1:
	while ((((0xff & 2), i) - i) > ((-1L) || (sta[2].ti <= 'a') ? (- (*g)()) : 0x7fff)) {
		if (w.uc[2] < 0) goto out;
		if ((si >= 'a') && ((p[1]) && ((short)u))) {
			if ((n, ((su / 0xffff), (UC)u)))
				(*p)++;
			else if ((j ^= (gd ? (k | 0L) : y->f1)) <= 0)
				x.f2 = v;
			else
				gsa[c] = gss;
			if ((p == 0) || (((char)p[1] << 16) == 0xffffL)) {
				do {
					gs[i] += gla[(char)j];
					y[j+k].a = la[(unsigned)j] + n;
					sa[3*j] = j * 12;
				} while (gl != k);
				p --;
				sa[((x.f2) - (64 & i))] ^= *p;
				if (((*s == 0) || (0 < (16 - 5))) && (((p == 0) && (!i)) && (fd(1.5, gb, sa[i+1], gs)))) {
					y = y->nx;
					p ++;
				}
			}
			if (!(((100 | 1024) >= (gd, a[k])) || ((gss.f2) == -128))) {
				(*g)(1.5, gb);
				if (9 >= sa[1]) {
					k = (x.arr[127] - ((*s++ + 255) % 5));
				}
				else {
					h = ((~ (ga[i+1] & 0x8000)) - w.ui);
					d = y->a;
					i &= --i;
				}
			}
		}
	}
	*p++ = ((255 <= 0x8000) << 24);
L2:
	gm[(u <= 4096)][i] %= -16;
	if ((i | sizeof(long)) != (sta[16].tc *= i)) {
		w.ui = (y - gsa);
		la[0xff] %= ((v <<= 9) >= (p >= gp) ? ((10L - x.b) + (x.b ^ gla[k])) : ((int)h * fl(x, 2L)));
		if ((5 <= (gm[3][3] ^ (~ 7))) || (((- gm[2][k+2]) >= (s[k] %= -17)) && ((si + da[3]) == 1e10))) {
			fl(); y = &gsa[3];
			p += -16;
		}
	}
	for (j = 1; j < n - 1; j += 2) {
		do {
			gm[i+k][j] += i * 3;
		} while (*s++);
		j += y->arr[j+i];
	}
out:
	return (s);
}

