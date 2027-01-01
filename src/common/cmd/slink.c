char sccsid[] = "@[$]slink.c	1.5 05/09/83 11:01:16 -Zilog Inc";

/*
 * slink - bind modules to addresses for downloading: a file is made for every
 * gap in front of a module (-S address), then ld(1) links them all
 *
 * No source is known: written from the binary of ZEUS 3.21.
 * The exit status is that of ld, 2 when it was not called.
 */
#include <stdio.h>
#include <ctype.h>
#include <s.out.h>

#define NARGS	512
#define BLOCK	512

/* the relocation word of a word of the program */
#define R_EXTERN	010		/* an external symbol */
#define R_SEGMENT	06
#define RDATA	2
#define RBSS	3

/* a symbol with the rest of a long name */
struct symbol {
	struct s_nlist s;
	char more[LONGNAME + 1];
};

struct s_exec hdr;
struct segt seg;
int magic, flag;		/* of the first module */
FILE *out, *in;
char zero[BLOCK];
int pad[BLOCK];
char *args[NARGS];		/* the arguments of ld */
char *temps[NARGS];		/* the files in /tmp */
int codesz;			/* the code of the module, without its data */

int first = 1;			/* no module was read yet */
int sepid = 0;			/* the module has separate I and D */
int delete = 1;			/* remove the files in /tmp (not -P) */
int verbose = 0;
int z8 = 0;			/* modules of the Z8 */
char **argp = args;
char **tempp = temps;
int ntemp = 0;

char *malloc(), *mktemp(), *strcpy();
unsigned long module(), number();
int clean();

main(argc, argv)
int argc;
char **argv;
{
	int pid;

	if (argc < 2) {
		fprintf(stderr, "USAGE: slink [option] ... [[-S addr] file ...] ...\n");
		exit(2);
	}
	if (signal(1, clean) == 1)
		signal(1, 1);
	if (signal(2, clean) == 1)
		signal(2, 1);
	if (signal(3, clean) == 1)
		signal(3, 1);
	options(argc, argv);
	argp = args;
	tempp = temps;
	if (!z8) {
		while (*argp)
			if (strcmp(*argp++, "-i") == 0) {
				fprintf(stderr, "-i option is only valid for Z8 object files\n");
				clean();
			}
		argp = args;
	}
	if (verbose) {
		while (*argp)
			printf("%s ", *argp++);
		printf("\n");
		argp = args;
	}
	if ((pid = fork()) == -1) {
		fprintf(stderr, "Fork failed.\n");
		clean();
	} else if (pid == 0) {
		execv("/bin/ld", argp);
		fprintf(stderr, "Load not performed.\n");
		exit(2);
	} else {
		if (wait(&pid) == -1) {
			fprintf(stderr, "No children to wait for.\n");
			clean();
		}
		remove();
		exit(pid & 0377 ? 2 : (pid >> 8) & 0377);
	}
}

options(argc, argv)
int argc;
char **argv;
{
	unsigned long end, addr, size, space;

	end = 0;
	addr = 0;
	size = 0;
	space = 0;
	*argp++ = "ld";
	argv++;
	argc--;
	for (; argc > 0; argc--, argv++) {
		if (**argv == '-')
			switch ((*argv)[1]) {
			case 'X':
			case 'i':
			case 's':
			case 'w':
			case 'x':
				*argp++ = *argv;
				break;
			case 'e':
			case 'o':
				*argp++ = *argv;
				argv++;
				*argp++ = *argv;
				argc--;
				break;
			case 'P':
				delete = 0;
				break;
			case 'v':
				verbose++;
				break;
			case 'S':
				argv++;
				argc--;
				if (**argv == '0')
					if ((*argv)[1] == 'x')
						addr = number(*argv + 2, 16);
					else
						addr = number(*argv + 1, 8);
				else
					addr = number(*argv, 10);
				if ((addr & 1) == 1) {
					fprintf(stderr, "Bad address.\n");
					clean();
				}
				if (addr > end || (addr == 0 && end == 0))
					space = addr - end;
				else {
					fprintf(stderr, "Bad address.\n");
					clean();
				}
				end = addr;
				if (space)
					gap(space);
				argv++;
				argc--;
				while (argc > 0 && **argv != '-') {
					size = module(*argv);
					end = end + size;
					argv++;
					argc--;
					first = 0;
				}
				if (argc > 0) {
					argv--;
					argc++;
				}
				break;
			default:
				fprintf(stderr, "Bad option: %s.\n", *argv);
				clean();
			}
		else {
			while (argc > 0 && **argv != '-') {
				size = module(*argv);
				argv++;
				argc--;
				end = end + size;
				first = 0;
			}
			if (argc > 0) {
				argv--;
				argc++;
			}
		}
	}
}

