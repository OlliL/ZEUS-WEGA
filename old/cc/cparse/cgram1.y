%term NAME  2
%term STRING  3
%term ICON  4
%term FCON  5
%term PLUS   6
%term MINUS   8
%term MUL   11
%term AND   14
%term OR   17
%term ER   19
%term QUEST  21
%term COLON  22
%term ANDAND  23
%term OROR  24

/*	special interfaces for yacc alone */
/*	These serve as abbreviations of 2 or more ops:
	ASOP	=, = ops
	RELOP	LE,LT,GE,GT
	EQUOP	EQ,NE
	DIVOP	DIV,MOD
	SHIFTOP	LS,RS
	ICOP	ICR,DECR
	UNOP	NOT,COMPL
	STROP	DOT,STREF

	*/
%term ASOP  25
%term RELOP  26
%term EQUOP  27
%term DIVOP  28
%term SHIFTOP  29
%term INCOP  30
%term UNOP  31
%term STROP  32

/*	reserved words, etc */
%term TYPE  33
%term CLASS  34
%term STRUCT  35
%term RETURN  36
%term GOTO  37
%term IF  38
%term ELSE  39
%term SWITCH  40
%term BREAK  41
%term CONTINUE  42
%term WHILE  43
%term DO  44
%term FOR  45
%term DEFAULT  46
%term CASE  47
%term SIZEOF  48
%term ENUM 49


/*	little symbols, etc. */
/*	namely,

	LP	(
	RP	)

	LC	{
	RC	}

	LB	[
	RB	]

	CM	,
	SM	;

	*/

%term LP  50
%term RP  51
%term LC  52
%term RC  53
%term LB  54
%term RB  55
%term CM  56
%term SM  57
%term ASSIGN  58

/* at last count, there were 7 shift/reduce, 1 reduce/reduce conflicts
/* these involved:
	if/else
	recognizing functions in various contexts, including declarations
	error recovery
	*/

%left CM
%right ASOP ASSIGN
%right QUEST COLON
%left OROR
%left ANDAND
%left OR
%left ER
%left AND
%left EQUOP
%left RELOP
%left SHIFTOP
%left PLUS MINUS
%left MUL DIVOP
%right UNOP
%right INCOP SIZEOF
%left LB LP STROP
%nonassoc error RP ELSE /* only the precedence, the conflicts resolve to shift as before */
%{
#ifdef OLD_VX
static char sccsid[] = "@(#)cgram1.y\t1.2  8/28/84 - Zilog Inc";
#else /* OLD_VX */
static char sccsid[] = "@[$]cgram1.y\t2.5  10/06/83 12:58:30 Copr. 1981 87wega3.2.";
#endif /* OLD_VX */
# include "mfile1"
%}

	/* define types */
%start ext_def_list

%type <intval> con_e ifelprefix ifprefix whprefix forprefix doprefix switchpart
#ifdef OLD_VX
		enum_head str_head lcon_e name_lp moe moe_list
#else /* OLD_VX */
		enum_head str_head lcon_e name_lp
#endif /* OLD_VX */
%type <nodep> e .e term attributes oattributes type enum_dcl struct_dcl
		cast_type null_decl funct_idn declarator fdeclarator nfdeclarator
#ifdef OLD_VX
		elist init_declarator xnfdeclarator init_dcl_list declarator_list

%token <yylong> NAME
%token <intval> CLASS STRUCT RELOP CM DIVOP PLUS MINUS SHIFTOP MUL AND OR ER ANDAND OROR
#else /* OLD_VX */
		elist

%token <intval> CLASS NAME STRUCT RELOP CM DIVOP PLUS MINUS SHIFTOP MUL AND OR ER ANDAND OROR
#endif /* OLD_VX */
		ASSIGN STROP INCOP UNOP ICON
%token <nodep> TYPE

%%

%{
	CONSZ lcons();
#ifdef OLD_VX
	NODE *tempnode(), *argdebug();
	static int fake = 0;
	static char fakename[128];	/* WEGA: 128 bytes of data (0x3e of /lib/cparse) */
#else /* OLD_VX */
	static int fake = 0;
	static char fakename[128] = "";	/* WEGA: 128 bytes of data (0x3e of /lib/cparse) */
#endif /* OLD_VX */
%}

ext_def_list:	   ext_def_list external_def
		|
			=ftnend();
		;
external_def:	   data_def
			={ curclass = SNULL;  blevel = 0; }
		|  error
			={ curclass = SNULL;  blevel = 0; }
		;
