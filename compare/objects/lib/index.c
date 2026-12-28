/* index.c */
char *index(s, c) register char *s; int c; { do if (*s == c) return s; while (*s++); return 0; }
