# include "mfile1"


#ifdef OLD_VX
static char sccsid[] = "@(#)pftn1.c\t1.2  8/28/84 - Zilog Inc";

	/* defines used for getting things off of the initialization stack */


static int pregfull;	/* the parameter registers are used up (getpreg) */
#else
static char sccsid[] = "@[$]pftn1.c\t2.7  08/24/83 14:40:11 Copr. 1981 87wega3.2.";

	/* defines used for getting things off of the initialization stack */


int pregfull = 0;	/* the parameter registers are used up (getpreg) */
#endif
int pregvar, pfregvar;	/* the next parameter register, the next float one */









































#ifndef checkst
#endif

defid( q, class )  NODE *q; {
	register struct symtab *p;
	struct symtab *idp;
	TWORD type;
	TWORD stp;
	int scl;
	int dsym, ddef;
	int slev, temp;

	if( q == NIL ) return;  /* an error was detected */

	if( q < node || q >= &node[TREESZ] ) cerror( "defid call" );

#ifdef OLD_VX
	idp = STP(q->sn.rsym);
#else
	idp = STP(q->tn.rval);
#endif

	if( idp == 0 ) cerror( "tyreduce" );
	p = idp;

	fixtype( q, class );

	type = q->in.type;
	class = fixclass( class, type );

	stp = p->stype;
	slev = p->slevel;

	if( stp == UNDEF|| stp == FARG ){
		if( blevel==1 && stp!=FARG ) switch( class ){

		default:
#ifdef OLD_VX
			if(!(class&FIELD)) uerror2( "declared argument %s is missing", &ntab[p->sname] );
#else
			if(!(class&FIELD)) uerror( "declared argument %s is missing", &ntab[p->sname] );
#endif
		case MOS:
		case STNAME:
		case MOU:
		case UNAME:
		case MOE:
		case ENAME:
		case TYPEDEF:
			;
			}
		goto enter;
		}
	scl = p->sclass;
	if( class == PARAM && blevel == 1 && stp != FARG && !(class&FIELD) )
#ifdef OLD_VX
		uerror2( "declared argument %s is missing", &ntab[p->sname] );
#else
		uerror( "declared argument %s is missing", &ntab[p->sname] );
#endif
	if( type != stp ) goto mismatch;
	/* test (and possibly adjust) dimensions */
	dsym = p->dimoff;
	ddef = q->fn.cdim;
	for( temp=type; temp&TMASK; temp = DECREF(temp) ){
		if( ISARY(temp) ){
			if( dimtab[dsym] == 0 ) dimtab[dsym] = dimtab[ddef];
			else if( dimtab[ddef]!=0 && dimtab[dsym] != dimtab[ddef] ){
				goto mismatch;
				}
			++dsym;
			++ddef;
			}
		}

	/* check that redeclarations are to the same structure */
	if( (temp==STRTY||temp==UNIONTY||temp==ENUMTY) && p->sizoff != q->fn.csiz &&
			class != STNAME && class != UNAME && class != ENAME ) {
		goto mismatch;
		}

	scl = ( p->sclass );

	if( class&FIELD ){
		/* redefinition */
		if( !falloc( p, class&FLDSIZ, 1, NIL ) ) {
			/* successful allocation */
#ifdef OLD_VX
			psave( (long) idp );
#else
			psave( (int) idp );
#endif
			return;
			}
		/* blew it: resume at end of switch... */
		}

	else switch( class ){

	case EXTERN:
		switch( scl ){
		case STATIC:
		case USTATIC:
			if( slev==0 ) return;
			break;
		case EXTDEF:
		case EXTERN:
			return;
			}
		break;

	case STATIC:
		if( scl==USTATIC || (scl==EXTERN && blevel==0) ){
			p->sclass = STATIC;
			if( ISFTN(type) ) curftn = idp;
			return;
			}
		break;

	case USTATIC:
		if( scl==STATIC || scl==USTATIC ) return;
		break;

	case LABEL:
		if( scl == ULABEL ){
			p->sclass = LABEL;
			deflab( (int) p->offset );
			return;
			}
		break;

	case TYPEDEF:
		if( scl == class ) return;
		break;

	case MOU:
	case MOS:
		if( scl == class ) {
			if( oalloc( p, &strucoff ) ) break;
			if( class == MOU ) strucoff = 0;
#ifdef OLD_VX
			psave( (long) idp );
#else
			psave( (int) idp );
#endif
			return;
			}
		break;

	case MOE:
		if( scl == class ){
			if( p->offset!= strucoff++ ) break;
#ifdef OLD_VX
			psave( (long) idp );
#else
			psave( (int) idp );
#endif
			}
		break;

	case EXTDEF:
		if( scl == EXTERN ) {
			p->sclass = EXTDEF;
			if( ISFTN(type) ) curftn = idp;
			return;
			}
		break;

	case STNAME:
	case UNAME:
	case ENAME:
		if( scl != class ) break;
		if( dimtab[p->sizoff] == 0 ) return;  /* previous entry just a mention */
		break;

	case ULABEL:
		if( scl == LABEL || scl == ULABEL ) return;
	case PARAM:
	case AUTO:
	case REGISTER:
		;  /* mismatch.. */

		}

	mismatch:
	/* allow nonunique structure/union member names */
	/* WEGA: members and structure names have their own name space */

	if( ( (class==MOU || class==MOS || class&FIELD) && (scl==MOU || scl==MOS || scl&FIELD) ) ||
			( (class==MOU || class==MOS || class&FIELD) && (scl==UNAME || scl==STNAME) ) ||
			( (class==UNAME || class==STNAME) && (scl==MOU || scl==MOS || class&FIELD) ) ){/* make a new entry */
		int k;
		struct symtab ** memp;
#ifdef OLD_VX
		char * cname;
#else
		char * cname, * oname;
#endif
		p->sflags |= SMEMB;
		/* determine if name has occurred in this structure/union */
		for( memp = (struct symtab **) &paramstk[paramno-1];
			/* while */ *memp && (*memp)->sclass != STNAME
				&& (*memp)->sclass != UNAME;
			/* iterate */ --memp){
			if( (*memp)->sflags & SMEMB && !strcmp( &ntab[p->sname], &ntab[(*memp)->sname] ) ){
#ifdef OLD_VX
				uerror2( "redeclaration1 of: %s", &ntab[p->sname] );
#else
				uerror( "redeclaration1 of: %s", &ntab[p->sname] );
#endif
				break;
				}
			}
		p = (struct symtab *) copysym( &idp ); /* update p and idp to new entry */
		goto enter;
		}
	if( blevel > slev && class != EXTERN && !( class == LABEL && slev >= 2 ) ){
#ifdef OLD_VX
		idp = (struct symtab *) hide( p ); q->sn.rsym = (long) idp;
#else
		idp = (struct symtab *) hide( p ); q->tn.rval = (int) idp;
#endif
		p = idp;
		goto enter;
		}
#ifdef OLD_VX
	uerror2( "redeclaration of %s", &ntab[p->sname] );
#else
	uerror( "redeclaration of %s", &ntab[p->sname] );
#endif
	if( class==EXTDEF && ISFTN(type) ) curftn = idp;
	return;

	enter:  /* make a new entry */

#ifdef OLD_VX
	if( type == UNDEF && class != TYPEDEF ) uerror2( "%s", "illegal use of void type" );
#else
	if( type == UNDEF ) uerror( "%s", "illegal use of void type" );
#endif
	p->stype = type;
	p->sclass = class;
	p->slevel = blevel;
	p->sfld8 = ftnno+1;
	p->offset = NOOFFSET;
#ifndef OLD_VX
	p->suse = lineno;
#endif
	p->symno = symcount++;
	if( class == STNAME || class == UNAME || class == ENAME ) {
		p->sizoff = curdim;
		dstash( (OFFSZ) 0 );  /* size */
		dstash( (OFFSZ) -1 ); /* index to members of str or union */
		dstash( (OFFSZ) ALSTRUCT );  /* alignment */
		dstash( (OFFSZ) idp );
		}
	else {
		switch( BTYPE(type) ){
		case STRTY:
		case UNIONTY:
		case ENUMTY:
			p->sizoff = q->fn.csiz;
			break;
		default:
			p->sizoff = BTYPE(type);
			}
		}

	/* copy dimensions */

	p->dimoff = q->fn.cdim;

	/* allocate offsets */
	if( class&FIELD ){
		falloc( p, class&FLDSIZ, 0, NIL );  /* new entry */
#ifdef OLD_VX
		psave( (long) idp );
#else
		psave( (int) idp );
#endif
		}
	else switch( class ){

	case AUTO:
		oalloc( p, &autooff );
		break;
	case STATIC:
	case EXTDEF:
		p->offset = getlab();
		if( ISFTN(type) ) curftn = idp;
		break;
	case ULABEL:
	case LABEL:
		p->offset = getlab();
		p->slevel = 2;
		if( class == LABEL ){
			locctr( PROG );
			deflab( (int) p->offset );
			}
		break;

	case EXTERN:
		p->offset = getlab();
		p->slevel = 0;
		if( blevel ) refid( idp );
		if( blevel ){ /* the name goes to the globals at the top of ntab */
			int len;
			char *cp1, *cp2;

			len = strlen( &ntab[p->sname] ) + 1;
			ntab_globals -= len;
			cp1 = &ntab[ntab_globals];
			cp2 = &ntab[p->sname];
			p->sname = ntab_globals;
			while( *cp1++ = *cp2 ) ++cp2;
			ntabindx -= len;
			if( ntabindx > ntab_globals ){
				fprintf( stderr, "ntabindx = %d, ntab_gl obals = %d\n", ntabindx, ntab_globals );
				cerror( "name table overflow - 1" );
				}
			}
		break;
	case MOU:
	case MOS:
		oalloc( p, &strucoff );
		if( class == MOU ) strucoff = 0;
#ifdef OLD_VX
		psave( (long) idp );
#else
		psave( (int) idp );
#endif
		break;

	case MOE:
		p->offset = strucoff++;
#ifdef OLD_VX
		psave( (long) idp );
#else
		psave( (int) idp );
#endif
		break;
	case REGISTER:
		if( p->stype == DOUBLE || p->stype == FLOAT ){
			p->sfldb = fregvar--;
			if( fminrvar > fregvar ) fminrvar = fregvar;
			}
		else setreg( p, p->stype );
		if( blevel == 1 ) p->sflags |= SSET;
		break;
		}

	}

