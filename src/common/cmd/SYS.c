char sccsid[] = "@[$]SYS.c	1.1  07/23/82 21:57:36 - Zilog Inc";

/*
 * SYS - system calls for a program on the other end of the terminal line
 *
 * The other system sends a request, SYS makes the call and answers with the
 * result as *NUMBER*. A request is a character, the digit of the call, a
 * character, the arguments and a character; a number or a name ends with a
 * null character. Everything is echoed.
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */
#include <sgtty.h>

#define BLOCK	512

int fd = 0;			/* or the mode */
int count = 0;
int unused[4] = 0;
char *name = 0;
long offset = 0;

struct sgttyb tty;

long getnum(), lseek();
char *getname(), *ltoa(), getch(), request();

/* the number n in front of the null character of s */
char *
ltoa(s, n)
register char *s;
long n;
{
	register char *p;

	p = s;
	while (*p++)
		;
	p--;
	while (s <= --p) {
		*p = n % 10 + '0';
		n = n / 10;
	}
	return(s);
}

char
getch()
{
	char c;

	c = getchar();
	putchar(c);
	if (c == '\07F')
		bad();
	return(c);
}

digit(c)
char c;
{
	if (c < '0' || c > '9')
		bad();
}

answer(n)
long n;
{
	register char *p;
	static char digits[] = "         ";

	putchar('*');
	p = ltoa(digits, n);
	do
		putchar(*p);
	while (*p++);
	putchar('*');
}

long
getnum()
{
	long n;
	char c;

	n = 0;
	while ((c = getch()) > 0) {
		n *= 10;
		n += c - '0';
	}
	return(n);
}

char *
getname()
{
	int i;
	static char buf[64];

	i = 0;
	do
		buf[i] = getch();
	while (buf[i++]);
	return(buf);
}

char
request(p)
char *p;
{
	char c3, c1, c, c4;

	c1 = getch();
	c = getch();
	digit(c);
	c3 = getch();
	switch (c) {
	case '0':
	case '1':
		fd = getnum();
		count = getnum();
		break;
	case '2':
	case '3':
		name = getname();
	case '4':
		fd = getnum();
		break;
	case '5':
		fd = getnum();
		offset = getnum();
		count = getnum();
		break;
	default:
		bad();
	}
	c4 = getch();
	return(c);
}

setraw()
{
	gtty(1, &tty);
	tty.sg_flags |= RAW;
	tty.sg_flags &= ~ECHO;
	tty.sg_flags &= ~XTABS;
	tty.sg_flags &= ~CRMOD;
	stty(1, &tty);
}

bad()
{
	tty.sg_flags &= ~RAW;
	tty.sg_flags |= ECHO;
	tty.sg_flags |= XTABS;
	tty.sg_flags |= CRMOD;
	stty(1, &tty);
	exit(0);
}

puthex(c)
char c;
{
	putchar(c / 16 + '0');
	putchar(c % 16 + '0');
}

main()
{
	int i;
	long n;
	char c;
	char *p;
	static char buf[BLOCK];

	setraw();
	signal(2, bad);
	for (;;) {
		c = request();
		p = buf;
		switch (c) {
		case '1':
			if (count > BLOCK)
				answer(-1L);
			else {
				for (i = 0; i < count; i++) {
					*p = getchar();
					putchar(*p++);
				}
				n = write(fd, buf, count);
				answer(n);
			}
			break;
		case '0':
			if (count > BLOCK)
				answer(-1L);
			else {
				n = read(fd, buf, count);
				answer(n);
				for (i = 0; i < n; i++)
					puthex(*p++);
			}
			break;
		case '2':
			n = open(name, fd);
			answer(n);
			break;
		case '3':
			n = creat(name, fd);
			answer(n);
			break;
		case '4':
			n = close(fd);
			answer(n);
			break;
		case '5':
			n = lseek(fd, offset, count);
			answer(n);
			break;
		}
	}
}
