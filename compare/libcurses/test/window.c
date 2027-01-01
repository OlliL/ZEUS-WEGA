/* curses(3): what the functions leave in the windows; printed after endwin.
   case: libs: -lcurses -ltermlib
   case: env: TERM=tt
   case: env: TERMCAP=tt|mytt|my terminal:co#80:li#24:am:bs:cl=\E[H\E[J:cm=\E[%i%d;%dH:up=\E[A:so=\E[7m:se=\E[m:
   case: host: printf 'typed line\n12 word\n1 2 3 4 5 6 7\n8 nine\nq' > in
   case: stdin: in */
#include <curses.h>
WINDOW *w, *v, *s;
char *longname(), *strcpy();
extern char ttytype[];
char out[8000], *op = out;
int bad;

/* line y of a window without the blanks at its end */
line(n, p, y, want) char *n, *want; WINDOW *p; {
	char b[90];
	register int i;

	for (i = 0; i < p->_maxx && i < 89; i++) b[i] = p->_y[y][i] & 0177;
	while (i > 0 && b[i - 1] == ' ') i--;
	b[i] = 0;
	sprintf(op, "%s <%s>", n, b); op += strlen(op);
	if (strcmp(b, want)) { sprintf(op, " WRONG, not <%s>", want); op += strlen(op); bad++; }
	strcpy(op++, "\n");
}
num(n, x, want) char *n; {
	sprintf(op, "%s %d", n, x); op += strlen(op);
	if (x != want) { sprintf(op, " WRONG, not %d", want); op += strlen(op); bad++; }
	strcpy(op++, "\n");
}

main() {
	char b[80];
	int y, x, i, a[7];

	My_term = TRUE; Def_term = "tt"; initscr();	/* the output is no terminal: initscr takes Def_term */
	
	num("LINES", LINES, 24); num("COLS", COLS, 80);
	num("ttytype", strcmp(ttytype, "mytt"), 0);
	w = newwin(6, 20, 2, 3); num("newwin", w != 0 && w->_maxy == 6 && w->_maxx == 20 && w->_begy == 2 && w->_begx == 3, 1);
	mvwaddstr(w, 0, 0, "abcdef"); line("addstr", w, 0, "abcdef");
	wmove(w, 0, 2); winsch(w, 'X'); line("insch", w, 0, "abXcdef");
	wmove(w, 0, 0); wdelch(w); line("delch", w, 0, "bXcdef");
	for (i = 1; i < 6; i++) { wmove(w, i, 0); wprintw(w, "line %d", i); } line("printw", w, 5, "line 5");
	wmove(w, 2, 0); winsertln(w); line("insertln", w, 2, ""); line("behind it", w, 3, "line 2"); line("the last", w, 5, "line 4");
	wmove(w, 0, 0); wdeleteln(w); line("deleteln", w, 0, "line 1"); line("deleteln", w, 2, "line 2"); line("deleteln", w, 5, "");
	wmove(w, 2, 4); wclrtoeol(w); line("clrtoeol", w, 2, "line"); wmove(w, 3, 2); wclrtobot(w); line("clrtobot", w, 3, "li"); line("clrtobot", w, 4, "");
	mvwprintw(w, 4, 1, "%s-%d", "ab", 7); line("mvwprintw", w, 4, " ab-7");
	mvprintw(20, 0, "%d.%s", 5, "z"); line("mvprintw", stdscr, 20, "5.z");
	getyx(w, y, x); num("getyx y", y, 4); num("getyx x", x, 5);
	mvwaddstr(w, 0, 0, "tab\tx\ny"); line("tab", w, 0, "tab     x"); line("newline", w, 1, "y");
	wstandout(w); mvwaddch(w, 5, 0, 'S'); wstandend(w); num("standout", w->_y[5][0] & 0377, 'S' | _STANDOUT);
	v = newwin(3, 10, 2, 3); box(v, '|', '-'); line("box", v, 0, "|--------|"); line("box", v, 1, "|        |");
	mvwaddstr(v, 1, 2, "hi"); overlay(v, w); line("overlay", w, 1, "| hi     |");
	overwrite(v, w); line("overwrite", w, 1, "| hi     |");
	s = subwin(stdscr, 2, 10, 10, 10); waddstr(s, "sub"); line("subwin", stdscr, 10, "          sub"); num("mvwin", mvwin(v, 12, 30), OK); num("moved", v->_begy * 100 + v->_begx, 1230);
	scrollok(w, TRUE); scroll(w); line("scroll", w, 0, "| hi     |");
	touchwin(w); wrefresh(w); wrefresh(v); refresh();
	noecho(); wgetstr(stdscr, b); num("getstr", strcmp(b, "typed line"), 0);
	fflush(stdout);
	i = 0; b[0] = 0; num("scanw", scanw("%d %s", &i, b), 2); num("the number", i, 12); num("the word", strcmp(b, "word"), 0);
	for (i = 0; i < 7; i++) a[i] = 0;
	num("mvscanw", mvscanw(21, 0, "%d %d %d %d %d %d %d", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6]), 7); for (i = 0; i < 7; i++) num("a number", a[i], i + 1);
	num("mvwscanw", mvwscanw(w, 0, 0, "%d %s", &i, b), 2); num("the number", i, 8); num("the word", strcmp(b, "nine"), 0);
	num("getch", wgetch(stdscr), 'q');
	wmove(w, 0, 0); waddstr(w, "abcdefgh"); wrefresh(w); mvwaddch(w, 0, 0, 'X'); wmove(w, 0, 2); wdelch(w); num("delch marks the line to its end", w->_lastch[0], w->_maxx - 1);
	werase(w); line("erase", w, 0, ""); wclear(v); line("clear", v, 1, "");
	num("unctrl", strcmp(unctrl(1), "^A"), 0); num("unctrl", strcmp(unctrl('a' + 0200), "a"), 0);
	delwin(v); delwin(w); move(23, 0); refresh(); endwin();
	printf("\n%s", out); printf("result: %d wrong\n", bad);
	return 0;
}
