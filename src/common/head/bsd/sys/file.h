/*
 * file.h: for programs of BSD the flags of open, access and lseek.
 */

#ifndef L_SET
#include <fcntl.h>

#define	L_SET		0		/* lseek: absolute offset */
#define	L_INCR		1		/* relative to current offset */
#define	L_XTND		2		/* relative to end of file */

#define	F_OK		0		/* access: does file exist */
#define	X_OK		1
#define	W_OK		2
#define	R_OK		4
#endif
