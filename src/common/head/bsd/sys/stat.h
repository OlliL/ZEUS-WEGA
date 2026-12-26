/*
 * stat.h: that of ZEUS and WEGA; there are no symbolic links.
 */

#ifndef S_IFMT
#include "../../sys/stat.h"
#define	S_IFSOCK	0140000
#define	lstat		stat
#endif
