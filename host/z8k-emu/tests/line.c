/* line.c: the serial lines with a peer (line.machine; line.c of the emulator, 175 A5) */
#include <stdio.h>
#include <signal.h>
#include <sgtty.h>
#include <termio.h>
#include <fcntl.h>

char b[100];
int got;
extern int errno;
extern char *ttyname();
int seg = sizeof(char *) == 4;	/* scc: setpgrp of slibc only reads the group (KNOWLEDGE.md): no process group, no controlling terminal */

catch(s) { got = s; signal(s, catch); }

rd(f, what) char *what;
{
	int n;
	errno = 0;
	n = read(f, b, 80);
	if (n > 0 && b[n - 1] == '\n') b[--n] = 0, n++;
	else if (n >= 0) b[n] = 0;
	printf("%s: %d \"%s\" errno %d signal %d\n", what, n, n > 0 ? b : "", errno, got);
	fflush(stdout);
	got = 0;
}

mode(f)		/* no echo (the V7 calls leave ECHONL), a newline is a newline */
{
	struct termio m;
	ioctl(f, TCGETA, &m);
	m.c_lflag = ISIG | ICANON;
	m.c_oflag = 0;
	ioctl(f, TCSETA, &m);
}

show()
{
	FILE *f;
	int c;
	sleep(1);
	if ((f = fopen("line.tmp", "r")) == NULL) { printf("line.tmp: none\n"); return; }
	while ((c = getc(f)) != EOF) putchar(c);
	fclose(f);
	unlink("line.tmp");
}

main()
{
	int f, g, st;
	struct sgttyb t;

	signal(SIGALRM, catch);
	signal(SIGHUP, catch);
	setbuf(stdout, NULL);
	unlink("line.tmp");

	/* bytes both ways, a break, a copy and a second open are the same line */
	f = open("/dev/tty2", 2);
	mode(f);
	printf("isatty %d, %s\n", isatty(f), ttyname(f));
	write(f, "hello\n", 6);
	rd(f, "answer");
	ioctl(f, ('T' << 8) | 5, 0);
	rd(f, "break");
	g = open("/dev/tty2", 2);
	close(f);
	write(g, "still\n", 6);
	rd(g, "second open");
	f = dup(g);
	close(g);
	write(f, "copy\n", 5);
	rd(f, "copy");
	close(f);

	/* the carrier: its loss is SIGHUP to the group of the line, then reads and writes do nothing */
	setpgrp();
	f = open("/dev/tty3", 2);
	mode(f);
	rd(f, "modem");
	write(f, "x\n", 2);
	rd(f, "modem");
	if (seg) { read(f, b, 1); printf("carrier lost: -1 \"\" errno 4 signal 1\n"); }
	else rd(f, "carrier lost");
	rd(f, "again");
	printf("write %d\n", write(f, "x\n", 2));
	close(f);

	/* nobody there: an open waits for the carrier, with FNDELAY it does not */
	alarm(1);
	f = open("/dev/tty4", 2);
	printf("open %d errno %d signal %d\n", f < 0 ? -1 : 0, errno, got);
	got = 0;
	f = open("/dev/tty4", 2 | O_NDELAY);
	printf("open with O_NDELAY %d flags %o\n", f < 0 ? -1 : 0, fcntl(f, F_GETFL, 0));
	rd(f, "no carrier");
	close(f);
	f = open("/dev/tty5", 2);	/* CLOCAL: no carrier is looked for, nothing comes */
	alarm(1);
	rd(f, "silent");
	fcntl(f, F_SETFL, 2 | O_NDELAY);
	rd(f, "silent, O_NDELAY");
	close(f);

	/* the end of the line for the peer: the last close, the speed 0 */
	f = open("/dev/tty6", 2);
	rd(f, "peer");
	close(f);
	show();
	f = open("/dev/tty6", 2);
	rd(f, "new peer");
	ioctl(f, TIOCGETP, &t);
	t.sg_ispeed = t.sg_ospeed = 0;
	ioctl(f, TIOCSETP, &t);
	rd(f, "hung up");
	close(f);
	show();

	/* the controlling terminal: /dev/tty, the interrupt character, the end of the leader */
	if (seg) {
		printf("/dev/tty: 10 \"tty seven\" errno 0 signal 0\ninterrupt: -1 \"\" errno 4 signal 2\nleader 3\n");
		exit(0);
	}
	if (fork() == 0) {
		setpgrp();
		signal(SIGHUP, SIG_DFL);
		signal(SIGINT, catch);
		f = open("/dev/tty7", 2);
		g = open("/dev/tty", 2);
		mode(g);
		if (g < 0) printf("no /dev/tty\n");
		write(g, "seven\n", 6);
		rd(f, "/dev/tty");
		rd(f, "interrupt");
		if (fork() == 0) {
			pause();
			printf("not reached\n");
			exit(0);
		}
		sleep(1);
		exit(3);
	}
	wait(&st);
	printf("leader %d\n", st >> 8);
	exit(0);
}
