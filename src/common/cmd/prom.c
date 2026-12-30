char sccsid[] = "@[$]prom.c	1.3  07/24/82 02:35:29 - Zilog Inc";

/*
 * prom - send a file to a PROM programmer, in records of the Tektronix format
 *
 * No source is known: written from the binary of ZEUS 3.21. The second half is
 * that of LOAD (comm.d/LOAD.c), without the answers of the other side.
 */
#include <stdio.h>
#include <ctype.h>
#include <s.out.h>

long lowpos;			/* the places of the two in the file */
int swapped;			/* the bytes of the file are the other way round */
long highpos;
unsigned codend;
struct s_exec hdr;
int swap_flg;
int tfd;			/* the temporary file */
unsigned datend;
FILE *in;
unsigned code;
char *prog;
FILE *device;
int type;
struct segt seg;

char usage[] = "Usage: %s [-b] [-l <hex>] [-s <hex>] [-o <hex>] [-d <devname>] [-D] infile\n";
static struct s_exec ihdr;	/* of the file */
static struct s_exec ohdr;	/* of the temporary file */
static struct segt oseg;
static struct segt iseg;
static long pos = sizeof(struct s_exec);
static unsigned length = 0x800;	/* -l */
static unsigned start = 0;	/* -o; the part to send */
static unsigned end = 0x400;
static unsigned lowend = 0;	/* the code and the data, the lower one first */
static unsigned low = 0;
static unsigned highend = 0;
static unsigned high = 0;
static unsigned segno = 0;	/* -s */
static int dflag = 0;		/* -D */
static int bflag = 0;		/* -b */
static int odd = 0;		/* -b: the high bytes now */
static int copied = 0;		/* the part is in the temporary file */
static int found = 0;
static char *whole = " ";
static char *highbyte = "high byte";
static char *lowbyte = "low byte";
static char reply = 'y';
static char *temp = "/tmp/prmXXXXXX";
static char *devname = "/dev/tty";
static unsigned data = 0;
static int magics[] = {
	S_MAGIC1, S_MAGIC3, N_MAGIC1, N_MAGIC3, X_MAGIC1, X_MAGIC3
};

char *mktemp(), *basename();

