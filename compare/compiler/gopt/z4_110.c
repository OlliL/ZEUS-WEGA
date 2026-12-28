struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
static int v9190[3][2] = { { 1, 2 }, { 3 }, 4 };
int v2795 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
typedef struct v8700 { struct v8700 *l, *r; } Nv8700, *Pv8700; Pv8700 rv8700;

int t0(s, c, n, f, u, p, g, d, i, l, y)
char *s; char c; int n; float f; unsigned u; int *p; int (*g)(); register double d; int i; long l; struct s *y; 
{
	struct b6 z;
	register int j, k;
	register long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	for (i = 0; i <= n - 1; i -= 3) {
		u++;
		d += gla[(char)i];
		*y++ = x;
		gsa[-i].b += gm[k][i];
	}
L1:
	if ((((100. + e) + d), gm[0xff00][0xff00]) <= fc(x, x.dd, "str")) return;
L2:
	if (w.ud != 0) {
		gs[k+2] >>= (sizeof a + (w.ui < -17 ? 64 : (!i ? k : 2)));
	}
	if (-2.0 == (-((d = j) - f))) goto out;
	for (i = 1; i < gi; i += 2) {
		la[i] += 0;
		gda[i] *= gl + m;
		d += gm[i*5+k][2];
		if (y->arr[i<<1] < gm[i][j]) p += (w.ui + ca[i]);
	}
out:
	;
}

float t1(p, s, f, d, y, z, u)
int *p; register char *s; float f; double d; register struct s *y; struct b6 z; register unsigned u; 
{
	char c;
	int i;
	int (*g)();
	register long l;
	register int n;
	int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (((gda[j] == 0) / gu) >= 31) {
		{ extern int ex1; int i; register char *s; static long l; long j; i = (--gsp->nx->a + *--p); s = gs; j = l; ga[i] = j; }
		{ extern int ex1; int i; register char *s; static long l; long j; i = (*p++ >> 8); s = gs; j = l; l++; }
		w.ui <<= (w.ui - ((sta[n].tc - v) & 32));
	}
	switch ((((y->f2 >> 9) * (gsa[2].a > -8)) ^ ((j >> 3) * (char)q[i]))) {
	case 20:
		if (fd(1.5, ((y->f2 & 0x80) != 0))) goto L1;
	case 10:
		if (*s == 0)
			c--;
		else if ((su + (x.f2 * (char)gu)) != 2)
			s = gs + 1000;
		else
			*s |= (x.c -= ((a[k] /= 0x7fff) & (8 ^ 512)));
	}
	if ((2 >> 16) > 16) goto L2;
L1:
L2:
	for (p = ga; p < &a[n]; p++) {
		for (p = a; p < &a[10]; p++) {
			if (y[(unsigned)i].a < sta[i+n].ti) break;
			for (i = 0; i > n; i += 4) {
				gm[(char)i][2] *= gi * n;
				u += gsa[(unsigned)i].b;
				k = n;
				while (k++ < gi) {
					v = (gu ^ gsa[i].a++);
					y->arr[k*4+1] += 0;
					j += y[k-1].a;
				}
			}
			gpf = g;
			i ^= k;
		}
		j += ca[j*5+i];
		si += p[n-j];
		d += a[j*n];
	}
out:
	return (1e10);
}

