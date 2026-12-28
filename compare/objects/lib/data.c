/* data.c: the outputs, initialised data and bss */
#include "tio.h"
struct tio tiob[2] = { { 1, 0, 0, 0 }, { 2, 0, TLINE, 0 } };
int _tcount;
char _sobuf[128];
