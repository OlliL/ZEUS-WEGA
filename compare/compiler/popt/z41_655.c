struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
typedef struct v7610 { struct v7610 *l, *r; } Nv7610, *Pv7610; Pv7610 rv7610;
long v4421[] = { 9, 2, 512, 15 };
enum v3110 { Ev3110, Fv3110 = 5, Hv3110 } v3110v = Fv3110;
char *v2452[] = { "one", "two", 0, gs, gs + 3, &gs[2] };

char *t0(n, i, s, p, l, c, u)
register int n; register int i; char *s; register int *p; register long l; register char c; register unsigned u; 
{
	int (*g)();
	register struct s *y;
	double d;
	struct b6 z;
	float f;
	int j, k;
	register long m, *q;
	register unsigned v;
	unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	y->arr[k] -= gsp->nx->a;
L2:
L1:
	*--p ^= (-16 | stv);
	if (!(((char)q[j] <= 0xffff0000L) || ((gd / f) >= 1e-3))) {
		g = f0;
		j = 100;
		while (j < n - 1) {
			for (i = 0; i < u; i++) {
				gsa[i+j].b = gi * n;
				ca[((((a[n] & 0x80) == 0) & 0x4000) == 0)] >>= ((int)gss.f2 & j);
				m += la[i+n];
				la[i] -= 0;
			}
		}
		p = &x.a;
	}
	else {
		while (*q != y->b) {
			for (j = 0; j >= n; j += n) {
				sa[j<<1] = 0;
				gs[j] *= gl + m;
				gm[k][n-j] = gl + m;
			}
			m %= (- (ga[1] << i));
		}
		i ^= (y->f1 ^ (0x7f != 0xff));
		*--p <<= (((128 - 0L) ^ (~ 2L)), (a[j] + (y->f2 << i)));
	}
	if (f0(1.5, &x, gb, x) < -8) {
		p --;
		p[1] *= gsa[gsa[k+2].b].a;
		j &= ((gsa[j-1].a | (1024 ^ guu.ui)) & 1);
		da[k+2] = (-2.0 - 1.5);
		i = ((3) && (-8 == 0) ? n : *p++);
	}
	else {
		for (p = ga; p < &ga[5]; p++) {
			gm[k-1][2] = ca[k+1] + n;
			n <<= (y->arr[j-1] <<= ((h >>= *gp) + (32767 + w.ui)));
		}
	}
out:
	return (s);
}

t1(l, c)
long l; register char c; 
{
	register int n;
	register int *p;
	register char *s;
	register struct s *y;
	double d;
	int i;
	register unsigned u;
	float f;
	struct b6 z;
	int (*g)();
	register int j, k;
	long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	if (--sta[k].ti) goto L2;
	if (((('\n' & 0x4000) == 0) >= 1) || (-17 == ((c == 0) - (j >= 127)))) {
		p += (-17 | (128 | u));
		while (((c | su) != 0 ? (((127 * *p) & 1) == 0) : (w.uc[k+2] ? 7 : (*gp & v))) > 10) {
			u |= gu;
		}
		if ((fd(2L, "str") - gf) <= fd()) {
			{  int i; register char *s; static long l; long j; i = (unsigned)gs[i+1]; s = gs; j = l; *s++ = i; }
			if ((si * 128) != 5)
				v %= gu;
			else if (!(((9 * gi) == 4096) || ((sta[3].tc <= 0) || (y->dd > 0))))
				gl %= gla[(w.uc[i+1] >>= w.uc[2])];
			else
				*gp += (unsigned)y->dd;
			gu = ((x.b > 0xffff0000L ? (u > u) : (gd ? 'a' : -256)) << 3);
		}
	}
	else {
		for (p = a; p < &sa[n]; p++) {
			sta[(unsigned)i].ti = sa[i+k];
			si += gsa[i*2].a;
			sa[i<<1] *= gl + m;
		}
		for (i = gi; i >= x.a; i += 2) {
			for (k = 0; k != 10; k += 4) {
				gm[k][k*4+1] = gm[(char)k][2];
				gs[k] *= p[k+1] + n;
				gsa[3*k].b = gi * n;
				gs[n-k] = gl + m;
			}
			a[i*2] = la[(char)i] + n;
			sa[n-i] = (.5, 32);
		}
		for (j = 100; j != n; j++) {
			p = gp;
			la[n-j] = j * 7;
			l += p[j<<1];
			if (gsa[j*4+1].a != 5) q[f0(x)] /= (((unsigned)gu, (v /= gss.f2)) % -1L);
		}
	}
L2:
	gi--;
	p += (unsigned)j;
L1:
out:
	;
}

