static char sccsid[] __attribute__((unused)) = "@[$]ztoc.1.c\t1.5 11/09/81 11:52:20 - 87wega3.2c.";
char copyright[] = "uimage 3.2,  Copyright 87wega3.2. 81 10 16";

/*
 * uimage: a zobj module of the PLZ code generator (t.out) to an a.out object (s.out format).
 * Written from the binary /usr/bin/uimage (no source known; the names are guesses), increment 170.
 *
 * Host version (increment 180): made from src/common/cmd/plz/uimage/ztoc.1.c by the port rules in
 * host/HANDOFF_wega_disasm.md. The words of the Z8000 are 16 bit, big endian: getw, putw, the relocation words, the
 * symbols (putsym), the segment table and the header are written byte by byte (put16, put32); the sizes and the
 * location counters are uint16_t, so that they wrap as there. Host only: the temporary files by mkstemp, fdslot for
 * every file descriptor of the host, the messages of fatal and error with their arguments.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

void addfd(int fd);
void flushall(void);
int mkf(char *name);
int bwrite(int fd, char *buf, int n);
int readn(int fd, char *buf, int n);
int getb(void);
int getw_(void);
void putw_(int fd, int w);
void putb(int fd, char c);
void ungetb(void);
void ungetw(void);
void putsym(int len, char *name, char type, long val, char segno);
void init(void);
void cleanup(void);
void fatal(char *s, ...);
void warning(char *s, ...);
void error(int n);
int eq(char *a, char *b);
int suffix(char *a, char *b);
int kind(char *s);
void readhdr(void);
void addrel(int sec, int off, int a, int b);
void addmod(void);
void putentry(void);
void setsects(void);
void process(void);
void writesegt(void);
void writehdr(void);
void copyto(unsigned n, int fd);
void args(int argc, char **argv);
void copyall(void);
void padsects(void);
static void put16(int fd, unsigned w);
static void put32(int fd, uint32_t v);

struct sect {			/* a section of the module while it is read */
	int	s_size;		/* its size */
	int	s_pc;		/* the location counter */
	int	s_fd;		/* the temporary file of its bytes */
	int	s_rfd;		/* the temporary file of its relocation words */
};

struct segtab {			/* an entry of the segment table */
	char	g_no, g_coff, g_doff, g_boff;
	uint16_t g_code, g_data, g_bss;
	int	g_atr;
	int32_t	g_unused;
};

struct header {			/* the s.out header */
	int	h_magic;
	int32_t	h_imsize;
	int32_t	h_bss;
	uint16_t h_segt;
	uint16_t h_syms;
	int32_t	h_entry;
	uint16_t h_flag;
	int32_t	h_unused;
};

struct rel {
	int	r_sec;
	int	r_off;
};

struct sym {			/* a symbol entry of the s.out file (14 bytes) */
	int32_t	y_val;
	char	y_type;
	char	y_seg;
	char	y_name[8];
};

char	*infile = (char *)-1;
char	*outfile = (char *)-1;
int	modsize = 0;		/* bytes of the module table */
int	nsyms = 0;		/* symbol entries of 14 bytes */
int	nsegref = 0;
uint16_t nmods = 0;
int	codesec = -1;
int	datasec = -1;
int	bsssec = -1;
int	linksec = -1;
int	minfosec = -1;
int	segflag = 0;
int	fshort = 0;
int	fsegm = 0;
int	foffs = 0;
int	skipb = 0;
int	skipw = 0;
int	stkmod = -1;
int	vflag = 0;
int	relmod = 0;
int	entryflag = 0;
int	nsect = 0;
int	nrel = 0;
#define NFD	1024		/* host: the original has 20, the file descriptors of WEGA */
int	fdslot[NFD];			/* -1 by init (main) */
int	nslot = 0;
static char inbuf[512];
static int inpos;
static int inlen;

int	dfd, drfd;
uint16_t datasize;
int	symfd;
char	bufs[10][512];
uint16_t minfosize;
int	outfd;
struct sect lsect;
char	namebuf[256];
struct sect csect;
int	bcnt[9];
struct sect bsect;
int	rfd, rrfd;
struct sect dsect;
uint16_t entry;
uint16_t bsssize;
int	modtab[200];
int	bfd, brfd;
struct segtab seg;
char	*progname;
int	tmpfd;
int	infd;
uint16_t linksize;
int	symsize;
int	cfd;
uint16_t codesize;
struct header hdr;
struct rel reltab[200];

