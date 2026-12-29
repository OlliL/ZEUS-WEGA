/* process groups by the numbers of "pids" (tests/pgrp.machine): kill(-GROUP) and kill(0) reach the processes of the group and nobody else; the
   waits are 20 times as fast ("pace 20 2": a sleep of 10 seconds, an alarm over a read of 2); dup2 over the descriptor of an open directory: the file is
   read, not the directory. setpgrp of slibc.a makes no group (it calls getpgrp: KNOWLEDGE.md): there the leader passes the signal on */
#include <stdio.h>
#include <signal.h>

int hit;
caught() { signal(SIGTERM, caught); hit++; }
timeout() { hit = 100; }

child(n)
{
	int i;
	hit = 0;
	signal(SIGTERM, caught);
	while (!hit) sleep(1);
	exit(n);
}

main()
{
	int p, q, r, c, g, st, i, fd, pv[2];
	long t0, t1, time();
	char b[16];

	setbuf(stdout, (char *)0);
	if ((p = fork()) == 0) {	/* a group of two */
		setpgrp();
		if ((c = fork()) == 0) child(0);
		hit = 0;
		signal(SIGTERM, caught);
		while (!hit) sleep(1);
		if (getpgrp() != getpid()) kill(c, SIGTERM);
		wait(&st);
		sleep(5);	/* the line of the parent first */
		printf("group: its child ended, status %x\n", st);
		exit(5);
	}
	g = sizeof(char *) == 2 ? -p : p;
	if ((q = fork()) == 0) child(6);	/* in the group of the step */
	sleep(5);
	printf("kill -group %d\n", kill(g, SIGTERM));
	r = wait(&st);
	printf("first %s status %d\n", r == p ? "the leader" : "another", st >> 8 & 0377);
	printf("kill -group again %d\n", g < 0 ? kill(g, SIGTERM) : -1);
	printf("the other %d\n", kill(q, SIGTERM));
	r = wait(&st);
	printf("then %s status %d\n", r == q ? "the other" : "another", st >> 8 & 0377);
	pipe(pv);
	signal(SIGALRM, timeout);
	hit = 0;
	alarm(2);
	i = read(pv[0], b, 1);
	printf("read %d hit %d, alarm left %d\n", i, hit, alarm(0));
	alarm(100);
	i = alarm(0);
	printf("alarm %s\n", i > 90 && i <= 100 ? "as set" : "wrong");
	fd = open("/usr", 0);
	write(pv[1], "pipe text", 9);
	dup2(pv[0], fd);
	i = read(fd, b, 9);
	b[9] = 0;
	printf("dup2 %d %s\n", i, b);
	exit(0);
}
