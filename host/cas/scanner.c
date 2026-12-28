/*
 * scanner - the lexical analyser
 *
 * yylex() collects the text of a token in tokbuf (at most TOKMAX characters; what
 * does not fit is counted in toolong) and returns the token number; the value
 * is left in yylval. Characters that were read too far are given back with
 * ungetc. The end of the file ends the last line too.
 */
#include <ctype.h>
#include "cas.h"
#include "parser.h"

/* the operators: the longest match wins by their order in the table */
static const struct optab {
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

static int lasttok;			/* the token before */

static void ungetch(int c);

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

int
yylex(void)
{
	int tok, cnt, idx, j, toolong, first;
	char *bp;
	struct pst *sym;
	struct sym *p, *q;
	const struct optab *tp;
	int c, c1, c2;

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
		case '*':
			for (;;) {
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
				ungetch(c2);
			}
			goto again;
		case '/':
			do
				c = getch();
			while (c != '\n' && c != '\r' && c != EOF);
			break;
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
		idx = stlook(tokbuf, 0);
		if (idx == 0) {
			yylval.p = tokbuf;
			tok = 0x57;
			goto done;
		}
		p = stabp(idx);
		if (p->s_type == 3)
			goto alias;
		if (isdef(idx) == 0)
			goto symidx;
		goto value;
	alias:
		q = itabp(p->s_8);
		sym = &pst[q->s_2];
	found:
		yylval.pp = sym;
		tok = sym->p_tok;
		goto done;
	value:
		yylval.l = symval(idx);
		tok = 0x56;
		goto done;
	symidx:
		yylval.i = idx;
		tok = 0x25;
		goto done;
	}
	if (c == '~') {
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
		idx = stlook(tokbuf, 6);
		if (idx == 0) {
			yylval.p = tokbuf;
			tok = 0x58;
			goto done;
		}
		p = stabp(idx);
		if (p->s_type == 3)
			goto alias;
		if (isdef(idx) == 0)
			goto symidx;
		goto value;
	}
	if (c == '.') {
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
		goto done;
	}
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
			tok = 0x56;
			goto done;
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
			tok = 0x56;
			goto done;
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
			tok = 0x56;
			goto done;
		default:
			goto done;
		}
	}
	if (DIGIT(c)) {
		do {
			c = getch();
			ADD(c);
		} while (DIGIT(c));
		if (c != '.' && c != 'e' && c != 'E') {
			UNGET();
			TERM();
			yylval.l = xtol(tokbuf, 10);
			tok = 0x56;
			goto done;
		}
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
		if (!DIGIT(c)) {
			tok = 0x23;
			goto done;
		}
		do {
			c = getch();
			ADD(c);
		} while (DIGIT(c));
		UNGET();
		TERM();
		goto done;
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
done:
	if (tok == 0x23) {
		error(2, "Invalid token\n");
		while (c != ' ' && c != '\t' && c != ';' && c != '\n' && c != '\r' && c != EOF)
			c = getch();
		ungetch(c);
		lasttok = tok;
		return (tok);
	}
	if (tok == 0x24) {
		error(2, "Unknown keyword\n");
		lasttok = tok;
		return (tok);
	}
	if (toolong)
		error(2, "Token too long\n");
	else if ((tok == 0x57 || tok == 0x58) && cnt > NAMEMAX)
		error(2, "Name too long\n");
	lasttok = tok;
	return (tok);
}

/* the next character of the source (stdin); with the option -^ it is echoed */
int
getch(void)
{
	int c;

	c = getc(stdin);
	if (echoflag && c != EOF)
		printf("%c", c);
	return (c);
}

/* give a character back */
static void
ungetch(int c)
{
	if (c != EOF && ungetc(c, stdin) == EOF) {
		perror("scanner");
		done(-1);
	}
}