void addfd(int fd)
{
	if (fd >= NFD)		/* host */
		error(52);
	fdslot[fd] = nslot++;
}

void flushall(void)
{
	register int i, s;

	for (i = 0; i < NFD; i++)
		if ((s = fdslot[i]) != -1) {
			ssize_t w = write(i, bufs[s], bcnt[s]);
			(void)w;
		}
}

int mkf(char *name)
{
	register char *p;
	register int fd;

	p = name;
	fd = mkstemp(p);	/* host: mktemp, creat and open of the original */
	if (fd == -1)
		error(52);
	addfd(fd);
	return(fd);
}

int bwrite(int fd, char *buf, int n)
{
	register int s = fdslot[fd];
	register char *p = buf;
	int cnt = n;

	while (n--) {
		bufs[s][bcnt[s]] = *p++;
		++bcnt[s];
		if (bcnt[s] == 512) {
			ssize_t w = write(fd, bufs[s], 512);
			(void)w;
			bcnt[s] = 0;
		}
	}
	return(cnt);
}

int readn(int fd, char *buf, int n)
{
	register char *p = buf;
	register int k = n;

	if (fd != infd)
		return(read(fd, p, n));
	while (k--)
		*p++ = getb();
	return(n);
}

int getb(void)
{
	if (inpos == inlen) {
		inlen = read(infd, inbuf, 512);
		inpos = 0;
	}
	return(inbuf[inpos++] & 0377);
}

int getw_(void)
{
	int w;	/* host: the word big endian, as the Z8000 reads it (0..65535: what follows takes 16 bits of it) */

	w = getb() << 8;
	w |= getb();
	return(w);
}

void putw_(int fd, int w)
{
	put16(fd, w);
}

/* host: a word and a long of the Z8000 into a file of bwrite, big endian */
static void put16(int fd, unsigned w)
{
	char b[2];

	b[0] = w >> 8;
	b[1] = w;
	bwrite(fd, b, 2);
}

static void put32(int fd, uint32_t v)
{
	put16(fd, v >> 16);
	put16(fd, v & 0xffff);
}

void putb(int fd, char c)
{
	c &= 0377;
	bwrite(fd, &c, 1);
}

void ungetb(void)
{
	if (inpos == 0)
		fatal("internal error - UB on empty buffer\n");
	inpos--;
}

void ungetw(void)
{
	if (inpos == 0 || inpos == 1)
		fatal("internal error - UW on empty buffer\n");
	inpos -= 2;
}

void putsym(int len, char *name, char type, long val, char segno)
{
	register int n;
	struct sym y;

	y.y_type = type;
	y.y_val = val;
	y.y_seg = segno;
	put32(symfd, y.y_val);	/* host: the first 6 bytes of the entry, big endian */
	bwrite(symfd, &y.y_type, 1);
	bwrite(symfd, &y.y_seg, 1);
	if (len > 8) {
		putb(symfd, (char)(++len | 0200));
		while (*name)
			putb(symfd, *name++);
		n = (len + 6) % 14;
		if (n != 0)
			n = 14 - n;
		while (n--)
			putb(symfd, 0);
	} else
		bwrite(symfd, name, 8);
	nsyms += (len + 6) / 14;
	if ((len + 6) % 14 != 0)
		nsyms++;
}

char	tnames[9][20] = {		/* host: writable for mkstemp */
	"/tmp/ttXXXXXX",
	"/tmp/trtXXXXXX",
	"/tmp/tdXXXXXX",
	"/tmp/trdXXXXXX",
	"/tmp/tmXXXXXX",
	"/tmp/trmXXXXXX",
	"/tmp/tbXXXXXX",
	"/tmp/trbXXXXXX",
	"/tmp/tsXXXXXX"
};

void init(void)
{
	umask(0);
	tmpfd = outfd;
	addfd(tmpfd);
	lseek(tmpfd, 24L, 0);
	lseek(tmpfd, segflag ? 48L : 16L, 1);
	cfd = mkf(tnames[1]);
	dfd = mkf(tnames[2]);
	drfd = mkf(tnames[3]);
	rfd = mkf(tnames[4]);
	rrfd = mkf(tnames[5]);
	bfd = mkf(tnames[6]);
	brfd = mkf(tnames[7]);
	symfd = mkf(tnames[8]);
}

void cleanup(void)
{
	register int i;

	for (i = 1; i < 9; i++)
		unlink(tnames[i]);
}

