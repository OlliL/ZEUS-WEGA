main(argc, argv)
int argc; char *argv[];
{
	char *av[3];

#ifdef WEGA
	av[0] = "/z/games/adventure";
#else
	av[0] = "/usr/games/adventure";
#endif
	av[1] = argv[0];
	av[2] = 0;
	execv(av[0], av);
	write(2, "No adventure just now!\n", 23);
	exit(1);
}
