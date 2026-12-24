char sccsstrings[] = "@[$]vhm.strings.c	1.1 07/27/82 14:10:18 - Zilog, Inc";

/* vhm.strings.c - the texts */

char *moretext[] = {
	"Play again? (y/c/n) ",
	"",
	"y: means yes, same",
	"   parameters",
	"c: means yes, change",
	"   parameters first",
	"n: means no"
};
char *insttext = "Instructions? (y/n)";
char *errtext = "Error in initialization, game terminated.";
char *wordtext = "Word: ";
char *guesstext = "Guess: ";
char *wrongtext = "Wrongs: ";
char *oldtext = "You already guessed that!";
char *dumbtext = "Dumb guess, try again.";
char *dictname = "/usr/dict/words";
char *helptext[] = {
	"The object of the game is ",
	"to guess the mystery word ",
	"before the figure on the  ",
	"gallows gets hung.  Each  ",
	"turn you will guess a     ",
	"letter, if it is in the   ",
	"word all instances of it  ",
	"will be filled in. If not,",
	"another piece of the      ",
	"figure will be drawn.  If ",
	"the figure gets completely",
	"drawn before you guess the",
	"word, you lose. Otherwise,",
	"you win.  Wrong guesses   ",
	"will be shown at the bot- ",
	"tom of this window and    ",
	"correct ones will be in   ",
	"the word.  Hit a carriage ",
	"return when you are ready ",
	"to continue. "
};
char *parmtext[] = {
	"Do you want to change the",
	"parameters of the game?",
	"Currently, they are:",
	"",
	"Word Length:    ",
	"Maximum Wrongs: ",
	"",
	"(y/n) "
};
char *sizetext[] = {
	"What size of word",
	"do you want? (3-15) "
};
char *maxtext[] = {
	"How many wrong guesses",
	"do you want? (1-11) "
};
char *losetext = "Sorry, you lose!";
char *wintext = "Congratulations, you win!";
