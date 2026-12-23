
# line 2 "parser.y"
/*
 * parser - the syntax analyser of cas (yacc grammar)
 *
 * One statement per line. The actions write the statement to the intermediate file
 * (ifile.c) and keep the location counter (locntr.c); the expression nodes are
 * evaluated by the functions of expr.c. Syntax errors are reported with SYNERR()
 * and the rest of the line is skipped.
 *
 * The grammar is the one of the original. parser.c is made from this file by the yacc of WEGA
 * (mkparser.sh), not by a yacc of this host: the tables of other generators treat the states
 * in which a syntax error is found differently (default reductions), which changes the
 * message of the error.
 */
#include "cas.h"

NODE *plist = 0;		/* the labels of the statement not yet defined */
int segmode = 0;		/* .seg / .nonseg */
static unsigned fpflag = 0;	/* flags of a floating point instruction */
static unsigned fpmode = 0;	/* its rounding and infinity mode */
static int nround = 0;		/* the modes seen so far */
static int ninf = 0;
static int nameflag = 0;	/* a name was read: it is put to the symbol file */
static char errmsg[0x100];

static NODE *listp;		/* walks over a list of nodes */
static int symmode;		/* how a name is looked up: 6 local, 0 global */

static void yyerror(const char *s);


/*
 * an error in the syntax: the message, then the rest of the line is skipped. The value of the
 * rule is a node of the invalid type (synnode): the original leaves what happens to be on the stack here, and a
 * rule that takes the operand list or an expression goes on with it before the statement
 * is dropped.
 */
#define SYNERR(m) do { \
		snprintf(errmsg, sizeof errmsg, "%s\n", m); \
		error(3, errmsg); \
		while (yychar != 30 && yychar != -1 && yychar != 0) \
			yychar = yylex(); \
		yyerrflag = 0; \
		yyval.np = synnode(); \
		nfreed = nalloc; \
	} while (0)

# line 49 "parser.y"
typedef union  {
	int32_t	l;
	int	i;
	char	*p;
	struct pst *pp;
	NODE	*np;
} YYSTYPE;
# define COMPL 1
# define DOT 4
# define PLUS 5
# define MINUS 6
# define DIV 10
# define MUL 11
# define SHL 12
# define SHR 13
# define AND 14
# define OR 15
# define XOR 16
# define LSEG 17
# define RSEG 18
# define BAR 19
# define COLON 20
# define DCOLON 21
# define HASH 22
# define AT 23
# define SSEG 24
# define OSEG 25
# define LBRACE 26
# define RBRACE 27
# define LPAR 28
# define RPAR 29
# define NL 30
# define COMMA 31
# define EQ 32
# define GASSIGN 33
# define LASSIGN 34
# define SYMBOL 37
# define COMM 38
# define EXTERN 39
# define EVEN 40
# define ODD 41
# define BYTE 42
# define WORD 43
# define LONG 44
# define BLKB 45
# define BLKW 46
# define BLKL 47
# define STABL 48
# define STABN 49
# define STABP 50
# define STABR 51
# define REG 52
# define REGPAIR 53
# define BREG 54
# define COND 55
# define NVI 56
# define OPCODE 57
# define FLAGS 59
# define CTLREG 60
# define REGQUAD 61
# define FPREG 62
# define TOK62 63
# define TOK63 64
# define TOK64 65
# define TOK65 66
# define TOK66 67
# define TOK67 68
# define TOK68 69
# define TOK69 70
# define TOK70 71
# define TOK71 72
# define TOK72 73
# define FPFLAG 74
# define FPMODE 75
# define CODE 76
# define DATA 77
# define BSS 78
# define SEG 79
# define NONSEG 80
# define JPR 81
# define CALLR 82
# define PSEC 83
# define ADDR 84
# define LINE 85
# define NUMBER 86
# define NEWNAME 87
# define NEWLOCAL 88
# define STRING 89
#define yyclearin yychar = -1
#define yyerrok yyerrflag = 0
extern int yychar;
extern short yyerrflag;
#ifndef YYMAXDEPTH
#define YYMAXDEPTH 150
#endif
YYSTYPE yylval, yyval;
# define YYERRCODE 256

# line 1300 "parser.y"


/* the messages of the parser itself; the others are made by SYNERR() */
static void
yyerror(const char *s)
{
	if (strcmp(s, "yacc stack overflow") == 0) {
		error(4, "yacc stack overflow\n");
	} else if (synerr == 0) {
		fprintf(stderr, "Syntax error(s) found\n");
		fprintf(stderr, "Syntax checking will continue\n");
		fprintf(stderr, "No object file will be created\n");
		synerr++;
	}
}
short yyexca[] ={
-1, 1,
	0, -1,
	4, 7,
	26, 7,
	27, 7,
	37, 7,
	38, 7,
	39, 7,
	40, 7,
	41, 7,
	42, 7,
	43, 7,
	44, 7,
	45, 7,
	46, 7,
	47, 7,
	48, 7,
	49, 7,
	50, 7,
	51, 7,
	57, 7,
	63, 7,
	64, 7,
	65, 7,
	66, 7,
	67, 7,
	68, 7,
	69, 7,
	76, 7,
	77, 7,
	78, 7,
	79, 7,
	80, 7,
	81, 7,
	82, 7,
	83, 7,
	84, 7,
	85, 7,
	87, 7,
	88, 7,
	-2, 0,
	};
