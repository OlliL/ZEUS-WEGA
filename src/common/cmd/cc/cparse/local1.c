# include "mfile1"

static char sccsid[] = "@(#)local1.c\t1.2  8/28/84 - Zilog Inc";

char *dignames[] = { "0", "1", "2" };	/* a name that starts with one of these gets $ (exname; name is a guess) */

/* the operators whose code depends on the sign of their type */
static
signop( o ){
	return( o == DIV || o == MOD || o == RS || o == ASG DIV || o == ASG MOD || o == ASG RS );
	}

NODE *
cast( p, t ) register NODE *p; TWORD t; {
	/* cast node p to type t */

	p = buildtree( CAST, block( NAME, NIL, NIL, t, 0, (int)t ), p );
	p->in.left->in.op = FREE;
	p->in.op = FREE;
	return( p->in.right );
	}
NODE *
clocal(p) NODE *p; {

	/* this is called to do local transformations on
	   an expression tree preparitory to its being
	   written out in intermediate code.
	*/

	/* WEGA: labels of statics, float and unsigned compares, conversions that change nothing,
	   pointer arithmetic with long operands, char operands of divisions and compares */

	register o;
	register ml, m;
	register struct symtab *q;
	register NODE *r, *l;
	int i;

	l = p->in.left;
	r = p->in.right;


	switch( o = p->in.op ){

	case NAME:
		q = STP(p->sn.rsym);
		switch( q->sclass ){

		case LABEL:
		case ULABEL:
			if( q->slevel ){
				p->in.op = LAB;
				p->tn.lval = 0;
				p->tn.rval = -q->offset;
				}
			}
		break;

	case EQ:
	case NE:
		if( l->in.type == DOUBLE || l->in.type == FLOAT || r->in.type == DOUBLE || r->in.type == FLOAT ){
			p->in.op += FEQ-EQ;
			}
		break;

	case LT:
	case LE:
	case GT:
	case GE:
		if( l->in.type == DOUBLE || l->in.type == FLOAT || r->in.type == DOUBLE || r->in.type == FLOAT ) p->in.op += FEQ-EQ;
		else if( ISPTR(l->in.type) || ISPTR(r->in.type) ) p->in.op += ULE-LE;
		break;

	case PCONV:
		m = l->in.type;
#ifdef SEG
		if( (m == CHAR || m == UCHAR || m == INT || m == UNSIGNED || m == SHORT || m == USHORT) && l->in.op != ICON ){
			p->in.op = o = SCONV;
			break;
			}
		if( l->in.op == ICON ) l->tn.lval &= 0x7f00ffffL;
#else
		if( (m == CHAR || m == UCHAR || m == LONG || m == ULONG) && l->in.op != ICON ){
			p->in.op = o = SCONV;
			break;
			}
#endif
	retype:
		l->in.type = p->in.type;
		l->fn.cdim = p->fn.cdim;
		l->fn.csiz = p->fn.csiz;
		p->in.op = FREE;
		p = l;
		return( p );

	case SCONV:
		ml = p->in.type == FLOAT || p->in.type == DOUBLE;
		m = l->in.type == FLOAT || l->in.type == DOUBLE;
		if( ml ) break;
		if( m ) break;
		while( l->in.op == SCONV && tbytes( l->in.type ) > tbytes( p->in.type ) &&
				l->in.left->in.type != DOUBLE && l->in.left->in.type != FLOAT ){
			l->in.op = FREE;
			p->in.left = l = l->in.left;
			}
		ml = p->in.type;
		m = l->in.type;
		if( l->in.op == ICON ){ /* fold the conversion into the constant */
			long val;

			val = l->tn.lval;
#ifdef SEG
			if( ml == INT && ISPTR(m) ){
				l->tn.lval = (int) val;
				break;
				}
			if( ml == UNSIGNED && ISPTR(m) ){
				l->tn.lval = val & 0177777;
				break;
				}
			if( ml == SHORT && ISPTR(m) ){
				l->tn.lval = (int) val;
				break;
				}
			if( ml == USHORT && ISPTR(m) ){
				l->tn.lval = val & 0177777;
				break;
				}
#endif
			switch( ml ){

			case CHAR:
				l->tn.lval = (char) val;
				break;

			case UCHAR:
				l->tn.lval = val & 0377;
				break;

			case USHORT:
			case UNSIGNED:
				l->tn.lval = val & 0177777;
				break;

			case SHORT:
			case INT:
				l->tn.lval = (int) val;
				break;
				}
			l->in.type = ml;
			}
		else if( l->in.op == MUL && szty( ml ) - szty( m ) == 1 ) l->in.type = ml;	/* the product is long */
		else if( tbytes( ml ) != tbytes( m ) ) break;
		else if( ml != m && signop( l->in.op ) ) break;	/* (long)(ul / 3) is still an unsigned division */
#ifdef SEG
		else if( ISPTR(ml) ) break;
#endif
		if( tbytes( ml ) == tbytes( m ) ) goto retype;
		else {
			p->in.op = FREE;
			p = l;
			return( p );
			}

	case ASSIGN:
		if( r->in.op == SCONV ){
			ml = r->in.type;
			m = r->in.left->in.type;
			}
		break;

	case PVCONV:
		if( nncon( r ) && (i = ispow2( r->tn.lval )) > 0 ){
			p->in.op = FREE;
			r->tn.lval = i;
			p = buildtree( RS, l, r );
			return( p );
			}
	case PMCONV:
		if( r->in.op != ICON ) cerror( "bad conversion", 0 );
		p->in.op = FREE;
		p = buildtree( o == PMCONV ? MUL : DIV, l, r );
		return( p );

	case PLUS:
	case MINUS:
	case MUL:
	case LS:	/* WEGA: pointer arithmetic is done in words */
		if( ISPTR(p->in.type) || ISARY(p->in.type) ){
			if( l->in.type == LONG || l->in.type == ULONG ) l = p->in.left = cast( l, INT );
			if( r->in.type == LONG || r->in.type == ULONG ) r = p->in.right = cast( r, INT );
			}
		break;

	case DIV:
	case MOD:	/* WEGA: a char operand is used without its conversion */
		if( l->in.op == SCONV && bsize( l->in.type ) == SZINT && bsize( l->in.left->in.type ) == SZCHAR ){
			l->in.op = FREE;
			p->in.left = l = l->in.left;
			}
		break;

	case UNARY MINUS:
		if( p->in.type == UCHAR ) p->in.type = CHAR;
		break;
		}

	/* WEGA: a compare of a char with a constant that fits */
	if( logop( p->in.op ) && optype( p->in.op ) == BITYPE )
	if( r->in.op == ICON && l->in.op == SCONV && (l->in.left->in.type == CHAR || l->in.left->in.type == UCHAR) &&
			r->tn.lval >= -256 && r->tn.lval <= 255 ){
		l->in.op = FREE;
		l = p->in.left = l->in.left;
		r->in.type = l->in.type;
		if( !logop( p->in.op ) ) p->in.type = l->in.type;
		}

	return(p);
	}
