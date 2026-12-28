/*
 * copyname.c - part of sld (WEGA 3.1), reconstructed from /bin/sld; the code range is in tools/module_ranges.txt.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <stdarg.h>
#include <errno.h>
#include <ctype.h>
#include <sys/stat.h>
#include "ld.h"

static char sccsid[] __attribute__((unused)) = "@[$]copyname.c\t3.3  08/30/84 09:06:51 - Zilog Inc";

/* the global variables of sld */
struct page page[2];
struct page fpage;
struct stream text;
struct stream reloc;
int16_t segtsz;
int16_t hdrsz;
struct archdr archdr;
struct filhdr filhdr;
struct symbol curbuf[10];
int16_t symindex;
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
int16_t arflag;
int16_t dflag;
int16_t iflag;
int16_t mcnt;
int16_t nrflag;
int16_t Oflag;
int16_t rflag;
int16_t sflag;
int16_t Sflag;
int16_t tbflag;
int16_t xflag;
int16_t Xflag;
int16_t zflag;
int16_t segobj;
int16_t segmode;
int16_t swapflg;
int16_t wflag;
int16_t ofilfnd;
int16_t infil;
char *filname;
int16_t symbytes;
int16_t ctrel;
int16_t cdrel;
int16_t cbrel;
char *pname;
struct buf toutb;
struct buf tmpoutb;
struct buf doutb;
struct buf droutb;
struct buf routb;
struct buf troutb;
struct buf soutb;
int16_t nsymf;
int16_t nblk;
struct p2seg *p2head;
struct p2seg p2tab[NP2SEG];
int16_t fblk;
int16_t np2seg;
struct p2seg *lastd;
struct p2seg *lastt;
struct p2seg *lastb;
int32_t tsize;
int32_t dsize;
int32_t bsize;
struct mlist mlist[NMLIST];
int16_t dseg;
int16_t tseg;
int16_t bseg;
struct rlent *rltab;
int16_t rlcnt;
int32_t liblist[NLIB];
int16_t secspec;
char secflg[128][5];
uint16_t secorg[128][5];
char **curarg;
int16_t errlev;
char *cmdfile;
char **cmdav;
int16_t cmdac;
int16_t incmd;
char *cmdargv[NCMDARG + 1];
char cmdbuf[NCMDBUF];
char libname[LIBNAME + 12];
char libpath[LIBNAME + 20];
char *rlbuf;

/* unpack_run: copy the name field of a symbol (8 or 14 bytes, or the long form with length byte 0x80|n) zero padded; returns the number of
   extra entries, 14 bytes of the name in each (0x0018..0x00ee of /bin/sld) */
int16_t unpack_run(char *src, char *dst)
{
	register char *s;
	register char *d;
	int16_t n;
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
void cp8c(char *from, char *to)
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

