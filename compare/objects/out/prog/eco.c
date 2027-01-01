/* eco.c: its arguments, -n: no newline */
main(argc, argv) int argc; char **argv; {
	register int i, n;
	n = argc > 1 && strcmp(argv[1], "-n") == 0;
	for (i = 1 + n; i < argc; i++) { write(1, argv[i], strlen(argv[i])); if (i < argc - 1) write(1, " ", 1); }
	if (!n) write(1, "\n", 1);
	return 0;
}