cisreg( t ) TWORD t; { /* is an automatic variable of type t OK for a register variable */

	return( t==INT || t==UNSIGNED || t==LONG || t==ULONG || ISPTR(t) || t==ENUMTY ||
			t==DOUBLE || t==FLOAT || t==SHORT || t==USHORT );
	}
NODE *
offcon( off, t, d, s ) OFFSZ off; TWORD t; register d, s; {

	/* return a node, for structure references, which is suitable for
	   being added to a pointer of type t, in order to be off bits offset
	   into a structure */

	register NODE *p;

	/* t, d, and s are the type, dimension offset, and sizeoffset */
	/* in general they  are necessary for offcon, but not on H'well */

	p = bcon(0);
	p->tn.lval = off/SZCHAR;
	return(p);

	}

static int inwd;	/* current bit offsed in word */
static int word;	/* word being built from fields */

incode( p, sz ) register NODE *p; register sz; {

	/* generate initialization code for assigning a constant c
		to a field of width sz */
	/* we assume that the proper alignment has been obtained */
	/* inoff is updated to have the proper final value */
	/* we also assume sz  < SZINT */

	word |= p->tn.lval << (SZINT-sz-inwd);
	if( sz+inwd <= SZINT ) inwd += sz;
	inoff += sz;
	if( inwd == 8 ) fprintf( dfile, "\t.byte\t%%%x\n", word>>8 );
	else if( sz == SZINT ) fprintf( dfile, "\t.word\t%%%x\n", word );
	else if( sz == SZLONG ) fprintf( dfile, "\t.long\t%%%lx\n", p->tn.lval );
	else return;
	inwd = 0;
	word = 0;
	}

fincode( d, sz ) double d; register sz; {
	/* output code to initialize space of size sz to the value d */
	/* the proper alignment has been obtained */
	/* inoff is updated to have the proper final value */
	/* on the target machine, write it out in octal! */

	register int *dp, *fp;
	float f;

	dp = (int *) &d;
	fp = (int *) &f;
	if( sz == SZDOUBLE )
		fprintf( dfile, "\t.word\t%%%x\n\t.word\t%%%x\n\t.word\t%%%x\n\t.word\t%%%x\n", dp[0], dp[1], dp[2], dp[3] );
	else {
		f = d;
		fprintf( dfile, "\t.word\t%%%x\n\t.word\t%%%x\n", fp[0], fp[1] );
		}
	inoff += sz;
	}

