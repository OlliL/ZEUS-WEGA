/* trace.c: ptrace (175 A7): the stops, the requests, the ends; the traced process is this program itself, after an exec */
#include <stdio.h>
#include <signal.h>

extern int errno;
int ptrace(), sptrace(), seg = sizeof(char *) == 4;

int word = 0x1234;
int got;
char *me;

catch(s) { got = s; signal(s, catch); }

pt(r, p, a, d) char *a;
{
	errno = 0;
	if (seg) return sptrace(r, p, a, d);
	return ptrace(r, p, a, d);
}


show(p, what) char *what;
{
	int st, w;
	w = wait(&st);
	printf("%s: %s %d, %d\n", what, w == p ? "child" : "?", st & 0377, st >> 8 & 0377);
	return st;
}

go(p, sig)
{
	errno = 0;
	if (seg) sptrace(7, p, 1L, sig); else ptrace(7, p, 1, sig);
}

start(a) char *a;
{
	int p;
	if ((p = fork()) == 0) {
		if (seg) sptrace(0, 0, 0L, 0); else ptrace(0, 0, 0, 0);
		execl(me, me, a, 0);
		printf("no exec\n");
		exit(1);
	}
	show(p, "exec");
	return p;
}

child(a) char *a;
{
	int st;			/* not a global: wait of slibc takes a pointer into segment 0 as none (KNOWLEDGE.md) */
	switch (*a) {
	case 'h':		/* a handler, an ignored signal, the default */
		signal(SIGUSR1, catch);
		signal(SIGUSR2, 1);
		kill(getpid(), SIGUSR1);
		printf("handler %d\n", got);
		got = 0;
		kill(getpid(), SIGUSR1);
		printf("without it %d\n", got);
		kill(getpid(), SIGUSR2);
		kill(getpid(), SIGTERM);
		printf("not reached\n");
		exit(9);
	case 'w':		/* the parent writes word */
		kill(getpid(), SIGUSR1);
		printf("word %x\n", word);
		exit(3);
	case 'p':
		signal(SIGUSR1, catch);
		pause();
		printf("pause over\n");
		if (fork() == 0) { kill(getpid(), SIGUSR2); printf("not reached\n"); }
		wait(&st);
		printf("its child: %d\n", st);
		exit(0);
	}
}

main(argc, argv) char **argv;
{
	int p, i, pc;

	setbuf(stdout, NULL);
	me = argv[0];
	if (argc > 1) child(argv[1]);

	p = start("w");
	printf("word %x errno %d\n", pt(2, p, &word, 0), errno);
	go(p, 0);
	show(p, "signal");
	pt(5, p, &word, 0x5678);
	printf("written %x errno %d\n", pt(2, p, &word, 0), errno);
	i = pt(2, p, seg ? (char *)0x55000000L : (char *)0xA000, 0);
	printf("outside %d errno %d\n", i, errno);
	i = pt(17, p, &word, 0);
	printf("no request %d errno %d\n", i, errno);
	errno = 0;
	i = ptrace(3, p, 464, 0);		/* u_state, its low word (UL_STATE of ulayout.h + 2; the user block lies at F400) */
	pc = ptrace(3, p, (i - 0xF400) + 38, 0);
	printf("registers at %x, errno %d\n", i - 0xF400, errno);
	ptrace(6, p, (i - 0xF400) + 38, pc);
	printf("write pc errno %d\n", errno);
	ptrace(6, p, 24, 0);
	printf("write uid errno %d\n", errno);
	errno = 0;
	for (i = 0; i < 3; i++) {	/* three single steps */
		if (seg) sptrace(9, p, 1L, 0); else ptrace(9, p, 1, 0);
		show(p, "step");
	}
	go(p, 0);
	show(p, "exit");
	pt(2, p, &word, 0);
	printf("gone errno %d\n", errno);

	p = start("h");
	go(p, 0);
	show(p, "USR1");
	go(p, SIGUSR1);
	show(p, "USR1 again");
	go(p, 0);
	show(p, "USR2, ignored");
	go(p, 0);
	show(p, "TERM");
	go(p, SIGTERM);
	show(p, "end");

	p = start("p");
	go(p, 0);
	sleep(1);
	pt(2, p, &word, 0);
	printf("running errno %d\n", errno);
	kill(p, SIGUSR1);
	show(p, "USR1");
	go(p, SIGUSR1);
	show(p, "its child has ended");
	p = start("w");
	if (seg) sptrace(8, p, 0L, 0); else ptrace(8, p, 0, 0);
	show(p, "killed");
	exit(0);
}