void fatal(char *s, ...)
{
	va_list ap;

	printf("%s: ", progname);
	va_start(ap, s);
	vprintf(s, ap);
	va_end(ap);
	putchar('\n');
	flushall();
	exit(1);
}

void warning(char *s, ...)
{
	va_list ap;

	printf("%s: ", progname);
	printf("warning ");
	va_start(ap, s);
	vprintf(s, ap);
	va_end(ap);
	putchar('\n');
}

void error(int n)
{
	printf("%s: error #%u: ", progname, n);
	switch (n) {
	case 20:
		printf("begin section expected\n");
		break;
	case 21:
		printf("module definition expected\n");
		break;
	case 22:
		printf("illegal section name\n");
		break;
	case 23:
		printf("segmented modules not supported\n");
		break;
	case 25:
		printf("invalid opcode encountered\n");
		break;
	case 26:
		printf("warning: symbol name truncated to 8 chars\n");
		return;
	case 27:
		printf("bad stuff after disp\n");
		break;
	case 28:
		printf("ldword expected after rel, reldata or relprog\n");
		break;
	case 29:
		printf("ldbyte expected in pairs\n");
		break;
	case 31:
		printf("section declared more than once\n");
		break;
	case 32:
		printf("only one data section permitted\n");
		break;
	case 34:
		printf("abs entrypt not permitted\n");
		break;
	case 36:
		printf("ldbyte, ldword, or ldlong expected after sequence\n");
		break;
	case 37:
		printf("locnt is only meaningful if it increases the pc\n");
		break;
	case 38:
		printf("abs locnt not permitted\n");
		break;
	case 39:
		printf("nop's not permitted\n");
		break;
	case 40:
		printf("secref is not unix compatible\n");
		break;
	case 41:
		printf("this secaddr is not unix compatible\n");
		break;
	case 42:
		printf("nonaligned zref's are not unix compatible\n");
		break;
	case 43:
		printf("lobyte and hibyte can only modify ldword\n");
		break;
	case 44:
		printf("short, segment and offset are not unix compatible\n");
		break;
	case 45:
		printf("rep is only supported for ldbyte, ldword, and ldlong\n");
		break;
	case 48:
		printf("mismatch between expected and actual section sizes\n");
		break;
	case 49:
		printf("mismatch in module reference table size\n");
		break;
	case 50:
		printf("end of file encountered before expected\n");
		break;
	case 51:
		printf("too many module definitions\n");
		break;
	case 52:
		printf("can't create file\n");
		break;
	default:
		printf("internal error\n");
		break;
	}
	flushall();
	exit(1);
}

int eq(char *a, char *b)
{
	while ((*a | 040) == (*b | 040)) {
		if (*a++ == 0)
			return(1);
		b++;
	}
	return(0);
}

int suffix(char *a, char *b)
{
	register char *q = b;

	while (*a++)
		;
	while (*q++)
		;
	while ((*--a | 040) == (*--q | 040))
		if (q == b)
			return(1);
	return(0);
}

int kind(char *s)
{
	if (eq(s, "code") || suffix(s, "_p"))
		return(1);
	if (eq(s, "data") || suffix(s, "_d"))
		return(2);
	if (eq(s, "bss") || eq(s, "_b"))
		return(3);
	if (eq(s, "LOCAL_STACK"))
		return(6);
	if (eq(s, "_linkage_info_table"))
		return(4);
	if (eq(s, "_module_info_table"))
		return(5);
	return(-1);
}

void readhdr(void)
{
	register int tag, len, size, n, x, y;
	int secno;

	secno = len = size = n = x = y = 0;
	tag = getb();
	switch (tag) {
	case 2:
		len = getb();
		size = getw_();
		readn(infd, namebuf, len - 2);
		if (vflag) {
			namebuf[len - 2] = 0;
			printf("module %s: size = %u (nonsegmented)\n", namebuf, size);
		}
		break;
	case 1:
		segflag = 1;
		len = getb();
		size = getw_();
		y = getw_();
		readn(infd, namebuf, len - 4);
		if (vflag) {
			namebuf[len - 2] = 0;
			printf("module %s: size = %u (segmented)\n", namebuf, size);
		}
		break;
	default:
		error(21);
		break;
	}
	tag = getb();
	if (tag != 12)
		fatal("no message tag\n");
	len = getb();
	y = getb();
	readn(infd, namebuf, len - 1);
	relmod = y == 0237 ? 1 : 0;
	for (tag = getb(); tag == 4; tag = getb()) {
		len = getb();
		n = getb();
		size = getw_();
		readn(infd, namebuf, len - 3);
		namebuf[len - 3] = 0;
		switch (kind(namebuf)) {
		case 1:
			if (codesec == -1) {
				codesize = size;
				codesec = secno++;
				nsect++;
			} else
				error(31);
			break;
		case 2:
			if (datasec == -1) {
				datasize = size;
				datasec = secno++;
				nsect++;
			} else
				error(31);
			break;
		case 3:
			if (bsssec == -1) {
				bsssize = size;
				bsssec = secno++;
				nsect++;
			} else
				error(31);
			break;
		case 6:
			nsect++;
			break;
		case 4:
			if (linksec == -1) {
				linksize = size;
				linksec = secno++;
				nsect++;
			} else
				error(31);
			break;
		case 5:
			if (minfosec == -1) {
				minfosize = size;
				minfosec = secno++;
			} else
				error(31);
			break;
		default:
			error(22);
			break;
		}
	}
	ungetb();
}

