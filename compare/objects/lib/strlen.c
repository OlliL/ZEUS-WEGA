/* strlen.c */
strlen(s) register char *s; { register int n; n = 0; while (*s++) n++; return n; }
