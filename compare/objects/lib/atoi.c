/* atoi.c: uses the table of ctype_.c */
extern char _ctype_[];
atoi(s) register char *s; {
	register int n, neg;
	while (_ctype_[*s + 1] & 8) s++;
	neg = 0; if (*s == '-') { neg++; s++; }
	for (n = 0; _ctype_[*s + 1] & 4; s++) n = n * 10 + *s - '0';
	return neg ? -n : n;
}
