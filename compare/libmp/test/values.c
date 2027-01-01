/* mp(3): integers of any length, read with min; the digits are taken off with sdiv (mout: mout.c); the values are those of Python
   case: host: printf '123456789012345678901234567890\n987654321098765432109\n998244359987710471\n' > in
   case: stdin: in */
#include <stdio.h>
#include <mp.h>
MINT *itom();
FILE *fopen();
int bad;
static char *want[][2] = {
	"madd", "123456789999999999999999999999",
	"msub", "-123456788024691357802469135781",
	"mult", "121932631137021795226076817523485749121223746380010",
	"mult neg", "-121932631137021795226076817523485749121223746380010",
	"mdiv q", "124999998",
	"mdiv r", "850308642085140432108",
	"sdiv q", "1272750402189130710322005854",
	"gcd", "324",
	"rpow", "939777062471491767059932765863907121459855263910885423009610756043390138475915548985368981996173798999549",
	"pow", "314870500522755032",
	"msqrt", "351364182882014",
	"itom", "-1234",
	"zero", "0",
	0, 0
};
int nr;

num(s, x, v) char *s; { printf("%s %d", s, x); if (x != v) { printf(" WRONG, not %d", v); bad++; } printf("\n"); }

/* the number against the line of want */
show(x) MINT *x; {
	char b[300];
	register char *p;
	MINT *t;
	short r;

	t = itom(0); move(x, t);
	if (t->len < 0) t->len = -t->len;
	p = &b[299]; *p = 0;
	do { r = 0; if (t->len) sdiv(t, 10, t, &r); *--p = r + '0'; } while (t->len);
	if (x->len < 0) *--p = '-';
	printf("%s %s", want[nr][0], p);
	if (strcmp(p, want[nr][1])) { printf(" WRONG, not %s", want[nr][1]); bad++; }
	printf("\n");
	nr++;
}

main() {
	MINT *a, *b, *m, *c, *d, *t;
	short r;

	a = itom(0); b = itom(0); m = itom(0); c = itom(0); d = itom(0); t = itom(36);
	num("min", min(a), 0); num("min", min(b), 0); num("min", min(m), 0); num("min at the end", min(c), EOF);
	madd(a, b, c); show(c); msub(b, a, c); show(c); mult(a, b, c); show(c);
	msub(itom(0), a, d); mult(d, b, c); show(c);
	mdiv(a, b, c, d); show(c); show(d); sdiv(a, 97, c, &r); show(c); num("sdiv r", (int)r, 52);
	mult(a, t, c); mult(b, t, d); gcd(c, d, t); show(t);
	rpow(b, 5, c); show(c); pow(a, b, m, c); show(c);
	msqrt(a, c, d); show(c);
	show(itom(-1234)); show(itom(0));
	msub(a, a, c); num("a - a", c->len, 0);
	printf("result: %d wrong\n", bad);
	return 0;
}
