char sccsid[] = "@[$]vhm.c	1.2 07/27/82 14:04:14 - Zilog, Inc";

/*
 * vhm - visual hangman: the man is drawn on the screen
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */
#include "vhm.h"

/* a part of the man: its lines, the first line in the window */
struct part {
	unsigned lines;
	unsigned y;
	char *text[6];
};

char *authors[] = {
	"Author: Richard Rollins",
	"able assistance from John Lee"
};

struct part head = { 6, 0,
	"       _____",
	"      /     \\",
	"      |     |",
	"     (|     |)",
	"      |     |",
	"      \\_____/" };
struct part neck1 = { 2, 1,
	"        ~",
	"        O" };
struct part neck2 = { 2, 1,
	"          ~",
	"          O" };
struct part neck3 = { 1, 3,
	"         U" };
struct part collar = { 1, 4,
	"        ---" };
struct part body = { 5, 6,
	"    ----\\_/----",
	"   /     o     \\",
	"   \\/|   o   |\\/",
	"     |   o   |",
	"     |_______|" };
struct part larm = { 3, 8,
	"  /",
	" /_/",
	"/||<" };
struct part rarm = { 3, 8,
	"                \\",
	"               \\_\\",
	"               >||\\" };
struct part legs = { 5, 11,
	"     |   _   |",
	"     |  / \\  |",
	"     |  | |  |",
	"     |  | |  |",
	"     |__| |__|" };
struct part lshoe = { 2, 15,
	"  |\\@ __ ",
	"  |_____|" };
struct part rshoe = { 2, 15,
	"           __ @/|",
	"          |_____|" };
struct part loseman = { 6, 0,
	"       _____",
	"      / ~ ~ \\",
	"      | x x |",
	"     (|  u  |)",
	"      | --u |",
	"      \\_____/" };
struct part winman = { 6, 0,
	"       _____",
	"      / ~ ~ \\",
	"      | O O |",
	"     (|  U  |)",
	"      | \\_/ |",
	"      \\_____/" };

struct part *parts[12] = {
	&head, &neck1, &neck2, &neck3, &collar, &body,
	&larm, &rarm, &legs, &lshoe, &rshoe, 0
};

unsigned wordlen = 8;
unsigned maxwrong = 8;
unsigned toguess = 8;

unsigned good;
char disp[WORDLEN];
char mystery[WORDLEN];
char prev[26];
WINDOW *manwin;
long start;
WINDOW *win2;
long len;
unsigned nparts;
WINDOW *man;
int winner;
FILE *words;
unsigned todraw;
char ans[6];
int dead;
int again;
unsigned wrong;

char rdchar(), guess();

main()
{
	register unsigned i;
	int quit();

	signal(2, quit);
	initscr();
	leaveok(stdscr, TRUE);
	scrollok(stdscr, FALSE);
	nonl();
	noraw();
	crmode();
	manwin = newwin(LINES - 2, 48, 1, 1);
	scrollok(manwin, FALSE);
	win2 = newwin(LINES - 2, COLS - 52, 1, 51);
	scrollok(win2, FALSE);
	man = newwin(19, 19, 3, 10);
	scrollok(man, FALSE);
	init();
	border();
	instruct();
	params();
	do {
		newword();
		wrong = 0;
		good = 0;
		winner = 0;
		dead = 0;
		nparts = 0;
		todraw = 0;
		for (i = 0; i < 26; i++)
			prev[i] = 0;
		newgame();
		play();
		again = more();
	} while (again == 1);
	quit();
}

quit()
{
	signal(2, 1);
	if (!badinit) {
		erase();
		refresh();
	}
	mvcur(0, COLS - 1, LINES - 1, 0);
	fclose(words);
	endwin();
	exit(0);
}

/* another game? 1: yes, perhaps with other parameters */
more()
{
	register unsigned n, i, y;
	int col;

	for (y = 6, i = 0; i < 7; i++, y++) {
		wmove(win2, y, 1);
		waddstr(win2, moretext[i]);
	}
	col = strlen(moretext[0]) + 1;
	wmove(win2, 6, col);
	wrefresh(win2);
	col = strlen(moretext[0]) + 2;
	n = getreply(win2, 1, col);
	switch (ans[0]) {
	case 'c':
	case 'C':
		werase(win2);
		wrefresh(win2);
		werase(manwin);
		wrefresh(manwin);
		getparams();
		frame();
		return(1);
	case 'y':
	case 'Y':
	case '\n':
	case '\r':
		werase(win2);
		wrefresh(win2);
		werase(manwin);
		wrefresh(manwin);
		frame();
		return(1);
	case 'n':
	case 'N':
	default:
		return(0);
	}
}

play()
{
	register unsigned n;
	char c;

	while (!winner && !dead) {
		c = guess();
		if (n = check(c)) {
			showword();
			good += n;
			if (good >= toguess) {
				win();
				wrefresh(manwin);
				winner = 1;
			}
		} else {
			wrong++;
			showwrong(c);
			hang();
			if (wrong >= maxwrong) {
				lose();
				telword();
				dead = 1;
			}
		}
	}
}

