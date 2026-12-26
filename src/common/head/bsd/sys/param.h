/*
 * param.h: what programs of BSD take from it. The limits are those of ZEUS and WEGA.
 */

#ifndef _SYS_PARAM_H_
#define	_SYS_PARAM_H_

#include <sys/types.h>
#include <signal.h>

#define	NOFILE		20		/* open files of a process */
#define	NCARGS		5120
#define	MAXPATHLEN	256
#define	MAXHOSTNAMELEN	64

#ifndef NULL
#define	NULL		0
#endif

#define	MIN(a,b)	(((a)<(b))?(a):(b))
#define	MAX(a,b)	(((a)>(b))?(a):(b))

#endif
