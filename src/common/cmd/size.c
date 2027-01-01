static char sccsid[] = "@[$]size.c\t2.1  01/14/83 20:29:03 - Zilog Inc";

#include <stdio.h>
#include <s.out.h>

extern int swap_flg;

/*
	size -- determine object size

*/

main(argc, argv)
char **argv;
{
	struct s_exec buf;
	long ttext, tdata, tbss, sum;
	struct segt seg;
	unsigned n;
	int gorp;
	FILE *f;

	if (argc==1) {
		*argv = "a.out";
		argc++;
		--argv;
	}
	gorp = argc;
	while(--argc) {
		++argv;
		ttext = 0;
		tdata = 0;
		tbss = 0;
		if ((f = fopen(*argv, "r"))==NULL) {
			fprintf(stderr, "size: cannot open %s\n", *argv);
			continue;
		}
		if(fread((char *)&buf, sizeof(buf), 1, f) != 1 || !goodmagic(buf.s_magic)) {
			fprintf(stderr,"size: %s not an object file\n", *argv);
			fclose(f);
			continue;
		}
		if (swap_flg)
			swab((char *)&buf, (char *)&buf, sizeof(buf));
		n = buf.s_segt >> 4;
		if(gorp > 2)
			printf("%s:\n", *argv);
		while(n-- != 0 && fread((char *)&seg, sizeof(seg), 1, f) == 1) {
			if(swap_flg)
				swab((char *)&seg, (char *)&seg, sizeof(seg));
			ttext += seg.sg_code;
			tdata += seg.sg_data;
			tbss += seg.sg_bss;
		}
		printf("%U + %U + %U = ", ttext, tdata, tbss);
		sum = ttext + tdata + tbss;
		printf("%U = 0x%lx\n", sum, sum);
		fclose(f);
	}
	return(0);
}