data_def:
		   oattributes  SM
			={  $1->in.op = FREE; }
		|  oattributes init_dcl_list  SM
			={  $1->in.op = FREE;
#ifdef OLD_VX
			    if( paramno ) uerror( "Inappropriate parameter(s)" );
#else /* OLD_VX */
			    if( paramno ) uerror( "Inappropriate parameter(s" );
#endif /* OLD_VX */
			    }
		|  oattributes fdeclarator {
				defid( tymerge($1,$2), curclass==STATIC?STATIC:EXTDEF );
#ifdef OLD_VX
				refid( STP($2->sn.rsym) );
#else /* OLD_VX */
				refid( STP($2->tn.rval) );
#endif /* OLD_VX */
				autooff = 0;
				}  function_body
			={  
			    if( blevel ) cerror( "fcn level error" );
			    if( reached ) retstat |= NRETVAL; 
			    $1->in.op = FREE;
			    ftnend();
			    }
		;

function_body:	   arg_dcl_list compoundstmt
		;
arg_dcl_list:	   arg_dcl_list declaration
		| 	={  blevel = 1; }
		;

stmt_list:	   stmt_list statement
		|  /* empty */
#ifdef OLD_VX
			={  bccode( 0 );
#else /* OLD_VX */
			={  bccode();
#endif /* OLD_VX */
			    locctr(PROG);
			    }
		;

dcl_stat_list	:  dcl_stat_list attributes SM
			={  $2->in.op = FREE; }
		|  dcl_stat_list attributes init_dcl_list SM
			={  $2->in.op = FREE; }
		|  /* empty */
		;
declaration:	   attributes declarator_list  SM
			={ curclass = SNULL;  $1->in.op = FREE; }
		|  attributes SM
			={ curclass = SNULL;  $1->in.op = FREE; }
		|  error  SM
			={  curclass = SNULL; }
		;
oattributes:	  attributes
		|  /* VOID */ %prec CM
			={  $$ = mkty(INT,0,INT);  curclass = SNULL; }
		;
attributes:	   class type
			={  $$ = $2; }
		|  type class
		|  class
			={  $$ = mkty(INT,0,INT); }
		|  type
			={ curclass = SNULL ; }
		;


class:		  CLASS
			={  curclass = $1; }
		;

type:		   TYPE
		|  TYPE TYPE
			={  $1->in.type = types( $1->in.type, $2->in.type, UNDEF );
			    $2->in.op = FREE;
			    }
		|  TYPE TYPE TYPE
			={  $1->in.type = types( $1->in.type, $2->in.type, $3->in.type );
			    $2->in.op = $3->in.op = FREE;
			    }
		|  struct_dcl
		|  enum_dcl
		;

enum_dcl:	   enum_head LC moe_list optcomma RC
			={ $$ = dclstruct($1); }
		|  ENUM NAME
			={  $$ = rstruct($2,0);  stwart = instruct; }
		;

enum_head:	   ENUM
#ifdef OLD_VX
			={  $$ = bstruct(NIL,0); }
#else /* OLD_VX */
			={  $$ = bstruct(0,0); }
#endif /* OLD_VX */
		|  ENUM NAME
			={  $$ = bstruct($2,0); }
		;

moe_list:	   moe
		|  moe_list CM moe
		;

moe:		   NAME
			={  moedef( $1 ); }
		|  NAME ASSIGN con_e
			={  strucoff = $3;  moedef( $1 ); }
		;

struct_dcl:	   str_head LC type_dcl_list optsemi RC
			={ $$ = dclstruct($1);  }
		|  STRUCT NAME
			={  if( STP($2)->sclass != STNAME && STP($2)->sclass != UNAME )
#ifdef OLD_VX
				$2 = (long) lookup( &ntab[STP($2)->sname], SMOS, 1, 1 );
#else /* OLD_VX */
				$2 = (int) lookup( &ntab[STP($2)->sname], SMOS, 1, 1 );
#endif /* OLD_VX */
			    $$ = rstruct($2,$1); }
		;

str_head:	   STRUCT
#ifdef OLD_VX
			={  $$ = bstruct(NIL,$1);  stwart=0; }
#else /* OLD_VX */
			={  $$ = bstruct(0,$1);  stwart=0; }
#endif /* OLD_VX */
		|  STRUCT NAME
			={  $$ = bstruct($2,$1);  stwart=0;  }
		;

type_dcl_list:	   type_declaration
		|  type_dcl_list SM type_declaration
		;

type_declaration:  type declarator_list
			={ if( curclass != MOU ) curclass = SNULL;  stwart=0; $1->in.op = FREE; }
		|  type
			={  if( curclass != MOU ){
				curclass = SNULL;
				}
			    else {
				sprintf( fakename, "$%dFAKE", fake++ );
				defid( tymerge($1, bdty(NAME,NIL,lookup( fakename, SMOS, 1, 0 ))), curclass );
				werror( "structure typed union member must be named" );
				}
			    stwart = 0;
			    $1->in.op = FREE;
			    }
		;


declarator_list:   declarator
			={ defid( tymerge($<nodep>0,$1), curclass);  stwart = instruct; }
		|  declarator_list  CM {$<nodep>$=$<nodep>0;}  declarator
			={ defid( tymerge($<nodep>0,$4), curclass);  stwart = instruct; }
		;
declarator:	   fdeclarator
		|  nfdeclarator
		|  nfdeclarator COLON con_e
			%prec CM
			={  if( !(instruct&INSTRUCT) ) uerror( "field outside struct" );
			    if( $3<0 || $3 >= FIELD ){
				uerror( "illegal field size" );
				$3 = 1;
				}
			    defid( tymerge($<nodep>0,$1), FIELD|$3 );
			    $$ = NIL;
			    }
		|  COLON con_e
			%prec CM
			={  if( !(instruct&INSTRUCT) ) uerror( "field outside struct" );
			    falloc( (struct symtab *) 0, $2, -1, $<nodep>0 );  /* alignment or hole */
			    $$ = NIL;
			    }
		|  error
			={  $$ = NIL; }
		;

		/* int (a)();   is not a function --- sorry! */
nfdeclarator:	   MUL nfdeclarator		
			={  umul:
#ifdef OLD_VX
				$$ = bdty( UNARY MUL, $2, 0L ); }
#else /* OLD_VX */
				$$ = bdty( UNARY MUL, $2, 0 ); }
