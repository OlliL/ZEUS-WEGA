# define NAME 2
# define STRING 3
# define ICON 4
# define FCON 5
# define PLUS 6
# define MINUS 8
# define MUL 11
# define AND 14
# define OR 17
# define ER 19
# define QUEST 21
# define COLON 22
# define ANDAND 23
# define OROR 24
# define ASOP 25
# define RELOP 26
# define EQUOP 27
# define DIVOP 28
# define SHIFTOP 29
# define INCOP 30
# define UNOP 31
# define STROP 32
# define TYPE 33
# define CLASS 34
# define STRUCT 35
# define RETURN 36
# define GOTO 37
# define IF 38
# define ELSE 39
# define SWITCH 40
# define BREAK 41
# define CONTINUE 42
# define WHILE 43
# define DO 44
# define FOR 45
# define DEFAULT 46
# define CASE 47
# define SIZEOF 48
# define ENUM 49
# define LP 50
# define RP 51
# define LC 52
# define RC 53
# define LB 54
# define RB 55
# define CM 56
# define SM 57
# define ASSIGN 58

# line 109 "../../cgram1.y"
static char sccsid[] = "@[$]cgram1.y\t2.5  10/06/83 12:58:30 Copr. 1981 87wega3.2.";
# include "mfile1"
#define yyclearin yychar = -1
#define yyerrok yyerrflag = 0
extern int yychar;
extern short yyerrflag;
#ifndef YYMAXDEPTH
#define YYMAXDEPTH 150
#endif
YYSTYPE yylval, yyval;

# line 129 "../../cgram1.y"
	CONSZ lcons();
	static int fake = 0;
	static char fakename[128] = "";	/* WEGA: 128 bytes of data (0x3e of /lib/cparse) */
# define YYERRCODE 256

# line 845 "../../cgram1.y"


NODE *
mkty( t, d, s ) unsigned t; {
	return( block( TYPE, NIL, NIL, t, d, s ) );
	}

