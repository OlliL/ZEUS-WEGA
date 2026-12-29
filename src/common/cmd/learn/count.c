static char sccsid[] = "@[$]count.c	1.1  07/26/82 15:57:19 - Zilog Inc";
main()
{
	int n;
	int start;
	int fd;	/* not used */
	long pos;
	int i;
	char buf[80];

	start = 10;
	for (n = start; n > 0; n--)
		printf("%2d\n", n);
	printf("  hello, ");
	if ((pos = lseek(5, 0L, 0)) < 0)
		printf("world\n");
	else {
		for (i = 0; i < 80; i++)
			if (read(5, &buf[i], 1) < 1)
				break;
		buf[i] = 0;
		printf("%s\n", buf);
	}
#ifdef SHIPPED
	exit(0);	/* the original ends with what printf leaves */
#endif
}
