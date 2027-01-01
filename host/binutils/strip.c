static char sccsid[] __attribute__((unused)) = "@[$]strip.c\t1.2  11/19/82 14:08:39 - 87wega3.2";

/*
 * strip - remove symbols and relocation information (and with -h the
 * file header and the segment table) from an s.out file
 *
 * Host version (Linux, gcc): made from src/common/cmd/strip.c by the port rules in
 * host/HANDOFF_wega_disasm.md. The file structures are byte arrays in the Z8000 layout
 * (see sobj.h); the swab and longswap calls are those of the original, applied to the
 * raw bytes, so objects with swapped bytes are handled the same way.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "sobj.h"

unsigned char head[SEXEC_SIZE];
static unsigned char segt[256 * SEGT_SIZE];
FILE *tf;
uint32_t imsize;
unsigned segtsz;

static int strip(char *name, int hflag);
static int copy(char *name, FILE *fr, FILE *to, uint32_t size);
static int rcopy(char *name, FILE *fr, FILE *to, uint32_t size);

#define IS8BIT(m)	((m) == X_MAGIC1 || (m) == X_MAGIC3 || (m) == X_MAGIC4)

int
main(int argc, char **argv)
{
	int status = 0;
	int hflag = 0;
	int i, s;

	if(argc < (argc > 1 && *argv[1] == '-' ? 3 : 2)) {
		fprintf(stderr, "Usage: strip [-h] file-name ... \n");
		exit(2);
	}
	if(*argv[1] == '-') {
		if(!(hflag = (strcmp(argv[1], "-h") == 0))) {
			fprintf(stderr, "strip: illegal option: %s\n", argv[1]);
			exit(2);
		}
	}
	tf = tmpfile();
	if(tf == NULL) {
		fprintf(stderr, "strip: cannot create temporary file\n");
		exit(2);
	}
	for(i = (*argv[1] == '-' ? 2 : 1); i < argc; i++) {
		s = strip(argv[i], hflag);
		if(s > status)
			status = s;
		if(s > 1)
			break;
	}
	fclose(tf);
	exit(status);
}

static int
strip(char *name, int hflag)
{
	FILE *f;
	unsigned char magb[2];
	unsigned mag;
	unsigned flag;
	uint32_t size;
	unsigned char ib[4], sb[2];
	int pad;	/* 1: an 8 bit object, its pad bytes go */

	f = fopen(name, "r");
	if(f == NULL) {
		fprintf(stderr, "strip: unable to open %s\n", name);
		return(1);
	}
	if(fread(head, SEXEC_SIZE, 1, f) != 1 || !sobj_goodmagic(sobj_be16(head))) {
		fprintf(stderr, "strip: %s not in correct object format\n", name);
		fclose(f);
		return(1);
	}
	memcpy(magb, head, 2);
	if(sobj_swap_flg)
		sobj_swab(magb, 2);
	mag = sobj_be16(magb);
	flag = 1;
	if(sobj_swap_flg)
		flag = 0x0100;			/* swab of the word 1, as the head is still as in the file */
	if(sobj_be16(head + 12) == 0 && (sobj_be16(head + 18) & flag) == flag && hflag == 0) {
		fprintf(stderr, "strip: %s already stripped\n", name);
		fclose(f);
		return(1);
	}
	fseek(tf, 0L, 0);
	memcpy(ib, head + 2, 4);		/* s_imsize */
	imsize = sobj_be32(ib);
	memcpy(sb, head + 10, 2);		/* s_segt */
	segtsz = sobj_be16(sb);
	if(sobj_swap_flg) {
		sobj_longswap(ib);
		imsize = sobj_be32(ib);
		sobj_swab(sb, 2);
		segtsz = sobj_be16(sb);
	}
	if(segtsz > sizeof segt || fread(segt, 1, segtsz, f) != segtsz) {
		fprintf(stderr, "strip: %s: bad segment table\n", name);
		fclose(f);
		return(1);
	}
	if(sobj_swap_flg)
		sobj_swab(segt, segtsz);
	pad = hflag == 0 && (sobj_be16(head + 18) & flag) == 0 && IS8BIT(mag);
	if(hflag == 0) {
		uint32_t code = sobj_be16(segt + 4), data = sobj_be16(segt + 6);

		sobj_put16(head + 12, 0);					/* s_syms */
		sobj_put16(head + 18, sobj_be16(head + 18) | flag);		/* s_flag */
		if(pad) {
			unsigned char l[4];

			sobj_put32(l, code + data);
			sobj_put16(head + 20, code);				/* s_codesz */
			if(sobj_swap_flg) {
				sobj_longswap(l);
				sobj_swab(head + 20, 2);
			}
			memcpy(head + 2, l, 4);					/* s_imsize */
		}
		if(fwrite(head, 1, SEXEC_SIZE, tf) != SEXEC_SIZE) {
			fprintf(stderr, "strip: write error\n");
			return(2);
		}
		if(pad)
			size = code + data + (uint32_t)segtsz + 24L;
		else
			size = (uint32_t)segtsz + imsize + 24L;
		if(sobj_swap_flg)
			sobj_swab(segt, segtsz);
		if(fwrite(segt, 1, segtsz, tf) != segtsz) {
			fprintf(stderr, "strip: write error\n");
			return(2);
		}
	} else
		size = imsize;
	if(pad) {
		if((pad = rcopy(name, f, tf, size - segtsz - 24L)) != 0) {
			fclose(f);
			return(pad);
		}
	} else if(copy(name, f, tf, imsize)) {
		fclose(f);
		return(2);
	}
	fclose(f);
	f = fopen(name, "w");
	if(f == NULL) {
		fprintf(stderr, "strip: cannot recreate %s\n", name);
		return(1);
	}
	fseek(tf, 0L, 0);
	if(copy(name, tf, f, size)) {
		fclose(f);
		return(2);
	}
	if(fclose(f) == EOF) {
		fprintf(stderr, "strip: write error on %s\n", name);
		return(2);
	}
	return(0);
}

