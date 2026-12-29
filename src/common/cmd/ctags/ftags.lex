%Start FUNC NAME REST
%{
/*
 * ftags: the functions of Fortran and Ratfor files for ctags (find_funcs calls yylex for a file ending in .f or .r):
 * a line that starts with program, subroutine, function or a typed function gives the name behind the keyword and the
 * line as the search pattern (pfnote of ctags.c). The keywords in upper, lower or mixed case. Zilog (ZEUS 3.21 has the same
 * binary); no source of it is known: written from the tables of the WEGA binary.
 */
char	fline[512] = "";	/* the line found so far (the name guessed: line is the buffer of ctags.c) */
char	name[100] = "";
static char sccsid[] = "@[$]ftags.lex\t1.1  03/06/83 14:12:20 - Zilog Inc";
%}
W	[ \t]
F	[Ff][Uu][Nn][Cc][Tt][Ii][Oo][Nn]
%%
	BEGIN FUNC;
<FUNC>\n	;
<FUNC>^{W}*[Pp][Rr][Oo][Gg][Rr][Aa][Mm]{W}*	|
<FUNC>^{W}*[Ss][Uu][Bb][Rr][Oo][Uu][Tt][Ii][Nn][Ee]{W}*	|
<FUNC>^{W}*{F}{W}*	|
<FUNC>^{W}*([Ii][Nn][Tt][Ee][Gg][Ee][Rr](\*[0-9][0-9]?[0-9]?)?)?{W}*{F}{W}*	|
<FUNC>^{W}*([Rr][Ee][Aa][Ll](\*[0-9][0-9]?[0-9]?)?)?{W}*{F}{W}*	|
<FUNC>^{W}*([Cc][Oo][Mm][Pp][Ll][Ee][Xx](\*[0-9][0-9]?[0-9]?)?)?{W}*{F}{W}*	|
<FUNC>^{W}*([Cc][Hh][Aa][Rr][Aa][Cc][Tt][Ee][Rr](\*[0-9][0-9]?[0-9]?)?)?{W}*{F}{W}*	|
<FUNC>^{W}*(([Dd][Oo][Uu][Bb][Ll][Ee]" "?[Pp][Rr][Ee][Cc][Ii][Ss][Ii][Oo][Nn]))?{W}*{F}{W}*	|
<FUNC>^{W}*([Ll][Oo][Gg][Ii][Cc][Aa][Ll](\*[0-9][0-9]?[0-9]?)?)?{W}*{F}{W}*	{
		append(yytext, yyleng, fline, 512);
		BEGIN NAME;
	}
<NAME>[A-Za-z_$][A-Za-z0-9_$]*	{
		append(yytext, yyleng, fline, 512);
		append(yytext, yyleng, name, 100);
		BEGIN REST;
	}
<NAME>\n	{	/* no name on the line of the keyword */
		fline[0] = '\0';
		BEGIN FUNC;
	}
<REST>.*$	{
		append(yytext, yyleng, fline, 512);
		pfnote(name, fline);
		fline[0] = '\0';
		name[0] = '\0';
		BEGIN FUNC;
	}
.	;
%%
/*
 * append the first n characters of s to buf (size bytes in all); a newline at the end of s is not taken
 */
append(s, n, buf, size)
char *s, *buf;
int n, size;
{
	while (*buf) {
		buf++;
		size--;
	}
	while (n > 0) {
		if (size <= 0)
			break;
		*buf++ = *s++;
		n--;
		size--;
	}
	if (size <= 0) {
		fprintf(stderr, "Warning: string too long. truncated.\n");
		buf--;
	}
	if (*--s == '\n')
		buf--;
	*buf = '\0';
}
