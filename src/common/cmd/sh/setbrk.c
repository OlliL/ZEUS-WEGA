static char sccsid[] = "@[$]setbrk.c\t2.1  05/27/84 07:41:54 - Zilog Inc";
#
/*
 *	UNIX shell
 *
 *	S. R. Bourne
 *	Bell Telephone Laboratories
 *
 */

#include	"defs.h"

setbrk(incr)
{
	REG BYTPTR	a=(STRING)(sbrk(incr));
	brkend=a+incr;
	return((INT)(a));
}
