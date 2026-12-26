/*
 * string.h: the functions of strings and memory
 */

char	*strcpy(), *strncpy(), *strcat(), *strncat(), *strchr(), *strrchr(), *index(), *rindex(), *strpbrk(), *strtok();
char	*strerror();
#define	memcpy(to, from, n)	bcopy(from, to, n)
#define	memcmp			bcmp
