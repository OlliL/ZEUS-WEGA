%{
#define YYSTYPE long		/* the numbers of #if */
long	quot(), rem(), shleft(), shright();
%}
%term number stop DEFINED
%term EQ NE LE GE LS RS
%term ANDAND OROR
%left ','
%right '='
%right '?' ':'
%left OROR
%left ANDAND
%left '|' '^'
%left '&'
%binary EQ NE
%binary '<' '>' LE GE
%left LS RS
%left '+' '-'
%left '*' '/' '%'
%right '!' '~' UMINUS
%left '(' '.'
%%
S:	e stop	={return($1 != 0);}


e:	  e '*' e
		={$$ = $1 * $3;}
	| e '/' e
		={$$ = quot($1, $3);}
	| e '%' e
		={$$ = rem($1, $3);}
	| e '+' e
		={$$ = $1 + $3;}
	| e '-' e
		={$$ = $1 - $3;}
	| e LS e
		={$$ = shleft($1, $3);}
	| e RS e
		={$$ = shright($1, $3);}
	| e '<' e
		={$$ = $1 < $3;}
	| e '>' e
		={$$ = $1 > $3;}
	| e LE e
		={$$ = $1 <= $3;}
	| e GE e
		={$$ = $1 >= $3;}
	| e EQ e
		={$$ = $1 == $3;}
	| e NE e
		={$$ = $1 != $3;}
	| e '&' e
		={$$ = $1 & $3;}
	| e '^' e
		={$$ = $1 ^ $3;}
	| e '|' e
		={$$ = $1 | $3;}
	| e ANDAND e
		={$$ = $1 && $3;}
	| e OROR e
		={$$ = $1 || $3;}
	| e '?' e ':' e
		={$$ = $1 ? $3 : $5;}
	| e ',' e
		={$$ = $3;}
	| term
		={$$ = $1;}
term:
	  '-' term %prec UMINUS
		={$$ = -$2;}
	| '!' term
		={$$ = !$2;}
	| '~' term
		={$$ = ~$2;}
	| '(' e ')'
		={$$ = $2;}
	| DEFINED '(' number ')'
		={$$= $3;}
	| DEFINED number
		={$$ = $2;}
	| number
		={$$= $1;}
%%
static char Sccsid[] = "@[$]cpy.y\t1.3  02/11/85 12:08:14 Copr. 1981 Zilog Inc.";
# include "yylex.c"

/* what C leaves undefined: a division by 0 gives 0 (both sides of && and || are computed), a shift by 32 or more shifts everything out */
long
quot(a, b)
long	a, b;
{
	if (b == 0)
		return (0);
	return (b == -1 ? -a : a / b);
}

long
rem(a, b)
long	a, b;
{
	if (b == 0 || b == -1)
		return (0);
	return (a % b);
}

long
shleft(a, n)
long	a, n;
{
	if (n < 0 || n > 31)
		return (0);
	return (a << (int)n);
}

long
shright(a, n)
long	a, n;
{
	if (n < 0 || n > 31)
		n = 31;
	return (a >> (int)n);
}
