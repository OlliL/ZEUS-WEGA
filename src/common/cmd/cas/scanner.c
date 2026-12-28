static char sccsid[] = "@[$]/as/as/scanner.c\t1.4  07/31/84 11:51:33 Copr. 1981 Zilog Inc.";

/*
 * scanner - the lexical analyser
 *
 * yylex() collects the text of a token in tokbuf (at most TOKMAX characters; what
 * does not fit is counted in toolong) and returns the token number; the value
 * is left in yylval.  Characters that were read too far are given back with
 * ungetc.  The end of the file ends the last line too.
 */
#include "stdio.h"
#include <ctype.h>
#include "cas.h"
#include "y.tab.h"

/* the operators: the longest match wins by their order in the table */
struct optab {
	char	o_str[4];
	int	o_tok;
} optab[] = {
	{ ",", 31 },
	{ "+", 5 },
	{ "-", 6 },
	{ "/", 10 },
	{ "*", 11 },
	{ "|", 19 },
	{ "@", 23 },
	{ "{", 26 },
	{ "}", 27 },
	{ "(", 28 },
	{ ")", 29 },
	{ "=", 32 },
	{ "::=", 33 },
	{ "::", 21 },
	{ ":=", 34 },
	{ ":", 20 },
	{ "^FS", 7 },
	{ "^fs", 7 },
	{ "^FD", 8 },
	{ "^fd", 8 },
	{ "^F", 9 },
	{ "^f", 9 },
	{ "^S", 24 },
	{ "^s", 24 },
	{ "^O", 25 },
	{ "^o", 25 },
	{ "^<", 12 },
	{ "^>", 13 },
	{ "^&", 14 },
	{ "^|", 15 },
	{ "^X", 16 },
	{ "^x", 16 },
	{ "^C", 1 },
	{ "^c", 1 },
	{ "#", 22 },
	{ "<<", 17 },
	{ ">>", 18 },
	{ "", 0 }
};

char tokbuf[TOKMAX + 1];
int toklen;				/* length of the text of the last string token, with its delimiters */

static int lasttok = 0;			/* the token before */

/* the character classes: a character of 8 bits (or EOF) is in none of them */
#define LETTER(c)	(isascii(c) && isalpha(c))
#define ALNUM(c)	(isascii(c) && isalnum(c))
#define DIGIT(c)	(isascii(c) && isdigit(c))
#define XDIGIT(c)	(isascii(c) && isxdigit(c))

/* put c into the token buffer */
#define ADD(c)	{ if (cnt >= TOKMAX) toolong++; else { *bp++ = c; cnt++; } }
/* close the token text */
#define TERM()	*bp = '\0'
/* give the last character back and drop it from the text */
#define UNGET()	{ ungetch(c); if (toolong) toolong--; else { bp--; cnt--; } *bp = '\0'; c = bp[-1] & 0xFF; }

