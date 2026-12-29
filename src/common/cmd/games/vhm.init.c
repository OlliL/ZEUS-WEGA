char sccsinit[] = "@[$]vhm.init.c	1.3 07/27/82 14:12:28 - Zilog, Inc";

/* vhm.init.c - the screen, the list of words, the questions at the beginning */
#include "vhm.h"

int badinit = 0;
long unused;			/* 4 bytes nothing uses, the name is a guess */

border()
{
	register unsigned i, j;

	box(stdscr, '|', '-');
	for (i = 1; i < LINES - 1; i++) {
		move(i, 50);
		addch('|');
	}
	refresh();
	frame();
}

/* the gallows */
frame()
{
	register unsigned y, x;

	y = 0;
	for (x = 18; x <= 37; x++) {
		wmove(manwin, y, x);
		waddch(manwin, '_');
	}
	for (y = 1, x = 37; y <= 19; y++) {
		wmove(manwin, y, x);
		waddch(manwin, '|');
	}
	wmove(manwin, 1, 18);
	waddch(manwin, '|');
	wmove(manwin, 17, 30);
	waddstr(manwin, "-------");
	wmove(manwin, 18, 30);
	waddch(manwin, '|');
	wmove(manwin, 19, 18);
	waddstr(manwin, "--------------------");
	wrefresh(manwin);
}

instruct()
{
	register unsigned n;
	int col;

	wmove(win2, 1, 1);
	waddstr(win2, insttext);
	col = strlen(insttext) + 2;
	n = getreply(win2, 1, col);
	switch (ans[0]) {
	case 'y':
	case 'Y':
		help();
		break;
	case 'n':
	case 'N':
	default:
		werase(win2);
		wrefresh(win2);
	}
}

help()
{
	register unsigned y, i;
	char c;

	for (i = 0, y = 1; i < 20; i++, y++) {
		wmove(win2, y, 1);
		waddstr(win2, helptext[i]);
	}
	wrefresh(win2);
	noecho();
	c = wgetch(win2);
	while (c != '\n' && c != '\r')
		c = wgetch(win2);
	echo();
	werase(win2);
	wrefresh(win2);
}

/* the list of words: the capitals come first */
init()
{
	register int a;
	register long t;
	register long end;
	long time(), ftell(), search();

	if ((words = fopen(dictname, "r")) == NULL)
		fail();
	else {
		t = time(0);
		srand((int)t);
		fseek(words, 0L, 2);
		end = ftell(words);
		start = search(end);
		len = end - start;
	}
}

fail()
{
	wmove(manwin, 0, 1);
	waddstr(manwin, errtext);
	wrefresh(manwin);
	badinit = 1;
	quit();
}

long
search(end)
long end;
{
	register int a;
	register long low, mid, high;
	int done;

	low = 0;
	high = end;
	done = 0;
	do {
		mid = (low + high) / 2;
		fseek(words, mid, 0);
		while (rdchar() != '\n')
			mid++;
		mid++;
		if (mid == high)
			done = 1;
		if (!islower(rdchar()))
			low = mid;
		else
			high = mid;
	} while (!done);
	return(mid);
}

newgame()
{
	register unsigned i;
	int col;

	for (i = 0; i < wordlen; i++) {
		col = strlen(wordtext) + i + 1;
		wmove(win2, 2, col);
		disp[i] = '-';
		waddch(win2, '-');
	}
	wmove(win2, 2, 1);
	waddstr(win2, wordtext);
	wmove(win2, 8, 1);
	waddstr(win2, guesstext);
	wmove(win2, 15, 1);
	waddstr(win2, wrongtext);
	wrefresh(win2);
}

params()
{
	register unsigned i, n;
	int col;

	werase(win2);
	wrefresh(win2);
	for (i = 0; i < 8; i++) {
		wmove(win2, i + 1, 1);
		waddstr(win2, parmtext[i]);
	}
	i = 5;
	col = strlen(parmtext[i - 1]) + 1;
	wmove(win2, i, col);
	wprintw(win2, "%d", wordlen);
	i++;
	col = strlen(parmtext[i - 1]) + 1;
	wmove(win2, i, col);
	wprintw(win2, "%d", maxwrong);
	col = strlen(parmtext[7]) + 1;
	n = getreply(win2, 8, col);
	switch (ans[0]) {
	case 'y':
	case 'Y':
		getparams();
		break;
	default:
		werase(win2);
		wrefresh(win2);
	}
}

getparams()
{
	register unsigned n, j, i;
	int col;

	do {
		werase(win2);
		wrefresh(win2);
		for (i = 0; i < 2; i++) {
			wmove(win2, i + 1, 1);
			waddstr(win2, sizetext[i]);
		}
		wrefresh(win2);
		col = strlen(sizetext[1]) + 1;
		n = getreply(win2, 2, col);
		if (n)
			for (j = 0, wordlen = 0; j < n; j++)
				wordlen = wordlen * 10 + (ans[j] - '0');
	} while (wordlen < 3 || wordlen > 15);
	toguess = wordlen;
	do {
		werase(win2);
		wrefresh(win2);
		for (i = 0; i < 2; i++) {
			wmove(win2, i + 1, 1);
			waddstr(win2, maxtext[i]);
		}
		wrefresh(win2);
		col = strlen(maxtext[1]) + 1;
		n = getreply(win2, 2, col);
		if (n)
			for (j = 0, maxwrong = 0; j < n; j++)
				maxwrong = maxwrong * 10 + (ans[j] - '0');
	} while (maxwrong < 1 || maxwrong > 11);
	werase(win2);
	wrefresh(win2);
}
