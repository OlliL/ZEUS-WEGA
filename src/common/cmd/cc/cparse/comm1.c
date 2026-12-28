# include "mfile1"

static char sccsid[] = "@(#)comm1.c\t1.2  8/28/84 - Zilog Inc";
#include "../mip/common"

	/* uerror and werror with a string to print: their other arguments are ints, a pointer has two words with segments */
uerror2( s, a ) char *s, *a; { /* nonfatal error message */
	++nerrors;
	where('u');
	fprintf( stderr, s, a );
	fprintf( stderr, "\n" );
	if( nerrors > 30 ) cerror( "too many errors");
	}

werror2( s, a ) char *s, *a; {  /* warning */
	where('w');
	fprintf( stderr, "warning: " );
	fprintf( stderr, s, a );
	fprintf( stderr, "\n" );
	}

argsize( p ) register NODE *p; { /* the size of an argument in words */
	int t;

	if( p->in.op == STARG )
		return( (tsize( STRTY, p->in.left->fn.cdim, p->in.left->fn.csiz ) + 7) / SZINT );
	t = p->in.type == FLOAT ? szty( DOUBLE ) : szty( p->in.type );
	return( t );
	}

extern FILE *outfile;

branch( n ) register n; { /* a branch record of the intermediate file */
	fprintf( outfile, "B%d\t\n", n );
	}

	/* mapping relationals when the sides are reversed (optim) */
short revrel[] ={ EQ, NE, GE, GT, LE, LT, UGE, UGT, ULE, ULT };
