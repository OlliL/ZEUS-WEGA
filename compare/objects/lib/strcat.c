/* strcat.c: over strlen and strcpy */
char *strcpy();
char *strcat(to, from) char *to, *from; { strcpy(to + strlen(to), from); return to; }
