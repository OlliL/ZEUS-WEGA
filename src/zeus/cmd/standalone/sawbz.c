static char sccsid[] = "@[$]sawbz.c\t1.8 07/05/84 09:16:31 - Zilog Inc.";

/*
 * sawbz: write block 0 of a system drive, the places of the boot program, the root, the swap area and the pipes and the
 * virtual disks (ZEUS 3.21, file 2 of the installation tape). The system has /etc/wbz (../wbz.c).
 *
 * Bugs of the original: issue #740.
 * No source is known: written from the binary, whose symbols give the names of the functions and the global variables.
 */
#include <sys/param.h>
#include <sys/ino.h>
#include <sys/inode.h>
#include <sys/filsys.h>
#include <sys/dir.h>
#include <sys/conf.h>
#include <sys/block0.h>

#define	NDFLT	7		/* default layouts */
#define	NUNIT	4
#define	NMINOR	64

#define	ASK		answer[0] = '\0'; gets(answer)
#define	YES		(answer[0] == 'y' || answer[0] == 'Y')
#define	NO		(answer[0] == 'n' || answer[0] == 'N')
#define	EQ(a, b)	(!strcmp(a, b) != 0)

union block0 blk0;

struct dflt {
	char	*d_type;
	int	d_size;			/* what the driver says: megabytes */
	long	d_bfstype;
	int	d_bdrv;
	long	d_boff;
	long	d_rfstype;
	int	d_rdrv;
	long	d_roff;
	int	d_rdev[2];		/* major, minor */
	int	d_sdev[2];
	int	d_pdev[2];
	long	d_ssz;
} dflt_tbl[NDFLT] = {
	{ "md",   15, 1, 0, 0, 1, 0,  7000, { 10, 2 }, { 10, 1 }, { 10, 2 }, 2000 },
	{ "md",   14, 1, 0, 0, 1, 0,  7000, { 10, 2 }, { 10, 1 }, { 10, 2 }, 2000 },
	{ "md",   26, 1, 0, 0, 1, 0, 19200, { 10, 2 }, { 10, 1 }, { 10, 2 }, 3200 },
	{ "md",   41, 1, 0, 0, 1, 0, 19200, { 10, 2 }, { 10, 1 }, { 10, 2 }, 3200 },
	{ "zd",    0, 1, 0, 0, 1, 0, 19200, {  0, 2 }, {  0, 1 }, {  0, 2 }, 3200 },
	{ "smd",  64, 1, 0, 0, 1, 0, 19200, {  8, 2 }, {  8, 1 }, {  8, 2 }, 3200 },
	{ "smd", 128, 1, 0, 0, 1, 0, 19200, {  8, 2 }, {  8, 1 }, {  8, 2 }, 3200 }
};

/* the sizes of the virtual disks */
long	dflt_sz[NDFLT][MAXFS] = {
	{  5000, 2000, 6000, 4000,  11968 },
	{  5000, 2000, 6000, 4000,  11968 },
	{ 16000, 3200, 10000, 6000,  18520 },
	{ 16000, 3200, 10000, 6000,  49154 },
	{ 16000, 3200, 10000, 6000,  22400 },
	{ 16000, 3200, 10000, 6000,  96736 },
	{ 16000, 3200, 10000, 6000, 226944 }
};

char	*dflt_nam[MAXFS] = { "usr", "swap", "root", "tmp", "z", "", "", "", "", "", "", "", "", "", "", "" };

int	bootunit = 0;
unsigned syscon = 3;

int	newunit;
char	roottype[4];
char	boottype[4];
char	newtype[4];
char	pipetype[4];
char	answer[10];

long	atol(), calc_off();
char	*ltoa(), *strcpy(), *strcat(), *strncpy();