main(argc, argv)
int argc;
char **argv;
{
	register char *p;
	register int i;
	register int any;
	int n;
	int fd;

	options(argc, argv);
	for (p = (char *)&ihdr, i = 0; i < sizeof(ihdr); i++)
		*p++ = getc(in);
	if ((i = magicno(ihdr.s_magic)) < 0) {
		swab(&ihdr, &ihdr, sizeof(ihdr));
		swapped++;
		if ((i = magicno(ihdr.s_magic)) < 0) {
			printf("File not executable \n");
			exit(1);
		}
	}
	ohdr.s_magic = ihdr.s_magic;
	ohdr.s_imsize = length;
	ohdr.s_bss = 0;
	ohdr.s_segt = sizeof(struct segt);
	ohdr.s_syms = 0;
	ohdr.s_entry = 0;
	ohdr.s_flag = SF_STRIP;
	oseg.sg_segno = segno;
	oseg.sg_coff = 0;
	oseg.sg_doff = 0;
	oseg.sg_boff = 0;
	oseg.sg_code = length;
	oseg.sg_data = 0;
	oseg.sg_bss = 0;
	oseg.sg_atr = SG_CODE|SG_BOUND;
	if (bflag)
		length *= 2;
	end = start + length - 1;
	n = ihdr.s_segt / sizeof(struct segt);
	while (n--) {
		p = (char *)&iseg;
		i = sizeof(iseg);
		any = 0;
		while (i--)
			any |= *p++ = getc(in);
		if (any == 0)
			continue;
		if (swapped)
			swapsegt(&iseg);
		if (iseg.sg_segno != segno)
			pos += iseg.sg_code + iseg.sg_data;
		else {
			found++;
			break;
		}
	}
	if (found == 0) {
		printf("Segment not found: %d\n", segno);
		fclose(in);
		exit(0x60);
	}
	pos += ihdr.s_segt;
	if (iseg.sg_code == 0 && iseg.sg_data == 0) {
		printf("no code or initialized data in segment %x\n", segno);
		fclose(in);
		exit(0x5f);
	}
	if (iseg.sg_atr & SG_OCODE)
		code = iseg.sg_coff << 8;
	codend = code + iseg.sg_code;
	if (iseg.sg_atr & SG_ODATA)
		data = iseg.sg_doff << 8;
	else if (dflag)
		data = 0;
	else
		data = codend;
	datend = data + iseg.sg_data;
	if (iseg.sg_code == 0 || ((ihdr.s_magic == N_MAGIC3 || ihdr.s_magic == X_MAGIC3 || ihdr.s_magic == S_MAGIC3) && dflag))
		code = codend = data;
	if (iseg.sg_data == 0 || ((ihdr.s_magic == N_MAGIC3 || ihdr.s_magic == X_MAGIC3 || ihdr.s_magic == S_MAGIC3) && !dflag))
		data = datend = codend;
	if (code <= data) {
		low = code;
		lowend = codend;
		high = data;
		highend = datend;
		lowpos = pos;
		highpos = pos + iseg.sg_code;
	} else {
		low = data;
		lowend = datend;
		high = code;
		highend = codend;
		lowpos = pos + iseg.sg_code;
		highpos = pos;
	}
	temp = mktemp(temp);
	fd = creat(temp, 0644);
	close(fd);
	if ((tfd = open(temp, 2)) == -1) {
		printf("Unable to open temporary load file\n");
		exit(0x61);
	}
	unlink(temp);
	if (swapped) {
		swapsegt(&oseg);
		swab(&ohdr, &ohdr, sizeof(ohdr));
	}
	if (write(tfd, &ohdr, sizeof(ohdr)) == sizeof(ohdr)
	    && write(tfd, &oseg, sizeof(oseg)) == sizeof(oseg))
		swapped = swapped;
	else {
		printf("Error in writing to temporary load file\n");
		exit(0x62);
	}
	while (reply != 'q') {
		printf(" Ready: segment %x  start %x  end %x ", segno, start, end);
		printf(" %s ? (y/r/s/q)", bflag ? (odd ? highbyte : lowbyte) : whole);
		if ((n = getchar()) != '\n' && n != EOF)
			while ((i = getchar()) != '\n' && i != EOF)
				;
		reply = n == EOF ? 'q' : n;
		switch (reply) {
		case 'y':
		case 'r':
			if (!copied)
				copy();
			send();
			if (reply == 'r')
				break;
		case 's':
			next();
			if (skip()) {
				printf("End of file\n");
				reply = 'q';
			}
			if (bflag)
				odd = ~odd;
			copied = 0;
			break;
		case 'q':
			break;
		default:
			printf("\noption not valid\n");
		}
	}
	fclose(in);
	close(tfd);
	exit(0);
}

/* the next part of the length of the PROM */
next()
{
	if (!bflag || odd) {
		start = ++end;
		if (0xffff - length < end)
			end = 0xffff;
		else
			end = length - 1 + end;
	}
}

/* go on to a part with code; 1 at the end */
skip()
{
	int eof;

	eof = 0;
	if (start < low && end < low) {
		printf("no code in this space\n");
		for (;;) {
			if (start >= low || end >= low)
				break;
			next();
		}
	} else if (start > lowend) {
		if (start < high && end < high) {
			printf("no code in this space\n");
			for (;;) {
				if (start >= high || end >= high)
					break;
				next();
			}
		} else if (start >= highend)
			eof++;
	}
	return(eof);
}

/* the part start to end into the temporary file */
copy()
{
	unsigned from, to;

	lseek(tfd, 0x28L, 0);
	fseek(in, lowpos, 0);
	from = start;
	to = end + 1;
	if (from < low) {
		fill(low - from);
		from = low;
	}
	if (from <= lowend) {
		fseek(in, lowpos + (from - low), 0);
		if (to > lowend) {
			move((long)(lowend - from));
			from = lowend;
		} else {
			move((long)(to - from));
			return;
		}
	}
	if (from < high) {
		fill(high - from);
		from = high;
	}
	if (to < high)
		return;
	fseek(in, highpos + (from - high), 0);
	if (from <= highend)
		if (to > highend) {
			move((long)(highend - from));
			fill(to - highend);
		} else {
			move((long)(to - from));
			return;
		}
	copied = 1;
}

static char blank = 0377;

