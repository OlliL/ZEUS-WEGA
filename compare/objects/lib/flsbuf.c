/* flsbuf.c: a character into the buffer of an output, the buffers written; names that start with an underscore */
#include "tio.h"
extern int _tcount;
static int flushes;
_flsbuf(c, f) int c; register struct tio *f; {
	f->buf[f->n++] = c; _tcount++;
	if (f->n == sizeof f->buf || c == '\n' && f->flag & TLINE) return fflush(f);
	return c;
}
fflush(f) register struct tio *f; {
	register int n;
	n = f->n; f->n = 0; flushes++;
	if (n && write(f->fd, f->buf, n) != n) { f->flag |= TERR; return -1; }
	return 0;
}
_cleanup() { register struct tio *f; for (f = tiob; f < tiob + 2; f++) fflush(f); }