cinit( p, sz ) register NODE *p; register sz; {
	/* arrange for the initialization of p into a space of size sz */
	struct symtab *q;
	char *s;

	switch( p->in.left->in.op ){

	case ICON:
		incode( p->in.left, sz );
		return;

	case NAME:
		q = STP(p->in.left->sn.rsym);
		if( q->sclass == STATIC && q->slevel > 0 ) fprintf( dfile, "\t.addr\tL%ld\n", q->offset );
		else {
			s = exname( q->sname );
			fprintf( dfile, "\t.addr\t%s\n", s );
			}
		inoff += sz;
		return;

	case LAB:
		fprintf( dfile, "\t.addr\tL%d\n", -p->in.left->tn.rval );
		break;

	default:
		if( ISPTR(p->in.type) ) fprintf( dfile, "\t.addr\t" );
		else fprintf( dfile, "\t.word\t" );
		cprint( p );
		putc( '\n', dfile );
		}
	inoff += sz;
	}

cprint( p ) register NODE *p; { /* print the constant expression p into the .D file (name is a guess) */
	register t, o;
	struct symtab *q;
	char *s;

	o = p->in.op;
	if( (t = optype(o)) == LTYPE ){
		switch( o ){

		case ICON:
			fprintf( dfile, "%d", p->tn.lval );
			break;

		case NAME:
			q = STP(p->sn.rsym);
			if( q->sclass == STATIC && q->slevel > 0 ) fprintf( dfile, "L%ld", q->offset );
			else if( q->sclass == MOS ) fprintf( dfile, "%d", q->offset/SZCHAR );
			else {
				s = exname( q->sname );
				fprintf( dfile, "%s", s );
				}
			break;

		case LAB:
			fprintf( dfile, "L%d", -p->tn.rval );
			break;
			}
		return;
		}
	if( t == UTYPE ){
		cprint( p->in.left );
		return;
		}
	switch( o ){

	case PLUS:
	case STREF:
	case SUBSR:
		if( p->in.left->in.op != STREF ) cprint( p->in.left );
		else cprint( p->in.left->in.left );
		putc( '+', dfile );
		break;

	case MINUS:
		cprint( p->in.left );
		putc( '-', dfile );
		break;

	default:
		cprint( p->in.left );
		}
	cprint( p->in.right );
	}

vfdzero( n ) register n; { /* define n bits of zeros in a vfd */

	if( n <= 0 ) return;

	inwd += n;
	inoff += n;
	if( inwd == 8 ){
		fprintf( dfile, "\t.byte\t%d\n", word );
		sectadd( curloc, 1L );
		}
	else if( inoff%SZINT == 0 ){
		fprintf( dfile, "\t.word\t%d\n", word );
		sectadd( curloc, 2L );
		}
	else return;
	inwd = 0;
	word = 0;
	}

static char extext[128];	/* the external name made by exname */

char *
exname( s ){ /* make a name look like an external name in the local machine */
	register char *p, *q;
	register i;
	char c;

	p = &ntab[s];
	q = extext;
	*q++ = ( (c = *p) == *dignames[0] || *dignames[1] == c || *dignames[2] == c ) ? '$' : '_';
	for( i=1; *p; ++i ){
		if( i > ncharsig ) break;
		*q++ = *p++;
		}
	*q = '\0';
	if( extext[0] == '_' ) extext[ncharsig] = '\0';
	else extext[ncharsig+1] = '\0';
	return( extext );
	}

ctype( type ) TWORD type; { /* map types which are not defined on the local machine */
	switch( BTYPE(type) ){

	case SHORT:
		MODTYPE(type,INT);
		break;

	case USHORT:
		MODTYPE(type,UNSIGNED);
		}
	return( type );
	}

noinit(){ /* curid is a variable which is defined but
	is not initialized (and not a function );
	This routine returns the stroage class for an uninitialized declaration */

	return(EXTERN);

	}

commdec( q ) register struct symtab *q; { /* make a common declaration for q */
	OFFSZ sz;
	char *s;

	lineid();
	sz = tsize( q->stype, q->dimoff, q->sizoff )/SZCHAR;
	s = exname( q->sname );
	fprintf( dfile, ".comm\t%ld,\t%s;\n", sz, s );
	if( sz > 0xfffe ) uerror( "size too large" );
	}

isitfloat( s ) char *s; {
	double atof();
	dcon = atof(s);
	return( FCON );
	}

ecode( p ) NODE *p; {

	/* walk the tree and write out the nodes.. */

	if( nerrors ) return;
	if( p->in.op == CBRANCH && p->in.left->in.op == FREE ){
		p->in.right->in.op = FREE;
		p->in.op = FREE;
		}
	if( p->in.op != FREE ){
	putc( '.', outfile );
	fprintf( outfile, "%d\t%s\n", lineno, ftitle );
	prtree( p );
	}
	}