fill(n)
int n;
{
	while (n--)
		write(tfd, &blank, 1);
}

/* n bytes of the file; -b: every second one */
move(n)
long n;
{
	char c;

	if (bflag && !odd) {
		n--;
		getc(in);
	}
	while (n > 0) {
		n--;
		c = getc(in);
		write(tfd, &c, 1);
		if (bflag && n--)
			getc(in);
	}
}

send()
{
	if ((device = fopen(devname, "w")) == NULL) {
		printf("error in opening device %s\n", devname);
		exit(0x64);
	}
	load(tfd);
	fclose(device);
}

options(argc, argv)
int argc;
char **argv;
{
	char c;

	prog = basename(argv[0]);
	if (argc < 2) {
		printf(usage, prog);
		exit(0x61);
	}
	argv++;
	argc--;
	while (argc > 0) {
		if (**argv != '-')
			break;
		argc--;
		switch ((*argv)[1]) {
		case 's':
			if (hexarg(argv++[1], &segno) == 0) {
				printf("Option usage -s <hex value>\n");
				exit(0x5c);
			}
			if (segno > 0x80) {
				printf("Segment out of range: %x\n", segno);
				exit(0x60);
			}
			argc--;
			argv++;
			break;
		case 'o':
			if (hexarg(argv++[1], &start) == 0) {
				printf("Option usage -o <hex value>\n");
				exit(0x5c);
			}
			argc--;
			argv++;
			break;
		case 'l':
			if (hexarg(argv++[1], &length) == 0 || length == 0) {
				printf("Option usage -l <hex value>\n");
				exit(0x5c);
			}
			argc--;
			argv++;
			break;
		case 'b':
			bflag++;
			argv++;
			break;
		case 'D':
			dflag++;
			argv++;
			break;
		case 'd':
			argv++;
			devname = *argv;
			argc--;
			argv++;
			break;
		default:
			printf("%s invalid option\n", *argv);
			exit(0x5b);
		}
	}
	if (argc < 1) {
		printf("No input file specified\n");
		exit(0x63);
	}
	if ((in = fopen(*argv, "r")) == NULL) {
		printf("%s: input file not found: %s\n", prog, *argv);
		exit(0x63);
	}
	if (argc > 1) {
		printf("Argument not processed %s\n", argv[1]);
		exit(0x62);
	}
}

/* a hexadecimal number and nothing behind it; 0: none */
hexarg(s, n)
char *s;
unsigned *n;
{
	char c;

	if (s == NULL || !isxdigit(*s))
		return(0);
	return(sscanf(s, "%x%c", n, &c) == 1);
}

char *basename(s)
register char *s;
{
	register char *p;

	p = s;
	while (*p)
		if (*p++ == '/' && *p)
			s = p;
	return(s);
}

magicno(m)
int m;
{
	register int i;

	for (i = 0; i < sizeof(magics) / sizeof(magics[0]); i++)
		if (magics[i] == m)
			break;
	if (i >= sizeof(magics) / sizeof(magics[0]))
		return(-1);
	else
		return(i);
}

static char dbuf[30];
static char line[80];
static int lcnt;
static unsigned addr[3];
static unsigned cur;
static int magic;
static unsigned tsize;
static unsigned dsize;
static unsigned bsize;
static unsigned entry;

puthex(n, digits, base)
register unsigned n;
int digits, base;
{
	register int d;

	if (digits == 0)
		return;
	puthex(n / base, --digits, base);
	d = n % base;
	line[lcnt++] = (d < 10 ? '0' : 'A' - 10) + d;
}

error(fmt, arg)
register char *fmt;
register int arg;
{
	printf("9\r");
	printf(fmt, arg);
	exit(1);
}

cksum(a, n)
register unsigned a, n;
{
	int i, sum;

	sum = 0;
	for (i = 0; i <= 12; i += 4)
		sum += ((a >> i) & 017) + ((n >> i) & 017);
}

dsum(buf, n)
register char *buf;
int n;
{
	register int i, sum;

	sum = 0;
	for (i = 0; i < n; i++)
		sum += ((buf[i] << 0) & 017) + ((buf[i] >> 4) & 017);
	return(sum);
}

