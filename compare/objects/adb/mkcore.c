/* mkcore.c: a core file: the block of the user (USIZE clicks, the registers at 0x600; with -DINET that of a kernel with the network), text and data, the stack. mkcore FILE TEXT DATA MAGIC. To be made by scc: the pointers of the kernel have 4 bytes */
#include <sys/param.h>
#include <sys/dir.h>
#include <sys/s.out.h>
#include <sys/mmu.h>
#include <sys/signal.h>
#include <sys/user.h>
char b[ctob(USIZE)]; char d[256];
main(argc, argv) char **argv; { struct user *u; int f, i, t, n, magic; unsigned *r;
	u = (struct user *)b; f = creat(argv[1], 0644); t = atoi(argv[2]); n = atoi(argv[3]);
	sscanf(argv[4], "%x", &magic);
	u->u_tsize = t; u->u_dsize = n; u->u_ssize = 2; u->u_exdata.s_exc.s_magic = magic;
	u->u_state = (int *)(UBASE + 0x600); u->u_ap = (int *)(UBASE + (int)((struct user *)0)->u_arg); r = (unsigned *)&b[0x600];
	for (i = 0; i < 20; i++) r[i] = i * 0x101; r[18] = 0; r[19] = 0x20; r[15] = 0xff00;
	write(f, b, sizeof b);
	for (i = 0; i < 256; i++) d[i] = i;
	for (i = 0; i < t + n + 2; i++) write(f, d, 256); exit(0); }
