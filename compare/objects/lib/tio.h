/* tio.h: the output of the small library of the test cases */
struct tio { int fd; int n; int flag; char *p; char buf[64]; };
extern struct tio tiob[];
#define TERR 1
#define TLINE 2
