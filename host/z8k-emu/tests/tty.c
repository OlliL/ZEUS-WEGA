/* the line discipline of the console (tty.c), with the typed text of tests/tty.in: canonical input with echo, erase, kill,
   the escape, end of file; CBREAK and RAW reads; the output modes; a mode seen by a child */
#include <stdio.h>
#include <sgtty.h>
#include <signal.h>
#include <termio.h>

int sig();
int got;

main()
{
	char b[80];
	struct sgttyb s, k;
	struct termio t;
	int n, i;

	write(1, "tab\tand nl\n", 11);
	for (i = 0; i < 4; i++) {
		n = read(0, b, 80);
		show("line", b, n);
	}
	n = read(0, b, 3);	/* a line in two reads */
	show("part", b, n);
	n = read(0, b, 80);
	show("rest", b, n);
	n = read(0, b, 80);
	show("eof", b, n);

	gtty(0, &s);
	k = s;
	s.sg_flags = (s.sg_flags | CBREAK) & ~ECHO;
	stty(0, &s);
	n = read(0, b, 80);
	show("cbreak", b, n);
	if (fork() == 0) {
		gtty(0, &s);
		printf("child: cbreak %d echo %d\n", (s.sg_flags & CBREAK) != 0, (s.sg_flags & ECHO) != 0);
		fflush(stdout);
		_exit(0);
	}
	wait(&n);
	signal(SIGINT, sig);
	n = read(0, b, 80);
	printf("interrupt %d, read %d\n", got, n);
	fflush(stdout);

	s.sg_flags = RAW;
	stty(0, &s);
	write(1, "raw\tnl\n", 7);
	for (i = 0; i < 3; i++) {
		n = read(0, b, 80);
		show("raw", b, n);
	}
	stty(0, &k);

	ioctl(0, TCGETA, &t);
	t.c_lflag &= ~ICANON;
	t.c_cc[VMIN] = 3;
	t.c_cc[VTIME] = 0;
	ioctl(0, TCSETA, &t);
	n = read(0, b, 80);
	show("min 3", b, n);
	t.c_cc[VMIN] = 0;
	t.c_oflag |= OLCUC;
	ioctl(0, TCSETA, &t);
	n = read(0, b, 80);
	show("min 0", b, n);
	stty(0, &k);
	i = open("/dev/tty", 2);
	write(i, "dev tty\n", 8);
	close(0);
	n = read(i, b, 80);	/* a copy of the terminal, fd 0 closed */
	show("after close", b, n);
	exit(0);
}

sig()
{
	got++;
}

show(s, b, n)
char *s, *b;
int n;
{
	int i;

	printf("%s %d:", s, n);
	for (i = 0; i < n; i++)
		if (b[i] < ' ' || b[i] == 0177)
			printf(" %o", b[i]);
		else
			printf(" %c", b[i]);
	printf("\n");
	fflush(stdout);
}