gettype(fd)
register int fd;
{
	switch (magic) {
	case N_MAGIC1:
	case N_MAGIC3:
		type = 0;
		break;
	case S_MAGIC1:
	case S_MAGIC3:
		type = 1;
		break;
	case X_MAGIC1:
		type = 2;
		break;
	case X_MAGIC3:
		type = 3;
		break;
	default:
		error("//not Z8000 pure object file\r", 0);
		break;
	}
	read(fd, &hdr, sizeof hdr);
	if (swap_flg)
		swab(&hdr, &hdr, sizeof hdr);
	switch (type) {
	case 2:
		if (hdr.s_flag & SF_Z8)
			type = 4;
		else
			type = 6;
		break;
	case 3:
		if (hdr.s_flag & SF_Z8)
			type = 5;
		else
			type = 7;
		break;
	}
}

putrec(a, n)
register unsigned a;
register int n;
{
	register int i;
	char *p;
	int s;

	i = n;
	p = dbuf;
	line[lcnt++] = '/';
	puthex(a, 4, 16);
	puthex(n, 2, 16);
	s = cksum(a, n);
	puthex(s, 2, 16);
	while (i--)
		puthex(*p++, 2, 16);
	if (n) {
		s = dsum(dbuf, n);
		puthex(s, 2, 16);
	}
	line[lcnt++] = '\r';
	line[lcnt++] = '\n';
	fwrite(line, 1, lcnt, device);
	lcnt = 0;
}

sendrec(a, n)
register unsigned a;
int n;
{
	putrec(a, n);
}

getsegs(fd)
register int fd;
{
	int nseg, i;

	switch (magic) {
	case N_MAGIC1:
	case N_MAGIC3:
	case S_MAGIC1:
	case S_MAGIC3:
	case X_MAGIC1:
	case X_MAGIC3:
		entry = hdr.s_entry;
		nseg = hdr.s_segt / sizeof(struct segt);
		tsize = dsize = bsize = 0;
		addr[0] = 0;
		for (i = 0; i < nseg; i++) {
			read(fd, &seg, sizeof seg);
			if (swap_flg)
				swapsegt(&seg);
			tsize += seg.sg_code;
			dsize += seg.sg_data;
			bsize += seg.sg_bss;
			if (seg.sg_atr & SG_OCODE)
				addr[0] = (seg.sg_coff & 0377) << 8;
			if (seg.sg_atr & SG_ODATA)
				addr[1] = (seg.sg_doff & 0377) << 8;
			else
				addr[1] = addr[0] + tsize;
			if (seg.sg_atr & SG_OBSS)
				addr[2] = (seg.sg_boff & 0377) << 8;
			else
				addr[2] = addr[1] + dsize;
		}
	}
}

check()
{
	if (entry < addr[0])
		error("//entry point too low\r", 0);
	if (addr[0] + tsize > addr[1] && addr[1] + dsize + bsize > addr[0])
		error("//data and text overlap\r", 0);
}

getblk(fd, s)
int fd, s;
{
	register int len;
	register unsigned *sp;
	int n;

	n = 0;
	switch (s) {
	case 0:
		sp = &tsize;
		break;
	case 1:
		sp = &dsize;
		break;
	case 2:
		sp = &bsize;
		break;
	default:
		error("//LOAD: internal error getrec\r", 0);
	}
	len = *sp / 30 ? 30 : *sp;
	*sp -= len;
	if (s != 2)
		n = read(fd, dbuf, len);
	else
		n = len;
	if (len != n)
		error("//file read error\r", 0);
	return(n);
}

clrbuf()
{
	register int i;

	for (i = 0; i < 30; i++)
		dbuf[i] = 0;
}

load(fd)
int fd;
{
	register int i, n;

	lseek(fd, 0L, 0);
	read(fd, &magic, 2);
	if (!goodmagic(magic))
		error("\nillegal file type\n", 0);
	if (swap_flg)
		swab(&magic, &magic, 2);
	lseek(fd, 0L, 0);
	gettype(fd);
	getsegs(fd);
	check();
	for (i = 0; i <= 2; i++) {
		cur = addr[i];
		if (i == 2)
			clrbuf();
		if (type == 5 && i == 1)
			continue;
		while ((n = getblk(fd, i)) > 0) {
			sendrec(cur, n);
			cur += n;
		}
	}
	sendrec(entry, 0);
}
