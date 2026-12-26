# include "mfile1"
# include <signal.h>

#ifdef OLD_VX
static char sccsid[] = "@(#)code1.c\t1.2  8/28/84 - Zilog Inc";
#else
static char sccsid[] = "@[$]code1.c\t2.7  08/24/83 14:23:01 Copr. 1981 87wega3.2.";
#endif

int lflag = 0;	/* -l: write .line directives into the .D file */
int pflag = 0;	/* -p: profiling, a counter word for each function */
int strftn = 0;	/* is the current function one which returns a value */
int sectpre = 5;	/* length of the name prefix kept when a section is renamed */
char sectname[3][24] = { "modul_p", "modul_d", "modul_b" };	/* the names of the sections */
long sectsize[3] = { 0, 0, 0 };	/* bytes used in each section */

FILE *Ffile;	/* the file of -F */
long ftnpos;	/* position of the function head in the .I file (rewritten by ftnend) */
FILE *outfile, *sfile;	/* the .I and the .S file */
FILE *dfile;	/* the .D file */
char ifname[50], dfname[50], sfname[50];	/* the names of the output files */
char *ipath, *dpath, *spath;
char ibuf[BUFSIZ], dbuf[BUFSIZ], sbuf[BUFSIZ];
extern int crslab, curloc, ftnno, retlab, regflag;
extern struct symtab *curftn;

#ifdef OLD_VX
char *flerr = "can't access flow file\n";
char *tmperr = "can't access intermediate file\n";