void addrel(int sec, int off, int a, int b)
{
	int addr = 0, type = 0;	/* host: error(54) ends the program */

	modsize += 6;
	if (sec == codesec) {
		addr = off;
		type = 2;
	} else if (sec == datasec) {
		addr = codesize + linksize + off;
		type = 4;
	} else if (sec == bsssec) {
		addr = codesize + linksize + datasize + off;
		type = 6;
	} else if (sec == 5) {
		addr = 0;
		type = modtab[off] << 4 | 8;
	} else
		error(54);
	if (nrel >= 200)
		error(51);
	reltab[nrel].r_sec = sec;
	reltab[nrel].r_off = off;
	nrel++;
	put16(rfd, addr);	/* host: the words big endian */
	put16(rfd, a);
	put16(rfd, b);
	put16(rrfd, type);
	type = 0;
	put16(rrfd, type);
	put16(rrfd, type);
}

void addmod(void)
{
	if (nmods < 200)
		modtab[nmods++] = nsyms;
	else
		error(55);
}

void putentry(void)
{
	struct sym y;
	char *name;

	if (entryflag) {
		name = "plzentry";
		y.y_type = '"';
		y.y_val = entry;
		putsym(8, name, y.y_type, y.y_val, 0);
	}
	symsize = nsyms * 14;
}

struct sect *sects[4] = { (struct sect *)-1, (struct sect *)-1, (struct sect *)-1, (struct sect *)-1 };

void setsects(void)
{
	csect.s_size = codesize;
	csect.s_pc = 0;
	csect.s_fd = tmpfd;
	csect.s_rfd = cfd;
	lsect.s_size = linksize;
	lsect.s_pc = 0;
	lsect.s_fd = tmpfd;
	lsect.s_rfd = cfd;
	dsect.s_size = datasize;
	dsect.s_pc = 0;
	dsect.s_fd = dfd;
	dsect.s_rfd = drfd;
	bsect.s_size = bsssize;
	bsect.s_pc = 0;
	bsect.s_fd = bfd;
	bsect.s_rfd = brfd;
	if (codesec != -1)
		sects[codesec] = &csect;
	if (datasec != -1)
		sects[datasec] = &dsect;
	if (linksec != -1)
		sects[linksec] = &lsect;
	if (bsssec != -1)
		sects[bsssec] = &bsect;
	if (segflag) {
		stkmod = nsyms;
#ifdef SHIPPED
		putsym(7, "_stkseg", (char)'`', 0L, (char)0);
#else
		putsym(7, "_stkseg", (char)'`', 0, 0);
#endif
	}
}

