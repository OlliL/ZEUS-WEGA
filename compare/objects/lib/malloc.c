/* malloc.c: from an area of its own, nothing is given back */
static char area[2048]; static int used;
char *malloc(n) unsigned n; { register char *p; n = (n + 1) & ~1; if (used + n > sizeof area) return 0; p = area + used; used += n; return p; }
free(p) char *p; { return 0; }