main( argc, argv ) char *argv[]; {
	register int i;
#else
main( argc, argv ) char *argv[]; {
	int dexit();
	register int i;

	if(signal( SIGHUP, SIG_IGN) != SIG_IGN) signal(SIGHUP, dexit);
	if(signal( SIGINT, SIG_IGN) != SIG_IGN) signal(SIGINT, dexit);
	if(signal( SIGTERM, SIG_IGN) != SIG_IGN) signal(SIGTERM, dexit);
#endif
	openfiles( argc, argv );

	for( i=1; i<argc; ++i )
		if( *argv[i] == '-' ) switch( argv[i][1] ){
#ifdef OLD_VX
		case 'f':
			strcpy( ftitle, argv[++i] );
			break;
#endif

		case 'l':
			++lflag;
			break;

		case 'L':
			ncharsig = 8;
			break;

		case 'p':
			++pflag;
			break;

		case 'O':
			++regflag;
			break;

		case 'F':
			fnfile( argv[++i] );
			break;
			}

	i = mainp1();
#ifdef OLD_VX
	fclose( strfile );
#endif

	fclose( outfile );
	fclose( sfile );
	fclose( dfile );
	--lineno;
	lineid();
	return( i );
	}

openfiles( argc, argv ) char *argv[]; { /* -E base: create base.I, base.D and base.S */
	register int i, fd;
	register char *cp;

	for( i=1; i<argc; ++i ){
#ifdef OLD_VX
		if( *(cp = argv[i]) == '-' && *++cp == 'E' ){
			++i;
			ipath = strcpy( ifname, argv[i] );
			ipath = strcat( ipath, ".I" );
			if( (fd = creat( ipath, 0660 )) < 0 ) cerror( tmperr );
			if( (outfile = fdopen( fd, "w" )) == NULL ) cerror( tmperr );
			setbuf( outfile, ibuf );
			dpath = strcpy( dfname, argv[i] );
			dpath = strcat( dpath, ".D" );
			if( (fd = creat( dpath, 0660 )) < 0 ) cerror( tmperr );
			if( (dfile = fdopen( fd, "w" )) == NULL ) cerror( tmperr );
			setbuf( dfile, dbuf );
			spath = strcpy( sfname, argv[i] );
			spath = strcat( spath, ".S" );
			if( (fd = creat( spath, 0660 )) < 0 ) cerror( tmperr );
			if( (sfile = fdopen( fd, "w" )) == NULL ) cerror( tmperr );
			setbuf( sfile, sbuf );
			tpath = strcpy( tfname, argv[i] );
			tpath = strcat( tpath, ".T" );
			if( (strfile = fopen( tpath, "w+" )) == NULL ) cerror( tmperr );
			if( chmod( tpath, 0660 ) ) cerror( tmperr );
			if( unlink( tpath ) ) cerror( tmperr );
			setbuf( strfile, tbuf );
#else
		cp = argv[i];
		if( *cp == '-' && *++cp == 'E' ){
			++i;
			ipath = (char *) strcpy( ifname, argv[i] );
			ipath = (char *) strcat( ipath, ".I" );
			if( (fd = creat( ipath, 0660 )) < 0 ) syserr( ipath );
			if( (outfile = fdopen( fd, "w" )) == NULL ) syserr( ipath );
			setbuf( outfile, ibuf );
			dpath = (char *) strcpy( dfname, argv[i] );
			dpath = (char *) strcat( dpath, ".D" );
			if( (fd = creat( dpath, 0660 )) < 0 ) syserr( dpath );
			if( (dfile = fdopen( fd, "w" )) == NULL ) syserr( dpath );
			setbuf( dfile, dbuf );
			spath = (char *) strcpy( sfname, argv[i] );
			spath = (char *) strcat( spath, ".S" );
			if( (fd = creat( spath, 0660 )) < 0 ) syserr( spath );
			if( (sfile = fdopen( fd, "w" )) == NULL ) syserr( spath );
			setbuf( sfile, sbuf );
#endif
			}
		}
	}

fnfile( s ) char *s; { /* -F s: the names go to the file s */
	++Fflag;
#ifdef OLD_VX
	if( (Ffile = fopen( s, "w" )) == NULL ) cerror( flerr );
	if( !ftitle[0] ){
		if( fprintf( Ffile, "+%s\n", s ) < 0 ) cerror( flerr );
		}
	else if( fprintf( Ffile, "+%s\n", ftitle ) < 0 ) cerror( flerr );
	}

int sectnew = 1;	/* no section has been started yet */
int nsect = 3;	/* the number of sections */
#else
	if( (Ffile = fopen( s, "w" )) == NULL ) syserr( s );
	if( !ftitle[0] ){
		if( fprintf( Ffile, "+%s\n", s ) < 0 ) syserr( s );
		}
	else if( fprintf( Ffile, "+%s\n", ftitle ) < 0 ) syserr( ftitle );
	}
#endif

struct fcon {	/* a floating constant of the .D file, with its label */
	struct fcon *fnext;
	double fval;
	int flab;
	};
#ifdef OLD_VX
static struct fcon *fhash[61];	/* the hash chains */
static struct fcon *fcp;	/* the newest entry */
#else
struct fcon *fhash[61] = { 0 };	/* the hash chains */
struct fcon *fcp = 0;	/* the newest entry */
#endif
int fccnt = 0;	/* entries made (50 of them in each malloc) */
int fcfail = 0;	/* malloc failed */
#ifndef OLD_VX
int sectnew = 1;	/* no section has been started yet */
int nsect = 3;	/* the number of sections */
#endif

fltlab( d ) double d; { /* the label of the floating constant d; crslab if it is new */
	register struct fcon *p;
	register h;

#ifdef OLD_D12M
	return( crslab );	/* v0y (arithmetic): no constant is looked for */
#else
	h = fhashv( &d, 61 );
	for( p = fhash[h]; p; p = p->fnext ){
		if( d == p->fval ) return( p->flab );
		}
	if( fcfail ) fcp = 0;
	else if( fccnt++ % 50 ) ++fcp;
	else fcp = (struct fcon *) malloc( 50*sizeof(struct fcon) );
	if( fcp == 0 ){
		if( !fcfail ){
			werror( "no space for floating constant chain;\t\t\t\t constants duplicated" );
			fcfail = 1;
			}
		}
	else {
		fcp->fval = d;
		fcp->fnext = fhash[h];
		fcp->flab = crslab;
		fhash[h] = fcp;
		}
	return( crslab );
#endif
	}

#ifdef OLD_VX
fhashv( p, n ) double *p; register n; { /* hash of the double at p */
	char *q;
	union { long l; struct { char c0, c1, c2, c3; } c; } u;

	q = (char *) p;
	u.c.c0 = 0;
	u.c.c1 = q[3];
	u.c.c2 = q[1];
	u.c.c3 = q[2];
#else
fhashv( p, n ) char *p; register n; { /* hash of the double at p */
	char *q;
	union { long l; char c[4]; } u;

	q = p;
	u.c[0] = 0;
	u.c[1] = q[3];
	u.c[2] = q[1];
	u.c[3] = q[2];
#endif
	return( u.l % n );
	}

newsect( sec ){ /* start a new section sec (DATA or ADATA) */
	char *cp, *q;
	char buf[4];
	int k, n, len;

	if( sec <= 0 || sec >= 3 ) cerror( "declaring improper section" );
#ifdef SEG
	if( nsect >= 127 ) uerror( "too many sections" );
#else
	if( nsect >= 3 ) uerror( "too many sections" );
#endif
#ifdef OLD_VX
	sectsize[sec] = 0;
#endif
	n = ++nsect;
	cp = &buf[3];
	*cp = 0;
	len = 0;
	while( n ){
		*--cp = n%10 + '0';
		n /= 10;
		++len;
		}
#ifdef OLD_VX
	if( len + sectpre > 21 ) k = 21 - len;
	else k = sectpre;
	q = sectname[sec] + k;
#else
	k = len + sectpre > 21 ? 21 - len : sectpre;
	q = &sectname[sec][k];
#endif
	for( ; *cp; ++q, ++cp ) *q = *cp;
	*q = 0;
	sectnew = 0;
#ifndef OLD_VX
	sectsize[sec] = 0;
#endif
#ifdef SEG
	fprintf( dfile, "\t.psec %s\n", sectname[sec] );
#endif
	if( sec == DATA ) fprintf( dfile, "\t.data\n" );
	else fprintf( dfile, "\t.bss\n" );
	}

sectfull( sec, n ) long n; { /* do n more bytes not fit into the section sec */
	return( 0xfffeL - sectsize[sec] < n ? 1 : 0 );
	}

sectadd( sec, n ) long n; { /* n more bytes in the section sec */
	if( sectfull( sec, n ) ) uerror( "section overflow" );
	else sectsize[sec] += n;
	}

#ifdef OLD_VX
bstart( n, off, regs, fregs ) long off; { /* the head of a function body in the .I file */
#else
bstart( off, regs, fregs ) long off; { /* the head of a function body in the .I file */
#endif
	++ftnno;
	putc( '[', outfile );
	fprintf( outfile, "%ld\t", off );
	fprintf( outfile, "%d\t", regs );
	fprintf( outfile, "%d\t", fregs );
	putc( '\n', outfile );
	}

bend(){ /* the end of a function in the .I file */
	putc( '}', outfile );
	putc( '\n', outfile );
	}

defalign(n) register n; { /* cause the alignment to become a multiple of n */

	n /= SZCHAR;
	if( curloc != PROG && n > 1 ){
		if( sectfull( DATA, 1L ) ) newsect( DATA );
		else if( sectsize[DATA] & 1 ) ++sectsize[DATA];
		fprintf( dfile, "    .even\n" );
		}
	}

getlab(){
	return( crslab++ );
	}

locctr( l ) register l; {
	register temp;
	/* l is PROG, ADATA, DATA, STRNG, ISTRNG, or STAB */

	if( !sectnew && blevel <= 1 && l != curloc && l == PROG && curloc != ISTRNG && curloc != STRNG )
#ifdef SEG
		{
		fprintf( dfile, "\t.psec\n" );
		fprintf( dfile, "\t.code\n" );
		}
#else
		fprintf( dfile, "\t.code\n" );
#endif
	if( l == curloc ) return( l );
	temp = curloc;
	curloc = l;
	return( temp );
	}

deflab( n ) register n; {
	fprintf( outfile, "L%d\t\n", n );
#ifdef OLD_VX
	}

bsscode( p ) struct symtab *p; { /* an external without a value: its place in the .bss (name is a guess) */
	int al;
	long size;

	al = talign( p->stype, p->sizoff ) / SZCHAR;
	if( al > 1 ){
		if( sectsize[ADATA] & 1 ) al = 1;
		else al = 0;
		}
	size = (tsize( p->stype, p->dimoff, p->sizoff ) + 7) / SZCHAR;
	if( size > 0xfffeL ) uerror2( "size of %s too large", &ntab[p->sname] );
	if( ISARY(p->stype) && size == 0 ) uerror2( "warning: empty array declaration - no space reserved" );
	if( sectfull( ADATA, size + al ) ) newsect( ADATA );
	else {
#ifdef SEG
		fprintf( dfile, "\t.psec %s\n", sectname[ADATA] );
#endif
		fprintf( dfile, "\t.bss\n" );
		}
	if( al ) fprintf( dfile, "    .even\n" );
	sectadd( ADATA, size + al );
	defnam( p );
	fprintf( dfile, "\t.=.+%ld\n", size );
	fprintf( dfile, "\t.data\n" );
	lineid();
#endif
	}

#ifdef OLD_D12R
extern int d12rlab;
extern long d12rsize;
#endif
efcode(){
	/* code for the end of a function */
	register int i;
	register struct symtab *p;
	long size;
	long n;

	deflab( retlab );
#ifdef OLD_D12R
	i = 0;
#endif
	if( strftn ){  /* a static area for the returned structure */
		p = curftn;
		i = getlab();
		curftn->sfld8 = i;
		size = tsize( DECREF(p->stype), p->dimoff, p->sizoff ) / SZCHAR;
#ifdef OLD_D12R
		/* vc (gopt): the area is in the data (zeros), behind the function and its switch tables (constfold of ebbo2) */
#else
		if( sectfull( ADATA, size ) ) newsect( ADATA );
		else {
#ifdef SEG
			fprintf( dfile, "\t.psec %s\n", sectname[ADATA] );
#endif
			fprintf( dfile, "\t.bss\n" );
			}
		sectadd( ADATA, size );
		fprintf( dfile, "L%d:\t.=.+%ld\n", i, size );
		fprintf( dfile, "\t.data\n" );
#endif
		}
	bend();
#ifdef OLD_D12R
	if( strftn ){	/* written at the start of the next function (or the end of the file): behind this one's tables */
		d12rlab = i;
		d12rsize = size;
		}
#endif
	lineid();
	}

#ifdef OLD_D12R
int d12rlab = 0;	/* OLD_D12R: the area of the last function, still to be written */
long d12rsize;

d12rput(){
	if( d12rlab ){
		fprintf( dfile, "\t.psec\tdata\n\t.data\n" );
		fprintf( dfile, "L%d:\t.=.+%ld\n", d12rlab, d12rsize );
		d12rlab = 0;
		}
	}
#endif

bfcode( a, n ) struct symtab *a[]; {
	/* code for the beginning of a function; a is an array of
		the entries of the arguments; n is the number */
	register i;
	register temp;
	register r;
	register struct symtab *p;
	OFFSZ off;
	int words, flags, lab;

#ifdef OLD_D12R
	d12rput();
#endif
	lineid();
	locctr( PROG );
	p = curftn;
	if( Fflag ) fprintf( Ffile, "-%s\n", &ntab[p->sname] );
	temp = p->stype;
	temp = DECREF(temp);
	strftn = (temp==STRTY) || (temp==UNIONTY);
	retlab = getlab();
#ifdef OLD_D85
	(void) getlab();	/* v0: two labels more for each function (the PLZ order of troff, zmprint; old/OLDCC.md D85) */
	(void) getlab();
#endif
	if( pflag ){
		lab = getlab();
		fprintf( dfile, "L%d:\n\t.addr\t0\n", lab );
		curftn->offset = lab;
		}
	putc( '{', outfile );
	fprintf( outfile, "%d\t", curftn->symno );
	ftnpos = ftell( outfile );
	fprintf( outfile, "0000\t00000\t0\t\n" );

	off = ARGINIT;

	for( i=0; i<n; ++i ){
		p = a[i];
		words = (tsize( p->stype, p->dimoff, p->sizoff ) + 15) / 16;
		flags = p->sfldb;
		if( p->sclass == REGISTER ){
			temp = p->offset;  /* save register number */
			r = p->stype == DOUBLE ? temp - 16 : temp;
			if( p->sfldc == 2 ){
				p->sclass = PARAM;  /* forget that it is a register */
				p->offset = NOOFFSET;
				oalloc( p, &off );
				p->offset = temp;  /* remember register number */
				p->sclass = REGISTER;   /* remember that it is a register */
				}
			}
		else if( p->sfldc != 1 && oalloc( p, &off ) ) cerror( "bad argument" );
		else if( p->sfldc == 1 ) p->sclass = PARAM;
		}
	}

#ifdef OLD_VX
bccode( n ){ /* called just before the first executable statment */
	SETOFF( autooff, SZINT );
	bstart( n, autooff, minrvar, fminrvar );
#else
bccode(){ /* called just before the first executable statment */
	SETOFF( autooff, SZINT );
	bstart( autooff, minrvar, fminrvar );
#endif
	}

bfend(){ /* "]" into the .I file */
	fprintf( outfile, "]\n" );
	}

defnam( p ) register struct symtab *p; {
	/* define the current location as the name p->sname */

	if( p->sclass == STATIC && p->slevel>1 ) fprintf( dfile, "L%d:\n", (int)p->offset );
	else if( p->sclass == EXTDEF ) fprintf( dfile, "%s::\n", exname( p->sname ) );
	else fprintf( dfile, "%s:\n", exname( p->sname ) );
	}

zecode( n ) long n; {
	/* n integer words of zeros */
	OFFSZ temp;
	register i;

	if( n <= 0 ) return;
	if( n == 1 ) fprintf( dfile, "\t.word\t0\n" );
	else fprintf( dfile, "\t.=.+%ld\n", n*2 );
	temp = n;
	inoff += temp*SZINT;
	}

fldal( t ) unsigned t; { /* return the alignment of field of type t */
	uerror( "illegal field type" );
	return( ALINT );
	}

lineid(){ /* a .line directive for the current line of a .c file (-l) */
	register char *cp;
	int len;

	if( lflag ){
		len = strlen( ftitle );
		if( *(cp = &ftitle[len-1]) == '"' ) --cp;
		if( *cp-- == 'c' && *cp == '.' ) fprintf( dfile, "\t.line %d %s \n", lineno, ftitle );
		}
	}

genswitch(p,n) register struct sw *p; {
	/*	p[0] holds the switch expression, p[1] the default label (>=0 if there is one),
		p[2] to p[n+1] are the cases */
	register i;
	register CONSZ j, range;
	register dlab;
	int swlab;
	long size;
	NODE *q;
#ifdef OLD_VX
	n = n+1;
	range = p[n].sval-p[2].sval;
#else
	int tlab;
	NODE *s, *t, *r;

	range = p[++n].sval-p[2].sval;
#endif
	q = *(NODE **)p;

#ifdef OLD_D6D
	if( range>0 && range <= 3*(n-1) && n>=5 ){ /* implement a direct switch (v0: 3 values per case, n counts one too many) */
#else
	if( range>0 && range <= 3*n && n>=5 ){ /* implement a direct switch */
#ifdef OLD_VX
		NODE *s, *t, *r;
#endif
#endif
		dlab = p[1].slab >= 0 ? p[1].slab : getlab();
		q->tn.lval = -1;
#ifdef OLD_D6D
		if( p[2].sval ){
			t = bcon( 0 );
			t->tn.lval = p[2].sval;
			r = block( MINUS, q, t, INT, 0, INT );
			}
		else r = q;
#else
#ifdef OLD_VX
		if( p[2].sval ) r = block( MINUS, q, bcon( p[2].sval ), INT, 0, INT );
		else r = q;
#else
		r = p[2].sval ? block( MINUS, q, bcon( p[2].sval ), INT, 0, INT ) : q;
#endif
#endif
		t = block( DESC, NIL, NIL, 0, 0, 0 );
		t->tn.lval = range;
		t->tn.rval = swlab = getlab();
		t = block( CM, bcon( -dlab ), t, 0, 0, 0 );
		ecomp( block( SWTCH, r, t, 0, 0, 0 ) );
		fprintf( outfile, "C %d\t%d\t", swlab, dlab );
		locctr( 4 );
		defalign( ALINT );
#ifdef SEG
		if( sectfull( DATA, size = n*4 ) ) newsect( DATA );
#else
		if( sectfull( DATA, size = n+n ) ) newsect( DATA );
#endif
		sectadd( DATA, size );
		for( i=2, j=p[2].sval; i<=n; ++j ){
			fprintf( outfile, "%d\t", j==p[i].sval ? p[i++].slab : dlab );
			}
		fprintf( outfile, "\n" );
		locctr( PROG );
		if( p[1].slab < 0 ) deflab( dlab );
		return;
		}

#ifdef OLD_D6C
	if( n >= 5 ){ /* a search in a table of the values (v0: from 4 cases on, up to 3 compares) */
#else
	if( n >= 4 ){ /* a search in a table of the values */
#ifdef OLD_VX
		int tlab;
		NODE *s, *t;
#endif
#endif
		dlab = p[1].slab >= 0 ? p[1].slab : getlab();
		tlab = getlab();
		swlab = getlab();
		q->tn.lval = -1;
#ifdef OLD_VX
		s = block( DESC, NIL, NIL, NIL, NIL, NIL );
#else
		s = block( DESC, NIL, NIL, 0, 0, 0 );
#endif
		s->tn.lval = n-1;
		s->tn.rval = tlab;
		s = block( SEARCH, q, s, INT, 0, INT );
		t = block( DESC, NIL, NIL, 0, 0, 0 );
		t->tn.lval = n-1;
		t->tn.rval = swlab;
#ifdef OLD_VX
		t = block( CM, bcon( -dlab ), t, 0, 0, 0 );
		ecomp( block( SWTCH, s, t, 0, 0, 0 ) );
#else
		r = bcon( -dlab );
		t = block( CM, r, t, 0, 0, 0 );
		r = block( SWTCH, s, t, 0, 0, 0 );
		ecomp( r );
#endif
		locctr( 4 );
		defalign( ALINT );
#ifdef SEG
		if( sectfull( DATA, size = n*(SZPOINT+SZINT)/SZCHAR ) ) newsect( DATA );
#else
		if( sectfull( DATA, size = n*SZLONG/SZCHAR ) ) newsect( DATA );
#endif
		sectadd( DATA, size );
#ifdef OLD_D6T
		/* v0: the values go to codgen with the targets, which writes the two lists together */
		fprintf( outfile, "V %d\t%d\t%d\t", swlab, dlab, tlab );
		for( i=2; i<=n; ++i ) fprintf( outfile, "%ld\t", p[i].sval );
		fprintf( outfile, "\n" );
#else
		fprintf( dfile, "L%d:\n", tlab );
		for( i=2; i<=n; ++i ){
			fprintf( dfile, "\t.word\t" );
			fprintf( dfile, "%ld", p[i].sval );
			putc( '\n', dfile );
			}
#endif
		fprintf( outfile, "C %d\t%d\t", swlab, dlab );
		defalign( ALINT );
		for( i=2; i<=n; ++i ) fprintf( outfile, "%d\t", p[i].slab );
		fprintf( outfile, "\n" );
		locctr( PROG );
		if( p[1].slab < 0 ) deflab( dlab );
		return;
		}

	for( i=2; i<=n; ++i ){ /* a compare for each case */
#ifdef OLD_VX
		NODE *x, *s, *t, *r;

		x = bcon( p[i].sval );
#else
		tlab = (int) bcon( p[i].sval );
#endif
		s = bcon( p[i].slab );
		r = t = talloc();
		ncopy( r, q );
		t->tn.lval = n-i;
#ifdef OLD_VX
		t = block( NE, t, x, INT, 0, INT );
#else
		t = block( NE, t, (NODE *) tlab, INT, 0, INT );
#endif
		r = block( CBRANCH, t, s, INT, 0, INT );
		ecomp( r );
		}
	tfree( q );
	if( p[1].slab >= 0 ) branch( p[1].slab );
	}