# define YYNPROD 289
# define YYLAST 1611
short yyact[]={

  96, 328, 122, 380, 161, 374,  16,  68,  67, 300,
 229, 230, 109,  69, 360,  35, 108,  16, 358, 349,
  64,  65, 229, 230, 347, 364, 229, 230, 218, 219,
 345, 229, 230, 229, 230, 129, 378, 132, 137, 141,
 145, 147, 149, 151, 153, 155, 157, 343, 372, 166,
 163, 339, 370, 229, 230, 229, 230, 355, 335, 353,
 229, 230, 331, 341, 115,  34,  33, 119, 114, 113,
 210, 229, 230, 229, 230,  61,   4, 248, 244, 351,
 118, 264,  93, 273, 302, 280, 268,  94,  95, 159,
 139, 120, 130, 144, 223, 225, 227,  84, 135, 261,
  35, 172, 173, 174, 175, 176, 177, 178, 179, 180,
 181,  35, 357, 275,  35, 182, 183, 184, 185, 186,
 187, 246, 188, 189, 190, 191, 192, 193, 194, 195,
 196, 197, 198, 199, 200, 201, 202, 203, 204, 205,
 206, 207, 208, 209,  17,  35, 270, 229, 230, 117,
  34,  33, 110, 127,  83, 116, 112, 263, 255, 253,
 251,  34,  33, 249,  34,  33,   8,   9, 229, 230,
 381, 215, 375, 259,  85, 222, 272,  35,  48,  47,
  27,  28,  57,  58,  59,  40,  41,  42,  46,  43,
  45,  44, 365, 279, 257,  34,  33,  49, 277, 221,
 212, 214, 213,  50,  51,  52,  53,  54,  55,  56,
  38, 133, 138, 142, 146,   7,  24,  25,  26,  29,
  30,  22,  23,  32,  60,  31,  37,  34,  33, 111,
  63, 119, 220, 342, 369,  36,  35,  70, 164, 167,
 169, 361,  20,  66, 118, 359, 350, 301, 245,  19,
 132, 348, 137,  18, 141, 120, 145, 346, 320, 160,
 322, 379, 324, 216,  35,  13, 163, 330, 326, 238,
 240, 242,  12, 373, 344,  11, 115, 371, 340, 119,
 114, 113, 356, 119, 354, 336,  34,  33,  10, 332,
 269,   2, 118,   6,  93,   3, 118,  88,  89,  94,
  95,  62,   5, 120, 352, 115, 265, 120, 119, 114,
 113, 303,  35, 117,  34,  33,  35, 274,   1, 170,
 278, 118, 281, 128, 262, 237, 236,  86,  87, 101,
  97, 100, 120, 329,  99,  98, 102, 104, 229, 230,
 171,  35, 304,  92, 312, 107, 103, 105, 106, 316,
 308,  91, 362,  90, 229, 230, 366,  21, 143, 368,
 330, 117,  34,  33, 327, 117,  34,  33, 231, 232,
 233, 234, 235, 376,  39,  75, 276, 256, 229, 230,
 271, 115, 282, 284, 119, 114, 113,  71,  72,  74,
 117,  34,  33, 296, 298,  82,  15, 118, 260,  93,
  78, 254,  88,  89,  94,  95,  77,  76, 120,  81,
 123, 125,  80,  79, 229, 230,  73,  35, 121, 258,
 229, 230, 140, 136, 133, 306, 138, 310, 142, 314,
 146, 318,  86,  87, 101,  97, 100, 252, 131,  99,
  98, 102, 104, 250,  14, 333,   0,   0, 337,   0,
 107, 103, 105, 106, 115, 162,   0, 119, 114, 113,
 119, 286, 288, 290, 292, 294, 117,  34,  33,   0,
 118,   0,  93, 118,   0,  88,  89,  94,  95,   0,
   0, 120,   0, 243, 120,   0,   0,   0,   0,   0,
  35,   0,   0,  35,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0,  86,  87, 101,  97, 100,
   0,   0,  99,  98, 102, 104,   0,   0,   0,   0,
   0,   0,   0, 107, 103, 105, 106,   0,   0, 115,
   0, 267, 119, 114, 113, 241,   0,   0,   0, 117,
  34,  33, 117,  34,  33, 118, 115,  93,   0, 119,
 114, 113,  94,  95,   0,   0, 120,   0,   0,   0,
 377,   0, 118, 115,  93,  35, 119, 114, 113,  94,
  95,   0,   0, 120,   0,   0,   0,   0,   0, 118,
   0,  93,  35,   0,   0,   0,  94,  95,   0,   0,
 120,   0,   0,   0,   0,   0,   0,   0,   0,  35,
 266,   0, 115,   0,   0, 119, 114, 113,   0,   0,
   0,   0,   0,   0, 117,  34,  33, 134, 118, 115,
  93,   0, 119, 114, 113,  94,  95,   0,   0, 120,
   0, 117,  34,  33,   0, 118, 126,  93,  35,   0,
   0,   0,  94,  95,   0,   0, 120,   0, 117,  34,
  33,   0,   0,   0, 115,  35,   0, 119, 114, 113,
   0,   0,   0,   0, 115,   0,   0, 119, 114, 113,
 118,   0,  93,   0,   0,   0,   0,  94,  95,   0,
 118, 120,   0,   0,   0,   0,   0, 117,  34,  33,
  35, 120, 115,   0,   0, 119, 114, 113,   0,   0,
  35,   0,   0,   0, 117,  34,  33,   0, 118, 124,
  93,   0, 239,   0,   0,  94,  95,   0,   0, 120,
 115,   0,   0, 119, 114, 113,   0,   0,  35,   0,
 115,   0,   0, 119, 114, 113, 118,   0,  93, 117,
  34,  33,   0,  94,  95,   0, 118, 120,  93, 117,
  34,  33,   0,  94,  95,   0,  35, 120, 115,   0,
   0, 119, 114, 113,   0,   0,  35,   0,   0,   0,
   0,   0,   0,   0, 118,   0,  93, 117,  34,  33,
   0,  94,  95,   0, 305, 120, 115,   0,   0, 119,
 114, 113, 115,   0,  35, 119, 114, 113,   0,   0,
   0, 338, 118,   0,  93, 117,  34,  33, 118,  94,
  95,   0,   0, 120,   0, 117,  34,  33, 334, 120,
   0,   0,  35,   0,   0,   0,   0,   0,  35,   0,
   0, 115,   0,   0, 119, 114, 113,   0,   0,   0,
   0,   0,   0, 117,  34,  33,   0, 118, 115,  93,
   0, 119, 114, 113,  94,  95,   0, 319, 120,   0,
   0,   0,   0,   0, 118, 115,   0,  35, 119, 114,
 113, 117,  34,  33, 317, 120,   0, 117,  34,  33,
   0, 118,   0,   0,  35,   0, 115,   0,   0, 119,
 114, 113, 120,   0, 115,   0,   0, 119, 114, 113,
   0,  35, 118,   0,   0,   0,   0,   0,   0, 315,
 118,   0,   0, 120,   0,   0, 117,  34,  33, 367,
   0, 120,  35,   0,   0,   0,   0,   0,   0,   0,
  35,   0,   0, 117,  34,  33,   0,   0, 115,   0,
   0, 119, 114, 113,   0,   0,   0, 313,   0,   0,
 117,  34,  33,   0, 118,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0, 120,   0,   0,   0,   0,
   0, 117,  34,  33,  35, 311,   0,   0,   0, 117,
  34,  33,   0, 115,   0, 309, 119, 114, 113,   0,
 115,   0,   0, 119, 114, 113,   0,   0,   0, 118,
   0,   0,   0,   0, 115,   0, 118, 119, 114, 113,
 120,   0,   0, 307,   0,   0,   0, 120,   0,  35,
 118,   0,   0, 117,  34,  33,  35,   0,   0, 115,
   0, 120, 119, 114, 113,   0,   0,   0,   0,   0,
  35, 217,   0,   0,   0, 118, 115, 363,   0, 119,
 114, 113,   0,   0,   0,   0, 120,   0,   0,   0,
   0,   0, 118,   0,   0,  35,   0,   0, 117,  34,
  33,   0,   0, 120,   0, 117,  34,  33,   0,   0,
   0,   0,  35,   0,   0,   0, 168,   0,   0, 117,
  34,  33, 115,   0,   0, 119, 114, 113,   0,   0,
   0,   0, 115, 325,   0, 119, 114, 113, 118,   0,
   0,   0,   0,   0, 117,  34,  33,   0, 118, 120,
 323, 115,   0,   0, 119, 114, 113,   0,  35, 120,
   0, 117,  34,  33,   0,   0,   0, 118,  35, 115,
   0, 321, 119, 114, 113,   0,   0, 115, 120, 299,
 119, 114, 113,   0,   0, 118,   0,  35,   0,   0,
   0,   0,   0, 118, 115,   0, 120, 119, 114, 113,
   0,   0,   0,   0, 120,  35,   0, 117,  34,  33,
 118,   0,   0,  35,   0,   0,   0, 117,  34,  33,
   0, 120,   0, 297, 115,   0,   0, 119, 114, 113,
  35,   0,   0,   0,   0,   0, 117,  34,  33,   0,
 118,   0, 115,   0,   0, 119, 114, 113,   0,   0,
   0, 120,   0,   0, 117,  34,  33,   0, 118,   0,
  35,   0, 117,  34,  33,   0,   0, 115, 295, 120,
 119, 114, 113,   0,   0, 293,   0,   0,  35, 117,
  34,  33,   0, 118,   0,   0,   0,   0, 115, 291,
   0, 119, 114, 113, 120,   0, 115,   0,   0, 119,
 114, 113,   0,  35, 118,   0,   0,   0,   0, 117,
  34,  33, 118,   0, 289, 120,   0,   0,   0,   0,
   0,   0,   0, 120,  35,   0,   0, 117,  34,  33,
 115, 287,  35, 119, 114, 113,   0,   0,   0,   0,
 115,   0,   0, 119, 114, 113, 118,   0,   0,   0,
   0,   0, 117,  34,  33,   0, 118, 120,   0,   0,
   0,   0,   0,   0,   0,   0,  35, 120,   0,   0,
   0,   0,   0, 117,  34,  33,  35, 285,   0,   0,
   0, 117,  34,  33,   0, 115,   0, 283, 119, 114,
 113,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   0, 118,   0,   0,   0,   0, 247,   0,   0,   0,
   0,   0, 120,   0,   0, 117,  34,  33,   0,   0,
   0,  35,   0,   0, 228, 117,  34,  33,   0,   0,
 115,   0, 226, 119, 114, 113,   0,   0,   0,   0,
 115,   0,   0, 119, 114, 113, 118,   0,  93, 224,
   0,  88,  89,  94,  95,   0, 118, 120,  93,   0,
   0,   0,   0,  94,  95,   0,  35, 120,   0,   0,
 117,  34,  33,   0,   0,   0,  35,   0,   0, 211,
   0,  86,  87, 101,  97, 100,   0,   0,  99,  98,
 102, 104,   0,   0,   0,   0,   0, 165,   0, 107,
 103, 105, 106, 108, 109,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0, 117,  34,  33,   0,   0,
   0,   0, 158,   0,   0, 117,  34,  33, 134, 115,
   0,   0, 119, 114, 113,   0,   0,   0,   0,   0,
   0,   0,   0, 156,   0, 118,   0,  93,   0,   0,
   0, 154,  94,  95,   0,   0, 120,   0,   0,   0,
   0,   0,   0,   0,   0,  35,   0,   0,   0,   0,
   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0, 152,   0,   0,   0,   0,
   0,   0,   0,   0,   0, 150,   0,   0,   0,   0,
   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0, 117,  34,  33,   0,   0,   0,
   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
 148 };
