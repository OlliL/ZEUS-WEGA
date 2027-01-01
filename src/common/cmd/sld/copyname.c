/*
 * copyname.c - part of sld (WEGA 3.1), reconstructed from /bin/sld; the code range is in tools/module_ranges.txt.
 */

#include <stdio.h>
#include "ld.h"

static char sccsid[] = "@[$]copyname.c\t3.3  08/30/84 09:06:51 - Zilog Inc";

/* the global variables of sld */
struct page page[2];
struct pghdr fpage;
struct stream text;
struct stream reloc;
int segtsz;
int hdrsz;
struct archdr archdr;
struct filhdr filhdr;
struct symbol curbuf[10];
int symindex;
struct symbol *lastsym;
struct symbol **symhash[NSYMB];
struct symbol *hshtab[NHASH];
struct local local[NLOCAL];
struct symbol *symtab;
struct symbol *p_etext;
struct symbol *p_edata;
struct symbol *p_end;
struct symbol *p_stkseg;
struct symbol *entrypt;
int arflag;
int dflag;
int iflag;
int mcnt;
int nrflag;
int Oflag;
int rflag;
int sflag;
int Sflag;
int tbflag;
int xflag;
int Xflag;
int zflag;
int segobj;
int segmode;
int swapflg;
int wflag;
int ofilfnd;
int infil;
char *filname;
int symbytes;
int ctrel;
int cdrel;
int cbrel;
char *pname;
struct buf toutb;
struct buf tmpoutb;
struct buf doutb;
struct buf droutb;
struct buf routb;
struct buf troutb;
struct buf soutb;
int nsymf;
int nblk;
struct p2seg *p2head;
struct p2seg p2tab[NP2SEG];
int fblk;
int np2seg;
struct p2seg *lastd;
struct p2seg *lastt;
struct p2seg *lastb;
long tsize;
long dsize;
long bsize;
struct mlist mlist[NMLIST];
int dseg;
int tseg;
int bseg;
struct rlent *rltab;
int rlcnt;
long liblist[NLIB];
int secspec;
char secflg[128][5];
unsigned secorg[128][5];
char **curarg;
int errlev;
char *cmdfile;
char **cmdav;
int cmdac;
int incmd;
char *cmdargv[NCMDARG + 1];
char cmdbuf[NCMDBUF];
char libname[LIBNAME + 12];
char libpath[LIBNAME + 20];
long rlbuf;

/* unpack_run: copy the name field of a symbol (8 or 14 bytes, or the long form with length byte 0x80|n) zero padded; returns the number of
   extra entries, 14 bytes of the name in each (0x0018..0x00ee of /bin/sld) */
int unpack_run(src, dst)
char *src;
char *dst;
{
	register char *s;
	register char *d;
	int n;
	char ch;

	n = 0;
	s = src;
	d = dst;
	if ((ch = *s) & 0x80) {
		ch &= 0x7f;
		n = (ch - 9) / 14 + 1;
		ch = n * 14 + 8;
	} else
		ch = 8;
	while (ch-- != 0) {
		if ((*d++ = *s) != 0)
			s++;
	}
	return n;
}

/* cp8c: build the table form of a C string: up to 8 characters padded, longer names with the length byte 0x80|n and padding to 16 bytes (0x00ee..0x0178 of /bin/sld) */
cp8c(from, to)
char *from;
char *to;
{
	register char *q;
	register char *t;
	register char *f;
	char cnt;

	f = from;
	q = from;
	t = to;
	cnt = 0;
	while (*f++)
		cnt++;
	if (f - from > NAMEMAX + 1)
		error(2, "name too long: %.40s...", from);
	if (cnt <= 8)
		unpack_run(q, t);
	else {
		cnt++;				/* the length counts its own byte */
		*t++ = cnt | 0x80;
		f--;
		while (q < f)
			*t++ = *q++;
		cnt -= 8;
		while (cnt > 0)
			cnt -= 14;
		while (cnt-- != 0)
			*t++ = 0;
	}
}

