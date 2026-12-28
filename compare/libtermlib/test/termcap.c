/* termlib(3): the entries of a terminal in TERMCAP, the way of the cursor, the delays
   case: env: TERM=tt
   case: env: TERMCAP=tt|mytt|my terminal:co#80:li#24:am:cl=50\E[H\E[J:cm=\E=%+ %+ :up=^K:bs:oc=\101\072x:xx@: */
#include <stdio.h>
#include <sgtty.h>
char *tgetstr(), *tgoto(), *getenv();
extern char PC; extern short ospeed;
char buf[1024], area[200], *ap = area, put[200], *pp;
int bad;

putit(c) { *pp++ = c; }
num(s, x, v) char *s; {
	printf("%s %d", s, x);
	if (x != v) { printf(" WRONG, not %d", v); bad++; }
	printf("\n"); fflush(stdout);
}
str(s, x, v) char *s, *x, *v; {
	register char *p;

	printf("%s <", s);
	for (p = x ? x : "(null)"; *p; p++) if (*p < ' ') printf("^%c", *p + '@'); else putchar(*p);
	printf(">");
	if (x == 0 || strcmp(x, v)) { printf(" WRONG"); bad++; }
	printf("\n"); fflush(stdout);
}

main() {
	char *cl, *cm;

	num("tgetent", tgetent(buf, "tt"), 1);
	num("co", tgetnum("co"), 80); num("li", tgetnum("li"), 24); num("no number", tgetnum("zz"), -1); num("am", tgetflag("am"), 1); num("no flag", tgetflag("zz"), 0); num("cancelled", tgetflag("xx"), 0);
	str("cl", cl = tgetstr("cl", &ap), "50\033[H\033[J"); str("up", tgetstr("up", &ap), "\013"); str("octal", tgetstr("oc", &ap), "A:x"); num("no string", tgetstr("zz", &ap) == 0, 1);
	cm = tgetstr("cm", &ap); str("tgoto", tgoto(cm, 5, 3), "\033=#%");
	str("%d", tgoto("\033[%i%d;%dH", 9, 0), "\033[1;10H"); str("%2", tgoto("%2,%2", 7, 12), "12,07"); str("%3", tgoto("%3", 0, 5), "005"); str("%.", tgoto("%r%.%.", 'a', 'b'), "ab"); str("%%", tgoto("%%%d", 0, 4), "%4");
	ospeed = B9600; PC = 0; pp = put; tputs(cl, 1, putit); num("tputs", pp - put > 6, 1); num("the text", strncmp(put, "\033[H\033[J", 6), 0); num("the delay", pp - put - 6, 50);	/* 50 ms, 1.0 ms a character */
	
	pp = put; tputs("2*x", 3, putit); num("a delay a line", pp - put - 1, 6); ospeed = 0; pp = put; tputs("9x", 1, putit); num("no speed", pp - put, 1);
	printf("result: %d wrong\n", bad);
	return 0;
}
