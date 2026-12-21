static char sccsid[] __attribute__((unused)) = "@[$]lerror.c\t2.1  05/10/83 17:24:12 - 87wega3.2.";
# include	<stdio.h>
# include	"messages.h"
# include	"lerror.h"
# include	<signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "lproto.h"	/* host */

extern int	lineno;
extern char	ftitle[ ];

/*  iscfile( name )
 *
 *  compares name with sourcename (file name from command line)
 *  if it is the same then
 *    if fileflag is false then print the source file name as a title
 *    return true
 *
 *  otherwise
 *    return false
 */

static enum boolean	fileflag = false;

enum boolean iscfile(char *name)
{
    extern char	sourcename[ ];

    if ( !strncmp( name, sourcename, LFNM ) ) {
	if ( fileflag == false ) {
	    fileflag = true;
	    fprintf( stderr, "\n%.14s\n==============\n", name );
	}
	return( true );

    } else {
	return( false );
    }
}


/*  tmpopen( )
 *
 *  open source message buffer file for writing
 *  open header message file for updating
 *    if open fails, open it for writing
 *  otherwise
 *    initialize header file name and count list from header message file
 *
 *  if opens succeed return success
 *  otherwise return failure
 */

static char	ctmpname[ 1024 ] = "";	/* host: room for the TMPDIR of the host */
char		*htmpname = NULL;

static FILE	*ctmpfile = NULL;
static FILE	*htmpfile = NULL;

static HDRITEM	hdrlist[ NUMHDRS ];

/* host: the header message buffer file (-H) is read by lint2 of WEGA: its records as WEGA writes them, big-endian, an int
   2 bytes, no padding. HDRITEM: hname 0, sname 14, hcount 28 (30 bytes); HRECORD: msgndx 0, code 2, lineno 4, arg1 6
   (name1, char1 at 6, number at 6 and 7), name2 14 (22 bytes); the bytes of arg1 that its type does not set are 0
   here (WEGA: what the stack holds) */
# define WHDRSZ	30
# define WHRECSZ	22

static void put16( unsigned char *b, int v )
{
    b[ 0 ] = (unsigned) v >> 8;
    b[ 1 ] = v;
}

static int get16( unsigned char *b )
{
    return (short) (b[ 0 ] << 8 | b[ 1 ]);
}

static int puthdrs( FILE *fp )
{
    unsigned char b[ WHDRSZ ];
    int i;

    for ( i = 0; i < NUMHDRS; i++ ) {
	memcpy( b, hdrlist[ i ].hname, LFNM );
	memcpy( b + 14, hdrlist[ i ].sname, LFNM );
	put16( b + 28, hdrlist[ i ].hcount );
	if ( fwrite( b, sizeof b, 1, fp ) != 1 )
	    break;
    }
    return i;
}

static int gethdrs( FILE *fp )
{
    unsigned char b[ WHDRSZ ];
    int i;

    for ( i = 0; i < NUMHDRS; i++ ) {
	if ( fread( b, sizeof b, 1, fp ) != 1 )
	    break;
	memcpy( hdrlist[ i ].hname, b, LFNM );
	memcpy( hdrlist[ i ].sname, b + 14, LFNM );
	hdrlist[ i ].hcount = get16( b + 28 );
    }
    return i;
}

static int puthrec( HRECORD *r, FILE *fp )
{
    unsigned char b[ WHRECSZ ];

    memset( b, 0, sizeof b );
    put16( b, r->msgndx );
    put16( b + 2, r->code );
    put16( b + 4, r->lineno );
    switch ( r->code & ~( WERRTY | SIMPL ) ) {
    case DBLSTRTY:
	memcpy( b + 14, r->name2, LCHNM );
	/* FALLTHROUGH */
    case STRINGTY:
	memcpy( b + 6, r->arg1.name1, LCHNM );
	break;
    case CHARTY:
	b[ 6 ] = r->arg1.char1;
	break;
    case NUMTY:
	put16( b + 6, r->arg1.number );
	break;
    }
    return fwrite( b, sizeof b, 1, fp );
}