/* copy a module to /tmp, its data and bss as code; its size */
unsigned long module(name)
char *name;
{
	unsigned long bss;
	unsigned n;
	char *template, *temp;
	unsigned long size;

	template = "/tmp/slXXXXXX";
	size = 0;
	bss = 0;
	*argp = malloc(strlen(template) + 1);
	temp = mktemp(strcpy(*argp, template));
	argp++;
	*tempp++ = temp;
	ntemp++;
	if ((out = fopen(temp, "w+")) == NULL) {
		fprintf(stderr, "Cannot open %s.\n", temp);
		clean();
	}
	if ((in = fopen(name, "r")) == NULL) {
		fprintf(stderr, "Cannot open %s.\n", name);
		clean();
	}
	if (fseek(in, 0L, 0) == -1 || fseek(out, 0L, 0) == -1) {
		fprintf(stderr, "Seek error.\n");
		clean();
	}
	if (fread(&hdr, sizeof(hdr), 1, in) != 1) {
		fprintf(stderr, "Read error.\n");
		clean();
	}
	if (!goodmagic(hdr.s_magic)) {
		fprintf(stderr, "%s not in correct a.out format.\n", name);
		clean();
	}
	if (hdr.s_magic == S_MAGIC1 || hdr.s_magic == S_MAGIC3 || hdr.s_magic == S_MAGIC4) {
		fprintf(stderr, "Cannot handle segmented file: %s.\n", name);
		clean();
	}
	if (hdr.s_magic == X_MAGIC4 || hdr.s_magic == N_MAGIC4) {
		fprintf(stderr, "Cannot handle overlay file: %s.\n", name);
		clean();
	}
	if (hdr.s_magic == X_MAGIC3 || hdr.s_magic == N_MAGIC3)
		sepid = 1;
	else
		sepid = 0;
	if (first) {
		magic = hdr.s_magic;
		flag = hdr.s_flag;
		z8 = hdr.s_flag & SF_Z8;
	} else {
		if ((magic & 0xff00) != (hdr.s_magic & 0xff00)) {
			fprintf(stderr, "Cannot mix Z8000 modules with Z8 or Z80 modules.\n");
			clean();
		}
		if (magic == X_MAGIC1 || magic == X_MAGIC3)
			if (flag != hdr.s_flag) {
				fprintf(stderr, "Cannot mix Z8 modules with Z80 modules.\n");
				clean();
			}
	}
	if (fread(&seg, sizeof(seg), 1, in) != 1) {
		fprintf(stderr, "Read error.\n");
		clean();
	}
	if (!z8)
		n = seg.sg_code + seg.sg_data + seg.sg_bss;
	else
		n = seg.sg_code;
	codesz = seg.sg_code;
	seg.sg_code = n;
	if (!z8) {
		seg.sg_data = 0;
		seg.sg_bss = 0;
		if (seg.sg_atr & (SG_DATA|SG_BSS))
			seg.sg_atr = SG_CODE;
	}
	if (!z8) {
		bss = hdr.s_bss;
		hdr.s_imsize = hdr.s_imsize + hdr.s_bss;
		hdr.s_codesz = hdr.s_imsize;
	}
	size = n;
	if (!z8)
		hdr.s_bss = 0;
	switch (hdr.s_magic) {
	case N_MAGIC3:
		hdr.s_magic = N_MAGIC1;
		break;
	case X_MAGIC3:
		if (!z8)
			hdr.s_magic = X_MAGIC1;
		break;
	}
	if (fwrite(&hdr, sizeof(hdr), 1, out) != 1) {
		fprintf(stderr, "Write error.\n");
		clean();
	}
	if (fwrite(&seg, sizeof(seg), 1, out) != 1) {
		fprintf(stderr, "Write error.\n");
		clean();
	}
	if (!(hdr.s_flag & SF_STRIP))
		text(bss, name);
	else {
		fprintf(stderr, "Cannot handle stripped file: %s.\n", name);
		clean();
	}
	relocation(bss);
	symbols();
	if (fclose(in) == -1) {
		fprintf(stderr, "Cannot close %s.\n", name);
		clean();
	}
	if (fclose(out) == -1) {
		fprintf(stderr, "Cannot close %s.\n", temp);
		clean();
	}
	return(size);
}

