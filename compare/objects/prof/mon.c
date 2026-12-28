/* mon.c: the profile: mon.out has { lowest address, highest address, number of counters }, the counters { address, long number }, the ticks by address */
#define NC 300
#define NT 700
extern char etext;
char *pnext;
struct { int lo, hi, n; char c[NC * 6]; int t[NT]; } pmon;
int _pbase();
static int size;
pstart() {
	unsigned lo, hi;
	lo = (unsigned)_pbase; hi = (unsigned)&etext; pmon.lo = lo; pmon.hi = hi; pmon.n = NC; pnext = pmon.c;
	size = (hi - lo + 7 >> 3) * 2;	/* a word for 8 bytes of the program: the scale 0x4000 */
	profil((char *)pmon.t, size, lo, 0x4000);
}
exit(n) int n; {
	int fd;
	_cleanup(); profil((char *)0, 0, 0, 0); pnext = 0;
	fd = creat("mon.out", 0666); write(fd, (char *)&pmon, sizeof pmon - NT * 2 + size); close(fd); _exit(n);
}