#endif /* OLD_VX */
		|  nfdeclarator  LP   RP		
			={  uftn:
#ifdef OLD_VX
				$$ = bdty( UNARY CALL, $1, 0L );  }
#else /* OLD_VX */
				$$ = bdty( UNARY CALL, $1, 0 );  }
#endif /* OLD_VX */
		|  nfdeclarator LB RB		
			={  uary:
				if( $1->in.op == LB ) uerror( "illegal null dimension" );
#ifdef OLD_VX
				$$ = bdty( LB, $1, 0L );  }
#else /* OLD_VX */
				$$ = bdty( LB, $1, 0 );  }
#endif /* OLD_VX */
		|  nfdeclarator LB lcon_e RB	
			={  bary:	/* WEGA: the dimension is a long (lcon_e) */
				if( $<yylong>3 <= 0 ) uerror( "zero or negative subscript" );
				else if( $<yylong>3 > 0x10000L ) uerror( "dimension too large" );
				$$ = block( LB, $1, NIL, INT, 0, INT );
				$$->in.right = bcon( 0 );
				$$->in.right->tn.lval = $<yylong>3;
				$$->in.right->fn.csiz = $$->in.right->in.type = ctype( LONG );
				}
		|  NAME %prec CM		
#ifdef OLD_VX
			={  $$ = bdty( NAME, NIL, $<yylong>1 );  }
#else /* OLD_VX */
			={  $$ = bdty( NAME, NIL, $1 );  }
#endif /* OLD_VX */
		|   LP  nfdeclarator  RP 		
			={ $$=$2; }
		;
fdeclarator:	   MUL fdeclarator
			={  goto umul; }
		|  fdeclarator  LP   RP
			={  goto uftn; }
		|  fdeclarator LB RB
			={  goto uary; }
		|  fdeclarator LB lcon_e RB
			={  goto bary; }
		|   LP  fdeclarator  RP
			={ $$ = $2; }
		|  name_lp  name_list  RP
			={
				if( blevel!=0 ) uerror("fcn in bad context");
#ifdef OLD_VX
				$$ = bdty( UNARY CALL, bdty(NAME,NIL,$<yylong>1), 0L );
#else /* OLD_VX */
				$$ = bdty( UNARY CALL, bdty(NAME,NIL,$1), 0 );
#endif /* OLD_VX */
				stwart = 0;
				}
		|  name_lp RP
			={
#ifdef OLD_VX
				$$ = bdty( UNARY CALL, bdty(NAME,NIL,$<yylong>1), 0L );
#else /* OLD_VX */
				$$ = bdty( UNARY CALL, bdty(NAME,NIL,$1), 0 );
#endif /* OLD_VX */
				stwart = 0;
				}
		;

name_lp:	  NAME LP
			={
				/* turn off typedefs for argument names */
				stwart = SEENAME;
				}
		;

