#define	NUMMSGS	123

#ifdef	LINT

/* host: the calls pass one to three arguments, names and numbers alike (an int on WEGA is as wide as a pointer);
   the missing ones are 0, all go as intptr_t */
#    include	<stdint.h>
#    define	WERROR(...)	lwerror_va(__VA_ARGS__, 0, 0)
#    define	lwerror_va(m, a, b, ...)	lwerror((m), (intptr_t)(a), (intptr_t)(b))
#    define	UERROR(...)	luerror_va(__VA_ARGS__, 0)
#    define	luerror_va(m, a, ...)	luerror((m), (intptr_t)(a))
#    define	MESSAGE(x)	(x)

#else

#    define	WERROR	werror
#    define	UERROR	uerror
#    define	MESSAGE(x)	msgtext[ x ]

#endif

extern char	*msgtext[ ];