static int
copy(char *name, FILE *fr, FILE *to, uint32_t size)
{
	int s, n;
	char buf[512];

	signal(1, SIG_IGN);
	signal(2, SIG_IGN);
	signal(3, SIG_IGN);
	while(size != 0) {
		s = size > 512 ? 512 : size;
		n = fread(buf, 1, s, fr);
		if(s != n) {
			fprintf(stderr, "strip: unexpected eof on %s\n", name);
			return(1);
		}
		if((int)fwrite(buf, 1, n, to) != n) {
			fprintf(stderr, "strip: write error on %s\n", name);
			return(1);
		}
		size -= n;
	}
	signal(1, SIG_DFL);
	signal(2, SIG_DFL);
	signal(3, SIG_DFL);
	return(0);
}

/*
 * the image of an 8 bit object without its pad bytes (a.out(5)): each word has a relocation word; a byte value and the low byte of a word value
 * stand in the lower byte of their word, of the high byte of a word value the upper byte counts. size: what must come out
 */
static int
rcopy(char *name, FILE *fr, FILE *to, uint32_t size)
{
	FILE *rf;
	unsigned char c[2], x[2];
	int from, n;
	int r;
	uint32_t left;

	rf = fopen(name, "r");
	if(rf == NULL) {
		fprintf(stderr, "strip: unable to open %s\n", name);
		return(1);
	}
	fseek(rf, (long)segtsz + 24L + imsize, 0);
	for(left = imsize; left != 0; left = left > 2 ? left - 2 : 0) {
		if(fread(c, 1, 2, fr) != 2 || fread(x, 1, 2, rf) != 2) {
			fprintf(stderr, "strip: unexpected eof on %s\n", name);
			fclose(rf);
			return(1);
		}
		if(sobj_swap_flg) {
			sobj_swab(c, 2);
			sobj_swab(x, 2);
		}
		r = x[1];
		r = r & 010 ? r & 07 : (r >> 4) & 07;
		from = r == 1 || r == 3;
		n = r >= 1 && r <= 3 ? 1 : 2;
		if(n == 2 && sobj_swap_flg)
			sobj_swab(c, 2);
		if((int)fwrite(c + from, 1, n, to) != n) {
			fprintf(stderr, "strip: write error\n");
			fclose(rf);
			return(2);
		}
		size -= n;
	}
	fclose(rf);
	if(size != 0) {
		fprintf(stderr, "strip: %s: the relocation does not fit the segment table\n", name);
		return(1);
	}
	return(0);
}