name_list:	   NAME			
			={ ftnarg( $1 );  stwart = SEENAME; }
		|  name_list  CM  NAME 
			={ ftnarg( $3 );  stwart = SEENAME; }
		;
		/* always preceeded by attributes: thus the $<nodep>0's */
init_dcl_list:	   init_declarator
			%prec CM
		|  init_dcl_list  CM {$<nodep>$=$<nodep>0;}  init_declarator
		;
		/* always preceeded by attributes */
xnfdeclarator:	   nfdeclarator %prec CM
			={  defid( $1 = tymerge($<nodep>0,$1), curclass);
#ifdef OLD_VX
			    beginit($1->sn.rsym);
#else /* OLD_VX */
			    beginit($1->tn.rval);
#endif /* OLD_VX */
			    }
		|  error
#ifdef OLD_VX
			={  $$ = $<nodep>0;  }
#endif /* OLD_VX */
		;
		/* always preceeded by attributes */
init_declarator:   nfdeclarator
			={  nidcl( tymerge($<nodep>0,$1) ); }
		|  fdeclarator
			={  defid( tymerge($<nodep>0,$1), uclass(curclass) );
			}
		|  xnfdeclarator optasgn e
			%prec CM
			={  doinit( $3 );
			    endinit(); }
		|  xnfdeclarator optasgn LC init_list optcomma RC
			={  endinit(); }
		;

init_list:	   initializer
			%prec CM
		|  init_list  CM  initializer
		;
initializer:	   e
			%prec CM
			={  doinit( $1 ); }
		|  ibrace init_list optcomma RC
			={  irbrace(); }
		;

optcomma	:	/* VOID */
		|  CM
		;

optsemi		:	/* VOID */
		|  SM
		;

optasgn		:	/* VOID */
			={  werror( "old-fashioned initialization" ); }
		|  ASSIGN
		;

ibrace		: LC
			={  ilbrace(); }
		;

/*	STATEMENTS	*/

compoundstmt:	   begin dcl_stat_list stmt_list RC
			={  --blevel;
			    if( blevel == 1 ) blevel = 0;
			    clearst( blevel );
			    psavbc -= 2;	/* WEGA: autooff is a long, lregvar is saved too */
			    autooff = *(OFFSZ *)psavbc;
			    regvar = *--psavbc;
			    lregvar = *--psavbc;
			    bfend();
			    }
		;

begin:		  LC
			={  if( blevel == 1 ) dclargs();
			    ++blevel;
			    if( psavbc > &asavbc[BCSZ-2] ) cerror( "nesting too deep" );
			    *psavbc++ = lregvar;
			    *psavbc++ = regvar;
			    *(OFFSZ *)psavbc = autooff;
			    psavbc += 2;
			    }
		;

