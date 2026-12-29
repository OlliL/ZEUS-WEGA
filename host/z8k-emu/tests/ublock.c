/* ublock.c: the user block that ptrace gives is that of the system's kernel (255 A2): the offsets of its own sys/user.h (checked by scc); the floating point
   registers of a new program (setregs of sys1.c: 1.0 on WEGA, 0 on ZEUS). Run on both roots: ublock.out, ublock.zeus.out */
#include <stdio.h>
#include <sys/param.h>
#ifndef NSIG
#include <signal.h>
#endif
#include <sys/dir.h>
#include <sys/state.h>
#include <sys/s.out.h>
#include <sys/mmu.h>
#include <sys/user.h>

extern int errno;
struct user us;
#define OFF(m) ((int)((char *)&us.m - (char *)&us))
#define MORE	(5 * (NOFILE - 20) + 4)	/* behind u_ofile, u_pofile, and the 2 words more of u_arg (issue #753) */
#define STATE	(362 + MORE)
#define SEGM	(544 + MORE)
#define FPST	(1246 + MORE)

main(argc, argv) char **argv;
{
	int p, st, regs, seg = sizeof(char *) == 4;

	setbuf(stdout, NULL);
	if (argc > 1) exit(3);
	if (seg && (OFF(u_state) != STATE || OFF(u_segmented) != SEGM || OFF(u_fpstate) != FPST))	/* the pointers of cc are too short */
		printf("not the offsets of user.h\n");
	if ((p = fork()) == 0) {
		ptrace(0, 0, 0, 0);
		execl(argv[0], argv[0], "x", 0);
		exit(1);
	}
	wait(&st);
	printf("stopped %d %d\n", st & 0377, st >> 8 & 0377);
	regs = ptrace(3, p, STATE + 2, 0) - (int)UBASE;
	printf("registers at the top less %d\n", USIZE * 256 - regs);
	printf("segmented %d\n", (ptrace(3, p, SEGM, 0) >> 8 & 0377) == seg);
	printf("fcw %x\n", ptrace(3, p, regs + 34, 0) & 0x1800);
	printf("f0 %x %x\n", ptrace(3, p, FPST, 0), ptrace(3, p, FPST + 2, 0));
	errno = 0;
	ptrace(3, p, USIZE * 256, 0);
	printf("behind it errno %d\n", errno);
	ptrace(8, p, 0, 0);
	wait(&st);
	exit(0);
}
