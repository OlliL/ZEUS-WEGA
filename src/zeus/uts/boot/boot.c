/*
 * the boot program of ZEUS 3.21: load a program, and the microcode of the floating point board
 */
#include <sys/param.h>
#include <sys/ino.h>
#include <sys/inode.h>
#include <sys/filsys.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/conf.h>
#include <sys/block0.h>
#include "saio.h"

char	bootwstr[] = "@[$]boot.c		Rev : 4.10	08/22/84 14:37:22";

#define	SWITCH	0xffc1		/* the switches of the CPU board */
#define	NCHAR	100
#define	CLICK	0x100

/* M.s */
extern unsigned codemmu, datammu;
extern unsigned myseg, srcseg, hisseg;
extern unsigned currclk;
extern unsigned manboot;
extern unsigned fppon;
extern unsigned char cputype;
extern int isseg;
extern unsigned long physbase;
extern union {
	long	e_long;
	unsigned e_int[2];
} entry;

char	line[NCHAR] = 0;
int	bootfd = 0;
int	fppfd = 0;
char	buffer[CLICK] = 0;
int	x1 = 1;				/* not used, nor the next; the names are guessed */
int	x2 = 0;
int	nplus = 0;			/* a part of the program is loaded: the next one with a '+' */
char	*disks[] = { "INVALID", "smd", "md", "zd" };	/* by two switches */
char	b0name[50] = 0;
union block0 *b0p = 0;
char	b0buf[BSIZE] = 0;

int	x3;				/* not used; its name is guessed */
int	sepid;
char	zeusname[50];
char	fppname[50];

char	*itoa(), *ltoa(), *strcpy(), *strcat(), *nospace();
struct s_exec *gethdr();
struct segt *getsegs();

main()
{
	static int first = 0;
	char *dp;
	register char *name, *fpp;

	if (first++ == 0) {
		if (cputype)
			printf("HPCPU ");
		else
			printf("CPU-A ");
		printf("Configuration\n");
		switch (in(SWITCH) >> 6 & 3) {
		case 1:
			printf("SMD   ");
			break;
		case 2:
			printf("MD    ");
			break;
		case 3:
			printf("ZD    ");
			break;
		default:
			printf("INVALID ");
		}
		printf("Default boot device\n\n");
	}
	printf("Boot\n");
	do {
		printf(": ");
		nplus = 0;
		if (manboot)
			gets(line);
		nospace(line);
		name = fpp = line;
		if (line[0] == 0) {
			if (getb0())
				printf("No default parameters - run wbz (ct(0,2))\n");
			else {
				dp = disks[in(SWITCH) >> 6 & 3];
				strcpy(zeusname, dp);
				strcat(zeusname, "(");
				dp = itoa(b0p->info.b0_rdrv);
				strcat(zeusname, dp);
				strcat(zeusname, ",");
				dp = ltoa(b0p->info.b0_roff);
				strcat(zeusname, dp);
				strcat(zeusname, ")zeus");
				name = zeusname;
				printf("%s\n", name);
				dp = disks[in(SWITCH) >> 6 & 3];
				strcpy(fppname, dp);
				strcat(fppname, "(");
				dp = itoa(b0p->info.b0_rdrv);
				strcat(fppname, dp);
				strcat(fppname, ",");
				dp = ltoa(b0p->info.b0_roff);
				strcat(fppname, dp);
				strcat(fppname, ")fpp.u.code");
			}
		} else {
			while (*fpp != '|' && *fpp)
				fpp++;
			if (*fpp)
				*fpp++ = 0;
		}
		bootfd = open(name, 0);
	} while (bootfd < 0);
	loadit();
	putchar('\n');
	close(bootfd);
	if (*name != 'c') {		/* not from a tape */
		fppon = 0;
		if (fppthere()) {
			if (*fpp == 0) {
				fpp = fppname;
				printf("|%s\n", fpp);
			}
			fppfd = open(fpp, 0);
			if (fppfd >= 0) {
				fppload(fppfd);
				fppon = 1;
				putchar('\n');
				close(fppfd);
			}
		} else if (*fpp)
			printf("no FPP board\n");
		putchar('\n');
	}
}

loadit()
{
	int magic, n;
	struct s_exec *hp;
	register struct segt *sp;

	lseek(bootfd, 0L, 0);
	sepid = 0;
	isseg = 0;
	getw(bootfd, &magic);
	switch (magic) {
	case S_MAGIC3:
		isseg = 1;
	case N_MAGIC3:
		sepid = 1;
	case N_MAGIC1:
		break;
	case S_MAGIC1:
		isseg = 1;
		break;
	default:
		printf("Cannot load 0x%x files\n", magic);
		exit(1);
	}
	if (isseg == 0 && sepid) {
		printf("Cannot load 0x%x files with segmented configuration\n", magic);
		exit(1);
	}
	hp = gethdr(bootfd, magic);
	entry.e_long = hp->s_entry;
	sp = getsegs(bootfd, hp->s_segt);
	n = hp->s_segt / sizeof(struct segt);
	while (n--) {
		if (sp->sg_atr & (SG_OCODE | SG_ODATA | SG_OBSS)) {
			printf("cannot load offset segs yet\n");
			exit(1);
		}
		loadseg(sp->sg_segno, sp->sg_atr & SG_CODE ? sp->sg_code : 0,
			sp->sg_atr & SG_DATA ? sp->sg_data : 0, sp->sg_atr & SG_BSS ? sp->sg_bss : 0);
		sp++;
	}
	if (isseg)
		entry.e_int[0] = hisseg << 8;
}

