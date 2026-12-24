/* vhm.h - visual hangman: what the modules share */
#include <curses.h>
#include <ctype.h>

#define WORDLEN	16

extern unsigned wordlen;	/* the length of the words */
extern unsigned maxwrong;	/* the wrong guesses allowed */
extern unsigned toguess;	/* the letters to be found */
extern int badinit;		/* no list of words */

extern unsigned good;		/* the letters found */
extern char disp[WORDLEN];	/* the word as far as it is known */
extern char mystery[WORDLEN];
extern char prev[26];
extern WINDOW *manwin;		/* the left half of the screen */
extern long start;		/* the first word in small letters */
extern WINDOW *win2;		/* the right half */
extern long len;		/* the length of the list from there on */
extern unsigned nparts;		/* the parts of the man that hang */
extern WINDOW *man;		/* a part, before it goes to the gallows */
extern int winner;
extern FILE *words;
extern unsigned todraw;
extern char ans[6];
extern int dead;
extern int again;
extern unsigned wrong;		/* the wrong guesses */

extern char *moretext[], *insttext, *errtext, *wordtext, *guesstext, *wrongtext;
extern char *oldtext, *dumbtext, *dictname, *helptext[], *parmtext[];
extern char *sizetext[], *maxtext[], *losetext, *wintext;