main()
{
	int i, j;		/* not used */

	get_sys();
	syscon = (syscon & 0xC0) >> 6;
	switch (syscon) {
	case 3:
		strcpy(boottype, "zd");
		break;
	case 2:
		strcpy(boottype, "md");
		break;
	case 1:
		strcpy(boottype, "smd");
		break;
	default:
		printf("cannot determine boot device from cpu switch\n");
		exit(-1);
	}
	blk0.info.b0_MAGIC = BLK0MAGIC;
	blk0.info.b0_rfstype = 1;
	blk0.info.b0_bfstype = 1;
	blk0.info.b0_bdrv = 0;
	blk0.info.b0_boff = 0;
	do {
		printf("Do you want the standard configuration for a '%s' drive (y or n)? ", boottype);
		ASK;
	} while (!YES && !NO);
	if (YES) {
		use_defaults(boottype, bootunit);
		do_write(boottype, bootunit);
		exit(0);
	}
	for (;;) {
		clear_vfs();
		do {
			printf("\nEnter the drive type (md, zd, or smd): ", answer);
			ASK;
		} while (!(EQ(answer, "md") || EQ(answer, "zd") || EQ(answer, "smd")));
		strcpy(newtype, answer);
		newunit = get_unit();
		if (print_layout(newtype, newunit)) {
			if (strcmp(newtype, boottype) == 0 && strcmp(newunit, bootunit) == 0)
				get_bootdrv_info();
			change_disk_config(newtype, newunit);
			do {
				printf("\nOk to write (y or n)? ");
				ASK;
			} while (!YES && !NO);
			if (YES)
				do_write(newtype, newunit);
		}
		do {
			printf("\nDo you have more drives to configure (y or n)? ");
			ASK;
		} while (!YES && !NO);
		if (NO)
			exit(0);
	}
}

/* what only the drive the system is booted from has: root, swap, boot, pipes */
get_bootdrv_info()
{
	char rtype[4], stype[4];
	int min;

	do {
		printf("\nDrive type for the 'root' filesystem (md, zd or smd): ");
		ASK;
	} while (!(EQ(answer, "md") || EQ(answer, "smd") || EQ(answer, "zd")));
	strcpy(rtype, answer);
	blk0.info.b0_rdrv = get_unit();
	printf("  offset: ");
	gets(answer);
	blk0.info.b0_roff = atol(answer);
	min = get_minor();
	blk0.info.b0_rdev = blk0.info.b0_pdev = get_major(rtype) << 8 | min;
	do {
		printf("\nDrive type for the 'swap' area (md, zd or smd): ");
		ASK;
	} while (!(EQ(answer, "md") || EQ(answer, "zd") || EQ(answer, "smd")));
	strcpy(stype, answer);
	min = get_minor();
	blk0.info.b0_sdev = get_major(stype) << 8 | min;
	printf("  size (in blocks): ");
	ASK;
	blk0.info.b0_ssz = atol(answer);
	do {
		printf("\nWould you like to change the location of the secondary bootstrapper (y or n)? ");
		ASK;
	} while (!YES && !NO);
	if (YES) {
		blk0.info.b0_bdrv = get_unit("'boot'");
		printf("  offset where 'boot' resides: ");
		gets(answer);
		blk0.info.b0_boff = atol(answer);
	}
	do {
		printf("\nAre you using the 'root' filesystem for pipes (y or n)? ");
		ASK;
	} while (!YES && !NO);
	if (NO) {
		do {
			printf("Drive type for the 'pipe' filesystem (md, zd or smd): ");
			ASK;
		} while (!(EQ(answer, "md") || EQ(answer, "zd") || EQ(answer, "smd")));
		strcpy(pipetype, answer);
		min = get_minor();
		blk0.info.b0_pdev = get_major(pipetype) << 8 | min;
	}
}

use_defaults(type, unit)
char *type;
int unit;
{
	int size, i, n, found, off;

	found = 0;
	off = unit * 16;
	if (strcmp(type, "zd") == 0)
		size = 0;
	else
		size = size_drive(type, unit);
	for (i = 0; i < NDFLT; i++)
		if (strcmp(dflt_tbl[i].d_type, type) == 0 && dflt_tbl[i].d_size == size) {
			n = i;
			found++;
			break;
		}
	if (found == 0) {
		printf("\nsawbz: Can't find this type of %s drive in default table\n", type);
		exit(-1);
	}
	blk0.info.b0_rfstype = dflt_tbl[n].d_rfstype;
	blk0.info.b0_rdrv = dflt_tbl[n].d_rdrv;
	blk0.info.b0_roff = dflt_tbl[n].d_roff;
	blk0.info.b0_rdev = dflt_tbl[n].d_rdev[0] << 8 | off + dflt_tbl[n].d_rdev[1];
	blk0.info.b0_sdev = dflt_tbl[n].d_sdev[0] << 8 | off + dflt_tbl[n].d_sdev[1];
	blk0.info.b0_pdev = dflt_tbl[n].d_pdev[0] << 8 | off + dflt_tbl[n].d_pdev[1];
	blk0.info.b0_ssz = dflt_tbl[n].d_ssz;
	for (i = 0; i < MAXFS; i++) {
		blk0.info.b0_vfs[i].vd_nblocks = dflt_sz[n][i];
		blk0.info.b0_vfs[i].vd_blkoff = calc_off(i);
		strcpy(blk0.info.b0_vfs[i].vd_nam, dflt_nam[i]);
	}
}

