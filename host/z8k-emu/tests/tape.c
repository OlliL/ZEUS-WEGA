/* tape.c: the tapes of ZEUS 3.21 (255 A1): the cartridge ct (drv_tape.c, from ct.c and the firmware of its controller) and the streaming tape mt */
#include <stdio.h>
#include <sys/ioctl.h>

extern int errno, deverr;
char buf[2048];

res(what, r) char *what;
{
	printf("%s: %d", what, r);
	if (r < 0) printf(" errno %d deverr %d", errno, deverr);
	printf("\n");
	errno = deverr = 0;
	return r;
}

fill(c, n) { while (n > 0) buf[--n] = c; }

wr(f, c, n) { fill(c, n); return write(f, buf, n); }

rd(f, n)
{
	int r;
	buf[0] = '-';
	r = read(f, buf, n);
	printf("read %d: %d %c", n, r, buf[0]);
	if (r < 0) printf(" errno %d deverr %d", errno, deverr);
	printf("\n");
	errno = deverr = 0;
	return r;
}

main()
{
	int f, g, i;

	setbuf(stdout, NULL);
	/* the cartridge: two files with the device that does not rewind */
	f = open("/dev/nrct0", 1);
	res("write", wr(f, 'a', 512));
	res("write", wr(f, 'b', 1024));
	res("odd", wr(f, 'x', 101));
	res("open twice", open("/dev/rct0", 0));
	close(f);
	f = open("/dev/nrct0", 1);
	res("second file", wr(f, 'c', 512));
	close(f);
	f = open("/dev/rct0", 0);	/* it is loaded already: no rewind at the open */
	rd(f, 512);
	close(f);			/* this one rewinds */
	f = open("/dev/rct0", 0);
	rd(f, 512);
	rd(f, 512);			/* the rest of a record is lost */
	rd(f, 512);			/* the file mark */
	rd(f, 512);			/* the next file */
	res("back a file", ioctl(f, CTIOFR, 1));
	rd(f, 512);
	res("block 1 of", ioctl(f, CTIOSB, 1));
	rd(f, 1024);
	rd(f, 512);
	res("forward", ioctl(f, CTIOFF, 5));
	rd(f, 512);			/* nothing written there */
	close(f);
	g = open("/dev/ct0", 0);	/* the block device */
	rd(g, 100);
	rd(g, 512);
	close(g);
	/* the end of the tape: 3000 bytes a track, four tracks */
	f = open("/dev/rct0", 1);
	for (i = 0; wr(f, 'e', 1024) == 1024; i++) ;
	printf("records %d errno %d deverr %d\n", i, errno, deverr);
	close(f);
	f = open("/dev/rct0", 0);
	for (i = 0; read(f, buf, 1024) == 1024; i++) ;
	printf("again %d\n", i);
	close(f);
	/* the fork: the last close counts */
	f = open("/dev/rct0", 1);
	if (fork() == 0) { wr(f, 'f', 512); exit(0); }
	wait(&i);
	res("the parent", wr(f, 'g', 512));
	close(f);
	f = open("/dev/rct0", 0);
	rd(f, 512); rd(f, 512); rd(f, 512);
	close(f);
	unlink("rct1");
	mknod("rct1", 020666, 1 * 256 + 12);
	res("no tape", open("rct1", 0));

	/* the streaming tape */
	unlink("rmt0"); unlink("nrmt0");
	mknod("rmt0", 020666, 3 * 256 + 192);
	mknod("nrmt0", 020666, 3 * 256 + 128);
	f = open("rmt0", 1);
	res("mt write", wr(f, 'a', 1024));
	res("mt write", wr(f, 'b', 1024));
	close(f);
	f = open("rmt0", 0);
	rd(f, 512);
	res("records of 512", ioctl(f, MTIOBLKF, 512));
	rd(f, 1024);
	rd(f, 1024);			/* the file mark: it stays in front of it */
	rd(f, 1024);
	res("rewind", ioctl(f, MTIOSB, 0));
	res("rewind", ioctl(f, MTIORW, 0));
	close(f);
	f = open("rmt0", 1);
	for (i = 0; wr(f, 'e', 1024) == 1024; i++) ;
	printf("mt records %d errno %d deverr %d\n", i, errno, deverr);
	res("mt again", wr(f, 'e', 1024));
	close(f);
	res("no drive", open("nomt", 0));
	exit(0);
}
