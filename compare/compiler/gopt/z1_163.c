struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
int v4141 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);

char t0(l, f)
long l; float f; 
{
	register int n;
	char c;
	register double d;
	int *p;
	int i;
	struct b6 z;
	char *s;
	register unsigned u;
	struct s *y;
	int (*g)();
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	for (i = 0; i <= 100; i++) {
		ca[(unsigned)i] -= gs[i*4+1] + n;
	}
L1:
	j = gi;
	while (j++ < x.a) {
		if (gsa[j].a == gs[(char)j]) goto out;
		sta[j+i].ti = j;
		if (gla[j+1] > 0) break;
	}
	return;
L2:
	if (((*s++) < 1024) && (((~ 31) >= 0x8000) && (1000)))
		gda[c] = gda[k+2];
	else if (*s <= 0)
		sl %= (((j * 16L) - (*s & y->arr[u])) << 15);
	else
		gb.y *= (u + ((gs[j] ? 9 : 'a') % (x.arr[j-1] >> 8)));
out:
	;
}

struct s *t1(l, s, p, d, y)
long l; register char *s; register int *p; register double d; struct s *y; 
{
	int (*g)();
	register int n;
	register char c;
	struct b6 z;
	float f;
	unsigned u;
	int i;
	register int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[3]; double da[3]; struct s x; union u w; static int stv = 3;

	if ((gc >= 5) || (((n ^= 16) + (j >> 1)) <= 4096))
		p ++;
	else if ((u - gu) > 0xffff)
		y->f1 = ((d = 100));
	else
		k ^= (((long)si + (128 + a[c])) * (i += (w.uc[u] > gs[u] ? v : 32767)));
L1:
	k = -5;
	while (*p++ != k) {
		sta[k+i].ti += gl + m;
		i = gi;
		while (i--) {
			if (gda[i*5+k] != sa[i]) goto out;
			gm[i+k][2] *= l * 3;
			ca[i*4+1] = gs[i*4+1];
			for (k = -5; k != 100; k += 4) {
				gm[k][(unsigned)k] += k;
			}
		}
	}
	if (!((gu != 0 ? (x.f1 + u) : c) <= 0)) goto L1;
	x = i ? gss : *y;
	return;
L2:
out:
	;
}

