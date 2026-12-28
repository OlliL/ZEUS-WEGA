/* perror.c: the number only */
#include "tio.h"
extern int errno;
perror(s) register char *s; { int e; e = errno; while (*s) _flsbuf(*s++, tiob + 1); _flsbuf(':', tiob + 1); _flsbuf('0' + e / 10, tiob + 1); _flsbuf('0' + e % 10, tiob + 1); _flsbuf('\n', tiob + 1); return e; }
