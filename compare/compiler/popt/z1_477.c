struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
char v8869[] = "abc\n\033\\45";

unsigned t0(g, n, l)
register int (*g)(); register int n; long l; 
{
	unsigned u;
	int i;
	char *s;
	struct b6 z;
	int *p;
	double d;
	float f;
	register char c;
	register struct s *y;
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[10]; double da[3]; struct s x; union u w; static int stv = 3;

	k = -5;
	while (k--) {
		if (a[k-1] == n) goto out;
		gda[3*k] -= gsa[k].b;
	}
	la[(*gp << 9)] ^= (y->b |= 256L);
L1:
	for (k = j; k >= u; k += 2) {
		gla[k<<1] = l * 3;
		if (sta[k+n].ti == 0) break;
		if (p[k*n] > 0) break;
	}
L2:
	if (((y->c > (p - gp)) || (ca[2] <= 0xffff)) || (!(x.f2 > -17))) {
		for (p = a; p < &sa[5]; p++) {
			if (la[i] != 0) h /= (c = (gsp->nx->a ^= x.a--));
			p[i-1] += gl + m;
			if (gsa[i*5+k].b < 5) break;
			gm[(char)i][j] = l * 3;
		}
		for (j = 100; j < 10; j -= 3) {
			m += a[j-1];
		}
		if ((unsigned)*p > (255 & 0x8000)) {
			i = (stv ^ (a[u] % (j * k)));
		}
		else {
			if ((h << 24) <= 512) {
				gpf = g;
				for (j = 100; j >= gi; j -= 3) {
					gm[j][2] *= 0;
				}
			}
			switch ((~ ((c != guc ? guc : 127) * fs(i).a))) {
			case 'x':
				w.ul |= (((unsigned)y->f2 / 65536L), fs(i).a);
				break;
			case 'c':
				while (*s <= 0) {
					guc += s[(su < 16)];
					ga[((128 & -2) / '\n')] += ((*p++ ^= i), (u));
					s[fb(1).y] = (((j >> (j & 7)) | sta[i-1].ti) + 256);
				}
			case 'b':
				m >>= ((m-- & 0x4000) != 0);
			}
		}
	}
	return;
out:
	return (((sc[k] != 0) && (*s == 0) ? x.f2 : ++u));
}

long t1(s, y, i, c, p, f)
char *s; register struct s *y; register int i; register char c; int *p; float f; 
{
	int n;
	register double d;
	struct b6 z;
	int (*g)();
	long l;
	unsigned u;
	int j, k;
	long m, *q;
	unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv;

L2:
	for (p = sa; p < &a[10]; p++) {
		if (gm[i*n][j] > 5) break;
		gs[-i] *= y->arr[n-i] + n;
		ca[i<<1] -= -1;
		for (p = a; p < &a[5]; p++) {
			gi += gsa[i+1].a;
			for (p = ga; p < &ga[10]; p++) {
				d += gla[n-k];
				ca[k+j] *= sta[n-k].ti + n;
				gs[3*k] = k * n;
			}
		}
	}
L1:
	(*p)++;
out:
	return ((p < gp ? (*p, (4L * la[j])) : (m & (gc * y->f1))));
}

