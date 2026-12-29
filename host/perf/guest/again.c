/* again.c: a test of host/perf: again FILE N: reads the first 16 KB of FILE N times in blocks of 512; they are in the buffers after the first time */
char buf[512];

main(argc, argv)
char **argv;
{
	register i, n;
	int f;

	f = open(argv[1], 0);
	for (n = atoi(argv[2]); n > 0; n--) {
		lseek(f, 0L, 0);
		for (i = 0; i < 32; i++)
			read(f, buf, 512);
	}
	exit(0);
}
