static char sccsid[] = "@[$]strip.c\t1.2  11/19/82 14:08:39 - Zilog Inc";

/*
 * strip - remove symbols and relocation information (and with -h the
 * file header and the segment table) from an s.out file
 */

#include <stdio.h>
#include <s.out.h>

struct s_exec head;
struct segt segt[256];
FILE *tf;
long imsize;
unsigned segtsz;
extern int swap_flg;
char *mktemp();

main(argc, argv)
int argc;
char **argv;
{
	char *tname;
	int status, s;
	int hflag;
	register i;

	hflag = 0;
	status = 0;
	if(argc < 2 || argc < (*argv[1] == '-' ? 3 : 2)) {
		fprintf(stderr, "Usage: strip [-h] file-name ... \n");
		exit(2);
	}
	if(*argv[1] == '-') {
		if(!(hflag = (strcmp(argv[1], "-h") == 0))) {
			fprintf(stderr, "strip: illegal option: %s\n", argv[1]);
			exit(2);
		}
	}
	tname = mktemp("/tmp/sXXXXXX");
	tf = fopen(tname, "w+");
	if(tf == NULL) {
		fprintf(stderr, "strip: cannot create temporary file\n");
		exit(2);
	}
	unlink(tname);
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

strip(name, hflag)
char *name;
int hflag;
{
	FILE *f;
	int mag;
	int flag;
	int pad;	/* 1: an 8 bit object, its pad bytes go */
	long size;

	f = fopen(name, "r");
	if(f == NULL) {
		fprintf(stderr, "strip: unable to open %s\n", name);
		return(1);
	}
	if(fread((char *)&head, 24, 1, f) != 1 || !goodmagic(mag = head.s_magic)) {
		fprintf(stderr, "strip: %s not in correct object format\n", name);
		fclose(f);
		return(1);
	}
	if(swap_flg)
		swab((char *)&mag, (char *)&mag, 2);
	flag = 1;
	if(swap_flg)
		swab((char *)&flag, (char *)&flag, 2);
	if(head.s_syms == 0 && (head.s_flag & flag) == flag && hflag == 0) {
		fprintf(stderr, "strip: %s already stripped\n", name);
		fclose(f);
		return(1);
	}
	fseek(tf, 0L, 0);
	imsize = head.s_imsize;
	segtsz = head.s_segt;
	if(swap_flg) {
		longswap(&imsize);
		swab((char *)&segtsz, (char *)&segtsz, 2);
	}
	if(segtsz > sizeof segt || fread((char *)segt, 1, segtsz, f) != segtsz) {
		fprintf(stderr, "strip: %s: bad segment table\n", name);
		fclose(f);
		return(1);
	}
	if(swap_flg)
		swab((char *)segt, (char *)segt, segtsz);
	pad = hflag == 0 && (head.s_flag & flag) == 0 && (mag == X_MAGIC1 || mag == X_MAGIC3 || mag == X_MAGIC4);
	if(hflag == 0) {
		head.s_syms = 0;
		head.s_flag |= flag;
		if(pad) {
			head.s_imsize = (long)segt[0].sg_code + segt[0].sg_data;
			head.s_codesz = segt[0].sg_code;
			if(swap_flg) {
				longswap(&head.s_imsize);
				swab((char *)&head.s_codesz, (char *)&head.s_codesz, 2);
			}
		}
		if(fwrite((char *)&head, 24, 1, tf) != 1) {
			fprintf(stderr, "strip: write error\n");
			return(2);
		}
		if(pad)
			size = (long)segt[0].sg_code + segt[0].sg_data + segtsz + 24L;
		else
			size = (long)segtsz + imsize + 24L;
		if(swap_flg)
			swab((char *)segt, (char *)segt, segtsz);
		if(fwrite((char *)segt, 1, segtsz, tf) != segtsz) {
			fprintf(stderr, "strip: write error\n");
			return(2);
		}
	} else
		size = imsize;
	if(pad) {
		if((mag = rcopy(name, f, tf, size - segtsz - 24L)) != 0) {
			fclose(f);
			return(mag);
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

copy(name, fr, to, size)
char *name;
FILE *fr, *to;
long size;
{
	register s, n;
	char buf[512];

	signal(1, 1);
	signal(2, 1);
	signal(3, 1);
	while(size != 0) {
		s = size > 512 ? 512 : size;
		n = fread(buf, 1, s, fr);
		if(s != n) {
			fprintf(stderr, "strip: unexpected eof on %s\n", name);
			return(1);
		}
		if(fwrite(buf, 1, n, to) != n) {
			fprintf(stderr, "strip: write error on %s\n", name);
			return(1);
		}
		size -= n;
	}
	signal(1, 0);
	signal(2, 0);
	signal(3, 0);
	return(0);
}

/*
 * the image of an 8 bit object without its pad bytes (a.out(5)): each word has a relocation word; a byte value and the low byte of a word value
 * stand in the lower byte of their word, of the high byte of a word value the upper byte counts. size: what must come out
 */
rcopy(name, fr, to, size)
char *name;
FILE *fr, *to;
long size;
{
	FILE *rf;
	char c[2], x[2];
	int from, n;
	register r;
	long left;

	rf = fopen(name, "r");
	if(rf == NULL) {
		fprintf(stderr, "strip: unable to open %s\n", name);
		return(1);
	}
	fseek(rf, (long)segtsz + 24L + imsize, 0);
	for(left = imsize; left > 0; left -= 2) {
		if(fread(c, 1, 2, fr) != 2 || fread(x, 1, 2, rf) != 2) {
			fprintf(stderr, "strip: unexpected eof on %s\n", name);
			fclose(rf);
			return(1);
		}
		if(swap_flg) {
			swab(c, c, 2);
			swab(x, x, 2);
		}
		r = x[1] & 0377;
		r = r & 010 ? r & 07 : (r >> 4) & 07;
		from = r == 1 || r == 3;
		n = r >= 1 && r <= 3 ? 1 : 2;
		if(n == 2 && swap_flg)
			swab(c, c, 2);
		if(fwrite(c + from, 1, n, to) != n) {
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