short yypact[]={

  46,  46,-1000, 140,-1000,-1000,-1000,  45,-1000,-1000,
-1000,-1000,-1000,-1000, 140,-1000,-  13,-  19,-1000,-1000,
-1000,1399, 453, 380,-1000,-1000,-1000,-1000,-1000,-1000,
-1000,  67,  74,-1000,-1000,-1000,1409,1498,1498,1498,
1354,1309,1299,1265,1257,1236,   3, 199,1211,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
-1000,-1000,-1000,-1000, 830,  63,-1000,-1000,-1000,1193,
-1000,-1000,-1000, 169,-1000,-1000,-1000,-1000,-1000,-1000,
-1000,-1000,-1000,-1000,-1000, 174, 173, 143, 785,-  24,
-1000, 168, 144,1163,1146,1138, 333,-1000,-1000,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
 356, 315,-1000, 456, 279, 227,-1000,-1000,-   8,-1000,
1120,-1000,-1000,-1000,-1000,-1000,-1000,-  12,-1000,-1000,
-1000, 132, 415,-1000,-1000,-1000, 129, 409,-1000,-1000,
 128, 373,-1000, 127,-1000, 349,-1000, 333,-1000, 333,
-1000, 333,-1000, 163,-1000, 142,-1000,  68,-1000,-1000,
-1000,-1000,-1000, 126,-1000,-1000,  50,-1000,-1000,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
 333,-1000, 275,  34, 124,  61,-1000,-1000,-1000,-1000,
-1000,-  58,-  63,  66,-1000, 333,-1000, 333,-1000,1101,
1091,1045,1028,1003, 989, 982, 937, 893,-1000,-1000,
-1000,-1000,-1000,-1000,-   9,-1000,  55,-1000,-1000, 528,
 757, 729, 719, 691, 653, 618, 601, 885,-1000, 864,
-1000, 847,-1000, 108,  77,-1000,-1000,-1000,  33,-1000,
 562,-1000,  29, 545,-1000,  22,-1000,-1000,-1000,-1000,
-1000,-1000, 356,-1000, 356,-1000, 315,-1000, 315,-1000,
 315,-1000, 315,-1000, 315,-1000,-1000,-1000,-1000,-1000,
-  23,-1000,-1000,-1000,-1000,-1000,  18,-1000,-1000,-1000,
   1,-1000,-1000,-1000,-   5,-1000,-1000,-1000,-  10,-1000,
  48,-1000,  28,-1000,  26,-1000,-1000,-1000,-1000,-1000,
  81,-1000,-1000,-  11,-1000,-1000,-1000,-  15,-1000,-1000,
-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,-1000,
-1000, 791,-1000,-  64,-1000, 663,-1000,-  22,-1000,-1000,
-1000,-1000,  21,-1000,-1000,-1000,  17,-1000,-1000,-1000,
-  84,-1000, 304,-1000,-1000,-1000,   5,-1000,-  86,-1000,
-1000,-1000 };
short yypgo[]={

   0, 444,   2, 438,  92, 423,  98, 422,  90, 418,
 416, 387, 413, 412, 409, 407, 406, 400, 395,   0,
 174, 152,   4,   1, 389, 388, 375, 229, 155, 156,
 374,  93, 358, 357, 353, 154, 351,  97, 343, 340,
 318, 291, 295, 215, 288, 275, 272, 265, 253, 249,
 242, 238, 235, 226, 210 };
short yyr1[]={

   0,  40,  40,  41,  41,  41,  41,  42,  43,  43,
  43,  43,  43,  43,  43,  43,  43,  47,  47,  47,
  47,  47,  47,  47,  47,  47,  47,  47,  47,  46,
  46,  46,  46,  46,  46,  46,  33,  33,  33,  33,
  33,  33,  33,  33,  11,  11,  11,  10,  10,  10,
  10,  10,  10,  10,  18,  34,  34,  34,  34,  34,
  34,  34,  34,  34,  34,  34,  34,  34,  25,  25,
  26,  37,  37,  37,  38,  24,  35,  35,  35,  36,
  15,  15,  15,  16,  16,  16,  16,  16,  16,  16,
  16,  17,  17,  17,  17,  12,  12,  13,  14,  14,
  14,  45,  45,  45,  49,  49,  22,  22,  22,  50,
  50,  51,  51,  51,  23,  23,  23,  48,  48,  48,
  48,  48,  48,  48,  48,  48,  48,  48,  48,  48,
  48,  48,  48,  48,  48,  48,  48,  48,  48,  48,
  48,  48,  48,  48,  48,  48,  48,  48,  48,  48,
  48,  48,  48,  48,  48,  48,  48,  52,   4,   4,
   4,   3,   3,   3,   3,   3,  53,   6,   6,   6,
   5,   5,   5,   5,  30,  32,  32,  32,  31,  31,
  31,  31,  54,   8,   8,   8,   7,   7,   7,   7,
  44,  44,  44,  44,  44,  44,  44,  44,  44,  39,
  39,  39,  39,  39,  39,  39,  39,  39,  39,  39,
  39,  39,  39,  39,  39,  39,  39,  39,  39,  39,
  39,  39,  39,  39,  39,  39,  39,  39,  39,  39,
  39,  39,  39,  39,  39,  39,  39,  20,  20,  20,
  20,  20,  20,  20,  20,  19,  19,  19,  19,  19,
  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,
  21,  27,  27,  27,  27,  27,  29,  29,  29,  29,
  29,  29,  29,  28,  28,  28,  28,  28,  28,  28,
  28,  28,  28,   9,   1,   1,   2,   2,   2 };
short yyr2[]={

   0,   2,   1,   3,   3,   1,   1,   0,   1,   1,
   1,   1,   1,   1,   2,   1,   1,   1,   1,   1,
   1,   1,   1,   1,   3,   2,   2,   1,   2,   2,
   1,   2,   2,   2,   2,   2,   1,   1,   1,   1,
   1,   1,   1,   1,   3,   3,   1,   1,   1,   1,
   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
   1,   3,   3,   1,   1,   1,   3,   3,   1,   1,
   4,   3,   4,   5,   3,   4,   5,   5,   3,   4,
   5,   4,   4,   4,   4,   2,   2,   1,   2,   2,
   2,   1,   1,   1,   2,   2,   3,   3,   1,   2,
   2,   3,   2,   3,   3,   3,   1,   2,   2,   2,
   2,   1,   1,   1,   1,   2,   2,   2,   2,   2,
   2,   8,   2,   3,   4,   5,   6,   7,   8,   6,
   2,   3,   4,   5,   6,  10,   2,   3,   4,   5,
   6,   7,   8,   9,  10,   2,   2,   1,   3,   3,
   1,   4,   3,   4,   1,   1,   1,   3,   3,   1,
   4,   3,   4,   1,   1,   3,   3,   1,   4,   3,
   4,   1,   1,   3,   3,   1,   4,   3,   4,   1,
   3,   3,   3,   3,   3,   2,   3,   2,   3,   1,
   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,
   1,   1,   1,   1,   1,   1,   1,   3,   2,   3,
   2,   2,   2,   2,   1,   3,   3,   3,   3,   1,
   3,   3,   3,   3,   3,   3,   3,   3,   3,   3,
   1,   3,   3,   3,   3,   1,   2,   2,   2,   2,
   2,   2,   1,   1,   4,   2,   3,   4,   1,   3,
   2,   3,   1,   1,   2,   2,   1,   1,   1 };
