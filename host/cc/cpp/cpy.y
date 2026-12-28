%{
#include <stdint.h>
#define YYSTYPE int32_t		/* long of the Z8000 */
#include <string.h>
#define z8000 1			/* as in cpp.c */

struct symtab {
	char *name;
	char *value;
};
extern char *outp, *inp, *newp;
extern int flslvl;
extern char fastab[];
struct symtab *lookup(char *, int);
char *skipbl(char *);
void pperror(char *, ...);
int yylex(void);
int yyerror(char *, ...);
static int32_t tobinary(char *, int);

/* what C leaves undefined: a division by 0 gives 0 (both sides of && and || are computed), a shift by 32 or more shifts everything out */
static int32_t
quot(int32_t a, int32_t b)
{
	if (b == 0)
		return (0);
	return (b == -1 ? (int32_t)-(uint32_t)a : a / b);
}

static int32_t
rem(int32_t a, int32_t b)
{
	if (b == 0 || b == -1)
		return (0);
	return (a % b);
}

static int32_t
shleft(int32_t a, int32_t n)
{
	if (n < 0 || n > 31)
		return (0);
	return ((int32_t)((uint32_t)a << n));
}

static int32_t
shright(int32_t a, int32_t n)
{
	if (n < 0 || n > 31)
		n = 31;
	return (a >> n);
}
%}
%token number stop DEFINED
%token EQ NE LE GE LS RS
%token ANDAND OROR
%left ','
%right '='
%right '?' ':'
%left OROR
%left ANDAND
%left '|' '^'
%left '&'
%nonassoc EQ NE
%nonassoc '<' '>' LE GE
%left LS RS
%left '+' '-'
%left '*' '/' '%'
%right '!' '~' UMINUS
%left '(' '.'
%%
S:	e stop	{return($1 != 0);}


e:	  e '*' e
		{$$ = (uint32_t)$1 * $3;}
	| e '/' e
		{$$ = quot($1, $3);}
	| e '%' e
		{$$ = rem($1, $3);}
	| e '+' e
		{$$ = (uint32_t)$1 + $3;}
	| e '-' e
		{$$ = (uint32_t)$1 - $3;}
	| e LS e
		{$$ = shleft($1, $3);}
	| e RS e
		{$$ = shright($1, $3);}
	| e '<' e
		{$$ = $1 < $3;}
	| e '>' e
		{$$ = $1 > $3;}
	| e LE e
		{$$ = $1 <= $3;}
	| e GE e
		{$$ = $1 >= $3;}
	| e EQ e
		{$$ = $1 == $3;}
	| e NE e
		{$$ = $1 != $3;}
	| e '&' e
		{$$ = $1 & $3;}
	| e '^' e
		{$$ = $1 ^ $3;}
	| e '|' e
		{$$ = $1 | $3;}
	| e ANDAND e
		{$$ = $1 && $3;}
	| e OROR e
		{$$ = $1 || $3;}
	| e '?' e ':' e
		{$$ = $1 ? $3 : $5;}
	| e ',' e
		{$$ = $3;}
	| term
		{$$ = $1;}
term:
	  '-' term %prec UMINUS
		{$$ = -(uint32_t)$2;}
	| '!' term
		{$$ = !$2;}
	| '~' term
		{$$ = ~$2;}
	| '(' e ')'
		{$$ = $2;}
	| DEFINED '(' number ')'
		{$$= $3;}
	| DEFINED number
		{$$ = $2;}
	| number
		{$$= $1;}
%%
static char Sccsid[] __attribute__((unused)) = "@(#)cpy.y\t1.2  8/27/84 - Zilog Inc";
# include "yylex.c"