/* a module of nothing in front of the next one */
gap(size)
unsigned long size;
{
	int word;
	unsigned n, left;
	char *temp, *template;
	struct s_exec h;
	struct segt s;

	word = 0x10;
	template = "/tmp/slXXXXXX";
	*argp = malloc(strlen(template) + 1);
	temp = mktemp(strcpy(*argp, template));
	argp++;
	*tempp++ = temp;
	ntemp++;
	if ((out = fopen(temp, "w+")) == NULL) {
		fprintf(stderr, "Cannot open %s.\n", temp);
		clean();
	}
	if (magic == X_MAGIC1 || magic == X_MAGIC3)
		h.s_magic = X_MAGIC1;
	else
		h.s_magic = N_MAGIC1;
	if (magic != X_MAGIC1 && magic != X_MAGIC3)
		if (size & 1) {
			fprintf(stderr, "Z8000 files cannot start on odd boundaries.\n");
			clean();
		}
	h.s_imsize = size;
	h.s_bss = 0;
	h.s_segt = sizeof(struct segt);
	h.s_syms = 0;
	h.s_entry = 0;
	h.s_flag = flag;
	h.s_codesz = (magic == X_MAGIC1 || magic == X_MAGIC3) ? size : 0;
	h.s_lines = 0;
	if (fwrite(&h, sizeof(h), 1, out) != 1) {
		fprintf(stderr, "Write error.\n");
		clean();
	}
	s.sg_segno = 0;
	s.sg_coff = 0;
	s.sg_doff = 0;
	s.sg_boff = 0;
	s.sg_code = size;
	s.sg_data = 0;
	s.sg_bss = 0;
	s.sg_atr = SG_CODE;
	s.sg_unused = 0;
	if (fwrite(&s, sizeof(s), 1, out) != 1) {
		fprintf(stderr, "Write error.\n");
		clean();
	}
	left = size;
	if (left & 1)
		left++;
	while (left) {
		n = left < BLOCK ? left : BLOCK;
		left = left - n;
		if (fwrite(pad, sizeof(int), n, out) != n) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	}
	left = size;
	if (size & 1)
		left--;
	while (left) {
		n = left < BLOCK ? left : BLOCK;
		left = left - n;
		if (fwrite(pad, sizeof(int), n, out) != n) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	}
	if (size & 1)
		if (fwrite(&word, sizeof(int), 1, out) != 1) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	if (fclose(out) == -1) {
		fprintf(stderr, "Cannot close %s.\n", temp);
		clean();
	}
}

/* the code and data, then zeros for the bss */
text(bss, name)
unsigned long bss;
char *name;
{
	int i;
	int n;
	long pos;
	FILE *f;
	unsigned rel;
	int word;

	if ((f = fopen(name, "r")) == NULL) {
		fprintf(stderr, "Cannot open %s.\n", name);
		clean();
	}
	pos = sizeof(struct s_exec) + hdr.s_segt + hdr.s_imsize - bss;
	if (fseek(f, pos, 0) == -1) {
		fprintf(stderr, "Seek error.\n");
		clean();
	}
	for (i = 0; (hdr.s_imsize - bss) / 2 > i; i++) {
		if (fread(&word, sizeof(int), 1, in) != 1) {
			fprintf(stderr, "Read error.\n");
			clean();
		}
		if (fread(&rel, sizeof(int), 1, f) != 1) {
			fprintf(stderr, "Read error.\n");
			clean();
		}
		if (!z8 && sepid && (rel & R_EXTERN) == 0)
			switch ((rel & R_SEGMENT) >> 1) {
			case RDATA:
			case RBSS:
				word += codesz;
			}
		if (fwrite(&word, sizeof(int), 1, out) != 1) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	}
	if (fclose(f) == -1) {
		fprintf(stderr, "Cannot close %s.\n", name);
		clean();
	}
	while (bss) {
		n = bss < BLOCK ? bss : BLOCK;
		bss = bss - n;
		if (fwrite(zero, 1, n, out) != n) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	}
}

