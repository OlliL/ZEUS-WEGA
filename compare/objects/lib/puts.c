/* puts.c: a line */
#include "tio.h"
puts(s) register char *s; { while (*s) if (_flsbuf(*s++, tiob) < 0) return -1; return _flsbuf('\n', tiob); }