void process(void)
{
	static long sval;
	static char stype;
	static char sname[256];
	static int keep;
	static struct sect *cur;
	static int nsec = -1;
	static int osec = -1;
	static int op;
	static int t1;
	static int t2;
	static int a3;
	static int mod;
	static int w2;
	static int sec;
	static int styp2;
	static uint16_t loc;
	static uint16_t off;
	static uint16_t val;
	static int len;
	static int rbits;
	static int left;
	static uint16_t pc;
	static int disp;
	static int base;
	register int fd, rfd;
	int i, x = 0, v, xa, xb;	/* host: x set (the original keeps what its stack held: a secaddr of the linkage section, issue #568) */

	cur = (struct sect *)-1;
	rbits = 0;
	base = 0;
	disp = 0;
	keep = 0;
	pc = 0;
	left = fd = rfd = 0;
	(void) left;	/* host: counted below, never read (the original, issue #576) */
	while ((op = getb()) != 3) {
		switch (op) {
		case 32:
			val = getb();
			putb(fd, val);
			if (skipb)
				skipb = 0;
			else {
				putb(rfd, 0);
				pc++;
				left--;
			}
			break;
		case 33:
			if (pc & 1)
				fatal("ldword at odd address, locnt = %x\n", pc);
			val = getw_() + disp + base;
			putw_(fd, val);
			if (skipw)
				skipw = 0;
			else
				putw_(rfd, rbits);
			pc += 2;
			left -= 2;
			break;
		case 34:
			if (pc & 1)
				fatal(" ldlong at odd address. locnt = %x\n", pc);
			val = getw_() + disp + base;
			w2 = getw_();
			putw_(fd, val);
			putw_(fd, w2);
			putw_(rfd, rbits);
			putw_(rfd, rbits);
			pc += 4;
			left -= 4;
			break;
		case 66:
			sec = getb();
			keep = 1;
			if (sec == codesec) {
				rbits = segflag ? 3 : 2;
				base = 0;
			} else if (sec == linksec) {
				rbits = 2;
				base = codesize;
			} else if (sec == datasec) {
				rbits = segflag ? 0x105 : 4;
				base = segflag ? 0 : codesize + linksize;
			} else if (sec == bsssec) {
				rbits = segflag ? 0x207 : 6;
				if (modsize != minfosize)
					error(60);
				base = segflag ? 0 : codesize + linksize + datasize + modsize;
			} else
				fatal("bad section after rel\n");
			break;
		case 67:
			base = segflag ? 0 : codesize + linksize;
			rbits = segflag ? 0x105 : 4;
			keep = 1;
			break;
		case 68:
			base = 0;
			rbits = segflag ? 3 : 2;
			keep = 1;
			break;
		case 69:
			disp = getw_();
			keep = 1;
			break;
		case 8:
			sec = getb();
			off = getw_();
			entry = off;
			entryflag++;
			if (sec == linksec)
				entry += codesize;
			else if (sec != codesec)
				fatal("entry point not in code space\n");
			break;
		case 9:
			sec = getb();
			off = getw_();
			error(34);
			break;
		case 13:
		case 14:
			sec = getb();
			break;
		case 10:
		case 11:
			len = getb();
			readn(infd, namebuf, len);
			break;
		case 16:
			loc = getw_();
			while (pc < loc) {
				putb(fd, 0);
				putb(rfd, 0);
				left--;
				pc++;
			}
			break;
		case 17:
			loc = getw_();
			error(38);
			break;
		case 18:
			sec = getw_();
			off = getw_();
			a3 = getw_();
			w2 = getw_();
			addrel(sec, off, a3, w2);
			break;
		case 19:
			val = getw_();
			val = val * 6 + codesize + linksize + datasize;
			putw_(fd, val);
			putw_(rfd, 4);
			pc += 2;
			left -= 2;
			break;
		case 35:
			mod = getw_();
			if (segflag) {
				if (fshort) {
					rbits = modtab[mod] << 4 | 10;
					fsegm = 0;
					foffs = 0;
					fshort = 0;
				} else {
					if (fsegm == 0) {
						rbits = modtab[mod] << 4 | 9;
						putw_(fd, 0x8000);
						putw_(rfd, rbits);
						pc += 2;
						left -= 2;
					}
					if (foffs == 0) {
						rbits = modtab[mod] << 4 | 8;
						fsegm = 0;
					}
				}
			} else
				rbits = modtab[mod] << 4 | 8;
			if (foffs)
				foffs = 0;
			else {
				putw_(fd, disp);
				putw_(rfd, rbits);
				pc += 2;
				left -= 2;
			}
			break;
		case 36:
			sec = getb();
			if (segflag) {
				if (sec == codesec) {
					putw_(rfd, 0x13);
					putw_(fd, 0x8000);
				} else if (sec == datasec) {
					putw_(rfd, 0x115);
					putw_(fd, 0x8100);
				} else if (sec == bsssec) {
					putw_(rfd, 0x217);
					putw_(fd, 0x8200);
				}
				pc += 2;
				left += 2;
			} else
				error(40);
			break;
		case 37:
			sec = getb();
			v = val = getw_() + disp;
			if (sec == codesec) {
				x = 0;
				rbits = 2;
			} else if (sec == linksec) {
				rbits = 2;
				val = val + codesize;
			} else if (sec == datasec) {
				x = 0x100;
				rbits = 4;
				val = codesize + linksize + val;
			} else {
				x = 0x200;
				rbits = 6;
				val = codesize + datasize + linksize + val;
			}
			if (pc & 1)
				fatal("secaddr at odd address, locnt = %u\n", pc);
			if (segflag) {
				rbits = x | rbits | 1;
				if (fshort) {
					if (foffs) {
						putb(fd, (char)'\0');
						skipb = 1;
						foffs = 0;
						rbits = stkmod << 4 | 10;
					} else {
						putw_(fd, (v & 0377) | x);
						rbits = rbits | 040;
					}
					fshort = 0;
				} else {
					if (fsegm == 0) {
						if (foffs && sec == 2) {
							putw_(fd, v | 0x8000);
							putw_(rfd, stkmod << 4 | 9);
							putw_(rfd, stkmod << 4 | 8);
							skipw = 1;
						} else {
							putw_(fd, x | 0x8000);
							putw_(rfd, rbits | 020);
						}
						pc += 2;
						left -= 2;
					}
					if (foffs == 0) {
						rbits = rbits | 0;
						putw_(fd, v);
						fsegm = 0;
					}
				}
			} else
				putw_(fd, val);
			if (foffs)
				foffs = 0;
			else {
				putw_(rfd, rbits);
				left -= 2;
				pc += 2;
			}
			break;
		case 38:
			mod = getw_();
			nsegref++;
			if (pc & 1)
				error(42);
			val = modsize + codesize + datasize + linksize;
			putw_(fd, val);
			putw_(rfd, 4);
			putw_(fd, 0);
			putw_(rfd, 0);
			addrel(5, mod, 0, 0);
			pc += 4;
			left -= 4;
			break;
		case 64:
			val = getb();
			op = getb();
			switch (op) {
			case 32:
				xa = getb();
				for (i = val; i > 0; i--) {
					putb(fd, xa);
					putb(rfd, 0);
					left--;
					pc++;
				}
				break;
			case 33:
				xa = getw_();
				if (pc & 1)
					fatal("ldword at odd address, locnt = %u\n", pc);
				for (i = val; i > 0; i--) {
					putw_(fd, xa);
					putw_(rfd, 0);
					pc += 2;
					left -= 2;
				}
				break;
			case 34:
				xa = getw_();
				xb = getw_();
				for (i = val; i > 0; i--) {
					putw_(fd, xa);
					putw_(fd, xb);
					putw_(rfd, 0);
					pc += 4;
					left -= 4;
				}
				break;
			default:
				error(36);
				break;
			}
			break;
		case 65:
			val = getb();
			op = getb();
			switch (op) {
			case 32:
				for (i = val; i > 0; i--) {
					xa = getb();
					putb(fd, xa);
					putb(rfd, 0);
					left--;
					pc++;
				}
				break;
			case 33:
				for (i = val; i > 0; i--) {
					xa = getw_();
					putw_(fd, xa);
					putw_(rfd, 0);
					pc += 2;
					left -= 2;
				}
				break;
			case 34:
				for (i = val; i > 0; i--) {
					xa = getw_();
					putw_(fd, xa);
					xa = getw_();
					putw_(fd, xa);
					putw_(rfd, 0);
					pc += 4;
					left -= 4;
				}
				break;
			default:
				error(36);
				break;
			}
			break;
		case 70:
			rbits = 0;
			op = getb();
			if (op != 33)
				error(43);
			val = getw_();
			val = val & 0377;
			putb(fd, val);
			putb(rfd, 0);
			pc++;
			left--;
			break;
		case 71:
			op = getb();
			if (op != 33)
				error(43);
			val = getw_();
			val = (val & 0177400) >> 8;
			putb(fd, val);
			putb(rfd, 0);
			pc++;
			left--;
			break;
		case 5:
			len = getb();
			sec = getw_();
			off = getw_();
			t1 = getb();
			t2 = getw_();
			if (relmod) {
				val = sec;
				sec = reltab[val].r_sec;
				off = off + reltab[val].r_off;
			}
			val = len - 7;
			readn(infd, sname, val);
			sname[val] = 0;
			if (val < 8)
				for (i = val; i < 8; i++)
					sname[i] = 0;
			if (sec == codesec) {
				stype = '"';
				styp2 = 0;
				sval = off;
			} else if (sec == datasec) {
				stype = '#';
				styp2 = 1;
				sval = off + (segflag ? 0x1000000L : (long)(uint16_t)(codesize + linksize));
			} else if (sec == bsssec) {
				stype = '$';
				styp2 = 2;
				if (modsize != minfosize)
					error(60);
				sval = off + (segflag ? 0x2000000L : (long)(uint16_t)(codesize + linksize) + (long)(uint16_t)(datasize + modsize));
			} else
				fatal("bad section tag for global\n");
			putsym(val, sname, stype, sval, styp2);
			break;
		case 7:
			len = getb();
			t2 = getw_();
			val = len - 2;
			readn(infd, sname, val);
			sname[val] = 0;
			if (val < 8)
				for (i = val; i < 8; i++)
					sname[i] = 0;
			stype = ' ';
			sval = 0;
			addmod();
			putsym(val, sname, stype, sval, 0);
			break;
		case 15:
			nsec = getb();
			if (nsec == osec)
				break;
			if (cur != (struct sect *)-1)
				cur->s_pc = pc;
			cur = sects[nsec];
			osec = nsec;
			nsec = -1;
			pc = cur->s_pc;
			left = cur->s_size - pc;
			fd = cur->s_fd;
			rfd = cur->s_rfd;
			break;
		case 72:
			if (segflag)
				fshort = 1;
			else
				error(44);
			break;
		case 73:
			if (segflag)
				fsegm = 1;
			else
				error(44);
			break;
		case 74:
			if (segflag)
				foffs = 1;
			else
				error(44);
			break;
		case 0:
			error(39);
			break;
		default:
			error(25);
			break;
		}
		if (keep == 0) {
			rbits = 0;
			base = 0;
			disp = 0;
		} else
			keep = 0;
	}
	cur->s_pc = pc;
	(void)t1;	/* host: read from the module, not used */
	(void)t2;
}

