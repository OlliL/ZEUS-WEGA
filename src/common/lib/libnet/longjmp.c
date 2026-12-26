/*
 * longjmp.c: back to setjmp (setjmp.h), with the mask of the signals of that time.
 */

#include <setjmp.h>

longjmp(env, val)
int *env;
int val;
{

	sigsetmask(*(long *)&env[10]);
	longret(env, val ? val : 1);
}
