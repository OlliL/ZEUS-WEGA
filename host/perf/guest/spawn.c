/* spawn.c: a test of host/perf: spawn N PROGRAM: starts PROGRAM N times and waits for it; N forks only, without a PROGRAM */
main(argc, argv)
char **argv;
{
	register n, p;
	int st;

	for (n = atoi(argv[1]); n > 0; n--) {
		if ((p = fork()) == 0) {
			if (argc > 2)
				execl(argv[2], argv[2], 0);
			_exit(0);
		}
		while (wait(&st) != p)
			;
	}
	exit(0);
}