yylex()
{
	register int tok;
	register int cnt;
	register char *bp;
	register struct pst *sym;
	int c;
	struct sym *p, *q;
	int idx;
	int j;
	struct optab *tp;
	int toolong;
	int c1, c2;
	int first;

again:
	toolong = 0;
	tok = 0x23;
	bp = tokbuf;
	cnt = 0;
	do
		c = getch();
	while (c == ' ' || c == '\t' || c == ';');
	ADD(c);
	if (c == '/') {
		c = getch();
		ADD(c);
		switch (c) {
		case '/':
			do
				c = getch();
			while (c != '\n' && c != '\r' && c != EOF);
			break;
		case '*':
			c1 = ' ';
			c2 = ' ';
			for (;; ungetch(c2)) {
				do {
					c1 = getch();
					if (c1 == EOF)
						error(4, "End of file encountered within comment\n");
					if (c1 == '\n' || c1 == '\r')
						curline++;
				} while (c1 != '*');
				c2 = getch();
				if (c2 == '/')
					break;
			}
			goto again;
		default:
			UNGET();
		}
	}
	if (LETTER(c) || c == '?' || c == '_') {
		/* a name: a mnemonic, a register, or a user symbol */
		do {
			c = getch();
			ADD(c);
		} while (ALNUM(c) || c == '_' || c == '?');
		UNGET();
		TERM();
		sym = pstlook(tokbuf);
		if (sym)
			goto found;
		if ((long)(unsigned)(idx = stlook(tokbuf, (unsigned char)0)) == 0) {
			yylval.p = tokbuf;
			tok = 0x57;
			goto done;
		alias:
			q = itabp(p->s_8);
			sym = (struct pst *)q->s_2;
		found:
			yylval.p = (char *)sym;
			tok = sym->p_tok;
			goto done;
		}
		p = stabp(idx);
		if (p->s_type == 3)
			goto alias;
		if (isdef(idx) == 0)
			goto symidx;
	value:
		yylval.l = symval(idx);
	number:
		tok = 0x56;
		goto done;
	symidx:
		yylval.i = idx;
		tok = 0x25;
		goto done;
	}
	goto other;
tilde:
	/* a local name */
	c = getch();
	ADD(c);
	if (!(LETTER(c) || c == '?' || c == '_'))
		goto done;
	do {
		c = getch();
		ADD(c);
	} while (ALNUM(c) || c == '_' || c == '?');
	UNGET();
	TERM();
	if ((long)(unsigned)(idx = stlook(tokbuf, 6)) != 0) {
		p = stabp(idx);
		if (p->s_type == 3)
			goto alias;
		if (isdef(idx))
			goto value;
		goto symidx;
	}
	yylval.p = tokbuf;
	tok = 0x58;
	goto done;
dot:
	/* the location counter, a number .5 or a directive */
	c = getch();
	ADD(c);
	if (DIGIT(c)) {
		UNGET();
		tok = 3;
		goto fraction;
	}
	if (LETTER(c) || c == '?' || c == '_') {
		do {
			c = getch();
			ADD(c);
		} while (ALNUM(c) || c == '_' || c == '?');
		UNGET();
		TERM();
		sym = pstlook(tokbuf);
		if (sym)
			goto found;
		tok = 0x24;
		goto done;
	}
	UNGET();
	tok = 4;
done:
	switch (tok) {
	case 0x23:
		goto invalid;
	case 0x24:
		goto unknown;
	}
	if (toolong)
		error(2, "Token too long\n");
	else if ((tok == 0x57 || tok == 0x58) && cnt > NAMEMAX)
		error(2, "Name too long\n");
ret:
	lasttok = tok;
	return (tok);
other:
	if (c == '~')
		goto tilde;
	if (c == '.')
		goto dot;
	if (c == '%') {
		/* a hexadecimal number %1F or a number of base 2 or 8: %(2)101, %(8)17 */
		c = getch();
		ADD(c);
		if (XDIGIT(c)) {
			do {
				c = getch();
				ADD(c);
			} while (XDIGIT(c));
			UNGET();
			TERM();
			yylval.l = xtol(&tokbuf[1], 16);
			goto number;
		}
		if (c != '(')
			goto done;
		c = getch();
		ADD(c);
		switch (c) {
		case '2':
			c = getch();
			ADD(c);
			if (c != ')')
				goto done;
			do {
				c = getch();
				ADD(c);
			} while (c == '1' || c == '0');
			UNGET();
			TERM();
			yylval.l = xtol(&tokbuf[4], 2);
			goto number;
		case '8':
			c = getch();
			ADD(c);
			if (c != ')')
				goto done;
			do {
				c = getch();
				ADD(c);
			} while (c >= '0' && c <= '7');
			UNGET();
			TERM();
			yylval.l = xtol(&tokbuf[4], 8);
			goto number;
		default:
			goto done;
		}
	}
	if (DIGIT(c)) {
		do {
			c = getch();
			ADD(c);
		} while (DIGIT(c));
		if (c == '.' || c == 'e' || c == 'E') {
			if (c == '.') {
				tok = 3;
			fraction:
				do {
					c = getch();
					ADD(c);
				} while (DIGIT(c));
				UNGET();
				TERM();
			}
			if (c != 'e' && c != 'E')
				goto done;
			c = getch();
			ADD(c);
			if (c == '+' || c == '-') {
				c = getch();
				ADD(c);
			}
			if (DIGIT(c)) {
				do {
					c = getch();
					ADD(c);
				} while (DIGIT(c));
				UNGET();
				TERM();
				goto done;
			}
			tok = 0x23;
			goto done;
		}
		UNGET();
		TERM();
		yylval.l = xtol(tokbuf, 10);
		goto number;
	}
	if (c == '\n' || c == '\r') {
		tok = 0x1e;
		goto done;
	}
	if (c == EOF) {			/* a last line without its newline ends here */
		tok = lasttok == 0x1e || lasttok == -1 ? -1 : 0x1e;
		goto done;
	}
	if (c == '"' || c == '\'') {
		/* a string */
		c1 = c;
		do {
			c = getch();
			ADD(c);
			if (c == EOF)
				error(4, "End of file encountered within string\n");
			if (c == '\n')
				curline++;
		} while (c != c1);
		TERM();
		toklen = cnt;
		yylval.p = tokbuf;
		tok = 0x59;
		goto done;
	}
	/* an operator: compare with the table, one character after the other */
	j = 0;
	first = 1;
	tp = optab;
	for (;;) {
		if (tp->o_str[j] == 0)
			goto done;
	cmp:
		if (tp->o_str[j] == c) {
			if (tp->o_str[j + 1] != 0) {
				c = getch();
				ADD(c);
				j++;
				first = 0;
				goto cmp;
			}
			tok = tp->o_tok;
			goto done;
		}
		if (first == 0) {
			UNGET();
			j--;
			first++;
		}
		tp++;
	}
invalid:
	error(2, "Invalid token\n");
	while (c != ' ' && c != '\t' && c != ';' && c != '\n' && c != '\r' && c != EOF)
		c = getch();
	ungetch(c);
	goto ret;
unknown:
	error(2, "Unknown keyword\n");
	goto ret;
}

/* the next character of the source (stdin); with the option -^ it is echoed */
getch()
{
	register int c;

	c = getc(stdin);
	if (echoflag && c != EOF)
		putchar(c);
	return(c);
}

/* give a character back */
ungetch(c)
int c;
{
	if (c != EOF && ungetc(c, stdin) == EOF) {
		perror("scanner");
		done(-1);
	}
}
