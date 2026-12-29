/* ping.c: a test of host/perf: a character goes through two pipes there and back, 1000 times: pipes and changes of the process */
main()
{
	int a[2], b[2], st;
	register n;
	char c;

	pipe(a);
	pipe(b);
	if (fork() == 0) {
		for (n = 0; n < 1000; n++) {
			read(a[0], &c, 1);
			write(b[1], &c, 1);
		}
		_exit(0);
	}
	for (n = 0; n < 1000; n++) {
		write(a[1], &c, 1);
		read(b[0], &c, 1);
	}
	wait(&st);
	exit(0);
}
