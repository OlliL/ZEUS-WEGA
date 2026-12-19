/* lp.c: the printer (175 A6; drv_lp.c): lp, rlp, the parameters, the last close */
#include <stdio.h>
#include <sgtty.h>

show(what) char *what;
{
	FILE *f = fopen("lpout", "r");
	int c;
	printf("%s: ", what);
	while ((c = getc(f)) != EOF)
		if (c == '\n') printf("\\n");
		else if (c < ' ') printf("^%c", c + '@');
		else putchar(c);
	printf("\n");
	fflush(stdout);
	fclose(f);
	close(creat("lpout", 0644));
}

main()
{
	int f, g, p;
	struct lparms l;

	close(creat("lpout", 0644));
	f = open("/dev/lp", 2);
	ioctl(f, SHOWLPR, &l);
	printf("%d %d %d read %d\n", l.lines, l.cols, l.indent, read(f, &l, 1));
	write(f, "a\tb\n", 4);
	close(f);
	show("tab, end");
	f = open("/dev/lp", 1);
	l.lines = 3; l.cols = 5; l.indent = 2;
	ioctl(f, SETLPR, &l);
	write(f, "1234567\n2\n3\n4\n", 14);
	close(f);
	f = open("/dev/lp", 1);
	ioctl(f, SHOWLPR, &l);
	printf("%d %d %d\n", l.lines, l.cols, l.indent);
	write(f, "\033x\n", 3);
	g = dup(f);
	close(f);
	fflush(stdout);
	if ((p = fork()) == 0) {
		write(g, "child\n", 6);
		exit(0);
	}
	wait(&p);
	write(g, "parent\n", 7);
	if (fork() == 0) exit(0);
	wait(&p);
	write(g, "!\n", 2);
	close(g);
	show("page, raw, processes");
	f = open("/dev/rlp", 1);
	write(f, "x\ty\n", 4);
	close(f);
	show("rlp");
	exit(0);
}