short yychk[]={

-1000,-  40,-  41,-  42,  30, 256,-  41,-  43,  26,  27,
-  44,-  45,-  46,-  47,-   1, 256,-   2,   4,-  48,-  49,
-  50,-  33,  81,  82,  76,  77,  78,  40,  41,  79,
  80,  85,  83,  88,  87,  37,-  52,-  53,-  54,-  30,
  45,  46,  47,  49,  51,  50,  48,  39,  38,  57,
  63,  64,  65,  66,  67,  68,  69,  42,  43,  44,
  84,  30, 256,-  43,  33,  34, 256,  21,  20,  32,
 256,-  11,-  25,-  10,-  24,-  26,-  15,-  16,-  17,-  12,
-  13,-  14,-  18,-  35,-  37,-  20,  52,  53,  22,  23,
-  34,-  36,-  38,  19,  24,  25,-  19,  55,  60,  59,
  56,  54,  61,  71,  62,  72,  73,  70,  74,  75,
-  21,-  27,-  29,   6,   5,   1,-  28,  86,  17,   4,
  28,-   9,-   2,-  11, 256,-  11, 256,  86, 256,-   2,
-   4,-   3,-  19,-  20,  89,-   6,-   5,-  19,-  20,-   8,
-   7,-  19,-  20,-  32,-  31,-  19,-  20,-  19, 256,-  19,
 256,-  19, 256,-  19, 256,-  19, 256,-  19, 256,  86,
 256,-  22, 256,-   2,-  51, 256,-  19,-  20, 256,-  20,
 256,-  39,  38,  39,  40,  41,  42,  43,  44,  45,
  46,  47,  52,  53,  54,  55,  56,  57,  59,  60,
  61,  62,  63,  64,  65,  66,  67,  68,  69,  70,
  71,  72,  73,  74,  75,  76,  77,  78,  79,  80,
-  19, 256,  31,  28,  28,  28,-  20, 256,  52,  53,
 256,  31,  31,-  19, 256,-  19, 256,-  19, 256,   5,
   6,  12,  13,  14,  15,  16,  11,  10,-  28, 256,
-  28, 256,-  28, 256,  86, 256,-  19, 256,  89,  31,
  28,  31,  28,  31,  28,  31,  28,  31, 256,  31,
 256,  31, 256,  31,  31, 256,-  11, 256,  52, 256,
  22, 256,  52,  22, 256,  52,-  35, 256,-  37, 256,
  19, 256,-  21, 256,-  21, 256,-  27, 256,-  27, 256,
-  27, 256,-  27, 256,-  27, 256,-  29, 256,-  29, 256,
  18, 256,  29, 256,-   4, 256,-  20, 256,-   6, 256,
-  20, 256,-   8, 256,-  20, 256,-  31, 256,-  20, 256,
-  19, 256,-  19, 256,-  19, 256,-  22, 256,-  23, 256,
-   2,  29, 256,-  20, 256,  29, 256,-  20, 256,  29,
 256,  86, 256,  29, 256,  29, 256,  29, 256,  29,
 256,  31, 256,  31, 256,  31, 256,  31,  29, 256,
  29, 256,-  19, 256,  89, 256,-  19, 256,-  23, 256,
  31, 256,  31, 256,  89, 256,-  19, 256,  31, 256,
  89, 256 };
short yydef[]={

   7,-   2,   2,   0,   5,   6,   1,   0,   8,   9,
  10,  11,  12,  13,  15,  16,   0,   0, 101, 102,
 103,  30,   0,   0,  17,  18,  19,  20,  21,  22,
  23,   0,  27, 286, 287, 288, 121, 122, 123, 124,
   0,   0,   0,   0,   0,   0,   0,   0,   0,  36,
  37,  38,  39,  40,  41,  42,  43, 157, 166, 182,
 174,   3,   4,  14,   0,   0, 195, 284, 285,   0,
 197,  29,  31,  46,  68,  69,  47,  48,  49,  50,
  51,  52,  53,  75,  70,  97,  59,  60,   0,   0,
  54,  78,  73,   0,   0,   0, 244,  55,  56,  57,
  58,  61,  62,  63,  64,  65,  66,  67,  79,  74,
 249, 260, 265,   0,   0,   0, 272, 273,   0, 278,
   0, 282, 283,  32,  33,  34,  35,  25,  26,  28,
 117, 160, 244, 164, 165, 118, 169, 244, 173, 119,
 185, 244, 189, 120, 177, 244, 181, 125, 126, 127,
 128, 129, 130,   0, 132,   0, 140,   0, 146, 155,
 156, 104, 105, 108, 109, 110,   0, 190, 191, 192,
 193, 194, 199, 200, 201, 202, 203, 204, 205, 206,
 207, 208, 209, 210, 211, 212, 213, 214, 215, 216,
 217, 218, 219, 220, 221, 222, 223, 224, 225, 226,
 227, 228, 229, 230, 231, 232, 233, 234, 235, 236,
 196, 198,   0,   0,   0,   0,  95,  96,  98,  99,
 100,   0,   0,   0, 238, 240, 241, 242, 243,   0,
   0,   0,   0,   0,   0,   0,   0,   0, 266, 267,
 268, 269, 270, 271,   0, 275,   0, 280,  24,   0,
   0,   0,   0,   0,   0,   0,   0,   0, 133,   0,
 141,   0, 147,   0,   0, 112,  44,  45,   0,  81,
   0,  84,   0,   0,  88,   0,  76,  77,  71,  72,
 237, 239, 245, 246, 247, 248, 250, 251, 252, 253,
 254, 255, 256, 257, 258, 259, 261, 262, 263, 264,
   0, 276, 279, 281, 158, 159,   0, 162, 167, 168,
   0, 171, 183, 184,   0, 187, 175, 176,   0, 179,
   0, 134,   0, 142,   0, 148, 106, 107, 111, 113,
 116,  80,  82,   0,  85,  91,  92,   0,  89,  93,
  94, 274, 277, 161, 163, 170, 172, 186, 188, 178,
 180,   0, 135,   0, 143,   0, 149,   0,  83,  86,
  87,  90,   0, 136, 139, 144,   0, 150, 114, 115,
   0, 137,   0, 151, 131, 138,   0, 152,   0, 153,
 145, 154 };
#
/* @[$]yaccpar	1.1  07/24/82 02:17:32 - 87wega3.2 */
# define YYFLAG -1000
# define YYERROR goto yyerrlab
# define YYACCEPT return(0)
# define YYABORT return(1)

/*	parser for yacc output	*/

int yydebug = 0; /* 1 for debugging */
YYSTYPE yyv[YYMAXDEPTH + 1]; /* where the values are stored */
int yychar = -1; /* current input token number */
int yynerrs = 0;  /* number of errors */
short yyerrflag = 0;  /* error recovery flag */

