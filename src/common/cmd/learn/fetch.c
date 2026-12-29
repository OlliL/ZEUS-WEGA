static char sccsid[] = "@[$]fetch.c	1.1  07/26/82 15:57:22 - Zilog Inc";
main()
{
	char c;
	int n;
	int fd;
	long pos;

	if ((fd = open("count.c", 2)) < 0)
		if ((fd = creat("count.c", 0640)) < 0) {
			printf("fetch: can't create count.c\n");
			exit(100);
		}
	if (write(fd, "main( )\n", 8) != 8)
		badw();
	if (write(fd, "{\n", 2) != 2)
		badw();
	if (write(fd, "\tint\tn;\n", 8) != 8)
		badw();
	if (write(fd, "\tint\tstart = 10;\n", 17) != 17)
		badw();
	if (write(fd, "\n", 1) != 1)
		badw();
	if (write(fd, "\tfor (n = start; n > 0; n--)\n", 29) != 29)
		badw();
	if (write(fd, "\t\tprintf(\"%2d\\n\", n);\n", 22) != 22)
		badw();
	if (write(fd, "\n", 1) != 1)
		badw();
	if (write(fd, "\tprintf(\"  hello, ", 18) != 18)
		badw();
	if ((pos = lseek(5, 0L, 0)) < 0) {
		if (write(fd, "world", 5) != 5)
			badw();
	} else {
		while ((n = read(5, &c, 1)) > 0)
			if (write(fd, &c, 1) != 1)
				badw();
	}
	if (write(fd, "\\n\");\n", 6) != 6)
		badw();
	if (write(fd, "}\n", 2) != 2)
		badw();
	close(fd);
	exit(0);
}

badw()
{
	printf("fetch: write error\n");
	exit(100);
}
