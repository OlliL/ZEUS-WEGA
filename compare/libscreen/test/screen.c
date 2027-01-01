/* screen(3): the cursor by words and characters, messages, the saved screen, help, colon; what stands in the window is printed after endwin
   case: libs: -lscreen -lcurses -ltermlib
   case: env: TERM=tt
   case: env: TERMCAP=tt|mytt|my terminal:co#80:li#24:am:bs:cl=\E[H\E[J:cm=\E[%i%d;%dH:up=\E[A:so=\E[7m:se=\E[m:
   case: host: printf 'help 1\nhelp 2\n' > helpfile; for i in 1 2 3; do for j in 0 1 2 3 4 5 6 7 8 9; do echo line $i$j; done; done > long; printf 'abkl\r?\r\rq\r?\r\006q?\r\r' > in
   case: stdin: in */
#include <curses.h>
#include <screen.h>
char out[6000], *op = out;
char *strcpy();
int bad;

str(n, b, want) char *n, *b, *want; {
	sprintf(op, "%s <%s>", n, b); op += strlen(op);
	if (strcmp(b, want)) { sprintf(op, " WRONG, not <%s>", want); op += strlen(op); bad++; }
	strcpy(op++, "\n");
}
num(n, x, want) char *n; {
	sprintf(op, "%s %d", n, x); op += strlen(op);
	if (x != want) { sprintf(op, " WRONG, not %d", want); op += strlen(op); bad++; }
	strcpy(op++, "\n");
}
line(n, y, want) char *n, *want; {
	char b[90];
	register int i;

	for (i = 0; i < 80; i++) b[i] = stdscr->_y[y][i] & 0177;
	while (i > 0 && b[i - 1] == ' ') i--;
	b[i] = 0; str(n, b, want);
}
at(n, y, x) char *n; { num(n, stdscr->_cury * 100 + stdscr->_curx, y * 100 + x); }

main() {
	char b[80];
	int i;
	char *malloc();
	FILE *f;

	My_term = TRUE; Def_term = "tt"; initscr();	/* the output is no terminal: initscr takes Def_term */
	 hilite = FALSE;
	mvaddstr(0, 0, "one two  three"); mvaddstr(1, 0, "four five"); mvaddstr(2, 0, "six");
	move(0, 0); forword(0, 2); at("forword", 0, 4); forword(0, 2); at("forword", 0, 9); forword(0, 2); at("forword, next line", 1, 0);
	getword(b); str("getword", b, "four"); backword(0, 2); at("backword", 0, 9); backword(0, 2); at("backword", 0, 4);
	forspace(0, 2); at("forspace", 0, 7); move(0, 5); backspace(0, 2); at("backspace", 0, 3);
	move(0, 79); right(0, 2); at("right", 1, 0); left(0, 2); at("left", 0, 79); move(0, 0); left(0, 2); at("left, the top", 2, 79); right(0, 2); at("right, the bottom", 0, 0);
	num("mvcursor", mvcursor(DOWN, 0, 2), TRUE); at("down", 1, 0); mvcursor(UP, 0, 2); at("up", 0, 0); mvcursor(FORWARD, 0, 2); at("forward", 0, 4); num("mvcursor x", mvcursor('x', 0, 2), FALSE);
	move(0, 3); highlight(TRUE); num("highlight", stdscr->_y[0][4] & 0377, 't' | 0200); highlight(FALSE); num("highlight off", stdscr->_y[0][4] & 0377, 't'); at("highlight stays", 0, 3);
	mesg("a message", (char *)0); line("mesg", 23, "a message"); mesg("file %s", "xyz"); line("mesg", 23, "file xyz"); at("mesg stays", 0, 3);
	num("savescrn", savescrn(), TRUE); erase(); line("erased", 0, ""); num("resscrn", resscrn(), TRUE); line("resscrn", 0, "one two  three"); line("resscrn", 2, "six");
	goraw(); num("getkey", getkey(), 'a'); num("getkey", getkey(), 'b'); num("getkey k", getkey(), UP); num("getkey l", getkey(), RIGHT); num("getkey CR", getkey(), '\r');
	move(1, 0); num("getkey ?", getkey(), HELP); num("help", help("helpfile"), 1); line("behind help", 0, "one two  three"); at("behind help", 1, 0);
	num("colon", colon(), 'q'); at("behind colon", 1, 0); line("colon", 23, "");
	num("getkey ?", getkey(), HELP); num("help, no file", help("nofile"), 0); line("help, no file", 23, "Cannot open nofile");
	f = fopen("long", "r"); pagefor(f, 0); fclose(f); line("the second page", 0, "line 33"); line("its end", 6, "line 39"); line("behind it", 7, "");
	f = fopen("long", "r"); pagefor(f, 3); fclose(f); line("a page from line 3", 3, "line 10"); line("its last line", 22, "line 29"); line("the prompt", 23, "Type ^f for next page");
	move(1, 3); while (malloc(4000)) ; while (malloc(100)) ; while (malloc(8)) ; scrnflg = 0;	/* no memory to save the screen: issue #23 */
	num("getkey ?", getkey(), HELP); num("help, no memory", help("helpfile"), 0); at("behind it", 1, 3);
	gonormal(); move(23, 0); refresh(); endwin();
	printf("\n%s", out); printf("result: %d wrong\n", bad);
	return 0;
}