/* a word of the wanted length, of small letters only, from a place by chance on */
newword()
{
	register int r;
	register long pos;
	register unsigned i, ok;
	char c;

	do {
		ok = 1;
		r = rand();
		pos = r % len;
		pos += start;
		fseek(words, pos, 0);
		i = 0;
		while (rdchar() != '\n')
			;
		while (i != wordlen) {
			i = 0;
			while (isupper(c = rdchar()))
				while (rdchar() != '\n')
					;
			if (c == EOF) {
				i = wordlen;
				ok = 0;
			} else
				do {
					if (!islower(c))	/* a's, A&M: ' cannot be guessed */
						i = WORDLEN;
					if (i < WORDLEN)
						mystery[i++] = c;
					c = rdchar();
				} while (c != '\n' && c != EOF);
		}
	} while (ok != 1);
}

/* as much of the man as belongs to the wrong guesses */
hang()
{
	todraw = wrong * 11 / maxwrong;
	while (nparts < todraw) {
		draw(parts[nparts]);
		nparts++;
	}
	wrefresh(manwin);
}

draw(p)
struct part *p;
{
	register unsigned y, i;

	werase(man);
	y = p->y;
	for (i = 0; i < p->lines; i++) {
		wmove(man, y, 0);
		waddstr(man, p->text[i]);
		y++;
	}
	overlay(man, manwin);
}

lose()
{
	draw(&loseman);
	overlay(manwin, man);
	wmove(win2, 4, 1);
	wclrtobot(win2);
	wmove(win2, 4, 1);
	waddstr(win2, losetext);
	wmove(man, 6, 0);
	winsertln(man);
	waddstr(man, "        | |");
	wmove(man, 6, 0);
	winsertln(man);
	waddstr(man, "        | |");
	overwrite(man, manwin);
	wrefresh(manwin);
}

win()
{
	wrong = maxwrong;
	hang();
	draw(&winman);
	overlay(manwin, man);
	wmove(win2, 4, 1);
	wclrtobot(win2);
	wmove(win2, 4, 1);
	waddstr(win2, wintext);
	wmove(man, 0, 0);
	winsertln(man);
	winsertln(man);
	overwrite(man, manwin);
	wrefresh(manwin);
}

/* a new letter */
char
guess()
{
	register unsigned x, y, n;
	char c;

	y = strlen(guesstext) + 1;
	x = 8;
	do {
		do
			n = getreply(win2, y, x);
		while (n == 0);
		c = ans[n - 1];
		if (isupper(c))
			c = c + 32;
	} while (used(c) || dumb(c));
	prev[wrong + good] = c;
	return(c);
}

used(c)
char c;
{
	register unsigned i, found;

	wmove(win2, 10, 1);
	wclrtoeol(win2);
	wrefresh(win2);
	found = 0;
	for (i = 0; i < 26 && !found; i++)
		if (prev[i] == c) {
			found = 1;
			wmove(win2, 10, 1);
			waddstr(win2, oldtext);
			wrefresh(win2);
		}
	return(found);
}

dumb(c)
char c;
{
	register unsigned bad;

	wmove(win2, 10, 1);
	wclrtoeol(win2);
	wrefresh(win2);
	bad = 0;
	if (!isalpha(c)) {
		bad = 1;
		wmove(win2, 10, 1);
		waddstr(win2, dumbtext);
		wrefresh(win2);
	}
	return(bad);
}

/* how often is c in the word? */
check(c)
char c;
{
	register unsigned i, n;

	for (i = 0, n = 0; i < wordlen; i++)
		if (mystery[i] == c) {
			n++;
			disp[i] = c;
		}
	return(n);
}

showword()
{
	register unsigned i;
	int col;

	col = strlen(wordtext) + 1;
	wmove(win2, 2, col);
	for (i = 0; i < wordlen; i++)
		waddch(win2, disp[i]);
	wrefresh(win2);
}

showwrong(c)
char c;
{
	wmove(win2, 16, (wrong - 1) * 2 + 1);
	waddch(win2, c);
	wrefresh(win2);
}

telword()
{
	register unsigned i;
	int col;

	col = strlen(wordtext) + 1;
	wmove(win2, 2, col);
	for (i = 0; i < wordlen; i++)
		waddch(win2, mystery[i]);
	wrefresh(win2);
}

/* an answer at y, x of the window w; its length */
/* the next character of the terminal; the game ends with the input */
readch(w)
WINDOW *w;
{
	register int c;

	if ((c = wgetch(w)) == EOF)
		quit();
	return(c);
}

/* the number in the answer of n characters, 0 when it is none */
number(n)
register unsigned n;
{
	register unsigned i;
	register int num;

	for (i = 0, num = 0; i < n; i++) {
		if (!isdigit(ans[i]))
			return(0);
		num = num * 10 + (ans[i] - '0');
	}
	return(num);
}

getreply(w, y, x)
WINDOW *w;
int y, x;
{
	register unsigned i;

	wmove(w, y, x);
	wrefresh(w);
	i = 0;
	ans[i] = readch(w);
	while (ans[i] != '\n' && ans[i] != '\r' && i < 5) {
		if (ans[i] == '\b') {
			if (i)
				i--;
			wrefresh(w);
			wmove(w, y, x + i);
			waddch(w, ' ');
			wmove(w, y, x + i);
			wrefresh(w);
		} else
			i++;
		ans[i] = readch(w);
	}
	wrefresh(w);
	wmove(w, y, x);
	wclrtoeol(w);
	wrefresh(w);
	return(i);
}

char
rdchar()
{
	char c;

	if (fread(&c, 1, 1, words) != 1)
		c = EOF;
	return(c);
}
