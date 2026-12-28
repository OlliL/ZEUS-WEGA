struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int (*v4211[])() = { f0, 0 };
int v6954 = 7;
long v952[] = { 1024, 15, 15, -65536L };
long v2323[] = { -65536L, '\0', 8, 1 };

char *t0(p, z, c, y, g)
int *p; struct b6 z; char c; register struct s *y; register int (*g)(); 
{
	register long l;
	float f;
	register unsigned u;
	char *s;
	register int n;
	register double d;
	int i;
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv;

	for (p = ga; p < &a[n]; p++) {
		j += sta[3*j].ti;
		ca[j<<1] *= la[j-1];
		f++;
		if (gsa[j].b != gm[j-1][j]) break;
	}
L2:
L1:
	if (!(!((4L < 0) && (x.b)))) {
		ga[j-1] = -16;
		switch (su) {
		case 'b':
		case 'c':
			return;
			break;
		case 'x':
			c |= (gb.y & x.f2);
			break;
		case 'a':
			sa[k+2] <<= ((unsigned)*q++ & 0x80);
			ga[fl()] -= (((u * y->arr[n]) >> (-1)) & (i ^ (gu % -128)));
			break;
		default:
			if (((u & y->f1) ^ 4096) == 1024) goto L1;
		}
		v = ((ga[0] != 0 ? gsa[n].a : (-17 * y->f1)) * u);
	}
	else {
		while (fd(3, ++k) <= e) {
			for (k = j; k >= u; k--) {
				la[k*4+1] -= gi * n;
				a[k] -= gl + m;
				p[k+i] = f0();
			}
			for (p = ga; p < &ga[10]; p++) {
				l += gsa[i+1].b;
				if (gm[k][i+n] < 0) guc <<= ca[u];
				la[-i] *= (100 == 0);
				for (p = ga; p < &sa[5]; p++) {
					a[j+1] -= gi * n;
				}
			}
			fl((int)(&a[3] - p));
		}
		y->c = sc[k+2];
		sc[((short)*s++ / (10 | ca[2]))] %= 15;
		guu.ui >>= (((long)x.f2 & 0x4000) != 0);
		p -= 2;
	}
out:
	return (s);
}

