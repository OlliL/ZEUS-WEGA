static char sccsid[] = "@[$]objdu.c	1.3  11/18/83 13:50:51 - Zilog Inc";

/*
 * objdu: an s.out file word by word in hex at its link addresses, the header and the segment table, with -r the
 * relocation words, with -h the header only (objdu.1). A binary of Zilog (ZEUS 3.21 the same); no source in WEGA 3.1:
 * written from the binary, the names are guesses.
 */

#include <stdio.h>
#include <s.out.h>

int	rflag, hflag, z8, rmode;
extern int swap_flg;
extern int optind;
char	*malloc();

main(argc, argv)
int argc;
char *argv[];
{
	FILE *fp;
	struct s_exec hdr;
	struct segt *sp;
	int magic;
	int nseg, sep;
	int c;
	char *usage;
	unsigned i;

	usage = "usage: objdu [-hr] filename\n";
	rmode = 0;
	rflag = 0;
	while ((c = getopt(argc, argv, "rh")) != EOF)
		switch (c) {
		case 'r':
			rflag++;
			break;
		case 'h':
			hflag++;
			break;
		case '?':
			fprintf(stderr, "%s", usage);
			exit(1);
		}
	if (argc - optind == 0) {
		fprintf(stderr, "%s", usage);
		exit(1);
	}
	if ((fp = fopen(argv[optind], "r")) == NULL) {
		printf("Cannot open %s\n", argv[optind]);
		exit(2);
	}
	if (fread(&magic, 1, 2, fp) != 2) {
		printf("Cannot read header\n");
		exit(3);
	}
	if (!goodmagic(magic)) {
		printf("Not a loadable file\n");
		exit(4);
	}
	if (swap_flg)
		swab(&magic, &magic, 2);
	if (fread(&hdr.s_imsize, 1, 22, fp) != 22) {
		printf("Cannot read header\n");
		exit(6);
	}
	if (swap_flg)
		swab(&hdr.s_imsize, &hdr.s_imsize, 22);
	printf("File %s\nImage size:\t%ld\nBss size:\t%ld\n", argv[optind], hdr.s_imsize, hdr.s_bss);
	printf("Entry point:\t0x%lx\n", hdr.s_entry);
	if (rflag && (hdr.s_flag & SF_STRIP)) {
		printf("Warning: relocation bits stripped\n");
		rflag = 0;
	}
	if ((hdr.s_flag & SF_Z8) || (hdr.s_flag & SF_Z80))
		z8++;
	if ((nseg = hdr.s_segt / sizeof(struct segt)) < 1) {
		printf("Invalid segment table\n");
		exit(7);
	}
	if ((sp = (struct segt *)malloc(hdr.s_segt)) == NULL) {
		printf("Out of memory\n");
		exit(8);
	}
	if (fread(sp, 1, hdr.s_segt, fp) != hdr.s_segt) {
		printf("Unable to read segment table\n");
		exit(8);
	}
	for (i = 0; i < nseg; i++) {
		if (swap_flg)
			swapsegt(&sp[i]);
		printf("Segment %u\nText size:\t%u\nData size:\t%u\n", sp[i].sg_segno, sp[i].sg_code, sp[i].sg_data);
		printf("Bss size:\t%u\n", sp[i].sg_bss);
		if (hflag)
			continue;
		sep = magic == N_MAGIC3 || magic == S_MAGIC3 || magic == X_MAGIC3;
		printf(sep ? "Text......\n" : "Text+Data......\n");
		dumpseg(fp, &hdr, &sp[i], sep);
	}
	if (rflag && !hflag) {
		printf("Relocation bits......\n");
		rmode = 1;
		for (i = 0; i < nseg; i++)
			dumpseg(fp, &hdr, &sp[i], sep);
	}
	exit(0);
}

/* text and data of a segment, each from its own address; sep: separate instructions and data */
dumpseg(fp, hp, sp, sep)
FILE *fp;
struct s_exec *hp;
register struct segt *sp;
int sep;
{
	unsigned code, data, off;

	code = z8 ? hp->s_codesz : sp->sg_code;
	data = z8 ? (unsigned)hp->s_imsize - hp->s_codesz : sp->sg_data;
	off = sp->sg_atr & SG_OCODE ? sp->sg_coff << 8 : 0;
	dump(fp, code, off);
	if (sep) {
		if (rmode == 0)
			printf("Data......\n");
		off = 0;
	} else
		off += sp->sg_code;
	dump(fp, data, sp->sg_atr & SG_ODATA ? sp->sg_doff << 8 : off);
}

int	w;

char	*rtab[] = {
	"offset or 16 bit #",
	"segment part",
	"short seg addr",
	"12 bit rel addr",
	"16 bit rel addr",
	"nonseg absolute",
	"seg absolute ",
	"nonseg code ref",
	"seg code ref",
	"nonseg data ref",
	"seg data ref",
	"nonseg bss ref",
	"seg bss ref",
};
char	*z8tab[] = {
	"word value",
	"byte value",
	"hi byte of word",
	"low byte of word",
	" ",
	"absolute",
	" ",
	"code ref",
	" ",
	"data ref",
	" ",
	"bss ref",
	" ",
};

dump(fp, size, addr)
FILE *fp;
unsigned size, addr;
{
	register unsigned i;
	int k;
	char **names;

	if (z8)
		names = z8tab;
	else
		names = rtab;
	size /= 2;
	for (i = 0; i < size; i++) {
		if ((i & 7) == 0) {
			printf("\n%04x:\t", addr);
			addr += 16;
			if (rmode == 1)
				printf("\n");
		}
		if (fread(&w, 1, 2, fp) != 2) {
			printf("PREMATURE EOF\n");
			exit(-1);
		}
		if (swap_flg)
			swab(&w, &w, 2);
		printf("  %04x", w & 0xffff);
		if (rmode == 1) {
			if ((w >> 3 & 1) == 1) {
				printf(" ext ref,");
				k = w & 7;
				printf(" %-18s", names[k]);
				k = (w >> 4 & 7) + ((w >> 7 & 1) << 3) + ((w >> 8 & 0377) << 4);
				printf("; symb# %1d\n", k);
			} else {
				printf(" res ref");
				k = (w & 7) + 5;
				printf("; %-18s", names[k]);
				if ((w & 1) || z8) {
					k = w >> 4 & 7;
					printf("; %-18s", names[k]);
					if (!z8)
						printf("; seg tab entry %1x\n", w >> 8 & 0377);
					else
						printf("\n");
				} else
					printf(" bits 4-15 unused\n");
			}
		}
	}
	printf("\n");
}