void tmpopen(void)
{
    extern FILE	*fopen( );


    /* host: the temporary directory of the host (TMPDIR, else /tmp), not the /usr/tmp of WEGA */
    snprintf( ctmpname, sizeof ctmpname, "%s/clint%d", getenv( "TMPDIR" ) && *getenv( "TMPDIR" ) ? getenv( "TMPDIR" ) : "/tmp", (int) getpid( ) );

    catchsig( );
    if ( (ctmpfile = fopen( ctmpname, "w" )) == NULL ) {
	lerror( "cannot open message buffer file", ERRMSG | FATAL );
	return;
    }

    if ( (htmpfile = fopen( htmpname, "r+" )) == NULL ) {
	/* the file does not exist -- create it */
	if ( (htmpfile = fopen( htmpname, "w" )) == NULL ) {
	    lerror( "cannot open header message buffer file", CCLOSE | FATAL |
		     ERRMSG );
	    return;
	} else if (puthdrs( htmpfile ) != NUMHDRS ) {	/* host: the layout of WEGA */
	    lerror("cannot write header message buffer file", HCLOSE | CCLOSE |
		    ERRMSG | FATAL );
	    return;
	}
	/* seek past header list for writing header information */
	if ( fseek( htmpfile, (long) WHDRSZ * NUMHDRS, 0 ) != OKFSEEK ) {	/* host: the size on WEGA */
	    lerror( "cannot seek in header message buffer file", CCLOSE | HCLOSE
		    | FATAL | ERRMSG );
	    return;
	}
    } else {
	/* the file already exists -- initialize header information */
	rewind( htmpfile );
	if ( gethdrs( htmpfile ) != NUMHDRS ) {	/* host: the layout of WEGA */
	    lerror( "cannot read header message buffer file", CCLOSE | HCLOSE |
		    FATAL | ERRMSG );
	    return;
	}
	if ( fseek( htmpfile, 0L, 2 ) != OKFSEEK ) {
	    lerror( "cannot seek in header message buffer file", CCLOSE | HCLOSE
		    | FATAL | ERRMSG );
	    return;
	}
    }
    return;
}


/*  hdrclose( )
 *
 *  write header file name/count list to and close header message buffer file
 */

void hdrclose(void)
{

    rewind( htmpfile );
    if ( puthdrs( htmpfile ) != NUMHDRS ) {	/* host: the layout of WEGA */
	lerror( "cannot write header message buffer file", HCLOSE | ERRMSG );
	return;
    }
    return;
}


/*  lerror( )
 *
 *  lint error message routine
 *  if code is [CH]CLOSE error close and unlink appropriate files
 *  if code is FATAL exit
 */

void lerror(char *message, int code)
{

    if ( code & ERRMSG ) {
	fprintf( stderr, "lint error: %s\n", message );
    }

    if ( code & CCLOSE ) {
	if ( ctmpfile != NULL ) {
	    fclose( ctmpfile );
	    unlink( ctmpname );
	}
    }
    if ( code & HCLOSE ) {
	if ( htmpfile != NULL ) {
	    fclose( htmpfile );
	    unlink( htmpname );
	}
    }
    if ( code & FATAL ) {
	exit( FATAL );
    }

    return;
}


/*  lwerror( )
 *
 *  determines whether a particular message is to be buffered
 *  and if so, calls the appropriate buffer routine
 *    bufhdr( ) for a header file
 *    bufsource( ) for a source file
 *
 *  if not, calls werror( )
 */

/* host: werror and uerror with the arguments of a message by its type in msgtype (STRINGTY, DBLSTRTY: names, CHARTY,
   NUMTY: an int); WEGA passes them all as an int, as wide as a pointer there */
