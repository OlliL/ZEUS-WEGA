/* getchar of V7 with the stdio.h of its time; wump and arithmetic (08/81) */
/*
 * A subroutine version of the macro getchar.
 */
#include <stdio.h>

#undef getchar

getchar()
{
	return(getc(stdin));
}
