struct s { int a; long b; char c; int f1 : 3; unsigned f2 : 9; int arr[4]; double dd; struct s *nx; };
union u { int ui; long ul; char uc[4]; double ud; char *up; };
struct t { char tc; int ti; };
struct b6 { int x, y, z; };
typedef int (*PF)(); typedef struct s S; typedef unsigned char UC;
extern int gi, *gp, ga[10], gm[4][5]; extern long gl, gla[6]; extern char gc, gs[20]; extern unsigned gu; extern double gd, gda[3], fd(); extern float gf;
extern int f0(); extern UC guc; extern struct s gss, *gsp, gsa[3]; extern union u guu; extern struct b6 gb, fb(); long fl(); char fc(); char *fp(); struct s fs(); unsigned fu(); PF gpf;
static int si, sa[8]; static long sl; static char sc[12]; static unsigned su; static double sd; static struct t st1, sta[5];
struct s v4267 = { 1, 2L, 'c', 3, 100, { 1, 2 }, 1.5, &gss };
int v2015 = sizeof(struct s) + (3 << 2) * 5 % 7 - (1 ? 2 : 3);
char v6577 = '\177', v6577b[3] = { 1, 2, 3 }; short v6577s = -5;
long v1907[] = { 17, 'a', 255, 32 };

long t0(g, i)
int (*g)(); register int i; 
{
	int n;
	register struct s *y;
	register double d;
	float f;
	long l;
	unsigned u;
	register char c;
	register int *p;
	struct b6 z;
	register char *s;
	int j, k;
	register long m, *q;
	register unsigned v;
	register unsigned char h;
	register double e;
	int i2, a[5]; long la[4]; char ca[300]; double da[3]; struct s x; union u w; static int stv = 3;

	if (!((su != (gc << 31)) && (65535L >= 0)))
		w.ui <<= (*g)(gb, x, gs, gs);
	else if (((int)*q + 4) < 0)
		c--;
	else
		w.uc[128] = (v, ((guc, sa[i-1]) | ((4096 & 0x4000) != 0)));
L1:
	p += ((sta[k+2].ti & ca[j]) | (short)w.ul);
L2:
	switch (j) {
	case 11:
		x.arr[1] &= guu.ui;
	case 3:
		while ((fd(x, x, m, 3) <= 0) && ((*--p - gss.f2))) {
			p ++;
			a[i]++;
			if (s[1] != 0)
				gb.y *= '\n';
			else if (!((v <= u ? y->f2 : (guu.ui <<= gi)) != 0))
				x.a--;
			else
				y->f2 &= u;
			p += (127 < 100 ? y->f1 : (y->f2 % 'a'));
		}
		break;
	case 31:
		x.f1--;
		break;
	case 23:
		if (c >= '\n') {
			switch (x.b) {
			case 10:
				n++;
				break;
			case 20:
				if (((17 % 9) < 512 ? ((0x7f << 31) - gl++) : 4L) != 0) {
					p -= 2;
					y->arr[i] = j;
				}
			default:
				p += ((x.f1 *= gss.f2) | (15, 31));
			}
			*--p |= (p - gp);
			(*g)(2L, x, s);
		}
		break;
	case 15:
		if ((512 < 0) || (!(!(!i)))) goto out;
		break;
	case 13:
		break;
	case 21:
	case 17:
		p ++;
		break;
	case 29:
		p --;
		break;
	case 39:
		switch (y->f2) {
		case 3:
		case 1:
			gsp->nx->a >>= gm[0][c];
			break;
		default:
			gi >>= y->a;
		}
	}
out:
	return ((((m & (m <= l)) & 2) != 0));
}