static void werror_t( int msgndx, intptr_t a1, intptr_t a2 )
{
    extern char		*msgtext[ ];
    extern short	msgtype[ ];

    switch( msgtype[ msgndx ] & ~SIMPL ) {
    case DBLSTRTY:	werror( msgtext[ msgndx ], (char *) a1, (char *) a2 ); break;
    case STRINGTY:	werror( msgtext[ msgndx ], (char *) a1 ); break;
    case CHARTY:
    case NUMTY:		werror( msgtext[ msgndx ], (int) a1 ); break;
    default:		werror( msgtext[ msgndx ], (int) a1, (int) a2 ); break;
    }
}

static void uerror_t( int msgndx, intptr_t a1 )
{
    extern char		*msgtext[ ];
    extern short	msgtype[ ];

    switch( msgtype[ msgndx ] & ~SIMPL ) {
    case DBLSTRTY:
    case STRINGTY:	uerror( msgtext[ msgndx ], (char *) a1 ); break;
    default:		uerror( msgtext[ msgndx ], (int) a1 ); break;
    }
}

/* VARARGS1 */
void lwerror(int msgndx, intptr_t arg1, intptr_t arg2)
{

    extern char		*msgtext[ ];
    extern short		msgbuf[ ];

    char		*filename;

    filename = strip( ftitle );

    if ( iscfile( filename ) == true ) {
	if ( msgbuf[ msgndx ] == 0 ) {
	    werror_t( msgndx, arg1, arg2 );	/* host: the arguments by their type (msgtype) */
	} else {
	    bufsource( WERRTY, msgndx, arg1, arg2 );
	}

    } else {
	bufhdr( WERRTY, filename, msgndx, arg1, arg2 );
    }

    return;
}


/* VARARGS1 */
void luerror(int msgndx, intptr_t arg1)
{

    extern char		*msgtext[ ];
    extern short		msgbuf[ ];

    char		*filename;

    filename = strip( ftitle );

    if ( iscfile( filename ) == true ) {
	if ( msgbuf[ msgndx ] == 0 ) {
	    uerror_t( msgndx, arg1 );	/* host: the argument by its type (msgtype) */
	} else {
	    bufsource( UERRTY, msgndx, arg1, 0 );	/* host: the fourth argument 0 (WEGA: what the stack holds) */
	}

    } else {
	bufhdr( UERRTY, filename, msgndx, arg1, 0 );	/* host: the fifth argument 0 (WEGA: what the stack holds) */
    }

    return;
}


# define nextslot(x)	((PERMSG * ((x) - 1)) + (CRECSZ * msgtotals[(x)]))
static int	msgtotals[ NUMBUF ];

/* VARARGS2 */
void bufsource(int code, int msgndx, intptr_t arg1, intptr_t arg2)
{

    extern short	msgbuf[ ],
		msgtype[ ];

    int		bufndx;
    CRECORD	record;

    memset( &record, 0, sizeof record );	/* host: the fields its type does not set (WEGA: what the stack holds) */
    bufndx = msgbuf[ msgndx ];
    if (( bufndx == 0 ) || ( bufndx >= NUMBUF )) {
	lerror( "message buffering scheme flakey", CCLOSE | HCLOSE | FATAL |
		ERRMSG );
    } else {

	if ( msgtotals[ bufndx ] < MAXBUF ) {
	    record.code = code | msgtype[ msgndx ];
	    record.lineno = lineno;

	    switch( msgtype[ msgndx ]  & ~SIMPL ) {

		case DBLSTRTY:
		    ncopy( record.name2, (char *) arg2, LCHNM );
		    /* no break */

		/* FALLTHROUGH */
		case STRINGTY:
		    strncpy( record.arg1.name1, (char *) arg1, LCHNM );
		    break;

		case CHARTY:
		    record.arg1.char1 = (char) arg1;
		    break;

		case NUMTY:
		    record.arg1.number = (int) arg1;
		    break;

		default:
		    break;

	    }

	    if ( fseek( ctmpfile, nextslot( bufndx ), 0 ) == OKFSEEK ) {
		if ( fwrite( (char *) &record, CRECSZ, 1, ctmpfile ) != 1 ) {
		    lerror( "cannot write to message buffer file", CCLOSE |
			    HCLOSE | FATAL | ERRMSG );
		}
	    } else {
		lerror( "cannot seek in message buffer file", CCLOSE | HCLOSE |
			FATAL | ERRMSG );
	    }
	}
	++msgtotals[ bufndx ];
    }

    return;
}


