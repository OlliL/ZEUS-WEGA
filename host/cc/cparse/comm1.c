# include "mfile1"
# include <stdarg.h>

static char sccsid[] __attribute__((unused)) = "@(#)comm1.c\t1.2  8/28/84 - Zilog Inc";
#include "../mip/common"

int argsize(NODE *p)
{ /* the size of an argument in words */
	int t;

	if( p->in.op == STARG )
		return( (tsize( STRTY, p->in.left->fn.cdim, p->in.left->fn.csiz ) + 7) / SZINT );
	t = p->in.type == FLOAT ? szty( DOUBLE ) : szty( p->in.type );
	return( t );
	}

extern FILE *outfile;

void branch(int n)
{ /* a branch record of the intermediate file */
	fprintf( outfile, "B%d\t\n", n );
	}

	/* mapping relationals when the sides are reversed (optim) */
short revrel[] ={ EQ, NE, GE, GT, LE, LT, UGE, UGT, ULE, ULT };