struct s_exec *
gethdr(fd, magic)
register fd, magic;
{
	static struct s_exec hdr = 0;
	register char *p;
	register n;

	p = (char *)&hdr.s_imsize;
	for (n = sizeof(hdr) - sizeof(int); n; n--)
		*p++ = getc(fd);
	hdr.s_magic = magic;
	return(&hdr);
}

struct segt *
getsegs(fd, size)
register fd, size;
{
	static struct segt segs[256] = 0;
	register char *p;
	register n;

	p = (char *)segs;
	for (n = size; n; n--)
		*p++ = getc(fd);
	return(segs);
}

/* set up segment seg and load its parts */
loadseg(seg, code, data, bss)
register unsigned seg, code, data, bss;
{
	register unsigned n, nbss, ndata;

	if (sepid == 0) {
		data += code;
		code = 0;
	}
	if (code) {
		n = (long)code + 255 >> 8;
		setmmu(codemmu, seg, currclk, n - 1, 3);
		loadmem(currclk, code);
		currclk += n;
	}
	if (data || bss) {
		n = (long)(data + bss) + 255 >> 8;
		ndata = (long)data + 255 >> 8;
		nbss = n - ndata;
		setmmu(datammu, seg, currclk, n - 1, 2);
		setmmu(codemmu, seg, currclk, n - 1, 2);
		if (ndata) {
			loadmem(currclk, data);
			currclk += ndata;
		}
		if (nbss) {
			if (nplus++)
				putchar('+');
			printf("(%u/0x%x)", bss, bss);
			clrmem(currclk, nbss);
			currclk += nbss;
		}
	}
}

/* load size bytes to click clk of the memory, through segment srcseg */
loadmem(clk, size)
register unsigned clk, size;
{
	register char *p;
	register unsigned off, n, i;

	if (nplus++)
		putchar('+');
	printf("(%u/0x%x)", size, size);
	setmmu(codemmu, srcseg, clk, 0xff, 0);
	for (off = 0; size; size -= n) {
		n = min(size, CLICK);
		p = buffer;
		for (i = n; i; i--)
			*p++ = getc(bootfd);
		if (n < CLICK)
			zero(&buffer[n], CLICK - n);
		if ((long)((off >> 8) + clk) << 8 >= physbase)
			printf("\nNot enough memory to boot");
		scopy(srcseg, off, myseg, buffer, CLICK);
		off += CLICK;
	}
}

setmmu(mmu, seg, base, limit, attr)
register unsigned mmu, seg, base, limit, attr;
{
	struct segd sd;

	sd.sg_base = base;
	sd.sg_limit = limit;
	sd.sg_attr = attr;
	loadsd(mmu, seg, &sd);
}

clrmem(clk, n)
register unsigned clk, n;
{
	register unsigned off;

	setmmu(codemmu, srcseg, clk, 0xff, 0);
	off = 0;
	zero(buffer, CLICK);
	while (n--) {
		scopy(srcseg, off, myseg, buffer, CLICK);
		off += CLICK;
	}
}

zero(p, n)
register char *p;
register unsigned n;
{
	while (n--)
		*p++ = 0;
}

min(a, b)
register unsigned a, b;
{
	return(a < b ? a : b);
}

/* take the blanks out of a string */
char *
nospace(s)
char *s;
{
	char *from, *to;

	from = to = s;
	do {
		if (*from != ' ' && *from != '\t')
			*to++ = *from;
	} while (*from++);
	return(s);
}

/* read block zero of the default disk: where the root is */
getb0()
{
	int x1;				/* not used */
	register fd;

	{
		char *dp;		/* here and not above: its place in the frame */

		dp = disks[in(SWITCH) >> 6 & 3];
		strcpy(b0name, dp);
		strcat(b0name, "(0,0)");
	}
	fd = open(b0name, 0);
	if (fd < 0) {
		printf("Can't open root drive!\n");
		return(-1);
	}
	lseek(fd, 0L, 0);
	if (read(fd, b0buf, BSIZE) < 0) {
		printf("Can't read block zero of root drive!\n");
		return(-1);
	}
	close(fd);
	b0p = (union block0 *)b0buf;
	if (b0p->info.b0_MAGIC != BLK0MAGIC) {
		printf("Bad magic on block zero of root drive!\n");
		return(-1);
	}
	return(0);
}