/* the relocation: what is data or bss is code now */
relocation(bss)
unsigned long bss;
{
	unsigned rel;
	int i;
	int n;

	for (i = 0; (hdr.s_imsize - bss) / 2 > i; i++) {
		if (fread(&rel, sizeof(int), 1, in) != 1) {
			fprintf(stderr, "Read error.\n");
			clean();
		}
		if (!z8 && (rel & R_EXTERN) == 0)
			switch ((rel & R_SEGMENT) >> 1) {
			case RDATA:
			case RBSS:
				rel |= 02;	/* RTEXT */
				rel &= ~04;
			}
		if (fwrite(&rel, sizeof(int), 1, out) != 1) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	}
	while (bss) {
		n = bss < BLOCK ? bss : BLOCK;
		bss = bss - n;
		if (fwrite(zero, 1, n, out) != n) {
			fprintf(stderr, "Write error.\n");
			clean();
		}
	}
}

/* the symbols: those of data and bss are of code now */
symbols()
{
	char len;
	int n;
	unsigned i;
	struct symbol sym;

	i = 0;
	while (i < hdr.s_syms / sizeof(struct s_nlist)) {
		if (fread(&sym, sizeof(struct s_nlist), 1, in) != 1) {
			fprintf(stderr, "Read error.\n");
			clean();
		}
		if (sym.s.sn_name[0] & LONGBIT) {
			len = sym.s.sn_name[0] & LONGMASK;
			n = (len - SHORTNAME) / sizeof(struct s_nlist)
			    + ((len - SHORTNAME) % sizeof(struct s_nlist) ? 1 : 0);
			i += n + 1;
			if (fread(&sym.s + 1, sizeof(struct s_nlist), n, in) != n) {
				fprintf(stderr, "Read error.\n");
				clean();
			}
			if (!z8)
				switch (sym.s.sn_type & ~N_EXT) {
				case N_DATA:
				case N_BSS:
					sym.s.sn_type = (sym.s.sn_type & N_EXT) | N_CODE;
					if (sepid)
						sym.s.sn_value += (unsigned)codesz;
				}
			if (fwrite(&sym, sizeof(struct s_nlist), n + 1, out) != n + 1) {
				fprintf(stderr, "Write error.\n");
				clean();
			}
		} else {
			i++;
			if (!z8)
				switch (sym.s.sn_type & ~N_EXT) {
				case N_DATA:
				case N_BSS:
					sym.s.sn_type = (sym.s.sn_type & N_EXT) | N_CODE;
					if (sepid)
						sym.s.sn_value += (unsigned)codesz;
				}
			if (fwrite(&sym, sizeof(struct s_nlist), 1, out) != 1) {
				fprintf(stderr, "Write error.\n");
				clean();
			}
		}
	}
}

clean()
{
	remove();
	exit(2);
}

/* the files in /tmp */
remove()
{
	signal(1, clean);
	signal(2, clean);
	signal(3, clean);
	tempp = temps;
	if (delete)
		while (ntemp) {
			if (unlink(*tempp) == -1)
				fprintf(stderr, "Unlink error\n");
			tempp++;
			ntemp--;
		}
	else
		printf("Temp files, '/tmp/sl......', were not removed.\n");
}

unsigned long number(s, base)
char *s;
unsigned base;
{
	register unsigned long n;

	for (n = 0; *s; s++)
		n = n * base + digit(*s);
	return(n);
}

digit(c)
char c;
{
	if (isdigit(c))
		return(c - '0');
	else if (isupper(c))
		return(c - 'A' + 10);
	else
		return(c - 'a' + 10);
}
