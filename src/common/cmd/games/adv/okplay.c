
main(argc, argv)
int argc; char *argv[];
{
	argv[argc] = 0;
	if (argc == 1)
		advmotd();
#ifdef WEGA
	execv("/z/games/lib/adventure", argv);
#else
	execv("/usr/games/lib/adventure", argv);
#endif
	write(2, "No adventure just now\n", 22);
	exit(1);
}

advmotd()
{
	char ch;
	int fd;

#ifdef WEGA
	fd = open("/z/games/lib/advmotd", 0);
#else
	fd = open("/usr/games/lib/advmotd", 0);
#endif
	if (fd < 0) return;
	while(read(fd,&ch,1) ==1) write(1,&ch,1);
	close(fd);
}