statement:	   e   SM
			={ ecomp( $1 ); }
		|  compoundstmt
		|  ifprefix statement %prec CM
			={ deflab($1);
			   reached = 1;
			   }
		|  ifelprefix statement
			={  if( $1 != NOLAB ){
				deflab( $1 );
				reached = 1;
				}
			    }
		|  whprefix statement
			={  branch(  contlab );
			    deflab( brklab );
			    if( (flostat&FBRK) || !(flostat&FLOOP)) reached = 1;
			    else reached = 0;
			    resetbc(0);
			    }
		|  doprefix statement WHILE  LP  e  RP   SM
			={  deflab( contlab );
			    if( flostat & FCONT ) reached = 1;
			    ecomp( buildtree( CBRANCH, buildtree( NOT, $5, NIL ), bcon( $1 ) ) );
			    deflab( brklab );
			    reached = 1;
			    resetbc(0);
			    }
		|  forprefix .e RP statement
			={  deflab( contlab );
			    if( flostat&FCONT ) reached = 1;
			    if( $2 ) ecomp( $2 );
			    branch( $1 );
			    deflab( brklab );
			    if( (flostat&FBRK) || !(flostat&FLOOP) ) reached = 1;
			    else reached = 0;
			    resetbc(0);
			    }
		| switchpart statement
			={  if( reached ) branch( brklab );
			    deflab( $1 );
			    if( reached ) swend();
			    else { /* WEGA */
				reached = 1;
				swend();
				reached = 0;
				}
			    deflab(brklab);
			    if( (flostat&FBRK) || !(flostat&FDEF) ) reached = 1;
			    resetbc(FCONT);
			    }
		|  BREAK  SM
			={  if( brklab == NOLAB ) uerror( "illegal break");
			    else if(reached) branch( brklab );
			    flostat |= FBRK;
			    reached = 0;
			    }
		|  CONTINUE  SM
			={  if( contlab == NOLAB ) uerror( "illegal continue");
			    else branch( contlab );
			    flostat |= FCONT;
			    goto rch;
			    }
		|  RETURN  SM
			={  retstat |= NRETVAL;
			    branch( retlab );
			rch:
			    if( !reached ) werror( "statement not reached");
			    reached = 0;
			    }
		|  RETURN e  SM
			={  register NODE *temp;
			    idname = curftn;
			    temp = buildtree( NAME, NIL, NIL );
#ifdef OLD_VX
			    if( temp->in.type == TVOID ) uerror2( "void function %s cannot return value", idname->sname );	/* (the offset of the name, not the name) */
#else /* OLD_VX */
#ifdef SHIPPED
			    if( temp->in.type == TVOID ) uerror( "void function %s cannot return value", &ntab[STP(idname)->sname] );
#else
			    if( temp->in.type == TVOID ) uerror( "void function %s cannot return value", idname->sname );	/* (the offset of the name, not the name) */
#endif
#endif /* OLD_VX */
			    temp->in.type = DECREF( temp->in.type );
			    temp = buildtree( RETURN, temp, $2 );
			    /* now, we have the type of the RHS correct */
			    temp->in.left->in.op = FREE;
			    temp->in.op = FREE;
			    ecomp( buildtree( RET, temp->in.right, NIL ) );
			    retstat |= RETVAL;
			    branch( retlab );
			    reached = 0;
			    }
		|  GOTO NAME SM
			={  register NODE *q;
			    q = block( FREE, NIL, NIL, INT|ARY, 0, INT );
#ifdef OLD_VX
			    idname = (struct symtab *) $2;
			    q->sn.rsym = (long) idname;
			    defid( q, ULABEL );
#else /* OLD_VX */
			    q->tn.rval = (int) (idname = (struct symtab *) $2);
			    defid( q, ULABEL );
			    STP(idname)->suse = -lineno;
#endif /* OLD_VX */
			    branch( (int) STP(idname)->offset );
			    goto rch;
			    }
		|   SM
		|  error  SM
		|  error RC
		|  label statement
		;
label:		   NAME COLON
			={  register NODE *q;
			    q = block( FREE, NIL, NIL, INT|ARY, 0, LABEL );
#ifdef OLD_VX
			    q->sn.rsym = $1;
#else /* OLD_VX */
			    q->tn.rval = $1;
#endif /* OLD_VX */
			    defid( q, LABEL );
			    reached = 1;
			    }
		|  CASE e COLON
			={  addcase($2);
			    reached = 1;
			    }
		|  DEFAULT COLON
			={  reached = 1;
			    adddef();
			    flostat |= FDEF;
			    }
		;
doprefix:	DO
			={  savebc();
			    if( !reached ) werror( "loop not entered at top");
			    brklab = getlab();
			    contlab = getlab();
			    deflab( $$ = getlab() );
			    reached = 1;
			    }
		;
ifprefix:	IF LP e RP
			={  ecomp( buildtree( CBRANCH, $3, bcon( $$=getlab()) ) ) ;
			    reached = 1;
			    }
		;
ifelprefix:	  ifprefix statement ELSE
			={  if( reached ) branch( $$ = getlab() );
			    else $$ = NOLAB;
			    deflab( $1 );
			    reached = 1;
			    }
		;

whprefix:	  WHILE  LP  e  RP
			={  savebc();
			    if( !reached ) werror( "loop not entered at top");
			    if( $3->in.op == ICON && $3->tn.lval != 0 ) flostat = FLOOP;
			    deflab( contlab = getlab() );
			    reached = 1;
			    brklab = getlab();
			    if( flostat == FLOOP ) tfree( $3 );
			    else ecomp( buildtree( CBRANCH, $3, bcon( brklab) ) );
			    }
		;
forprefix:	  FOR  LP  .e  SM .e  SM 
			={  if( $3 ) ecomp( $3 );
			    else if( !reached ) werror( "loop not entered at top");
			    savebc();
			    contlab = getlab();
			    brklab = getlab();
			    deflab( $$ = getlab() );
			    reached = 1;
			    if( $5 ) ecomp( buildtree( CBRANCH, $5, bcon( brklab) ) );
			    else flostat |= FLOOP;
			    }
		;
