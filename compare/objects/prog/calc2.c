/* calc2.c: the operations and the output of calc.c */
#include "calc.h"
static int nops[4]; char *names[] = { "plus", "minus", "times", "over" }; int zeros[300];
long add(a, b) long a, b; { nops[0]++; return a + b; }
long sub(a, b) long a, b; { nops[1]++; return a - b; }
long mul(a, b) long a, b; { nops[2]++; return a * b; }
long dvd(a, b) long a, b; { nops[3]++; if (b == 0) { err("division by zero"); return 0; } return a / b; }
err(s) char *s; { errors++; puts(s); }
pl(v) long v; { char b[14]; register int i; int neg; i = 13; b[i] = 0; if (neg = v < 0) v = -v; do b[--i] = v % 10 + '0'; while (v /= 10); if (neg) b[--i] = '-'; puts(b + i); }
tr(c, v, w) int c; long v, w; { pl(v); switch (c) { case '+': puts(names[0]); break; case '-': puts(names[1]); break; case '*': puts(names[2]); break; default: puts(names[3]); } pl(w); }