int yyparse(void) {

	short yys[YYMAXDEPTH + 1];
	short yyj, yym;
	register YYSTYPE *yypvt;
	register short yystate, *yyps, yyn;
	register YYSTYPE *yypv;
	register short *yyxi;

	yystate = 0;
	yychar = -1;
	yynerrs = 0;
	yyerrflag = 0;
	yyps= yys - 1;
	yypv= yyv - 1;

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
			
case 3:
# line 150 "parser.y"
{
		chknodes(); curline++;
		} break;
case 4:
# line 154 "parser.y"
{
		SYNERR("Expecting carriage return or linefeed"); chknodes(); yychar = -1; curline++;
		} break;
case 5:
# line 158 "parser.y"
{
		curline++;
		} break;
case 6:
# line 162 "parser.y"
{
		SYNERR("Expecting beginning of line");
		} break;
case 7:
# line 167 "parser.y"
{
		iputline();
		} break;
case 8:
# line 172 "parser.y"
{
		deflabels(); blkopen();
		} break;
case 9:
# line 176 "parser.y"
{
		deflabels(); blkclose();
		} break;
case 15:
# line 185 "parser.y"
{
		deflabels();
		} break;
case 16:
# line 189 "parser.y"
{
		SYNERR("Expecting beginning of program");
		} break;
case 17:
# line 194 "parser.y"
{
		deflabels(); setsub(0); iputb(12);
		} break;
case 18:
# line 198 "parser.y"
{
		deflabels(); setsub(1); iputb(13);
		} break;
case 19:
# line 202 "parser.y"
{
		deflabels(); setsub(2); iputb(14);
		} break;
case 20:
# line 206 "parser.y"
{
		even(); deflabels();
		} break;
case 21:
# line 210 "parser.y"
{
		odd();
		} break;
case 22:
# line 214 "parser.y"
{
		segmode++;
		} break;
case 23:
# line 218 "parser.y"
{
		segmode = 0;
		} break;
case 26:
# line 224 "parser.y"
{
		SYNERR("Expecting line number in .line statement");
		} break;
case 27:
# line 228 "parser.y"
{
		setsec(0); iputb(0x29); iputb(0);
		} break;
case 28:
# line 232 "parser.y"
{
		secname(yypvt[-0].np);
		} break;
case 29:
# line 237 "parser.y"
{
		even(); deflabels(); putins(yypvt[-1].pp, yypvt[-0].np);
		} break;
case 30:
# line 241 "parser.y"
{
		even(); deflabels(); putins(yypvt[-0].pp, mknode2(0L, 0L, 0));
		} break;
case 31:
# line 245 "parser.y"
{
		even(); deflabels(); putins(yypvt[-1].pp, yypvt[-0].np);
		} break;
case 32:
# line 249 "parser.y"
{
		even(); deflabels(); jpr(yypvt[-1].pp->p_tok, yypvt[-0].np);
		} break;
case 33:
# line 253 "parser.y"
{
		SYNERR("Expecting operand(s) after jpr pseudo-instruction");
		} break;
case 34:
# line 257 "parser.y"
{
		even(); deflabels(); jpr(yypvt[-1].pp->p_tok, yypvt[-0].np);
		} break;
case 35:
# line 261 "parser.y"
{
		SYNERR("Expecting operand(s) after callr pseudo-instruction");
		} break;
case 44:
# line 275 "parser.y"
{
		yypvt[-2].np->n_next = yypvt[-0].np;
		} break;
case 45:
# line 279 "parser.y"
{
		SYNERR("Expecting operand after comma in list of operands");
		} break;
case 46:
# line 283 "parser.y"
{
		yypvt[-0].np->n_next = 0L;
		} break;
case 54:
# line 296 "parser.y"
{
		yyval.np = mknode2(yypvt[-0].pp->p_tok, mknode1(1, yypvt[-0].pp->p_n), 0);
		} break;
case 70:
# line 318 "parser.y"
{
		yyval.np = mknode2(yypvt[-0].pp->p_tok, mknode1(1, fpmode), 0);
		fpmode = 0;
		nround = 0;
		ninf = 0;
		} break;
case 71:
# line 326 "parser.y"
{
		switch (yypvt[-2].pp->p_n) {
		case 0x60: case 0x62: case 0x64: case 0x66:
			if (nround != 0)
				error(2, "Too many rounding modes specified\n");
			nround++;
			fpmode |= yypvt[-2].pp->p_n;
			break;
		case 0x10: case 0x11:
			if (nround != 0)
				error(2, "Too many infinity modes specified\n");
			ninf++;
			fpmode |= yypvt[-2].pp->p_n;
			break;
		}
		} break;
case 72:
# line 343 "parser.y"
{
		SYNERR("Expecting floating point mode after comma");
		} break;
case 73:
# line 347 "parser.y"
{
		switch (yypvt[-0].pp->p_n) {
		case 0x60: case 0x62: case 0x64: case 0x66:
			if (nround != 0)
				error(2, "Too many rounding modes specified\n");
			nround++;
			fpmode |= yypvt[-0].pp->p_n;
			break;
		case 0x10: case 0x11:
			if (nround != 0)
				error(2, "Too many infinity modes specified\n");
			ninf++;
			fpmode |= yypvt[-0].pp->p_n;
			break;
		}
		} break;
case 75:
# line 367 "parser.y"
{
		yyval.np = mknode2(yypvt[-0].pp->p_tok, mknode1(1, fpflag), 0);
		fpflag = 0;
		} break;
case 76:
# line 373 "parser.y"
{
		fpflag |= yypvt[-2].pp->p_n;
		} break;
case 77:
# line 377 "parser.y"
{
		SYNERR("Expecting floating point flag after comma");
		} break;
case 78:
# line 381 "parser.y"
{
		fpflag |= yypvt[-0].pp->p_n;
		} break;
case 80:
# line 388 "parser.y"
{
		if (yypvt[-1].pp->p_n == 0)
			error(2, "Cannot use r0 as an index register\n");
		yyval.np = mknode2(0x61, yypvt[-3].np, mknode1(1, yypvt[-1].pp->p_n));
		} break;
case 81:
# line 394 "parser.y"
{
		SYNERR("Expecting register number after left parenthesis in indexed operand");
		} break;
case 82:
# line 398 "parser.y"
{
		SYNERR("Expecting right parenthesis in indexed operand");
		} break;
case 83:
# line 403 "parser.y"
{
		if (yypvt[-4].pp->p_n == 0)
			error(2, "Cannot use r0 as a base register\n");
		yyval.np = mknode2(0x63, mknode1(1, yypvt[-4].pp->p_n), yypvt[-1].np);
		} break;
case 84:
# line 409 "parser.y"
{
		SYNERR("Expecting # or register after left parenthesis");
		} break;
case 85:
# line 413 "parser.y"
{
		SYNERR("Expecting address expression after # in base addressed operand");
		} break;
case 86:
# line 417 "parser.y"
{
		SYNERR("Expecting right parenthesis in base addressed operand");
		} break;
case 87:
# line 421 "parser.y"
{
		if (yypvt[-4].pp->p_n == 0)
			error(2, "Cannot use rr0 as a base register\n");
		yyval.np = mknode2(0x63, mknode1(1, yypvt[-4].pp->p_n), yypvt[-1].np);
		} break;
case 88:
# line 427 "parser.y"
{
		SYNERR("Expecting # or register after left parenthesis");
		} break;
case 89:
# line 431 "parser.y"
{
		SYNERR("Expecting segmented address expression in base addressed operand");
		} break;
case 90:
# line 435 "parser.y"
{
		SYNERR("Expecting right parenthesis in segmented base addressed operand");
		} break;
case 91:
# line 440 "parser.y"
{
		if (yypvt[-3].pp->p_n == 0)
			error(2, "Cannot use r0 as a base register\n");
		if (yypvt[-1].pp->p_n == 0)
			error(2, "Cannot use r0 as an index register\n");
		yyval.np = mknode2(0x64, mknode1(1, yypvt[-3].pp->p_n), mknode1(1, yypvt[-1].pp->p_n));
		} break;
case 92:
# line 448 "parser.y"
{
		SYNERR("Expecting right parenthesis in base indexed operand");
		} break;
case 93:
# line 452 "parser.y"
{
		if (yypvt[-3].pp->p_n == 0)
			error(2, "Cannot use rr0 as a base register\n");
		if (yypvt[-1].pp->p_n == 0)
			error(2, "Cannot use r0 as an index register\n");
		yyval.np = mknode2(0x64, mknode1(1, yypvt[-3].pp->p_n), mknode1(1, yypvt[-1].pp->p_n));
		} break;
case 94:
# line 460 "parser.y"
{
		SYNERR("Expecting right parenthesis in segmented base indexed operand");
		} break;
case 95:
# line 465 "parser.y"
{
		yyval.np = mknode2(0x62, yypvt[-0].np, 0);
		} break;
case 96:
# line 469 "parser.y"
{
		SYNERR("Expecting address expression after # (immediate) operator");
		} break;
case 97:
# line 474 "parser.y"
{
		yyval.np = mknode2(0x57, yypvt[-0].np, 0);
		} break;
case 98:
# line 479 "parser.y"
{
		if (yypvt[-0].pp->p_n == 0)
			error(2, "Cannot perform an indirection on r0\n");
		yyval.np = mknode2(0x60, mknode1(1, yypvt[-0].pp->p_n), 0);
		} break;
case 99:
# line 485 "parser.y"
{
		if (yypvt[-0].pp->p_n == 0)
			error(2, "Cannot perform an indirection on rr0\n");
		yyval.np = mknode2(0x60, mknode1(1, yypvt[-0].pp->p_n), 0);
		} break;
case 100:
# line 491 "parser.y"
{
		SYNERR("Expecting register or register pair after @ (indirect) operator");
		} break;
case 104:
# line 500 "parser.y"
{
		deflabels();
		} break;
case 105:
# line 504 "parser.y"
{
		SYNERR("Expecting identifier after .extern");
		} break;
case 106:
# line 509 "parser.y"
{
		yypvt[-2].np->n_c1 = 0;
		defsym(yypvt[-2].np, mknode1(3, 0));
		} break;
case 107:
# line 514 "parser.y"
{
		SYNERR("Expecting identifier after comma in .extern statement");
		} break;
case 108:
# line 518 "parser.y"
{
		yypvt[-0].np->n_c1 = 0;
		defsym(yypvt[-0].np, mknode1(3, 0));
		} break;
case 109:
# line 524 "parser.y"
{
		deflabels();
		} break;
case 110:
# line 528 "parser.y"
{
		SYNERR("Expecting numeric expression after .comm");
		} break;
case 111:
# line 533 "parser.y"
{
		defcomm(yypvt[-2].np, yypvt[-0].np);
		} break;
case 112:
# line 537 "parser.y"
{
		SYNERR("Expecting comma after numeric expression in .comm statement");
		} break;
case 113:
# line 541 "parser.y"
{
		SYNERR("Expecting identifier in .comm statement");
		} break;
case 114:
# line 546 "parser.y"
{
		yypvt[-2].np->n_c1 = 0;
		yypvt[-2].np->n_next = yypvt[-0].np;
		} break;
case 115:
# line 551 "parser.y"
{
		SYNERR("Expecting identifier after comma in .comm statement");
		} break;
case 116:
# line 555 "parser.y"
{
		yypvt[-0].np->n_c1 = 0;
		yypvt[-0].np->n_next = 0L;
		} break;
case 117:
# line 561 "parser.y"
{
		for (listp = yypvt[-0].np; listp != 0; listp = listp->n_next)
			iputnode(listp);
		} break;
case 118:
# line 566 "parser.y"
{
		for (listp = yypvt[-0].np; listp != 0; listp = listp->n_next)
			iputnode(listp);
		} break;
case 119:
# line 571 "parser.y"
{
		for (listp = yypvt[-0].np; listp != 0; listp = listp->n_next)
			iputnode(listp);
		} break;
case 120:
# line 576 "parser.y"
{
		for (listp = yypvt[-0].np; listp != 0; listp = listp->n_next)
			iputnode(listp);
		} break;
case 121:
# line 581 "parser.y"
{
		locadv(1);
		iputloc();
		} break;
case 122:
# line 586 "parser.y"
{
		locadv(2);
		iputloc();
		} break;
case 123:
# line 591 "parser.y"
{
		locadv(4);
		iputloc();
		} break;
case 124:
# line 596 "parser.y"
{
		if (segmode != 0)
			locadv(4);
		else
			locadv(2);
		iputloc();
		} break;
case 125:
# line 604 "parser.y"
{
		deflabels();
		if (exprtype(yypvt[-0].np) == 3)
			locadv((int16_t)yypvt[-0].np->n_val);
		else
			error(2, "Block specifier must be constant\n");
		nfreed++;
		iputloc();
		} break;
case 126:
# line 614 "parser.y"
{
		SYNERR("Expecting numeric expression in .blkb statement");
		} break;
case 127:
# line 618 "parser.y"
{
		even();
		deflabels();
		if (exprtype(yypvt[-0].np) == 3)
			locadv((int16_t)yypvt[-0].np->n_val * 2);
		else
			error(2, "Block specifier must be constant\n");
		nfreed++;
		iputloc();
		} break;
case 128:
# line 629 "parser.y"
{
		SYNERR("Expecting numeric expression in .blkw statement");
		} break;
case 129:
# line 633 "parser.y"
{
		even();
		deflabels();
		if (exprtype(yypvt[-0].np) == 3)
			locadv((int16_t)yypvt[-0].np->n_val * 4);
		else
			error(2, "Block specifier must be constant\n");
		nfreed++;
		iputloc();
		} break;
case 130:
# line 644 "parser.y"
{
		SYNERR("Expecting numeric expression in .blkl statement");
		} break;
case 131:
# line 648 "parser.y"
{
		putstabn(yypvt[-6].np, yypvt[-4].np, yypvt[-2].np, yypvt[-0].p);
		} break;
case 132:
# line 652 "parser.y"
{
		SYNERR("Expecting first argument in .stabn statement");
		} break;
case 133:
# line 656 "parser.y"
{
		SYNERR("Expecting comma after first argument in .stabn statement");
		} break;
case 134:
# line 660 "parser.y"
{
		SYNERR("Expecting second argument in .stabn statement");
		} break;
case 135:
# line 664 "parser.y"
{
		SYNERR("Expecting comma after second argument in .stabn statement");
		} break;
case 136:
# line 668 "parser.y"
{
		SYNERR("Expecting third argument in .stabn statement");
		} break;
case 137:
# line 672 "parser.y"
{
		SYNERR("Expecting comma after third argument in .stabn statement");
		} break;
case 138:
# line 676 "parser.y"
{
		SYNERR("Expecting fourth argument in .stabn statement. Must be a string");
		} break;
case 139:
# line 680 "parser.y"
{
		putstabr(yypvt[-4].np, yypvt[-2].np, yypvt[-0].p);
		} break;
case 140:
# line 684 "parser.y"
{
		SYNERR("Expecting first argument in .stabr statement");
		} break;
case 141:
# line 688 "parser.y"
{
		SYNERR("Expecting comma after first argument in .stabr statement");
		} break;
case 142:
# line 692 "parser.y"
{
		SYNERR("Expecting second argument in .stabr statement");
		} break;
case 143:
# line 696 "parser.y"
{
		SYNERR("Expecting comma after second argument in .stabr statement");
		} break;
case 144:
# line 700 "parser.y"
{
		SYNERR("Expecting third argument in .stabr statement. Must be a string");
		} break;
case 145:
# line 704 "parser.y"
{
		putstabp(yypvt[-8].np, yypvt[-6].np, yypvt[-4].np, yypvt[-2].np, yypvt[-0].p);
		} break;
case 146:
# line 708 "parser.y"
{
		SYNERR("Expecting first argument in .stabp statement");
		} break;
case 147:
# line 712 "parser.y"
{
		SYNERR("Expecting comma after first argument in .stabp statement");
		} break;
case 148:
# line 716 "parser.y"
{
		SYNERR("Expecting second argument in .stabp statement");
		} break;
case 149:
# line 720 "parser.y"
{
		SYNERR("Expecting comma after second argument in .stabp statement");
		} break;
case 150:
# line 724 "parser.y"
{
		SYNERR("Expecting third argument in .stabp statement");
		} break;
case 151:
# line 728 "parser.y"
{
		SYNERR("Expecting comma after third argument in .stabp statement");
		} break;
case 152:
# line 732 "parser.y"
{
		SYNERR("Expecting fourth argument in .stabp statement");
		} break;
case 153:
# line 736 "parser.y"
{
		SYNERR("Expecting comma after fourth argument in .stabp statement");
		} break;
case 154:
# line 740 "parser.y"
{
		SYNERR("Expecting fifth argument in .stabp statement. Must be a string");
		} break;
case 155:
# line 744 "parser.y"
{
		iputb(0x2c);
		iputw((int)yypvt[-0].l);
		} break;
case 156:
# line 749 "parser.y"
{
		SYNERR("Expecting line number in .stabl statement");
		} break;
case 157:
# line 754 "parser.y"
{
		deflabels();
		} break;
case 158:
# line 759 "parser.y"
{
		switch (yypvt[-2].np->n_type) {
		case 6:
			locadv(yypvt[-2].np->n_w);
			yypvt[-2].np->n_next = yypvt[-0].np;
			break;
		case 1: case 9:
			yypvt[-2].np->n_next = yypvt[-0].np;
			locadv(1);
			break;
		case 0x16:
			yypvt[-2].np->n_a->n_next = yypvt[-0].np;
			yyval.np = yypvt[-2].np->n_next;
			nfreed++;
			break;
		}
		} break;
case 159:
# line 777 "parser.y"
{
		SYNERR("Expecting address expression after comma in .byte statement");
		} break;
case 160:
# line 781 "parser.y"
{
		switch (yypvt[-0].np->n_type) {
		case 6:
			locadv(yypvt[-0].np->n_w);
			yypvt[-0].np->n_next = 0L;
			break;
		case 1: case 9:
			yypvt[-0].np->n_next = 0L;
			locadv(1);
			break;
		case 0x16:
			yypvt[-0].np->n_a->n_next = 0L;
			yyval.np = yypvt[-0].np->n_next;
			nfreed++;
			break;
		}
		} break;
case 161:
# line 800 "parser.y"
{
		if (yypvt[-1].np->n_type == 3)
			yypvt[-1].np->n_type = 1;
		else if (yypvt[-1].np->n_type == 7)
			yypvt[-1].np->n_type = 9;
		else if (yypvt[-1].np->n_type == 0x19)
			yypvt[-1].np->n_type = 23;
		yyval.np = mknode6((int16_t)yypvt[-3].np->n_val, yypvt[-1].np);
		nfreed++;
		} break;
case 162:
# line 811 "parser.y"
{
		SYNERR("Expecting address expression in repeat count in .byte statement");
		} break;
case 163:
# line 815 "parser.y"
{
		SYNERR("Expecting right parenthesis after repeat count in .byte statement");
		} break;
case 164:
# line 819 "parser.y"
{
		if (yypvt[-0].np->n_type == 3)
			yypvt[-0].np->n_type = 1;
		else if (yypvt[-0].np->n_type == 7)
			yypvt[-0].np->n_type = 9;
		else if (yypvt[-0].np->n_type == 0x19)
			yypvt[-0].np->n_type = 23;
		} break;
case 165:
# line 828 "parser.y"
{
		yyval.np = mkstring(yypvt[-0].p);
		} break;
case 166:
# line 833 "parser.y"
{
		even(); deflabels();
		} break;
case 167:
# line 838 "parser.y"
{
		if (yypvt[-2].np->n_type == 6)
			locadv(yypvt[-2].np->n_w * 2);
		else
			locadv(2);
		yypvt[-2].np->n_next = yypvt[-0].np;
		} break;
case 168:
# line 846 "parser.y"
{
		SYNERR("Expecting address expression after comma in .word statement");
		} break;
case 169:
# line 850 "parser.y"
{
		if (yypvt[-0].np->n_type == 6)
			locadv(yypvt[-0].np->n_w * 2);
		else
			locadv(2);
		yypvt[-0].np->n_next = 0L;
		} break;
case 170:
# line 859 "parser.y"
{
		if (yypvt[-1].np->n_type == 3)
			yypvt[-1].np->n_type = 2;
		else if (yypvt[-1].np->n_type == 7)
			yypvt[-1].np->n_type = 8;
		else if (yypvt[-1].np->n_type == 0x19)
			yypvt[-1].np->n_type = 24;
		yyval.np = mknode6((int16_t)yypvt[-3].np->n_val, yypvt[-1].np);
		nfreed++;
		} break;
case 171:
# line 870 "parser.y"
{
		SYNERR("Expecting address expression in repeat count in .word statement");
		} break;
case 172:
# line 874 "parser.y"
{
		SYNERR("Expecting right parenthesis after repeat count in .word statement");
		} break;
case 173:
# line 878 "parser.y"
{
		if (yypvt[-0].np->n_type == 3)
			yypvt[-0].np->n_type = 2;
		else if (yypvt[-0].np->n_type == 7)
			yypvt[-0].np->n_type = 8;
		else if (yypvt[-0].np->n_type == 0x19)
			yypvt[-0].np->n_type = 24;
		} break;
case 174:
# line 888 "parser.y"
{
		even(); deflabels();
		} break;
case 175:
# line 893 "parser.y"
{
		if (yypvt[-2].np->n_type == 6) {
			if (segmode != 0)
				locadv(yypvt[-2].np->n_w * 4);
			else
				locadv(yypvt[-2].np->n_w * 2);
		} else {
			if (segmode != 0)
				locadv(4);
			else
				locadv(2);
		}
		yypvt[-2].np->n_next = yypvt[-0].np;	/* sic: a third element replaces the second (issue #600) */
		} break;
case 176:
# line 908 "parser.y"
{
		SYNERR("Expecting address expression after comma in .addr statement");
		} break;
case 177:
# line 912 "parser.y"
{
		if (yypvt[-0].np->n_type == 6) {
			if (segmode != 0)
				locadv(yypvt[-0].np->n_w * 4);
			else
				locadv(yypvt[-0].np->n_w * 2);
		} else {
			if (segmode != 0)
				locadv(4);
			else
				locadv(2);
		}
		yypvt[-0].np->n_next = 0L;
		} break;
case 178:
# line 928 "parser.y"
{
		if (segmode == 0) {
			if (yypvt[-1].np->n_type == 3)
				yypvt[-1].np->n_type = 2;
			else if (yypvt[-1].np->n_type == 7)
				yypvt[-1].np->n_type = 8;
			else if (yypvt[-1].np->n_type == 0x19)
				yypvt[-1].np->n_type = 24;
		}
		yyval.np = mknode6((int16_t)yypvt[-3].np->n_val, yypvt[-1].np);
		nfreed++;
		} break;
case 179:
# line 941 "parser.y"
{
		SYNERR("Expecting address expression in repeat count in .addr statement");
		} break;
case 180:
# line 945 "parser.y"
{
		SYNERR("Expecting right parenthesis after repeat count in .addr statement");
		} break;
case 181:
# line 949 "parser.y"
{
		if (segmode == 0) {
			if (yypvt[-0].np->n_type == 3)
				yypvt[-0].np->n_type = 2;
			else if (yypvt[-0].np->n_type == 7)
				yypvt[-0].np->n_type = 8;
			else if (yypvt[-0].np->n_type == 0x19)
				yypvt[-0].np->n_type = 24;
		}
		} break;
case 182:
# line 961 "parser.y"
{
		even(); deflabels();
		} break;
case 183:
# line 966 "parser.y"
{
		if (yypvt[-2].np->n_type == 6)
			locadv(yypvt[-2].np->n_w * 4);
		else
			locadv(4);
		yypvt[-2].np->n_next = yypvt[-0].np;
		} break;
case 184:
# line 974 "parser.y"
{
		SYNERR("Expecting address expression after comma in .long statement");
		} break;
case 185:
# line 978 "parser.y"
{
		if (yypvt[-0].np->n_type == 6)
			locadv(yypvt[-0].np->n_w * 4);
		else
			locadv(4);
		yypvt[-0].np->n_next = 0L;
		} break;
case 186:
# line 987 "parser.y"
{
		yyval.np = mknode6((int16_t)yypvt[-3].np->n_val, yypvt[-1].np);
		nfreed++;
		} break;
case 187:
# line 992 "parser.y"
{
		SYNERR("Expecting address expression in repeat count in .long statement");
		} break;
case 188:
# line 996 "parser.y"
{
		SYNERR("Expecting right parenthesis after repeat count in .long statement");
		} break;
case 190:
# line 1002 "parser.y"
{
		deflabels();
		yypvt[-2].np->n_c1 = 2;
		defsym(yypvt[-2].np, yypvt[-0].np);
		} break;
case 191:
# line 1008 "parser.y"
{
		SYNERR("Expecting address expression in global assignment statement");
		} break;
case 192:
# line 1012 "parser.y"
{
		deflabels();
		yypvt[-2].np->n_c1 = 4;
		defsym(yypvt[-2].np, yypvt[-0].np);
		} break;
case 193:
# line 1018 "parser.y"
{
		SYNERR("Expecting address expression or reserved word in local assignment statement");
		} break;
case 194:
# line 1022 "parser.y"
{
		deflabels();
		yypvt[-2].np->n_c1 = 4;
		defalias(yypvt[-2].np, yypvt[-0].pp);
		} break;
case 195:
# line 1028 "parser.y"
{
		SYNERR("Expecting := , ::= , :: or : after identifier");
		} break;
case 196:
# line 1032 "parser.y"
{
		deflabels();
		setdot(yypvt[-0].np);
		} break;
case 197:
# line 1037 "parser.y"
{
		SYNERR("Expecting = after . for assignment of pc.");
		} break;
case 198:
# line 1041 "parser.y"
{
		SYNERR("Expecting numeric expression after .=");
		} break;
case 237:
# line 1085 "parser.y"
{
		yyval.np = opshort(yypvt[-1].np);
		shortaddr++;
		} break;
case 238:
# line 1090 "parser.y"
{
		SYNERR("Expecting numeric expression after short segmented address operator");
		} break;
case 239:
# line 1094 "parser.y"
{
		SYNERR("Expecting | at end of expression");
		} break;
case 240:
# line 1098 "parser.y"
{
		yyval.np = opseg(yypvt[-0].np);
		} break;
case 241:
# line 1102 "parser.y"
{
		SYNERR("Expecting numeric expression after ^S operator");
		} break;
case 242:
# line 1106 "parser.y"
{
		yyval.np = opoff(yypvt[-0].np);
		} break;
case 243:
# line 1110 "parser.y"
{
		SYNERR("Expecting numeric expression after ^O operator");
		} break;
case 245:
# line 1116 "parser.y"
{
		yyval.np = opadd(yypvt[-2].np, yypvt[-0].np);
		} break;
case 246:
# line 1120 "parser.y"
{
		SYNERR("Expecting expression to add");
		} break;
case 247:
# line 1124 "parser.y"
{
		yyval.np = opsub(yypvt[-2].np, yypvt[-0].np);
		} break;
case 248:
# line 1128 "parser.y"
{
		SYNERR("Expecting expression to subtract");
		} break;
case 250:
# line 1134 "parser.y"
{
		yyval.np = opshl(yypvt[-2].np, yypvt[-0].np);
		} break;
case 251:
# line 1138 "parser.y"
{
		SYNERR("Expecting numeric expression after ^< (shift left)");
		} break;
case 252:
# line 1142 "parser.y"
{
		yyval.np = opshr(yypvt[-2].np, yypvt[-0].np);
		} break;
case 253:
# line 1146 "parser.y"
{
		SYNERR("Expecting numeric expression after ^> (shift right)");
		} break;
case 254:
# line 1150 "parser.y"
{
		yyval.np = opand(yypvt[-2].np, yypvt[-0].np);
		} break;
case 255:
# line 1154 "parser.y"
{
		SYNERR("Expecting numeric expression after ^& (and)");
		} break;
case 256:
# line 1158 "parser.y"
{
		yyval.np = opor(yypvt[-2].np, yypvt[-0].np);
		} break;
case 257:
# line 1162 "parser.y"
{
		SYNERR("Expecting numeric expression after ^| (or)");
		} break;
case 258:
# line 1166 "parser.y"
{
		yyval.np = opxor(yypvt[-2].np, yypvt[-0].np);
		} break;
case 259:
# line 1170 "parser.y"
{
		SYNERR("Expecting numeric expression after ^X (exclusive-or)");
		} break;
case 261:
# line 1176 "parser.y"
{
		yyval.np = opmul(yypvt[-2].np, yypvt[-0].np);
		} break;
case 262:
# line 1180 "parser.y"
{
		SYNERR("Expecting multiplier expression");
		} break;
case 263:
# line 1184 "parser.y"
{
		yyval.np = opdiv(yypvt[-2].np, yypvt[-0].np);
		} break;
case 264:
# line 1188 "parser.y"
{
		SYNERR("Expecting divisor expression");
		} break;
case 266:
# line 1194 "parser.y"
{
		yyval.np = opneg(yypvt[-0].np);
		} break;
case 267:
# line 1198 "parser.y"
{
		SYNERR("Expecting numeric expression after unary minus");
		} break;
case 268:
# line 1202 "parser.y"
{
		yyval.np = opplus(yypvt[-0].np);
		} break;
case 269:
# line 1206 "parser.y"
{
		SYNERR("Expecting numeric expression after unary plus");
		} break;
case 270:
# line 1210 "parser.y"
{
		yyval.np = opcom(yypvt[-0].np);
		} break;
case 271:
# line 1214 "parser.y"
{
		SYNERR("Expecting numeric expression after ^C operator");
		} break;
case 273:
# line 1220 "parser.y"
{
		yyval.np = mknode1(3, yypvt[-0].l);
		} break;
case 274:
# line 1224 "parser.y"
{
		yyval.np = mknode1(3, ((uint32_t)yypvt[-2].l << 24) | yypvt[-0].l);
		} break;
case 275:
# line 1228 "parser.y"
{
		SYNERR("Expecting segment number after <<");
		} break;
case 276:
# line 1232 "parser.y"
{
		SYNERR("Expecting >> after segment number");
		} break;
case 277:
# line 1236 "parser.y"
{
		SYNERR("Expecting segment offset number");
		} break;
case 278:
# line 1240 "parser.y"
{
		yyval.np = dotval();
		} break;
case 279:
# line 1244 "parser.y"
{
		yyval.np = yypvt[-1].np;
		} break;
case 280:
# line 1248 "parser.y"
{
		SYNERR("Expecting numeric expression after left parenthesis");
		} break;
case 281:
# line 1252 "parser.y"
{
		SYNERR("Expecting right parenthesis in expression");
		} break;
case 283:
# line 1258 "parser.y"
{
		if (nameflag != 0) {
			sputb(0x15);
			sputw(yypvt[-0].np->n_w);
			nameflag = 0;
		}
		} break;
case 284:
# line 1267 "parser.y"
{
		yypvt[-1].np->n_c1 = 3;
		yypvt[-1].np->n_next = plist;
		plist = yypvt[-1].np;
		} break;
case 285:
# line 1273 "parser.y"
{
		yypvt[-1].np->n_c1 = 5;
		yypvt[-1].np->n_next = plist;
		plist = yypvt[-1].np;
		} break;
case 286:
# line 1280 "parser.y"
{
		nameflag = 0;
		symmode = 6;
		yyval.np = mknode7(stenter(yypvt[-0].p, (unsigned char)symmode));
		nameflag++;
		} break;
case 287:
# line 1287 "parser.y"
{
		nameflag = 0;
		symmode = 0;
		yyval.np = mknode7(stenter(yypvt[-0].p, (unsigned char)symmode));
		nameflag++;
		} break;
case 288:
# line 1294 "parser.y"
{
		nameflag = 0;
		yyval.np = mknode7(yypvt[-0].i);
		} break;
		}
		goto yystack;  /* stack new state and value */

	}
