/* issue #755: what stands behind a static char of odd size */
static char c1; static int i1; static char c3[3]; static long l1; static char c5[5]; static char *p1;
static struct s { char a; } s1; static struct t { int i; } t1;
f() { static char d; static int j; static char e[7]; static double x; c1 = i1; c3[0] = l1; c5[1] = *p1; s1.a = t1.i; d = j; e[0] = x; }
