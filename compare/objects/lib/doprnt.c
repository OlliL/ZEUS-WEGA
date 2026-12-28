/* doprnt.c: %d %u %x %o %c %s, l for a long, a width */
#include "tio.h"
static char digs[] = "0123456789abcdef";
static num(v, base, f) unsigned long v; int base; struct tio *f; {
	char b[34]; register int i; i = 0;
	do b[i++] = digs[(int)(v % base)]; while (v /= base);
	while (i > 0) _flsbuf(b[--i], f);
}
/* a long or a pointer: from the pair of registers it was put into (an even register, the high word in it), or from the stack */
#ifndef SEG
#define NR 5
#define ODD 1
#else
#define NR 4
#define ODD 0
#endif
static int *row, *at;
static long two() {
	register int i; long v;
	i = at - row;
	if (i < NR && (i & 1) != ODD) i++;
	if (i + 1 < NR) { v = ((long)row[i + 1] << 16) | (unsigned)row[i]; at = row + i + 2; }
	else { if (i < NR) i = NR; v = ((long)row[i] << 16) | (unsigned)row[i + 1]; at = row + i + 2; }
	return v;
}
_doprnt(fmt, ap, f) register char *fmt; int *ap; struct tio *f; {
	register int c, lng; int w; long v; char *s;
	row = at = ap;
	while (c = *fmt++) {
		if (c != '%') { _flsbuf(c, f); continue; }
		lng = w = 0;
		while (*fmt >= '0' && *fmt <= '9') w = w * 10 + *fmt++ - '0';
		if (*fmt == 'l') { lng++; fmt++; }
		switch (c = *fmt++) {
		case 'd': case 'u': case 'x': case 'o':
			if (lng) v = two(); else if (c == 'd') v = *at++; else v = (unsigned)*at++;
			if (c == 'd' && v < 0) { _flsbuf('-', f); v = -v; }
			num(v, c == 'x' ? 16 : c == 'o' ? 8 : 10, f); break;
		case 'c': _flsbuf(*at++, f); break;
		case 's':
#ifndef SEG
			s = (char *)*at++;
#else
			s = (char *)two();
#endif
			for (c = strlen(s); c < w; c++) _flsbuf(' ', f);
			while (*s) _flsbuf(*s++, f); break;
		case 0: return;
		default: _flsbuf(c, f);
		}
	}
}