switchpart:	   SWITCH  LP  e  RP
			={  NODE *t;	/* WEGA: the value goes to a TEMP, kept in swtab for genswitch */
			    savebc();
			    brklab = getlab();
			    switch( BTYPE($3->in.type) ){

			    case LONG:
			    case ULONG:
				werror( "switch expression converted to integer" );
			    case CHAR:
			    case SHORT:
			    case ENUMTY:
			    case UCHAR:
			    case USHORT:
				$3 = makety( $3, INT, 0, INT );
			    case INT:
			    case MOETY:
			    case UNSIGNED:
				break;

			    default:
				uerror( "invalid type for switch expression" );
				$3 = bcon( 0 );
				}
			    swx = swp - swtab;
#ifdef OLD_VX
			    *(NODE **)swp = tempnode( $3->in.type, 0 );
#else /* OLD_VX */
			    *(NODE **)swp = (NODE *) tempnode( $3->in.type, 0 );
#endif /* OLD_VX */
			    ncopy( t = talloc(), *(NODE **)swp );
			    t->tn.lval = -1;
#ifdef OLD_VX
			    ecomp( block( ASSIGN, t, $3, $3->in.type, 0L, $3->fn.csiz ) );
#else /* OLD_VX */
			    ecomp( block( ASSIGN, t, $3, $3->in.type, 0, $3->fn.csiz ) );
#endif /* OLD_VX */
			    ++swp;
			    branch( $$ = getlab() );
			    swstart();
			    reached = 0;
			    }
		;
/*	EXPRESSIONS	*/
con_e:		   { $<intval>$=instruct; stwart=instruct=0; } e
			%prec CM
			={  $$ = icons( $2 );  instruct=$<intval>1; }
		;
lcon_e:		   { $<intval>$=instruct; stwart=instruct=0; } e
			%prec CM
			={  $<yylong>$ = lcons( $2 );  instruct=$<intval>1; }
		;
.e:		   e
		|
			={ $$=0; }
		;
elist:		   e
			%prec CM
#ifdef OLD_VX
			={  $$ = argdebug( $1 ); }
#else /* OLD_VX */
			={  $$ = (NODE *) argdebug( $1 ); }
#endif /* OLD_VX */
		|  elist  CM  e
			={  $$ = buildtree( $2, $1, argdebug( $3 ) ); }
		;

e:		   e RELOP e
			={
			preconf:	/* WEGA: no precedence warnings */
			precplaint:
			bop:
			    $$ = buildtree( $2, $1, $3 );
			    }
		|  e CM e
			={  $2 = COMOP;
			    goto bop;
			    }
		|  e DIVOP e
			={  goto bop; }
		|  e PLUS e
			={  if(yychar==SHIFTOP) goto precplaint; else goto bop; }
		|  e MINUS e
			={  if(yychar==SHIFTOP ) goto precplaint; else goto bop; }
		|  e SHIFTOP e
			={  if(yychar==PLUS||yychar==MINUS) goto precplaint; else goto bop; }
		|  e MUL e
			={  goto bop; }
		|  e EQUOP  e
			={  goto preconf; }
		|  e AND e
			={  if( yychar==RELOP||yychar==EQUOP ) goto preconf;  else goto bop; }
		|  e OR e
			={  if(yychar==RELOP||yychar==EQUOP) goto preconf; else goto bop; }
		|  e ER e
			={  if(yychar==RELOP||yychar==EQUOP) goto preconf; else goto bop; }
		|  e ANDAND e
			={  goto bop; }
		|  e OROR e
			={  goto bop; }
		|  e MUL ASSIGN e
			={  abop:
				$$ = buildtree( ASG $2, $1, $4 );
				}
		|  e DIVOP ASSIGN e
			={  goto abop; }
		|  e PLUS ASSIGN e
			={  goto abop; }
		|  e MINUS ASSIGN e
			={  goto abop; }
		|  e SHIFTOP ASSIGN e
			={  goto abop; }
		|  e AND ASSIGN e
			={  goto abop; }
		|  e OR ASSIGN e
			={  goto abop; }
		|  e ER ASSIGN e
			={  goto abop; }
		|  e QUEST e COLON e
			={  $$=buildtree(QUEST, $1, buildtree( COLON, $3, $5 ) );
			    }
		|  e ASOP e
			={  werror( "old-fashioned assignment operator" );  goto bop; }
		|  e ASSIGN e
			={  goto bop; }
		|  term
		;