/* host: an entry of the segment table, 16 bytes big endian */
static void putseg(void)
{
	unsigned char b[16];

	b[0] = seg.g_no; b[1] = seg.g_coff; b[2] = seg.g_doff; b[3] = seg.g_boff;
	b[4] = seg.g_code >> 8; b[5] = seg.g_code;
	b[6] = seg.g_data >> 8; b[7] = seg.g_data;
	b[8] = seg.g_bss >> 8; b[9] = seg.g_bss;
	b[10] = seg.g_atr >> 8; b[11] = seg.g_atr;
	b[12] = seg.g_unused >> 24; b[13] = seg.g_unused >> 16; b[14] = seg.g_unused >> 8; b[15] = seg.g_unused;
	if (write(outfd, b, 16) != 16)
		fatal("can't write %s\n", outfile);
}

void writesegt(void)
{
	lseek(outfd, 24L, 0);
	if (segflag == 0) {
		seg.g_no = 0;
		seg.g_coff = 0;
		seg.g_doff = 0;
		seg.g_boff = 0;
		seg.g_unused = 0;
		seg.g_data = datasize + modsize;
		seg.g_bss = bsssize;
		seg.g_code = codesize + linksize;
		seg.g_atr = 7;
		putseg();
	} else {
		seg.g_no = 0;
		seg.g_coff = 0;
		seg.g_doff = 0;
		seg.g_boff = 0;
		seg.g_unused = 0;
		seg.g_data = 0;
		seg.g_bss = 0;
		seg.g_code = codesize;
		seg.g_atr = 1;
		putseg();
		seg.g_no = 1;
		seg.g_coff = 0;
		seg.g_doff = 0;
		seg.g_boff = 0;
		seg.g_unused = 0;
		seg.g_data = datasize;
		seg.g_bss = 0;
		seg.g_code = 0;
		seg.g_atr = 2;
		putseg();
		seg.g_no = 2;
		seg.g_coff = 0;
		seg.g_doff = 0;
		seg.g_boff = 0;
		seg.g_unused = 0;
		seg.g_data = 0;
		seg.g_bss = bsssize;
		seg.g_code = 0;
		seg.g_atr = 4;
		putseg();
	}
}

