#define NLINE 100
struct op { char c, lev; long (*f)(); };
extern long vars[], add(), sub(), mul(), dvd(); extern int errors, trace;
