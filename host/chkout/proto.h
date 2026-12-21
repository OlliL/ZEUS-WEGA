/* proto.h: the prototypes of chkout (host only: the port, host/HANDOFF_wega_disasm.md) */
#include <time.h>

#define basename chk_basename	/* host: not the basename of the host's libc */

int main(int argc, char **argv);
void doit(char *name, int rel, int lev);
void history(FILE *fp);
void getvers(char *s, int *rp, int *lp);
void summary(struct ver *vp);
void putline(FILE *in, FILE *out, struct ver *vp, char *line);
void wfprintf(FILE *fp, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
struct ver *readchk(FILE *fp, int rel, int lev);
void apply(FILE *in, FILE *out, struct ver *vp, char *line);
void nextcmd(FILE *in, struct ver *vp);
void copytext(FILE *in, FILE *out, struct ver *vp);
void getat(FILE *in, struct ver *vp, char *line);
char *setnames(char *name);
char *basename(char *s);
int notplain(char *name);
void freevers(struct ver *vp);
void keyword(FILE *out, int rel, int lev, char *line);

/* wtime.c: the clock and the ctime of WEGA */
long wega_time(void);
struct tm *wega_localtime(long t);
char *wega_ctime(long t);