void writehdr(void)
{
	hdr.h_magic = 0xE807;
	hdr.h_magic = segflag ? 0xE611 : 0xE707;
	hdr.h_imsize = (long)(uint16_t)(codesize + linksize) + (long)(uint16_t)(datasize + modsize);
	hdr.h_bss = (long)bsssize;
	hdr.h_segt = segflag ? 48 : 16;
	hdr.h_syms = symsize;
	hdr.h_entry = (long)entry;
	hdr.h_flag = 0;
	hdr.h_unused = 0;
	if (vflag) {
		printf(" image size: %6ld\n", (long)hdr.h_imsize);
		printf("   bss size: %6ld\n", (long)hdr.h_bss);
		printf("segtbl size: %6u\n", hdr.h_segt);
		printf("  syms size: %6u\n", hdr.h_syms);
		printf("entry point: %6ld\n", (long)hdr.h_entry);
	}
	lseek(outfd, 0L, 0);
	{	/* host: the header, 24 bytes big endian */
		unsigned char b[24];
		uint32_t v;

		b[0] = hdr.h_magic >> 8; b[1] = hdr.h_magic;
		v = hdr.h_imsize; b[2] = v >> 24; b[3] = v >> 16; b[4] = v >> 8; b[5] = v;
		v = hdr.h_bss; b[6] = v >> 24; b[7] = v >> 16; b[8] = v >> 8; b[9] = v;
		b[10] = hdr.h_segt >> 8; b[11] = hdr.h_segt;
		b[12] = hdr.h_syms >> 8; b[13] = hdr.h_syms;
		v = hdr.h_entry; b[14] = v >> 24; b[15] = v >> 16; b[16] = v >> 8; b[17] = v;
		b[18] = hdr.h_flag >> 8; b[19] = hdr.h_flag;
		v = hdr.h_unused; b[20] = v >> 24; b[21] = v >> 16; b[22] = v >> 8; b[23] = v;
		if (write(outfd, b, 24) != 24)
			fatal("can't write %s\n", outfile);
	}
}

