/*
 * stdlib.h
 */

#include <sys/types.h>

char	*malloc(), *calloc(), *realloc(), *getenv(), *mktemp();
long	atol(), strtol();
extern	char	*optarg;
extern	int	opterr, optind, optopt;