change_disk_config(type, unit)
char *type;
int unit;
{
	int i, n;

	printf("\n\nDrive: %s   Unit: %d\n", type, unit);
	for (;;) {
		printf("    Number of virtual disks (1-%d): ", MAXFS);
		ASK;
		n = atoi(answer);
		if (n >= 1 && n <= MAXFS - 1)
			break;
		printf("Error: Number of virtual disks must be between 1 and %d\n", MAXFS);
	}
	for (i = 0; i < n; i++) {
		for (;;) {
			printf("%s%d\n", "    virtual disk number: ", i);
			printf("%s", "                    size (in blocks) : ");
			ASK;
			if (atol(answer) >= 0 && atol(answer) < 0x7FFFFFFFL)
				break;
			printf("    Error: invalid response!\n");
		}
		blk0.info.b0_vfs[i].vd_nblocks = atol(answer);
		blk0.info.b0_vfs[i].vd_blkoff = calc_off(i);
		printf("%s", "                    name (8 chars max) : ");
		ASK;
		if (strlen(answer) > 8)
			printf("    Warning: name truncated to 8 chars\n");
		strncpy(blk0.info.b0_vfs[i].vd_nam, answer, 8);
	}
}

/* a virtual disk begins behind the one before it */
long
calc_off(i)
int i;
{
	if (i == 0)
		return(0L);
	if (blk0.info.b0_vfs[i].vd_nblocks == 0)
		return(0L);
	return(blk0.info.b0_vfs[i - 1].vd_blkoff + blk0.info.b0_vfs[i - 1].vd_nblocks);
}

get_unit(what)
char *what;
{
	int n;
	char *buf;		/* never set */

	for (;;) {
		printf("  drive number (0-%d): ", NUNIT - 1);
		gets(buf);
		n = atoi(buf);
		if (n >= 0 && n < NUNIT)
			return(n);
		printf("  Error: unit number must be between 0 and %d\n", NUNIT - 1);
	}
}

get_minor(what)
char *what;
{
	int n;
	char *buf;		/* never set */

	for (;;) {
		printf("  minor device number (0-%d): ", NMINOR - 1);
		gets(buf);
		n = atoi(buf);
		if (n >= 0 && n < NMINOR)
			return(n);
		printf("  Error: minor number must be between 0 and %d\n", NMINOR - 1);
	}
}

do_write(type, unit)
char *type;
int unit;
{
	int fd, n;
	char name[20], u[2];

	u[1] = '\0';
	u[0] = unit + '0';
	strcpy(name, type);
	strcat(name, "(");
	strcat(name, u);
	strcat(name, ",0)");
	if ((fd = open(name, 2)) < 0) {
		printf("Error: Can't open %s\n", name);
		return(-1);
	}
	lseek(fd, 0L, 0);
	if ((n = write(fd, &blk0, BSIZE)) != BSIZE) {
		printf("Write error on '%s%d'\n", type, unit);
		close(fd);
		return(-1);
	}
	printf("\nBlock 0 of '%s%d' written ok\n", type, unit);
}

clear_vfs()
{
	int i, j;

	for (i = 0; i < MAXFS; i++) {
		blk0.info.b0_vfs[i].vd_blkoff = 0;
		blk0.info.b0_vfs[i].vd_nblocks = 0;
		for (j = 0; j < 8; j++)
			blk0.info.b0_vfs[i].vd_nam[j] = ' ';
	}
}

