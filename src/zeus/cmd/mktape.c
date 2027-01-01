char sccsid[] = "@[$]mktape.c	1.4  05/28/84 12:44:59 - Zilog Inc";

/*
 * mktape - make the devices of the cartridge tape units
 *
 *	mktape [unit ...]
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */
#include <errno.h>

#define BLOCK	060666
#define CHAR	020666
#define NOREW	0200		/* the bit of the minor number: no rewind */

#define makedev(x, y)	((x) << 8 | (y))

char *ct[] = { "ct_", "ct_a", "ct_b", "ct_c", "ct_d" };
char *rct[] = { "rct_", "rct_a", "rct_b", "rct_c", "rct_d" };
char *nct[] = { "nct_", "nct_a", "nct_b", "nct_c", "nct_d" };
char *nrct[] = { "nrct_", "nrct_a", "nrct_b", "nrct_c", "nrct_d" };

extern int errno;
char *index(), *strcpy(), *strcat();

main(argc, argv)
int argc;
char **argv;
{
	register int unit;
	int i;

	umask(0);
	if (argc < 2) {
		mkunit(0);
		exit(0);
	}
	for (i = 1; i < argc; i++) {
		unit = atoi(argv[i]);
		if (unit < 0 || unit > 3)
			printf("mktape: unit out of range: %s\n", argv[i]);
		else
			mkunit(unit);
	}
	exit(0);
}

mkunit(unit)
register int unit;
{
	mknames(ct, unit, BLOCK, 0);
	mknames(nct, unit, BLOCK, NOREW);
	mknames(rct, unit, CHAR, 0);
	mknames(nrct, unit, CHAR, NOREW);
}

/* the name without a letter is all four tracks (4), a to d one of them */
mknames(names, unit, mode, flag)
char **names;
int unit, mode, flag;
{
	register int i, maj, min;
	register char *p;

	for (i = 0; i < 5; i++) {
		min = i == 0 ? 4 : i - 1;
		min |= unit << 3 | flag;
		p = index(names[i], '_');
		*p = unit + '0';
		maj = mode == BLOCK ? 1 : 1;
		mkdev(names[i], mode, makedev(maj, min));
		*p = '_';
	}
}

mkdev(name, mode, dev)
char *name;
int mode, dev;
{
	static char path[64];

	strcpy(path, "/dev/");
	name = strcat(path, name);
	if (mknod(name, mode, dev) == -1)
		switch (errno) {
		case EEXIST:
			printf("mktape: file exists: %s\n", name);
			break;
		case EPERM:
			printf("mktape: not super-user\n");
			exit(1);
		default:
			perror("mktape");
			exit(1);
		}
}
