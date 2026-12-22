#include <stdint.h>
/* lproto.h: the prototypes of lerror.c and msgbuf.c (host only: the port, host/HANDOFF_wega_disasm.md) */
enum boolean iscfile(char *name);
void tmpopen(void);
void hdrclose(void);
void lerror(char *message, int code);
void lwerror(int msgndx, intptr_t arg1, intptr_t arg2);
void luerror(int msgndx, intptr_t arg1);
void bufsource(int code, int msgndx, intptr_t arg1, intptr_t arg2);
void bufhdr(int code, char *filename, int msgndx, intptr_t arg1, intptr_t arg2);
void unbuffer(void);
void catchsig(void);
void onintr(int sig);
char *strip(char *s);
void uerror(char *s, ...) __attribute__((format(printf, 1, 2)));
void werror(char *s, ...) __attribute__((format(printf, 1, 2)));
char *ncopy(char *d, const char *s, int n);
