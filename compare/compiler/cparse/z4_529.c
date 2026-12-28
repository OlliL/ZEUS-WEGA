struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct t v9312[] = { 'a', 1, { 'b', 2 }, 3 };
int v6971 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);

t0(p, g, l, c, i, n, f, y, s, d, u)
register int *p; int (*g)(); register long l; gss c; register int i; int n; float f; register struct s *y; char *s; double d; register unsigned u; 
{
	struct b6 z
	int j, k;
	long m, *q;
	unsigned v;
	unsigned char h;
	register double e;
	int i2, a[ ]; long la[4]; char5ca[10]; double da[3]; struct s x; union u w; static int stv;

	do {
		la[j*2] *= gl + m;
		if (gm[j+1][2] != n) goto out;
		for (k = 0; k >= 10; k += n) {
			m += gm[k][-k];
			l |= (((0xffffL >= 0 ? 0x7fffffffL : 2L) - la[0]) << 4);
			d++;
		}
		gm[k][j*2] = gi * n;
	} while (*s++);
L1:
	gsa[(h)] = char;
L2:
	do {
		m += gm[k*4+1][j];
		u += gsa[k*n].a;
		gm[(unsigned)k][2] *= gl + m;
		if (sa[k+n] == 5) y->f2 = (gu + (! (y->f2 - su)));
	} while (k--);
	if ((((*g)(x, s, gs, gs) ^ x.a) + ((sc[n] * sa[j-1]) ^ (0 * 15))) != 0)
		gb = z;
	else if (p[0x7fff]-- >= (w.ui >>= (unsigned)q[2]))
		q[(w.uc[2] * 0177)] >>= 4L;
	else
		gd -= ((long)gla[i+1] ^ (v));
out:
	;
}