#ifdef OLD_VX
psave( i ) long i; {
#else
psave( i ){
#endif
	if( paramno >= PARAMSZ ){
		cerror( "parameter stack overflow");
		}
	paramstk[ paramno++ ] = i;
#ifndef OLD_VX
	}

psavel( l ) long l; { /* a long on the parameter stack (two words) */
	register int *ip;

	if( paramno >= PARAMSZ-1 ){
		cerror( "parameter stack overflow");
		}
	*(long *)(ip = &paramstk[paramno]) = l;
	paramno += 2;
#endif
	}

int firstfn = 1;	/* no function has been ended yet */
long maxoff;	/* written into the function head by ftnend (set by initpreg) */
long dpos;	/* position of the .D file after the last function */

ftnend(){ /* end of function */
	long pos;

	if( retlab != NOLAB ){ /* inside a real function */
		efcode();
		putnames();
		puttags();
		putrefs();
		sheader();
		}
	retstat = 0;
	tcheck();
	curclass = SNULL;
	brklab = contlab = retlab = NOLAB;
	flostat = 0;
	if( nerrors == 0 ){
		if( psavbc != & asavbc[0] ) cerror("bcsave error");
		if( paramno != 0 ) cerror("parameter reset error");
		if( swx != 0 ) cerror( "switch error");
		}
	psavbc = &asavbc[0];
	paramno = 0;
	minrvar = regvar = MAXRVAR;
	fminrvar = fregvar = MAXFRVAR;
	lregvar = MAXLRVAR;
	reached = 1;
	swx = 0;
	swp = swtab;
	if( firstfn ){
		firstfn = 0;
		fprintf( dfile, "0000000\t\n" );
		}
	else {
		locctr(DATA);
		if( ftell( outfile ) > ftnpos ){ /* the sizes into the function head of the .I file */
			fseek( outfile, ftnpos, 0 );
			fprintf( outfile, "%05.5ld\t", maxoff );
			fprintf( outfile, "%04.4d", tmpoff );
			fseek( outfile, 0L, 2 );
			}
		locctr(PROG);
		pos = ftell( dfile );	/* the size of the data of the function into the .D file */
		fseek( dfile, dpos-9, 0 );
		fprintf( dfile, "%07.7ld", pos-dpos );
		fseek( dfile, 0L, 2 );
		fprintf( dfile, "0000000\t\n" );
		}
	dpos = ftell( dfile );
	}

argalloc( a, n ) NODE *a[]; { /* the offsets of the arguments a[0] ... a[n-1] that are not in registers */
	register i;
	register struct symtab *p, *q;
	register sz, j;

	j = 0;
#ifdef OLD_D4R
	{	/* the old cparse: the register parameters in front of the first other one and behind the last get no home */
		int k, kk;

		for( k=0; k<n; ++k ){
			q = STP(a[k]->tn.rval);
			if( q->sfldc == 1 && q->stype != DOUBLE && q->sclass != REGISTER ) break;
			}
		for( kk=n-1; kk>=0; --kk ){
			q = STP(a[kk]->tn.rval);
			if( q->sfldc == 1 && q->stype != DOUBLE && q->sclass != REGISTER ) break;
			}
		for( i=n-1; i>=0; --i ){
			p = STP(a[i]->tn.rval);
			if( (i < k || i > kk) && p->sclass == REGISTER ) continue;
			if( p->sfldc == 1 && p->stype != DOUBLE ){
				if( j ){
					q = STP(a[j]->tn.rval);
					sz = (tsize( q->stype, q->dimoff, q->sizoff ) + 15) / 16;
					if( -a[j]->tn.lval + sz != -a[i]->tn.lval )
						autooff += (-a[i]->tn.lval + a[j]->tn.lval - sz) * SZINT;
					}
				j = i;
				if( oalloc( p, &autooff ) ) cerror( "bad argument" );
				}
			}
		}
	if( 0 )
#endif
	for( i=n-1; i>=0; --i ){
#ifdef OLD_VX
		p = STP(a[i]->sn.rsym);
#else
		p = STP(a[i]->tn.rval);
#endif
		if( p->sfldc == 1 && p->stype != DOUBLE ){
			if( j ){
#ifdef OLD_VX
				q = STP(a[j]->sn.rsym);
#else
				q = STP(a[j]->tn.rval);
#endif
				sz = (tsize( q->stype, q->dimoff, q->sizoff ) + 15) / 16;
				if( -a[j]->tn.lval + sz != -a[i]->tn.lval )
					autooff += (-a[i]->tn.lval + a[j]->tn.lval - sz) * SZINT;
				}
			j = i;
			if( oalloc( p, &autooff ) ) cerror( "bad argument" );
			}
		}
	for( i=n-1; i>=0; --i ){
#ifdef OLD_VX
		p = STP(a[i]->sn.rsym);
#else
		p = STP(a[i]->tn.rval);
#endif
		if( p->sfldc == 1 && p->stype == DOUBLE ){
			if( oalloc( p, &autooff ) ) cerror( "bad argument" );
			}
		}
	}

dclargs(){
	register i, n;
	register struct symtab *p;
#ifdef OLD_VX
	register NODE *q, *t;
#else
	register char *cp;
	register NODE *q, *t;
	register struct symtab *s;
#endif
	NODE *args[PARAMSZ];
	OFFSZ off;

	initpreg();
	n = 0;
	tmpno = 0;
	tmpoff = 0;
	off = ARGINIT;
#ifdef OLD_VX
	for( i=0; i<paramno; ++i ){
#else
	for( i=n; i<paramno; ++i ){
#endif
		p = STP(paramstk[i]);
		{ /* the name of a parameter goes to the locals of ntab */
			char *dst, *src;

			dst = &ntab[ntabindx];
			src = &ntab[p->sname];
			p->sname = ntabindx;
			while( *dst++ = *src++ ) ++ntabindx;
			++ntabindx;
			if( ntabindx > ntab_globals ){
				fprintf( outfile, "ntabindx = %d, ntab_globals = %d\n", ntabindx, ntab_globals );
				cerror( "name table overflow - 2" );
				}
			}
		if( p->stype == FARG ) {
			q = block( NAME, NIL, NIL, INT, 0, INT );
#ifdef OLD_VX
			q->sn.rsym = (long) p;
#else
			q->tn.rval = (int) p;
#endif
			defid( q, PARAM );
			}
		else {
			q = block( NAME, NIL, NIL, p->stype, 0, p->sizoff );
#ifdef OLD_VX
			q->sn.rsym = (long) p;
#else
			q->tn.rval = (int) p;
#endif
			}
		args[n++] = q;
		q->tn.lval = getpreg( p, p->stype );
		if( p->sfldc == 2 ){ /* on the stack: the offset */
			long o;
			char c;
#ifdef OLD_VX
			struct symtab *s;
#endif

			s = STP(paramstk[i]);
			c = s->sclass;
			o = s->offset;
			s->sclass = PARAM;
			s->offset = NOOFFSET;
			oalloc( s, &off );
			q->tn.lval = s->offset/SZCHAR;
			s->sclass = c;
			s->offset = o;
			}
		else q->tn.lval = -q->tn.lval;
		}
	locctr(PROG);
	defalign(ALINT);
	if( paramno > 0 ){
		argalloc( args, paramno );
		t = args[0];
		for( i=1; i<n; ++i ) t = block( CM, args[i], t, 0, 0, 0 );
		q = block( NAME, NIL, NIL, curftn->stype, 0, curftn->sizoff );
#ifdef OLD_VX
		q->sn.rsym = (long) curftn;
#else
		q->tn.rval = (int) curftn;
#endif
		t = block( PROC, q, t, q->in.type, 0, 0 );
		}
	else {
		q = block( NAME, NIL, NIL, curftn->stype, 0, curftn->sizoff );
#ifdef OLD_VX
		q->sn.rsym = (long) curftn;
#else
		q->tn.rval = (int) curftn;
#endif
		t = block( UPROC, q, NIL, q->in.type, 0, 0 );
		}
	bfcode( paramstk, paramno );
	ecode( t );
	tfree( t );
	paramno = 0;
	}

setreg( p, t ) register struct symtab *p; register TWORD t; { /* a register for the register variable p of type t */
#ifdef SEG
	switch( t ){

	default:
		if( ISPTR(t) ) goto lng;
		p->sfldb = regvar--;
		if( minrvar > regvar ) minrvar = regvar;
		if( regvar == lregvar ) lregvar -= 2;
		else regvar = lregvar+1;
		break;

	case LONG:
	case ULONG:
	lng:
		p->sfldb = lregvar;
		if( lregvar-1 < minrvar ) minrvar = lregvar-1;
		if( lregvar+1 == regvar ) regvar -= 2;
		lregvar -= 2;
		}
#else
	switch( t ){

	default:
		p->sfldb = regvar--;
		if( minrvar > regvar ) minrvar = regvar;
		if( regvar == lregvar ) lregvar -= 2;
		else regvar = lregvar+1;
		break;

	case LONG:
	case ULONG:
		p->sfldb = lregvar;
		if( lregvar-1 < minrvar ) minrvar = lregvar-1;
		if( lregvar+1 == regvar ) regvar -= 2;
		lregvar -= 2;
		}
#endif
	if( p->slevel != 1 ) oalloc( p, &autooff );
	}

initpreg(){ /* before the parameters of a function */
#ifndef OLD_VX
	int i, j;
#endif

	pregfull = 0;
	pregvar = 7;
	pfregvar = 19;
	maxoff = 0;
	sinit();
	}

char
getpreg( p, t ) register TWORD t; register struct symtab *p; { /* the register for the parameter p of type t; 15: on the stack */
	int k;

	if( !pregfull ){
		p->sfldc = 1;
		switch( t ){

		default:
#ifdef SEG
			if( ISPTR(t) ) goto longreg;
#else
			if( ISPTR(t) ) goto intreg;
#endif
			cerror( "bad param in getpreg" );
		case STRTY:
		case UNIONTY:
			k = (tsize( STRTY, p->dimoff, p->sizoff ) + 7) / 8;
			if( k == 2 ) goto intreg;
			if( k == 4 ) goto longreg;
#ifndef OLD_VX
			if( k == 8 && pregvar == 7 ){
				pregvar -= 3;
				goto intreg;
				}
#endif
			break;
		gotreg:
			return( pregvar-- );

		case DOUBLE:
#ifdef OLD_D22
			/* the old compiler: a double parameter in rq4 when it is the first one */
			if( pregvar == 7 ){
				pregvar -= 3;
				goto gotreg;
				}
#else
			if( pfregvar >= 16 ) return( pfregvar-- );
#endif
			break;

		case LONG:
		case ULONG:
		longreg:
			if( --pregvar & 1 ) --pregvar;
		case CHAR:
		case INT:
		case ENUMTY:
		case UCHAR:
		case UNSIGNED:
		intreg:
			if( pregvar < 2 ) break;
			goto gotreg;
			}
		pregfull = 1;
		}
	p->sfldc = 2;
	return( 15 );
	}

NODE *
#ifdef OLD_VX
rstruct( idn, soru ) struct symtab *idn; { /* reference to a structure or union, with no definition */
#else
rstruct( idn, soru ){ /* reference to a structure or union, with no definition */
#endif
	register struct symtab *p;
	register NODE *q;
#ifdef OLD_VX
	p = idn;
#else
	p = STP(idn);
#endif
	switch( p->stype ){

	case UNDEF:
	def:
		q = block( FREE, NIL, NIL, 0, 0, 0 );
#ifdef OLD_VX
		q->sn.rsym = (long) idn;
#else
		q->tn.rval = idn;
#endif
		q->in.type = (soru&INSTRUCT) ? STRTY : ( (soru&INUNION) ? UNIONTY : ENUMTY );
		defid( q, (soru&INSTRUCT) ? STNAME : ( (soru&INUNION) ? UNAME : ENAME ) );
		break;

	case STRTY:
		if( soru & INSTRUCT ) break;
#ifdef OLD_VX
		uerror2( "%s previously defined as struct", &ntab[p->sname] );
#endif
		goto def;

	case UNIONTY:
		if( soru & INUNION ) break;
#ifdef OLD_VX
		uerror2( "%s previously defined as union", &ntab[p->sname] );
#endif
		goto def;

	case ENUMTY:
		if( !(soru&(INUNION|INSTRUCT)) ) break;
#ifdef OLD_VX
		uerror2( "%s previously defined as enum", &ntab[p->sname] );
#endif
		goto def;

		}
	stwart = instruct;
	return( mkty( p->stype, 0, p->sizoff ) );
	}

#ifdef OLD_VX
moedef( idn ) long idn; {
#else
moedef( idn ){
#endif
	register NODE *q;

	q = block( FREE, NIL, NIL, MOETY, 0, 0 );
#ifdef OLD_VX
	q->sn.rsym = idn;
#else
	q -> rval = idn;
#endif
	if( idn ) defid( q, MOE );
	}

bstruct( idn, soru ) struct symtab *idn; { /* begining of structure or union declaration */
	register NODE *q;

#ifdef OLD_VX
	psave( (char *) instruct );
	psave( (char *) curclass );
	psave( strucoff );
#else
	psave( instruct );
	psave( curclass );
	psavel( strucoff );
#endif
	strucoff = 0;
	instruct = soru;
	q = block( FREE, NIL, NIL, 0, 0, 0 );
#ifdef OLD_VX
	q->sn.rsym = (long) idn;
#else
	q->tn.rval = (int) idn;
#endif
	if( instruct==INSTRUCT ){
		curclass = MOS;
		q->in.type = STRTY;
		if( idn ) defid( q, STNAME );
		}
	else if( instruct == INUNION ) {
		curclass = MOU;
		q->in.type = UNIONTY;
		if( idn ) defid( q, UNAME );
		}
	else { /* enum */
		curclass = MOE;
		q->in.type = ENUMTY;
		if( idn ) defid( q, ENAME );
		}
#ifdef OLD_VX
	psave( (long) (idn = STP(q->sn.rsym)) );
	return( paramno-4 );
#else
	psave( (int) (idn = STP(q->tn.rval)) );
	if( idn ) idn->suse = lineno;
	return( paramno-5 );
#endif
	}

NODE *
dclstruct( oparam ){
	register struct symtab *p;
#ifdef OLD_VX
	register al, sa, szindex;
	register TWORD temp;
	int i;
#else
	register i, al, sa, szindex;
	register TWORD temp;
#endif
	register high, low;
	OFFSZ sz;

	/* paramstack contains:
		paramstack[ oparam ] = previous instruct
		paramstack[ oparam+1 ] = previous class
		paramstk[ oparam+2, oparam+3 ] = previous strucoff (a long)
		paramstk[ oparam+4 ] = structure name

		paramstk[ oparam+5, ... ]  = member entries

		*/


#ifdef OLD_VX
	if( (p = STP(paramstk[oparam+3])) == 0 ){
#else
	if( (i=paramstk[oparam+4]) == 0 ){
#endif
		szindex = curdim;
		dstash( (OFFSZ) 0 );  /* size */
		dstash( (OFFSZ) -1 );  /* index to member names */
		dstash( (OFFSZ) ALSTRUCT );  /* alignment */
		dstash( (OFFSZ) -lineno );	/* the (missing) name */
		}
	else {
#ifdef OLD_VX
		szindex = p->sizoff;
#else
		szindex = STP(i)->sizoff;
#endif
		}

	temp = (instruct&INSTRUCT)?STRTY:((instruct&INUNION)?UNIONTY:ENUMTY);
	stwart = instruct = paramstk[ oparam ];
	curclass = paramstk[ oparam+1 ];
	dimtab[ szindex+1 ] = curdim;
	al = ALSTRUCT;

	high = low = 0;

#ifdef OLD_VX
	for( i = oparam+4;  i< paramno; ++i ){
		p = STP(paramstk[i]);
		dstash( (OFFSZ) p );
#else
	for( i = oparam+5;  i< paramno; ++i ){
		p = STP(paramstk[i]);
		dstash( (OFFSZ) (unsigned) p );
#endif
		if( temp == ENUMTY ){
			if( p->offset < low ) low = p->offset;
			if( p->offset > high ) high = p->offset;
			p->sizoff = szindex;
			continue;
			}
		sa = talign( p->stype, p->sizoff );
		if( p->sclass & FIELD ){
			sz = p->sclass&FLDSIZ;
			}
		else {
			sz = tsize( p->stype, p->dimoff, p->sizoff );
			}
		if( sz == 0 ){
#ifdef OLD_VX
			uerror2( "illegal zero sized structure member: %s", &ntab[p->sname] );
#else
			uerror( "illegal zero sized structure member: %s", &ntab[p->sname] );
#endif
			}
		if( sz > strucoff ) strucoff = sz;  /* for use with unions */
		SETOFF( al, sa );
		/* set al, the alignment, to the lcm of the alignments of the members */
		}
	dstash( (OFFSZ) 0 );  /* endmarker */
	SETOFF( strucoff, al );

	if( temp == ENUMTY ){
		TWORD ty;

		ty = INT;
		strucoff = tsize( ty, 0, (int)ty );
		dimtab[ szindex+2 ] = al = talign( ty, (int)ty );
		}

	if( strucoff == 0 ) uerror( "zero sized structure" );
	dimtab[ szindex ] = strucoff;
	dimtab[ szindex+2 ] = al;
#ifdef OLD_VX
	dimtab[ szindex+3 ] = paramstk[ oparam+3 ];

	strucoff = paramstk[ oparam+2 ];
#else
	dimtab[ szindex+3 ] = paramstk[ oparam+4 ];

	strucoff = *(long *)&paramstk[ oparam+2 ];
#endif
	paramno = oparam;

	return( mkty( temp, 0, szindex ) );
	}

yyerror( s ) char *s; { /* error printing routine in parser */

	uerror( s );

	}

yyaccpt(){
	ftnend();
	}

#ifdef OLD_VX
ftnarg( idn ) struct symtab *idn; {
	if( idn->stype != UNDEF ){
		idn = hide( idn );
		}
	idn->stype = FARG;
	idn->sclass = PARAM;
	psave( (long) idn );
#else
ftnarg( idn ) {
	if( STP(idn)->stype != UNDEF ){
		idn = hide( STP(idn));
		}
	STP(idn)->stype = FARG;
	STP(idn)->sclass = PARAM;
	psave( idn );
#endif
	}

talign( ty, s) register unsigned ty; register s; {
	/* compute the alignment of an object with type ty, sizeoff index s */

	register i;
	if( s<0 && ty!=INT && ty!=CHAR && ty!=SHORT && ty!=UNSIGNED && ty!=UCHAR && ty!=USHORT 
#ifdef LONGFIELDS
		&& ty!=LONG && ty!=ULONG
#endif
					){
		return( fldal( ty ) );
		}

	for( i=0; i<=(SZINT-BTSHIFT-1); i+=TSHIFT ){
		switch( (ty>>i)&TMASK ){

		case FTN:
			cerror( "compiler takes alignment of function");
		case PTR:
			return( ALPOINT );
		case ARY:
			continue;
		case 0:
			break;
			}
		}

	switch( BTYPE(ty) ){

	case UNIONTY:
	case ENUMTY:
	case STRTY:
		return( dimtab[ s+2 ] );
	case CHAR:
	case UCHAR:
		return( ALCHAR );
	case FLOAT:
		return( ALFLOAT );
	case DOUBLE:
		return( ALDOUBLE );
	case LONG:
	case ULONG:
		return( ALLONG );
	case SHORT:
	case USHORT:
		return( ALSHORT );
	default:
		return( ALINT );
		}
	}

OFFSZ
tsize( ty, d, s )  register TWORD ty; {
	/* compute the size associated with type ty,
	    dimoff d, and sizoff s */
	/* BETTER NOT BE CALLED WHEN t, d, and s REFER TO A BIT FIELD... */

	register i;
	register OFFSZ mult;

	mult = 1;

	for( i=0; i<=(SZINT-BTSHIFT-1); i+=TSHIFT ){
		switch( (ty>>i)&TMASK ){

		case FTN:
			cerror( "compiler takes size of function");
		case PTR:
			return( SZPOINT * mult );
		case ARY:
			mult *= dimtab[ d++ ];
			continue;
		case 0:
			break;

			}
		}

	if( dimtab[s]==0 ) {
		uerror( "unknown size");
		return( SZINT );
		}
	return( dimtab[ s ] * mult );
	}

inforce( n ) OFFSZ n; {  /* force inoff to have the value n */
	/* inoff is updated to have the value n */
	OFFSZ wb;
	register rest;
	/* rest is used to do a lot of conversion to ints... */

	if( inoff == n ) return;
	if( inoff > n ) {
		cerror( "initialization error");
		}

	wb = inoff;
	SETOFF( wb, SZINT );

	/* wb now has the next higher word boundary */

	if( wb >= n ){ /* in the same word */
		rest = n - inoff;
		vfdzero( rest );
		return;
		}

	/* otherwise, extend inoff to be word aligned */

	rest = wb - inoff;
	vfdzero( rest );

	/* now, skip full words until near to n */

	rest = (n-inoff)/SZINT;
	zecode( rest );

	/* now, the remainder of the last word */

	rest = n-inoff;
	vfdzero( rest );
	if( inoff != n ) cerror( "inoff error");

	}

vfdalign( n ) register OFFSZ n; { /* make inoff have the offset the next alignment of n */
	OFFSZ m;

	m = inoff;
	SETOFF( m, n );
	inforce( m );
	}

/* name and purpose assumed: every argument of a call passes through it (cgram1.y, elist) and it returns it
   unchanged; the unused register variable and the 4 bytes of frame look like the rest of debug code that was
   left out by the preprocessor in the shipped build */
#ifdef OLD_VX
NODE *
argdebug( x ) register NODE *x; {
#else
argdebug( x ) register x; {
#endif
	register a;

	return( x );
	}

