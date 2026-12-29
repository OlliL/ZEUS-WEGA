/*
 * codesz file n: set the word s_codesz in the header of a linked s.out file. The ld of 1981 left 739 there (usr/games/wump,
 * arithmetic and adventure of ZEUS 3.21: the same value in all three), the later ones 0; nothing reads it. A host tool of the
 * build, run by $(RUN).
 */

main(argc, argv)
int argc;
char **argv;
{
	int fd, n;

	if (argc != 3 || (fd = open(argv[1], 1)) < 0)
		exit(1);
	n = atoi(argv[2]);
	lseek(fd, 20L, 0);
	exit(write(fd, &n, 2) != 2);
}
