/* strcmp.c */
strcmp(a, b) register char *a, *b; { while (*a == *b++) if (*a++ == 0) return 0; return *a - *--b; }