NODE *
bdty( op, p, v ) NODE *p; {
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
		q->tn.rval = v;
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
short yyexca[] ={
-1, 1,
	0, -1,
	2, 21,
	11, 21,
	50, 21,
	57, 21,
	-2, 0,
-1, 19,
	56, 78,
	57, 78,
	-2, 7,
-1, 24,
	56, 77,
	57, 77,
	-2, 75,
-1, 32,
	52, 43,
	-2, 41,
-1, 34,
	52, 35,
	-2, 33,
	};
# define YYNPROD 181
# define YYLAST 1153
short yyact[]={

 231,  24, 265, 251,  87,  85,  86,  26,  91,  78,
 229,  26,  76,  26,  64,  77,  21,  10,   9,  14,
  21,  96,  21,  40,  42, 128, 127,  94,   6,  18,
  98,  80,  79,  16, 143,  90, 106, 241, 242, 246,
 154, 250, 239, 240, 247, 248, 249, 253, 252,  81,
  73,  82,  57, 106, 230,  22,  26,  93, 243,  22,
  50,  22, 161,  72,  54,  21, 108, 232, 227,  10,
   9,  14, 195,  20, 274, 129,  94, 306, 273, 305,
  26, 300,  75, 144, 148,  16,  92,  36, 259,  21,
 104, 289,  19, 152, 205,  36,  35, 269, 268, 162,
 199,  89,  68, 188,  22, 198,  93,  69,  41,  43,
 153, 152, 163, 164, 165, 167, 169, 171, 173, 175,
 176, 178, 180, 182, 183, 184, 185, 186,  22, 101,
  97, 129, 283,  99, 190,  17, 256,  38,  47, 158,
 160,  39,  48, 144,  38,  67, 100, 110,  39, 187,
 157,  47,  66, 107, 151,  48, 202, 189,  71, 136,
 137, 138, 139, 140, 141,  63,  47, 206,   8, 207,
  48, 208, 221, 209, 255, 210,  28, 192, 211, 215,
 212, 132, 213, 134, 251,  87,  85,  86, 203, 129,
  78, 156, 258,  76, 201, 221,  77, 150,  33, 225,
  55, 135,  93,  46,  31, 133, 295,  26, 287, 226,
 219, 217,  80,  79, 216, 254,  21, 193, 241, 242,
 246, 197, 250, 239, 240, 247, 248, 249, 253, 252,
  81, 280,  82, 228, 106, 197, 257,  70, 266, 243,
 105,  62, 271, 296, 261, 262, 263, 264,  10, 267,
  14, 145,  45, 281, 284,  22, 275, 244,  55, 149,
 196,  95, 279, 278,  16,  27, 277,  27, 276, 223,
 224, 149,  51, 286, 196, 222, 220, 290, 291, 266,
 293, 292, 285,   9,  52,  84,  87,  85,  86,  30,
 100, 117,   4, 282, 114, 272, 115, 302, 297, 117,
  65, 266, 220, 303, 114, 191, 115,  58, 113, 117,
  95, 145, 119,  80,  79, 120, 113, 121, 109, 124,
  34, 122, 123, 125, 111, 118, 113, 116,  10,   9,
  14,  81,   7,  82,  27,  32, 155, 245, 103, 130,
 114,  29, 115,  49,  16, 117,  25,  59, 119, 304,
  44, 120, 200, 121, 112, 124, 126, 122, 123, 125,
 111, 118, 113, 116,  88,  53,  56, 159, 204, 102,
  61,  60,  37,   3,   2, 147, 114,  83, 115,  11,
  12, 117,   5,  23, 119, 301,  13, 120,  15, 121,
 112, 124, 126, 122, 123, 125, 111, 118, 113, 116,
 238, 236, 237, 235, 233, 234,   1,   0,   0,   0,
   0,   0, 114,   0, 115,   0,   0, 117,   0,   0,
 119, 299,   0, 120,   0, 121, 112, 124, 126, 122,
 123, 125, 111, 118, 113, 116,   0, 114, 244, 115,
   0,   0, 117,   0,   0,   0,   0,   0,   0,   0,
 114,   0, 115,   0,   0, 117,   0, 298, 119, 113,
 116, 120, 112, 121, 126, 124, 294, 122, 123, 125,
 111, 118, 113, 116, 114,   0, 115,   0,   0, 117,
   0,   0, 119,   0,   0, 120,   0, 121,   0, 124,
   0, 122, 123, 125, 111, 118, 113, 116,   0, 114,
 112, 115, 126,   0, 117,   0,   0, 119,   0,   0,
 120,   0, 121,   0, 124,   0, 122, 123, 125, 111,
 118, 113, 116,   0, 112, 288, 126,   0,   0,   0,
   0,   0,   0, 114,   0, 115,   0,   0, 117,   0,
   0,   0,   0,   0,   0,   0,   0,   0,   0, 112,
 260, 126, 114, 111, 115, 113, 116, 117,   0,   0,
 119,   0,   0, 120,   0, 121,   0, 124,   0, 122,
 123, 125, 111, 118, 113, 116, 114,   0, 115,   0,
   0, 117,   0,   0, 119,   0,   0, 120,   0, 121,
   0, 124, 214, 122, 123, 125, 111, 118, 113, 116,
   0, 218, 112,   0, 126,   0,   0,   0,   0,   0,
   0,   0, 114,   0, 115,   0, 114, 117, 115,   0,
 119, 117,   0, 120, 119, 121, 112, 124, 126, 122,
 123, 125, 111, 118, 113, 116, 111, 118, 113, 116,
   0,   0,   0,   0,   0,   0,   0,   0, 114,   0,
 115,   0,   0, 117,   0,   0, 119, 194,   0, 120,
   0, 121, 112, 124, 126, 122, 123, 125, 111, 118,
 113, 116, 114,   0, 115,   0,   0, 117,   0,   0,
 119,   0,   0, 120,   0, 121,   0, 124,   0, 122,
 123, 125, 111, 118, 113, 116,   0,   0, 112,   0,
 126,  84,  87,  85,  86,   0,   0,  78,   0,   0,
  76,   0,   0,  77,  84,  87,  85,  86,   0,   0,
  78,   0,   0,  76, 126,   0,  77,   0,   0,  80,
  79,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   0,   0,  80,  79,   0,   0,   0,  81,   0,  82,
   0,   0,  84,  87,  85,  86,   0, 181,  78,   0,
  81,  76,  82,   0,  77,  84,  87,  85,  86,   0,
 179,  78,   0,   0,  76,   0,   0,  77,   0,   0,
  80,  79,   0,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,  80,  79,   0,   0,   0,  81,   0,
  82,   0,   0,  84,  87,  85,  86,   0, 177,  78,
   0,  81,  76,  82,   0,  77,  84,  87,  85,  86,
   0, 174,  78,   0,   0,  76,   0,   0,  77,   0,
   0,  80,  79,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,  80,  79,   0,   0,   0,  81,
   0,  82,   0,   0,  84,  87,  85,  86,   0, 172,
  78,   0,  81,  76,  82,   0,  77,  84,  87,  85,
  86,   0, 170,  78,   0,   0,  76,   0,   0,  77,
   0,   0,  80,  79,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0,  80,  79,   0,   0,   0,
  81,   0,  82,   0,   0,  84,  87,  85,  86,   0,
 168,  78,   0,  81,  76,  82,   0,  77,  84,  87,
  85,  86,   0, 166,  78,   0,   0,  76,   0,   0,
  77,   0,   0,  80,  79, 114,   0, 115,   0,   0,
 117,   0,   0, 119,   0,   0,  80,  79, 121,   0,
   0,  81,   0,  82,   0, 111, 118, 113, 116,   0,
 270,   0,   0,   0,  81,   0,  82,   0, 131,  84,
  87,  85,  86,   0,   0,  78,   0,   0,  76,   0,
   0,  77,  84,  87,  85,  86,   0,   0,  78,   0,
   0,  76,   0,   0,  77,   0,   0,  80,  79,   0,
  10, 114,  14, 115,   0,   0, 117,   0,   0, 119,
  80,  79, 120,   0, 121,  81,  16,  82, 122,   0,
   0, 111, 118, 113, 116,   0,   0,   0,  81,   0,
  82,   0,  74,  84,  87,  85,  86,   0,   0,  78,
   0,   0,  76,   0,   0,  77,  84,  87,  85,  86,
   0,   0,  78,   0,   0,  76,   0,   0,  77,   0,
   0,  80,  79,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,  80,  79,   0,   0, 114,  81,
 115,  82, 146, 117,  84,  87,  85,  86,   0,   0,
  78,   0,  81,  76,  82,   0,  77,   0, 111, 118,
 113, 116,   0, 114,   0, 115,   0,   0, 117,   0,
   0, 119,  80,  79, 120,   0, 121,   0, 124,   0,
 122, 123,   0, 111, 118, 113, 116,   0,   0, 114,
  81, 115, 142,   0, 117,   0,   0, 119,   0,   0,
 120,   0, 121,   0,   0,   0,   0,   0,   0, 111,
 118, 113, 116 };
short yypact[]={

-1000,  36,-1000,-1000,-1000,  78,-1000, 215, 249,-1000,
 256,-1000,-1000, 152, 333, 146, 318,-1000,  39,  87,
-1000, 205, 205, 201, 116,   2, 222,-1000,-1000,-1000,
 251, 215,-1000, 305,-1000,-1000,-1000,-1000, 190, 110,
 116,  87, 101,  94,  51,-1000,-1000, 186, 103, 980,
-1000,-1000,-1000,  44,-1000,  54,  74,-1000,-  28,   9,
-1000,-  16,-1000,-1000,  98,1044,-1000,-1000,-1000, 316,
-1000,-1000,  92, 666, 916, 151,1044,1044,1044,1044,
1044,1082, 967,1031, 221,-1000,-1000,-1000, 144, 215,
  55,-1000,  87,  88,-1000,-1000, 138, 305,-1000,-1000,
  87,-1000,-1000,-1000,   5,  42,-1000,-1000, 642,-1000,
-1000,1044,1044, 865, 852, 814, 801, 763,1044, 750,
 712, 699,1044,1044,1044,1044,1044,  47,-1000, 666,
 916,-1000,-1000,1044, 303,-1000, 151, 151, 151, 151,
 151, 151, 967, 166, 606, 210,-1000,  49, 666,-1000,
-1000,-1000,-1000,-1000,-1000,1044,-1000,-1000,-1000, 295,
  37,-1000,-1000, 431, 666,-1000,1044, 280,1044, 280,
1044, 288,1044,-1000,1044, 527,1072,1044, 929,1044,
 610,1044,1123, 995, 570, 666, 666, 126, 916,  47,
 546,-1000, 159,1044,-1000, 118, 224, 210,1044,-1000,
  54,-1000, 666,  11,   1,-1000, 666, 666, 666, 666,
 666, 666, 666, 666,1044,-1000,-1000, 121,-1000, 283,
 151,  81,-1000, 141, 118, 666,-1000,-1000,  31,-1000,
-1000, 493,-1000, 182, 182, 182, 182,1044, 182,  41,
  40, 903, 293,-1000,  21, 182, 218, 216,-1000, 213,
 212, 209,1044, 271,1097,-1000,-1000,  77, 204,-1000,
-1000, 243,-1000,-1000, 230, 157, 642,-1000,-1000,-1000,
-1000, 468,  34,-1000,-1000,-1000,1044,1044,1044,1044,
-1000, 444,-1000,-1000, 155,-1000, 193, 182,-1000,-1000,
 406, 370,  24, 334,-1000,-1000,1044,-1000,-1000,-1000,
1044,-1000, 298,  22,  20,-1000,-1000 };
short yypgo[]={

   0, 406,  40, 405, 404, 403, 402, 401, 400, 388,
 386,  14, 383,   0,   2,  82,  28, 382, 168, 380,
 379,  34,  72, 377,   8,  86,   1, 375, 374, 373,
  29, 372, 371, 370,  67, 369, 368,  10, 367,  35,
 332, 366,  21,  52, 365, 364,  64, 352, 350,  73,
 347, 346, 343,  26,  25, 339, 338, 337, 336, 300 };
short yyr1[]={

   0,   1,   1,  28,  28,  29,  29,  31,  29,  32,
  33,  33,  36,  36,  38,  38,  38,  35,  35,  35,
  17,  17,  16,  16,  16,  16,  40,  18,  18,  18,
  18,  18,  19,  19,   9,   9,  41,  41,  43,  43,
  20,  20,  10,  10,  44,  44,  46,  46,  39,  47,
  39,  24,  24,  24,  24,  24,  26,  26,  26,  26,
  26,  26,  25,  25,  25,  25,  25,  25,  25,  12,
  48,  48,  30,  50,  30,  51,  51,  49,  49,  49,
  49,  53,  53,  54,  54,  42,  42,  45,  45,  52,
  52,  55,  34,  56,  37,  37,  37,  37,  37,  37,
  37,  37,  37,  37,  37,  37,  37,  37,  37,  37,
  37,  57,  57,  57,   7,   4,   3,   5,   6,   8,
  58,   2,  59,  11,  14,  14,  27,  27,  13,  13,
  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,
  13,  13,  13,  13,  13,  13,  13,  13,  13,  13,
  13,  13,  13,  15,  15,  15,  15,  15,  15,  15,
  15,  15,  15,  15,  15,  15,  15,  15,  15,  15,
  15,  21,  22,  22,  22,  22,  22,  22,  22,  23,
  23 };
short yyr2[]={

   0,   2,   0,   1,   1,   2,   3,   0,   4,   2,
   2,   0,   2,   0,   3,   4,   0,   3,   2,   2,
   1,   0,   2,   2,   1,   1,   1,   1,   2,   3,
   1,   1,   5,   2,   1,   2,   1,   3,   1,   3,
   5,   2,   1,   2,   1,   3,   2,   1,   1,   0,
   4,   1,   1,   3,   2,   1,   2,   3,   3,   4,
   1,   3,   2,   3,   3,   4,   3,   3,   2,   2,
   1,   3,   1,   0,   4,   1,   1,   1,   1,   3,
   6,   1,   3,   1,   4,   0,   1,   0,   1,   0,
   1,   1,   4,   1,   2,   1,   2,   2,   2,   7,
   4,   2,   2,   2,   2,   3,   3,   1,   2,   2,
   2,   2,   3,   2,   1,   4,   3,   4,   6,   4,
   0,   2,   0,   2,   1,   0,   1,   3,   3,   3,
   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,
   3,   4,   4,   4,   4,   4,   4,   4,   4,   5,
   3,   3,   1,   2,   2,   2,   2,   2,   2,   2,
   4,   4,   4,   2,   3,   3,   1,   1,   1,   1,
   3,   2,   0,   2,   5,   2,   3,   4,   3,   2,
   2 };
short yychk[]={

-1000,-   1,-  28,-  29, 256,-  17,-  16,-  40,-  18,  34,
  33,-  20,-  19,-  10,  35,-   9,  49,  57,-  30,-  25,
-  49,  11,  50,-  12,-  26,-  51,   2, 256,-  18,-  40,
  33,  52,   2,  52,   2,  57,  56,-  31,  50,  54,
-  26,-  25,-  26,-  25,-  48,  51,   2,  50,  54,-  52,
  58,  50,  33,-  44,-  46,-  18,-  41,-  43,   2,-  50,
-  32,-  33,  51,  55,-  11,-  59,  51,  51,  51,  56,
  51,  55,-  11,-  13,  52,-  15,  11,  14,   8,  31,
  30,  48,  50,-  23,   2,   4,   5,   3,-  45,  57,
-  39,-  24,-  25,-  26,  22, 256,-  42,  56,  58,-  49,
-  25,-  34,-  35,-  56,-  16, 256,  52,  55,-  13,   2,
  55,  26,  56,  28,   6,   8,  29,  11,  27,  14,
  17,  19,  23,  24,  21,  25,  58,-  53,-  54,-  13,
-  55,  52,  30,  54,  32,  50,-  15,-  15,-  15,-  15,
-  15,-  15,  50,-  21,-  13,-  18,  51,-  27,-  13,  50,
  53,-  46,  56,  22,-   2,-  58,  53,-  43,-   2,-  38,
-  39,  57,  57,-  13,-  13,-  13,  58,-  13,  58,-  13,
  58,-  13,  58,-  13,  58,-  13,-  13,  58,-  13,  58,
-  13,  58,-  13,-  13,-  13,-  13,-  13,-  42,  56,-  53,
-  13,   2,-  21,  51,  51,-  22,  50,  11,  56,  51,
-  47,-   2,-  13,-  16,-  36,  57,-  13,-  13,-  13,-  13,
-  13,-  13,-  13,-  13,  22,  53,-  54,-  42,  55,  51,
-  15,  54,  51,-  22,-  22,-  13,-  24,  57,-  30,-  37,
  53,-  13,-  34,-   4,-   3,-   5,-   7,-   6,-   8,  41,
  42,  36,  37,  57, 256,-  57,  38,  43,  44,  45,
  40,   2,  47,  46,-  13,  53,  55,-  11,  51,  57,
  57,-  37,-  37,-  37,-  37,-  14,-  13,-  37,  57,  57,
  57,-  13,   2,  57,  53,-  37,  50,  50,  50,  50,
  22,-  13,  22,  55,  50,  39,  43,  51,  57,  57,
-  13,-  13,-  14,-  13,  22,  51,  50,-  37,  51,  51,
  57,  51,-  13,-  14,  51,  57,  57 };
short yydef[]={

   2,-   2,   1,   3,   4,   0,  20,  24,  25,  26,
  27,  30,  31,   0,  42,   0,  34,   5,   0,-   2,
  72,   0,   0,   0,-   2,  89,  60,  76,  22,  23,
  28,   0,-   2,   0,-   2,   6,  73,  11,   0, 122,
  56,  62,   0,   0,   0,  68,  70,   0, 122,   0,
  90,  69,  29,  87,  44,  47,  85,  36,  38,   0,
   8,   0,  63,  64,   0,   0,  61,  66,  67,   0,
  57,  58,   0,  79,   0, 152,   0,   0,   0,   0,
   0,   0,   0,   0, 166, 167, 168, 169,   0,  88,
  46,  48,  51,  52, 120,  55,   0,  86, 120,  74,
  78,   9,  10,  16,   0,   0,  93,  65, 123,  71,
  59,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0,   0,   0,  85,  81,  83,
   0,  91, 153,   0,   0, 180, 154, 155, 156, 157,
 158, 159,   0,   0,   0, 172, 163,   0, 126, 179,
  40,  45,  49, 120,  54,   0,  32,  37,  39,  13,
   0,  18,  19, 128, 129, 130,   0, 131,   0, 132,
   0, 133,   0, 134,   0, 135, 136,   0, 137,   0,
 138,   0, 139, 140,   0, 150, 151,   0,  86,  85,
   0, 165,   0,   0, 170, 171, 172, 172,   0, 164,
   0,  53, 121,   0,   0,  17, 142, 143, 144, 145,
 141, 146, 147, 148,   0,  80,  82,   0, 162, 161,
 160, 122, 173,   0, 175, 127,  50,  14,   0,  12,
  92,   0,  95,   0,   0,   0,   0, 125,   0,   0,
   0,   0,   0, 107,   0,   0,   0,   0, 114,   0,
   0, 166,   0,   0, 149,  84, 176,   0, 178,  15,
  94,  96,  97,  98,   0,   0, 124, 101, 102, 103,
 104,   0,   0, 108, 109, 110,   0,   0, 125,   0,
 111,   0, 113, 177,   0, 116,   0,   0, 105, 106,
   0,   0,   0,   0, 112, 174,   0, 100, 115, 117,
 125, 119,   0,   0,   0, 118,  99 };
#
/* @[$]yaccpar	1.1  07/24/82 02:17:32 - 87wega3.2 */
# define YYFLAG -1000
# define YYERROR goto yyerrlab
# define YYACCEPT return(0)
# define YYABORT return(1)

/*	parser for yacc output	*/

int yydebug = 0; /* 1 for debugging */
YYSTYPE yyv[YYMAXDEPTH]; /* where the values are stored */
int yychar = -1; /* current input token number */
int yynerrs = 0;  /* number of errors */
short yyerrflag = 0;  /* error recovery flag */

yyparse() {

	short yys[YYMAXDEPTH];
	short yyj, yym;
	register YYSTYPE *yypvt;
	register short yystate, *yyps, yyn;
	register YYSTYPE *yypv;
	register short *yyxi;

	yystate = 0;
	yychar = -1;
	yynerrs = 0;
	yyerrflag = 0;
	yyps= &yys[-1];
	yypv= &yyv[-1];

 yystack:    /* put a state and value onto the stack */

	if( yydebug  ) printf( "state %d, char 0%o\n", yystate, yychar );
		if( ++yyps> &yys[YYMAXDEPTH] ) { yyerror( "yacc stack overflow" ); return(1); }
		*yyps = yystate;
		++yypv;
		*yypv = yyval;

 yynewstate:

	yyn = yypact[yystate];

	if( yyn<= YYFLAG ) goto yydefault; /* simple state */

	if( yychar<0 ) if( (yychar=yylex())<0 ) yychar=0;
	if( (yyn += yychar)<0 || yyn >= YYLAST ) goto yydefault;

	if( yychk[ yyn=yyact[ yyn ] ] == yychar ){ /* valid shift */
		yychar = -1;
		yyval = yylval;
		yystate = yyn;
		if( yyerrflag > 0 ) --yyerrflag;
		goto yystack;
		}

 yydefault:
	/* default state action */

	if( (yyn=yydef[yystate]) == -2 ) {
		if( yychar<0 ) if( (yychar=yylex())<0 ) yychar = 0;
		/* look through exception table */

		for( yyxi=yyexca; (*yyxi!= (-1)) || (yyxi[1]!=yystate) ; yyxi += 2 ) ; /* VOID */

		while( *(yyxi+=2) >= 0 ){
			if( *yyxi == yychar ) break;
			}
		if( (yyn = yyxi[1]) < 0 ) return(0);   /* accept */
		}

	if( yyn == 0 ){ /* error */
		/* error ... attempt to resume parsing */

		switch( yyerrflag ){

		case 0:   /* brand new error */

			yyerror( "syntax error" );
		yyerrlab:
			++yynerrs;

		case 1:
		case 2: /* incompletely recovered error ... try again */

			yyerrflag = 3;

			/* find a state where "error" is a legal shift action */

			while ( yyps >= yys ) {
			   yyn = yypact[*yyps] + YYERRCODE;
			   if( yyn>= 0 && yyn < YYLAST && yychk[yyact[yyn]] == YYERRCODE ){
			      yystate = yyact[yyn];  /* simulate a shift of "error" */
			      goto yystack;
			      }
			   yyn = yypact[*yyps];

			   /* the current yyps has no shift onn "error", pop stack */

			   if( yydebug ) printf( "error recovery pops state %d, uncovers %d\n", *yyps, yyps[-1] );
			   --yyps;
			   --yypv;
			   }

			/* there is no state on the stack with an error shift ... abort */

	yyabort:
			return(1);


		case 3:  /* no shift yet; clobber input char */

			if( yydebug ) printf( "error recovery discards char %d\n", yychar );

			if( yychar == 0 ) goto yyabort; /* don't discard EOF, quit */
			yychar = -1;
			goto yynewstate;   /* try again in the same state */

			}

		}

	/* reduction by production yyn */

		if( yydebug ) printf("reduce %d\n",yyn);
		yyps -= yyr2[yyn];
		yypvt = yypv;
		yypv -= yyr2[yyn];
		yyval = yypv[1];
		yym=yyn;
			/* consult goto table to find next state */
		yyn = yyr1[yyn];
		yyj = yypgo[yyn] + *yyps + 1;
		if( yyj>=YYLAST || yychk[ yystate = yyact[yyj] ] != -yyn ) yystate = yyact[yypgo[yyn]];
		switch(yym){
			
case 2:
# line 136 "../../cgram1.y"
ftnend(); break;
case 3:
# line 139 "../../cgram1.y"
{ curclass = SNULL;  blevel = 0; } break;
case 4:
# line 141 "../../cgram1.y"
{ curclass = SNULL;  blevel = 0; } break;
case 5:
# line 145 "../../cgram1.y"
{  yypvt[-1].nodep->in.op = FREE; } break;
case 6:
# line 147 "../../cgram1.y"
{  yypvt[-2].nodep->in.op = FREE;
			    if( paramno ) uerror( "Inappropriate parameter(s" );
			    } break;
case 7:
# line 150 "../../cgram1.y"
{
				defid( tymerge(yypvt[-1].nodep,yypvt[-0].nodep), curclass==STATIC?STATIC:EXTDEF );
				refid( STP(yypvt[-0].nodep->tn.rval) );
				autooff = 0;
				} break;
case 8:
# line 155 "../../cgram1.y"
{  
			    if( blevel ) cerror( "fcn level error" );
			    if( reached ) retstat |= NRETVAL; 
			    yypvt[-3].nodep->in.op = FREE;
			    ftnend();
			    } break;
case 11:
# line 166 "../../cgram1.y"
{  blevel = 1; } break;
case 13:
# line 171 "../../cgram1.y"
{  bccode();
			    locctr(PROG);
			    } break;
case 14:
# line 177 "../../cgram1.y"
{  yypvt[-1].nodep->in.op = FREE; } break;
case 15:
# line 179 "../../cgram1.y"
{  yypvt[-2].nodep->in.op = FREE; } break;
case 17:
# line 183 "../../cgram1.y"
{ curclass = SNULL;  yypvt[-2].nodep->in.op = FREE; } break;
case 18:
# line 185 "../../cgram1.y"
{ curclass = SNULL;  yypvt[-1].nodep->in.op = FREE; } break;
case 19:
# line 187 "../../cgram1.y"
{  curclass = SNULL; } break;
case 21:
# line 191 "../../cgram1.y"
{  yyval.nodep = mkty(INT,0,INT);  curclass = SNULL; } break;
case 22:
# line 194 "../../cgram1.y"
{  yyval.nodep = yypvt[-0].nodep; } break;
case 24:
# line 197 "../../cgram1.y"
{  yyval.nodep = mkty(INT,0,INT); } break;
case 25:
# line 199 "../../cgram1.y"
{ curclass = SNULL ; } break;
case 26:
# line 204 "../../cgram1.y"
{  curclass = yypvt[-0].intval; } break;
case 28:
# line 209 "../../cgram1.y"
{  yypvt[-1].nodep->in.type = types( yypvt[-1].nodep->in.type, yypvt[-0].nodep->in.type, UNDEF );
			    yypvt[-0].nodep->in.op = FREE;
			    } break;
case 29:
# line 213 "../../cgram1.y"
{  yypvt[-2].nodep->in.type = types( yypvt[-2].nodep->in.type, yypvt[-1].nodep->in.type, yypvt[-0].nodep->in.type );
			    yypvt[-1].nodep->in.op = yypvt[-0].nodep->in.op = FREE;
			    } break;
case 32:
# line 221 "../../cgram1.y"
{ yyval.nodep = dclstruct(yypvt[-4].intval); } break;
case 33:
# line 223 "../../cgram1.y"
{  yyval.nodep = rstruct(yypvt[-0].intval,0);  stwart = instruct; } break;
case 34:
# line 227 "../../cgram1.y"
{  yyval.intval = bstruct(0,0); } break;
case 35:
# line 229 "../../cgram1.y"
{  yyval.intval = bstruct(yypvt[-0].intval,0); } break;
case 38:
# line 237 "../../cgram1.y"
{  moedef( yypvt[-0].intval ); } break;
case 39:
# line 239 "../../cgram1.y"
{  strucoff = yypvt[-0].intval;  moedef( yypvt[-2].intval ); } break;
case 40:
# line 243 "../../cgram1.y"
{ yyval.nodep = dclstruct(yypvt[-4].intval);  } break;
case 41:
# line 245 "../../cgram1.y"
{  if( STP(yypvt[-0].intval)->sclass != STNAME && STP(yypvt[-0].intval)->sclass != UNAME )
				yypvt[-0].intval = (int) lookup( &ntab[STP(yypvt[-0].intval)->sname], SMOS, 1, 1 );
			    yyval.nodep = rstruct(yypvt[-0].intval,yypvt[-1].intval); } break;
case 42:
# line 251 "../../cgram1.y"
{  yyval.intval = bstruct(0,yypvt[-0].intval);  stwart=0; } break;
case 43:
# line 253 "../../cgram1.y"
{  yyval.intval = bstruct(yypvt[-0].intval,yypvt[-1].intval);  stwart=0;  } break;
case 46:
# line 261 "../../cgram1.y"
{ if( curclass != MOU ) curclass = SNULL;  stwart=0; yypvt[-1].nodep->in.op = FREE; } break;
case 47:
# line 263 "../../cgram1.y"
{  if( curclass != MOU ){
				curclass = SNULL;
				}
			    else {
				sprintf( fakename, "$%dFAKE", fake++ );
				defid( tymerge(yypvt[-0].nodep, bdty(NAME,NIL,lookup( fakename, SMOS, 1, 0 ))), curclass );
				werror( "structure typed union member must be named" );
				}
			    stwart = 0;
			    yypvt[-0].nodep->in.op = FREE;
			    } break;
case 48:
# line 278 "../../cgram1.y"
{ defid( tymerge(yypvt[-1].nodep,yypvt[-0].nodep), curclass);  stwart = instruct; } break;
case 49:
# line 279 "../../cgram1.y"
{yyval.nodep=yypvt[-2].nodep;} break;
case 50:
# line 280 "../../cgram1.y"
{ defid( tymerge(yypvt[-4].nodep,yypvt[-0].nodep), curclass);  stwart = instruct; } break;
case 53:
# line 286 "../../cgram1.y"
{  if( !(instruct&INSTRUCT) ) uerror( "field outside struct" );
			    if( yypvt[-0].intval<0 || yypvt[-0].intval >= FIELD ){
				uerror( "illegal field size" );
				yypvt[-0].intval = 1;
				}
			    defid( tymerge(yypvt[-3].nodep,yypvt[-2].nodep), FIELD|yypvt[-0].intval );
			    yyval.nodep = NIL;
			    } break;
case 54:
# line 296 "../../cgram1.y"
{  if( !(instruct&INSTRUCT) ) uerror( "field outside struct" );
			    falloc( (struct symtab *) 0, yypvt[-0].intval, -1, yypvt[-2].nodep );  /* alignment or hole */
			    yyval.nodep = NIL;
			    } break;
case 55:
# line 301 "../../cgram1.y"
{  yyval.nodep = NIL; } break;
case 56:
# line 306 "../../cgram1.y"
{  umul:
				yyval.nodep = bdty( UNARY MUL, yypvt[-0].nodep, 0 ); } break;
case 57:
# line 309 "../../cgram1.y"
{  uftn:
				yyval.nodep = bdty( UNARY CALL, yypvt[-2].nodep, 0 );  } break;
case 58:
# line 312 "../../cgram1.y"
{  uary:
				if( yypvt[-2].nodep->in.op == LB ) uerror( "illegal null dimension" );
				yyval.nodep = bdty( LB, yypvt[-2].nodep, 0 );  } break;
case 59:
# line 316 "../../cgram1.y"
{  bary:	/* WEGA: the dimension is a long (lcon_e) */
				if( yypvt[-1].yylong <= 0 ) uerror( "zero or negative subscript" );
				else if( yypvt[-1].yylong > 0x10000L ) uerror( "dimension too large" );
				yyval.nodep = block( LB, yypvt[-3].nodep, NIL, INT, 0, INT );
				yyval.nodep->in.right = bcon( 0 );
				yyval.nodep->in.right->tn.lval = yypvt[-1].yylong;
				yyval.nodep->in.right->fn.csiz = yyval.nodep->in.right->in.type = ctype( LONG );
				} break;
case 60:
# line 325 "../../cgram1.y"
{  yyval.nodep = bdty( NAME, NIL, yypvt[-0].intval );  } break;
case 61:
# line 327 "../../cgram1.y"
{ yyval.nodep=yypvt[-1].nodep; } break;
case 62:
# line 330 "../../cgram1.y"
{  goto umul; } break;
case 63:
# line 332 "../../cgram1.y"
{  goto uftn; } break;
case 64:
# line 334 "../../cgram1.y"
{  goto uary; } break;
case 65:
# line 336 "../../cgram1.y"
{  goto bary; } break;
case 66:
# line 338 "../../cgram1.y"
{ yyval.nodep = yypvt[-1].nodep; } break;
case 67:
# line 340 "../../cgram1.y"
{
				if( blevel!=0 ) uerror("fcn in bad context");
				yyval.nodep = bdty( UNARY CALL, bdty(NAME,NIL,yypvt[-2].intval), 0 );
				stwart = 0;
				} break;
case 68:
# line 346 "../../cgram1.y"
{
				yyval.nodep = bdty( UNARY CALL, bdty(NAME,NIL,yypvt[-1].intval), 0 );
				stwart = 0;
				} break;
case 69:
# line 353 "../../cgram1.y"
{
				/* turn off typedefs for argument names */
				stwart = SEENAME;
				} break;
case 70:
# line 360 "../../cgram1.y"
{ ftnarg( yypvt[-0].intval );  stwart = SEENAME; } break;
case 71:
# line 362 "../../cgram1.y"
{ ftnarg( yypvt[-0].intval );  stwart = SEENAME; } break;
case 73:
# line 367 "../../cgram1.y"
{yyval.nodep=yypvt[-2].nodep;} break;
case 75:
# line 371 "../../cgram1.y"
{  defid( yypvt[-0].nodep = tymerge(yypvt[-1].nodep,yypvt[-0].nodep), curclass);
			    beginit(yypvt[-0].nodep->tn.rval);
			    } break;
case 77:
# line 378 "../../cgram1.y"
{  nidcl( tymerge(yypvt[-1].nodep,yypvt[-0].nodep) ); } break;
case 78:
# line 380 "../../cgram1.y"
{  defid( tymerge(yypvt[-1].nodep,yypvt[-0].nodep), uclass(curclass) );
			} break;
case 79:
# line 384 "../../cgram1.y"
{  doinit( yypvt[-0].nodep );
			    endinit(); } break;
case 80:
# line 387 "../../cgram1.y"
{  endinit(); } break;
case 83:
# line 396 "../../cgram1.y"
{  doinit( yypvt[-0].nodep ); } break;
case 84:
# line 398 "../../cgram1.y"
{  irbrace(); } break;
case 89:
# line 410 "../../cgram1.y"
{  werror( "old-fashioned initialization" ); } break;
case 91:
# line 415 "../../cgram1.y"
{  ilbrace(); } break;
case 92:
# line 421 "../../cgram1.y"
{  --blevel;
			    if( blevel == 1 ) blevel = 0;
			    clearst( blevel );
			    psavbc -= 2;	/* WEGA: autooff is a long, lregvar is saved too */
			    autooff = *(OFFSZ *)psavbc;
			    regvar = *--psavbc;
			    lregvar = *--psavbc;
			    bfend();
			    } break;
case 93:
# line 433 "../../cgram1.y"
{  if( blevel == 1 ) dclargs();
			    ++blevel;
			    if( psavbc > &asavbc[BCSZ-2] ) cerror( "nesting too deep" );
			    *psavbc++ = lregvar;
			    *psavbc++ = regvar;
			    *(OFFSZ *)psavbc = autooff;
			    psavbc += 2;
			    } break;
case 94:
# line 444 "../../cgram1.y"
{ ecomp( yypvt[-1].nodep ); } break;
case 96:
# line 447 "../../cgram1.y"
{ deflab(yypvt[-1].intval);
			   reached = 1;
			   } break;
case 97:
# line 451 "../../cgram1.y"
{  if( yypvt[-1].intval != NOLAB ){
				deflab( yypvt[-1].intval );
				reached = 1;
				}
			    } break;
case 98:
# line 457 "../../cgram1.y"
{  branch(  contlab );
			    deflab( brklab );
			    if( (flostat&FBRK) || !(flostat&FLOOP)) reached = 1;
			    else reached = 0;
			    resetbc(0);
			    } break;
case 99:
# line 464 "../../cgram1.y"
{  deflab( contlab );
			    if( flostat & FCONT ) reached = 1;
			    ecomp( buildtree( CBRANCH, buildtree( NOT, yypvt[-2].nodep, NIL ), bcon( yypvt[-6].intval ) ) );
			    deflab( brklab );
			    reached = 1;
			    resetbc(0);
			    } break;
case 100:
# line 472 "../../cgram1.y"
{  deflab( contlab );
			    if( flostat&FCONT ) reached = 1;
			    if( yypvt[-2].nodep ) ecomp( yypvt[-2].nodep );
			    branch( yypvt[-3].intval );
			    deflab( brklab );
			    if( (flostat&FBRK) || !(flostat&FLOOP) ) reached = 1;
			    else reached = 0;
			    resetbc(0);
			    } break;
case 101:
# line 482 "../../cgram1.y"
{  if( reached ) branch( brklab );
			    deflab( yypvt[-1].intval );
			    if( reached ) swend();
			    else { /* WEGA */
				reached = 1;
				swend();
				reached = 0;
				}
			    deflab(brklab);
			    if( (flostat&FBRK) || !(flostat&FDEF) ) reached = 1;
			    resetbc(FCONT);
			    } break;
case 102:
# line 495 "../../cgram1.y"
{  if( brklab == NOLAB ) uerror( "illegal break");
			    else if(reached) branch( brklab );
			    flostat |= FBRK;
			    reached = 0;
			    } break;
case 103:
# line 501 "../../cgram1.y"
{  if( contlab == NOLAB ) uerror( "illegal continue");
			    else branch( contlab );
			    flostat |= FCONT;
			    goto rch;
			    } break;
case 104:
# line 507 "../../cgram1.y"
{  retstat |= NRETVAL;
			    branch( retlab );
			rch:
			    if( !reached ) werror( "statement not reached");
			    reached = 0;
			    } break;
case 105:
# line 514 "../../cgram1.y"
{  register NODE *temp;
			    idname = curftn;
			    temp = buildtree( NAME, NIL, NIL );
#ifdef SHIPPED
			    if( temp->in.type == TVOID ) uerror( "void function %s cannot return value", &ntab[STP(idname)->sname] );
#else
			    if( temp->in.type == TVOID ) uerror( "void function %s cannot return value", idname->sname );	/* (the offset of the name, not the name) */
#endif
			    temp->in.type = DECREF( temp->in.type );
			    temp = buildtree( RETURN, temp, yypvt[-1].nodep );
			    /* now, we have the type of the RHS correct */
			    temp->in.left->in.op = FREE;
			    temp->in.op = FREE;
			    ecomp( buildtree( RET, temp->in.right, NIL ) );
			    retstat |= RETVAL;
			    branch( retlab );
			    reached = 0;
			    } break;
case 106:
# line 533 "../../cgram1.y"
{  register NODE *q;
			    q = block( FREE, NIL, NIL, INT|ARY, 0, INT );
			    q->tn.rval = (int) (idname = (struct symtab *) yypvt[-1].intval);
			    defid( q, ULABEL );
			    STP(idname)->suse = -lineno;
			    branch( (int) STP(idname)->offset );
			    goto rch;
			    } break;
case 111:
# line 547 "../../cgram1.y"
{  register NODE *q;
			    q = block( FREE, NIL, NIL, INT|ARY, 0, LABEL );
			    q->tn.rval = yypvt[-1].intval;
			    defid( q, LABEL );
			    reached = 1;
			    } break;
case 112:
# line 554 "../../cgram1.y"
{  addcase(yypvt[-1].nodep);
			    reached = 1;
			    } break;
case 113:
# line 558 "../../cgram1.y"
{  reached = 1;
			    adddef();
			    flostat |= FDEF;
			    } break;
case 114:
# line 564 "../../cgram1.y"
{  savebc();
			    if( !reached ) werror( "loop not entered at top");
			    brklab = getlab();
			    contlab = getlab();
			    deflab( yyval.intval = getlab() );
			    reached = 1;
			    } break;
case 115:
# line 573 "../../cgram1.y"
{  ecomp( buildtree( CBRANCH, yypvt[-1].nodep, bcon( yyval.intval=getlab()) ) ) ;
			    reached = 1;
			    } break;
case 116:
# line 578 "../../cgram1.y"
{  if( reached ) branch( yyval.intval = getlab() );
			    else yyval.intval = NOLAB;
			    deflab( yypvt[-2].intval );
			    reached = 1;
			    } break;
case 117:
# line 586 "../../cgram1.y"
{  savebc();
			    if( !reached ) werror( "loop not entered at top");
			    if( yypvt[-1].nodep->in.op == ICON && yypvt[-1].nodep->tn.lval != 0 ) flostat = FLOOP;
			    deflab( contlab = getlab() );
			    reached = 1;
			    brklab = getlab();
			    if( flostat == FLOOP ) tfree( yypvt[-1].nodep );
			    else ecomp( buildtree( CBRANCH, yypvt[-1].nodep, bcon( brklab) ) );
			    } break;
case 118:
# line 597 "../../cgram1.y"
{  if( yypvt[-3].nodep ) ecomp( yypvt[-3].nodep );
			    else if( !reached ) werror( "loop not entered at top");
			    savebc();
			    contlab = getlab();
			    brklab = getlab();
			    deflab( yyval.intval = getlab() );
			    reached = 1;
			    if( yypvt[-1].nodep ) ecomp( buildtree( CBRANCH, yypvt[-1].nodep, bcon( brklab) ) );
			    else flostat |= FLOOP;
			    } break;
case 119:
# line 609 "../../cgram1.y"
{  NODE *t;	/* WEGA: the value goes to a TEMP, kept in swtab for genswitch */
			    savebc();
			    brklab = getlab();
			    switch( BTYPE(yypvt[-1].nodep->in.type) ){

			    case LONG:
			    case ULONG:
				werror( "switch expression converted to integer" );
			    case CHAR:
			    case SHORT:
			    case ENUMTY:
			    case UCHAR:
			    case USHORT:
				yypvt[-1].nodep = makety( yypvt[-1].nodep, INT, 0, INT );
			    case INT:
			    case MOETY:
			    case UNSIGNED:
				break;

			    default:
				uerror( "invalid type for switch expression" );
				yypvt[-1].nodep = bcon( 0 );
				}
			    swx = swp - swtab;
			    *(NODE **)swp = (NODE *) tempnode( yypvt[-1].nodep->in.type, 0 );
			    ncopy( t = talloc(), *(NODE **)swp );
			    t->tn.lval = -1;
			    ecomp( block( ASSIGN, t, yypvt[-1].nodep, yypvt[-1].nodep->in.type, 0, yypvt[-1].nodep->fn.csiz ) );
			    ++swp;
			    branch( yyval.intval = getlab() );
			    swstart();
			    reached = 0;
			    } break;
case 120:
# line 644 "../../cgram1.y"
{ yyval.intval=instruct; stwart=instruct=0; } break;
case 121:
# line 646 "../../cgram1.y"
{  yyval.intval = icons( yypvt[-0].nodep );  instruct=yypvt[-1].intval; } break;
case 122:
# line 648 "../../cgram1.y"
{ yyval.intval=instruct; stwart=instruct=0; } break;
case 123:
# line 650 "../../cgram1.y"
{  yyval.yylong = lcons( yypvt[-0].nodep );  instruct=yypvt[-1].intval; } break;
case 125:
# line 654 "../../cgram1.y"
{ yyval.nodep=0; } break;
case 126:
# line 658 "../../cgram1.y"
{  yyval.nodep = (NODE *) argdebug( yypvt[-0].nodep ); } break;
case 127:
# line 660 "../../cgram1.y"
{  yyval.nodep = buildtree( yypvt[-1].intval, yypvt[-2].nodep, argdebug( yypvt[-0].nodep ) ); } break;
case 128:
# line 664 "../../cgram1.y"
{
			preconf:	/* WEGA: no precedence warnings */
			precplaint:
			bop:
			    yyval.nodep = buildtree( yypvt[-1].intval, yypvt[-2].nodep, yypvt[-0].nodep );
			    } break;
case 129:
# line 671 "../../cgram1.y"
{  yypvt[-1].intval = COMOP;
			    goto bop;
			    } break;
case 130:
# line 675 "../../cgram1.y"
{  goto bop; } break;
case 131:
# line 677 "../../cgram1.y"
{  if(yychar==SHIFTOP) goto precplaint; else goto bop; } break;
case 132:
# line 679 "../../cgram1.y"
{  if(yychar==SHIFTOP ) goto precplaint; else goto bop; } break;
case 133:
# line 681 "../../cgram1.y"
{  if(yychar==PLUS||yychar==MINUS) goto precplaint; else goto bop; } break;
case 134:
# line 683 "../../cgram1.y"
{  goto bop; } break;
case 135:
# line 685 "../../cgram1.y"
{  goto preconf; } break;
case 136:
# line 687 "../../cgram1.y"
{  if( yychar==RELOP||yychar==EQUOP ) goto preconf;  else goto bop; } break;
case 137:
# line 689 "../../cgram1.y"
{  if(yychar==RELOP||yychar==EQUOP) goto preconf; else goto bop; } break;
case 138:
# line 691 "../../cgram1.y"
{  if(yychar==RELOP||yychar==EQUOP) goto preconf; else goto bop; } break;
case 139:
# line 693 "../../cgram1.y"
{  goto bop; } break;
case 140:
# line 695 "../../cgram1.y"
{  goto bop; } break;
case 141:
# line 697 "../../cgram1.y"
{  abop:
				yyval.nodep = buildtree( ASG yypvt[-2].intval, yypvt[-3].nodep, yypvt[-0].nodep );
				} break;
case 142:
# line 701 "../../cgram1.y"
{  goto abop; } break;
case 143:
# line 703 "../../cgram1.y"
{  goto abop; } break;
case 144:
# line 705 "../../cgram1.y"
{  goto abop; } break;
case 145:
# line 707 "../../cgram1.y"
{  goto abop; } break;
case 146:
# line 709 "../../cgram1.y"
{  goto abop; } break;
case 147:
# line 711 "../../cgram1.y"
{  goto abop; } break;
case 148:
# line 713 "../../cgram1.y"
{  goto abop; } break;
case 149:
# line 715 "../../cgram1.y"
{  yyval.nodep=buildtree(QUEST, yypvt[-4].nodep, buildtree( COLON, yypvt[-2].nodep, yypvt[-0].nodep ) );
			    } break;
case 150:
# line 718 "../../cgram1.y"
{  werror( "old-fashioned assignment operator" );  goto bop; } break;
case 151:
# line 720 "../../cgram1.y"
{  goto bop; } break;
case 153:
# line 724 "../../cgram1.y"
{  yyval.nodep = buildtree( yypvt[-0].intval, yypvt[-1].nodep, bcon(1) ); } break;
case 154:
# line 726 "../../cgram1.y"
{ ubop:
			    yyval.nodep = buildtree( UNARY yypvt[-1].intval, yypvt[-0].nodep, NIL );
			    } break;
case 155:
# line 730 "../../cgram1.y"
{  if( ISFTN(yypvt[-0].nodep->in.type) || ISARY(yypvt[-0].nodep->in.type) ){
				werror( "& before array or function: ignored" );
				yyval.nodep = yypvt[-0].nodep;
				}
			    else goto ubop;
			    } break;
case 156:
# line 737 "../../cgram1.y"
{  goto ubop; } break;
case 157:
# line 739 "../../cgram1.y"
{
			    yyval.nodep = buildtree( yypvt[-1].intval, yypvt[-0].nodep, NIL );
			    } break;
case 158:
# line 743 "../../cgram1.y"
{  yyval.nodep = buildtree( yypvt[-1].intval==INCR ? ASG PLUS : ASG MINUS,
						yypvt[-0].nodep,
						bcon(1)  );
			    } break;
case 159:
# line 748 "../../cgram1.y"
{  yyval.nodep = doszof( yypvt[-0].nodep ); } break;
case 160:
# line 750 "../../cgram1.y"
{  yyval.nodep = buildtree( CAST, yypvt[-2].nodep, yypvt[-0].nodep );
			    yyval.nodep->in.left->in.op = FREE;
			    yyval.nodep->in.op = FREE;
			    yyval.nodep = yyval.nodep->in.right;
			    } break;
case 161:
# line 756 "../../cgram1.y"
{  yyval.nodep = doszof( yypvt[-1].nodep ); } break;
case 162:
# line 758 "../../cgram1.y"
{  yyval.nodep = buildtree( UNARY MUL, buildtree( SUBSR, yypvt[-3].nodep, yypvt[-1].nodep ), NIL ); } break;
case 163:
# line 760 "../../cgram1.y"
{  if( Fflag ){ /* WEGA: -F writes the names of the called functions */
				if( yypvt[-1].nodep->in.op == NAME ) fprintf( Ffile, "%s\n", &ntab[STP(yypvt[-1].nodep->tn.rval)->sname] );
				else fprintf( Ffile, "*???*\n" );
				}
			    yyval.nodep=buildtree(UNARY CALL,yypvt[-1].nodep,NIL); } break;
case 164:
# line 766 "../../cgram1.y"
{  if( Fflag ){
				if( yypvt[-2].nodep->in.op == NAME ) fprintf( Ffile, "%s\n", &ntab[STP(yypvt[-2].nodep->tn.rval)->sname] );
				else fprintf( Ffile, "*???*\n" );
				}
			    yyval.nodep=buildtree(CALL,yypvt[-2].nodep,yypvt[-1].nodep); } break;
case 165:
# line 772 "../../cgram1.y"
{  if( yypvt[-1].intval == DOT ){
				if( notlval( yypvt[-2].nodep ) ) uerror( "structure reference must be addressable" );
				yypvt[-2].nodep = buildtree( UNARY AND, yypvt[-2].nodep, NIL );
				}
			    idname = (struct symtab *) yypvt[-0].intval;
			    yyval.nodep = buildtree( STREF, yypvt[-2].nodep, buildtree( NAME, NIL, NIL ) );
			    } break;
case 166:
# line 780 "../../cgram1.y"
{  idname = (struct symtab *) yypvt[-0].intval;
			    /* recognize identifiers in initializations */
			    if( blevel==0 && STP(idname)->stype == UNDEF ) {
				register NODE *q;
				werror( "undeclared initializer name %s", &ntab[STP(idname)->sname] );
				q = block( FREE, NIL, NIL, INT, 0, INT );
				q->tn.rval = (int) idname;
				defid( q, EXTERN );
				}
			    yyval.nodep=buildtree(NAME,NIL,NIL);
			    STP(yypvt[-0].intval)->suse = -lineno;
			} break;
case 167:
# line 793 "../../cgram1.y"
{  yyval.nodep=bcon(0);
			    yyval.nodep->tn.lval = lastcon;
			    yyval.nodep->tn.rval = NONAME;
			    if( yypvt[-0].intval ) yyval.nodep->fn.csiz = yyval.nodep->in.type = ctype(LONG);
			    } break;
case 168:
# line 799 "../../cgram1.y"
{  yyval.nodep=buildtree(FCON,NIL,NIL);
			    yyval.nodep->fpn.dval = dcon;
			    } break;
case 169:
# line 803 "../../cgram1.y"
{  yyval.nodep = getstr(); /* get string contents */ } break;
case 170:
# line 805 "../../cgram1.y"
{ yyval.nodep=yypvt[-1].nodep; } break;
case 171:
# line 809 "../../cgram1.y"
{
			yyval.nodep = tymerge( yypvt[-1].nodep, yypvt[-0].nodep );
			yyval.nodep->in.op = NAME;
			yypvt[-1].nodep->in.op = FREE;
			} break;
case 172:
# line 817 "../../cgram1.y"
{ yyval.nodep = bdty( NAME, NIL, -1 ); } break;
case 173:
# line 819 "../../cgram1.y"
{ yyval.nodep = bdty( UNARY CALL, bdty(NAME,NIL,-1),0); } break;
case 174:
# line 821 "../../cgram1.y"
{  yyval.nodep = bdty( UNARY CALL, yypvt[-3].nodep, 0 ); } break;
case 175:
# line 823 "../../cgram1.y"
{  goto umul; } break;
case 176:
# line 825 "../../cgram1.y"
{  goto uary; } break;
case 177:
# line 827 "../../cgram1.y"
{  goto bary;  } break;
case 178:
# line 829 "../../cgram1.y"
{ yyval.nodep = yypvt[-1].nodep; } break;
case 179:
# line 833 "../../cgram1.y"
{  if( STP(yypvt[-1].intval)->stype == UNDEF ){
				register NODE *q;
				q = block( FREE, NIL, NIL, FTN|INT, 0, INT );
				q->tn.rval = yypvt[-1].intval;
				defid( q, EXTERN );
				}
			    idname = (struct symtab *) yypvt[-1].intval;
			    yyval.nodep=buildtree(NAME,NIL,NIL);
			    STP(idname)->suse = -lineno;
			} break;
		}
		goto yystack;  /* stack new state and value */

	}
