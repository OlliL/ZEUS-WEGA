/* toupper.c: uses the table of ctype_.c */
extern char _ctype_[];
toupper(c) int c; { if (c >= 0 && c < 128 && _ctype_[c + 1] & 2) c -= 'a' - 'A'; return c; }