term:		   term INCOP
			={  $$ = buildtree( $2, $1, bcon(1) ); }
		|  MUL term
			={ ubop:
			    $$ = buildtree( UNARY $1, $2, NIL );
			    }
		|  AND term
			={  if( ISFTN($2->in.type) || ISARY($2->in.type) ){
				werror( "& before array or function: ignored" );
				$$ = $2;
				}
			    else goto ubop;
			    }
		|  MINUS term
			={  goto ubop; }
		|  UNOP term
			={
			    $$ = buildtree( $1, $2, NIL );
			    }
		|  INCOP term
			={  $$ = buildtree( $1==INCR ? ASG PLUS : ASG MINUS,
						$2,
						bcon(1)  );
			    }
		|  SIZEOF term
			={  $$ = doszof( $2 ); }
		|  LP cast_type RP term  %prec INCOP
			={  $$ = buildtree( CAST, $2, $4 );
			    $$->in.left->in.op = FREE;
			    $$->in.op = FREE;
			    $$ = $$->in.right;
			    }
		|  SIZEOF LP cast_type RP  %prec SIZEOF
			={  $$ = doszof( $3 ); }
		|  term LB e RB
			={  $$ = buildtree( UNARY MUL, buildtree( SUBSR, $1, $3 ), NIL ); }	/* WEGA: SUBSR */
		|  funct_idn  RP
			={  if( Fflag ){ /* WEGA: -F writes the names of the called functions */
#ifdef OLD_VX
				if( $1->in.op == NAME ) fprintf( Ffile, "%s\n", &ntab[STP($1->sn.rsym)->sname] );
#else /* OLD_VX */
				if( $1->in.op == NAME ) fprintf( Ffile, "%s\n", &ntab[STP($1->tn.rval)->sname] );
#endif /* OLD_VX */
				else fprintf( Ffile, "*???*\n" );
				}
			    $$=buildtree(UNARY CALL,$1,NIL); }
		|  funct_idn elist  RP
			={  if( Fflag ){
#ifdef OLD_VX
				if( $1->in.op == NAME ) fprintf( Ffile, "%s\n", &ntab[STP($1->sn.rsym)->sname] );
#else /* OLD_VX */
				if( $1->in.op == NAME ) fprintf( Ffile, "%s\n", &ntab[STP($1->tn.rval)->sname] );
#endif /* OLD_VX */
				else fprintf( Ffile, "*???*\n" );
				}
			    $$=buildtree(CALL,$1,$2); }
		|  term STROP NAME
			={  if( $2 == DOT ){
				if( notlval( $1 ) ) uerror( "structure reference must be addressable" );
				$1 = buildtree( UNARY AND, $1, NIL );
				}
			    idname = (struct symtab *) $3;
			    $$ = buildtree( STREF, $1, buildtree( NAME, NIL, NIL ) );
			    }
		|  NAME %prec CM
			={  idname = (struct symtab *) $1;
			    /* recognize identifiers in initializations */
			    if( blevel==0 && STP(idname)->stype == UNDEF ) {
				register NODE *q;
				werror( "undeclared initializer name %s", &ntab[STP(idname)->sname] );
				q = block( FREE, NIL, NIL, INT, 0, INT );
#ifdef OLD_VX
				q->sn.rsym = (long) idname;
#else /* OLD_VX */
				q->tn.rval = (int) idname;
#endif /* OLD_VX */
				defid( q, EXTERN );
				}
			    $$=buildtree(NAME,NIL,NIL);
#ifndef OLD_VX
			    STP($1)->suse = -lineno;
#endif /* OLD_VX */
			}
		|  ICON
			={  $$=bcon(0);
			    $$->tn.lval = lastcon;
#ifdef OLD_VX
			    $$->sn.rsym = NONAME;
#else /* OLD_VX */
			    $$->tn.rval = NONAME;
#endif /* OLD_VX */
			    if( $1 ) $$->fn.csiz = $$->in.type = ctype(LONG);
			    }
		|  FCON
			={  $$=buildtree(FCON,NIL,NIL);
			    $$->fpn.dval = dcon;
			    }
		|  STRING
			={  $$ = getstr(); /* get string contents */ }
		|   LP  e  RP
			={ $$=$2; }
		;

cast_type:	  type null_decl
			={
			$$ = tymerge( $1, $2 );
			$$->in.op = NAME;
			$1->in.op = FREE;
			}
		;

null_decl:	   /* empty */ %prec CM
#ifdef OLD_VX
			={ $$ = bdty( NAME, NIL, -1L ); }
		|  LP RP
			={ $$ = bdty( UNARY CALL, bdty(NAME,NIL,-1L),0L); }
		|  LP null_decl RP LP RP
			={  $$ = bdty( UNARY CALL, $2, 0L ); }
#else /* OLD_VX */
			={ $$ = bdty( NAME, NIL, -1 ); }
		|  LP RP
			={ $$ = bdty( UNARY CALL, bdty(NAME,NIL,-1),0); }
		|  LP null_decl RP LP RP
			={  $$ = bdty( UNARY CALL, $2, 0 ); }
