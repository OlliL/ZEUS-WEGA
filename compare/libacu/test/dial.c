/* dial(3): a direct line, a number by the dialer, the errors. the last call is one without attr (issue #774)
   case: machine: user 0 0
   case: machine: console tty
   case: machine: line tty2 peer modem
   case: machine: line tty3 acu
   case: host: mkdir -p $Z8K_OVERLAY/usr/lib/uucp $Z8K_OVERLAY/usr/spool/uucp $Z8K_OVERLAY/usr/acu; printf 'DIR tty2 0 9600\nACU tty2 tty3 1200\nDIR tty9 0 300\n' > $Z8K_OVERLAY/usr/lib/uucp/L-devices
   case: host: printf 'r8|rm8:SC=\\002:EC=\\003:AB=\\004:TA=,:PA=;:LD=?:RC=C:RD=again:RW=1:RA=2:\n' > $Z8K_OVERLAY/usr/acu/acucap; printf 'PN=tty3\nTY=r8: the dialer\nMD=tty2.7: the line\n' > $Z8K_OVERLAY/usr/acu/acutype
   case: host: printf 'expect \\002\nexpect 5551\nexpect \\003\nsend C' > acu; printf 'expect hello\\r\nsend world\\r\n' > peer */
#include <stdio.h>
#include <dial.h>
extern int errno;
int getconfig(), get_acap(), bld_telno();
int (*need[])() = { getconfig, get_acap, bld_telno };	/* of libacu, for the dial of the libc, which is linked behind it */
int bad, noattr;

num(s, x, v) char *s; {
	printf("%s %d", s, x);
	if (x != v) { printf(" WRONG, not %d", v); bad++; }
	printf("\n");
	fflush(stdout);
}

CALL c;
struct termio tio;
int try(line, acu, telno, baud) char *line, *acu, *telno; {
	tio.c_iflag = tio.c_oflag = tio.c_lflag = tio.c_cflag = 0; tio.c_line = 0; tio.c_cc[4] = 1; tio.c_cc[5] = 0;
	c.attr = noattr ? 0 : &tio; c.baud = baud; c.speed = telno ? baud : 0; c.line = line; c.acu = acu; c.telno = telno; c.modem = 0;
	return dial(c);
}

#include <signal.h>
late() { printf("no answer from the line: WRONG\n"); fflush(stdout); undial(-1); exit(1); }

/* a call in debug mode, the answer of the dialer in the output (issue #588); one that a signal ends while the dialer is silent: it gets the abort string AB, in acu.log (issue #587) */
extern int _debug;
hit() { }
interrupted() {
	int fd, p, st;
	char l[200];
	FILE *f;

	/* the other lines of the output hold addresses */
	fflush(stderr); st = dup(2); close(2); creat("dbg", 0600);
	_debug = 1; fd = try((char *)0, (char *)0, "555-1", 1200); _debug = 0;
	fflush(stderr); close(2); dup(st); close(st);
	f = fopen("dbg", "r"); while (fgets(l, 200, f)) if (l[0] == '`') printf("%s", l); fclose(f); unlink("dbg");
	num("dial in debug mode", fd < 0 ? fd : 0, 0); if (fd > 2) undial(fd);
	signal(SIGTERM, hit); fflush(stdout);
	if ((p = fork()) == 0) { sleep(3); kill(getppid(), SIGTERM); _exit(0); }
	num("interrupted", try((char *)0, (char *)0, "777", 1200), D_HUNG);
	kill(p, SIGKILL); wait(&st);
}

talk(fd) {
	char b[20];
	int n;

	signal(SIGALRM, late); alarm(5);
	write(fd, "hello\r", 6);
	for (n = 0; n < 19 && read(fd, &b[n], 1) == 1 && b[n] != '\r'; n++) ;
	alarm(0);
	b[n] = 0;
	printf("answer <%s>\n", b);
	num("world", strcmp(b, "world"), 0);
}

main() {
	int fd;

	num("neither line nor number", try((char *)0, (char *)0, (char *)0, 300), DV_NT_K);
	num("unknown line", try("tty5", (char *)0, (char *)0, 300), DV_NT_K);
	num("unknown speed", try((char *)0, (char *)0, "5551", 2400), NO_BD_K);
	num("line that does not open", try("tty9", (char *)0, (char *)0, 0), L_PROB);
	num("lock gone", access("/usr/spool/uucp/LCK..tty9", 0), -1);
	fd = try((char *)0, (char *)0, "555-1", 1200); num("dial a number", fd < 0 ? fd : 0, 0);
	num("lock", access("/usr/spool/uucp/LCK..tty2", 0), 0);
	num("line is taken", try("tty2", (char *)0, (char *)0, 0), DV_NT_A);
	if (fd > 2) { talk(fd); undial(fd); }
	num("lock gone", access("/usr/spool/uucp/LCK..tty2", 0), -1);
	fd = try("tty2", (char *)0, (char *)0, 0); num("a direct line", fd < 0 ? fd : 0, 0); if (fd > 2) undial(fd);
	num("an unknown line after a known one", try("tty5", (char *)0, (char *)0, 300), DV_NT_K);
	interrupted();
	noattr = 1; fd = try("tty2", (char *)0, (char *)0, 0); num("no attr", fd < 0 ? fd : 0, 0); if (fd > 2) undial(fd);
	printf("result: %d wrong\n", bad);
	return 0;
}