static int		curhdr = 0;
static enum boolean	activehdr = false;

/* VARARGS3 */
void bufhdr(int code, char *filename, int msgndx, intptr_t arg1, intptr_t arg2)
{

    extern char			sourcename[ ];
    extern short		msgtype[ ];

    int		i,
		emptyslot;
    HRECORD	record;

    if ((activehdr == false ) ||
	( strncmp( hdrlist[ curhdr ].hname, filename, LFNM ) != 0 )) {
    /* that is, if we do not have a new (active) header file
     * or if this header file is not the same as the last one
     * see if we have already seen it
     */

	activehdr = false;
	i = curhdr;
	emptyslot = curhdr;

	while( strncmp( hdrlist[ i ].hname, filename, LFNM ) != 0 ) {
	/* that is, while we haven't found a match on the filename */
	    if ( hdrlist[ i ].hname[ 0 ] == '\0' ) {
		emptyslot = i;
		i = 0;
	    } else {
		++i;
		if ( i == NUMHDRS ) {
		    i = 0;
		}
	    }
	    if ( i == curhdr ) {
		if ( hdrlist[ emptyslot ].hname[ 0 ] != '\0' ) {
		    lerror( "too many header files", ERRMSG );
		    return;
		} else {
		    activehdr = true;
		    strncpy( hdrlist[ emptyslot ].hname, filename, LFNM );
		    strncpy( hdrlist[ emptyslot ].sname, sourcename, LFNM );
		    i = emptyslot;
		    curhdr = emptyslot;
		}
	    }
	}
	if ( activehdr == false ) {
	    return;
	}
    }

    /* activehdr is true, curhdr points to current header file name, buffer */
    ++hdrlist[ curhdr ].hcount;
    record.msgndx = msgndx;
    record.code = code | msgtype[ msgndx ];
    record.lineno = lineno;

    switch( msgtype[ msgndx ]  & ~SIMPL ) {

	case DBLSTRTY:
	    ncopy( record.name2, (char *) arg2, LCHNM );
	    /* no break */

	/* FALLTHROUGH */
	case STRINGTY:
	    strncpy( record.arg1.name1, (char *) arg1, LCHNM );
	    break;

	case CHARTY:
	    record.arg1.char1 = (char) arg1;
	    break;

	case NUMTY:
	    record.arg1.number = (int) arg1;
	    break;

	default:
	    break;

    }

    if ( puthrec( &record, htmpfile ) != 1 ) {	/* host: the layout of WEGA */
	lerror( "cannot write to header message buffer file", CCLOSE | HCLOSE |
		FATAL | ERRMSG );
    }

    return;
}


/* unbuffer( )
 *
 * writes out information saved in ctmpfile
 *
 */