#endif /* OLD_VX */
		|  MUL null_decl
			={  goto umul; }
		|  null_decl LB RB
			={  goto uary; }
		|  null_decl LB lcon_e RB
			={  goto bary;  }
		|  LP null_decl RP
			={ $$ = $2; }
		;

funct_idn:	   NAME  LP 
			={  if( STP($1)->stype == UNDEF ){
				register NODE *q;
				q = block( FREE, NIL, NIL, FTN|INT, 0, INT );
#ifdef OLD_VX
				q->sn.rsym = $1;
#else /* OLD_VX */
				q->tn.rval = $1;
#endif /* OLD_VX */
				defid( q, EXTERN );
				}
			    idname = (struct symtab *) $1;
			    $$=buildtree(NAME,NIL,NIL);
#ifndef OLD_VX
			    STP(idname)->suse = -lineno;
#endif /* OLD_VX */
			}
		|  term  LP 
		;
%%

NODE *
mkty( t, d, s ) unsigned t; {
	return( block( TYPE, NIL, NIL, t, d, s ) );
	}

NODE *
#ifdef OLD_VX
bdty( op, p, v ) NODE *p; long v; {
#else /* OLD_VX */
bdty( op, p, v ) NODE *p; {
#endif /* OLD_VX */
	register NODE *q;

	q = block( op, p, NIL, INT, 0, INT );

	switch( op ){

	case UNARY MUL:
	case UNARY CALL:
		break;

	case LB:
		q->in.right = bcon(v);
		break;

	case NAME:
#ifdef OLD_VX
		q->sn.rsym = v;
#else /* OLD_VX */
		q->tn.rval = v;
#endif /* OLD_VX */
		break;

	default:
		cerror( "bad bdty" );
		}

	return( q );
	}

dstash( n ) OFFSZ n; { /* put n into the dimension table */
	if( curdim >= DIMTABSZ-1 ){
		cerror( "dimension table overflow");
		}
	dimtab[ curdim++ ] = n;
	}

savebc() {
	if( psavbc > & asavbc[BCSZ-4 ] ){
		cerror( "whiles, fors, etc. too deeply nested");
		}
	*psavbc++ = brklab;
	*psavbc++ = contlab;
	*psavbc++ = flostat;
	*psavbc++ = swx;
	flostat = 0;
	}

resetbc(mask){

	swx = *--psavbc;
	flostat = *--psavbc | (flostat&mask);
	contlab = *--psavbc;
	brklab = *--psavbc;

	}

addcase(p) register NODE *p; { /* add case to switch */

	p = optim( p );  /* change enum to ints */
	if( p->in.op != ICON ){
		uerror( "non-constant case expression");
		return;
		}
	if( swp == swtab ){
		uerror( "case not in switch");
		return;
		}
	if( swp >= &swtab[SWITSZ] ){
		cerror( "switch table overflow");
		}
	swp->sval = p->tn.lval;
	deflab( swp->slab = getlab() );
	++swp;
	tfree(p);
	}

adddef(){ /* add default case to switch */
	if( swtab[swx+1].slab >= 0 ){	/* WEGA: swtab[swx] holds the TEMP of the switch value */
		uerror( "duplicate default in switch");
		return;
		}
	if( swp == swtab ){
		uerror( "default not inside switch");
		return;
		}
	deflab( swtab[swx+1].slab = getlab() );
	}

swstart(){
	/* begin a switch block */
	if( swp >= &swtab[SWITSZ] ){
		cerror( "switch table overflow");
		}
	swp->slab = -1;
	++swp;
	}

swend(){ /* end a switch block */

	register struct sw *swbeg, *p, *q, *r, *r1;
	CONSZ temp;
	int tempi;

	swbeg = &swtab[swx+2];

	/* sort */

	r1 = swbeg;
	r = swp-1;

	while( swbeg < r ){
		/* bubble largest to end */
		for( q=swbeg; q<r; ++q ){
			if( q->sval > (q+1)->sval ){
				/* swap */
				r1 = q+1;
				temp = q->sval;
				q->sval = r1->sval;
				r1->sval = temp;
				tempi = q->slab;
				q->slab = r1->slab;
				r1->slab = tempi;
				}
			}
		r = r1;
		r1 = swbeg;
		}

	/* it is now sorted */

	for( p = swbeg+1; p<swp; ++p ){
		if( p->sval == (p-1)->sval ){
			uerror( "duplicate case in switch, %d", tempi=p->sval );
			return;
			}
		}

	genswitch( swbeg-2, swp-swbeg );
	swp = swbeg-2;
	}
