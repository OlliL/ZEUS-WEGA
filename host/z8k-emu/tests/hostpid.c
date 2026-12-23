/* a process of the host that is no guest has a number, but no kill reaches it (tests/hostpid.machine: "pids"): the leader of the group is the
   timeout of run.sh, the caller of the emulator; a SIGTERM that reached it would end this program too. The signal is granted (kill.log) */
#include <stdio.h>
#include <signal.h>

main()
{
	int g;

	setbuf(stdout, (char *)0);
	g = getpgrp();
	printf("group %s\n", g > 0 && g != getpid() ? "of the host" : "wrong");
	printf("kill %d\n", kill(g, SIGTERM));
	sleep(1);
	printf("alive\n");
	exit(0);
}