void unbuffer(void)
{
    extern FILE		*fopen( );

    extern char		*outmsg[ ],
			*outformat[ ];

    int		i,
		j,
		stop;
    int		perline,
		toggle;

    toggle = 0;	/* host: (WEGA: what the stack holds) */
    enum boolean	codeflag;
    CRECORD	record;

    fclose( ctmpfile );
    if ( (ctmpfile = fopen( ctmpname, "r" )) == NULL ) {
	lerror( "cannot open source buffer file for reading", CCLOSE | FATAL |
		 ERRMSG );
	return;
    }

    for ( i = 1; i < NUMBUF; ++i ) {
	if ( msgtotals[ i ] != 0 ) {
	    codeflag = false;

	    if ( fseek( ctmpfile, (PERMSG * (i - 1)), 0 ) != OKFSEEK ) {
		lerror( "cannot seek in source message buffer file", CCLOSE |
			FATAL | ERRMSG );
		return;
	    }
	    stop = msgtotals[ i ];
	    if ( stop > MAXBUF ) {
		stop = MAXBUF;
	    }
	    for ( j = 0; j < stop; ++j ) {
		if ( fread( (char *) &record, CRECSZ, 1, ctmpfile ) != 1 ) {
		    lerror( "cannot read source message buffer file", CCLOSE |
			    FATAL | ERRMSG );
		    return;
		}

		if ( codeflag == false ) {
		    if ( record.code & WERRTY ) {
			fprintf( stderr, "warning: " );
		    }
		    perline = 1;
		    toggle = 0;
		    if ( record.code & SIMPL ) {
			perline = 2;
		    } else if ( !( record.code & ~WERRTY ) ) {
			/* PLAINTY */
			perline = 3;
		    }
		    fprintf( stderr, "%s\n", outmsg[ i ] );
		    codeflag = true;
		}
		fprintf( stderr, "    (%d)  ", record.lineno );
		switch( record.code & ~( WERRTY | SIMPL ) ) {

		    case DBLSTRTY:
			fprintf( stderr, outformat[ i ], record.arg1.name1,
				 record.name2 );
			break;

		    case STRINGTY:
			fprintf( stderr, outformat[ i ], record.arg1.name1 );
			break;

		    case CHARTY:
			fprintf( stderr, outformat[ i ], record.arg1.char1 );
			break;

		    case NUMTY:
			fprintf( stderr, outformat[ i ], record.arg1.number );
			break;

		    default:
			fputs( outformat[ i ], stderr );	/* host: the format has no conversion here: as text */
			break;

		}
		if ( ++toggle == perline ) {
		    fprintf( stderr, "\n" );
		    toggle = 0;
		} else {
		    fprintf( stderr, "\t" );
		}
	    }
	    if ( toggle != 0 ) {
		fprintf( stderr, "\n" );
	    }
	    if ( stop < msgtotals[ i ] ) {
		fprintf( stderr, "    %d messages suppressed for lack of space\n",
			 msgtotals[ i ] - stop );
	    }
	}
    }

    fclose( ctmpfile );
    unlink( ctmpname );
    return;
}


/*  catchsig( )
 *
 *  prepares to field interrupts with the routine onintr( )
 * catchsig simply returns
 */


void catchsig(void)
{

    if ((signal(SIGINT, SIG_IGN)) == SIG_DFL)
	signal(SIGINT, onintr);

    if ((signal(SIGHUP, SIG_IGN)) == SIG_DFL)
	signal(SIGHUP, onintr);

    if ((signal(SIGQUIT, SIG_IGN)) == SIG_DFL)
	signal(SIGQUIT, onintr);

    if ((signal(SIGPIPE, SIG_IGN)) == SIG_DFL)
	signal(SIGPIPE, onintr);

    if ((signal(SIGTERM, SIG_IGN)) == SIG_DFL)
	signal(SIGTERM, onintr);

    return;

}


/*  onintr( )
 *
 *  cleans up after an interrupt happens 
 *  ignores signals (interrupts) during its work
 */


void onintr(int sig)
{
    (void)sig;	/* host: a handler of the host takes the signal number */

    signal(SIGINT, SIG_IGN);
    signal(SIGHUP, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGPIPE, SIG_IGN);
    signal(SIGTERM, SIG_IGN);

    fprintf( stderr, "\n" );
    lerror( "interrupt", CCLOSE | HCLOSE | FATAL );
    /* note that no error message is printed */

}

/* host: strncpy for the fields of a fixed width without an end mark (gcc's -Wstringop-truncation takes the full width of
   the field for a mistake) */
char *ncopy( char *d, const char *s, int n )
{
    int i;

    for ( i = 0; i < n && s[ i ]; i++ )
	d[ i ] = s[ i ];
    for ( ; i < n; i++ )
	d[ i ] = '\0';
    return d;
}