void copyto(unsigned n, int fd)
{
	static char buf[512];
	register int k, rest;

	lseek(fd, 0L, 0);
	k = n >> 9;
	rest = n & 0777;
	while (k--) {
		ssize_t w = read(fd, buf, 512);
		w = write(outfd, buf, 512);
		(void)w;
	}
	{
		ssize_t w = read(fd, buf, rest);
		w = write(outfd, buf, rest);
		(void)w;
	}
}

void args(int argc, char **argv)
{
	register char **p;

	if (argc < 2) {
		printf("%s: usage %s infile [-o outfile]\n", *argv, *argv);
		exit(1);
	}
	for (p = argv + 1; p < argv + argc; p++) {
		switch (**p) {
		case '-':
			switch ((*p)[1]) {
			case 'v':
				vflag = 1;
				break;
			case 'o':
				p++;
				outfile = *p;
				break;
			default:
				fatal("illegal option\n");
				break;
			}
			break;
		default:
			infile = *p;
			break;
		}
	}
	if (infile == (char *)-1) {
		printf("%s: no input file specified\n", *argv);	/* host: the original has no argument for %s */
		exit(1);
	}
	if (outfile == (char *)-1)
		outfile = "a.out";
}

void copyall(void)
{
	lseek(outfd, (long)(uint16_t)(codesize + linksize) + 24, 0);
	lseek(outfd, segflag ? 48L : 16L, 1);
	copyto(datasize, dfd);
	copyto(modsize, rfd);
	copyto(codesize + linksize, cfd);
	copyto(datasize, drfd);
	copyto(modsize, rrfd);
	copyto(symsize, symfd);
}

void padsects(void)
{
	register int k, n, i, pc, fd, rfd;

	for (i = 0; i < 4; i++) {
		if (sects[i] != (struct sect *)-1) {
			fd = sects[i]->s_fd;
			rfd = sects[i]->s_rfd;
			pc = sects[i]->s_pc;
			n = sects[i]->s_size - pc;
			for (k = n; k > 0; k--) {
				putb(fd, 0);
				putb(rfd, 0);
				n--;
				pc++;
			}
			if (n == 0 && (pc & 1)) {
				putb(fd, 0);
				putb(rfd, 0);
			}
		}
	}
}

int main(int argc, char **argv)
{
	int i;

	for (i = 0; i < NFD; i++)	/* host */
		fdslot[i] = -1;
	if ((progname = strrchr(*argv, '/')) != 0)
		progname++;
	else
		progname = *argv;
	args(argc, argv);
	if (vflag)
		printf("%s %s\t%s -> %s\n", progname, "3.2", infile, outfile);
	if ((infd = open(infile, 0)) < 0)
		fatal("can't open %s\n", infile);
	if ((outfd = creat(outfile, 0644)) < 0)
		fatal("can't creat %s\n", outfile);
	close(outfd);
	outfd = open(outfile, 2);
	readhdr();
	init();
	setsects();
	process();
	padsects();
	putentry();
	flushall();
	writehdr();
	writesegt();
	copyall();
	cleanup();
	if (nmods == 0 && nsegref == 0)
		chmod(outfile, 0755);
	exit(0);
}
