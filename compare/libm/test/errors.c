/* arguments out of range: errno and the value the source returns for them */
#include <stdio.h>
#include <math.h>
#include <errno.h>
extern int errno;
extern int signgam;
double gamma(), pow(), exp(), log(), log10(), asin(), acos(), tan(), yn(), y0(), y1(), sqrt(), hypot(), floor();
int bad;

t(s, x, v, e) char *s; double x, v; {
	int n;

	n = errno;
	errno = 0;
	printf("%s: errno %d, %s\n", s, n, x == v ? "value ok" : "value WRONG");
	if (n != e || x != v) {
		printf("%s WRONG: errno %d, not %d, value %g, not %g\n", s, n, e, x, v);
		bad++;
	}
}

main() {
	double x;

	errno = 0;
	t("gamma(-2)", gamma(-2.), HUGE, EDOM);
	t("gamma(0)", gamma(0.), HUGE, EDOM);
	t("pow(-2,.5)", pow(-2., .5), 0., EDOM);
	t("pow(0,0)", pow(0., 0.), 0., EDOM);
	t("pow(0,-1)", pow(0., -1.), 0., EDOM);
	x = exp(709.5); t("exp(709.5)", floor(log(x) * 1000. + .5), 709500., 0);
	t("exp(710)", exp(710.), HUGE, ERANGE);
	t("exp(-10000)", exp(-10000.), 0., 0);
	t("log(0)", log(0.), -HUGE, EDOM);
	t("log(-1)", log(-1.), -HUGE, EDOM);
	t("asin(1.5)", asin(1.5), 0., EDOM);
	t("acos(-1.5)", acos(-1.5), 0., EDOM);
	t("yn(2,0)", yn(2, 0.), -HUGE, EDOM);
	t("y0(0)", y0(0.), -HUGE, EDOM);
	t("y1(-1)", y1(-1.), -HUGE, EDOM);
	gamma(-.5); printf("signgam %d\n", signgam); if (signgam != -1) bad++;
	gamma(-1.5); printf("signgam %d\n", signgam); if (signgam != 1) bad++;
	gamma(3.); printf("signgam %d\n", signgam); if (signgam != 1) bad++;
	printf("result: %d wrong\n", bad);
	return 0;
}