/* the size of a drive in megabytes, from its driver */
size_drive(type, unit)
char *type;
int unit;
{
	int size, fd;
	char name[20], u[2];

	u[1] = '\0';
	u[0] = unit + '0';
	strcpy(name, type);
	strcat(name, "(");
	strcat(name, u);
	strcat(name, ",0)");
	if ((fd = open(name, 0)) < 0) {
		printf("Error: Can't size %s%s \n", type, u);
		exit(-1);
	}
	size = ioctl(fd, 0);
	close(fd);
	return(size);
}

get_major(type)
char *type;
{
	if (strcmp(type, "md") == 0)
		return(10);
	if (strcmp(type, "zd") == 0)
		return(0);
	if (strcmp(type, "smd") == 0)
		return(8);
}

char *
strncpy(s1, s2, n)
register char *s1, *s2;
{
	register i;
	register char *os1;

	os1 = s1;
	for (i = 0; i < n; i++)
		if ((*s1++ = *s2++) == '\0') {
			while (++i < n)
				*s1++ = '\0';
			return(os1);
		}
	return(os1);
}

strlen(s)
register char *s;
{
	register n;

	n = 0;
	while (*s++)
		n++;
	return(n);
}

/* show block 0 of a drive; 1: it is to be configured */
print_layout(type, unit)
char *type;
int unit;
{
	int i, fd;
	char name[20], vname[9], u[2];
	union block0 blk;

	do {
		printf("\nDo you wish to see the current data in block0 of '%s%d' (y or n)? ", type, unit);
		ASK;
	} while (!YES && !NO);
	if (YES) {
		u[1] = '\0';
		u[0] = unit + '0';
		strcpy(name, type);
		strcat(name, "(");
		strcat(name, u);
		strcat(name, ",0)");
		if ((fd = open(name, 2)) < 0) {
			printf("Error: Can't open %s\n", name);
			return(0);
		}
		lseek(fd, 0L, 0);
		if (read(fd, &blk, BSIZE) != BSIZE) {
			printf("Read error on '%s%d'\n", type, unit);
			close(fd);
			return(0);
		}
		close(fd);
		if (blk.info.b0_MAGIC == BLK0MAGIC) {
			vname[9] = '\0';	/* one too far: u[0] */
			printf("\n  Drive: %s     Unit: %d\n", type, unit);
			printf("  Disk        Offset        Size        Name\n");
			for (i = 0; i < MAXFS; i++) {
				strncpy(vname, blk.info.b0_vfs[i].vd_nam, 8);
				if (i < 10)
					printf("    %d", i);
				else
					printf("   %d", i);
				printf((unsigned long)blk.info.b0_vfs[i].vd_blkoff < 10 ? "              %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_blkoff < 100 ? "             %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_blkoff < 1000 ? "            %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_blkoff < 10000 ? "           %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_blkoff < 100000 ? "          %s" :
				    "         %s", ltoa(blk.info.b0_vfs[i].vd_blkoff));
				printf((unsigned long)blk.info.b0_vfs[i].vd_nblocks < 10 ? "           %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_nblocks < 100 ? "          %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_nblocks < 1000 ? "         %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_nblocks < 10000 ? "        %s" :
				    (unsigned long)blk.info.b0_vfs[i].vd_nblocks < 100000 ? "       %s" :
				    "      %s", ltoa(blk.info.b0_vfs[i].vd_nblocks));
				printf("        %s\n", vname);
			}
			print_blkhead(&blk);
		} else
			printf("  \nThe current data in block0 of '%s%d' is INVALID\n", type, unit);
	}
	do {
		printf("Reconfigure this drive (y or n)? ");
		ASK;
	} while (!YES && !NO);
	if (YES)
		return(1);
	return(0);
}

print_blkhead(b)
union block0 *b;
{
	int i;			/* not used */

	printf("\nboot drive: %d     boot offset: %s\n", b->info.b0_bdrv, ltoa(b->info.b0_boff));
	printf("root drive: %d     root offset: %s\n", b->info.b0_rdrv, ltoa(b->info.b0_roff));
	printf("root device (maj/min): %d %d     pipe device (maj/min): %d %d\n",
	    major(b->info.b0_rdev), minor(b->info.b0_rdev), major(b->info.b0_pdev), minor(b->info.b0_pdev));
	printf("swap device (maj/min): %d %d     swap size (blocks): %s\n",
	    major(b->info.b0_sdev), minor(b->info.b0_sdev), ltoa(b->info.b0_ssz));
}
