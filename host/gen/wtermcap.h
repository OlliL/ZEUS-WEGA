/* wtermcap.h (host only): the termcap functions of the termlib of WEGA for fsepar (wtermcap.c) */
#define tgetent	w_tgetent
#define tgetnum	w_tgetnum
#define tgetflag	w_tgetflag
#define tgetstr	w_tgetstr
#define tnchktc	w_tnchktc
#define tnamatch	w_tnamatch
#define getenv	fse_getenv

int tgetent(char *bp, char *name);
int tnchktc(void);
int tnamatch(char *np);
int tgetnum(char *id);
int tgetflag(char *id);
char *tgetstr(char *id, char **area);
char *getenv(const char *name);
