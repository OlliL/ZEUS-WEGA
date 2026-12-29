/* sysc.c: a test of host/perf: many small system calls */
main()
{
	register n;

	for (n = 0; n < 5000; n++) {
		getpid();
		lseek(0, 0L, 1);
	}
	exit(0);
}
